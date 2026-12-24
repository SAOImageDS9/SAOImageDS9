// Copyright (C) 2020-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

#include <tcl.h>

#include "tclfitsy.h"
#include "head.h"
#include "mmapincr.h"
#include "tiff.h"
#include "asdf.h"
#include "xisf.h"
#include "allocgz.h"
#include "decompress.h"
#include "util.h"
#include "vector.h"
#include "tkbltVector.h"

extern "C" {
  int Tclfitsy_Init(Tcl_Interp* interp);
  int TclfitsyCmd(ClientData data, Tcl_Interp *interp, int argc, 
		  const char* argv[]);
}

TclFITSY* fitsy=NULL;

int Tclfitsy_Init(Tcl_Interp* interp) {

  if (Tcl_InitStubs(interp, TCL_PATCH_LEVEL, 0) == NULL)
    return TCL_ERROR;

  Tcl_CreateCommand(interp, "fitsy", TclfitsyCmd,
		    (ClientData)NULL, (Tcl_CmdDeleteProc *)NULL);

  if (Tcl_PkgProvide(interp, PACKAGE_NAME, PACKAGE_VERSION) != TCL_OK)
    return TCL_ERROR;

  fitsy = new TclFITSY(interp);

  if (fitsy)
    return TCL_OK;
  else
    return TCL_ERROR;
}

int TclfitsyCmd(ClientData data, Tcl_Interp *interp,
		int argc, const char* argv[])
{
  if (argc>=2) {
    if (!strncmp(argv[1], "asdf", 4))
      return fitsy->asdf(argc, argv);
    else if (!strncmp(argv[1], "tiff", 4))
      return fitsy->tiff(argc, argv);
    else if (!strncmp(argv[1], "xisf", 4))
      return fitsy->xisf(argc, argv);
    else if (!strcmp(argv[1], "decompress"))
      return fitsy->decompress(argc, argv);
    else if (!strncmp(argv[1], "dir", 3))
      return fitsy->dir(argc, argv);
    else if (!strncmp(argv[1], "open", 4))
      return fitsy->open(argc, argv);
    else if (!strncmp(argv[1], "close", 4))
      return fitsy->close(argc, argv);

    else if (!strncmp(argv[1], "header", 6))
      return fitsy->header(argc, argv);
    else if (!strncmp(argv[1], "isimage", 7))
      return fitsy->isimage(argc, argv);
    else if (!strncmp(argv[1], "istable", 7))
      return fitsy->istable(argc, argv);
    else if (!strncmp(argv[1], "rows", 4))
      return fitsy->rows(argc, argv);
    else if (!strncmp(argv[1], "colnum", 6))
      return fitsy->colnum(argc, argv);
    else if (!strncmp(argv[1], "keyword", 7))
      return fitsy->keyword(argc, argv);
    else if (!strncmp(argv[1], "minmax", 6))
      return fitsy->minmax(argc, argv);
    else if (!strncmp(argv[1], "table", 5))
      return fitsy->table(argc, argv);
    else if (!strncmp(argv[1], "histogram", 8))
      return fitsy->histogram(argc, argv);
    else if (!strncmp(argv[1], "plot", 4))
      return fitsy->plot(argc, argv);
    else {
      Tcl_AppendResult(interp, "fitsy: unknown command: ", argv[1], NULL);
      return TCL_ERROR;
    }
  }
  else {
    Tcl_AppendResult(interp, "usage: fitsy ?asdf? ?tiff? ?xisf? ?decompress? ?dir? ?open? ?close? ?header? ?istable? ?rows? ?colnum? ?keyword? ?minmax? ?table? ?histogram? ?plot?", NULL);
    return TCL_ERROR;
  }
}

// ~FitsFile does not release the underlying handle -- only done() does,
// and for the FitsStream backends (Alloc/AllocGZ, the Windows default)
// that is the only thing that closes the file. A chain built by
// FitsMosaicNext* shares one handle, so only the link we are about to
// throw away for good is released here. An open file cannot be deleted
// on Windows, which left Prism's decompressed temp files behind.
static void fitsRelease(FitsFile* fits)
{
  if (!fits)
    return;

  fits->done();
  delete fits;
}

TclFITSY::TclFITSY(Tcl_Interp* interp)
{
  interp_ = interp;
  fits_ =NULL;
}

TclFITSY::~TclFITSY()
{
  fitsRelease(fits_);
  fits_ =NULL;
}

// fitsy decompress <fn>: the decoded contents of a whole compressed
// file, as a byte array - TODO_decompress.md step 2. ds9/library/
// decompress.tcl's DecompressData uses it for gzip, bzip2, zstd, lz4 and .Z,
// so regions, catalogs, plots and contours need no external program.
// The format comes from the first bytes; a file in no known format comes
// back unchanged. A truncated or corrupt file is an error, never a short
// result.
//
// The file is read through a Tcl channel and decoded from memory, rather
// than handed to fopen: a Tcl file name is UTF-8, which fopen on Windows
// does not take, and the [open] this replaced took any name. Both the
// compressed and decoded data are in memory at once, as they were with
// [zlib gunzip].
int TclFITSY::decompress(int argc, const char* argv[])
{
  if (argc != 3) {
    Tcl_AppendResult(interp_, "usage: fitsy decompress filename", NULL);
    return TCL_ERROR;
  }

  Tcl_Channel ch = Tcl_OpenFileChannel(interp_, argv[2], "r", 0);
  if (!ch)
    return TCL_ERROR;
  Tcl_SetChannelOption(interp_, ch, "-translation", "binary");

  vector<char> in;
  {
    const Tcl_Size chunk = 1<<20;
    Tcl_Size rr;
    do {
      size_t at = in.size();
      in.resize(at+chunk);
      rr = Tcl_Read(ch, &in[at], chunk);
      in.resize(at + (rr > 0 ? rr : 0));
    } while (rr > 0);

    if (rr < 0) {
      Tcl_AppendResult(interp_, "fitsy decompress: ", argv[2], ": ",
		       Tcl_PosixError(interp_), NULL);
      Tcl_Close(NULL, ch);
      return TCL_ERROR;
    }
  }
  Tcl_Close(NULL, ch);

  FitsDecompress dd(in.empty() ? NULL : &in[0], in.size());

  // decode straight into the result's bytes, growing as needed
  Tcl_Obj* res = Tcl_NewByteArrayObj(NULL, 0);
  Tcl_IncrRefCount(res);
  size_t cap = in.size()*4 > (1<<20) ? in.size()*4 : (1<<20);
  size_t len = 0;
  unsigned char* buf = Tcl_SetByteArrayLength(res, (Tcl_Size)cap);

  ssize_t rr = 0;
  while (buf && (rr = dd.read((char*)buf+len, cap-len)) > 0) {
    len += rr;
    if (len == cap) {
      cap *= 2;
      buf = Tcl_SetByteArrayLength(res, (Tcl_Size)cap);
    }
  }

  if (!buf || rr < 0) {
    Tcl_DecrRefCount(res);
    Tcl_AppendResult(interp_, "fitsy decompress: ", argv[2], ": ",
		     buf ? dd.error() : "out of memory", NULL);
    return TCL_ERROR;
  }

  Tcl_SetByteArrayLength(res, (Tcl_Size)len);
  Tcl_SetObjResult(interp_, res);
  Tcl_DecrRefCount(res);
  return TCL_OK;
}

