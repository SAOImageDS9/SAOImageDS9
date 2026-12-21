// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include <tkInt.h>

#include "util.h"
#include "frame.h"
#include "fitsimage.h"
#include "analysis.h"

#include "sigbus.h"

#include "tilelocate.h"

// defined in tcliis
// used to pass pointers
extern void* iisptr_;

// Frame Member Functions

Frame::Frame(Tcl_Interp* i, Tk_Canvas c, Tk_Item* item) 
  : FrameBase(i,c,item)
{
  context = new Context();
  context->parent(this);

  currentContext = context;
  keyContext = context;
  
  cmapID = 1;
  bias = 0.5;
  contrast = 1.0;

  colorScale = NULL;

  maskColorName = dupstr("red");
  maskAlpha = 1;
  maskBlend = FitsMask::SCREEN;
  maskMark = FitsMask::NONZERO;
  maskLow = 0;
  maskHigh = 0;
  maskBits = 1;
  maskSystem = Coord::WCS;
}

Frame::~Frame()
{
  if (context)
    delete context;

  if (colorCells)
    delete [] colorCells;

  if (colorScale)
    delete colorScale;

  if (maskColorName)
    delete [] maskColorName;

  if (fadeImg)
    delete [] fadeImg;
}

void Frame::alignWCS() {
  Base::alignWCS();
  updateMaskMatrices();
}

unsigned char* Frame::alphaCompositeMask(unsigned char* src, unsigned char* msk,
					 int width, int height)
{
  unsigned char* sptr = src; // 3 component
  unsigned char* mptr = msk; // 4 component
  float aa = 1-maskAlpha;

  for (int jj=0; jj<height; jj++) {
    for (int ii=0; ii<width; ii++) {
      if (*(mptr+3)) {
	*sptr = (*sptr*aa) + (*mptr++ *maskAlpha);
	sptr++;
	*sptr = (*sptr*aa) + (*mptr++ *maskAlpha);
	sptr++;
	*sptr = (*sptr*aa) + (*mptr++ *maskAlpha);
	sptr++;

	mptr++;
      }
      else {
	mptr+=4;
	sptr+=3;
      }
    }
  }

  return src;
}

unsigned char* Frame::blendSourceMask(unsigned char* dest,
				      unsigned char* src, unsigned char* bg,
				      int width, int height)
{
  unsigned char* dptr = dest; // 4 component
  unsigned char* sptr = src; // 4 component
  unsigned char* bptr = bg; // 4 component

  for (int jj=0; jj<height; jj++) {
    for (int ii=0; ii<width; ii++) {
      if (*(sptr+3)) {
	*dptr++ = *sptr++;
	*dptr++ = *sptr++;
	*dptr++ = *sptr++;
	*dptr++ = *sptr++;
	bptr+=4;
      }
      else {
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	sptr+=4;
      }
    }
  }

  return dest;
}

unsigned char* Frame::blendScreenMask(unsigned char* dest,
				      unsigned char* src, unsigned char* bg,
				      int width, int height)
{
  unsigned char* dptr = dest; // 4 component
  unsigned char* sptr = src; // 4 component
  unsigned char* bptr = bg; // 4 component

  for (int jj=0; jj<height; jj++) {
    for (int ii=0; ii<width; ii++) {
      if (*(sptr+3)) {
	*dptr++ = blendScreenColor(*sptr++,*bptr++);
	*dptr++ = blendScreenColor(*sptr++,*bptr++);
	*dptr++ = blendScreenColor(*sptr++,*bptr++);

	*dptr++ = *sptr++;
	bptr++;
      }
      else {
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	sptr+=4;
      }
    }
  }

  return dest;
}

unsigned char Frame::blendScreenColor(unsigned char src, unsigned char bg)
{
  float sm = src/255.;
  float bm = bg/255.;
  float rr = (bm+sm - bm*sm) * 255.;
  return (unsigned char)rr;
}

unsigned char* Frame::blendDarkenMask(unsigned char* dest,
				      unsigned char* src, unsigned char* bg,
				      int width, int height)
{
  unsigned char* dptr = dest; // 4 component
  unsigned char* sptr = src; // 4 component
  unsigned char* bptr = bg; // 4 component

  for (int jj=0; jj<height; jj++) {
    for (int ii=0; ii<width; ii++) {
      if (*(sptr+3)) {
	*dptr++ = min(*sptr++,*bptr++);
	*dptr++ = min(*sptr++,*bptr++);
	*dptr++ = min(*sptr++,*bptr++);
	*dptr++ = *sptr++;
	bptr++;
      }
      else {
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	sptr+=4;
      }
    }
  }

  return dest;
}

