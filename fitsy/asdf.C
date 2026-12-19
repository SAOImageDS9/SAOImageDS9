// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

// The include order below is load bearing on Windows and must not be
// tidied. bzlib.h includes <windows.h> under _WIN32, whose rpcndr.h does
// `typedef unsigned char byte' and then uses a bare `byte' in wtypesbase.h,
// objidl.h and a dozen more places. C++17 has std::byte, so if any
// using-directive for std is in effect when those headers are parsed,
// every one of those uses is ambiguous and the build dies with pages of
// "reference to `byte' is ambiguous". The codec headers therefore come
// first, before <string>/<vector> and before anything in fitsy - note
// that card.h, which head.h and file.h both pull in, carries its own
// `using namespace std', so including a fitsy header first is enough to
// trigger it.

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <ctype.h>

#include <zlib.h>
#include <lz4.h>
#include <bzlib.h>
#define YAML_DECLARE_STATIC
#include <yaml.h>
#include <errno.h>

#include <new>
#include <string>
#include <vector>
using namespace std;

#include "asdf.h"
#include "head.h"
#include "util.h"

// ASDF binary block magic (asdf-standard file_layout).
static const char ASDF_BLK[4] = {(char)0xd3, 'B', 'L', 'K'};

// 64 bit file positioning. A block offset is a whole-file offset, and a
// real Roman file is already ~200MB, so the 2GB a 32 bit long reaches is
// not comfortably far away. mingw's stdio has no fseeko/ftello; its
// _fseeki64/_ftelli64 are the equivalents.
#ifdef __WIN32
#define ASDF_SEEK(ff,oo,ww) _fseeki64((ff),(long long)(oo),(ww))
#define ASDF_TELL(ff) ((long long)_ftelli64(ff))
#else
#define ASDF_SEEK(ff,oo,ww) fseeko((ff),(off_t)(oo),(ww))
#define ASDF_TELL(ff) ((long long)ftello(ff))
#endif

// Read size of one block header's fixed part: flags(4) compression(4)
// allocated(8) used(8) decoded(8) checksum(16). Only the first 32 bytes
// are used here; a writer may declare a longer header and anything past
// this is skipped.
#define ASDF_BLKHDR 32

// ---------------------------------------------------------------- helpers

static unsigned asdfBE16(const unsigned char* pp)
{
  return ((unsigned)pp[0] << 8) | (unsigned)pp[1];
}

static unsigned long long asdfBE64(const unsigned char* pp)
{
  unsigned long long vv = 0;
  for (int ii=0; ii<8; ii++)
    vv = (vv << 8) | (unsigned long long)pp[ii];
  return vv;
}

// Index of the first ASDF block magic at or after `from', or -1.
static long long asdfFindBlk(const char* pp, size_t nn, size_t from)
{
  if (nn < 4)
    return -1;
  for (size_t ii=from; ii+4<=nn; ii++)
    if (!memcmp(pp+ii, ASDF_BLK, 4))
      return (long long)ii;
  return -1;
}

// asdf's own spellings of the non-finite floats, plus anything strtod
// accepts. Used for a scalar `mask'.
static int asdfDouble(const string& ss, double* out)
{
  if (ss == ".nan" || ss == ".NaN" || ss == ".NAN") {
    *out = strtod("nan", NULL);
    return 1;
  }
  if (ss == ".inf" || ss == "+.inf") {
    *out = strtod("inf", NULL);
    return 1;
  }
  if (ss == "-.inf") {
    *out = -strtod("inf", NULL);
    return 1;
  }

  const char* cc = ss.c_str();
  char* end = NULL;
  double vv = strtod(cc, &end);
  if (end == cc || (end && *end))
    return 0;
  *out = vv;
  return 1;
}

int asdfBitpix(const char* datatype)
{
  // -16 is not a FITS BITPIX at all - it is fitsy's own private code for
  // unsigned 16 bit (fitsy/parser.Y's compact atype rule maps 'u' to it,
  // and FitsFile::validParams accepts it alongside the real FITS values).
  // uint32/uint64/int8/float16 have no representation here and are
  // deliberately left unmapped rather than coerced to a narrower or
  // differently signed type - see asdfWiden.
  if (!datatype)
    return 0;
  if (!strcmp(datatype,"float32")) return -32;
  if (!strcmp(datatype,"float64")) return -64;
  if (!strcmp(datatype,"int16")) return 16;
  if (!strcmp(datatype,"uint16")) return -16;
  if (!strcmp(datatype,"int32")) return 32;
  if (!strcmp(datatype,"int64")) return 64;
  if (!strcmp(datatype,"uint8")) return 8;
  if (!strcmp(datatype,"bool8")) return 8;
  return 0;
}

const char* asdfWiden(const char* datatype)
{
  // Losslessness is the whole justification: a narrowing or sign changing
  // coercion would quietly alter pixel values, which is worse than
  // refusing the array. uint64 has no lossless target in fitsy's set and
  // so is deliberately absent.
  //
  //   int8    -> int16    sign extension preserves negative pixels.
  //   float16 -> float32  half has an 11 bit significand and 5 bit
  //                       exponent, every value of which (subnormals, inf
  //                       and nan included) is exact in single.
  //   uint32  -> int64    zero extension; int64's positive range covers
  //                       all of uint32.
  if (!datatype)
    return NULL;
  if (!strcmp(datatype,"int8")) return "int16";
  if (!strcmp(datatype,"float16")) return "float32";
  if (!strcmp(datatype,"uint32")) return "int64";
  return NULL;
}

// ---------------------------------------------------------- FitsAsdfNode

FitsAsdfNode::FitsAsdfNode()
{
  source_ = -1;
  big_ = -1;
  ndim_ = 0;
  for (int ii=0; ii<ASDF_MAXDIM; ii++)
    dim_[ii] = 0;
  unsupported_ = ASDF_OK;
  view_ = false;
  offset_ = 0;
  nstrides_ = -1;
  for (int ii=0; ii<ASDF_MAXDIM; ii++)
    strides_[ii] = 0;
  hasMaskScalar_ = 0;
  maskScalar_ = 0;
}

// ---------------------------------------------------------- FitsAsdfFile

FitsAsdfFile::FitsAsdfFile(const char* fn, bool enumerate)
{
  stream_ = NULL;
  fileSize_ = 0;
  valid_ = 0;

  if (!fn || !*fn) {
    setError("no file name");
    return;
  }

  stream_ = fopen(fn, "rb");
  if (!stream_) {
    setError("unable to open %s", fn);
    return;
  }

  if (ASDF_SEEK(stream_, 0, SEEK_END)) {
    setError("unable to size %s", fn);
    return;
  }
  fileSize_ = ASDF_TELL(stream_);
  rewind(stream_);

  if (!readTree())
    return;
  if (!readBlockOffsets())
    return;

  // NUL padding before the first block is not part of the YAML input.
  // Keep it until the block offset walk above has used the original size.
  tree_.erase(tree_.find_last_not_of('\0')+1);
  valid_ = !enumerate || enumNdarrays();
}

FitsAsdfFile::~FitsAsdfFile()
{
  if (stream_)
    fclose(stream_);
}

void FitsAsdfFile::setError(const char* fmt, ...)
{
  char buf[1024];
  va_list args;
  va_start(args, fmt);
  vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);
  error_ = buf;
}

// Everything before the first binary block: the YAML tree, verbatim, and
// also exactly what the header viewer shows. ASDF never writes a large
// array inline - only a `source: N' reference beside its datatype and
// shape - so even a 197MB Roman file's tree is tens of kilobytes. Small
// arrays may be inline; enumNdarrays decodes those from the tree.
int FitsAsdfFile::readTree()
{
  // The mandatory ASCII magic first, so that a FITS file - or any other
  // non-ASDF file - handed to the ASDF loader is told what is actually
  // wrong, rather than failing further down with a confusing "could not
  // find ndarray" from the tree walk.
  char magic[6];
  if (fread(magic, 1, sizeof(magic), stream_) != sizeof(magic) ||
      strncmp(magic, "#ASDF ", 6)) {
    setError("not an ASDF file");
    return 0;
  }
  rewind(stream_);

  const size_t CHUNK = 65536;
  char* buf = new char[CHUNK];

  while (1) {
    size_t got = fread(buf, 1, CHUNK, stream_);
    if (!got)
      break;

    size_t from = tree_.size() >= 3 ? tree_.size()-3 : 0;
    tree_.append(buf, got);

    // the magic may straddle two chunks, so the search restarts three
    // bytes back into what was already appended
    long long at = asdfFindBlk(tree_.data(), tree_.size(), from);
    if (at >= 0) {
      tree_.resize((size_t)at);
      delete [] buf;
      return 1;
    }

    if (got < CHUNK)
      break;
  }

  delete [] buf;

  // A tree with no blocks at all is legal - every ndarray in it would be
  // inline - and is not an error here. The load path refuses it when it
  // looks for a block.
  return 1;
}

// The offset of every binary block, by walking them from the first one.
//
// Deliberately not read from the trailing `#ASDF BLOCK INDEX' section:
// that section is optional in asdf-standard, whereas each block header
// carries its own allocated size and the blocks are laid out
// contiguously, so walking always works and needs no fallback. It costs
// one 38 byte read per block - tens of them in a real file.
int FitsAsdfFile::readBlockOffsets()
{
  long long off = (long long)tree_.size();

  while (off + 6 + ASDF_BLKHDR <= fileSize_) {
    if (ASDF_SEEK(stream_, off, SEEK_SET))
      break;

    unsigned char hh[6+ASDF_BLKHDR];
    if (fread(hh, 1, sizeof(hh), stream_) != sizeof(hh))
      break;

    if (memcmp(hh, ASDF_BLK, 4))
      break;

    unsigned hdrsize = asdfBE16(hh+4);
    if (hdrsize < ASDF_BLKHDR)
      break;

    unsigned long long allocated = asdfBE64(hh+6+8);

    blocks_.push_back(off);

    long long next = off + 6 + (long long)hdrsize + (long long)allocated;
    if (next <= off || next > fileSize_)
      break;
    off = next;
  }

  return 1;
}

const FitsAsdfNode* FitsAsdfFile::node(int ii)
{
  if (ii < 0 || ii >= (int)nodes_.size())
    return NULL;
  return &nodes_[ii];
}

const FitsAsdfNode* FitsAsdfFile::find(const char* path)
{
  if (!path)
    return NULL;
  for (size_t ii=0; ii<nodes_.size(); ii++)
    if (nodes_[ii].path_ == path)
      return &nodes_[ii];
  return NULL;
}

// ------------------------------------------------------------ YAML nodes

// Adapted from embray/libasdf-support 4f5ab256a.
// Walks libyaml's event stream for one document, recording every node with
// its source offsets so that the header viewer can show the tree and copy
// any node's text verbatim.
class AsdfYamlWalker {
 public:
  yaml_parser_t parser_;
  vector<FitsAsdfYamlNode>& nodes_;
  vector<pair<string,string> > tags_;   // {handle, prefix}
  string error_;