// Native ASDF container queries, over the same C++ reader the frame's
// `load asdf' command uses (fitsy/asdf.C), so the container format has
// one implementation rather than one here and another in Tcl.
//
// The pixel path does not come through here. What does is the three
// things ds9/library/asdf.tcl still needs from a container: the YAML tree
// (the header viewer, and the GWCS subtree handed to AST), what arrays a
// file holds (the array browser, and resolving a bare name to a full
// path), and the decoded bytes of one block (inlining a GWCS coefficient
// array, which AST's YamlChan will not take by reference).
//
// Stateless: each call opens the file and reads its tree afresh, unlike
// the `open'/`close' pair above. A tree is tens of kilobytes however
// large the file is, and the alternative - a cached handle the Tcl side
// has to remember to close - buys nothing measurable here.
int TclFITSY::asdf(int argc, const char* argv[])
{
  if (argc<4) {
    Tcl_AppendResult(interp_,
		     "usage: fitsy asdf tree|arrays|block filename ... or fitsy asdf yaml|coefficients text",
		     NULL);
    return TCL_ERROR;
  }

  const char* which = argv[2];
  const char* input = argv[3];

  // Parse the supplied frame snapshot or extracted WCS document. Never
  // apply offsets from a reopened (possibly changed) file to cached text.
  if (!strcmp(which,"yaml") || !strcmp(which,"coefficients")) {
    // One element per YAML node, in document order; a node's parent is
    // referred to by its index in this list (-1 for the root):
    //   {parent kind label tag anchor value keystart start end}
    // kind is m(apping), s(equence), v (scalar) or a(lias); the offsets
    // are character indices into the input text.
    vector<FitsAsdfYamlNode> nodes;
    string error;
    if (!asdfYaml(input, strlen(input), nodes, error)) {
      Tcl_AppendResult(interp_, "fitsy asdf yaml: ",
		       error.c_str(), NULL);
      return TCL_ERROR;
    }

    if (!strcmp(which,"coefficients")) {
      // Replace only the source entry, preserving field order, aliases
      // and the surrounding mapping's block or flow style.
      Tcl_Obj* result = Tcl_NewListObj(0,NULL);
      Tcl_SetObjResult(interp_, result);
      for (int i=0; i<(int)nodes.size(); i++) {
        if (!nodes[i].ndarray_)
          continue;
        FitsAsdfNode array;
        int source;
        // A view is refused too: the caller inlines the whole block
        // as it stands, which for a view would be the wrong values.
        if (!asdfArray(nodes, i, array, source) || array.unsupported_ ||
            array.view_ || array.ndim_ > ASDF_MAXDIM) {
          Tcl_SetObjResult(interp_, Tcl_NewStringObj(
            (array.unsupported_ & ASDF_BYTEORDER) ?
            "missing or invalid byteorder for GWCS ndarray" :
            array.view_ ? "unsupported GWCS ndarray view (offset or strides)" :
            "unsupported GWCS ndarray", -1));
          return TCL_ERROR;
        }
        if (source < 0)
          continue;
        Tcl_Obj* shape = Tcl_NewListObj(0,NULL);
        for (int j=0; j<array.ndim_; j++)
          Tcl_ListObjAppendElement(interp_, shape, Tcl_NewWideIntObj(array.dim_[j]));
        Tcl_Obj* row[] = {
          Tcl_NewWideIntObj(nodes[source].keystart_),
          Tcl_NewWideIntObj(nodes[source].end_),
          Tcl_NewIntObj(array.source_),
          Tcl_NewStringObj(array.datatype_.c_str(), -1),
          Tcl_NewStringObj(array.big_ ? "big" : "little", -1),
          shape
        };
        Tcl_ListObjAppendElement(interp_, result, Tcl_NewListObj(6,row));
      }
      return TCL_OK;
    }

    Tcl_Obj* list = Tcl_NewListObj(0,NULL);
    for (size_t ii=0; ii<nodes.size(); ii++) {
      const FitsAsdfYamlNode& nn = nodes[ii];
      Tcl_Obj* row[9];
      row[0] = Tcl_NewIntObj(nn.parent_);
      row[1] = Tcl_NewStringObj(&nn.kind_, 1);
      row[2] = Tcl_NewStringObj(nn.label_.c_str(), (Tcl_Size)nn.label_.size());
      row[3] = Tcl_NewStringObj(nn.tag_.c_str(), (Tcl_Size)nn.tag_.size());
      row[4] = Tcl_NewStringObj(nn.anchor_.c_str(), (Tcl_Size)nn.anchor_.size());
      row[5] = Tcl_NewStringObj(nn.value_.c_str(), (Tcl_Size)nn.value_.size());
      row[6] = Tcl_NewWideIntObj(nn.keystart_);
      row[7] = Tcl_NewWideIntObj(nn.start_);
      row[8] = Tcl_NewWideIntObj(nn.end_);
      Tcl_ListObjAppendElement(interp_, list, Tcl_NewListObj(9, row));
    }

    Tcl_SetObjResult(interp_, list);
    return TCL_OK;
  }

  FitsAsdfFile aa(input, !strcmp(which,"arrays"));
  if (!aa.isValid()) {
    Tcl_AppendResult(interp_, "fitsy asdf: ",
		     aa.error() ? aa.error() : "unable to read", NULL);
    return TCL_ERROR;
  }

  if (!strcmp(which,"tree")) {
    Tcl_SetObjResult(interp_,
		     Tcl_NewStringObj(aa.tree(), (Tcl_Size)aa.treeSize()));
    return TCL_OK;
  }

  if (!strcmp(which,"arrays")) {
    // One element per ndarray, block backed or inline (source -1):
    //   {path source datatype byteorder shape unsupported mask bitpix}
    // `bitpix' is what the loader would use, after any lossless widening,
    // or empty for a datatype it cannot represent - so a caller can tell
    // a loadable array from an unloadable one without duplicating the
    // datatype table.
    Tcl_Obj* list = Tcl_NewListObj(0,NULL);

    for (int ii=0; ii<aa.nnode(); ii++) {
      const FitsAsdfNode* nn = aa.node(ii);
      Tcl_Obj* row = Tcl_NewListObj(0,NULL);

      Tcl_ListObjAppendElement(interp_, row,
			       Tcl_NewStringObj(nn->path_.c_str(),-1));
      Tcl_ListObjAppendElement(interp_, row, Tcl_NewIntObj(nn->source_));
      Tcl_ListObjAppendElement(interp_, row,
			       Tcl_NewStringObj(nn->datatype_.c_str(),-1));

      const char* bo = nn->big_<0 ? "" : (nn->big_ ? "big" : "little");
      Tcl_ListObjAppendElement(interp_, row, Tcl_NewStringObj(bo,-1));

      Tcl_Obj* shape = Tcl_NewListObj(0,NULL);
      for (int dd=0; dd<nn->ndim_ && dd<ASDF_MAXDIM; dd++)
	Tcl_ListObjAppendElement(interp_, shape,
				 Tcl_NewWideIntObj(nn->dim_[dd]));
      Tcl_ListObjAppendElement(interp_, row, shape);

      Tcl_Obj* un = Tcl_NewListObj(0,NULL);
      if (nn->unsupported_ & ASDF_BYTEORDER)
	Tcl_ListObjAppendElement(interp_, un,
				 Tcl_NewStringObj("byteorder",-1));
      if (nn->unsupported_ & ASDF_STRIDES)
	Tcl_ListObjAppendElement(interp_, un, Tcl_NewStringObj("strides",-1));
      if (nn->unsupported_ & ASDF_OFFSET)
	Tcl_ListObjAppendElement(interp_, un, Tcl_NewStringObj("offset",-1));
      if (nn->unsupported_ & ASDF_MASK)
	Tcl_ListObjAppendElement(interp_, un, Tcl_NewStringObj("mask",-1));
      Tcl_ListObjAppendElement(interp_, row, un);

      if (nn->hasMaskScalar_)
	Tcl_ListObjAppendElement(interp_, row,
				 Tcl_NewDoubleObj(nn->maskScalar_));
      else
	Tcl_ListObjAppendElement(interp_, row, Tcl_NewStringObj("",-1));

      int bp = asdfBitpix(nn->datatype_.c_str());
      if (!bp) {
	const char* ww = asdfWiden(nn->datatype_.c_str());
	if (ww)
	  bp = asdfBitpix(ww);
      }
      if (bp)
	Tcl_ListObjAppendElement(interp_, row, Tcl_NewIntObj(bp));
      else
	Tcl_ListObjAppendElement(interp_, row, Tcl_NewStringObj("",-1));

      Tcl_ListObjAppendElement(interp_, list, row);
    }

    Tcl_SetObjResult(interp_, list);
    return TCL_OK;
  }

  if (!strcmp(which,"block")) {
    if (argc!=5) {
      Tcl_AppendResult(interp_,
		       "usage: fitsy asdf block ?filename? ?index?", NULL);
      return TCL_ERROR;
    }

    size_t len = 0;
    char* buf = aa.block(atoi(argv[4]), &len);
    if (!buf) {
      Tcl_AppendResult(interp_, "fitsy asdf block: ",
		       aa.error() ? aa.error() : "unable to read", NULL);
      return TCL_ERROR;
    }

    Tcl_SetObjResult(interp_,
		     Tcl_NewByteArrayObj((unsigned char*)buf,
					 (Tcl_Size)len));
    delete [] buf;
    return TCL_OK;
  }

  Tcl_AppendResult(interp_, "fitsy asdf: unknown command: ", which, NULL);
  return TCL_ERROR;
}

