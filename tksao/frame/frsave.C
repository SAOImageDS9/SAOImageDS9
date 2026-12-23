// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include "util.h"
#include "context.h"
#include "composite.h"
#include "framebase.h"
#include "tilelocate.h"
#include "framemulticolor.h"
#include "framergb.h"
#include "fitsimage.h"
#include "outfile.h"
#include "outchannel.h"
#include "outsocket.h"
#include "sigbus.h"
#include "wcsast.h"

void Base::saveFits(OutFitsStream& str)
{
  if (isFrameMultiColor()) {
    ((FrameMultiColor*)this)->saveMultiColorFits(str);
    return;
  }

  FitsImage* ptr = currentContext->fits;
  if (!ptr) 
    return;

  int dd = currentContext->naxis(2);
  if (!ptr->isIIS()) {
    ptr->saveFitsHeader(str,dd);
    size_t cnt =0;
    FitsImage* sptr = ptr;
    while (sptr) {
      cnt += sptr->saveFits(str);
      sptr = sptr->nextSlice();
    }
    ptr->saveFitsPad(str,cnt,'\0');
  }
  else {
    ptr->saveFitsIISHeader(str);
    size_t cnt = ptr->saveFitsIIS(str);
    ptr->saveFitsPad(str,cnt,'\0');
  }
}

void Base::savePixelMask(OutFitsStream& str)
{
  FitsImage* ptr = currentContext->cfits;
  if (!ptr)
    return;

  const int width = ptr->width();
  const int height = ptr->height();
  const size_t npixel = size_t(width) * size_t(height);
  short* mask = new short[npixel];
  memset(mask, 0, npixel * sizeof(short));

  // Includes assign their region ID.  Excludes are applied in a second pass
  // and therefore always clear pixels, regardless of marker list order.
  for (int include=1; include>=0; include--) {
    for (Marker* mk=userMarkers.begin(); mk; mk=mk->next()) {
      if (mk->getProperty(Marker::INCLUDE) != include)
	continue;

      const short value = include ? (short)mk->getId() : 0;
      Composite* composite = !strncmp(mk->getType(),"composite",9) ?
	(Composite*)mk : NULL;
      List<Marker> compositeMembers;
      if (composite)
	composite->copyRegionMembers(compositeMembers);
      for (int jj=0; jj<height; jj++) {
	for (int ii=0; ii<width; ii++) {
	  Vector pixel = ptr->dataToRefV(Vector(ii,jj) + Vector(.5,.5));
	  Vector canvas = pixel*refToCanvas;
	  int inside = composite ?
	    composite->isInRegion(canvas,compositeMembers) : mk->isIn(canvas);
	  if (inside)
	    mask[size_t(jj)*width+ii] = value;
	}
      }
    }
  }

  // Start with a valid primary image header, then preserve all non-structural
  // cards from the current image.  This also handles frames loaded from an
  // image extension, whose source header begins with XTENSION rather than
  // SIMPLE.  Scaling and checksum cards cannot describe the new mask data.
  FitsHead head(width, height, 1, 16);
  FitsHead* src = ptr->head();
  char* card = src->cards();
  for (int ii=0; ii<src->ncard(); ii++, card+=FTY_CARDLEN) {
    if (!strncmp(card,"END",3))
      break;
    if (!strncmp(card,"SIMPLE",6) || !strncmp(card,"XTENSION",8) ||
	!strncmp(card,"BITPIX",6) || !strncmp(card,"NAXIS",5) ||
	!strncmp(card,"PCOUNT",6) || !strncmp(card,"GCOUNT",6) ||
	!strncmp(card,"TFIELDS",7) || !strncmp(card,"THEAP",5) ||
	!strncmp(card,"TTYPE",5) || !strncmp(card,"TFORM",5) ||
	!strncmp(card,"TUNIT",5) || !strncmp(card,"TSCAL",5) ||
	!strncmp(card,"TZERO",5) || !strncmp(card,"TNULL",5) ||
	!strncmp(card,"TDISP",5) || !strncmp(card,"TDIM",4) ||
	!strncmp(card,"ZIMAGE",6) || !strncmp(card,"ZBITPIX",7) ||
	!strncmp(card,"ZNAXIS",6) || !strncmp(card,"ZTILE",5) ||
	!strncmp(card,"ZCMPTYPE",8) || !strncmp(card,"ZNAME",5) ||
	!strncmp(card,"ZVAL",4) ||
	!strncmp(card,"BSCALE",6) || !strncmp(card,"BZERO",5) ||
	!strncmp(card,"BLANK",5) || !strncmp(card,"CHECKSUM",8) ||
	!strncmp(card,"DATASUM",7))
      continue;
    head.cardins(card,NULL);
  }
  str.write(head.cards(), head.headbytes());

  const size_t nbytes = npixel * sizeof(short);
  if (lsb())
    str.writeSwap((char*)mask, nbytes, 16);
  else
    str.write((char*)mask, nbytes);
  ptr->saveFitsPad(str, nbytes, '\0');

  delete [] mask;
}