unsigned char* Frame::blendLightenMask(unsigned char* dest,
				       unsigned char* src, unsigned char* bg,
				       int width, int height)
{
  unsigned char* dptr = dest; // 4 component
  unsigned char* sptr = src; // 4 component
  unsigned char* bptr = bg; // 4 component

  for (int jj=0; jj<height; jj++) {
    for (int ii=0; ii<width; ii++) {
      if (*(sptr+3)) {
	*dptr++ = max(*sptr++,*bptr++);
	*dptr++ = max(*sptr++,*bptr++);
	*dptr++ = max(*sptr++,*bptr++);
	*dptr++ = *sptr++;
	bptr++;
      }
      else {
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	*dptr++ = *bptr++;
	sptr+=4;
      }
    }
  }

  return dest;
}

unsigned char* Frame::blendMask(unsigned char* dest, unsigned char* src,
				unsigned char* bg, int width, int height,
				FitsMask::MaskBlend blend)
{
  unsigned char* dptr = dest;
  unsigned char* sptr = src;
  unsigned char* bptr = bg;

  for (int jj=0; jj<height; jj++) {
    for (int ii=0; ii<width; ii++) {
      if (sptr[3]) {
	FitsMask::blendRGB(sptr,bptr,dptr,blend);
	dptr[3] = sptr[3];
      }
      else {
	for (int cc=0; cc<4; cc++)
	  dptr[cc] = bptr[cc];
      }
      dptr += 4;
      sptr += 4;
      bptr += 4;
    }
  }

  return dest;
}

unsigned char* Frame::fillImage(int width, int height,
				Coord::InternalSystem sys)
{
  // we need a colorScale before we can render
  if (!validColorScale())
    return NULL;

  // img
  XColor* bgColor = useBgColor? getXColor(bgColourName) :
    ((WidgetOptions*)options)->bgColor;
  XColor* nanColor = getXColor(nanColourName);
  unsigned char* img = new unsigned char[width*height*3];
  {
    unsigned char* ptr = img;
    for (int jj=0; jj<height; jj++)
      for (int ii=0; ii<width; ii++) {
	*ptr++ = (unsigned char)bgColor->red;
	*ptr++ = (unsigned char)bgColor->green;
	*ptr++ = (unsigned char)bgColor->blue;
      }	
  }

  if (!context->cfits)
    return img;

  // basics
  int length = colorScale->size() - 1;
  const unsigned char* table = colorScale->psColors();

  // Per tile, gathered once rather than per pixel; see tilelocate.h.
  std::vector<TileLocator> tiles;
  tileLocators(tiles, context->cfits, isMosaic(), sys, context->secMode());
  int ntiles = tiles.size();

  // main loop
  unsigned char* dest = img;

  SETSIGBUS
  for (long jj=0; jj<height; jj++) {
    for (long ii=0; ii<width; ii++, dest+=3) {
      for (int kk=0; kk<ntiles; kk++) {
	const TileLocator& tt = tiles[kk];
	double xx, yy;
	if (tt.locate(ii, jj, &xx, &yy)) {
	  double value = tt.ptr->getValueDouble(long(yy)*tt.srcw + long(xx));
	  double ll = tt.ll;
	  double hh = tt.hh;
	  double diff = tt.diff;

	  if (isfinite(diff) && isfinite(value)) {
	    if (value <= ll) {
	      *(dest+2) = table[0];
	      *(dest+1) = table[1];
	      *dest = table[2];
	    }
	    else if (value >= hh) {
	      *(dest+2) = table[length*3];
	      *(dest+1) = table[length*3+1];
	      *dest = table[length*3+2];
	    }
	    else {
	      int l = (int)(((value - ll)/diff * length) + .5);
	      *(dest+2) = table[l*3];
	      *(dest+1) = table[l*3+1];
	      *dest = table[l*3+2];
	    }
	  }
	  else {
	    *(dest+2) = nanColor->blue;
	    *(dest+1) = nanColor->green;
	    *dest = nanColor->red;
	  }

	  break;
	}
      }
    }
  }
  CLEARSIGBUS

  // masks: blend the visible ones together in load order, the first as
  // the backdrop, then composite the result onto the image once
  if (img) {
    unsigned char* msk = NULL;
    for (FitsMask* mptr = mask.begin(); mptr; mptr = mptr->next()) {
      if (!mptr->view())
	continue;

      unsigned char* src = fillMask(mptr, width, height, sys);
      if (!msk) {
	msk = src;
	continue;
      }

      unsigned char* dest = new unsigned char[width*height*4];
      memset(dest,0,width*height*4);
      blendMask(dest,src,msk,width,height,maskBlend);
      delete [] msk;
      delete [] src;
      msk = dest;
    }

    if (msk) {
      alphaCompositeMask(img,msk,width,height);
      delete [] msk;
    }
  }

  if (img)
    if (fadeImg && sys == Coord::WIDGET)
      alphaComposite(img,fadeImg,width,height,fadeAlpha);

  return img;
}

