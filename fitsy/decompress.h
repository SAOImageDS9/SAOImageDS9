// Copyright (C) 1999-2026
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#ifndef __fitsdecompress_h__
#define __fitsdecompress_h__

#include <stdio.h>
#include <sys/types.h>

// A whole compressed file (or stream) decoded with the vendored
// libraries rather than an external program - TODO_decompress.md step 1.
//
// The format is taken from the first bytes, with the same signatures as
// DecompressType in ds9/library/decompress.tcl. Those bytes are peeked
// into a buffer, never seeked back over, so stdin and pipes work.
// Anything that is not a known signature is NONE and passes through
// unchanged, as gzopen does.
//
// .Z (Unix compress, LZW) is decoded by code here; there is no library.
// Unlike the others it has no end marker and no checksum, so a .Z file cut
// short at a code boundary cannot be told from a whole one: it decodes to
// less data, without an error. (gzip -d and uncompress cannot tell either.)
// FITS images still refuse it, since the header says how much data there
// must be.
//
// Every format reads back-to-back members (gzip, bzip2) or frames
// (zstd, lz4), as the command-line tools do. Data after the last gzip
// or bzip2 member that is not another member is ignored, again as the
// tools do; zstd and lz4 treat it as an error.
//
// A truncated file is an error, never a clean end of data. read()
// hands back whatever decoded before the error and returns -1 on the
// next call.
//
// This is for whole files. The ASDF and XISF readers decode their own
// blocks (block formats, different framing) and share nothing with it.

class FitsDecompress {
 public:
  enum Type {NONE, GZIP, BZIP2, ZSTD, LZ4, COMPRESS, XZ};

 private:
  FILE* fd_;		// NULL when decoding from memory
  int valid_;
  Type type_;
  int eof_;		// input exhausted
  int done_;		// output finished cleanly
  int failed_;		// error_ is set; read() returns -1
  char error_[256];

  // compressed input not yet consumed
  unsigned char* in_;
  int inOwned_;		// in_ is ours to delete (not the caller's memory)
  size_t inSize_;	// allocated
  size_t inPos_;	// next unread byte
  size_t inEnd_;	// one past the last byte read

  // per-format decoder state, opaque so this header needs none of the
  // libraries' headers
  void* state_;
  int memberEnd_;	// gzip/bzip2: a member just ended
  size_t pending_;	// zstd/lz4: nonzero while inside a frame

  void init();
  void detect();
  int fill();
  void fail(const char* fmt, ...);

  ssize_t readNone(char*, size_t);
  ssize_t readGzip(char*, size_t);
  ssize_t readBzip2(char*, size_t);
  ssize_t readZstd(char*, size_t);
  ssize_t readLz4(char*, size_t);
  ssize_t readCompress(char*, size_t);
  int lzwCode(int*);
  void lzwAlign();

 public:
  // fn: a file name. fd: an open descriptor, which this takes over and
  // closes (on Windows the caller sets it binary first, see allocgz.C).
  FitsDecompress(const char* fn);
  FitsDecompress(int fd);
  // the whole compressed file, already in memory; not copied, so it must
  // outlive this object. For callers that open files their own way (Tcl
  // channels take UTF-8 names on every platform; fopen does not on Windows).
  FitsDecompress(const void* buf, size_t len);
  ~FitsDecompress();

  int isValid() {return valid_;}
  Type type() {return type_;}
  static const char* typeName(Type);

  // Fill buf with up to n decoded bytes; returns fewer only at the end of
  // the data or on an error. 0 at a clean end, -1 on an error (see
  // error()). Data decoded before an error is returned first.
  ssize_t read(char* buf, size_t n);
  const char* error() {return error_;}
};

#endif