  AsdfYamlWalker(vector<FitsAsdfYamlNode>& nn) : nodes_(nn) {}

  int next(yaml_event_t* ev) {
    if (yaml_parser_parse(&parser_, ev))
      return 1;
    char buf[512];
    snprintf(buf, sizeof(buf), "YAML error at line %lu: %s",
	     (unsigned long)parser_.problem_mark.line+1,
	     parser_.problem ? parser_.problem : "unknown");
    error_ = buf;
    return 0;
  }

  string shortTag(const yaml_char_t* tag) {
    if (!tag)
      return string();
    string tt = (const char*)tag;
    for (size_t ii=0; ii<tags_.size(); ii++) {
      const string& pp = tags_[ii].second;
      if (!tt.compare(0, pp.size(), pp))
	return tags_[ii].first + tt.substr(pp.size());
    }
    return "!<" + tt + ">";
  }

  static string str(const yaml_char_t* ss) {
    return ss ? string((const char*)ss) : string();
  }

  // consumes the events of one node, which starts with *ev
  int skip(yaml_event_t* ev) {
    int depth = (ev->type == YAML_SEQUENCE_START_EVENT ||
		 ev->type == YAML_MAPPING_START_EVENT) ? 1 : 0;
    yaml_event_delete(ev);
    while (depth) {
      yaml_event_t ee;
      if (!next(&ee))
	return 0;
      if (ee.type == YAML_SEQUENCE_START_EVENT ||
	  ee.type == YAML_MAPPING_START_EVENT)
	depth++;
      else if (ee.type == YAML_SEQUENCE_END_EVENT ||
	       ee.type == YAML_MAPPING_END_EVENT)
	depth--;
      yaml_event_delete(&ee);
    }
    return 1;
  }

  // records the node starting with *ev, and everything below it
  int node(yaml_event_t* ev, int parent, const string& label,
           long long keystart, int depth = 0) {
    if (depth > 128 || nodes_.size() >= 1000000) {
      yaml_event_delete(ev);
      error_ = "ASDF YAML exceeds depth or node limit";
      return 0;
    }
    FitsAsdfYamlNode nn;
    nn.parent_ = parent;
    nn.ndarray_ = false;
    nn.next_ = (int)nodes_.size()+1;
    nn.label_ = label;
    nn.keystart_ = keystart;
    nn.start_ = (long long)ev->start_mark.index;
    nn.end_ = (long long)ev->end_mark.index;

    switch (ev->type) {
    case YAML_SCALAR_EVENT:
      nn.kind_ = 'v';
      nn.tag_ = shortTag(ev->data.scalar.tag);
      nn.anchor_ = str(ev->data.scalar.anchor);
      nn.value_ = string((const char*)ev->data.scalar.value,
			 ev->data.scalar.length);
      nodes_.push_back(nn);
      yaml_event_delete(ev);
      return 1;

    case YAML_ALIAS_EVENT:
      nn.kind_ = 'a';
      nn.value_ = str(ev->data.alias.anchor);
      nodes_.push_back(nn);
      yaml_event_delete(ev);
      return 1;

    case YAML_SEQUENCE_START_EVENT:
    case YAML_MAPPING_START_EVENT:
      break;

    default:
      yaml_event_delete(ev);
      error_ = "unexpected YAML event";
      return 0;
    }

    // An ndarray is usually a mapping, but the schema also allows a
    // tagged sequence holding the inline data itself.
    int isMap = ev->type == YAML_MAPPING_START_EVENT;
    {
      string tag = str(isMap ? ev->data.mapping_start.tag :
		       ev->data.sequence_start.tag);
      nn.ndarray_ = tag.find("tag:stsci.edu:asdf/core/ndarray-") == 0 ||
                    tag.find("!core/ndarray-") == 0;
    }
    nn.kind_ = isMap ? 'm' : 's';
    nn.tag_ = shortTag(isMap ? ev->data.mapping_start.tag :
		       ev->data.sequence_start.tag);
    nn.anchor_ = str(isMap ? ev->data.mapping_start.anchor :
		     ev->data.sequence_start.anchor);
    yaml_event_delete(ev);

    int id = (int)nodes_.size();
    nodes_.push_back(nn);

    for (int ii=0; ; ii++) {
      yaml_event_t ee;
      if (!next(&ee))
	return 0;

      if (ee.type == YAML_SEQUENCE_END_EVENT ||
	  ee.type == YAML_MAPPING_END_EVENT) {
	nodes_[id].next_ = (int)nodes_.size();
	nodes_[id].end_ = (long long)ee.end_mark.index;
	yaml_event_delete(&ee);
	return 1;
      }

      if (!isMap) {
	char num[32];
	snprintf(num, sizeof(num), "%d", ii);
	if (!node(&ee, id, num, -1, depth+1))
	  return 0;
	continue;
      }

      // a mapping entry: the key, then its value
      long long ks = (long long)ee.start_mark.index;
      string key;
      if (ee.type == YAML_SCALAR_EVENT) {
	key = string((const char*)ee.data.scalar.value,
		     ee.data.scalar.length);
	yaml_event_delete(&ee);
      }
      else {
	// a complex key; rare enough to show by position only
	key.clear();
	if (!skip(&ee))
	  return 0;
      }

      yaml_event_t vv;
      if (!next(&vv) || !node(&vv, id, key, ks, depth+1))
	return 0;
    }
  }
};

bool asdfYaml(const char* text, size_t size, vector<FitsAsdfYamlNode>& nodes,
              string& error)
{
  nodes.clear();

  AsdfYamlWalker ww(nodes);
  if (!yaml_parser_initialize(&ww.parser_)) {
    error = "unable to initialize YAML parser";
    return 0;
  }
  yaml_parser_set_input_string(&ww.parser_,
			       (const unsigned char*)text,
			       size);

  // only the first document: an ASDF file has exactly one
  int ok = 1;
  int done = 0;
  while (ok && !done) {
    yaml_event_t ev;
    if (!ww.next(&ev)) {
      ok = 0;
      break;
    }

    switch (ev.type) {
    case YAML_DOCUMENT_START_EVENT:
      for (yaml_tag_directive_t* tt=ev.data.document_start.tag_directives.start;
	   tt != ev.data.document_start.tag_directives.end; tt++)
	ww.tags_.push_back(pair<string,string>(AsdfYamlWalker::str(tt->handle),
					       AsdfYamlWalker::str(tt->prefix)));
      // YAML's default handles, after any the document redefines
      ww.tags_.push_back(pair<string,string>("!!", "tag:yaml.org,2002:"));
      ww.tags_.push_back(pair<string,string>("!", "!"));
      yaml_event_delete(&ev);
      {
	yaml_event_t root;
	ok = ww.next(&root) && ww.node(&root, -1, string(), -1);
      }
      done = 1;
      break;

    case YAML_STREAM_END_EVENT:
      yaml_event_delete(&ev);
      done = 1;
      break;

    default:
      yaml_event_delete(&ev);
      break;
    }
  }

  yaml_parser_delete(&ww.parser_);

  if (!ok) {
    error = ww.error_;
    return 0;
  }
  return 1;
}

// Only unsigned decimal dimensions and internal block indices are supported.
static bool asdfIndex(const FitsAsdfYamlNode& field, long long& value)
{
  if (field.kind_ != 'v' || field.value_.empty() ||
      field.value_.find_first_not_of("0123456789") != string::npos)
    return false;
  errno = 0;
  value = strtoll(field.value_.c_str(), NULL, 10);
  return errno != ERANGE;
}

static bool asdfInt(const string&, long long*);

// Visit direct children only. A nested mask is a separate ndarray and
// must never contribute its own source, shape or byte order to its parent.
// A negative source index distinguishes inline arrays from block arrays.
bool asdfArray(const vector<FitsAsdfYamlNode>& nodes, int id,
               FitsAsdfNode& nn, int& source)
{
  source = -1;
  int shape = -1, order = -1, type = -1, offset = -1, strides = -1;
  for (int i=id+1; i<nodes[id].next_; i=nodes[i].next_) {
    const FitsAsdfYamlNode& field = nodes[i];
    const string& key = field.label_;
    if (key == "source") {
      if (source >= 0)
        return false;
      source = i;
    }
    else if (key == "byteorder") {
      if (order >= 0)
        return false;
      order = i;
    }
    else if (key == "datatype") {
      if (type >= 0)
        return false;
      type = i;
    }
    else if (key == "shape") {
      if (shape >= 0)
        return false;
      shape = i;
    }
    else if (key == "offset") {
      if (offset >= 0)
        return false;
      offset = i;
    }
    else if (key == "strides") {
      if (strides >= 0)
        return false;
      strides = i;
    }
    else if (key == "mask" && !field.ndarray_) {
      if (field.kind_ == 'v' && asdfDouble(field.value_, &nn.maskScalar_))
        nn.hasMaskScalar_ = 1;
      else
        nn.unsupported_ |= ASDF_MASK;
    }
  }
  // An inline array's values are already in order; a view on one
  // describes nothing this reader can follow.
  if (source < 0) {
    if (offset >= 0 &&
        (nodes[offset].kind_ != 'v' || nodes[offset].value_ != "0"))
      nn.unsupported_ |= ASDF_OFFSET;
    if (strides >= 0)
      nn.unsupported_ |= ASDF_STRIDES;
    return true;
  }

  long long block;
  if (!asdfIndex(nodes[source], block) || block > INT_MAX ||
      type < 0 || nodes[type].kind_ != 'v' || shape < 0 || nodes[shape].kind_ != 's')
    return false;
  nn.source_ = (int)block;
  nn.datatype_ = nodes[type].value_;
  if (nn.datatype_.find('\0') != string::npos)
    return false;
  if (order >= 0 && nodes[order].kind_ == 'v' &&
      (nodes[order].value_ == "big" || nodes[order].value_ == "little"))
    nn.big_ = nodes[order].value_ == "big";
  else
    nn.unsupported_ |= ASDF_BYTEORDER;

  for (int i=shape+1; i<nodes[shape].next_; i=nodes[i].next_) {
    long long dim;
    if (!asdfIndex(nodes[i], dim))
      return false;
    if (nn.ndim_ < ASDF_MAXDIM)
      nn.dim_[nn.ndim_] = dim;
    nn.ndim_++;
  }
  if (nn.ndim_ <= 0)
    return false;

  // offset: bytes into the block; strides: signed bytes per axis, one per
  // dimension. Range against the block is checked when it is read.
  if (offset >= 0) {
    if (!asdfIndex(nodes[offset], nn.offset_))
      nn.unsupported_ |= ASDF_OFFSET;
    else if (nn.offset_)
      nn.view_ = true;
  }
  if (strides >= 0) {
    int ns = 0;
    bool ok = nodes[strides].kind_ == 's' && nn.ndim_ <= ASDF_MAXDIM;
    for (int i=strides+1; ok && i<nodes[strides].next_; i=nodes[i].next_) {
      long long ss;
      ok = ns < nn.ndim_ && nodes[i].kind_ == 'v' &&
        asdfInt(nodes[i].value_, &ss);
      if (ok)
        nn.strides_[ns++] = ss;
    }
    if (ok && ns == nn.ndim_) {
      nn.nstrides_ = ns;
      nn.view_ = true;
    }
    else
      nn.unsupported_ |= ASDF_STRIDES;
  }
  return true;
}