unsigned char* Frame::fillMask(FitsMask* msk, int width, int height,
			       Coord::InternalSystem sys)
{
  // img
  unsigned char* img = new unsigned char[width*height*4];
  memset(img,0,width*height*4);

  Context* cc = msk->context();
  FitsImage* currentMsk = cc->fits;
  FitsMask::MaskType mark = msk->mark();
  double low = msk->low();
  double high = msk->high();
  unsigned long long bits = msk->bits();

  XColor* maskColor = getXColor(msk->colorName());

  if (!currentMsk)
    return img;

  // per tile; see tilelocate.h
  std::vector<TileLocator> tiles;
  tileLocators(tiles, currentMsk, cc->isMosaic(), sys, cc->secMode());
  int ntiles = tiles.size();

  // main loop
  unsigned char* dest = img;

  SETSIGBUS
  for (long jj=0; jj<height; jj++) {
    for (long ii=0; ii<width; ii++, dest+=4) {
      for (int kk=0; kk<ntiles; kk++) {
	const TileLocator& tt = tiles[kk];
	double xx, yy;
	if (tt.locate(ii, jj, &xx, &yy)) {
	  float value = tt.ptr->getValueFloat(long(yy)*tt.srcw + long(xx));

	  switch (mark) {
	  case FitsMask::ZERO:
	    if (value==0) {
	      *dest = ((unsigned char)maskColor->red);
	      *(dest+1) = ((unsigned char)maskColor->green);
	      *(dest+2) = ((unsigned char)maskColor->blue);
	      *(dest+3) = 1;
	    }
	    break;
	  case FitsMask::NONZERO:
	    if (value!=0) {
	      *dest = ((unsigned char)maskColor->red);
	      *(dest+1) = ((unsigned char)maskColor->green);
	      *(dest+2) = ((unsigned char)maskColor->blue);
	      *(dest+3) = 1;
	    }
	    break;
	  case FitsMask::NaN:
	    if (isnan(value) || isinf(value)) {
	      *dest = ((unsigned char)maskColor->red);
	      *(dest+1) = ((unsigned char)maskColor->green);
	      *(dest+2) = ((unsigned char)maskColor->blue);
	      *(dest+3) = 1;
	    }
	    break;
	  case FitsMask::NONNaN:
	    if (!isnan(value) && !isinf(value)) {
	      *dest = ((unsigned char)maskColor->red);
	      *(dest+1) = ((unsigned char)maskColor->green);
	      *(dest+2) = ((unsigned char)maskColor->blue);
	      *(dest+3) = 1;
	    }
	    break;
	  case FitsMask::RANGE:
	    if (value>=low && value<=high) {
	      *dest = ((unsigned char)maskColor->red);
	      *(dest+1) = ((unsigned char)maskColor->green);
	      *(dest+2) = ((unsigned char)maskColor->blue);
	      *(dest+3) = 1;
	    }
	    break;
	  case FitsMask::LOGICALAND: {
	    // bit flags (e.g. JWST/Roman DQ): read as double, which holds
	    // any 32-bit value exactly, not float, which does not
	    double dv =
	      tt.ptr->getValueDouble(long(yy)*tt.srcw + long(xx));
	    if (FitsMask::toBits(dv) & bits) {
	      *dest = ((unsigned char)maskColor->red);
	      *(dest+1) = ((unsigned char)maskColor->green);
	      *(dest+2) = ((unsigned char)maskColor->blue);
	      *(dest+3) = 1;
	    }
	    break;
	  }
	  }

	  break;
	}
      }
    }
  }
  CLEARSIGBUS

  return img;
}