void Base::saveFitsTable(OutFitsStream& str)
{
  FitsImage* ptr = currentContext->fits;
  if (ptr) {
    if (ptr->isTable())
      ptr->saveFitsTable(str);
    else {
      Tcl_AppendResult(interp, " not a fits table", NULL);
      result = TCL_ERROR;
    }
  }
}

void Base::saveFitsSlice(OutFitsStream& str)
{
  FitsImage* ptr = currentContext->cfits;
  if (!ptr) 
    return;

  ptr->saveFitsHeader(str,1);
  size_t cnt = ptr->saveFits(str);
  ptr->saveFitsPad(str,cnt,'\0');
}

void Base::saveFitsExtCube(OutFitsStream& str)
{
  FitsImage* ptr = currentContext->fits;
  if (!ptr) 
    return;

  ptr->saveFitsPrimHeader(str);
  while (ptr) {
    ptr->saveFitsXtHeader(str, 1);
    size_t cnt = ptr->saveFits(str);
    ptr->saveFitsPad(str,cnt,'\0');
    ptr = ptr->nextSlice();
  }
}

void Base::saveFitsMosaic(OutFitsStream& str, int which)
{
  FitsImage* ptr = currentContext->fits;
  int dd = currentContext->naxis(2);

  // which 1 to n
  which--;
  while (ptr && which) {
    ptr = ptr->nextMosaic();
    which--;
  }

  if (!ptr)
    return;

  ptr->saveFitsHeader(str,dd);
  size_t cnt =0;
  FitsImage* sptr = ptr;
  while (sptr) {
    cnt += sptr->saveFits(str);
    sptr = sptr->nextSlice();
  }
  ptr->saveFitsPad(str,cnt,'\0');
}

void Base::saveFitsMosaicImage(OutFitsStream& str)
{
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  int dd = currentContext->naxis(2);
  ptr->saveFitsPrimHeader(str);
  while (ptr) {
    ptr->saveFitsXtHeader(str,dd);
    size_t cnt =0;
    FitsImage* sptr = ptr;
    while (sptr) {
      cnt += sptr->saveFits(str);
      sptr = sptr->nextSlice();
    }
    ptr->saveFitsPad(str,cnt,'\0');
    ptr = ptr->nextMosaic();
  }
}

