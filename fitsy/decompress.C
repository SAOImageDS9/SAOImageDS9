// Copyright (C) 1999-2026
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <unistd.h>

#include <zlib.h>
#include <bzlib.h>
#include <zstd.h>
#include <lz4frame.h>

#include "decompress.h"

// .Z (Unix compress) state. LZW: codes from 9 bits up to maxbits (at most
// 16), packed LSB first; in block mode code 256 is CLEAR and new strings
// start at 257. Written from the format, not from gzip's unlzw.c (GPL).
struct FitsLzw {
  int started;		// header read
  int block;		// block mode: 256 is CLEAR
  int maxbits;
  int nbits;		// current code width
  long maxcode;		// widen when freeEnt passes this
  long maxmaxcode;	// 1<<maxbits: the table is full
  long freeEnt;		// next string code
  int oldcode;		// -1 before the first code
  int finchar;		// first byte of the last string

  // bit reader
  unsigned long bitbuf;
  int bitcnt;
  unsigned long long segbits;	// bits read since the last re-alignment

  // a decoded string not yet all handed out: stack[stackPos..65536)
  size_t stackPos;

  unsigned short prefix[65536];
  unsigned char suffix[65536];
  unsigned char stack[65536];
};

// compressed input is read in pieces this size
#define FTY_DECOMPRESS_IN (256*1024)

// zlib and bzip2 count in unsigned int
static unsigned capUInt(size_t ss)
{
  return ss > (size_t)UINT_MAX ? UINT_MAX : (unsigned)ss;
}

FitsDecompress::FitsDecompress(const char* fn)
{
  init();
  fd_ = fopen(fn, "rb");
  if (!fd_) {
    fail("%s: %s", fn, strerror(errno));
    return;
  }
  valid_ = 1;
  inSize_ = FTY_DECOMPRESS_IN;
  in_ = new unsigned char[inSize_];
  inOwned_ = 1;
  detect();
}

FitsDecompress::FitsDecompress(int fd)
{
  init();
  fd_ = fd != -1 ? fdopen(fd, "rb") : NULL;
  if (!fd_) {
    if (fd != -1)
      ::close(fd);
    fail("unable to read descriptor %d", fd);
    return;
  }
  valid_ = 1;
  inSize_ = FTY_DECOMPRESS_IN;
  in_ = new unsigned char[inSize_];
  inOwned_ = 1;
  detect();
}

FitsDecompress::FitsDecompress(const void* buf, size_t len)
{
  init();
  valid_ = 1;
  // the input is all here already: fill() never reads
  in_ = (unsigned char*)buf;
  inSize_ = len;
  inEnd_ = len;
  eof_ = 1;
  detect();
}

FitsDecompress::~FitsDecompress()
{
  switch (type_) {
  case GZIP:
    if (state_) {
      inflateEnd((z_stream*)state_);
      delete (z_stream*)state_;
    }
    break;
  case BZIP2:
    if (state_) {
      BZ2_bzDecompressEnd((bz_stream*)state_);
      delete (bz_stream*)state_;
    }
    break;
  case ZSTD:
    if (state_)
      ZSTD_freeDStream((ZSTD_DStream*)state_);
    break;
  case LZ4:
    if (state_)
      LZ4F_freeDecompressionContext((LZ4F_dctx*)state_);
    break;
  case COMPRESS:
    if (state_)
      delete (FitsLzw*)state_;
    break;
  default:
    break;
  }

  if (in_ && inOwned_)
    delete [] in_;
  if (fd_)
    fclose(fd_);
}

void FitsDecompress::init()
{
  fd_ = NULL;
  valid_ = 0;
  type_ = NONE;
  eof_ = 0;
  done_ = 0;
  failed_ = 0;
  error_[0] = '\0';
  in_ = NULL;
  inOwned_ = 0;
  inSize_ = 0;
  inPos_ = 0;
  inEnd_ = 0;
  state_ = NULL;
  memberEnd_ = 0;
  pending_ = 0;
}

void FitsDecompress::fail(const char* fmt, ...)
{
  // keep the first error: it is the cause, later ones are consequences
  if (failed_)
    return;
  failed_ = 1;

  va_list args;
  va_start(args, fmt);
  vsnprintf(error_, sizeof(error_), fmt, args);
  va_end(args);
}