int Frame::isIIS() 
{
  return context->cfits && context->cfits->isIIS();
}

void Frame::pushMatrices()
{
  // alway identity
  Matrix rgbToRef; 
  Base::pushMatrices(keyContext->fits, rgbToRef);

  // now any masks
  FitsMask* msk = mask.tail();
  while (msk) {
    Base::pushMatrices(msk->context()->fits, msk->mm());
    msk = msk->previous();
  }
}

void Frame::pushMagnifierMatrices()
{
  Base::pushMagnifierMatrices(keyContext->fits);

  // now any masks
  FitsMask* msk = mask.tail();
  while (msk) {
    Base::pushMagnifierMatrices(msk->context()->fits);
    msk = msk->previous();
  }
}

void Frame::pushPannerMatrices()
{
  Base::pushPannerMatrices(keyContext->fits);

  // now any masks
  FitsMask* msk = mask.tail();
  while (msk) {
    Base::pushPannerMatrices(msk->context()->fits);
    msk = msk->previous();
  }
}

void Frame::pushPSMatrices(float scale, int width, int height)
{
  Base::pushPSMatrices(keyContext->fits, scale, width, height);

  // now any masks
  FitsMask* msk = mask.tail();
  while (msk) {
    Base::pushPSMatrices(msk->context()->fits, scale, width, height);
    msk = msk->previous();
  }
}

void Frame::reset()
{
  // don't change cmap
  // cmapID = 1;
  //  bias = 0.5;
  //  contrast = 1.0;
  context->resetSecMode();
  context->updateClip();
  
  Base::reset();
}

void Frame::updateMaskMatrices()
{
  // A local, as in FrameA::updateAlignmentMatrices(): a mask with no WCS
  // yet must not downgrade maskSystem for good.
  Coord::CoordSystem sys = maskSystem;

  // image,pysical,amplifier,detector are ok, check for wcs
  if (sys >= Coord::WCS) {
    FitsMask* mptr = mask.head();
    while (mptr) {
      if (mptr->context()->fits && !mptr->context()->fits->hasWCS(sys)) {
	sys = Coord::IMAGE;
	break;
      }
      mptr = mptr->next();
    }
  }

  // mask align
  FitsMask* mptr = mask.head();
  while (mptr) {
    mptr->mm().identity();

    // D-2a: over a mosaic on a TAN grid, a single-image mask is placed on
    // that grid like a mosaic tile - footprint affine plus a warp - so a
    // distorted mask lines up as exactly as the tiles do. Cached like a
    // tile's warp; any other mask system clears it.
    FitsImage* mfits = mptr->context()->fits;
    if (mfits && !mfits->nextMosaic() && !mfits->nextSlice()) {
      FitsImage* kfits = keyContext->fits;
      double tol = Context::mosaicWarpTol();
      int ontan = sys >= Coord::WCS && kfits &&
	kfits->mosaicOnTan() && mfits->hasWCS(sys) && tol > 0;
      if (ontan && mfits->warpCached(kfits->wcsKey(), sys, tol)) {
	mptr = mptr->next();
	continue;
      }
      if (ontan) {
	void* tan = mosaicTanRef(kfits, sys, Coord::ICRS);
	Matrix aff;
	TileWarp* ww = NULL;
	int ok = tan && calcAlignWarpTan(tan, mfits, sys, Coord::ICRS,
					 tol, &aff, &ww);
	mosaicTanFree(tan);
	if (ok) {
	  mfits->setwcsToRef(aff);
	  mfits->setWarp(ww);
	  mfits->setWarpCached(kfits->wcsKey(), sys, tol);
	  mptr = mptr->next();
	  continue;
	}
      }
      // a single image's wcsToRef_ is the identity otherwise
      mfits->setwcsToRef(Matrix());
      mfits->setWarp(NULL);
      mfits->clearWarpCached();
    }

    if (mptr->context()->fits && keyContext->fits) {
      switch (sys) {
      case Coord::IMAGE:
	// nothing to do here
	break;
      case Coord::PHYSICAL:
	mptr->mm() = mptr->context()->fits->imageToPhysical *
	  keyContext->fits->physicalToImage;
	break;
      case Coord::AMPLIFIER:
	mptr->mm() = mptr->context()->fits->imageToAmplifier *
	  keyContext->fits->amplifierToImage;
	break;
      case Coord::DETECTOR:
	mptr->mm() = mptr->context()->fits->imageToDetector *
	  keyContext->fits->detectorToImage;
	break;
      default:
	mptr->mm() = calcAlignRef(keyContext->fits, mptr->context()->fits,
				  sys, sys, Coord::ICRS);
	break;
      }
    }
    mptr = mptr->next();
  }
}

