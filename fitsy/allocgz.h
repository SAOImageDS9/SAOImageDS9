// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#ifndef __fitsallocgz_h__
#define __fitsallocgz_h__

#include "strm.h"
#include "decompress.h"

class FitsAllocGZ : public virtual FitsStream<FitsDecompress*> {
public:
  FitsAllocGZ(const char*);
  virtual ~FitsAllocGZ();
};

class FitsFitsAllocGZ : public FitsAllocGZ, public FitsFitsStream<FitsDecompress*> {
public:
  FitsFitsAllocGZ(const char* fn, FlushMode flush) 
    : FitsAllocGZ(fn), FitsFitsStream<FitsDecompress*>(flush) {}
  FitsFitsAllocGZ(const char* fn, ScanMode mode, FlushMode flush) 
    : FitsAllocGZ(fn), FitsFitsStream<FitsDecompress*>(mode, flush) {}
};

class FitsFitsNextAllocGZ : public FitsFitsNextStream<FitsDecompress*> {
public:
  FitsFitsNextAllocGZ(FitsFile* prev) : FitsFitsNextStream<FitsDecompress*>(prev) {}
};

class FitsArrAllocGZ : public FitsAllocGZ, FitsArrStream<FitsDecompress*> {
public:
  FitsArrAllocGZ(const char* fn, FlushMode flush) 
    : FitsAllocGZ(fn), FitsArrStream<FitsDecompress*>(flush) {}
};

class FitsMosaicAllocGZ : public FitsAllocGZ, FitsMosaicStream<FitsDecompress*> {
public:
  FitsMosaicAllocGZ(const char* fn, FlushMode flush) 
    : FitsAllocGZ(fn), FitsMosaicStream<FitsDecompress*>(flush) {}
};

class FitsMosaicNextAllocGZ : public FitsMosaicNextStream<FitsDecompress*> {
public:
  FitsMosaicNextAllocGZ(FitsFile* prev, FlushMode flush) 
    : FitsMosaicNextStream<FitsDecompress*>(prev, flush) {}
};

#endif