const char* FitsDecompress::typeName(Type tt)
{
  // the names DecompressType in decompress.tcl returns
  switch (tt) {
  case NONE: return "";
  case GZIP: return "gzip";
  case BZIP2: return "bzip2";
  case ZSTD: return "zstd";
  case LZ4: return "lz4";
  case COMPRESS: return "compress";
  case XZ: return "xz";
  }
  return "";
}

// Move what is unread to the front of in_ and read more after it.
// Returns 0 only on a read error; at the end of the input it sets eof_.
int FitsDecompress::fill()
{
  if (eof_)
    return 1;

  if (inPos_ > 0) {
    memmove(in_, in_+inPos_, inEnd_-inPos_);
    inEnd_ -= inPos_;
    inPos_ = 0;
  }

  size_t rr = fread(in_+inEnd_, 1, inSize_-inEnd_, fd_);
  inEnd_ += rr;
  if (rr == 0) {
    if (ferror(fd_)) {
      fail("read error: %s", strerror(errno));
      return 0;
    }
    eof_ = 1;
  }
  return 1;
}

// Peek at the first bytes, without consuming them, and set up the
// decoder. The signatures are DecompressType's, in decompress.tcl.
void FitsDecompress::detect()
{
  // fread may return less than asked from a pipe
  while (inEnd_ < 6 && !eof_)
    if (!fill())
      return;

  const unsigned char* cc = in_;
  size_t nn = inEnd_;

  if (nn >= 2 && cc[0] == 0x1f && cc[1] == 0x8b)
    type_ = GZIP;
  else if (nn >= 3 && cc[0] == 'B' && cc[1] == 'Z' && cc[2] == 'h')
    type_ = BZIP2;
  else if (nn >= 2 && cc[0] == 0x1f && cc[1] == 0x9d)
    type_ = COMPRESS;
  else if (nn >= 4 && cc[0] == 0x28 && cc[1] == 0xb5 && cc[2] == 0x2f &&
	   cc[3] == 0xfd)
    type_ = ZSTD;
  else if (nn >= 4 && cc[0] == 0x04 && cc[1] == 0x22 && cc[2] == 0x4d &&
	   cc[3] == 0x18)
    type_ = LZ4;
  else if (nn >= 6 && !memcmp(cc, "\xfd" "7zXZ\0", 6))
    type_ = XZ;
  else
    type_ = NONE;

  switch (type_) {
  case GZIP:
    {
      z_stream* zz = new z_stream;
      memset(zz, 0, sizeof(z_stream));
      // +16: gzip header and trailer, not zlib
      if (inflateInit2(zz, MAX_WBITS+16) != Z_OK) {
	delete zz;
	fail("gzip: init failed");
	return;
      }
      state_ = zz;
    }
    break;
  case BZIP2:
    {
      bz_stream* bb = new bz_stream;
      memset(bb, 0, sizeof(bz_stream));
      if (BZ2_bzDecompressInit(bb, 0, 0) != BZ_OK) {
	delete bb;
	fail("bzip2: init failed");
	return;
      }
      state_ = bb;
    }
    break;
  case ZSTD:
    {
      ZSTD_DStream* zs = ZSTD_createDStream();
      if (!zs) {
	fail("zstd: init failed");
	return;
      }
      ZSTD_initDStream(zs);
      state_ = zs;
    }
    break;
  case LZ4:
    {
      LZ4F_dctx* lz = NULL;
      if (LZ4F_isError(LZ4F_createDecompressionContext(&lz, LZ4F_VERSION))) {
	fail("lz4: init failed");
	return;
      }
      state_ = lz;
    }
    break;
  case COMPRESS:
    {
      FitsLzw* lw = new FitsLzw;
      lw->started = 0;
      lw->stackPos = sizeof(lw->stack);
      state_ = lw;
    }
    break;
  default:
    break;
  }
}

ssize_t FitsDecompress::read(char* buf, size_t nn)
{
  if (failed_)
    return -1;
  if (done_ || nn == 0)
    return 0;

  ssize_t rr;
  switch (type_) {
  case NONE:
    rr = readNone(buf, nn);
    break;
  case GZIP:
    rr = readGzip(buf, nn);
    break;
  case BZIP2:
    rr = readBzip2(buf, nn);
    break;
  case ZSTD:
    rr = readZstd(buf, nn);
    break;
  case LZ4:
    rr = readLz4(buf, nn);
    break;
  case COMPRESS:
    rr = readCompress(buf, nn);
    break;
  default:
    // xz: TODO_decompress.md step 5
    fail("no decoder for %s", typeName(type_));
    return -1;
  }

  // what decoded before an error goes out now, the error on the next call
  if (rr == 0 && failed_)
    return -1;
  return rr;
}