void Frame::unloadFits()
{
  if (DebugPerf)
    cerr << "Frame::unloadFits()" << endl;

  // clean up from iis if needed
  if (isIIS())
    context->resetIIS();

  context->unload();

  // delete any masks
  mask.deleteAll();

  Base::unloadFits();
}

void Frame::updateColorCells(int cnt)
{
  if (!cellsptr_ || !cellsparentptr_)
    return;

  unsigned char* cells = (unsigned char*)cellsptr_;
  colorCount = cnt;
  if (colorCells)
    delete [] colorCells;
  colorCells = new unsigned char[cnt*3];
  memcpy(colorCells, cells, cnt*3);

  // clear
  cellsptr_ =NULL;
  cellsparentptr_ =NULL;
}

void Frame::updateColorScale()
{
  // we need colors before we can construct a scale

  if (!colorCells)
    return;

  if (colorScale)
    delete colorScale;

  switch (context->colorScaleType()) {
  case FrScale::LINEARSCALE:
    colorScale =
      new LinearScale(colorCount, colorCells, colorCount);
    break;
  case FrScale::LOGSCALE:
    colorScale =
      new LogScale(SCALESIZE, colorCells, colorCount, context->expo());
    break;
  case FrScale::POWSCALE:
    colorScale =
      new PowScale(SCALESIZE, colorCells, colorCount, context->expo());
    break;
  case FrScale::SQRTSCALE:
    colorScale = 
      new SqrtScale(SCALESIZE, colorCells, colorCount);
    break;
  case FrScale::SQUAREDSCALE:
    colorScale =
      new SquaredScale(SCALESIZE, colorCells, colorCount);
    break;
  case FrScale::ASINHSCALE:
    colorScale =
      new AsinhScale(SCALESIZE, colorCells, colorCount);
    break;
  case FrScale::SINHSCALE:
    colorScale =
      new SinhScale(SCALESIZE, colorCells, colorCount);
    break;
  case FrScale::GHSSCALE:
    colorScale =
      new GhsScale(colorCells, colorCount, context->ghs(),
		   context->low(), context->high());
    break;
  case FrScale::HISTEQUSCALE:
    colorScale =
      new HistEquScale(SCALESIZE, colorCells, colorCount, 
		       context->histequ(), HISTEQUSIZE); 
    break;
  case FrScale::IISSCALE:
    colorScale =
      new IISScale(colorCells, colorCount);
    break;
  }
}

// Commands

void Frame::getMaskColorCmd()
{
  Tcl_AppendResult(interp, maskColorName, NULL);
}

void Frame::printMaskMark(FitsMask::MaskType mm, unsigned long long bb)
{
  switch (mm) {
  case FitsMask::ZERO:
    Tcl_AppendResult(interp, "zero", NULL);
    break;
  case FitsMask::NONZERO:
    Tcl_AppendResult(interp, "nonzero", NULL);
    break;
  case FitsMask::NaN:
    Tcl_AppendResult(interp, "nan", NULL);
    break;
  case FitsMask::NONNaN:
    Tcl_AppendResult(interp, "nonnan", NULL);
    break;
  case FitsMask::RANGE:
    Tcl_AppendResult(interp, "range", NULL);
    break;
  case FitsMask::LOGICALAND: {
    ostringstream str;
    str << "logicaland " << bb << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
    break;
  }
  }
}

void Frame::getMaskMarkCmd()
{
  printMaskMark(maskMark, maskBits);
}