// ------------------------------------------------------------ inline data
//
// A small array may be written in the tree itself rather than in a block:
//
//   m: !core/ndarray-1.0.0          v: !core/ndarray-1.0.0 [1, 2, 3]
//     data:
//     - [1, 2, 3]
//     - [4, 5, 6]
//     datatype: int16
//     shape: [2, 3]
//
// Its values are decoded once, at enumeration, into the same bytes a block
// would decode to after widening, so the loader treats both alike. The
// schema lets `datatype' and `shape' be omitted - they are then inferred
// from the values and their nesting - and lets an element be null, which
// numpy reads back as a masked value; nulls become a mask here.

static void asdfStoreInt(unsigned char*, uint64_t, int, int);

static bool asdfNull(const string& vv)
{
  return vv.empty() || vv == "~" || vv == "null" || vv == "Null" ||
    vv == "NULL";
}

static int asdfBool(const string& vv)
{
  if (vv == "true" || vv == "True" || vv == "TRUE")
    return 1;
  if (vv == "false" || vv == "False" || vv == "FALSE")
    return 0;
  return -1;
}

static bool asdfInt(const string& vv, long long* out)
{
  const char* cc = vv.c_str();
  if (!*cc || vv.find_first_not_of("+-0123456789") != string::npos)
    return false;
  char* end = NULL;
  errno = 0;
  long long ll = strtoll(cc, &end, 10);
  if (end == cc || *end || errno == ERANGE)
    return false;
  *out = ll;
  return true;
}

// Collects the scalar leaves below `id' in row major order, checking that
// the nesting matches `dim' exactly - a ragged list is not an array.
static bool asdfInlineLeaves(const vector<FitsAsdfYamlNode>& nodes, int id,
			     const long long* dim, int ndim, int depth,
			     vector<int>& leaves)
{
  const FitsAsdfYamlNode& nn = nodes[id];
  if (depth == ndim) {
    if (nn.kind_ != 'v')
      return false;
    leaves.push_back(id);
    return true;
  }
  if (nn.kind_ != 's')
    return false;

  long long count = 0;
  for (int i=id+1; i<nn.next_; i=nodes[i].next_) {
    if (++count > dim[depth] ||
	!asdfInlineLeaves(nodes, i, dim, ndim, depth+1, leaves))
      return false;
  }
  return count == dim[depth];
}

// Packs the leaves as `target', the type the array loads as, with each
// value range checked against `declared', the type the file names.
static bool asdfInlineEncode(const vector<FitsAsdfYamlNode>& nodes,
			     const vector<int>& leaves, const string& declared,
			     const char* target, FitsAsdfNode& nn)
{
  int sz, isFloat = 0, isBool = 0;
  long long lo = 0, hi = 0;
  if (declared == "bool8") {
    sz = 1; isBool = 1; lo = 0; hi = 1;
  }
  else if (declared == "uint8") {
    sz = 1; lo = 0; hi = 255;
  }
  else if (declared == "int8") {
    sz = 2; lo = -128; hi = 127;
  }
  else if (declared == "int16") {
    sz = 2; lo = -32768; hi = 32767;
  }
  else if (declared == "uint16") {
    sz = 2; lo = 0; hi = 65535;
  }
  else if (declared == "int32") {
    sz = 4; lo = INT_MIN; hi = INT_MAX;
  }
  else if (declared == "uint32") {
    sz = 8; lo = 0; hi = 4294967295LL;
  }
  else if (declared == "int64") {
    sz = 8; lo = LLONG_MIN; hi = LLONG_MAX;
  }
  else if (declared == "float16" || declared == "float32") {
    sz = 4; isFloat = 1;
  }
  else if (declared == "float64") {
    sz = 8; isFloat = 1;
  }
  else
    return false;
  if (sz != abs(asdfBitpix(target))/8)
    return false;

  size_t count = leaves.size();
  nn.inline_.assign(count*sz, '\0');
  nn.nulls_.clear();

  for (size_t ii=0; ii<count; ii++) {
    const string& vv = nodes[leaves[ii]].value_;
    unsigned char* dd = (unsigned char*)&nn.inline_[ii*sz];

    if (asdfNull(vv)) {
      if (nn.nulls_.empty())
	nn.nulls_.assign(count, '\0');
      nn.nulls_[ii] = 1;
      if (isFloat)
	asdfStoreInt(dd, sz == 4 ? 0x7fc00000ULL : 0x7ff8000000000000ULL,
		     sz, 0);
      continue;
    }

    if (isFloat) {
      double ff;
      if (!asdfDouble(vv, &ff))
	return false;
      if (sz == 4) {
	float f4 = (float)ff;
	uint32_t r32;
	memcpy(&r32, &f4, 4);
	asdfStoreInt(dd, r32, 4, 0);
      }
      else {
	uint64_t r64;
	memcpy(&r64, &ff, 8);
	asdfStoreInt(dd, r64, 8, 0);
      }
      continue;
    }

    long long ll;
    int bb = isBool ? asdfBool(vv) : -1;
    if (bb >= 0)
      ll = bb;
    else if (!asdfInt(vv, &ll))
      return false;
    if (ll < lo || ll > hi)
      return false;
    asdfStoreInt(dd, (uint64_t)ll, sz, 0);
  }

  return true;
}

// Fills in an inline ndarray's shape, datatype and values. False when the
// node is not a well formed inline array; an array of a datatype that
// cannot load still succeeds, with its shape and datatype but no values,
// so that it is listed but refused by name.
bool asdfInline(const vector<FitsAsdfYamlNode>& nodes, int id,
		FitsAsdfNode& nn)
{
  int data = -1, type = -1, shape = -1;
  if (nodes[id].kind_ == 's')
    data = id;
  else {
    for (int i=id+1; i<nodes[id].next_; i=nodes[i].next_) {
      const string& key = nodes[i].label_;
      if (key == "data") {
	if (data >= 0)
	  return false;
	data = i;
      }
      else if (key == "datatype")
	type = i;
      else if (key == "shape")
	shape = i;
    }
  }
  if (data < 0 || nodes[data].kind_ != 's')
    return false;

  // shape: as written, or the nesting of the first element at each level
  nn.ndim_ = 0;
  if (shape >= 0) {
    if (nodes[shape].kind_ != 's')
      return false;
    for (int i=shape+1; i<nodes[shape].next_; i=nodes[i].next_) {
      long long dim;
      if (!asdfIndex(nodes[i], dim) || nn.ndim_ >= ASDF_MAXDIM)
	return false;
      nn.dim_[nn.ndim_++] = dim;
    }
  }
  else {
    for (int i=data; nodes[i].kind_ == 's'; i++) {
      long long dim = 0;
      for (int j=i+1; j<nodes[i].next_; j=nodes[j].next_)
	dim++;
      if (!dim || nn.ndim_ >= ASDF_MAXDIM)
	return false;
      nn.dim_[nn.ndim_++] = dim;
    }
  }
  if (nn.ndim_ == 0)
    return false;
  for (int i=0; i<nn.ndim_; i++)
    if (nn.dim_[i] <= 0)
      return false;

  vector<int> leaves;
  if (!asdfInlineLeaves(nodes, data, nn.dim_, nn.ndim_, 0, leaves))
    return false;

  // datatype: as written, or the narrowest of bool8/int64/float64 that
  // holds every value, as numpy itself would infer
  if (type >= 0) {
    if (nodes[type].kind_ != 'v' ||
	nodes[type].value_.find('\0') != string::npos)
      return false;
    nn.datatype_ = nodes[type].value_;
  }
  else {
    bool isBool = true, isInt = true;
    for (size_t ii=0; ii<leaves.size(); ii++) {
      const string& vv = nodes[leaves[ii]].value_;
      long long ll;
      double ff;
      if (asdfNull(vv))
	continue;
      if (asdfBool(vv) < 0)
	isBool = false;
      if (!asdfInt(vv, &ll)) {
	isInt = false;
	if (!asdfDouble(vv, &ff))
	  return false;
      }
    }
    nn.datatype_ = isBool ? "bool8" : isInt ? "int64" : "float64";
  }

  // the values are text, so a stated byteorder describes nothing here
  nn.source_ = -1;
  nn.big_ = 0;
  nn.unsupported_ &= ~ASDF_BYTEORDER;

  const char* target = asdfBitpix(nn.datatype_.c_str()) ?
    nn.datatype_.c_str() : asdfWiden(nn.datatype_.c_str());
  if (!target)
    return true;
  return asdfInlineEncode(nodes, leaves, nn.datatype_, target, nn);
}

bool FitsAsdfFile::enumNdarrays()
{
  vector<FitsAsdfYamlNode> nodes;
  if (!asdfYaml(tree_.data(), tree_.size(), nodes, error_))
    return false;

  for (int i=0; i<(int)nodes.size(); i++) {
    if (!nodes[i].ndarray_)
      continue;
    FitsAsdfNode nn;
    int source;
    if (!asdfArray(nodes, i, nn, source))
      continue;
    if (source < 0 && !asdfInline(nodes, i, nn))
      continue;

    // Slash separates components. The frame command uses brace-quoted
    // strings with no escape for a closing brace (tksao/frame/lex.L).
    for (int j=i; nodes[j].parent_ >= 0; j=nodes[j].parent_) {
      const string& key = nodes[j].label_;
      if (key.empty() || key.find_first_of("/}\\\r\n") != string::npos ||
          key.find('\0') != string::npos) {
        nn.path_.clear();
        break;
      }
      nn.path_ = nn.path_.empty() ? key : key + "/" + nn.path_;
    }
    if (!nn.path_.empty())
      nodes_.push_back(nn);
  }
  return true;
}