ssize_t FitsDecompress::readNone(char* buf, size_t nn)
{
  size_t got = 0;

  // the peeked bytes first
  if (inPos_ < inEnd_) {
    size_t ss = inEnd_-inPos_ < nn ? inEnd_-inPos_ : nn;
    memcpy(buf, in_+inPos_, ss);
    inPos_ += ss;
    got += ss;
  }

  while (got < nn && !eof_ && fd_) {
    size_t rr = fread(buf+got, 1, nn-got, fd_);
    got += rr;
    if (rr == 0) {
      if (ferror(fd_))
	fail("read error: %s", strerror(errno));
      eof_ = 1;
    }
  }

  if (eof_ && inPos_ == inEnd_ && !failed_ && got < nn)
    done_ = 1;
  return got;
}

ssize_t FitsDecompress::readGzip(char* buf, size_t nn)
{
  z_stream* zz = (z_stream*)state_;
  size_t got = 0;

  while (got < nn && !done_ && !failed_) {
    if (memberEnd_) {
      // another member, or the end? 2 bytes tell
      if (inEnd_-inPos_ < 2 && !eof_) {
	if (!fill())
	  break;
	continue;
      }
      if (inEnd_-inPos_ >= 2 && in_[inPos_] == 0x1f && in_[inPos_+1] == 0x8b) {
	inflateReset(zz);
	memberEnd_ = 0;
      }
      else
	// nothing more, or trailing data that gzip -d also ignores
	done_ = 1;
      continue;
    }

    if (inPos_ == inEnd_) {
      if (eof_) {
	fail("gzip: truncated data");
	break;
      }
      if (!fill())
	break;
      continue;
    }

    zz->next_in = in_+inPos_;
    zz->avail_in = capUInt(inEnd_-inPos_);
    zz->next_out = (Bytef*)buf+got;
    zz->avail_out = capUInt(nn-got);
    unsigned inBefore = zz->avail_in;
    unsigned outBefore = zz->avail_out;

    int rc = inflate(zz, Z_NO_FLUSH);

    inPos_ += inBefore - zz->avail_in;
    got += outBefore - zz->avail_out;

    switch (rc) {
    case Z_STREAM_END:
      memberEnd_ = 1;
      break;
    case Z_OK:
    case Z_BUF_ERROR:
      // with input and room for output, Z_BUF_ERROR cannot repeat; guard
      // anyway against spinning
      if (inBefore == zz->avail_in && outBefore == zz->avail_out)
	fail("gzip: no progress");
      break;
    default:
      fail("gzip: %s", zz->msg ? zz->msg : "corrupt data");
      break;
    }
  }

  return got;
}

ssize_t FitsDecompress::readBzip2(char* buf, size_t nn)
{
  bz_stream* bb = (bz_stream*)state_;
  size_t got = 0;

  while (got < nn && !done_ && !failed_) {
    if (memberEnd_) {
      // pbzip2 and `cat a.bz2 b.bz2' write streams back to back
      if (inEnd_-inPos_ < 3 && !eof_) {
	if (!fill())
	  break;
	continue;
      }
      if (inEnd_-inPos_ >= 3 && !memcmp(in_+inPos_, "BZh", 3)) {
	BZ2_bzDecompressEnd(bb);
	memset(bb, 0, sizeof(bz_stream));
	if (BZ2_bzDecompressInit(bb, 0, 0) != BZ_OK) {
	  // leave nothing for the destructor to end
	  delete bb;
	  state_ = NULL;
	  fail("bzip2: re-init failed");
	  break;
	}
	memberEnd_ = 0;
      }
      else
	// nothing more, or trailing data that bzip2 -d also ignores
	done_ = 1;
      continue;
    }

    if (inPos_ == inEnd_) {
      if (eof_) {
	fail("bzip2: truncated data");
	break;
      }
      if (!fill())
	break;
      continue;
    }

    bb->next_in = (char*)in_+inPos_;
    bb->avail_in = capUInt(inEnd_-inPos_);
    bb->next_out = buf+got;
    bb->avail_out = capUInt(nn-got);
    unsigned inBefore = bb->avail_in;
    unsigned outBefore = bb->avail_out;

    int rc = BZ2_bzDecompress(bb);

    inPos_ += inBefore - bb->avail_in;
    got += outBefore - bb->avail_out;

    switch (rc) {
    case BZ_STREAM_END:
      memberEnd_ = 1;
      break;
    case BZ_OK:
      if (inBefore == bb->avail_in && outBefore == bb->avail_out)
	fail("bzip2: no progress");
      break;
    default:
      fail("bzip2: corrupt data (error %d)", rc);
      break;
    }
  }

  return got;
}