// Native TIFF probe, over libtiff (fitsy/tiff.C) - TODO_TIFF16.md Phase 0.
//
//   fitsy tiff info <file>     one dict per directory (IFD): index width
//       height bps spp sampleformat photometric compression planar
//       orientation predictor tiled tilewidth tileheight rowsperstrip
//       subfiletype byteswapped
//   fitsy tiff decode <file>   the same, plus decoded nsamples min max sum
//       error, from decoding every strip or tile of each directory
//   fitsy tiff loadable <file> {ok deep why} for directory 0: ok is 1 if
//       the native reader (FitsTiff) loads it, deep is 1 if its samples are
//       more than 8 bits or not unsigned (what `auto' mode reads natively),
//       why says why not. A file libtiff cannot open is {0 0 reason}.
int TclFITSY::tiff(int argc, const char* argv[])
{
  if (argc!=4) {
    Tcl_AppendResult(interp_,
		     "usage: fitsy tiff ?info|decode|loadable? filename",
		     NULL);
    return TCL_ERROR;
  }

  const char* which = argv[2];
  if (!strcmp(which,"loadable")) {
    vector<FitsTiffDir> dirs;
    string err;
    int ok =0;
    int deep =0;
    if (tiffProbe(interp_, argv[3], 0, dirs, err) && !dirs.empty()) {
      const FitsTiffDir& dd = dirs[0];
      ok = tiffLoadable(dd, &err);
      deep = dd.bitsPerSample > 8 || dd.sampleFormat != 1;
    }
    Tcl_Obj* rr = Tcl_NewListObj(0,NULL);
    Tcl_ListObjAppendElement(interp_, rr, Tcl_NewIntObj(ok));
    Tcl_ListObjAppendElement(interp_, rr, Tcl_NewIntObj(deep));
    Tcl_ListObjAppendElement(interp_, rr, Tcl_NewStringObj(err.c_str(),-1));
    Tcl_SetObjResult(interp_, rr);
    return TCL_OK;
  }

  int decode;
  if (!strcmp(which,"info"))
    decode = 0;
  else if (!strcmp(which,"decode"))
    decode = 1;
  else {
    Tcl_AppendResult(interp_, "fitsy tiff: unknown command: ", which, NULL);
    return TCL_ERROR;
  }

  vector<FitsTiffDir> dirs;
  string err;
  if (!tiffProbe(interp_, argv[3], decode, dirs, err)) {
    Tcl_AppendResult(interp_, "fitsy tiff: ", err.c_str(), NULL);
    return TCL_ERROR;
  }

  Tcl_Obj* list = Tcl_NewListObj(0,NULL);
  for (size_t ii=0; ii<dirs.size(); ii++) {
    const FitsTiffDir& dd = dirs[ii];
    Tcl_Obj* row = Tcl_NewDictObj();
#define TIFFKEY(k,v) Tcl_DictObjPut(interp_, row, Tcl_NewStringObj(k,-1), v)
    TIFFKEY("index", Tcl_NewIntObj(dd.index));
    TIFFKEY("width", Tcl_NewWideIntObj(dd.width));
    TIFFKEY("height", Tcl_NewWideIntObj(dd.height));
    TIFFKEY("bps", Tcl_NewIntObj(dd.bitsPerSample));
    TIFFKEY("spp", Tcl_NewIntObj(dd.samplesPerPixel));
    TIFFKEY("sampleformat", Tcl_NewIntObj(dd.sampleFormat));
    TIFFKEY("photometric", Tcl_NewIntObj(dd.photometric));
    TIFFKEY("compression", Tcl_NewIntObj(dd.compression));
    TIFFKEY("planar", Tcl_NewIntObj(dd.planar));
    TIFFKEY("orientation", Tcl_NewIntObj(dd.orientation));
    TIFFKEY("predictor", Tcl_NewIntObj(dd.predictor));
    TIFFKEY("tiled", Tcl_NewIntObj(dd.tiled));
    TIFFKEY("tilewidth", Tcl_NewWideIntObj(dd.tileWidth));
    TIFFKEY("tileheight", Tcl_NewWideIntObj(dd.tileHeight));
    TIFFKEY("rowsperstrip", Tcl_NewWideIntObj(dd.rowsPerStrip));
    TIFFKEY("subfiletype", Tcl_NewWideIntObj(dd.subfileType));
    TIFFKEY("byteswapped", Tcl_NewIntObj(dd.byteSwapped));
    if (decode) {
      TIFFKEY("decoded", Tcl_NewIntObj(dd.decoded));
      TIFFKEY("nsamples", Tcl_NewWideIntObj(dd.nsamples));
      TIFFKEY("min", Tcl_NewDoubleObj(dd.min));
      TIFFKEY("max", Tcl_NewDoubleObj(dd.max));
      TIFFKEY("sum", Tcl_NewDoubleObj((double)dd.sum));
      TIFFKEY("error", Tcl_NewStringObj(dd.error.c_str(),-1));
    }
#undef TIFFKEY
    Tcl_ListObjAppendElement(interp_, list, row);
  }
  Tcl_SetObjResult(interp_, list);
  return TCL_OK;
}