// ASDF's lz4 framing (see asdf/_compression.py upstream): the payload is
// a sequence of chunks, each preceded by its own 4 byte big endian
// compressed length, and each chunk itself carries a leading 4 byte
// little endian decoded size prefix - python-lz4's lz4.block convention.
static int asdfLz4(const char* src, size_t srcLen, char* dst, size_t dstLen,
		   string& err)
{
  size_t inAt = 0, outAt = 0;

  while (inAt < srcLen && outAt < dstLen) {
    if (inAt+4 > srcLen) {
      err = "truncated lz4 chunk length";
      return 0;
    }
    const unsigned char* pp = (const unsigned char*)src+inAt;
    size_t clen = ((size_t)pp[0]<<24) | ((size_t)pp[1]<<16) |
      ((size_t)pp[2]<<8) | (size_t)pp[3];
    inAt += 4;

    if (clen < 4 || inAt+clen > srcLen) {
      err = "truncated lz4 chunk";
      return 0;
    }

    const unsigned char* cc = (const unsigned char*)src+inAt;
    size_t want = (size_t)cc[0] | ((size_t)cc[1]<<8) |
      ((size_t)cc[2]<<16) | ((size_t)cc[3]<<24);
    // written as a subtraction so a huge `want' cannot wrap the sum
    if (want > dstLen-outAt) {
      err = "lz4 output exceeds block decoded size";
      return 0;
    }
    // LZ4_decompress_safe counts in int, so a chunk past INT_MAX would be
    // handed a negative length and read wildly out of bounds
    if (clen-4 > (size_t)INT_MAX || want > (size_t)INT_MAX) {
      err = "lz4 chunk too large";
      return 0;
    }

    int got = LZ4_decompress_safe((const char*)(cc+4), dst+outAt,
				  (int)(clen-4), (int)want);
    if (got < 0 || (size_t)got != want) {
      err = "lz4 decompress failed";
      return 0;
    }

    inAt += clen;
    outAt += want;
  }

  if (outAt != dstLen) {
    err = "short lz4 decompress";
    return 0;
  }
  return 1;
}

// An asdf bzp2 block payload is one plain bzip2 stream - unlike lz4,
// bzip2 has a stream format, so there is no chunk framing. The streaming
// API rather than BZ2_bzBuffToBuffDecompress because that one takes
// `unsigned int' lengths and cannot span concatenated streams; tolerating
// a concatenation costs one re-init and means a block from another writer
// is not silently truncated.
static int asdfBzp2(const char* src, size_t srcLen, char* dst, size_t dstLen,
		    string& err)
{
  bz_stream strm;
  memset(&strm, 0, sizeof(strm));
  if (BZ2_bzDecompressInit(&strm, 0, 0) != BZ_OK) {
    err = "bzip2 init failed";
    return 0;
  }

  size_t inAt = 0, outAt = 0;
  int done = 0;

  while (!done) {
    size_t inLeft = srcLen-inAt;
    size_t outLeft = dstLen-outAt;

    strm.next_in = (char*)src+inAt;
    strm.avail_in = inLeft > (size_t)UINT_MAX ? UINT_MAX : (unsigned)inLeft;
    strm.next_out = dst+outAt;
    strm.avail_out = outLeft > (size_t)UINT_MAX ? UINT_MAX : (unsigned)outLeft;

    unsigned inBefore = strm.avail_in, outBefore = strm.avail_out;
    int rc = BZ2_bzDecompress(&strm);

    inAt += inBefore - strm.avail_in;
    outAt += outBefore - strm.avail_out;

    if (rc == BZ_STREAM_END) {
      if (inAt >= srcLen || outAt >= dstLen) {
	done = 1;
      }
      else {
	// a concatenated stream follows
	BZ2_bzDecompressEnd(&strm);
	memset(&strm, 0, sizeof(strm));
	if (BZ2_bzDecompressInit(&strm, 0, 0) != BZ_OK) {
	  err = "bzip2 re-init failed";
	  done = 1;
	}
      }
      continue;
    }

    if (rc != BZ_OK) {
      err = "bzip2 decompress failed";
      break;
    }

    // BZ_OK means "not finished yet". If it also made no progress then
    // the payload disagrees with the header's decoded size.
    if (inBefore == strm.avail_in && outBefore == strm.avail_out) {
      err = outAt >= dstLen ? "bzip2 output exceeds block decoded size"
	: "truncated bzip2 stream";
      break;
    }
  }

  BZ2_bzDecompressEnd(&strm);

  if (err.empty() && outAt != dstLen)
    err = "short bzip2 decompress";

  return err.empty();
}

char* FitsAsdfFile::block(int source, size_t* size)
{
  *size = 0;

  if (source < 0 || source >= (int)blocks_.size()) {
    setError("block index %d out of range", source);
    return NULL;
  }

  long long off = blocks_[source];
  if (ASDF_SEEK(stream_, off, SEEK_SET)) {
    setError("unable to seek to block %d", source);
    return NULL;
  }

  unsigned char hh[6+ASDF_BLKHDR];
  if (fread(hh, 1, sizeof(hh), stream_) != sizeof(hh) ||
      memcmp(hh, ASDF_BLK, 4)) {
    setError("no binary block at offset %lld", off);
    return NULL;
  }

  unsigned hdrsize = asdfBE16(hh+4);
  char comp[5];
  memcpy(comp, hh+6+4, 4);
  comp[4] = '\0';
  for (int ii=0; ii<4; ii++)
    if (comp[ii] == '\0' || comp[ii] == ' ')
      comp[ii] = '\0';

  unsigned long long used = asdfBE64(hh+6+16);
  unsigned long long decoded = asdfBE64(hh+6+24);

  if (!decoded) {
    setError("block %d is empty", source);
    return NULL;
  }

  // Both sizes come straight off disk, so a malformed or hostile file can
  // put anything in them. Every use below - the end-of-file test, two
  // allocations, and the codec calls - has to be safe for the whole 64 bit
  // range rather than trusting them to be sane.
  long long payload = off + 6 + (long long)hdrsize;
  if (payload > fileSize_ || used > (unsigned long long)(fileSize_-payload)) {
    setError("block %d runs past the end of the file", source);
    return NULL;
  }
  // `decoded' is not bounded by the file - that is the point of
  // compression - so it only has to be addressable here, and the
  // allocation below reports failure rather than throwing.
  if (decoded > (unsigned long long)SIZE_MAX) {
    setError("block %d declares %llu bytes, more than this build can "
	     "address", source, decoded);
    return NULL;
  }
  if (ASDF_SEEK(stream_, payload, SEEK_SET)) {
    setError("unable to seek to block %d payload", source);
    return NULL;
  }

  char* dst = new (std::nothrow) char[(size_t)decoded];
  if (!dst) {
    setError("unable to allocate %llu bytes for block %d", decoded, source);
    return NULL;
  }

  if (!*comp) {
    // uncompressed: the payload *is* the array
    if (used < decoded || fread(dst, 1, (size_t)decoded, stream_) != decoded) {
      delete [] dst;
      setError("truncated block %d", source);
      return NULL;
    }
    *size = (size_t)decoded;
    return dst;
  }

  char* src = new (std::nothrow) char[(size_t)used];
  if (!src) {
    delete [] dst;
    setError("unable to allocate %llu bytes for block %d", used, source);
    return NULL;
  }
  if (fread(src, 1, (size_t)used, stream_) != used) {
    delete [] src;
    delete [] dst;
    setError("truncated block %d", source);
    return NULL;
  }

  string err;
  int ok = 0;

  if (!strcmp(comp,"zlib")) {
    // zlib counts in uLong, which is `unsigned long' - 32 bits on Windows,
    // so this is a real truncation risk there and not a theoretical one
    if (used > (unsigned long long)ULONG_MAX ||
	decoded > (unsigned long long)ULONG_MAX)
      err = "block too large for zlib";
    else {
      uLongf dlen = (uLongf)decoded;
      int rc = uncompress((Bytef*)dst, &dlen, (const Bytef*)src, (uLong)used);
      if (rc != Z_OK)
	err = "zlib decompress failed";
      else if (dlen != (uLongf)decoded)
	err = "short zlib decompress";
      else
	ok = 1;
    }
  }
  else if (!strcmp(comp,"lz4"))
    ok = asdfLz4(src, (size_t)used, dst, (size_t)decoded, err);
  else if (!strcmp(comp,"bzp2"))
    ok = asdfBzp2(src, (size_t)used, dst, (size_t)decoded, err);
  else
    err = string("unsupported block compression: ") + comp;

  delete [] src;

  if (!ok) {
    delete [] dst;
    setError("%s", err.c_str());
    return NULL;
  }

  *size = (size_t)decoded;
  return dst;
}

// Bytes per element of an asdf/numpy datatype, or 0 if unknown.
static int asdfElemSize(const string& dt)
{
  if (dt == "int8" || dt == "uint8" || dt == "bool8")
    return 1;
  if (dt == "int16" || dt == "uint16" || dt == "float16")
    return 2;
  if (dt == "int32" || dt == "uint32" || dt == "float32")
    return 4;
  if (dt == "int64" || dt == "uint64" || dt == "float64" ||
      dt == "complex64")
    return 8;
  if (dt == "complex128")
    return 16;
  return 0;
}

// Copies a numpy view out of its block into a packed row major buffer.
//
// Every quantity here comes off disk, so the reachable byte range is
// established before anything is copied: the lowest and highest element
// addresses the view can touch must both lie inside the block. Each
// axis's extent (dim-1)*|stride| is bounded by the block length before
// it is formed, so no product or sum below can overflow. A zero stride
// (a broadcast axis) is legal and simply repeats elements.
char* FitsAsdfFile::view(const FitsAsdfNode* nn, const char* buf,
			 size_t len, size_t* size)
{
  *size = 0;
  const char* path = nn->path_.c_str();

  int es = asdfElemSize(nn->datatype_);
  if (!es) {
    setError("unsupported ndarray datatype %s", nn->datatype_.c_str());
    return NULL;
  }
  int nd = nn->ndim_;
  if (nd <= 0 || nd > ASDF_MAXDIM) {
    setError("unsupported ndarray rank %s", path);
    return NULL;
  }
  for (int ii=0; ii<nd; ii++)
    if (nn->dim_[ii] <= 0) {
      setError("unsupported ndarray shape %s", path);
      return NULL;
    }

  long long blen = (long long)len;
  if (nn->offset_ < 0 || nn->offset_ > blen) {
    setError("ndarray offset is past the end of its block %s", path);
    return NULL;
  }

  // strides as written, or packed row major ones from the shape
  long long st[ASDF_MAXDIM];
  if (nn->nstrides_ == nd) {
    for (int ii=0; ii<nd; ii++)
      st[ii] = nn->strides_[ii];
  }
  else {
    st[nd-1] = es;
    for (int ii=nd-2; ii>=0; ii--)
      st[ii] = st[ii+1] > blen/nn->dim_[ii+1] ? blen+1 :
	st[ii+1]*nn->dim_[ii+1];
  }

  long long lo = nn->offset_, hi = nn->offset_;
  for (int ii=0; ii<nd; ii++) {
    long long dd = nn->dim_[ii]-1;
    long long ss = st[ii];
    if (!dd || !ss)
      continue;
    long long as = ss < 0 ? -ss : ss;
    if (ss == LLONG_MIN || as > blen || dd > blen/as) {
      setError("ndarray view runs outside its block %s", path);
      return NULL;
    }
    if (ss < 0)
      lo -= dd*as;
    else
      hi += dd*as;
  }
  if (lo < 0 || hi > blen-es) {
    setError("ndarray view runs outside its block %s", path);
    return NULL;
  }

  size_t count = 1;
  for (int ii=0; ii<nd; ii++) {
    if ((unsigned long long)nn->dim_[ii] > SIZE_MAX/count/es) {
      setError("ndarray is too large to address %s", path);
      return NULL;
    }
    count *= (size_t)nn->dim_[ii];
  }

  char* out = new (std::nothrow) char[count*es];
  if (!out) {
    setError("unable to allocate ndarray %s", path);
    return NULL;
  }

  // Rows whose elements are adjacent are copied whole; otherwise one
  // element at a time. The innermost loop is the only one that varies.
  int inner = nd-1;
  size_t run = (size_t)es;
  long long nrun = nn->dim_[inner];
  long long step = st[inner];
  if (step == es) {
    run = (size_t)(nrun*es);
    nrun = 1;
  }

  long long idx[ASDF_MAXDIM] = {0};
  long long addr = nn->offset_;
  char* dst = out;
  size_t total = count*es;
  while (dst < out+total) {
    long long aa = addr;
    for (long long jj=0; jj<nrun; jj++, aa+=step, dst+=run)
      memcpy(dst, buf+aa, run);

    // advance the outer axes, odometer style
    int kk = inner-1;
    for (; kk>=0; kk--) {
      if (++idx[kk] < nn->dim_[kk]) {
	addr += st[kk];
	break;
      }
      addr -= (nn->dim_[kk]-1)*st[kk];
      idx[kk] = 0;
    }
    if (kk < 0)
      break;
  }

  *size = total;
  return out;
}