// zstd and lz4 both return a hint that is 0 exactly when a frame has
// been fully decoded and flushed, and both start the next frame (or skip
// a skippable one) on their own. So: keep calling, including with no
// input left, since a full output buffer can leave decoded data inside
// the library; at the end of the input, a nonzero hint means truncated.

ssize_t FitsDecompress::readZstd(char* buf, size_t nn)
{
  ZSTD_DStream* zs = (ZSTD_DStream*)state_;
  size_t got = 0;

  while (got < nn && !done_ && !failed_) {
    if (inPos_ == inEnd_ && !eof_) {
      if (!fill())
	break;
      continue;
    }

    ZSTD_inBuffer in = {in_+inPos_, inEnd_-inPos_, 0};
    ZSTD_outBuffer out = {buf+got, nn-got, 0};
    size_t rc = ZSTD_decompressStream(zs, &out, &in);
    if (ZSTD_isError(rc)) {
      fail("zstd: %s", ZSTD_getErrorName(rc));
      break;
    }

    inPos_ += in.pos;
    got += out.pos;

    if (in.pos || out.pos)
      pending_ = rc;
    else if (inPos_ == inEnd_ && eof_) {
      if (pending_)
	fail("zstd: truncated data");
      else
	done_ = 1;
    }
    else
      fail("zstd: no progress");
  }

  return got;
}

ssize_t FitsDecompress::readLz4(char* buf, size_t nn)
{
  LZ4F_dctx* lz = (LZ4F_dctx*)state_;
  size_t got = 0;

  while (got < nn && !done_ && !failed_) {
    if (inPos_ == inEnd_ && !eof_) {
      if (!fill())
	break;
      continue;
    }

    size_t inSize = inEnd_-inPos_;
    size_t outSize = nn-got;
    size_t rc = LZ4F_decompress(lz, buf+got, &outSize, in_+inPos_, &inSize,
				NULL);
    if (LZ4F_isError(rc)) {
      fail("lz4: %s", LZ4F_getErrorName(rc));
      break;
    }

    inPos_ += inSize;
    got += outSize;

    if (inSize || outSize)
      pending_ = rc;
    else if (inPos_ == inEnd_ && eof_) {
      if (pending_)
	fail("lz4: truncated data");
      else
	done_ = 1;
    }
    else
      fail("lz4: no progress");
  }

  return got;
}

// The next code, nbits wide, LSB first. 1 for a code, 0 at the end of the
// data (fewer than nbits bits left: the last byte's padding), -1 on a read
// error.
int FitsDecompress::lzwCode(int* code)
{
  FitsLzw* lw = (FitsLzw*)state_;

  while (lw->bitcnt < lw->nbits) {
    if (inPos_ < inEnd_) {
      lw->bitbuf |= (unsigned long)in_[inPos_++] << lw->bitcnt;
      lw->bitcnt += 8;
    }
    else if (!eof_) {
      if (!fill())
	return -1;
    }
    else
      return 0;
  }

  *code = (int)(lw->bitbuf & ((1UL<<lw->nbits)-1));
  lw->bitbuf >>= lw->nbits;
  lw->bitcnt -= lw->nbits;
  lw->segbits += lw->nbits;
  return 1;
}

