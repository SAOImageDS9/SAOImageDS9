// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include <stdio.h>
// FreeBSD
#include <unistd.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
#include "alloc.h"

FitsAlloc::FitsAlloc(const char* fn)
{
  parse(fn);
  if (!valid_)
    return;

  // reset
  valid_ =0;

  if (!pName_)
    return;

  // we need the 'b' for windows...
  if (!strncmp(pName_, "stdin", 5) || 
      !strncmp(pName_, "STDIN", 5) || 
      !strncmp(pName_, "-", 1)) {
    int fd = dup(fileno(stdin));
#ifdef _WIN32
    // ... but 'b' does nothing to a descriptor that is already open, and
    // stdin is inherited in text mode: 0x1A ends the data, CR LF reads as
    // LF. A dup keeps that mode, so make the copy binary before reading.
    if (fd != -1)
      _setmode(fd, _O_BINARY);
#endif
    stream_ = fd != -1 ? fdopen(fd, "rb") : NULL;
  }
  else
    stream_ = fopen(pName_, "rb");

  valid_ = stream_ ? 1 : 0;
}

FitsAlloc::~FitsAlloc()
{
  // a failed load is never done(), so close it here, otherwise the file
  // stays open (and on Windows, locked against deletion). A valid
  // stream may still be shared by a FitsMosaicNext* built from this one
  // (see tclfitsy dir), so leave that to done().
  if (!valid_)
    close();
}