char* FitsAsdfFile::data(const FitsAsdfNode* nn, size_t* size)
{
  if (nn->source_ >= 0) {
    char* buf = block(nn->source_, size);
    if (!buf || !nn->view_)
      return buf;
    char* out = view(nn, buf, *size, size);
    delete [] buf;
    return out;
  }

  *size = 0;
  if (nn->inline_.empty()) {
    setError("no inline data for ndarray %s", nn->path_.c_str());
    return NULL;
  }
  char* dst = new (std::nothrow) char[nn->inline_.size()];
  if (!dst) {
    setError("unable to allocate inline ndarray %s", nn->path_.c_str());
    return NULL;
  }
  memcpy(dst, nn->inline_.data(), nn->inline_.size());
  *size = nn->inline_.size();
  return dst;
}

// -------------------------------------------------------------- widening

// The widenings asdfWiden names, done here because they are far too slow
// over 16.7M elements in Tcl. Output is little endian regardless of the
// input's byteorder, so the caller sets LITTLE rather than tracking it.

static uint32_t asdfHalfToFloatBits(uint16_t hh)
{
  uint32_t sign = (uint32_t)(hh >> 15) << 31;
  uint32_t exp = (uint32_t)((hh >> 10) & 0x1f);
  uint32_t mant = (uint32_t)(hh & 0x3ff);

  // inf / nan: exponent all ones is preserved as such
  if (exp == 0x1f)
    return sign | 0x7f800000u | (mant << 13);

  // normalized: rebias 15 -> 127, mantissa 10 bits -> 23
  if (exp)
    return sign | ((exp + 112u) << 23) | (mant << 13);

  // zero
  if (!mant)
    return sign;

  // subnormal half, which is a *normalized* float. With p the index of
  // the high set bit of mant, the value is 2^(p-24) * (1 + r/2^p), so the
  // float exponent is p+103 and the mantissa is r shifted up to 23 bits.
  int pp = 9;
  while (!(mant & (1u << pp)))
    pp--;
  uint32_t rr = mant & ((1u << pp) - 1);

  return sign | ((uint32_t)(pp + 103) << 23) | (rr << (23 - pp));
}

static char* asdfWidenBuffer(const char* src, size_t srcLen,
			     const char* from, const char* to, int big,
			     size_t* outLen, string& err)
{
  int srcSize, dstSize;
  if (!strcmp(from,"int8") && !strcmp(to,"int16")) {
    srcSize = 1;
    dstSize = 2;
  }
  else if (!strcmp(from,"float16") && !strcmp(to,"float32")) {
    srcSize = 2;
    dstSize = 4;
  }
  else if (!strcmp(from,"uint32") && !strcmp(to,"int64")) {
    srcSize = 4;
    dstSize = 8;
  }
  else {
    err = string("unsupported conversion ") + from + " -> " + to;
    return NULL;
  }

  if (srcLen % srcSize) {
    err = string("buffer length is not a multiple of the ") + from +
      " element size";
    return NULL;
  }

  size_t nn = srcLen/srcSize;
  if (nn > SIZE_MAX/dstSize) {
    err = "widened array is too large to address";
    return NULL;
  }
  char* dst = new (std::nothrow) char[nn*dstSize];
  if (!dst) {
    err = "unable to allocate widened array";
    return NULL;
  }

  for (size_t ii=0; ii<nn; ii++) {
    const unsigned char* ss = (const unsigned char*)src + ii*srcSize;
    unsigned char* dd = (unsigned char*)dst + ii*dstSize;

    if (srcSize == 1) {
      dd[0] = ss[0];
      dd[1] = (ss[0] & 0x80) ? 0xff : 0; // sign extend, little endian
    }
    else if (srcSize == 2) {
      uint16_t hh = big ? (uint16_t)((ss[0]<<8) | ss[1])
	: (uint16_t)((ss[1]<<8) | ss[0]);
      uint32_t bits = asdfHalfToFloatBits(hh);
      dd[0] = (unsigned char)(bits);
      dd[1] = (unsigned char)(bits >> 8);
      dd[2] = (unsigned char)(bits >> 16);
      dd[3] = (unsigned char)(bits >> 24);
    }
    else {
      uint32_t uu = big
	? ((uint32_t)ss[0]<<24) | ((uint32_t)ss[1]<<16) |
	  ((uint32_t)ss[2]<<8) | (uint32_t)ss[3]
	: ((uint32_t)ss[3]<<24) | ((uint32_t)ss[2]<<16) |
	  ((uint32_t)ss[1]<<8) | (uint32_t)ss[0];
      uint64_t vv = (uint64_t)uu;
      for (int bb=0; bb<8; bb++)
	dd[bb] = (unsigned char)(vv >> (8*bb));
    }
  }

  *outLen = nn*dstSize;
  return dst;
}

// ------------------------------------------------------------------ mask
//
// asdf represents a numpy masked array as an explicit boolean `mask'
// ndarray beside the data; the core/ndarray schema also allows a scalar
// `mask', which "is used to represent missing values" - the FITS BLANK
// convention exactly. Both are mapped onto what FITS already does, so
// DS9's existing machinery does the work with nothing promoted to float:
//
//   integer data -> a BLANK sentinel value. FitsData keeps the native
//                   integer storage and substitutes NAN only at the
//                   getValueFloat() boundary, while minmax skips blank
//                   pixels (tksao/frame/fitsdata.C).
//   float data   -> NaN written into the masked pixels, which is the FITS
//                   convention for float nulls and costs nothing since
//                   the data is already floating point.
//
// Scalar matching is exact, deliberately unlike numpy's
// ma.masked_values() (rtol=1e-5): a fill value is stored exactly in
// practice, and exact equality is both predictable and what FITS BLANK
// means. A scalar mask of NaN means "NaN values are missing", so the test
// is isnan() rather than equality, the same way asdf's own reader does it.

static int64_t asdfLoadInt(const unsigned char* pp, int sz, int isSigned,
			   int big)
{
  uint64_t uu = 0;
  for (int ii=0; ii<sz; ii++) {
    unsigned char bb = big ? pp[ii] : pp[sz-1-ii];
    uu = (uu << 8) | bb;
  }

  if (isSigned && sz < 8) {
    uint64_t sign = (uint64_t)1 << (sz*8-1);
    if (uu & sign)
      uu |= ~((sign << 1) - 1);
  }

  return (int64_t)uu;
}

static void asdfStoreInt(unsigned char* dd, uint64_t uu, int sz, int big)
{
  for (int bb=0; bb<sz; bb++) {
    unsigned char cc = (unsigned char)(uu >> (8*bb));
    if (big)
      dd[sz-1-bb] = cc;
    else
      dd[bb] = cc;
  }
}

