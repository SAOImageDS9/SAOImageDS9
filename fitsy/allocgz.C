// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include <unistd.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
#include "allocgz.h"

// The `allocgz' loader. The name is historical: it read through zlib's
// gzopen, which passes an uncompressed file through unchanged. It now
// reads through FitsDecompress (decompress.C), which does the same for
// plain files and also decodes bzip2, zstd, lz4 and .Z -
// TODO_decompress.md steps 3 and 4. Every allocgz load, stdin and mosaics included, gets them.
// On Windows every FITS image load is an allocgz load (ProcessLoad).

FitsAllocGZ::FitsAllocGZ(const char* fn)
{
  parse(fn);
  if (!valid_)
    return;

  // reset
  valid_ =0;

  if (!pName_)
    return;

  if (!strncmp(pName_, "stdin", 5) ||
      !strncmp(pName_, "STDIN", 5) ||
      !strncmp(pName_, "-", 1)) {
    int fd = dup(STDIN_FILENO);
#ifdef _WIN32
    // ... but 'b' does nothing to a descriptor that is already open, and
    // stdin is inherited in text mode: 0x1A ends the data, CR LF reads as
    // LF. A dup keeps that mode, so make the copy binary before reading.
    if (fd != -1)
      _setmode(fd, _O_BINARY);
#endif
    // FitsDecompress takes the descriptor over and closes it
    stream_ = new FitsDecompress(fd);
  }
  else
    stream_ = new FitsDecompress(pName_);

  if (!stream_->isValid()) {
    delete stream_;
    stream_ = NULL;
  }

  valid_ = stream_ ? 1 : 0;
}

FitsAllocGZ::~FitsAllocGZ()
{
  // a failed load is never done(), so close it here, otherwise the file
  // stays open (and on Windows, locked against deletion). A valid
  // stream may still be shared by a FitsMosaicNext* built from this one
  // (see tclfitsy dir), so leave that to done().
  if (!valid_)
    close();
}