// Native XISF container queries, over the reader the frame's `load xisf'
// command uses (fitsy/xisf.C) - the XISF counterpart of `fitsy asdf'.
// Stateless for the same reason: the header is all that is read.
//
//   fitsy xisf images <file>   one row per <Image>:
//       {index id width height depth channels sampleFormat colorSpace
//        imageType loadable why}
//     depth is 1 for a 2-D image; `loadable' is 1 or 0, and `why' says
//     why not, from the same check FitsXisf makes before loading.
//   fitsy xisf header <file>   the XML header, indented, with long
//                              embedded data elided (the header viewer)
//   fitsy xisf isrgb <file> ?image?
//                              1 if an RGB frame loads that image into its
//                              three channels (xisfIsRGB), else 0
int TclFITSY::xisf(int argc, const char* argv[])
{
  if (argc<4) {
    Tcl_AppendResult(interp_,
		     "usage: fitsy xisf ?images|header|isrgb? ?filename? ?image?", NULL);
    return TCL_ERROR;
  }

  const char* which = argv[2];

  if (!strcmp(which,"isrgb")) {
    Tcl_SetObjResult(interp_, Tcl_NewIntObj(xisfIsRGB(argv[3],
				  argc > 4 ? argv[4] : NULL)));
    return TCL_OK;
  }

  FitsXisfFile xf(argv[3]);
  if (!xf.isValid()) {
    Tcl_AppendResult(interp_, "fitsy xisf: ",
		     xf.error() ? xf.error() : "unable to read", NULL);
    return TCL_ERROR;
  }

  if (!strcmp(which,"header")) {
    string hh = xf.prettyHeader();
    Tcl_SetObjResult(interp_, Tcl_NewStringObj(hh.c_str(),
					       (Tcl_Size)hh.size()));
    return TCL_OK;
  }

  if (!strcmp(which,"images")) {
    Tcl_Obj* list = Tcl_NewListObj(0,NULL);
    for (int ii=0; ii<xf.nimage(); ii++) {
      const FitsXisfImage* im = xf.image(ii);
      Tcl_Obj* row = Tcl_NewListObj(0,NULL);
      Tcl_ListObjAppendElement(interp_, row, Tcl_NewIntObj(ii));
      Tcl_ListObjAppendElement(interp_, row,
			       Tcl_NewStringObj(im->id_.c_str(),-1));
      for (int dd=0; dd<3; dd++)
	Tcl_ListObjAppendElement(interp_, row,
	  Tcl_NewWideIntObj(dd < im->ndim_ ? im->dim_[dd] : 1));
      Tcl_ListObjAppendElement(interp_, row,
			       Tcl_NewWideIntObj(im->channels_));
      Tcl_ListObjAppendElement(interp_, row,
			       Tcl_NewStringObj(im->sampleFormat_.c_str(),-1));
      Tcl_ListObjAppendElement(interp_, row,
			       Tcl_NewStringObj(im->colorSpace_.c_str(),-1));
      Tcl_ListObjAppendElement(interp_, row,
			       Tcl_NewStringObj(im->imageType_.c_str(),-1));
      string why;
      int ok = xisfLoadable(im, &why);
      Tcl_ListObjAppendElement(interp_, row, Tcl_NewIntObj(ok));
      Tcl_ListObjAppendElement(interp_, row,
			       Tcl_NewStringObj(why.c_str(),-1));
      Tcl_ListObjAppendElement(interp_, list, row);
    }
    Tcl_SetObjResult(interp_, list);
    return TCL_OK;
  }

  Tcl_AppendResult(interp_, "fitsy xisf: unknown command: ", which, NULL);
  return TCL_ERROR;
}