void Base::saveNRRD(OutFitsStream& str, FitsFile::ArchType endian)
{
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  // set endian if needed
  if (endian == FitsFile::NATIVE) {
    if (lsb())
      endian = FitsFile::LITTLE;
    else
      endian = FitsFile::BIG;
  }

  // dump header
  ostringstream hstr;
  hstr << "NRRD0002" << endl;
  if (currentContext->naxis(2)>1) {
    hstr << "dimension: 3" << endl;
    hstr << "sizes: " << ptr->naxis(0) << ' ' << ptr->naxis(1) << ' '
	 << currentContext->naxis(2) << endl;
  }
  else {
    hstr << "dimension: 2" << endl;
    hstr << "sizes: " << ptr->naxis(0) << ' ' << ptr->naxis(1) << endl;
  }
  switch (ptr->bitpix()) {
  case 8:
    hstr << "type: char" << endl;
    break;
  case 16:
    hstr << "type: short" << endl;
    break;
  case 32:
    hstr << "type: int" << endl;
    break;
  case 64:
    hstr << "type: longlong" << endl;
    break;
  case -32:
    hstr << "type: float" << endl;
    break;
  case -64:
    hstr << "type: double" << endl;
    break;
  }
  if (abs(ptr->bitpix()) > 8) {
    switch (endian) {
    case FitsFile::LITTLE:
      hstr << "endian: little" << endl;
      break;
    case FitsFile::BIG:
      hstr << "endian: big" << endl;
      break;
    default:
      // na
      break;
    }
  }
  hstr << "encoding: raw" << endl;
  // very important
  hstr << endl;

  str.write((char*)hstr.str().c_str(),hstr.str().length());

  // now dump each slice
  while (ptr) {
    ptr->saveArray(str,endian);
    ptr = ptr->nextSlice();
  }
}

void Base::saveENVI(ostream& hstr, OutFitsStream& fstr, 
		    FitsFile::ArchType endian)
{
  FitsImage* ptr = currentContext->fits;
  if (!ptr) 
    return;

  // set endian if needed
  if (endian == FitsFile::NATIVE) {
    if (lsb())
      endian = FitsFile::LITTLE;
    else
      endian = FitsFile::BIG;
  }

  // header
  hstr << "ENVI" << endl;
  hstr << "description = {}" << endl;
  hstr << "samples = " << ptr->naxis(0) << endl;
  hstr << "lines = " << ptr->naxis(1) << endl;
  if (currentContext->naxis(2)>1) {
    hstr << "bands = " << currentContext->naxis(2) << endl;
  }
  hstr << "header offset = 0" << endl;
  hstr << "file type = ENVI Standard" << endl;
  hstr << "data type = ";
  switch (ptr->bitpix()) {
  case 8:
    hstr << "1" << endl;
    break;
  case 16:
    hstr << "2" << endl;
    break;
  case -16:
    hstr << "12" << endl;
    break;
  case 32:
    hstr << "3" << endl;
    break;
  case 64:
    hstr << "14" << endl;
    break;
  case -32:
    hstr << "4" << endl;
    break;
  case -64:
    hstr << "5" << endl;
    break;
  }
  hstr << "interleave = bsq" << endl;
  hstr << "byte order = ";
  switch (endian) {
  case FitsFile::LITTLE:
    hstr << "0" << endl;
    break;
  case FitsFile::BIG:
    hstr << "1" << endl;
    break;
  default:
    // na
    break;
  }
  
  // now dump each slice
  while (ptr) {
    ptr->saveArray(fstr,endian);
    ptr = ptr->nextSlice();
  }
}

void FrameBase::saveFitsResample(OutFitsStream& str)
{
  int& width = options->width;
  int& height = options->height;

  int bitpix_ = -32;
  int datapixels_ = width*height;
  int realbytes_ = datapixels_ * (abs(bitpix_)/8);
  int datablocks_ = (realbytes_ + (FTY_BLOCK-1))/FTY_BLOCK;
  int databytes_ = datablocks_ * FTY_BLOCK;

  // create header
  FitsHead hd(width, height, 1, bitpix_);

  // write keywords
  saveFitsResampleKeyword(str, hd);

  // write header
  str.write(hd.cards(), hd.headbytes());

  // write data
  saveFitsResampleFits(str);

  // pad rest of block
  {
    int diff = databytes_ - realbytes_;
    char buf[diff];
    memset(buf,'\0',diff);
    str.write(buf, diff);
  }
}