// compress writes codes in groups of eight - nbits bytes - and, when the
// code width grows or a CLEAR comes, starts the next width at a fresh
// group: the rest of the current group is padding. Skip to its end. The
// groups count from where the current width began, which is byte aligned.
void FitsDecompress::lzwAlign()
{
  FitsLzw* lw = (FitsLzw*)state_;

  unsigned long long group = (unsigned long long)lw->nbits*8;
  unsigned long long rem = lw->segbits % group;
  unsigned long long skip = rem ? group-rem : 0;
  lw->segbits = 0;

  // first what is already in the bit buffer, then whole bytes
  int dd = skip < (unsigned long long)lw->bitcnt ? (int)skip : lw->bitcnt;
  lw->bitbuf >>= dd;
  lw->bitcnt -= dd;
  skip -= dd;

  while (skip >= 8) {
    if (inPos_ < inEnd_) {
      size_t bytes = inEnd_-inPos_;
      if (bytes > skip/8)
	bytes = skip/8;
      inPos_ += bytes;
      skip -= bytes*8;
    }
    else if (!eof_) {
      if (!fill())
	return;
    }
    else
      // the data ends inside the padding: lzwCode will find nothing more
      return;
  }
}

ssize_t FitsDecompress::readCompress(char* buf, size_t nn)
{
  FitsLzw* lw = (FitsLzw*)state_;
  size_t got = 0;

  if (!lw->started) {
    // 1f 9d, then a flags byte: 0x80 block mode, low 5 bits maxbits
    if (inEnd_-inPos_ < 3) {
      fail("compress: truncated header");
      return 0;
    }
    int flags = in_[inPos_+2];
    inPos_ += 3;

    lw->block = flags & 0x80 ? 1 : 0;
    lw->maxbits = flags & 0x1f;
    if (lw->maxbits < 9 || lw->maxbits > 16) {
      fail("compress: unsupported %d-bit codes", lw->maxbits);
      return 0;
    }
    lw->nbits = 9;
    lw->maxcode = (1L<<lw->nbits)-1;
    lw->maxmaxcode = 1L<<lw->maxbits;
    lw->freeEnt = lw->block ? 257 : 256;
    lw->oldcode = -1;
    lw->finchar = 0;
    lw->bitbuf = 0;
    lw->bitcnt = 0;
    lw->segbits = 0;
    lw->started = 1;
  }

  while (got < nn && !done_ && !failed_) {
    // the rest of a string that did not fit last time
    if (lw->stackPos < sizeof(lw->stack)) {
      size_t ss = sizeof(lw->stack) - lw->stackPos;
      if (ss > nn-got)
	ss = nn-got;
      memcpy(buf+got, lw->stack+lw->stackPos, ss);
      lw->stackPos += ss;
      got += ss;
      continue;
    }

    if (lw->freeEnt > lw->maxcode) {
      lzwAlign();
      lw->nbits++;
      lw->maxcode = lw->nbits == lw->maxbits ? lw->maxmaxcode
	: (1L<<lw->nbits)-1;
      continue;
    }

    int code;
    int rr = lzwCode(&code);
    if (rr == 0) {
      done_ = 1;
      break;
    }
    if (rr < 0)
      break;

    if (lw->oldcode == -1) {
      if (code >= 256) {
	fail("compress: corrupt data");
	break;
      }
      lw->oldcode = lw->finchar = code;
      buf[got++] = (char)code;
      continue;
    }

    if (code == 256 && lw->block) {
      // CLEAR: back to 9-bit codes and an empty table, after this
      // width's padding. The string slot after it is 256 itself, which
      // nothing can refer to, as compress does.
      lw->freeEnt = 256;
      lzwAlign();
      lw->nbits = 9;
      lw->maxcode = (1L<<lw->nbits)-1;
      continue;
    }

    int incode = code;
    size_t sp = sizeof(lw->stack);

    if (code >= lw->freeEnt) {
      // the string being defined by this very code (cScSc)
      if (code > lw->freeEnt) {
	fail("compress: corrupt data");
	break;
      }
      lw->stack[--sp] = (unsigned char)lw->finchar;
      code = lw->oldcode;
    }

    while (code >= 256) {
      if (sp == 0) {
	fail("compress: corrupt data");
	break;
      }
      lw->stack[--sp] = lw->suffix[code];
      code = lw->prefix[code];
    }
    if (failed_ || sp == 0) {
      fail("compress: corrupt data");
      break;
    }
    lw->finchar = lw->suffix[code] = (unsigned char)code;
    lw->stack[--sp] = (unsigned char)code;
    lw->stackPos = sp;

    if (lw->freeEnt < lw->maxmaxcode) {
      lw->prefix[lw->freeEnt] = (unsigned short)lw->oldcode;
      lw->suffix[lw->freeEnt] = (unsigned char)lw->finchar;
      lw->freeEnt++;
    }
    lw->oldcode = incode;
  }

  return got;
}