int TclFITSY::dir(int argc, const char* argv[])
{
  if (argc!=4) { 
    Tcl_AppendResult(interp_, "usage: fitsy dir ?filename? ?load?", NULL);
    return TCL_ERROR;
  }
  
  for (int ii=2; ii<4; ii++)
    if (!(argv[ii] && *argv[ii]))
      return TCL_ERROR;

  FitsFile* fits =NULL;
  if (!strncmp(argv[3],"mmapincr",8))
    fits = new FitsFitsMMapIncr(argv[2]);
  else
    fits = new FitsFitsAllocGZ(argv[2],FitsFile::FLUSH);
  
  int cnt =0;
  while (fits->isValid()) {
    FitsHead* head = fits->head();
    if (!head) {
      fitsRelease(fits);
      return TCL_ERROR;
    }
    FitsHDU* hdu = fits->head()->hdu();
    if (!hdu) {
      fitsRelease(fits);
      return TCL_ERROR;
    }
    
    ostringstream str;
    // Ext
    str << '{' << cnt << '}';
    str << ' ';

    // Extname
    if (head->find("SIMPLE"))
      str << "{PRIMARY}";
    else if (head->find("XTENSION")) {
      char* nn = head->getString("EXTNAME");
      if (nn)
	str << '{' << trim(nn) << '}';
      else
	str << "{XTENSION}";
    }
    str << ' ';

    // Type
    if (fits->isImage()) {
      str << " {image} {";
      int naxes = hdu->naxes();
      for (int ii=0; ii<naxes; ii++) {
	str << hdu->naxis(ii);
	if (ii < naxes-1)
	  str << 'x';
      }
      str << '}';
    }
    else if (fits->isTable()) {
      FitsTableHDU* table = (FitsTableHDU*)hdu;
      str << " {table} {"
	  << table->cols() << " cols, "
	  << table->rows() << " rows}";
    }
    else
      str << "{image} {NULL}";
    str << ' ';

    str << ends;
    Tcl_AppendResult(interp_, str.str().c_str(), NULL);

    cnt++;

    FitsFile* next =NULL;
    if (!strncmp(argv[3],"mmapincr",8))
      next = new FitsMosaicNextMMapIncr(fits);
    else
      next = new FitsMosaicNextAllocGZ(fits,FitsFile::FLUSH);
    
    delete fits;
    fits = next;
  }

  // the last link of the chain still owns the handle
  fitsRelease(fits);

  return TCL_OK;
}

int TclFITSY::open(int argc, const char* argv[])
{
  if (argc!=5) {
    Tcl_AppendResult(interp_, "usage: fitsy open ?filename? ?load? ?ext?", NULL);
    return TCL_ERROR;
  }
  
  findFits(argv);
  if (!fits_)
    return TCL_ERROR;
  else
    return TCL_OK;
}

int TclFITSY::close(int argc, const char* argv[])
{
  fitsRelease(fits_);
  fits_ =NULL;

  return TCL_OK;
}

int TclFITSY::header(int argc, const char* argv[])
{
  if (argc!=2) {
    Tcl_AppendResult(interp_, "usage: fitsy header", NULL);
    return TCL_ERROR;
  }
  
  if (!fits_)
    return TCL_ERROR;

  FitsHead* hd = fits_->head();
  if (!hd)
    return TCL_ERROR;

  int size = hd->ncard() * (FTY_CARDLEN+1);
  char* lbuf = new char[size+1];

  char* lptr = lbuf;
  char* cptr = hd->cards();
  for (int i=0; i<hd->ncard(); i++,cptr+=FTY_CARDLEN) {
    memcpy(lptr, cptr, FTY_CARDLEN);
    lptr+=FTY_CARDLEN;
    *(lptr++) = '\n';
  }
  lbuf[size] = '\0';

  Tcl_AppendResult(interp_, lbuf, NULL);

  return TCL_OK;
}

int TclFITSY::isimage(int argc, const char* argv[])
{
  if (argc!=2) {
    Tcl_AppendResult(interp_, "usage: fitsy isimage", NULL);
    return TCL_ERROR;
  }
  
  if (!fits_)
    return TCL_ERROR;

  // sanity check
  if (fits_->isImage())
    Tcl_AppendResult(interp_, "1", NULL);
  else
    Tcl_AppendResult(interp_, "0", NULL);

  return TCL_OK;
}

int TclFITSY::istable(int argc, const char* argv[])
{
  if (argc!=2) {
    Tcl_AppendResult(interp_, "usage: fitsy istable", NULL);
    return TCL_ERROR;
  }

  if (!fits_)
    return TCL_ERROR;

  // sanity check
  if (fits_->isTable())
    Tcl_AppendResult(interp_, "1", NULL);
  else
    Tcl_AppendResult(interp_, "0", NULL);

  return TCL_OK;
}

int TclFITSY::rows(int argc, const char* argv[])
{
  if (argc!=2) {
    Tcl_AppendResult(interp_, "usage: fitsy rows", NULL);
    return TCL_ERROR;
  }

  if (!fits_)
    return TCL_ERROR;

  // sanity check
  if (!fits_->isTable())
    return TCL_ERROR;

  FitsHead* head = fits_->head();
  if (!head)
    return TCL_ERROR;
  FitsTableHDU* hdu = (FitsTableHDU*)head->hdu();
  if (!hdu)
    return TCL_ERROR;

  ostringstream str;
  str << hdu->rows() << ends;
  Tcl_AppendResult(interp_, str.str().c_str(), NULL);

  return TCL_OK;
}

int TclFITSY::colnum(int argc, const char* argv[])
{
  if (argc!=3) {
    Tcl_AppendResult(interp_, "usage: fitsy colnum ?column name?", NULL);
    return TCL_ERROR;
  }

  if (!(argv[2] && *argv[2]))
    return TCL_ERROR;

  if (!fits_)
    return TCL_ERROR;

  // sanity check
  if (!fits_->isTable())
    Tcl_AppendResult(interp_, "", NULL);
  
  FitsHead* head = fits_->head();
  if (!head)
    return TCL_ERROR;
  FitsTableHDU* hdu = (FitsTableHDU*)head->hdu();
  if (!hdu)
    return TCL_ERROR;
  FitsColumn* col= hdu->find(argv[2]);
  if (!col)
    return TCL_ERROR;

  ostringstream str;
  str << col->index() << ends;
  Tcl_AppendResult(interp_, str.str().c_str(), NULL);
  return TCL_OK;
}