// Resolves a mask, rewriting `data' in place and in its own byteorder.
// Returns 1 when something was masked, 0 when nothing was (or the mask
// cannot be represented - the caller then loads the array unchanged).
// *hasBlank/*blank carry the BLANK keyword for an integer type.
static int asdfApplyMask(char* data, size_t dataLen, const char* datatype,
			 int big, const char* mask, size_t maskLen,
			 int haveScalar, double scalar,
			 int* hasBlank, long long* blank, string& err)
{
  *hasBlank = 0;
  *blank = 0;

  int sz, isFloat, isSigned = 0;
  int64_t tmin = 0, tmax = 0;

  // Only the datatypes with a real FITS BITPIX are eligible. That
  // excludes uint16 (it would need FITS's BZERO unsigned offset
  // convention) and the widened types - those load without nulls rather
  // than as if they had none.
  if (!strcmp(datatype,"uint8")) {
    sz = 1; isFloat = 0; isSigned = 0; tmin = 0; tmax = 255;
  }
  else if (!strcmp(datatype,"int16")) {
    sz = 2; isFloat = 0; isSigned = 1; tmin = -32768; tmax = 32767;
  }
  else if (!strcmp(datatype,"int32")) {
    sz = 4; isFloat = 0; isSigned = 1;
    tmin = -2147483648LL; tmax = 2147483647LL;
  }
  else if (!strcmp(datatype,"int64")) {
    // Not INT64_MIN/MAX. tmin/tmax are only ever used as BLANK candidates
    // (and to ask whether an unmasked pixel already holds one), and FITS
    // carries BLANK as an int the whole way down - FitsImageHDU::blank_
    // and FitsData::blank_ are both int - so a wider sentinel would be
    // truncated on the way in and then stop comparing equal to the very
    // pixels it was chosen to mark. For every other type here the full
    // range already fits, so this is the only one that has to be clamped.
    sz = 8; isFloat = 0; isSigned = 1; tmin = INT_MIN; tmax = INT_MAX;
  }
  else if (!strcmp(datatype,"float32")) {
    sz = 4; isFloat = 1;
  }
  else if (!strcmp(datatype,"float64")) {
    sz = 8; isFloat = 1;
  }
  else
    return 0;

  if (dataLen % sz)
    return 0;
  size_t nn = dataLen/sz;

  // The mask must be broadcastable to the data's shape. Only the
  // degenerate cases are accepted: one element per pixel, or a single
  // element covering everything. Anything else is refused rather than
  // guessed at, since a wrong partial broadcast would mismark real
  // pixels.
  if (mask && maskLen != nn && maskLen != 1) {
    err = "mask is not broadcastable to the array's shape";
    return 0;
  }

  int scalarIsNan = haveScalar && scalar != scalar;
  int64_t iscalar = haveScalar ? (int64_t)scalar : 0;
  int rewrite = 0;

  if (!isFloat) {
    int64_t common = 0;
    size_t nmasked = 0;
    int uniq = 1, minUsed = 0, maxUsed = 0;

    for (size_t ii=0; ii<nn; ii++) {
      int64_t vv = asdfLoadInt((const unsigned char*)data+ii*sz, sz,
			       isSigned, big);
      int mm = mask ? (maskLen == 1 ? mask[0] : mask[ii]) != 0
	: (vv == iscalar);
      if (mm) {
	if (!nmasked)
	  common = vv;
	else if (vv != common)
	  uniq = 0;
	nmasked++;
      }
      else {
	if (vv == tmin) minUsed = 1;
	if (vv == tmax) maxUsed = 1;
      }
    }

    if (!nmasked)
      return 0;

    if (haveScalar) {
      // a scalar mask names the sentinel outright, so there is nothing to
      // choose and nothing to rewrite - but it still has to be a value
      // FITS can carry, and there is no second choice available if it is
      // not, since rewriting the pixels would discard what the file said
      if (iscalar < INT_MIN || iscalar > INT_MAX) {
	err = "scalar mask value is outside the FITS BLANK range";
	return 0;
      }
      *blank = iscalar;
      *hasBlank = 1;
    }
    else {
      // Can the masked pixels' own value serve as BLANK? Only if they all
      // share one value and no unmasked pixel also carries it.
      int commonUsed = 0;
      if (uniq && mask) {
	for (size_t ii=0; ii<nn; ii++) {
	  if ((maskLen == 1 ? mask[0] : mask[ii]) != 0)
	    continue;
	  if (asdfLoadInt((const unsigned char*)data+ii*sz, sz,
			  isSigned, big) == common) {
	    commonUsed = 1;
	    break;
	  }
	}
      }

      // The masked pixels' own value is the first choice - it needs no
      // rewrite - but only if FITS can hold it; otherwise fall through to
      // the candidates, which are in range by construction.
      if (uniq && !commonUsed && common >= INT_MIN && common <= INT_MAX)
	*blank = common;
      else {
	int64_t c0 = isSigned ? tmin : tmax;
	int64_t c1 = isSigned ? tmax : tmin;
	int u0 = isSigned ? minUsed : maxUsed;
	int u1 = isSigned ? maxUsed : minUsed;

	if (!u0)
	  *blank = c0;
	else if (!u1)
	  *blank = c1;
	else {
	  err = "no unused value available for BLANK";
	  return 0;
	}
	rewrite = 1;
      }
      *hasBlank = 1;
    }
  }

  // second pass: mark the masked pixels
  size_t nout = 0;
  for (size_t ii=0; ii<nn; ii++) {
    unsigned char* dd = (unsigned char*)data + ii*sz;

    int mm;
    if (mask)
      mm = (maskLen == 1 ? mask[0] : mask[ii]) != 0;
    else if (isFloat) {
      uint64_t raw = 0;
      for (int bb=0; bb<sz; bb++) {
	unsigned char cc = big ? dd[bb] : dd[sz-1-bb];
	raw = (raw << 8) | cc;
      }
      if (sz == 4) {
	float ff;
	uint32_t r32 = (uint32_t)raw;
	memcpy(&ff, &r32, 4);
	mm = scalarIsNan ? (ff != ff) : (ff == (float)scalar);
      }
      else {
	double ff;
	memcpy(&ff, &raw, 8);
	mm = scalarIsNan ? (ff != ff) : (ff == scalar);
      }
    }
    else
      mm = asdfLoadInt(dd, sz, isSigned, big) == iscalar;

    if (!mm)
      continue;
    nout++;

    if (isFloat)
      asdfStoreInt(dd, sz == 4 ? 0x7fc00000ULL : 0x7ff8000000000000ULL,
		   sz, big);
    else if (rewrite)
      asdfStoreInt(dd, (uint64_t)*blank, sz, big);
  }

  if (!nout) {
    *hasBlank = 0;
    *blank = 0;
    return 0;
  }

  return 1;
}

// -------------------------------------------------------------- FitsAsdf

FitsAsdf::FitsAsdf(const char* fn, const char* path)
{
  asdf_ = NULL;

  // the ordinary fitsy name/extension/section parse, so an ASDF file can
  // still be named with a block or section spec
  parse(fn);
  if (!valid_)
    return;
  valid_ = 0;

  if (!pName_) {
    asdfError_ = "no file name";
    return;
  }

  asdf_ = new FitsAsdfFile(pName_);
  if (!asdf_->isValid()) {
    asdfError_ = asdf_->error() ? asdf_->error() : "unable to read";
    return;
  }

  if (!build(path && *path ? path : "roman/data"))
    return;

  valid_ = 1;
}

FitsAsdf::~FitsAsdf()
{
  if (data_)
    delete [] (char*)data_;

  if (asdf_)
    delete asdf_;
}

// ------------------------------------------------------------ FitsAsdfNext

FitsAsdfNext::FitsAsdfNext(FitsFile* prev)
{
  primary_ = prev->primary();
  managePrimary_ = 0;

  head_ = prev->head();
  manageHead_ = 0;

  FitsImageHDU* hdu = head_ ? (FitsImageHDU*)head_->hdu() : NULL;
  if (!hdu)
    return;

  data_ = (char*)prev->data() + hdu->imgbytes();
  dataSize_ = 0;
  dataSkip_ = 0;

  ext_ = prev->ext();
  inherit_ = prev->inherit();
  byteswap_ = prev->byteswap();
  endian_ = prev->endian();

  pcoord_ = prev->pcoord();
  pxvalid_ = prev->pxvalid();
  pxmin_ = prev->pxmin();
  pxmax_ = prev->pxmax();
  pyvalid_ = prev->pyvalid();
  pymin_ = prev->pymin();
  pymax_ = prev->pymax();
  pzvalid_ = prev->pzvalid();
  pzmin_ = prev->pzmin();
  pzmax_ = prev->pzmax();
  pbvalid_ = prev->pbvalid();
  pblock_ = prev->pblock();

  valid_ = 1;
}

int FitsAsdf::build(const char* path)
{
  const FitsAsdfNode* nn = asdf_->find(path);
  if (!nn) {
    asdfError_ = string("could not find ndarray ") + path;
    return 0;
  }

  if (nn->unsupported_ & ASDF_BYTEORDER) {
    asdfError_ = string("missing or invalid byteorder for ndarray ") + path;
    return 0;
  }
  if (nn->unsupported_ & (ASDF_STRIDES|ASDF_OFFSET)) {
    asdfError_ = string("unsupported ndarray view ") + path;
    return 0;
  }

  // ASDF/numpy shape is row major, fastest varying axis last; a FITS
  // header wants NAXIS1 first. Rank 3 loads as a data cube, which covers
  // roman/amp33 ([10,4096,128]) and the border_ref_pix_* set. Anything
  // else is refused rather than silently truncated.
  if (nn->ndim_ != 2 && nn->ndim_ != 3) {
    asdfError_ = string("unsupported ndarray rank ") + path;
    return 0;
  }

  // fitsy carries its dimensions as int, so a dimension that does not fit
  // is refused rather than truncated into a plausible looking shape
  for (int ii=0; ii<nn->ndim_; ii++) {
    if (nn->dim_[ii] <= 0 || nn->dim_[ii] > INT_MAX) {
      asdfError_ = string("unsupported ndarray shape ") + path;
      return 0;
    }
  }

  int xdim, ydim, zdim = 1;
  if (nn->ndim_ == 2) {
    ydim = (int)nn->dim_[0];
    xdim = (int)nn->dim_[1];
  }
  else {
    zdim = (int)nn->dim_[0];
    ydim = (int)nn->dim_[1];
    xdim = (int)nn->dim_[2];
  }

  const char* datatype = nn->datatype_.c_str();
  const char* widen = NULL;
  int bitpix = asdfBitpix(datatype);
  if (!bitpix) {
    widen = asdfWiden(datatype);
    if (!widen) {
      asdfError_ = string("unsupported ndarray datatype ") + datatype;
      return 0;
    }
    bitpix = asdfBitpix(widen);
  }

  size_t len = 0;
  char* buf = asdf_->data(nn, &len);
  if (!buf) {
    asdfError_ = asdf_->error() ? asdf_->error() : "unable to read block";
    return 0;
  }

  int big = nn->big_;

  // inline values were decoded straight into the widened type
  if (widen && nn->source_ >= 0) {
    string err;
    size_t wlen = 0;
    char* wide = asdfWidenBuffer(buf, len, datatype, widen, big, &wlen, err);
    delete [] buf;
    if (!wide) {
      asdfError_ = err;
      return 0;
    }
    buf = wide;
    len = wlen;
    // the widened buffer is written little endian whatever it was read as
    big = 0;
  }

  // The block may have decompressed short of what the shape declares.
  // Checked here because nothing below ever checks the buffer against the
  // dimensions: a short block would otherwise render as real pixels
  // followed by whatever memory follows.
  //
  // Computed with a division test rather than a bare product: each
  // dimension is separately allowed up to INT_MAX above, so three of them
  // times the pixel size overflows size_t easily, and a wrapped `want'
  // turns this check into the opposite of what it is for - a tiny buffer
  // would sail through it.
  size_t psize = (size_t)(abs(bitpix)/8);
  size_t want = psize;
  int dims[3] = {xdim, ydim, zdim};
  for (int ii=0; ii<3; ii++) {
    if (want > SIZE_MAX/(size_t)dims[ii]) {
      delete [] buf;
      asdfError_ = string("ndarray is too large to address ") + path;
      return 0;
    }
    want *= (size_t)dims[ii];
  }

  if (len < want) {
    delete [] buf;
    asdfError_ = string("block too short for declared shape ") + path;
    return 0;
  }

  // A mask is resolved for a plain 2-d array of a directly representable
  // datatype only. A widened one is excluded because its BITPIX is no
  // longer the datatype the mask was written against, and a cube because
  // FITS BLANK is per-file rather than per-plane and no sample file has
  // one.
  int hasBlank = 0;
  long long blank = 0;

  if (nn->ndim_ == 2 && !widen) {
    const FitsAsdfNode* mn =
      asdf_->find((nn->path_ + "/mask").c_str());

    char* mask = NULL;
    size_t maskLen = 0;

    if (mn && !mn->unsupported_) {
      bool single = mn->ndim_ <= ASDF_MAXDIM;
      for (int i=0; single && i<mn->ndim_; i++)
        single = mn->dim_[i] == 1;
      bool same = mn->ndim_ == 2 && mn->dim_[0] == ydim && mn->dim_[1] == xdim;
      if ((!single && !same) ||
          (mn->datatype_ != "bool8" && mn->datatype_ != "uint8")) {
        internalError("Warning: ASDF: incompatible mask shape or type, loading without null values");
      }
      else if (!(mask = asdf_->data(mn, &maskLen))) {
	// Not fatal - the pixels are fine and the array loads without
	// nulls - but not silent either, or a corrupt mask block looks
	// exactly like a file that simply has no mask. The Tcl side warns
	// about masks it can see are unsupported from the tree alone; only
	// here can a *runtime* failure be reported. Same channel and same
	// "Warning:" prefix convention as fitsimage.C's no-inverse notice.
	string mm = string("Warning: ASDF: unreadable mask block, loading "
			   "without null values: ") +
	  (asdf_->error() ? asdf_->error() : "unknown");
	internalError(mm.c_str());
      }
      else if (maskLen != (single ? 1 : (size_t)xdim*ydim)) {
        delete [] mask;
        mask = NULL;
        internalError("Warning: ASDF: wrong mask length, loading without null values");
      }
    }
    // null elements of an inline array, when nothing else names a mask
    else if (!mn && !nn->hasMaskScalar_ && !nn->nulls_.empty()) {
      maskLen = nn->nulls_.size();
      mask = new (std::nothrow) char[maskLen];
      if (mask)
	memcpy(mask, nn->nulls_.data(), maskLen);
    }

    if (mask || nn->hasMaskScalar_) {
      string err;
      asdfApplyMask(buf, want, datatype, big, mask, maskLen,
		    mask ? 0 : nn->hasMaskScalar_, nn->maskScalar_,
		    &hasBlank, &blank, err);
      if (!err.empty()) {
	string mm = string("Warning: ASDF: ") + err +
	  ", loading without null values";
	internalError(mm.c_str());
      }
    }

    if (mask)
      delete [] mask;
  }

  pWidth_ = xdim;
  pHeight_ = ydim;
  pDepth_ = zdim;
  pBitpix_ = bitpix;
  pSkip_ = 0;
  pArch_ = big ? BIG : LITTLE;
  pEncoding_ = RAW;

  if (!validParams()) {
    delete [] buf;
    asdfError_ = string("unsupported ndarray shape or datatype ") + path;
    return 0;
  }

  head_ = new FitsHead(pWidth_, pHeight_, pDepth_, pBitpix_);
  if (!head_->isValid()) {
    delete [] buf;
    delete head_;
    head_ = NULL;
    asdfError_ = "unable to build a header";
    return 0;
  }
  manageHead_ = 1;

  // BLANK is the whole reason this path builds its own header rather than
  // going through the array loader: fitsy's array spec grammar has no
  // such keyword, so an in-memory FITS file used to be synthesized just
  // to carry one.
  if (hasBlank && pBitpix_ > 0) {
    head_->appendInteger("BLANK", (int)blank, "Null pixel value");
    head_->updateHDU();
  }

  data_ = buf;
  dataSize_ = len;
  dataSkip_ = 0;

  setByteSwap();

  return 1;
}