void Frame::getMaskRangeCmd()
{
  ostringstream str;
  str << maskLow << ' ' << maskHigh << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Frame::getMaskSystemCmd()
{
  printCoordSystem(maskSystem);
}

void Frame::getMaskTransparencyCmd()
{
  printDouble((1-maskAlpha)*100.);
}

void Frame::getMaskBlendCmd()
{
  Tcl_AppendResult(interp, FitsMask::blendName(maskBlend), NULL);
}

void Frame::maskClearCmd()
{
  mask.deleteAll();
  update(BASE);
}

void Frame::getMaskCountCmd()
{
  printInteger(mask.count());
}

void Frame::maskColorCmd(const char* color)
{
  if (maskColorName)
    delete [] maskColorName;

  maskColorName = dupstr(color);
}

void Frame::maskSystemCmd(Coord::CoordSystem sys)
{
  maskSystem = sys;
  updateMaskMatrices();
  update(MATRIX);
}

void Frame::maskTransparencyCmd(float tt)
{
  maskAlpha = 1-(tt/100.);
  update(BASE);
}

void Frame::maskBlendCmd(FitsMask::MaskBlend bl)
{
  maskBlend =bl;
  update(BASE);
}

// Per-mask commands. Masks are numbered 1..count in load order, which is
// also blend order (mask 1 is the first backdrop). An index out of range
// is an error rather than clamped, so a script's typo can't edit the wrong
// mask. The unindexed mask color/mark/range commands above are unchanged:
// they set the defaults for the next mask loaded.

FitsMask* Frame::findMask(int nn)
{
  // begin()/next() on the mask itself, not List::head()/next(), which
  // move the list's shared cursor
  if (nn < 1)
    return NULL;

  FitsMask* mptr = mask.begin();
  for (int ii=1; mptr && ii<nn; ii++)
    mptr = mptr->next();

  return mptr;
}

void Frame::getMaskColorCmd(int nn)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  Tcl_AppendResult(interp, mptr->colorName(), NULL);
}

void Frame::getMaskMarkCmd(int nn)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  printMaskMark(mptr->mark(), mptr->bits());
}

void Frame::getMaskRangeCmd(int nn)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  ostringstream str;
  str << mptr->low() << ' ' << mptr->high() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Frame::getMaskViewCmd(int nn)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  printInteger(mptr->view() ? 1 : 0);
}

void Frame::getMaskFileNameCmd(int nn, FileNameType type)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  FitsImage* ptr = mptr->context()->fits;
  if (ptr)
    Tcl_AppendResult(interp, ptr->getFileName(type), NULL);
}

void Frame::maskColorCmd(int nn, const char* color)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr || !getXColor(color)) {
    result = TCL_ERROR;
    return;
  }
  mptr->setColorName(color);
  update(BASE);
}

void Frame::maskMarkCmd(int nn, FitsMask::MaskType mm)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  mptr->setMark(mm);
  update(BASE);
}

void Frame::maskMarkCmd(int nn, FitsMask::MaskType mm, double bb)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  mptr->setMark(mm);
  mptr->setBits(FitsMask::toBits(bb));
  update(BASE);
}

void Frame::maskRangeCmd(int nn, double ll, double hh)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  mptr->setRange(ll,hh);
  update(BASE);
}

void Frame::maskViewCmd(int nn, int vv)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  mptr->setView(vv);
  update(BASE);
}

// Delete one mask; the ones after it move down a number.
void Frame::maskDeleteCmd(int nn)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  mask.extractNext(mptr);
  delete mptr;
  update(BASE);
}

// Up/down swap a mask with its neighbour, toward mask 1 (the first
// backdrop) or away from it; as FrameMultiColor's layer up/down, a move
// past either end does nothing. Each mask keeps its own alignment matrix,
// so only the blend order changes.
void Frame::maskUpCmd(int nn)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  FitsMask* prev = mptr->previous();
  if (!prev)
    return;
  mask.extractNext(mptr);
  mask.insertPrev(prev, mptr);
  update(BASE);
}

void Frame::maskDownCmd(int nn)
{
  FitsMask* mptr = findMask(nn);
  if (!mptr) {
    result = TCL_ERROR;
    return;
  }
  FitsMask* next = mptr->next();
  if (!next)
    return;
  mask.extractNext(mptr);
  mask.insertNext(next, mptr);
  update(BASE);
}

void Frame::colormapCmd(int id, float b, float c, int i, int cnt)
{
  cmapID = id;
  bias = b;
  contrast = c;
  colorbarBias = b;
  colorbarContrast = c;
  invert = i;

  updateColorCells(cnt);
  updateColorScale();
  update(BASE);
}