int TclFITSY::keyword(int argc, const char* argv[])
{
  if (argc!=3) {
    Tcl_AppendResult(interp_, "usage: fitsy keyword ?keyword?", NULL);
    return TCL_ERROR;
  }

  if (!(argv[2] && *argv[2]))
    return TCL_ERROR;

  if (!fits_)
    return TCL_ERROR;

  Tcl_AppendResult(interp_, fits_->getString(argv[2]), NULL);

  return TCL_OK;
}

int TclFITSY::minmax(int argc, const char* argv[])
{
  if (argc!=4) {
    Tcl_AppendResult(interp_, "usage: fitsy minmax ?col? ?varname?", NULL);
    return TCL_ERROR;
  }
  
  for (int ii=2; ii<4; ii++)
    if (!(argv[ii] && *argv[ii]))
      return TCL_ERROR;

  if (!fits_)
    return TCL_ERROR;

  if (!fits_->isValid())
    return TCL_ERROR;
      
  if (!fits_->isTable()) 
    return TCL_ERROR;

  FitsTableHDU* hdu = (FitsTableHDU*)fits_->head()->hdu();
  FitsColumn* col = hdu->find(argv[2]);

  if (!col)
    return TCL_ERROR;

  // find min/max
  Vector maxmin= fits_->getColMinMax(argv[2]);
  double min =maxmin[0];
  double max =maxmin[1];
  if (col->isInt()) {
    min -= .5;
    max += .5;
  }

  {
    ostringstream str;
    str << min << ends;
    Tcl_SetVar2(interp_, argv[3], "min", str.str().c_str(), TCL_GLOBAL_ONLY);
  }
  {
    ostringstream str;
    str << max << ends;
    Tcl_SetVar2(interp_, argv[3], "max", str.str().c_str(), TCL_GLOBAL_ONLY);
  }

  return TCL_OK;
}

int TclFITSY::table(int argc, const char* argv[])
{
  if (argc!=6) {
    Tcl_AppendResult(interp_, "usage: fitsy table ?varname? ?units? ?start? ?max?", NULL);
    return TCL_ERROR;
  }
  
  for (int ii=2; ii<6; ii++)
    if (!(argv[ii] && *argv[ii]))
      return TCL_ERROR;

  int doUnits = (!strncmp(argv[3],"yes",3) ||
		 !strncmp(argv[3],"1",1) ||
		 !strncmp(argv[3],"true",4)) ? 1 : 0;

  int start =0;
  {
    string x(argv[4]);
    istringstream sstr(x);
    sstr >> start;
  }
  if (start<0)
    return TCL_ERROR;
  
  int max =0;
  {
    string x(argv[5]);
    istringstream sstr(x);
    sstr >> max;
  }
  if (max<=0)
    return TCL_ERROR;
  
  if (!fits_)
    return TCL_ERROR;

  if (!fits_->isTable()) 
    return TCL_ERROR;

  FitsHead* head = fits_->head();
  if (!head) 
    return TCL_ERROR;

  // cols
  FitsTableHDU* hdu = (FitsTableHDU*)head->hdu();
  if (!hdu) 
    return TCL_ERROR;

  char* ptr = (char*)fits_->data();
  int rows = hdu->rows();
  int cols = hdu->cols();
  int width  = hdu->width();
      
  // Header
  ostringstream headstr;
  for (int jj=0; jj<cols; jj++) {
    FitsColumn* col= hdu->find(jj);
    headstr << trim(col->ttype()) << ' ';

    if (col->repeat()>1) {
      switch (col->type()) {
      case 'A':
      case 'X':
      case 'L':
	break;
      default:
	for (int kk=1; kk<col->repeat(); kk++) {
	  char* tt = trim(col->ttype());
	  headstr << tt << kk+1 << ' ';
	  delete [] tt;
	}
	break;
      }
    }
  }
  headstr << ends;
  Tcl_SetVar2(interp_, argv[2], "Header" , headstr.str().c_str(),
	      TCL_GLOBAL_ONLY);
  
  // secondary headers
  if (doUnits) {
    int ccnt=0;
    for (int jj=0; jj<cols; jj++) {
      FitsColumn* col= hdu->find(jj);
      ccnt++;

      ostringstream index;
      index << '1' << ',' << ccnt << ends;
      const char* unit = col->tunit();
      ostringstream value;
      if (unit && *unit)
	value << trim(col->tunit()) << ends;
      else
	value << ' ' << endl;
      Tcl_SetVar2(interp_, argv[2], index.str().c_str(),
		  value.str().c_str(), TCL_GLOBAL_ONLY);

      if (col->repeat()>1) {
	switch (col->type()) {
	case 'A':
	case 'X':
	case 'L':
	  break;
	default:
	  for (int kk=1; kk<col->repeat(); kk++) {
	    ccnt++;
	    ostringstream index;
	    index << '1' << ',' << ccnt << ends;
	    Tcl_SetVar2(interp_, argv[2], index.str().c_str(),
			value.str().c_str(), TCL_GLOBAL_ONLY);

	  }
	  break;
	}
      }
    }
  }
  
  // VOT DataType
  {
    ostringstream datatypestr;
    ostringstream unitstr;
    ostringstream arraysizestr;

    for (int jj=0; jj<cols; jj++) {
      FitsColumn* col= hdu->find(jj);

      char dt[32];
      dt[0] = '\0';
      switch (col->type()) {
      case 'L':
	strcpy(dt,"boolean");
	break;
      case 'X':
	strcpy(dt,"bit");
	break;
      case 'B':
	strcpy(dt,"unsignedByte");
	break;
      case 'I':
	strcpy(dt, "short");
	break;
      case 'J':
	strcpy(dt, "int");
	break;
      case 'K':
	strcpy(dt, "long");
	break;
      case 'A':
	strcpy(dt, "char");
	break;
      case 'E':
	strcpy(dt, "float");
	break;
      case 'D':
	strcpy(dt, "double");
	break;
      case 'C':
      case 'M':
      case 'P':
      case 'Q':
	// not supported
	break;
      }
      datatypestr << dt << ' ';

      const char* ut = col->tunit();
      if (ut && *ut)
	unitstr << ut << ' ';
      else
	unitstr << '"' << '"' << ' ';

      if (col->repeat()>1) {
	switch (col->type()) {
	case 'A':
	case 'X':
	case 'L':
	  arraysizestr << col->repeat() << ' ';
	  break;
	default:
	  for (int kk=1; kk<col->repeat(); kk++) {
	    datatypestr << dt << ' ';
	    if (ut && *ut)
	      unitstr << ut << ' ';
	    else
	      unitstr << '"' << '"' << ' ';
	    arraysizestr << '1' << ' ';
	  }
	  break;
	}
      }
      else {
	arraysizestr << '1' << ' ';
      }
    }

    datatypestr << ends;
    Tcl_SetVar2(interp_, argv[2], "DataType" , datatypestr.str().c_str(),
		TCL_GLOBAL_ONLY);
    unitstr << ends;
    Tcl_SetVar2(interp_, argv[2], "Unit" , unitstr.str().c_str(),
		TCL_GLOBAL_ONLY);
    arraysizestr << ends;
    Tcl_SetVar2(interp_, argv[2], "ArraySize" , arraysizestr.str().c_str(),
		TCL_GLOBAL_ONLY);
  }

  int end = (max<rows-start) ? max : rows-start;
  ostringstream rowstr;
  rowstr << end+doUnits << ends;
  Tcl_SetVar2(interp_, argv[2], "Nrows", rowstr.str().c_str(),
	      TCL_GLOBAL_ONLY);
  
  // data
  ptr += start*width;
  for (int ii=0; ii<end; ii++, ptr+=width) {

    int ccnt = 0;
    for (int jj=0; jj<cols; jj++) {
      FitsColumn* col = hdu->find(jj);
      ccnt++;

      ostringstream index;
      index << ii+1+doUnits << ',' << ccnt << ends;
      ostringstream value;
      value << col->str(ptr) << ends;
      Tcl_SetVar2(interp_, argv[2], index.str().c_str(),
		  value.str().c_str(), TCL_GLOBAL_ONLY);

      if (col->repeat()>1) {
	switch (col->type()) {
	case 'A':
	case 'X':
	case 'L':
	  break;
	default:
	  for (int kk=1; kk<col->repeat(); kk++) {
	    ccnt++;
	    ostringstream index;
	    index << ii+1+doUnits << ',' << ccnt << ends;
	    ostringstream value;
	    value << col->str(ptr,kk) << ends;
	    Tcl_SetVar2(interp_, argv[2], index.str().c_str(),
			value.str().c_str(), TCL_GLOBAL_ONLY);
	  }
	  break;
	}
      }
    }
  }
  
  {
    ostringstream str;
    str << ((end-start<0) ? 0 : end-start) << ends;
    Tcl_AppendResult(interp_, str.str().c_str(), NULL);
  }

  return TCL_OK;
}