void FrameBase::saveFitsResampleKeyword(OutFitsStream& str, FitsHead& dst)
{
  FitsHead* src = currentContext->fits->head();
  Vector center = Vector(options->width, options->height)/2.;

  // center mx
  Matrix cc =
    Translate(-center) *
    Translate(1,0) *
    FlipY() *
    Translate(center);

  // OBJECT
  char* object = src->getString("OBJECT");
  if (object)
    dst.appendString("OBJECT", object, NULL);

  // LTMV
  if (currentContext->fits->hasLTMV()) {
    Matrix ltmv = currentContext->fits->physicalToRef * refToWidget * cc;
    dst.appendReal("LTM1_1", ltmv[0][0], 9, NULL);
    dst.appendReal("LTM1_2", ltmv[0][1], 9, NULL);
    dst.appendReal("LTM2_1", ltmv[1][0], 9, NULL);
    dst.appendReal("LTM2_2", ltmv[1][1], 9, NULL);
    dst.appendReal("LTV1",   ltmv[2][0], 9, NULL);
    dst.appendReal("LTV2",   ltmv[2][1], 9, NULL);
  }

  if (!isMosaic()) {
    if (currentContext->fits->hasATMV()) {
      Matrix dtmv = currentContext->fits->amplifierToRef * refToWidget * cc;
      dst.appendReal("ATM1_1", dtmv[0][0], 9, NULL);
      dst.appendReal("ATM1_2", dtmv[0][1], 9, NULL);
      dst.appendReal("ATM2_1", dtmv[1][0], 9, NULL);
      dst.appendReal("ATM2_2", dtmv[1][1], 9, NULL);
      dst.appendReal("ATV1",   dtmv[2][0], 9, NULL);
      dst.appendReal("ATV2",   dtmv[2][1], 9, NULL);
    }

    if (currentContext->fits->hasDTMV()) {
      Matrix dtmv = currentContext->fits->detectorToRef * refToWidget * cc;
      dst.appendReal("DTM1_1", dtmv[0][0], 9, NULL);
      dst.appendReal("DTM1_2", dtmv[0][1], 9, NULL);
      dst.appendReal("DTM2_1", dtmv[1][0], 9, NULL);
      dst.appendReal("DTM2_2", dtmv[1][1], 9, NULL);
      dst.appendReal("DTV1",   dtmv[2][0], 9, NULL);
      dst.appendReal("DTV2",   dtmv[2][1], 9, NULL);
    }
  }

  // native encoding, falling back to FITS-WCS
  saveFitsResampleWCS(dst, NULL, 0);
}