void Frame::getColorbarCmd()
{
  ostringstream str;
  str << cmapID << ' ' << bias << ' ' << contrast << ' ' << invert << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Frame::getTypeCmd()
{
  Tcl_AppendResult(interp, "base", NULL);
}

void Frame::iisCmd(int width, int height)
{
  unloadAllFits();
  context->setIIS();

  FitsImage* img = new FitsImageIIS(currentContext, interp, width, height);
  loadDone(currentContext->load(ALLOC, "", img));
}

void Frame::iisEraseCmd()
{
  if (context->cfits)
    ((FitsImageIIS*)context->cfits)->iisErase();
}

void Frame::iisGetCmd(int xx, int yy, int dx, int dy)
{
  if (context->cfits) {
    char* buf = ((FitsImageIIS*)context->cfits)->iisGet(xx,yy,dx,dy);
    memcpy((char*)iisptr_, buf, dx*dy);
    delete [] buf;
  }
}

void Frame::iisSetCmd(int xx, int yy, int dx, int dy)
{
  if (context->cfits)
    ((FitsImageIIS*)context->cfits)->iisSet((const char*)iisptr_,
					    xx, yy, dx, dy);
}

void Frame::iisWCSCmd(const Matrix& mx, const Vector& z, int zt)
{
  if (context->cfits)
    ((FitsImageIIS*)context->cfits)->iisWCS(mx, z, zt);
}

void Frame::savePhotoCmd(const char* ph)
{
  FitsImage* fits = currentContext->cfits;
  if (!fits)
    return;

  // basics
  int length = colorScale->size() - 1;
  const unsigned char* table = colorScale->psColors();

  // variable
  FitsBound* params = fits->getDataParams(context->secMode());
  double ll = fits->low();
  double hh = fits->high();
  double diff = hh - ll;

  int width = params->xmax - params->xmin;
  int height = params->ymax - params->ymin;

  XColor* nanColor = getXColor(nanColourName);

  // photo
  if (*ph == '\0') {
    Tcl_AppendResult(interp, "bad image name ", NULL);
    return;
  }
  Tk_PhotoHandle photo = Tk_FindPhoto(interp, ph);
  if (!photo) {
    Tcl_AppendResult(interp, "bad image handle ", NULL);
    return;
  }
  if (Tk_PhotoSetSize(interp, photo, width, height) != TCL_OK) {
    Tcl_AppendResult(interp, "bad photo set size ", NULL);
    return;
  }    
  Tk_PhotoBlank(photo);
  Tk_PhotoImageBlock block;
  if (!Tk_PhotoGetImage(photo,&block)) {
    Tcl_AppendResult(interp, "bad image block ", NULL);
    return;
  }

  if (block.pixelSize<4) {
    Tcl_AppendResult(interp, "bad pixel size ", NULL);
    return;
  }

  // main loop
  SETSIGBUS
  unsigned char* dest = block.pixelPtr;
  for (long jj=params->ymax-1; jj>=params->ymin; jj--) {
    for (long ii=params->xmin; ii<params->xmax; ii++, dest += block.pixelSize) {
      double value = fits->getValueDouble(Vector(ii,jj));

      if (isfinite(diff) && isfinite(value)) {
	if (value <= ll) {
	  *(dest+block.offset[0]) = table[2];
	  *(dest+block.offset[1]) = table[1];
	  *(dest+block.offset[2]) = table[0];
	  *(dest+block.offset[3]) = 255;
	}
	else if (value >= hh) {
	  *(dest+block.offset[0]) = table[length*3+2];
	  *(dest+block.offset[1]) = table[length*3+1];
	  *(dest+block.offset[2]) = table[length*3];
	  *(dest+block.offset[3]) = 255;
	}
	else {
	  int l = (int)(((value - ll)/diff * length) + .5);
	  *(dest+block.offset[0]) = table[l*3+2];
	  *(dest+block.offset[1]) = table[l*3+1];
	  *(dest+block.offset[2]) = table[l*3];
	  *(dest+block.offset[3]) = 255;
	}
      }
      else {
	*(dest+block.offset[0]) = nanColor->red;
	*(dest+block.offset[1]) = nanColor->green;
	*(dest+block.offset[2]) = nanColor->blue;
	*(dest+block.offset[3]) = 255;
      }
    }
  }
  CLEARSIGBUS

  if (Tk_PhotoPutBlock(interp, photo, &block, 0, 0, width, height, 
			TK_PHOTO_COMPOSITE_SET) != TCL_OK) {
    Tcl_AppendResult(interp, "bad put block ", NULL);
    return;
  }
}