int TclFITSY::histogram(int argc, const char* argv[])
{
  if (argc!=10) {
    Tcl_AppendResult(interp_, "usage: fitsy histogram ?col? ?xname? ?yname? ?num? ?min? ?max? ?useMinMax? ?varname?", NULL);
    return TCL_ERROR;
  }
  
  for (int ii=2; ii<10; ii++)
    if (!(argv[ii] && *argv[ii]))
      return TCL_ERROR;

  int num =0;
  {
    string x(argv[5]);
    istringstream sstr(x);
    sstr >> num;
  }
  if (num<1)
    return TCL_ERROR;

  double min =0;
  {
    string x(argv[6]);
    istringstream sstr(x);
    sstr >> min;
  }

  double max =0;
  {
    string x(argv[7]);
    istringstream sstr(x);
    sstr >> max;
  }

  int useminmax =1;
  {
    string x(argv[8]);
    istringstream sstr(x);
    sstr >> useminmax;
  }

  if (!fits_)
    return TCL_ERROR;

  if (!fits_->isValid())
    return TCL_ERROR;
      
  if (!fits_->isTable()) 
    return TCL_ERROR;

  FitsTableHDU* hdu = (FitsTableHDU*)fits_->head()->hdu();
  int rows = hdu->rows();
  int width  = hdu->width();
  FitsColumn* col = hdu->find(argv[2]);

  if (!col)
    return TCL_ERROR;

  double* x = (double*)malloc(num*sizeof(double));
  double* y = (double*)malloc(num*sizeof(double));
  memset(x,0,num*sizeof(double));
  memset(y,0,num*sizeof(double));

  // fill Axes
  char* ptr = (char*)fits_->data();

  if (!useminmax) {
  // find min/max
    Vector minmax= fits_->getColMinMax(argv[2]);
    min =minmax[0];
    max =minmax[1];
    if (col->isInt()) {
      min -= .5;
      max += .5;
    }
  }

  if ((max-min) <= 0)
    return TCL_ERROR;

  double diff = max-min;
  double barwidth = diff/num;

  for (int ii=0; ii<num; ii++)
    x[ii] = double(ii)*barwidth + barwidth/2. + min;
  //  x[ii] = double(ii)/num*diff + min;

  for (int ii=0; ii<rows; ii++, ptr+=width) {
    double vv = col->value(ptr);
    if (vv != vv || vv < min || vv > max)
      continue;

    int kk = (vv-min)/barwidth;
    // Include the upper bound and guard against floating-point roundoff.
    if (kk >= num)
      kk = num-1;
    if (kk >= 0)
      y[kk]++;
  }
  
  //  for (int ii=0; ii<num; ii++)
  //    cerr << "ii=" << ii << ' ' << x[ii] << ',' << y[ii] << endl;

  // calc width
  {
    ostringstream str;
    str << barwidth << ends;
    Tcl_SetVar2(interp_, argv[9], "bar,width", str.str().c_str(), TCL_GLOBAL_ONLY);
  }

  // load into BLT vectors
  Blt_Vector* xx;
  Blt_GetVector(interp_, argv[3], &xx);
  Blt_ResetVector(xx, x, num, num*sizeof(double), TCL_DYNAMIC);

  Blt_Vector* yy;
  Blt_GetVector(interp_, argv[4], &yy);
  Blt_ResetVector(yy, y, num, num*sizeof(double), TCL_DYNAMIC);

  return TCL_OK;
}