// ------------------------------------------------------------ GWCS (T-A)
//
// The array's GWCS as AST-ready text, built here so FitsImageAsdf can set
// it before the image is first built (see asdfWcs in asdf.h). A port of
// what ds9/library/asdf.tcl used to do after the load: same keys, same
// text surgery, same outcomes. Text based on purpose, like the Tcl it
// replaces, so the documents AST sees are unchanged.

static string asdfKeySubtree(const string& tree, const string& key,
			     const string& indent)
{
  string marker = "\n" + indent + key + ":";
  size_t start = tree.find(marker);
  if (start == string::npos)
    return "";
  size_t bodyStart = start + 1;

  // ends at the next key at this indent
  size_t bodyEnd = tree.size();
  for (size_t pp = tree.find('\n', bodyStart); pp != string::npos;
       pp = tree.find('\n', pp+1)) {
    if (tree.compare(pp+1, indent.size(), indent))
      continue;
    size_t kk = pp + 1 + indent.size();
    if (kk >= tree.size() ||
	!(isalpha((unsigned char)tree[kk]) || tree[kk] == '_'))
      continue;
    while (kk < tree.size() &&
	   (isalnum((unsigned char)tree[kk]) || tree[kk] == '_'))
      kk++;
    if (kk < tree.size() && tree[kk] == ':') {
      bodyEnd = pp;
      break;
    }
  }

  string sub = tree.substr(bodyStart, bodyEnd - bodyStart);
  while (!sub.empty() && isspace((unsigned char)sub.back()))
    sub.pop_back();
  if (sub.size() >= 3 && !sub.compare(sub.size()-3, 3, "...")) {
    sub.erase(sub.size()-3);
    while (!sub.empty() && isspace((unsigned char)sub.back()))
      sub.pop_back();
  }

  // dedent by indent
  string out;
  size_t pos = 0;
  while (pos <= sub.size()) {
    size_t nl = sub.find('\n', pos);
    string line = sub.substr(pos, nl == string::npos ? string::npos : nl-pos);
    if (!line.compare(0, indent.size(), indent))
      line.erase(0, indent.size());
    out += line;
    out += '\n';
    if (nl == string::npos)
      break;
    pos = nl + 1;
  }
  return out;
}

static string asdfWrapBareTransform(const string& sub)
{
  size_t colon = sub.find(':');
  string val = sub.substr(colon == string::npos ? 0 : colon+1);
  size_t ff = val.find_first_not_of(" \t\n\r");
  val = ff == string::npos ? "" : val.substr(ff);
  while (!val.empty() && val.back() == '\n')
    val.pop_back();

  string re;
  size_t pos = 0;
  int first = 1;
  while (1) {
    size_t nl = val.find('\n', pos);
    string line = val.substr(pos, nl == string::npos ? string::npos : nl-pos);
    if (first)
      re += line;
    else {
      re += '\n';
      if (line.find_first_not_of(" \t\r") != string::npos)
	re += "    ";
      re += line;
    }
    first = 0;
    if (nl == string::npos)
      break;
    pos = nl + 1;
  }

  return string("wcs: !<tag:stsci.edu:gwcs/wcs-1.4.0>\n"
		"  name: distortion_shell\n"
		"  steps:\n"
		"  - !<tag:stsci.edu:gwcs/step-1.3.0>\n"
		"    frame: !<tag:stsci.edu:gwcs/frame2d-1.2.0>\n"
		"      axes_names: [x, y]\n"
		"      axes_order: [0, 1]\n"
		"      axis_physical_types: [\"custom:x\", \"custom:y\"]\n"
		"      name: detector\n"
		"      unit: [!unit/unit-1.0.0 pixel, !unit/unit-1.0.0 pixel]\n"
		"    transform: ") + re + "\n" +
    "  - !<tag:stsci.edu:gwcs/step-1.3.0>\n"
    "    frame: !<tag:stsci.edu:gwcs/frame2d-1.2.0>\n"
    "      axes_names: [v2, v3]\n"
    "      axes_order: [0, 1]\n"
    "      axis_physical_types: [\"custom:v2\", \"custom:v3\"]\n"
    "      name: output\n"
    "      unit: [!unit/unit-1.0.0 arcsec, !unit/unit-1.0.0 arcsec]\n";
}

// One decoded value as a YAML 1.1 number: a float needs a '.', or YAML
// 1.1 - and so AST - reads it as a string and silently uses 0. Tcl's
// 6e-05 did exactly that to block-stored polynomial coefficients
// (Tests/mosaicwcs/tile1_blocks.asdf is the regression check).
static string asdfYamlNum(double vv, int isfloat, int digits)
{
  if (isnan(vv))
    return ".nan";
  if (isinf(vv))
    return vv < 0 ? "-.inf" : ".inf";
  char buf[64];
  if (!isfloat) {
    snprintf(buf, sizeof(buf), "%.0f", vv);
    return buf;
  }
  snprintf(buf, sizeof(buf), "%.*g", digits, vv);
  string ss = buf;
  if (ss.find_first_of(".") == string::npos) {
    size_t ee = ss.find_first_of("eE");
    if (ee == string::npos)
      ss += ".0";
    else
      ss.insert(ee, ".0");
  }
  return ss;
}

static string asdfNest(const vector<string>& vals, size_t off,
		       const long long* dim, int ndim)
{
  string out = "[";
  if (ndim == 1) {
    for (long long ii=0; ii<dim[0]; ii++) {
      if (ii)
	out += ", ";
      out += vals[off+ii];
    }
  }
  else {
    long long step = 1;
    for (int jj=1; jj<ndim; jj++)
      step *= dim[jj];
    for (long long ii=0; ii<dim[0]; ii++) {
      if (ii)
	out += ", ";
      out += asdfNest(vals, off+ii*step, dim+1, ndim-1);
    }
  }
  return out + "]";
}

// Decode one block-stored coefficient array into YAML number strings.
static bool asdfDecode(const char* buf, size_t size, const FitsAsdfNode& aa,
		       long long nn, vector<string>& vals, string& err)
{
  const string& dt = aa.datatype_;
  int sz = 0, isfloat = 0, issigned = 1;
  if (dt == "float64") {sz = 8; isfloat = 1;}
  else if (dt == "float32") {sz = 4; isfloat = 1;}
  else if (dt == "int64") sz = 8;
  else if (dt == "uint64") {sz = 8; issigned = 0;}
  else if (dt == "int32") sz = 4;
  else if (dt == "uint32") {sz = 4; issigned = 0;}
  else if (dt == "int16") sz = 2;
  else if (dt == "uint16") {sz = 2; issigned = 0;}
  else if (dt == "int8") sz = 1;
  else if (dt == "uint8") {sz = 1; issigned = 0;}
  else {
    err = "unsupported ndarray datatype: " + dt;
    return false;
  }
  if ((unsigned long long)nn*sz > size) {
    err = "short GWCS coefficient block";
    return false;
  }

  for (long long ii=0; ii<nn; ii++) {
    unsigned char bb[8];
    for (int kk=0; kk<sz; kk++)
      bb[kk] = buf[ii*sz + (aa.big_ ? sz-1-kk : kk)];  // little endian
    uint64_t uu = 0;
    for (int kk=sz-1; kk>=0; kk--)
      uu = (uu<<8) | bb[kk];
    double vv;
    if (isfloat) {
      if (sz == 8) {
	double dd;
	memcpy(&dd, &uu, 8);
	vv = dd;
      }
      else {
	uint32_t u4 = (uint32_t)uu;
	float f4;
	memcpy(&f4, &u4, 4);
	vv = f4;
      }
    }
    else if (issigned) {
      int shift = 64 - 8*sz;
      vv = (double)((int64_t)(uu << shift) >> shift);
    }
    else
      vv = (double)uu;
    vals.push_back(asdfYamlNum(vv, isfloat, sz == 8 ? 17 : 9));
  }
  return true;
}