// The WCS of the resampled view (options->width x options->height,
// FITS pixel order) as cards appended to dst. encode NULL: the image's
// native encoding, falling back to FITS-WCS if AST can't write it.
// Otherwise exactly that encoding, and no cards if AST can't write it.
// nativesky: write the sky in the file's own system (Galactic stays
// Galactic) rather than the display one ('wcs sky'). Not for a
// TAN-reference mosaic, whose grid is ICRS. Returns the number of cards.
int FrameBase::saveFitsResampleWCS(FitsHead& dst, const char* encode,
				   int nativesky)
{
  // A FITS image can have no WCS. Skip the AST remapping when there is
  // no FrameSet to copy.
  if (!currentContext->fits || !currentContext->fits->ast_)
    return 0;

  int fallback = !encode;
  Vector center = Vector(options->width, options->height)/2.;

  // center mx
  Matrix cc =
    Translate(-center) *
    Translate(1,0) *
    FlipY() *
    Translate(center);

  astClearStatus; // just to make sure
  astBegin; // start memory management

  // create channel and set encoding
  AstFitsChan* chan = astFitsChan(NULL, NULL, "");
  const char* fitswcs = "FITS-WCS";
  if (fallback) {
    encode = currentContext->fits->encoding_;
    if (!encode || !*encode)
      encode = fitswcs;
  }
  astSet (chan, "Card=1, Encoding=%s", encode);

  // ast
  // D-2a: on a TAN-reference mosaic the output pixels follow the TAN grid
  // (every tile, the first included, is placed on it through its warp),
  // so the header describes that grid: TAN FITS pixels -> ref -> output.
  // Tile 1's own, distorted, WCS through its footprint affine would put
  // the saved pixels at the wrong sky positions. Same FrameSet the
  // coordinate grid is drawn through (grid2d.C).
  FitsImage* ff = currentContext->fits;
  AstFrameSet* ast = NULL;
  Matrix mx;
  int ontan = 0;
  if (currentContext->isWCSMosaic() && ff->mosaicOnTan()) {
    AstFrameSet* ref = (AstFrameSet*)mosaicTanRef(ff,
				currentContext->getMosaicSystem(), Coord::ICRS);
    if (ref) {
      // ref is inverted (base = sky); the FITS writer wants a plain
      // FrameSet, so build one: TAN pixels -> sky
      AstFrame* pix = (AstFrame*)astGetFrame(ref, AST__CURRENT);
      AstFrame* sky = (AstFrame*)astGetFrame(ref, AST__BASE);
      AstMapping* map = (AstMapping*)astGetMapping(ref, AST__CURRENT,
						   AST__BASE);
      ast = astFrameSet(pix, "");
      astAddFrame(ast, AST__BASE, astSimplify(map), sky);
      mosaicTanFree(ref);
      if (astOK) {
	mx = Translate(-.5,-.5) * ff->warpToRef() * refToWidget * cc;
	ontan = 1;
      }
      else {
	astClearStatus;
	ast = NULL;
      }
    }
  }
  if (!ontan) {
    ast = (AstFrameSet*)astCopy(ff->ast_);
    mx = ff->imageToRef * refToWidget * cc;
  }
  AstCmpMap* cmp = wcsMatrixMap(ast, mx);
  if (cmp)
    astRemapFrame(ast, AST__BASE, cmp);
  // order WCS first, (if WCSP is present)
  if (!ontan) {
    wcsSystem(ast,Coord::WCS);
    if (nativesky)
      ff->wcsNativeSky(ast);
  }

  // write to channel
  int nn = 0;
  if (astOK && !astWrite(chan, ast) && fallback) {
    // try again
    encode = fitswcs;
    astSet (chan, "Card=1, Encoding=%s", encode);
    astWrite(chan, ast);
  }

  // dump cards from channel
  if (astOK) {
    astClear(chan, "Card");
    char card[81];
    while (astFindFits(chan, "%f", card, 1)) {
      dst.cardins(card,NULL);
      nn++;
    }
  }

  astClearStatus;
  astEnd; // now, clean up memory
  return nn;
}

void FrameBase::saveFitsResampleFits(OutFitsStream& str)
{
  int& width = options->width;
  int& height = options->height;

  // per tile; see tilelocate.h
  std::vector<TileLocator> tiles;
  tileLocators(tiles, currentContext->fits, isMosaic(), Coord::WIDGET,
	       currentContext->secMode());
  int ntiles = tiles.size();

  // main loop

  SETSIGBUS
  for (int jj=height-1; jj>=0; jj--) {
    for (int ii=0; ii<width; ii++) {

      float v = NAN;

      for (int kk=0; kk<ntiles; kk++) {
	const TileLocator& tt = tiles[kk];
	double xx, yy;
	if (tt.locate(ii, jj, &xx, &yy)) {
	  v = tt.ptr->getValueFloat(long(yy)*tt.srcw + long(xx));
	  break;
	}
      }

      if (lsb())
	str.writeSwap((char*)(&v), 4, -32);
      else
	str.write((char*)(&v), 4);
    }
  }
  CLEARSIGBUS
}