int TclFITSY::plot(int argc, const char* argv[])
{
  if (argc<7) {
    Tcl_AppendResult(interp_, "usage: fitsy plot ?dim? ?xcol? ?xname? ?ycol? ?yname? [?xerrcol? ?xerrname?] [?yerrcol? ?yerrname?]", NULL);
    return TCL_ERROR;
  }
  
  for (int ii=2; ii<7; ii++)
    if (!(argv[ii] && *argv[ii]))
      return TCL_ERROR;

  Dimension dim = XY;
  if (!strncmp(argv[2],"xyexey",6)) {
    dim = XYEXEY;
    // xerrcol
    if (!(argv[7] && *argv[7]))
      return TCL_ERROR;
    // xerrvarname
    if (!(argv[8] && *argv[8]))
      return TCL_ERROR;
    // yerrcol
    if (!(argv[9] && *argv[9]))
      return TCL_ERROR;
    // yerrvarname
    if (!(argv[10] && *argv[10]))
      return TCL_ERROR;
  }
  else if (!strncmp(argv[2],"xyey",4)) {
    dim = XYEY;
    // yerrcol
    if (!(argv[7] && *argv[7]))
      return TCL_ERROR;
    // yerrvarname
    if (!(argv[8] && *argv[8]))
      return TCL_ERROR;
  }
  else if (!strncmp(argv[2],"xyex",4)) {
    dim = XYEX;
    // xerrcol
    if (!(argv[7] && *argv[7]))
      return TCL_ERROR;
    // xerrvarname
    if (!(argv[8] && *argv[8]))
      return TCL_ERROR;
  }
  else if (!strncmp(argv[2],"xy",2))
    dim = XY;
  else
    return TCL_ERROR;

  if (!fits_)
    return TCL_ERROR;

  if (!fits_->isValid())
    return TCL_ERROR;
      
  if (!fits_->isTable()) 
    return TCL_ERROR;

  char* ptr = (char*)fits_->data();
  FitsTableHDU* hdu = (FitsTableHDU*)fits_->head()->hdu();
  int rows = hdu->rows();
  int width  = hdu->width();

  FitsColumn* xcol = (FitsBinColumnB*)hdu->find(argv[3]);
  FitsColumn* ycol = (FitsBinColumnB*) hdu->find(argv[5]);
  FitsColumn* xecol =NULL;
  FitsColumn* yecol =NULL;

  double* x = new double[rows];
  double* y = new double[rows];
  double* xe =NULL;
  double* ye =NULL;

  if (!xcol)
    return TCL_ERROR;
  if (!ycol)
    return TCL_ERROR;

  switch (dim) {
  case XY:
    break;
  case XYEX:
    xecol= (FitsBinColumnB*)hdu->find(argv[7]);
    if (!xecol)
      return TCL_ERROR;
    xe = new double[rows];
    break;
  case XYEY:
    yecol= (FitsBinColumnB*)hdu->find(argv[7]);
    if (!yecol)
      return TCL_ERROR;
    ye = new double[rows];
    break;
  case XYEXEY:
    xecol= (FitsBinColumnB*)hdu->find(argv[7]);
    yecol= (FitsBinColumnB*)hdu->find(argv[9]);
    if (!xecol)
      return TCL_ERROR;
    if (!yecol)
      return TCL_ERROR;
    xe = new double[rows];
    ye = new double[rows];
    break;
  }

  for (int ii=0; ii<rows; ii++, ptr+=width) {
    x[ii] = xcol->value(ptr);
    y[ii] = ycol->value(ptr);
    switch (dim) {
    case XY:
      break;
    case XYEX:
      xe[ii] = xecol->value(ptr);
      break;
    case XYEY:
      ye[ii] = yecol->value(ptr);
      break;
    case XYEXEY:
      xe[ii] = xecol->value(ptr);
      ye[ii] = yecol->value(ptr);
      break;
    }
  }

  // load into BLT vectors
  Blt_Vector* xx =NULL;
  Blt_Vector* yy =NULL;
  Blt_Vector* xxe =NULL;
  Blt_Vector* yye =NULL;

  Blt_GetVector(interp_, argv[4], &xx);
  Blt_ResetVector(xx, x, rows, rows*sizeof(double), TCL_DYNAMIC);

  Blt_GetVector(interp_, argv[6], &yy);
  Blt_ResetVector(yy, y, rows, rows*sizeof(double), TCL_DYNAMIC);

  switch (dim) {
  case XY:
    break;
  case XYEX:
    Blt_GetVector(interp_, argv[8], &xxe);
    Blt_ResetVector(xxe, xe, rows, rows*sizeof(double), TCL_DYNAMIC);
    break;
  case XYEY:
      Blt_GetVector(interp_, argv[8], &yye);
    Blt_ResetVector(yye, ye, rows, rows*sizeof(double), TCL_DYNAMIC);
    break;
  case XYEXEY:
    Blt_GetVector(interp_, argv[8], &xxe);
    Blt_ResetVector(xxe, xe, rows, rows*sizeof(double), TCL_DYNAMIC);

    Blt_GetVector(interp_, argv[10], &yye);
    Blt_ResetVector(yye, ye, rows, rows*sizeof(double), TCL_DYNAMIC);
    break;
  }

  return TCL_OK;
}

// Support

void TclFITSY::findFits(const char** argv)
{
  fitsRelease(fits_);
  fits_ =NULL;

  for (int ii=2; ii<5; ii++)
    if (!(argv[ii] && *argv[ii]))
      return;

  int ext =0;
  string x(argv[4]);
  istringstream sstr(x);
  sstr >> ext;

  if (ext<0) {
    if (!strncmp(argv[3],"mmapincr",8))
      fits_ = new FitsFitsMMapIncr(argv[2], FitsFile::RELAXTABLE);
    else
      fits_ = new FitsFitsAllocGZ(argv[2], FitsFile::RELAXTABLE,FitsFile::FLUSH);

    if (!fits_->isValid()) {
      fitsRelease(fits_);
      fits_ =NULL;
      return;
    }
  }
  else {
    if (!strncmp(argv[3],"mmapincr",8))
      fits_ = new FitsFitsMMapIncr(argv[2]);
    else
      fits_ = new FitsFitsAllocGZ(argv[2],FitsFile::FLUSH);

    if (!fits_->isValid()) {
      fitsRelease(fits_);
      fits_ =NULL;
      return;
    }

    FitsFile* next =NULL;
    for (int ii=0; ii<ext; ii++) {
      if (!strncmp(argv[3],"mmapincr",8))
	next = new FitsMosaicNextMMapIncr(fits_);
      else
	next = new FitsMosaicNextAllocGZ(fits_, FitsFile::FLUSH);

      delete fits_;
      fits_ = next;
      if (!fits_->isValid()) {
	fitsRelease(fits_);
	fits_ =NULL;
	return;
      }
    }
  }
}