// AST requires inline coefficients: replace each `source: n' entry of a
// GWCS ndarray with its decoded values.
static bool asdfResolveNdarrays(FitsAsdfFile* ff, string& text, string& err)
{
  vector<FitsAsdfYamlNode> nodes;
  if (!asdfYaml(text.c_str(), text.size(), nodes, err))
    return false;

  string out;
  long long pos = 0;
  for (int ii=0; ii<(int)nodes.size(); ii++) {
    if (!nodes[ii].ndarray_)
      continue;
    FitsAsdfNode aa;
    int source;
    if (!asdfArray(nodes, ii, aa, source) || aa.unsupported_ ||
	aa.view_ || aa.ndim_ > ASDF_MAXDIM) {
      err = (aa.unsupported_ & ASDF_BYTEORDER) ?
	"missing or invalid byteorder for GWCS ndarray" :
	aa.view_ ? "unsupported GWCS ndarray view (offset or strides)" :
	"unsupported GWCS ndarray";
      return false;
    }
    if (source < 0)
      continue;
    if (aa.ndim_ < 1) {
      err = "invalid GWCS ndarray shape";
      return false;
    }

    long long nn = 1;
    for (int jj=0; jj<aa.ndim_; jj++) {
      if (aa.dim_[jj] <= 0) {
	err = "invalid GWCS ndarray shape";
	return false;
      }
      nn *= aa.dim_[jj];
    }
    size_t size;
    char* buf = ff->block(aa.source_, &size);
    if (!buf) {
      err = ff->error() ? ff->error() : "unable to read GWCS block";
      return false;
    }
    vector<string> vals;
    bool ok = asdfDecode(buf, size, aa, nn, vals, err);
    delete [] buf;
    if (!ok)
      return false;

    out.append(text, pos, nodes[source].keystart_ - pos);
    out += "data: " + asdfNest(vals, 0, aa.dim_, aa.ndim_);
    pos = nodes[source].end_;
  }
  out.append(text, pos, string::npos);
  text = out;
  return true;
}

static int asdfLineIndent(const string& line)
{
  size_t ii = 0;
  while (ii < line.size() && line[ii] == ' ')
    ii++;
  return (int)ii;
}

static vector<string> asdfLines(const string& text)
{
  vector<string> lines;
  size_t pos = 0;
  while (1) {
    size_t nl = text.find('\n', pos);
    lines.push_back(text.substr(pos, nl == string::npos ? string::npos : nl-pos));
    if (nl == string::npos)
      break;
    pos = nl + 1;
  }
  return lines;
}

static bool asdfBlank(const string& line)
{
  return line.find_first_not_of(" \t\r") == string::npos;
}

static vector<double> asdfNumberList(const string& ss)
{
  vector<double> out;
  const char* pp = ss.c_str();
  while (*pp) {
    if (isdigit((unsigned char)*pp) ||
	((*pp == '-' || *pp == '+' || *pp == '.') &&
	 (isdigit((unsigned char)pp[1]) || (pp[1] == '.' && isdigit((unsigned char)pp[2]))))) {
      char* end;
      double vv = strtod(pp, &end);
      if (end > pp) {
	out.push_back(vv);
	pp = end;
	continue;
      }
    }
    pp++;
  }
  return out;
}

// Values of the inline ndarray under `key' in a node body, row major.
static vector<double> asdfInlineNdarray(const vector<string>& lines,
					const string& key)
{
  vector<double> out;
  int nn = (int)lines.size();
  int ki = -1;
  for (int ii=0; ii<nn; ii++) {
    size_t ss = lines[ii].find_first_not_of(' ');
    if (ss != string::npos && !lines[ii].compare(ss, key.size()+1, key + ":") &&
	(ss+key.size()+1 == lines[ii].size() || lines[ii][ss+key.size()+1] == ' ')) {
      ki = ii;
      break;
    }
  }
  if (ki < 0)
    return out;
  int kind = asdfLineIndent(lines[ki]);
  for (int jj=ki+1; jj<nn; jj++) {
    const string& line = lines[jj];
    if (asdfBlank(line))
      continue;
    if (asdfLineIndent(line) <= kind)
      break;
    size_t ss = line.find_first_not_of(' ');
    if (line.compare(ss, 5, "data:"))
      continue;
    string rest = line.substr(ss+5);
    if (!asdfBlank(rest))
      return asdfNumberList(rest);
    for (int kk=jj+1; kk<nn; kk++) {
      size_t rs = lines[kk].find_first_not_of(' ');
      if (rs == string::npos || lines[kk][rs] != '-' ||
	  lines[kk].find('[', rs) == string::npos)
	break;
      vector<double> row = asdfNumberList(lines[kk].substr(rs+1));
      out.insert(out.end(), row.begin(), row.end());
    }
    return out;
  }
  return out;
}

static string asdfFitsCard(const char* key, const string& value)
{
  char buf[128];
  snprintf(buf, sizeof(buf), "%-8s= %20s", key, value.c_str());
  string card = buf;
  card.resize(80, ' ');
  return card;
}

static string asdfFitsNum(double vv)
{
  char buf[64];
  snprintf(buf, sizeof(buf), "%.17g", vv);
  return buf;
}

// A gwcs/fitswcs_imaging node - plain FITS TAN in all but spelling, which
// AstYamlChan has no handler for - as FITS cards, or "".
static string asdfFitsWcsImagingCards(const string& yaml)
{
  vector<string> lines = asdfLines(yaml);
  int nn = (int)lines.size();
  int start = -1;
  for (int ii=0; ii<nn; ii++)
    if (lines[ii].find("gwcs/fitswcs_imaging") != string::npos) {
      start = ii;
      break;
    }
  if (start < 0)
    return "";
  int base = asdfLineIndent(lines[start]);
  vector<string> body;
  for (int jj=start+1; jj<nn; jj++) {
    if (asdfBlank(lines[jj]))
      continue;
    if (asdfLineIndent(lines[jj]) <= base)
      break;
    body.push_back(lines[jj]);
  }

  int gnomonic = 0;
  for (size_t ii=0; ii<body.size(); ii++) {
    size_t pp = body[ii].find("projection:");
    if (pp == string::npos)
      continue;
    size_t tt = body[ii].find("!transform/", pp);
    if (tt != string::npos && !body[ii].compare(tt+11, 9, "gnomonic-"))
      gnomonic = 1;
    break;
  }
  if (!gnomonic)
    return "";

  string radesys;
  size_t fr = yaml.find("coordinates/frames/");
  if (fr != string::npos) {
    size_t ee = fr + 19;
    size_t dd = yaml.find('-', ee);
    string frame = yaml.substr(ee, dd == string::npos ? 0 : dd-ee);
    if (frame == "icrs")
      radesys = "ICRS";
    else if (frame == "fk5")
      radesys = "FK5";
    else if (frame == "fk4")
      radesys = "FK4";
  }
  if (radesys.empty())
    return "";

  vector<double> crpix = asdfInlineNdarray(body, "crpix");
  vector<double> crval = asdfInlineNdarray(body, "crval");
  vector<double> cdelt = asdfInlineNdarray(body, "cdelt");
  vector<double> pc = asdfInlineNdarray(body, "pc");
  if (crpix.size() != 2 || crval.size() != 2 || cdelt.size() != 2 ||
      pc.size() != 4)
    return "";

  string cards;
  cards += asdfFitsCard("CRPIX1", asdfFitsNum(crpix[0] + 1));
  cards += asdfFitsCard("CRPIX2", asdfFitsNum(crpix[1] + 1));
  cards += asdfFitsCard("CRVAL1", asdfFitsNum(crval[0]));
  cards += asdfFitsCard("CRVAL2", asdfFitsNum(crval[1]));
  cards += asdfFitsCard("CTYPE1", "'RA---TAN'");
  cards += asdfFitsCard("CTYPE2", "'DEC--TAN'");
  cards += asdfFitsCard("CUNIT1", "'deg'");
  cards += asdfFitsCard("CUNIT2", "'deg'");
  cards += asdfFitsCard("CD1_1", asdfFitsNum(cdelt[0] * pc[0]));
  cards += asdfFitsCard("CD1_2", asdfFitsNum(cdelt[0] * pc[1]));
  cards += asdfFitsCard("CD2_1", asdfFitsNum(cdelt[1] * pc[2]));
  cards += asdfFitsCard("CD2_2", asdfFitsNum(cdelt[1] * pc[3]));
  cards += asdfFitsCard("RADESYS", "'" + radesys + "'");
  return cards;
}

// The array the file's WCS describes: `data', resolved as the array
// browser resolves a bare name (roman/data first, else a unique tail).
static const FitsAsdfNode* asdfWcsGrid(FitsAsdfFile* ff)
{
  const FitsAsdfNode* hit = ff->find("roman/data");
  if (hit)
    return hit;
  int nhit = 0;
  for (int ii=0; ii<ff->nnode(); ii++) {
    const string& pp = ff->node(ii)->path_;
    size_t sl = pp.rfind('/');
    if ((sl == string::npos ? pp : pp.substr(sl+1)) == "data") {
      hit = ff->node(ii);
      nhit++;
    }
  }
  return nhit == 1 ? hit : NULL;
}

int asdfWcs(FitsAsdfFile* ff, const FitsAsdfNode* arr, string& out,
	    string& note)
{
  out.clear();
  note.clear();
  if (!ff || !arr)
    return ASDF_WCS_NONE;

  string tree = ff->tree();
  string sub, key;
  const char* indents[] = {"  ", ""};
  const char* keys[] = {"wcs", "wcs_l2", "wcs_l1"};
  for (int ii=0; ii<2 && sub.empty(); ii++)
    for (int jj=0; jj<3 && sub.empty(); jj++) {
      sub = asdfKeySubtree(tree, keys[jj], indents[ii]);
      key = keys[jj];
    }
  if (sub.empty()) {
    sub = asdfKeySubtree(tree, "wcs", "    ");
    key = "wcs";
  }
  if (sub.empty())
    return ASDF_WCS_NONE;

  // a bare transform, or a gwcs/wcs node under another key
  string doc;
  string firstLine = sub.substr(0, sub.find('\n'));
  if (firstLine.find("gwcs/wcs") == string::npos)
    doc = asdfWrapBareTransform(sub);
  else {
    doc = sub;
    size_t idx = doc.find(key + ":");
    if (idx != string::npos)
      doc.replace(idx, key.size()+1, "wcs:");
  }

  doc = "#ASDF 1.0.0\n%YAML 1.1\n%TAG ! tag:stsci.edu:asdf/\n"
    "--- !core/asdf-1.1.0\n" + doc;

  string err;
  if (!asdfResolveNdarrays(ff, doc, err)) {
    note = "unable to extract WCS, loading without it " + err;
    return ASDF_WCS_ERROR;
  }

  // Only attach it to an array on the WCS's own grid: a reference pixel
  // strip (roman/amp33) would otherwise read back plausible but wrong
  // sky. Same-grid siblings (err, dq, ...) keep it.
  const FitsAsdfNode* grid = asdfWcsGrid(ff);
  if (!grid) {
    note = "cannot tell which array the WCS describes, loading without it";
    return ASDF_WCS_NOGRID;
  }
  if (grid->ndim_ < 2 || arr->ndim_ < 2 ||
      grid->dim_[grid->ndim_-1] != arr->dim_[arr->ndim_-1] ||
      grid->dim_[grid->ndim_-2] != arr->dim_[arr->ndim_-2])
    return ASDF_WCS_OFFGRID;

  string cards = asdfFitsWcsImagingCards(doc);
  if (!cards.empty()) {
    out = cards;
    return ASDF_WCS_CARDS;
  }
  out = doc;
  return ASDF_WCS_YAML;
}
