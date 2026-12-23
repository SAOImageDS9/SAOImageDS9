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
  default:
    // .Z and xz: TODO_decompress.md steps 4 and 5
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
