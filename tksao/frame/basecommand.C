// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include <fstream>
#include "fdstream.hpp"

#include "util.h"
#include "base.h"
#include "context.h"
#include "fitsimage.h"
#include "mmap.h"
#include "mmapincr.h"
#include "allocgz.h"
#include "hpx.h"
#include "outfile.h"
#include "outchannel.h"
#include "outsocket.h"

#include "sigbus.h"

void Base::axesOrderCmd(int order)
{
  // if same do nothing
  if (order == currentContext->axesOrder())
    return;

  currentContext->setAxesOrder(order);
  if (currentContext->fits) {
    if (!preserveMarkers) {
      // delete markers
      userMarkers.deleteAll();
      undoUserMarkers.deleteAll();
      pasteUserMarkers.deleteAll();
    }

    catalogMarkers.deleteAll();
    undoCatalogMarkers.deleteAll();
    pasteCatalogMarkers.deleteAll();

    footprintMarkers.deleteAll();
    undoFootprintMarkers.deleteAll();
    pasteFootprintMarkers.deleteAll();

    currentContext->contourDeleteFV();
    currentContext->contourDeleteAux();

    // don't clear the grid, we can reconstruct a new grid
    //    if (grid)
    //      delete grid;
    //    grid = NULL;

    loadDone(1);
  }
}

void Base::bgColorCmd(const char* color)
{
  if (bgColourName)
    delete [] bgColourName;
  bgColourName = dupstr(color);

  update(BASE);
}

void Base::useBgColorCmd(int which)
{
  useBgColor = which;
  update(BASE);
}

void Base::binCmd(const Vector& b, const Vector& vv,
		  const char* x, const char* y, const char* filter)
{
  currentContext->setBinToFactor(b);
  currentContext->setBinDepth(1);
  if (currentContext->fits) {
    currentContext->fits->setBinX(x);
    currentContext->fits->setBinY(y);
    currentContext->fits->setBinFilter(filter);
  }

  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->bin(vv);
    updateBin(mm);
  }
}

void Base::binCmd(const Vector& b, const char* x, const char* y,
		       const char* filter)
{
  currentContext->setBinToFactor(b);
  currentContext->setBinDepth(1);
  if (currentContext->fits) {
    currentContext->fits->setBinX(x);
    currentContext->fits->setBinY(y);
    currentContext->fits->setBinFilter(filter);
  }

  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCenter();
    updateBin(mm);
  }
}

void Base::binCmd(const Vector& b, int d, const Vector& lim,
		       const Vector& vv,
		       const char* x, const char* y, const char* z,
		       const char* filter)
{
  currentContext->setBinToFactor(b);
  currentContext->setBinDepth(d);
  if (currentContext->fits) {
    currentContext->fits->setBinX(x);
    currentContext->fits->setBinY(y);
    currentContext->fits->setBinZ(z);
    currentContext->fits->setBinFilter(filter);
    currentContext->fits->setBinColMinMax(z,lim);
  }

  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->bin(vv);
    updateBin(mm);
  }
}

void Base::binCmd(const Vector& b, int d, const Vector& lim,
		  const char* x, const char* y, const char* z,
		  const char* filter)
{
  currentContext->setBinToFactor(b);
  currentContext->setBinDepth(d);
  if (currentContext->fits) {
    currentContext->fits->setBinX(x);
    currentContext->fits->setBinY(y);
    currentContext->fits->setBinZ(z);
    currentContext->fits->setBinFilter(filter);
    currentContext->fits->setBinColMinMax(z,lim);
  }

  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCenter();
    updateBin(mm);
  }
}

void Base::binAboutCmd()
{
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCenter();
    updateBin(mm);
  }
}

void Base::binAboutCmd(const Vector& vv)
{
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->bin(vv);
    updateBin(mm);
  }
}

void Base::binBufferSizeCmd(int size)
{
  currentContext->setBinBufferSize(size);
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCursor();
    updateBin(mm);
  }
}

void Base::binColsCmd(const char* x, const char* y, const char* z)
{
  if (currentContext->fits) {
    currentContext->fits->setBinX(x);
    currentContext->fits->setBinY(y);
    currentContext->fits->setBinZ(z);
  }

  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCursor();
    updateBin(mm);
  }
}

void Base::binDepthCmd(int d)
{
  currentContext->setBinDepth(d);
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCursor();
    updateBin(mm);
  }
}

void Base::binFactorCmd(const Vector& bb)
{
  currentContext->setBinFactor(bb);
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCursor();
    updateBin(mm);
  }
}

void Base::binFactorAboutCmd(const Vector& bb, const Vector& vv)
{
  currentContext->setBinFactor(bb);
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->bin(vv);
    updateBin(mm);
  }
}

void Base::binFactorToCmd(const Vector& bb)
{
  currentContext->setBinToFactor(bb);
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCursor();
    updateBin(mm);
  }
}

void Base::binFactorToAboutCmd(const Vector& bb, const Vector& vv)
{
  currentContext->setBinToFactor(bb);
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->bin(vv);
    updateBin(mm);
  }
}

void Base::binFunctionCmd(FitsHist::Function func)
{
  currentContext->setBinFunction(func);
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCursor();
    updateBin(mm);
  }
}

void Base::binFilterCmd(const char* filter)
{
  if (currentContext->fits)
    currentContext->fits->setBinFilter(filter);
  if (currentContext->fits && currentContext->fits->isHist()) {
    Matrix mm = currentContext->binCursor();
    updateBin(mm);
  }
}

void Base::blockCmd(const Vector& bb)
{
  Vector vv = currentContext->setBlockFactor(bb);
  currentContext->block();
  currentContext->analysis();
  updateBlock(vv);
  // a HEALPix window wants a different size at a new block factor
  hpxAutoRefresh();
}

void Base::blockToCmd(const Vector& bb)
{
  Vector vv = currentContext->setBlockToFactor(bb);
  // reblocking is expensive; skip it if the factor is unchanged
  if (vv[0] == 1 && vv[1] == 1)
    return;

  currentContext->block();
  currentContext->analysis();
  updateBlock(vv);
  hpxAutoRefresh();
}

void Base::blockNanZeroCmd(int which)
{
  // reblocking is expensive; skip it unless something actually changes
  if (currentContext->blockNanZero() == which)
    return;
  currentContext->setBlockNanZero(which);

  Vector bf = currentContext->blockFactor();
  if (bf[0] == 1 && bf[1] == 1)
    return;

  currentContext->block();
  currentContext->analysis();
  updateBlock(Vector(1,1));
}

void Base::centerCmd()
{
  centerImage();
  update(MATRIX);
}

void Base::clearCmd()
{
  unloadAllFits();
  reset();
}

void Base::clipScopeCmd(FrScale::ClipScope ss)
{
  if (currentContext->updateClipScope(ss)) {
    currentContext->clearHist();
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

void Base::clipModeCmd(FrScale::ClipMode mm)
{
  if (currentContext->updateClipMode(mm)) {
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

void Base::clipModeCmd(float per)
{
  if (currentContext->updateClipMode(per)) {
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

void Base::clipUserCmd(double ll, double hh)
{
  if (currentContext->updateUser(ll,hh)) {
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

void Base::clipMinMaxCmd(FrScale::MinMaxMode mm, int ss)
{
  if (currentContext->updateMinMax(mm,ss)) {
    currentContext->clearHist();
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

void Base::clipMinMaxRescanCmd()
{
  currentContext->clearHist();
  currentContext->rescanClip();
  updateColorScale();
  update(BASE);
}

// backward compatibility backup
void Base::clipMinMaxModeCmd(FrScale::MinMaxMode mm)
{
  if (currentContext->updateMinMaxMode(mm)) {
    currentContext->clearHist();
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

// backward compatibility backup
void Base::clipMinMaxSampleCmd(int ss)
{
  if (currentContext->updateMinMaxSample(ss)) {
    currentContext->clearHist();
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

void Base::clipZScaleCmd(float cc, int ss, int ll)
{
  if (currentContext->updateZscale(cc,ss,ll)) {
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

// backward compatibility backup
void Base::clipZScaleContrastCmd(float cc)
{
  if (currentContext->updateZscaleContrast(cc)) {
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

// backward compatibility backup
void Base::clipZScaleSampleCmd(int ss)
{
  if (currentContext->updateZscaleSample(ss)) {
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

// backward compatibility backup
void Base::clipZScaleLineCmd(int ll)
{
  if (currentContext->updateZscaleLine(ll)) {
    currentContext->updateClip();
    updateColorScale();
    update(BASE);
  }
}

void Base::colorbarTagCmd(const char* str)
{
  if (colorbartag)
    delete [] colorbartag;

  colorbartag = dupstr(str);
}

void Base::cropCmd()
{
  currentContext->resetSecMode();
  FitsImage* sptr = currentContext->fits;
  while (sptr) {
    sptr->setCropParams(currentContext->datasec());
    sptr = sptr->nextSlice();
  }

  currentContext->updateClip();
  updateColorScale();
  update(MATRIX);

  updateMarkerCBs(&userMarkers);
  updateMarkerCBs(&catalogMarkers);
  updateMarkerCBs(&footprintMarkers);
}

// used for Backup
void Base::cropCmd(const Vector& aa, const Vector& bb,
		   Coord::CoordSystem sys, Coord::SkyFrame sky)
{
  // params in DATA coords 0-n
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  Vector ss = ptr->mapToRef(aa,sys,sky);
  Vector tt = ptr->mapToRef(bb,sys,sky);

  currentContext->setSecMode(FrScale::CROPSEC);
  FitsImage* sptr = ptr;
  while (sptr) {
    sptr->setCropParams(sptr->refToDataV(ss), sptr->refToDataV(tt),
			currentContext->datasec());
    sptr = sptr->nextSlice();
  }

  currentContext->updateClip();
  updateColorScale();
  update(MATRIX);

  updateMarkerCBs(&userMarkers);
  updateMarkerCBs(&catalogMarkers);
  updateMarkerCBs(&footprintMarkers);
}

void Base::cropCenterCmd(const Vector& vv,
			 Coord::CoordSystem sys, Coord::SkyFrame sky,
			 const Vector& wh,
			 Coord::CoordSystem dsys, Coord::DistFormat dist)
{
  // params in DATA coords 0-n
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  Vector cc = ptr->refToDataV(ptr->mapToRef(vv,sys,sky));
  Vector dd = ptr->mapLenToRef(wh,dsys,dist)*ptr->refToData;
  Vector ll = (cc-dd/2).round();
  Vector ur = (cc+dd/2).round();

  currentContext->setSecMode(FrScale::CROPSEC);
  FitsImage* sptr = ptr;
  while (sptr) {
    sptr->setCropParams(ll,ur,currentContext->datasec());
    sptr = sptr->nextSlice();
  }

  currentContext->updateClip();
  updateColorScale();
  update(MATRIX);

  updateMarkerCBs(&userMarkers);
  updateMarkerCBs(&catalogMarkers);
  updateMarkerCBs(&footprintMarkers);
}

void Base::cropBeginCmd(const Vector& vv)
{
  doAnts = 1;
  antsBegin = vv;
  antsEnd = vv;
}

void Base::cropMotionCmd(const Vector& vv)
{
  antsEnd = vv;
  update(PIXMAP);
}

void Base::cropEndCmd(const Vector& vv)
{
  doAnts = 0;
  antsEnd = vv;

  if (antsBegin[0]!=antsEnd[0] || antsBegin[1]!=antsEnd[1]) {
    Vector ss = mapToRef(antsBegin, Coord::CANVAS);
    Vector tt = mapToRef(antsEnd, Coord::CANVAS);

    if (!isMosaic()) {
      currentContext->setSecMode(FrScale::CROPSEC);
      FitsImage* sptr = currentContext->fits;
      while (sptr) {
	sptr->setCropParams(sptr->refToDataV(ss), sptr->refToDataV(tt),
			    currentContext->datasec());
	sptr = sptr->nextSlice();
      }
    }
    else {
      FitsImage* ptr1 =NULL;
      FitsImage* ptr2 =NULL;
      if ((ptr1=isInFits(antsBegin,Coord::CANVAS,NULL)) ==
	  (ptr2=isInFits(antsEnd,Coord::CANVAS,NULL))) {

	currentContext->setSecMode(FrScale::CROPSEC);
	// clear any previous params
	FitsImage* ptr = currentContext->fits;
	while (ptr) {
	  FitsImage* sptr = ptr;
	  while (sptr) {
	    sptr->setCropParams(currentContext->datasec());
	    sptr = sptr->nextSlice();
	  }
	  ptr = ptr->nextMosaic();
	}
      }

      FitsImage* sptr = ptr1;
      while (sptr) {
	sptr->setCropParams(sptr->refToDataV(ss), sptr->refToDataV(tt),
			    currentContext->datasec());
	sptr = sptr->nextSlice();
      }
    }
  }
  else {
    currentContext->resetSecMode();
    currentContext->setCrop3dParams();
    FitsImage* sptr = currentContext->fits;
    while (sptr) {
      sptr->setCropParams(currentContext->datasec());
      sptr = sptr->nextSlice();
    }
  }

  currentContext->updateClip();
  updateColorScale();
  update(MATRIX);

  updateMarkerCBs(&userMarkers);
  updateMarkerCBs(&catalogMarkers);
  updateMarkerCBs(&footprintMarkers);
}

void Base::crop3dCmd()
{
  currentContext->resetSecMode();
  currentContext->setCrop3dParams();

  currentContext->updateClip();
  updateColorScale();
  update(MATRIX);

  updateMarkerCBs(&userMarkers);
  updateMarkerCBs(&catalogMarkers);
  updateMarkerCBs(&footprintMarkers);
}

void Base::crop3dCmd(double z0, double z1, Coord::CoordSystem sys,
		     Coord::SkyFrame sky)
{
  // params in DATA coords 0-n
  // use first slice
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  // center in IMAGE
  Vector3d cc = Vector3d(ptr->center(),1) * Translate3d(-.5,-.5,-.5);
  Vector3d wcc = ptr->mapFromRef(cc,sys,sky);
  Vector3d min = ptr->mapToRef(Vector3d(wcc[0],wcc[1],z0),sys,sky);
  Vector3d max = ptr->mapToRef(Vector3d(wcc[0],wcc[1],z1),sys,sky);

  // extend to edge from center
  currentContext->setCrop3dParams(min[2]-.5,max[2]+.5);

  // set current slice if needed
  // setSlice() IMAGE (ranges 1-n)
  // context->slice() IMAGE (ranges 1-n)
  double sl = currentContext->slice(2)-.5;
  if (sl<min[2])
    setSlice(2,min[2]+.5);
  if (sl>max[2])
    setSlice(2,max[2]+.5);

  currentContext->setSecMode(FrScale::CROPSEC);

  currentContext->updateClip();
  updateColorScale();
  update(MATRIX);

  updateMarkerCBs(&userMarkers);
  updateMarkerCBs(&catalogMarkers);
  updateMarkerCBs(&footprintMarkers);
}

void Base::crosshairCmd(int which)
{
  useCrosshair = which ? 1 : 0;
  update(PIXMAP);
}

void Base::crosshairCmd(const Vector& vv, Coord::InternalSystem sys)
{
  useCrosshair = 1;
  crosshair = mapToRef(vv, sys);
  update(PIXMAP);
}

void Base::crosshairCmd(const Vector& v, Coord::CoordSystem sys, Coord::SkyFrame sky)
{
  useCrosshair = 1;
  if (currentContext->cfits)
    crosshair = currentContext->cfits->mapToRef(v, sys, sky);
  update(PIXMAP);
}

void Base::crosshairWarpCmd(const Vector& vv)
{
  useCrosshair = 1;

  // use matrix, not map() for 3d
  Vector rr = crosshair*refToCanvas;
  rr += vv;
  crosshair = rr*canvasToRef;
  update(PIXMAP);
}

void Base::colorScaleCmd(FrScale::ColorScaleType s)
{
  if (currentContext->colorScaleType() != s) {
    currentContext->setColorScaleType(s);
    updateColorScale();
    update(BASE);
  }
}

// GHS parameters: stretch factor, intensity, then symmetry point, protect
// shadows and protect highlights in data units (NaN = auto)
void Base::colorScaleGhsCmd(double sf, double b, double sp, double lp,
			    double hp)
{
  GhsParams gp;
  gp.sf = sf;
  gp.b = b;
  gp.sp = sp;
  gp.lp = lp;
  gp.hp = hp;
  if (currentContext->updateGhs(gp)) {
    updateColorScale();
    update(BASE);
  }
}

void Base::colorScaleLogCmd(double exp)
{
  if (currentContext->updateExpo(exp)) {
      updateColorScale();
      update(BASE);
  }
}

void Base::contourCreateCmd(const char* color, int width, int dash,
			    FVContour::Method method, int numlevel,
			    int smooth,
			    FrScale::ColorScaleType colorScaleType,
			    float expo,
			    FrScale::ClipMode clipMode, float autocut,
			    FrScale::ClipScope clipScope,
			    double low, double high, const char* level)
{
  if (DebugPerf)
    cerr << "Base::contourCreate()" << endl;

  currentContext->contourCreateFV(color, width, dash,
				  method, numlevel,
				  smooth,
				  colorScaleType,
				  expo,
				  clipMode, autocut,
				  clipScope,
				  low, high, level);
  update(PIXMAP);
}

void Base::contourDashListCmd(int length, int gap)
{
  if (length < 1 || length > 255 || gap < 1 || gap > 255) {
    Tcl_AppendResult(interp,
	"dash list values must be integers from 1 through 255", NULL);
    result = TCL_ERROR;
    return;
  }

  currentContext->fvcontour().setDashList(length, gap);
  update(PIXMAP);
}

void Base::contourDeleteCmd()
{
  currentContext->contourDeleteFV();
  update(PIXMAP);
}

void Base::contourDeleteAuxCmd(int id)
{
  if (!auxSetCmd(id, -1))
    return;

  currentContext->contourDeleteAux(id);
  update(PIXMAP);
}

void Base::contourDeleteAuxCmd()
{
  currentContext->contourDeleteAux();
  update(PIXMAP);
}

// the name an aux contour set gets from its file: the basename
static const char* contourSetName(const char* fn)
{
  const char* name = fn;
  for (const char* pp = fn; *pp; pp++)
    if (*pp == '/' || *pp == '\\')
      name = pp+1;
  return name;
}

void Base::contourLoadCmd(const char* fn)
{
  ifstream str(fn);
  if (str)
    currentContext->contourLoadAux(str, contourSetName(fn));
  update(PIXMAP);
}

void Base::contourLoadCmd(const char* fn, const char* color,
			  int width, int dash)
{
  ifstream str(fn);
  if (str)
    currentContext->contourLoadAux(str, contourSetName(fn),
				   color, width, dash);
  update(PIXMAP);
}

void Base::contourLoadCmd(const char* fn,
			  Coord::CoordSystem sys, Coord::SkyFrame sky,
			  const char* color, int width, int dash)
{
  ifstream str(fn);
  if (str)
    currentContext->contourLoadAux(str, contourSetName(fn),
				   sys, sky, color, width, dash);
  update(PIXMAP);
}

void Base::contourPasteCmd(const char* var)
{
  Tcl_Obj* obj = Tcl_GetVar2Ex(interp, var, NULL, TCL_LEAVE_ERR_MSG);
  if (!obj) {
    result = TCL_ERROR;
    return;
  }

  Tcl_IncrRefCount(obj);

  // only make command string as long as needed
  // or the rest will be processed as garbage
  Tcl_Size objLen = 0;
  unsigned char* bytes = Tcl_GetByteArrayFromObj(obj, &objLen);
  Tcl_Size len = objLen+2;
  char* buf = new char[len];
  memcpy(buf, (char*)bytes, objLen);

  Tcl_DecrRefCount(obj);

  // add terminator to make parser happy
  buf[len-2] = '\n';
  buf[len-1] = '\0';

  string x(buf);
  istringstream str(x);
  if (str)
    currentContext->contourLoadAux(str, "paste");
  delete [] buf;

  update(PIXMAP);
}

void Base::contourPasteCmd(const char* var, const char* color,
			   int width, int dash, int length, int gap)
{
  if ((length || gap) &&
      (length < 1 || length > 255 || gap < 1 || gap > 255)) {
    Tcl_AppendResult(interp,
	"dash list values must be integers from 1 through 255", NULL);
    result = TCL_ERROR;
    return;
  }

  Tcl_Obj* obj = Tcl_GetVar2Ex(interp, var, NULL, TCL_LEAVE_ERR_MSG);
  if (!obj) {
    result = TCL_ERROR;
    return;
  }

  Tcl_IncrRefCount(obj);

  // only make command string as long as needed
  // or the rest will be processed as garbage
  Tcl_Size objLen = 0;
  unsigned char* bytes = Tcl_GetByteArrayFromObj(obj, &objLen);
  Tcl_Size len = objLen+2;
  char* buf = new char[len];
  memcpy(buf, (char*)bytes, objLen);

  Tcl_DecrRefCount(obj);

  // add terminator to make parser happy
  buf[len-2] = '\n';
  buf[len-1] = '\0';

  string x(buf);
  istringstream str(x);
  if (str) {
    int dlist[2] = {length, gap};
    currentContext->contourLoadAux(str, "paste", color, width, dash,
				   length && gap ? dlist : NULL);
  }
  delete [] buf;

  update(PIXMAP);
}

void Base::contourSaveCmd(const char* fn, Coord::CoordSystem sys,
			  Coord::SkyFrame sky)
{
  ofstream str(fn);
  if (str)
    currentContext->contourListFV(str, sys, sky);
}

void Base::contourSaveAuxCmd(const char* fn, Coord::CoordSystem sys,
			     Coord::SkyFrame sky)
{
  ofstream str(fn);
  if (str)
    currentContext->contourListAux(str, sys, sky);
}

void Base::contourSaveAuxCmd(int id, const char* fn,
			     Coord::CoordSystem sys, Coord::SkyFrame sky)
{
  if (!auxSetCmd(id, -1))
    return;

  ofstream str(fn);
  if (str)
    currentContext->contourListAux(str, sys, sky, id);
}

// The aux contour set with this id in the current context, and if
// row >= 0, check the row too. On failure sets the error and returns NULL.
AuxContourSet* Base::auxSetCmd(int id, int row)
{
  AuxContourSet* set = currentContext->findAuxSet(id);
  if (!set) {
    ostringstream str;
    str << "no loaded contour set " << id << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
    result = TCL_ERROR;
    return NULL;
  }
  if (row >= set->rows()) {
    ostringstream str;
    str << "no row " << row << " in loaded contour set " << id << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
    result = TCL_ERROR;
    return NULL;
  }
  return set;
}

void Base::contourAuxNameCmd(int id, const char* name)
{
  AuxContourSet* set = auxSetCmd(id, -1);
  if (set)
    set->setName(name);
}

// row <0: every row
void Base::contourAuxResetCmd(int id, int row)
{
  AuxContourSet* set = auxSetCmd(id, row);
  if (!set)
    return;

  if (row < 0)
    set->resetAll();
  else
    set->resetRow(row);
  update(PIXMAP);
}

// row <0: every row. Aux levels have no default to fall back on, so every
// field is a concrete value.
void Base::contourAuxStyleCmd(int id, int row, const char* color,
			      int width, int dash, int length, int gap)
{
  AuxContourSet* set = auxSetCmd(id, row);
  if (!set)
    return;

  if (width < 1 || dash < 0 || dash > 1 ||
      length < 1 || length > 255 || gap < 1 || gap > 255) {
    Tcl_AppendResult(interp, "invalid contour style", NULL);
    result = TCL_ERROR;
    return;
  }
  if (!color || !*color || !getXColor(color)) {
    Tcl_ResetResult(interp);
    Tcl_AppendResult(interp, "invalid color ", color ? color : "", NULL);
    result = TCL_ERROR;
    return;
  }

  int dlist[2] = {length, gap};
  if (row < 0)
    set->setStyle(color, width, dash, dlist);
  else
    set->setRowStyle(row, color, width, dash, dlist);
  update(PIXMAP);
}

void Base::contourStyleCmd(int idx, const char* color, int width, int dash,
			   int length, int gap)
{
  if (idx < 0 || width < 0 || dash > 1 ||
      length < 0 || length > 255 || gap < 0 || gap > 255) {
    Tcl_AppendResult(interp, "invalid contour style", NULL);
    result = TCL_ERROR;
    return;
  }

  // reject here, else every level would warn on each regeneration
  if (color && *color && !getXColor(color)) {
    Tcl_ResetResult(interp);
    Tcl_AppendResult(interp, "invalid color ", color, NULL);
    result = TCL_ERROR;
    return;
  }

  currentContext->fvcontour().setLevelStyle(idx, color, width, dash,
					    length, gap);
  currentContext->fvcontour().applyStyles();
  update(PIXMAP);
}

void Base::contourStyleClearCmd()
{
  currentContext->fvcontour().clearLevelStyles();
  currentContext->fvcontour().applyStyles();
  update(PIXMAP);
}

void Base::contourStyleClearCmd(int idx)
{
  currentContext->fvcontour().clearLevelStyle(idx);
  currentContext->fvcontour().applyStyles();
  update(PIXMAP);
}

void Base::DATASECCmd(int which)
{
  if (currentContext->updateDataSec(which)) {
    currentContext->resetSecMode();
    currentContext->updateClip();
    updateColorScale();
    update(MATRIX);
  }
}

void Base::fitsyHasExtCmd(const char* fn)
{
  // verify that we have an ext specified
  if (fn && (fn[strlen(fn)-1] != ']')) {
    Tcl_AppendResult(interp, "0", NULL);
    return;
  }

  // NB: FitsMMap is a no-op stub on __WIN32 (no mmap()), so probe via
  // the portable AllocGZ variant there instead
#ifndef __WIN32
  FitsFile* ext = new FitsFitsMMap(fn, FitsFile::EXACTIMAGE);
#else
  FitsFile* ext = new FitsFitsAllocGZ(fn, FitsFile::EXACTIMAGE, FitsFile::NOFLUSH);
#endif
  if (ext->isValid())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);

  // NB: ~FitsFile does not release the underlying handle -- only done()
  // does (a no-op for the mmap backends, a real close() for the
  // FitsStream<T> ones). Without this the AllocGZ probe above leaks a
  // gzFile on every load, and Windows then refuses to unlink the file
  // until ds9 exits.
  ext->done();
  delete ext;
  return;
}

// Describe what loading fn as a plain FITS file would show, without
// loading it: the same RELAXIMAGE scan the load does, reading headers
// only (except for compressed files). The result is a Tcl dict, empty if
// the file can't be read:
//   type    image | events | healpix | moc
//   ext     extension number found (0 = primary)
//   extname EXTNAME, or {}
// and for healpix/moc, what a load with no [...] options would use:
//   ordering ring | nested | nuniq, or {} without ORDERING
//   coordsys equatorial | galactic | ecliptic, or {} if unknown
//   nside    NSIDE, or 0 (MOCs, or deduced at load)
//   mocorder MOCORD_S/MOCORDER/HPXMOC, or -1
//   rows     table rows
//   index    pixel index column (1-based), or 0 for a full map
//   default  the column a load reads (1-based), or 0 if none
//   cols     {{n name tform} ...}, the columns that can hold values
// The words match the [order=,system=,col=] bracket options, so the
// open dialog can pass them straight back.
void Base::fitsyInfoCmd(const char* fn)
{
  if (!fn || !*fn)
    return;

  // mmapincr reads headers only, as the load does; it can't read
  // compressed files, so fall back to allocgz (which is also the only
  // reader on Windows, where mmap is a stub)
  FitsFile* ff = NULL;
#ifndef __WIN32
  ff = new FitsFitsMMapIncr(fn, FitsFile::RELAXIMAGE);
  if (!ff->isValid()) {
    ff->done();
    delete ff;
    ff = NULL;
  }
#endif
  if (!ff)
    ff = new FitsFitsAllocGZ(fn, FitsFile::RELAXIMAGE, FitsFile::NOFLUSH);

  FitsHead* head = ff->isValid() ? ff->head() : NULL;
  if (head) {
    const char* type = "events";
    if (head->isImage() || (head->isBinTable() && head->find("ZIMAGE")))
      type = "image";
    else if (FitsHPX::isMOC(head))
      type = "moc";
    else if (FitsHPX::isHPX(head))
      type = "healpix";

    Tcl_DString ds;
    Tcl_DStringInit(&ds);
    Tcl_DStringAppendElement(&ds, "type");
    Tcl_DStringAppendElement(&ds, type);

    char buf[64];
    snprintf(buf, sizeof(buf), "%d", ff->ext());
    Tcl_DStringAppendElement(&ds, "ext");
    Tcl_DStringAppendElement(&ds, buf);
    Tcl_DStringAppendElement(&ds, "extname");
    Tcl_DStringAppendElement(&ds, ff->extname() ? ff->extname() : "");

    if (!strcmp(type,"healpix") || !strcmp(type,"moc")) {
      FitsHPX::Order order = FitsHPX::headOrder(head);

      const char* ordering = "";
      if (head->find("ORDERING"))
	ordering = order == FitsHPX::NUNIQ ? "nuniq" :
	  order == FitsHPX::NESTED ? "nested" : "ring";
      const char* coordsys = "";
      switch (FitsHPX::headSystem(head)) {
      case FitsHPX::EQU:
	coordsys = "equatorial";
	break;
      case FitsHPX::GAL:
	coordsys = "galactic";
	break;
      case FitsHPX::ECL:
	coordsys = "ecliptic";
	break;
      default:
	break;
      }

      FitsBinTableHDU* hdu = (FitsBinTableHDU*)head->hdu();
      FitsBinColumn* index = FitsHPX::indexColumn(head, order);
      FitsBinColumn* data = FitsHPX::dataColumn(head, order, -1);
      int indexn =0;
      int datan =0;
      for (int ii=0; ii<hdu->cols(); ii++) {
	FitsColumn* col = hdu->find(ii);
	if (col == index)
	  indexn = ii+1;
	if (col == data)
	  datan = ii+1;
      }

      const char* keys[] = {"nside", "mocorder", "rows", "index", "default"};
      long vals[] = {(long)head->getInteger("NSIDE",0),
		     (long)FitsHPX::headMOCOrder(head),
		     (long)hdu->rows(), (long)indexn, (long)datan};

      Tcl_DStringAppendElement(&ds, "ordering");
      Tcl_DStringAppendElement(&ds, ordering);
      Tcl_DStringAppendElement(&ds, "coordsys");
      Tcl_DStringAppendElement(&ds, coordsys);
      for (int ii=0; ii<5; ii++) {
	snprintf(buf, sizeof(buf), "%ld", vals[ii]);
	Tcl_DStringAppendElement(&ds, keys[ii]);
	Tcl_DStringAppendElement(&ds, buf);
      }

      Tcl_DStringAppendElement(&ds, "cols");
      Tcl_DStringStartSublist(&ds);
      for (int ii=0; ii<hdu->cols(); ii++) {
	FitsColumn* col = hdu->find(ii);
	if (!col || col == index || !FitsHPX::isDataColumn(col))
	  continue;
	Tcl_DStringStartSublist(&ds);
	snprintf(buf, sizeof(buf), "%d", ii+1);
	Tcl_DStringAppendElement(&ds, buf);
	// TTYPE keeps its FITS padding; the dialog wants the bare name
	string name = col->ttype() ? col->ttype() : "";
	name.erase(name.find_last_not_of(' ')+1);
	Tcl_DStringAppendElement(&ds, name.c_str());
	if (col->repeat() != 1)
	  snprintf(buf, sizeof(buf), "%d%c", col->repeat(), col->type());
	else
	  snprintf(buf, sizeof(buf), "%c", col->type());
	Tcl_DStringAppendElement(&ds, buf);
	Tcl_DStringEndSublist(&ds);
      }
      Tcl_DStringEndSublist(&ds);
    }

    Tcl_DStringResult(interp, &ds);
  }

  // NB: see fitsyHasExtCmd, done() releases the handle
  ff->done();
  delete ff;
}

void Base::getAxesOrderCmd()
{
  printInteger(currentContext->axesOrder());
}

void Base::getBgColorCmd()
{
  Tcl_AppendResult(interp, bgColourName, NULL);
}

void Base::getBinCursorCmd()
{
  if (currentContext->fits) {
    ostringstream str;
    str << currentContext->fits->getHistCursor() << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
  }
  else
    Tcl_AppendResult(interp, "0 0", NULL);
}

void Base::getBinColsCmd()
{
  if (currentContext->fits && currentContext->fits->isHist()) {
    if (currentContext->binDepth()>1)
      Tcl_AppendResult(interp, currentContext->fits->getHistX(), " ",
		       currentContext->fits->getHistY(), " ",
		       currentContext->fits->getHistZ(), NULL);
    else
      Tcl_AppendResult(interp, currentContext->fits->getHistX(), " ",
		       currentContext->fits->getHistY(), NULL);
  }
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getBinColsMinMaxCmd(const char* col)
{
  if (currentContext->fits && col && *col) {
    ostringstream str;
    str << currentContext->fits->getColMinMax(col) << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
  }
}

void Base::getBinColsDimCmd(const char* col)
{
  if (currentContext->fits && col && *col) {
    ostringstream str;
    str << currentContext->fits->getColDim(col) << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
  }
  else
    Tcl_AppendResult(interp, "0 0", NULL);
}

void Base::getBinDepthCmd()
{
  printInteger(currentContext->binDepth());
}

void Base::getBinFactorCmd()
{
  ostringstream str;
  str << currentContext->binFactor() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getBinFunctionCmd()
{
  switch (currentContext->binFunction()) {
  case FitsHist::AVERAGE:
    Tcl_AppendResult(interp, "average", NULL);
    return;
  case FitsHist::SUM:
    Tcl_AppendResult(interp, "sum", NULL);
    return;
  }
}

void Base::getBinBufferSizeCmd()
{
  printInteger(currentContext->binBufferSize());
}

void Base::getBinFilterCmd()
{
  if (currentContext->fits && currentContext->fits->isHist())
    Tcl_AppendResult(interp, currentContext->fits->getHistFilter(), NULL);
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getBinListCmd()
{
  if (currentContext->fits && currentContext->fits->isHist()) {
    char* cols = currentContext->fits->getHistList();
    Tcl_AppendResult(interp, cols, NULL);
    delete [] cols;
  }
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getBitpixCmd()
{
  if (currentContext->cfits)
    printInteger(currentContext->cfits->bitpix());
  else
    Tcl_AppendResult(interp, "32", NULL);
}

void Base::getBlockCmd()
{
  ostringstream str;
  str << currentContext->blockFactor() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getBlockNanZeroCmd()
{
  if (currentContext->blockNanZero())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::getClipCmd()
{
  if (DebugPerf)
    cerr << "getClipCmd()" << endl;

  ostringstream str;
  str << currentContext->getClip() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getClipCmd(float per, FrScale::ClipScope sc)
{
  if (DebugPerf)
    cerr << "getClipCmd(float, FrScale::ClipScope)" << endl;

  FrScale::ClipMode cm = (per == 100) ? FrScale::MINMAX : FrScale::AUTOCUT;
  float ac = per;

  ostringstream str;
  str << currentContext->getClip(cm, sc, ac) << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getClipCmd(FrScale::ClipMode cm, FrScale::ClipScope sc)
{
  if (DebugPerf)
    cerr << "getClipCmd(FrScale::ClipMode, FrScale::ClipScope)" << endl;

  ostringstream str;
  str << currentContext->getClip(cm, sc, currentContext->autoCutPer()) << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getClipMinMaxModeCmd()
{
  switch (currentContext->minmaxMode()) {
  case FrScale::SCAN:
    Tcl_AppendResult(interp, "scan", NULL);
    return;
  case FrScale::SAMPLE:
    Tcl_AppendResult(interp, "sample", NULL);
    return;
  case FrScale::DATAMIN:
    Tcl_AppendResult(interp, "datamin", NULL);
    return;
  case FrScale::IRAFMIN:
    Tcl_AppendResult(interp, "irafmin", NULL);
    return;
  }
}

void Base::getClipMinMaxSampleCmd()
{
  printInteger(currentContext->minmaxSample());
}

void Base::getClipModeCmd()
{
  switch (currentContext->clipMode()) {
  case FrScale::MINMAX:
    Tcl_AppendResult(interp, "minmax", NULL);
    break;
  case FrScale::ZSCALE:
    Tcl_AppendResult(interp, "zscale", NULL);
    break;
  case FrScale::ZMAX:
    Tcl_AppendResult(interp, "zmax", NULL);
    break;
  case FrScale::AUTOCUT:
    printDouble(currentContext->autoCutPer());
    break;
  case FrScale::USERCLIP:
    Tcl_AppendResult(interp, "user", NULL);
    break;
  }
}

void Base::getClipPreserveCmd()
{
  // backward compatibility
  // used by backup
  Tcl_AppendResult(interp, "0", NULL);
}

void Base::getClipScopeCmd()
{
  switch (currentContext->clipScope()) {
  case FrScale::GLOBAL:
    Tcl_AppendResult(interp, "global", NULL);
    break;
  case FrScale::LOCAL:
    Tcl_AppendResult(interp, "local", NULL);
    break;
  }
}

void Base::getClipUserCmd()
{
  ostringstream str;
  str << currentContext->ulow() << ' ' << currentContext->uhigh() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getClipZScaleContrastCmd()
{
  ostringstream str;
  str << currentContext->zContrast() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getClipZScaleSampleCmd()
{
  ostringstream str;
  str << currentContext->zSample() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getClipZScaleLineCmd()
{
  ostringstream str;
  str << currentContext->zLine() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getColorbarTagCmd()
{
  if (colorbartag)
    Tcl_AppendResult(interp, colorbartag, NULL);
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getColorMapLevelCmd(int count)
{
  if (currentContext->cfits)
    getColorMapLevelCmd(count, currentContext->cfits->low(),
			currentContext->cfits->high(),
			currentContext->colorScaleType(),
			currentContext->expo());
  else
    getColorMapLevelCmd(count, currentContext->low(),
			currentContext->high(),
			currentContext->colorScaleType(),
			currentContext->expo());
}

void Base::getColorMapLevelCmd(int count, const Vector& vv,
			       Coord::InternalSystem ref)
{
  if (currentContext->cfits) {
    if (FitsImage* ptr=isInCFits(vv,ref,NULL)) {
      getColorMapLevelCmd(count, ptr->low(), ptr->high(),
			  currentContext->colorScaleType(),
			  currentContext->expo());
      return;
    }
  }

  getColorMapLevelCmd(count, currentContext->low(),
		      currentContext->high(),
		      currentContext->colorScaleType(),
		      currentContext->expo());
}

void Base::getColorMapLevelCmd(int count, double ll, double hh,
			       FrScale::ColorScaleType scaleType,
			       float expo)
{
  // specific check colormaplevelptr_ in use
  if (colormaplevelptr_)
    if (colormaplevelparentptr_)
      if (colormaplevelparentptr_ != this)
	return;

  if (inverseScale)
    delete inverseScale;
  inverseScale = NULL;

  switch (scaleType) {
  case FrScale::LINEARSCALE:
    inverseScale = new LinearInverseScale(count, ll, hh);
    break;
  case FrScale::LOGSCALE:
    inverseScale = new LogInverseScale(count, ll, hh, expo);
    break;
  case FrScale::POWSCALE:
    inverseScale = new PowInverseScale(count, ll, hh, expo);
    break;
  case FrScale::SQRTSCALE:
    inverseScale = new SqrtInverseScale(count, ll, hh);
    break;
  case FrScale::SQUAREDSCALE:
    inverseScale = new SquaredInverseScale(count, ll, hh);
    break;
  case FrScale::ASINHSCALE:
    inverseScale = new AsinhInverseScale(count, ll, hh);
    break;
  case FrScale::SINHSCALE:
    inverseScale = new SinhInverseScale(count, ll, hh);
    break;
  case FrScale::GHSSCALE:
    inverseScale = new GhsInverseScale(count, ll, hh, currentContext->ghs());
    break;
  case FrScale::HISTEQUSCALE:
    inverseScale = new HistEquInverseScale(count, ll, hh,
				    currentContext->histequ(),
				    HISTEQUSIZE);
    break;
  case FrScale::IISSCALE:
    inverseScale = new IISInverseScale(count, ll, hh, currentContext->fits->iisz());
    break;
  }

  if (inverseScale) {
    colormaplevelptr_ = inverseScale->level();
    colormaplevelparentptr_ =this;

    ostringstream str;
    str << inverseScale->size() << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
  }
}

void Base::getColorScaleCmd()
{
  switch (currentContext->colorScaleType()) {
  case FrScale::LINEARSCALE:
    Tcl_AppendResult(interp, "linear", NULL);
    break;
  case FrScale::LOGSCALE:
    Tcl_AppendResult(interp, "log", NULL);
    break;
  case FrScale::POWSCALE:
    Tcl_AppendResult(interp, "pow", NULL);
    break;
  case FrScale::SQRTSCALE:
    Tcl_AppendResult(interp, "sqrt", NULL);
    break;
  case FrScale::SQUAREDSCALE:
    Tcl_AppendResult(interp, "squared", NULL);
    break;
  case FrScale::ASINHSCALE:
    Tcl_AppendResult(interp, "asinh", NULL);
    break;
  case FrScale::SINHSCALE:
    Tcl_AppendResult(interp, "sinh", NULL);
    break;
  case FrScale::GHSSCALE:
    Tcl_AppendResult(interp, "ghs", NULL);
    break;
  case FrScale::HISTEQUSCALE:
    Tcl_AppendResult(interp, "histequ", NULL);
    break;
  case FrScale::IISSCALE:
    Tcl_AppendResult(interp, "linear", NULL);
    break;
  }
}

void Base::getColorScaleLevelCmd(int count, double ll, double hh,
				 FrScale::ColorScaleType scaleType,
				 float expo)
{
  InverseScale* scale;
  switch (scaleType) {
  case FrScale::LINEARSCALE:
  default:
    scale = new LinearInverseScale(count, ll, hh);
    break;
  case FrScale::LOGSCALE:
    scale = new LogInverseScale(count, ll, hh, expo);
    break;
  case FrScale::POWSCALE:
    scale = new PowInverseScale(count, ll, hh, expo);
    break;
  case FrScale::SQRTSCALE:
    scale = new SqrtInverseScale(count, ll, hh);
    break;
  case FrScale::SQUAREDSCALE:
    scale = new SquaredInverseScale(count, ll, hh);
    break;
  case FrScale::ASINHSCALE:
    scale = new AsinhInverseScale(count, ll, hh);
    break;
  case FrScale::SINHSCALE:
    scale = new SinhInverseScale(count, ll, hh);
    break;
  case FrScale::GHSSCALE:
    scale = new GhsInverseScale(count, ll, hh, currentContext->ghs());
    break;
  case FrScale::HISTEQUSCALE:
    scale = new HistEquInverseScale(count, ll, hh,
				    currentContext->histequ(),
				    HISTEQUSIZE);
    break;
  case FrScale::IISSCALE:
    scale = new IISInverseScale(count, ll, hh, currentContext->fits->iisz());
    break;
  }

  ostringstream str;
  str << *scale << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);

  delete scale;
}

static void ghsValue(ostream& str, double vv)
{
  if (isfinite(vv))
    str << vv;
  else
    str << "auto";
}

void Base::getColorScaleGhsCmd()
{
  const GhsParams& gp = currentContext->ghs();
  ostringstream str;
  str << gp.sf << ' ' << gp.b << ' ';
  ghsValue(str, gp.sp);
  str << ' ';
  ghsValue(str, gp.lp);
  str << ' ';
  ghsValue(str, gp.hp);
  str << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getColorScaleLogCmd()
{
  ostringstream str;
  str << currentContext->expo() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getContourCmd(Coord::CoordSystem sys, Coord::SkyFrame sky)
{
  ostringstream str;
  currentContext->contourListFV(str, sys, sky);
  str << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getContourMethodCmd()
{
  Tcl_AppendResult(interp, currentContext->fvcontour().methodName(), NULL);
}

void Base::getContourClipCmd()
{
  FrScale* fr = currentContext->fvcontour().frScale();
  ostringstream str;
  str << fr->low() << ' '
      << fr->high() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getContourClipModeCmd()
{
  FrScale* fr = currentContext->fvcontour().frScale();
  switch (fr->clipMode()) {
  case FrScale::MINMAX:
    Tcl_AppendResult(interp, "minmax", NULL);
    break;
  case FrScale::ZSCALE:
    Tcl_AppendResult(interp, "zscale", NULL);
    break;
  case FrScale::ZMAX:
    Tcl_AppendResult(interp, "zmax", NULL);
    break;
  case FrScale::AUTOCUT:
    printDouble(fr->autoCutPer());
    break;
  case FrScale::USERCLIP:
    Tcl_AppendResult(interp, "user", NULL);
    break;
  }
}

void Base::getContourClipScopeCmd()
{
  FrScale* fr = currentContext->fvcontour().frScale();
  switch (fr->clipScope()) {
  case FrScale::GLOBAL:
    Tcl_AppendResult(interp, "global", NULL);
    break;
  case FrScale::LOCAL:
    Tcl_AppendResult(interp, "local", NULL);
    break;
  }
}

void Base::getContourColorNameCmd()
{
  Tcl_AppendResult(interp, currentContext->fvcontour().colorName(), NULL);
}

void Base::getContourDashCmd()
{
  if (currentContext->fvcontour().dash())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::getContourDashListCmd()
{
  int* dlist = currentContext->fvcontour().dlist();
  ostringstream str;
  str << dlist[0] << ' ' << dlist[1] << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getContourLevelCmd()
{
  Tcl_AppendResult(interp, currentContext->fvcontour().level(), NULL);
}

void Base::getContourLineWidthCmd()
{
  ostringstream str;
  str << currentContext->fvcontour().lineWidth() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getContourNumLevelCmd()
{
  ostringstream str;
  str << currentContext->fvcontour().numLevel() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getContourSmoothCmd()
{
  ostringstream str;
  str << currentContext->fvcontour().smooth() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getContourStyleCmd()
{
  ostringstream str;
  currentContext->fvcontour().listStyles(str);
  str << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

// {id name rows} for each loaded contour set, oldest first
void Base::getContourAuxCmd()
{
  Tcl_Obj* all = Tcl_NewListObj(0, NULL);
  List<AuxContourSet>& sets = currentContext->auxsets();
  if (sets.head())
    do {
      AuxContourSet* set = sets.current();
      Tcl_Obj* one[3];
      one[0] = Tcl_NewIntObj(set->id());
      one[1] = Tcl_NewStringObj(set->name(), -1);
      one[2] = Tcl_NewIntObj(set->rows());
      Tcl_ListObjAppendElement(interp, all, Tcl_NewListObj(3, one));
    } while (sets.next());

  Tcl_IncrRefCount(all);
  Tcl_AppendResult(interp, Tcl_GetString(all), NULL);
  Tcl_DecrRefCount(all);
}

// {level color width dash length gap} for each row of a set
void Base::getContourAuxStyleCmd(int id)
{
  AuxContourSet* set = auxSetCmd(id, -1);
  if (!set)
    return;

  ostringstream str;
  for (int ii=0; ii<set->rows(); ii++) {
    if (ii)
      str << ' ';
    set->listRow(str, ii);
  }
  str << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getContourStyleCmd(int idx)
{
  ostringstream str;
  currentContext->fvcontour().listStyle(str, idx);
  str << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getContourScaleCmd()
{
  FrScale* fr = currentContext->fvcontour().frScale();
  switch (fr->colorScaleType()) {
  case FrScale::LINEARSCALE:
    Tcl_AppendResult(interp, "linear", NULL);
    break;
  case FrScale::LOGSCALE:
    Tcl_AppendResult(interp, "log", NULL);
    break;
  case FrScale::POWSCALE:
    Tcl_AppendResult(interp, "pow", NULL);
    break;
  case FrScale::SQRTSCALE:
    Tcl_AppendResult(interp, "sqrt", NULL);
    break;
  case FrScale::SQUAREDSCALE:
    Tcl_AppendResult(interp, "squared", NULL);
    break;
  case FrScale::ASINHSCALE:
    Tcl_AppendResult(interp, "asinh", NULL);
    break;
  case FrScale::SINHSCALE:
    Tcl_AppendResult(interp, "sinh", NULL);
    break;
  case FrScale::GHSSCALE:
    Tcl_AppendResult(interp, "ghs", NULL);
    break;
  case FrScale::HISTEQUSCALE:
    Tcl_AppendResult(interp, "histequ", NULL);
    break;
  case FrScale::IISSCALE:
    Tcl_AppendResult(interp, "linear", NULL);
    break;
  }
}

void Base::getContourScaleLogCmd()
{
  FrScale* fr = currentContext->fvcontour().frScale();
  ostringstream str;
  str << fr->expo() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getCoordCmd(const Vector& vv, Coord::CoordSystem out,
		       Coord::SkyFrame sky, Coord::SkyFormat format)
{
  if (FitsImage* ptr=isInCFits(vv,Coord::CANVAS,NULL))
    printFromRef(ptr, mapToRef(vv,Coord::CANVAS), out, sky, format);
  else
    Tcl_AppendResult(interp, "0 0", NULL);
}

// used for Backup
void Base::getCropCmd(Coord::CoordSystem sys, Coord::SkyFrame sky,
		      Coord::SkyFormat format)
{
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  // params in DATA coords 0-n
  FitsBound* params =ptr->getDataParams(currentContext->secMode());
  Vector ll = Vector(params->xmin,params->ymin);
  Vector ur = Vector(params->xmax,params->ymax);

  printFromRef(ptr, ptr->dataToRefV(ll), sys, sky, format);
  Tcl_AppendResult(interp, " ", NULL);
  printFromRef(ptr, ptr->dataToRefV(ur), sys, sky, format);
}

void Base::getCropCenterCmd(Coord::CoordSystem sys, Coord::SkyFrame sky,
			    Coord::SkyFormat format, Coord::CoordSystem dcoord,
			    Coord::DistFormat dist)
{
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  // params in DATA coords 0-n
  FitsBound* params = ptr->getDataParams(currentContext->secMode());
  Vector ll = Vector(params->xmin,params->ymin);
  Vector ur = Vector(params->xmax,params->ymax);
  Vector cc = (ur-ll)/2.+ll;
  Vector dd = ur-ll;

  printFromRef(ptr, ptr->dataToRefV(cc), sys, sky, format);
  Tcl_AppendResult(interp, " ", NULL);
  printLenFromRef(ptr, dd*ptr->dataToRef, dcoord, dist);
}

void Base::getCrop3dCmd(Coord::CoordSystem sys, Coord::SkyFrame sky)
{
  // use first slice
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  // params in DATA coords 0-n
  FitsZBound* zparams =
    currentContext->getDataParams(currentContext->secMode());

  // need to move from edge to center of pixel
  Vector3d rmin = Vector3d(ptr->center(),zparams->zmin) * Translate3d(.5,.5,.5);
  // need to move from edge to center of pixel
  Vector3d rmax =
    Vector3d(ptr->center(),zparams->zmax) * Translate3d(-.5,-.5,-.5);
  Vector3d min = ptr->mapFromRef(rmin,sys,sky);
  Vector3d max = ptr->mapFromRef(rmax,sys,sky);

  ostringstream str;
  str << min[2] << ' ' << max[2] << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getCrosshairCmd(Coord::InternalSystem sys)
{
  ostringstream str;
  str << mapFromRef(crosshair, sys) << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getCrosshairCmd(Coord::CoordSystem sys, Coord::SkyFrame sky,
			   Coord::SkyFormat format)
{
  if (currentContext->cfits)
    printFromRef(currentContext->cfits, crosshair, sys, sky, format);
  else
    Tcl_AppendResult(interp, "0 0", NULL);
}

void Base::getCrosshairStatusCmd()
{
  if (useCrosshair)
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::getDATASECCmd()
{
  if (currentContext->datasec())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::getDataValuesCmd(const Vector& vv, Coord::InternalSystem ref,
			    const Vector& ss)
{
  Vector rr;
  FitsImage* ptr = isInCFits(vv, ref, &rr);
  if (!ptr) {
    return;
  }

  Vector ll = rr - Vector((((Vector&)ss)[0]-1)/2,(((Vector&)ss)[1]-1)/2);

  SETSIGBUS
  for (int jj=0; jj<((Vector&)ss)[1]; jj++) {
    for (int ii=0; ii<((Vector&)ss)[0]; ii++) {
      Vector dd = ptr->refToDataV(ll+Vector(ii,jj));
      FitsBound* params =
	ptr->getDataParams(currentContext->secMode());

      if (dd[0]>=params->xmin && dd[0]<params->xmax &&
	  dd[1]>=params->ymin && dd[1]<params->ymax)
	Tcl_AppendResult(interp, (char*)ptr->getValue(dd), " ", NULL);
    }
  }
  CLEARSIGBUS
}

void Base::getDataValuesCmd(int which, const Vector& vv,
			    Coord::CoordSystem sys, Coord::SkyFrame sky,
			    const Vector& dd, char* var)
{
  // clear an previous values
  Tcl_UnsetVar(interp,var,0);

  // find anchor point
  FitsImage* base = currentContext->cfits;
  for (int ii=1; ii<which; ii++)
    if (base)
      base = base->nextMosaic();

  if (!base) {
    Tcl_SetVar(interp,var,"",0);
    Tcl_AppendResult(interp, " no data loaded into frame.", NULL);
    result = TCL_ERROR;
    return;
  }
  Vector ll = base->mapLenToRef(dd,sys,Coord::DEGREE);
  Vector bb = base->mapToRef(vv,sys,sky);

  SETSIGBUS
  for (int ii=0; ii<ll[0]; ii++) {
    for (int jj=0; jj<ll[1]; jj++) {
      Vector rr = bb+Vector(ii,jj);

      // index is in terms of native coords

      ostringstream str;
      str << setseparator(',');
      base->listFromRef(str,rr,sys,sky,Coord::DEGREES);

      int found = 0;
      // walk the mosaic tiles of the displayed slice (cfits), not of
      // slice 1 (fits), so cube data follow the current plane
      FitsImage* ptr = currentContext->cfits;
      while (ptr) {
	Vector ss = ptr->refToDataV(rr);
	FitsBound* params =
	  ptr->getDataParams(currentContext->secMode());

	if (ss[0]>=params->xmin && ss[0]<params->xmax &&
	    ss[1]>=params->ymin && ss[1]<params->ymax) {
	  Tcl_SetVar2(interp,var,str.str().c_str(),(char*)ptr->getValue(ss),0);
	  found = 1;
	  break;
	}
	ptr = ptr->nextMosaic();
      }

      if (!found)
	Tcl_SetVar2(interp,var,str.str().c_str(),"",0);
    }
  }
  CLEARSIGBUS
}

void Base::getFitsNAxesCmd()
{
  printInteger(currentContext->naxes());
}

void Base::getFitsCenterCmd(Coord::CoordSystem sys, Coord::SkyFrame sky,
			    Coord::SkyFormat format)
{
  if (keyContext && keyContext->fits)
    printFromRef(keyContext->fits,
		 imageCenter(keyContext->secMode())*
		 keyContext->fits->imageToRef,
		 sys, sky, format);
  else
    Tcl_AppendResult(interp, "0 0", NULL);
}

void Base::getContourAuxCountCmd()
{
  printInteger(currentContext->auxContourCount());
}

void Base::getFitsCountCmd()
{
  printInteger(fitsCount());
}

void Base::getFitsDepthCmd(int ii)
{
  printInteger(currentContext->naxis(ii));
}

void Base::getFitsExtCmd(int which)
{
  which = abs(which);
  FitsImage* rr = findAllFits(which);
  if (rr) {
    ostringstream str;
    str << rr->ext() << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
  }
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getFitsExtCmd(const Vector& vv, Coord::InternalSystem ref)
{
  if (FitsImage* ptr=isInCFits(vv,ref,NULL)) {
    ostringstream str;
    str << ptr->ext() << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
  }
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getFitsHeaderCmd(int which)
{
  int prim = which < 0 ? 1:0;
  which = abs(which);

  // modified for medatacube
  FitsImage* rr = findAllFits(which);
  if (rr) {
    char* hh = !prim ? rr->displayHeader() : rr->displayPrimary();
    Tcl_AppendResult(interp, hh, NULL);
    delete [] hh;
  }
  else
    result = TCL_ERROR;
}

void Base::getFitsHeaderKeywordCmd(int which, const char* key)
{
  which = abs(which);

  FitsImage* rr = findAllFits(which);
  if (rr) {
    char* value = rr->getKeyword(key);
    if (value) {
      Tcl_AppendResult(interp, value, NULL);
      delete [] value;
      return;
    }
  }
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getFitsHeaderWCSCmd(int which)
{
  // no primary
  FitsImage* rr = findAllFits(which);
  if (rr) {
    rr->ast2Fits();
    /*
    char* hh = rr->displayWCS();
    Tcl_AppendResult(interp, hh, NULL);
    delete [] hh;
    */
  }
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getFitsHeightCmd()
{
  if (currentContext->cfits)
    printInteger(currentContext->cfits->height());
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::getFitsFileNameCmd(FileNameType type)
{
  if (currentContext->cfits)
      Tcl_AppendResult(interp, currentContext->cfits->getFileName(type), NULL);
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getFitsFileNameCmd(int which, FileNameType type)
{
  FitsImage* rr = findAllFits(which);
  if (rr)
    Tcl_AppendResult(interp, rr->getFileName(type), NULL);
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getFitsFileNameCmd(const Vector& vv, Coord::InternalSystem ref,
			      FileNameType type)
{
  if (FitsImage* ptr=isInCFits(vv,ref,NULL))
    Tcl_AppendResult(interp, ptr->getFileName(type), NULL);
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getFitsObjectNameCmd()
{
  if (currentContext->cfits)
    Tcl_AppendResult(interp, currentContext->cfits->objectKeyword(), NULL);
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getFitsSizeCmd()
{
  ostringstream str;
  if (keyContext->fits)
    str << keyContext->fits->size() << ends;
  else
    str << Vector() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getFitsSizeCmd(Coord::CoordSystem sys, Coord::SkyFrame sky,
			  Coord::DistFormat dist)
{
  if (keyContext->fits) {
    if (!keyContext->fits->hasWCSCel(sys)) {
      Tcl_AppendResult(interp, "0 0", NULL);
      return;
    }

    BBox bb = imageBBox(keyContext->secMode());
    Matrix mm = keyContext->fits->imageToRef;

    Vector ll = bb.ll   * mm;
    Vector lr = bb.lr() * mm;
    Vector ur = bb.ur   * mm;
    Vector ul = bb.ul() * mm;

    Vector ww[4];
    ww[0] = keyContext->fits->mapFromRef(ll,sys,sky);
    ww[1] = keyContext->fits->mapFromRef(lr,sys,sky);
    ww[2] = keyContext->fits->mapFromRef(ur,sys,sky);
    ww[3] = keyContext->fits->mapFromRef(ul,sys,sky);

    // we need to check for the case of crossing 0 in ra
    // since ra is returned as 0 > ra > 360
    {
      float min = 360;
      float max = 0;
      for (int ii=0; ii<4; ii++) {
	if (ww[ii][0]<min)
	  min=ww[ii][0];
	if (ww[ii][0]>max)
	  max=ww[ii][0];
      }

      // ok, we have a problem
      if (max-min > 180)
	for (int ii=0; ii<4; ii++)
	  if (ww[ii][0] > 180)
	    ww[ii][0] -= 360;
    }

    BBox wbb(ww[0],ww[0]);
    for (int ii=1; ii<4; ii++)
      wbb.bound(ww[ii]);

    Vector ss(keyContext->fits->getWCSDist(wbb.ll,wbb.lr(),sys),
	      keyContext->fits->getWCSDist(wbb.ll,wbb.ul(),sys));

    ostringstream str;
    switch (dist) {
    case Coord::DEGREE:
      str << setprecision(precLenDeg_);
      break;
    case Coord::ARCMIN:
      str << setprecision(precArcmin_) << fixed;
      ss *= 60;
      break;
    case Coord::ARCSEC:
      str << setprecision(precArcsec_) << fixed;
      ss *= 60*60;
      break;
    }
    str << ss << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
  }
  else
    Tcl_AppendResult(interp, "0 0", NULL);
}

void Base::getFitsSliceCmd(int ii)
{
  printInteger(currentContext->slice(ii));
}

void Base::getFitsSliceFromImageCmd(Coord::CoordSystem sys)
{
  getFitsSliceFromImageCmd(currentContext->slice(2), sys);
}

void Base::getFitsSliceFromImageCmd(int ss, Coord::CoordSystem sys)
{
  if (currentContext->cfits) {
    FitsImage* ptr = currentContext->fits;
    Vector3d dd = Vector3d(ptr->center(),ss) * Translate3d(-.5,-.5,-.5);
    Vector3d out = ptr->mapFromRef(dd,sys,Coord::ICRS);

    // set precision high enough for plot in GHz freq
    ostringstream str;
    str << setprecision(18) << out[2] << ends;
    Tcl_AppendResult(interp, str.str().c_str(), NULL);
  }
  else
    Tcl_AppendResult(interp, "1", NULL);
}

void Base::getFitsSliceToImageCmd(double dd, Coord::CoordSystem sys)
{
  if (currentContext->cfits) {
    FitsImage* ptr = currentContext->fits;
    Vector3d cc = Vector3d(ptr->center(),1) * Translate3d(-.5, -.5, -.5);
    Vector3d wcc = ptr->mapFromRef(cc,sys,Coord::ICRS);
    Vector3d oo = ptr->mapToRef(Vector3d(wcc[0],wcc[1],dd),sys,Coord::ICRS);
    Vector3d out = oo * Translate3d(.5, .5, .5);
    printInteger(out[2]);
  }
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::getFitsWidthCmd()
{
  if (currentContext->cfits)
    printInteger(currentContext->cfits->width());
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::getGridCmd()
{
  if (grid) {
    Tcl_AppendElement(interp, coord.coordSystemStr((grid->system())));

    Tcl_AppendElement(interp, coord.skyFrameStr((grid->sky())));

    Tcl_AppendElement(interp, coord.skyFormatStr(grid->skyFormat()));

    switch (grid->type()) {
    case Grid::ANALYSIS:
      Tcl_AppendElement(interp, "analysis");
      break;
    case Grid::PUBLICATION:
      Tcl_AppendElement(interp, "publication");
      break;
    }
  }
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getGridOptionCmd()
{
  if (grid)
    Tcl_AppendResult(interp, grid->option(), NULL);
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getGridVarsCmd()
{
  if (grid)
    Tcl_AppendResult(interp, grid->vars(), NULL);
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getHighliteColorCmd()
{
  Tcl_AppendResult(interp, highliteColourName, NULL);
}

void Base::getHistogramCmd(char* xName, char* yName, int num)
{
  currentContext->bltHist(xName, yName, num);
}

void Base::getHorzCutCmd(char* xx, char* yy, const Vector& vv,
			 Coord::InternalSystem ref,
			 int thick, Base::CutMethod method)
{
  bltCut(xx, yy, Coord::XX, mapToRef(vv,ref), thick, method);
}

void Base::getHorzCutCmd(char* xx, char* yy, const Vector& vv,
			 Coord::CoordSystem sys, Coord::SkyFrame sky,
			 int thick, Base::CutMethod method)
{
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  bltCut(xx, yy, Coord::XX, ptr->mapToRef(vv,sys,sky), thick, method);
}

void Base::getInfoCmd(char* var, Base::FileNameType type)
{
  if (currentContext->cfits) {
    Tcl_SetVar2(interp,var,"filename",(char*)currentContext->cfits->getFileName(type),0);
    Tcl_SetVar2(interp,var,"object",
		(char*)currentContext->cfits->objectKeyword(),0);
    Tcl_SetVar2(interp,var,"min",(char*)currentContext->cfits->getMin(),0);
    Tcl_SetVar2(interp,var,"min,x",(char*)currentContext->cfits->getMinX(),0);
    Tcl_SetVar2(interp,var,"min,y",(char*)currentContext->cfits->getMinY(),0);
    Tcl_SetVar2(interp,var,"max",(char*)currentContext->cfits->getMax(),0);
    Tcl_SetVar2(interp,var,"max,x",(char*)currentContext->cfits->getMaxX(),0);
    Tcl_SetVar2(interp,var,"max,y",(char*)currentContext->cfits->getMaxY(),0);
    Tcl_SetVar2(interp,var,"low",(char*)currentContext->cfits->getLow(),0);
    Tcl_SetVar2(interp,var,"high",(char*)currentContext->cfits->getHigh(),0);
  }
  else
    getInfoClearName(var);

  getInfoClearValue(var);
  getInfoClearWCS(var);
}

void Base::getInfoClipCmd()
{
  if (currentContext->cfits) {
    Tcl_AppendElement(interp, (char*)currentContext->cfits->getLow());
    Tcl_AppendElement(interp, (char*)currentContext->cfits->getHigh());
  }
  else {
    Tcl_AppendElement(interp, "0");
    Tcl_AppendElement(interp, "0");
  }
}

void Base::getIRAFAlignCmd()
{
  Tcl_AppendResult(interp, (irafAlign_ ? "1" : "0"), NULL);
}

void Base::getMaskCountCmd()
{
  Tcl_AppendResult(interp, "0", NULL);
}

void Base::getMaskColorCmd()
{
  Tcl_AppendResult(interp, "red", NULL);
}

void Base::getMaskMarkCmd()
{
  Tcl_AppendResult(interp, "nonzero", NULL);
}

void Base::getMaskRangeCmd()
{
  Tcl_AppendResult(interp, "0 0", NULL);
}

void Base::getMaskTransparencyCmd()
{
  printDouble(0);
}

void Base::getMaskBlendCmd()
{
  Tcl_AppendResult(interp, "transparent", NULL);
}

void Base::getMaskSystemCmd()
{
  Tcl_AppendResult(interp, "physical", NULL);
}

void Base::getMinMaxCmd()
{
  ostringstream str;
  str << currentContext->getMinMax() << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getNANColorCmd()
{
  Tcl_AppendResult(interp, nanColourName, NULL);
}

void Base::getOrientCmd()
{
  switch (orientation) {
  case Coord::NORMAL:
    Tcl_AppendResult(interp, "none", NULL);
    return;
  case Coord::XX:
    Tcl_AppendResult(interp, "x", NULL);
    return;
  case Coord::YY:
    Tcl_AppendResult(interp, "y", NULL);
    return;
  case Coord::XY:
    Tcl_AppendResult(interp, "xy", NULL);
    return;
  }
}

void Base::getPanPreserveCmd()
{
  if (preservePan)
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::getPixelTableCmd(const Vector& vv, Coord::InternalSystem ref,
			    int ww, int hh, char* var)
{
  Vector rr;
  FitsImage* ptr = isInCFits(vv, ref, &rr);
  if (!ptr) {
    // else return blank
    for (int jj=0; jj<=hh; jj++) {
      for (int ii=0; ii<=ww; ii++) {
	ostringstream str;
	str << ii << ',' << jj << ends;
	Tcl_SetVar2(interp,var,str.str().c_str(),"",0);
      }
    }
    return;
  }

  Vector half((ww-1)/2,(hh-1)/2);
  Vector ur = rr+half;
  Vector ll = rr-half;
  int ii,jj;

  FitsBound* params = ptr->getDataParams(currentContext->secMode());

  // x (columns)
  for (ii=0,jj=0; ii<ww; ii++) {
    ostringstream str;

    str << jj << ',' << ii+1 << ends;

    if (ur[0]>=params->xmin && ll[0]<params->xmax &&
	ur[1]>=params->ymin && ll[1]<params->ymax) {
      Vector pt = ((ll+Vector(ii,jj)) * Translate(.5, .5)).round();
      if (pt[0]>params->xmin && pt[0]<=params->xmax) {
	ostringstream lstr;
	lstr << pt[0] << ends;
	Tcl_SetVar2(interp,var,str.str().c_str(),lstr.str().c_str(),0);
      }
      else
	Tcl_SetVar2(interp,var,str.str().c_str(),"",0);
    }
    else
      Tcl_SetVar2(interp,var,str.str().c_str(),"",0);
  }

  // y (rows)
  for (ii=0,jj=0; jj<hh; jj++) {
    ostringstream str;
    str << hh-jj << ',' << ii << ends;

    if (ur[0]>=params->xmin && ll[0]<params->xmax &&
	ur[1]>=params->ymin && ll[1]<params->ymax) {
      Vector pt = ((ll+Vector(ii,jj)) * Translate(.5, .5)).round();
      if (pt[1]>params->ymin && pt[1]<=params->ymax) {
	ostringstream lstr;
	lstr << pt[1] << ends;
	Tcl_SetVar2(interp,var,str.str().c_str(),lstr.str().c_str(),0);
      }
      else
	Tcl_SetVar2(interp,var,str.str().c_str(),"",0);
    }
    else
      Tcl_SetVar2(interp,var,str.str().c_str(),"",0);
  }

  // body

  SETSIGBUS
  for (jj=0; jj<hh; jj++) {
    for (ii=0; ii<ww; ii++) {
      Vector pt = ll+Vector(ii,jj);
      ostringstream str;
      str << hh-jj << ',' << ii+1 << ends;

      if (pt[0]>=params->xmin && pt[0]<params->xmax &&
	  pt[1]>=params->ymin && pt[1]<params->ymax)
	Tcl_SetVar2(interp,var,str.str().c_str(),(char*)ptr->getValue(pt),0);
      else
	Tcl_SetVar2(interp,var,str.str().c_str(),"",0);
    }
  }
  CLEARSIGBUS
}

void Base::getRotateCmd()
{
  ostringstream str;
  str << setprecision(precAngle_) << radToDeg(rotation) << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getSmoothFunctionCmd()
{
  switch (currentContext->smoothFunction()) {
  case Context::BOXCAR:
    Tcl_AppendResult(interp, "boxcar", NULL);
    return;
  case Context::TOPHAT:
    Tcl_AppendResult(interp, "tophat", NULL);
    return;
  case Context::GAUSSIAN:
    Tcl_AppendResult(interp, "gaussian", NULL);
    return;
  case Context::ELLIPTIC:
    Tcl_AppendResult(interp, "elliptic", NULL);
    return;
  }
}

void Base::getSmoothRadiusCmd()
{
  printInteger(currentContext->smoothRadius());
}

void Base::getSmoothRadiusMinorCmd()
{
  printInteger(currentContext->smoothRadiusMinor());
}

void Base::getSmoothSigmaCmd()
{
  printDouble(currentContext->smoothSigma());
}

void Base::getSmoothSigmaMinorCmd()
{
  printDouble(currentContext->smoothSigmaMinor());
}

void Base::getSmoothAngleCmd()
{
  ostringstream str;
  str << setprecision(precAngle_) << radToDeg(currentContext->smoothAngle())
      << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getThreadsCmd()
{
  ostringstream str;
  str << nthreads_ << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::getValueCmd(const Vector& vv, Coord::InternalSystem sys)
{
  Vector rr;
  SETSIGBUS
  if (FitsImage* ptr=isInCFits(vv,sys,&rr))
    Tcl_AppendResult(interp, ptr->getValue(rr), NULL);
  CLEARSIGBUS
}

void Base::getVertCutCmd(char* xx, char* yy, const Vector& vv,
			 Coord::InternalSystem ref,
			 int thick, Base::CutMethod method)
{
  bltCut(xx, yy, Coord::YY, mapToRef(vv,ref), thick, method);
}

void Base::getVertCutCmd(char* xx, char* yy, const Vector& vv,
			 Coord::CoordSystem sys, Coord::SkyFrame sky,
			 int thick, Base::CutMethod method)
{
  FitsImage* ptr = currentContext->fits;
  if (!ptr)
    return;

  bltCut(xx, yy, Coord::YY, ptr->mapToRef(vv,sys,sky), thick, method);
}

void Base::getWCSCmd()
{
  Tcl_AppendResult(interp, coord.coordSystemStr(wcsSystem_), " ",
		   coord.skyFrameStr(wcsSkyFrame_), " ",
		   coord.skyFormatStr(wcsSkyFormat_), NULL);
}

void Base::getWCSAlignCmd()
{
  Tcl_AppendResult(interp, (wcsAlign_ ? "1" : "0"), NULL);
}

void Base::getWCSAlignPointerCmd()
{
  // specific check fitsimageptr_ in use
  if (fitsimageptr_)
    if (fitsimageparentptr_)
      if (fitsimageparentptr_ != this)
	return;

  ostringstream str;
  if (keyContext->fits)
    fitsimageptr_ = keyContext->fits;
  else
    fitsimageptr_ = NULL;
  fitsimageparentptr_ =this;

  Tcl_AppendResult(interp, (wcsAlign_ ? "1" : "0"), " ",
		   coord.coordSystemStr(wcsSystem_), " ",
		   coord.skyFrameStr(wcsSkyFrame_), NULL);
}

void Base::getWCSNameCmd(Coord::CoordSystem sys)
{
  if (currentContext->cfits && currentContext->cfits->hasWCS(sys)) {
    char* name = (char*)currentContext->cfits->getWCSDomain(sys);
    if (name) {
      Tcl_AppendResult(interp, name, NULL);
      return;
    }
  }
  else
    Tcl_AppendResult(interp, "", NULL);
}

void Base::getZoomCmd()
{
  ostringstream str;
  str << zoom_ << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Base::gridDeleteCmd()
{
  if (grid)
    delete grid;
  grid = NULL;

  update(PIXMAP);
}

void Base::hasAmplifierCmd()
{
  if (hasATMV())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasBinColCmd(const char* str)
{
  if (currentContext->fits) {
    if (currentContext->fits->hasBinCol(str)) {
      Tcl_AppendResult(interp, "1", NULL);
      return;
    }
  }
  Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasBgColorCmd()
{
  if (useBgColor)
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasContourCmd()
{
  if (hasContour())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasContourAuxCmd()
{
  if (hasContourAux())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasCropCmd()
{
  switch (currentContext->secMode()) {
  case FrScale::IMGSEC:
  case FrScale::DATASEC:
    Tcl_AppendResult(interp, "0", NULL);
    break;
  case FrScale::CROPSEC:
    Tcl_AppendResult(interp, "1", NULL);
    break;
  }
}

void Base::hasDATAMINCmd()
{
  if (currentContext->cfits && currentContext->cfits->hasDATAMIN())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasDATASECCmd()
{
  if (currentContext->cfits && currentContext->cfits->hasDATASEC())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasDetectorCmd()
{
  if (hasDTMV())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasFitsCmd()
{
  if (currentContext->fits)
      Tcl_AppendResult(interp, "1", NULL);
  else
      Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasFitsHPXCmd()
{
  if (currentContext->fits && currentContext->fits->isHPX())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasFitsBinCmd()
{
  if (currentContext->fits && currentContext->fits->isHist())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasFitsCubeCmd()
{
  if (isCube())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasFitsMosaicCmd()
{
  if (isMosaic())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasGridCmd()
{
  if (grid)
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasIISCmd()
{
  if (isIIS())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasIRAFMINCmd()
{
  if (currentContext->cfits && currentContext->cfits->hasIRAFMIN())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasPhysicalCmd()
{
  if (hasLTMV())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasImageCmd()
{
  Tcl_AppendResult(interp, "1", NULL);
}

void Base::hasSmoothCmd()
{
  if (currentContext->hasSmooth())
    Tcl_AppendResult(interp, "1", NULL);
  else
    Tcl_AppendResult(interp, "0", NULL);
}

void Base::hasSystemCmd(Coord::CoordSystem sys)
{
  switch (sys) {
  case Coord::IMAGE:
    Tcl_AppendResult(interp, "1", NULL);
    return;
  case Coord::PHYSICAL:
    hasPhysicalCmd();
    return;
  case Coord::AMPLIFIER:
    hasAmplifierCmd();
    return;
  case Coord::DETECTOR:
    hasDetectorCmd();
    return;
  default:
    hasWCSCmd(sys);
    return;
  }
}

void Base::hasWCSCmd(Coord::CoordSystem sys)
{
  Tcl_AppendResult(interp, (hasWCS(sys) ? "1" : "0"), NULL);
}

void Base::hasWCSAltCmd()
{
  Tcl_AppendResult(interp, (currentContext->cfits && currentContext->cfits->wcsAltHeader() ? "1" : "0"), NULL);
}

// 1 when the frame is a WCS mosaic and every tile is aligned by its WCS,
// 0 otherwise - including a WCS mosaic with a tile still pending, which is
// what Tcl checks after loading one (Context::mosaicPending).
void Base::hasWCSMosaicCmd()
{
  Tcl_AppendResult(interp, (currentContext->isWCSMosaic() && currentContext->fits && !currentContext->mosaicPending() ? "1" : "0"), NULL);
}

// One element per tile of a WCS mosaic, in load order: {placement error},
// placement being pending, reference, affine, warped, approx or fallback
// (FitsImage::Placement), error the mesh's measured error in ref pixels
// (0 without a mesh). Empty for any other frame.
void Base::getWCSMosaicCmd()
{
  if (!currentContext->isWCSMosaic())
    return;
  static const char* names[] =
    {"pending", "reference", "affine", "warped", "approx", "fallback"};
  for (FitsImage* ptr = currentContext->fits; ptr; ptr = ptr->nextMosaic()) {
    int pp = ptr->placement();
    if (pp < 0 || pp > 5)
      pp = 0;
    ostringstream str;
    str << names[pp] << ' ' << ptr->placementError() << ends;
    Tcl_AppendElement(interp, str.str().c_str());
  }
}

void Base::hasWCSCelCmd(Coord::CoordSystem sys)
{
  Tcl_AppendResult(interp, (hasWCSCel(sys) ? "1" : "0"), NULL);
}

void Base::hasWCSEquCmd(Coord::CoordSystem sys)
{
  Tcl_AppendResult(interp, (hasWCSEqu(sys) ? "1" : "0"), NULL);
}

void Base::hasWCSLinearCmd(Coord::CoordSystem sys)
{
  Tcl_AppendResult(interp, (hasWCSLinear(sys) ? "1" : "0"), NULL);
}

void Base::hasWCS3DCmd(Coord::CoordSystem sys)
{
  Tcl_AppendResult(interp, (hasWCS3D(sys) ? "1" : "0"), NULL);
}

void Base::irafAlignCmd(int which)
{
  irafAlign_ = which;

  alignIRAF();
  update(MATRIX);
}

// loadIncr is only used by LICK OBS and MMT
// maintained for backward compatibility
void Base::loadIncrDataCmd(int which, int x0, int y0, int x1, int y1)
{
}

void Base::loadIncrMinMaxCmd(int which, int x0, int y0, int x1, int y1)
{
}

void Base::loadIncrEndCmd()
{
  currentContext->resetSecMode();

  currentContext->updateClip();
  updateColorScale();
  update(MATRIX);
}

void Base::highliteCmd(int which)
{
  useHighlite = which ? 1 : 0;
  update(PIXMAP);
}

void Base::highliteColorCmd(const char* color)
{
  if (highliteColourName)
    delete [] highliteColourName;
  highliteColourName = dupstr(color);

  update(BASE);
}

void Base::magnifierCmd(int ss)
{
  useMagnifier = ss;
  updateMagnifier();
}

void Base::magnifierCmd(char* nm, int ww, int hh)
{
  strcpy(magnifierName,nm);
  magnifierWidth = ww;
  magnifierHeight = hh;

  if (magnifierPixmap)
    Tk_FreePixmap(display, magnifierPixmap);
  magnifierPixmap = 0;

  if (magnifierXImage)
    XDestroyImage(magnifierXImage);
  magnifierXImage = NULL;

  if (magnifierWidth > 0 && magnifierHeight > 0) {
    magnifierPixmap = Tk_GetPixmap(display, Tk_WindowId(tkwin),
			     magnifierWidth, magnifierHeight, depth);
    if (!magnifierPixmap) {
      internalError("Unable to Create Magnifier Pixmap");
      return;
    }

    if (!magnifierXImage) {
      if (!(magnifierXImage = XGetImage(display, magnifierPixmap, 0, 0,
					magnifierWidth, magnifierHeight,
					AllPlanes, ZPixmap))){
	internalError("Unable to Create Magnifier XImage");
	return;
      }
    }
  }
}

void Base::magnifierCursorCmd(int which)
{
  useMagnifierCursor = which;
  updateMagnifier();
}

void Base::magnifierColorCmd(const char* color)
{
  if (magnifierColorName)
    delete [] magnifierColorName;
  magnifierColorName = dupstr(color);
  updateMagnifier();
}

void Base::magnifierGraphicsCmd(int which)
{
  useMagnifierGraphics = which;
  updateMagnifier();
}

void Base::magnifierZoomCmd(double z)
{
  magnifierZoom_ = fabs(z);
  updateMagnifier();
}

void Base::matchCmd(const char* xxname1, const char* yyname1,
		    Coord::CoordSystem sys1, Coord::SkyFrame sky1,
		    const char* xxname2, const char* yyname2,
		    Coord::CoordSystem sys2, Coord::SkyFrame sky2,
		    double rad, Coord::CoordSystem sys, Coord::DistFormat dist,
		    const char* rrname)
{
  if (keyContext && keyContext->fits)
    keyContext->fits->match(xxname1, yyname1, sys1, sky1,
			    xxname2, yyname2, sys2, sky2,
			    rad, sys, dist,
			    rrname);
}

void Base::nanColorCmd(const char* color)
{
  if (nanColourName)
    delete [] nanColourName;
  nanColourName = dupstr(color);

  update(BASE);
}

void Base::orientCmd(Coord::Orientation which)
{
  orientation = which;

  switch (orientation) {
  case Coord::NORMAL:
    orientationMatrix.identity();
    break;
  case Coord::XX:
    orientationMatrix = FlipX();
    break;
  case Coord::YY:
    orientationMatrix = FlipY();
    break;
  case Coord::XY:
    orientationMatrix = FlipXY();
    break;
  }

  update(MATRIX);
}

void Base::pannerCmd(int s)
{
  usePanner = s;
  updatePanner();
}

void Base::pannerCmd(char* n, int w, int h)
{
  strcpy(pannerName,n);
  pannerWidth = w;
  pannerHeight = h;

  if (pannerPixmap)
    Tk_FreePixmap(display, pannerPixmap);
  pannerPixmap = 0;

  if (pannerXImage)
    XDestroyImage(pannerXImage);
  pannerXImage = NULL;

  if (pannerWidth > 0 && pannerHeight > 0) {
    if (!(pannerPixmap = Tk_GetPixmap(display, Tk_WindowId(tkwin),
				      pannerWidth, pannerHeight, depth))) {
      internalError("Unable to Create Panner Pixmap");
      return;
    }

    if (!(pannerXImage = XGetImage(display, pannerPixmap, 0, 0,
				   pannerWidth, pannerHeight,
				   AllPlanes, ZPixmap))){
      internalError("Unable to Create Panner XImage");
      return;
    }
  }

  // update panner matrices
  update(MATRIX);
}

void Base::precCmd(int linear, int deg, int hms, int dms,
		   int lenlinear, int lendeg, int arcmin, int arcsec,
		   int angle)
{
  precLinear_ = linear;
  precDeg_ = deg;
  precHMS_ = hms;
  precDMS_ = dms;

  precLenLinear_ = lenlinear;
  precLenDeg_ = lendeg;
  precArcmin_ = arcmin;
  precArcsec_ = arcsec;

  precAngle_ = angle;
}

// backward compatibility
void Base::precCmd(int linear, int deg, int hms, int dms,
		   int arcmin, int arcsec)
{
  precLinear_ = linear;
  precDeg_ = deg;
  precHMS_ = hms;
  precDMS_ = dms;

  precArcmin_ = arcmin;
  precArcsec_ = arcsec;
}

void Base::rotateCmd(double r)
{
  rotation += r;
  update(MATRIX);
}

void Base::rotateToCmd(double r)
{
  rotation = r;
  update(MATRIX);
}

void Base::rotateBeginCmd()
{
  // save the current rotation
  rotateRotation = rotation;
}

void Base::rotateMotionCmd(double angle)
{
  rotation = rotateRotation + angle;
  update(MATRIX);
}

void Base::rotateEndCmd()
{
  update(MATRIX);
}

void Base::saveFitsFileCmd(const char* fn)
{
  OutFitsFile str(fn);
  if (str.valid())
    saveFits(str);
}

void Base::saveFitsChannelCmd(const char* ch)
{
  OutFitsChannel str(interp, ch);
  if (str.valid())
    saveFits(str);
}

void Base::saveFitsSocketCmd(int ss)
{
  OutFitsSocket str(ss);
  if (str.valid())
    saveFits(str);
}

void Base::savePixelMaskFileCmd(const char* fn)
{
  OutFitsFile str(fn);
  if (str.valid())
    savePixelMask(str);
}

void Base::savePixelMaskChannelCmd(const char* ch)
{
  OutFitsChannel str(interp, ch);
  if (str.valid())
    savePixelMask(str);
}

void Base::savePixelMaskSocketCmd(int ss)
{
  OutFitsSocket str(ss);
  if (str.valid())
    savePixelMask(str);
}

void Base::saveFitsTableFileCmd(const char* fn)
{
  OutFitsFile str(fn);
  if (str.valid())
    saveFitsTable(str);
}

void Base::saveFitsTableChannelCmd(const char* ch)
{
  OutFitsChannel str(interp, ch);
  if (str.valid())
    saveFitsTable(str);
}

void Base::saveFitsTableSocketCmd(int ss)
{
  OutFitsSocket str(ss);
  if (str.valid())
    saveFitsTable(str);
}

void Base::saveFitsSliceFileCmd(const char* fn)
{
  OutFitsFile str(fn);
  if (str.valid())
    saveFitsSlice(str);
}

void Base::saveFitsSliceChannelCmd(const char* ch)
{
  OutFitsChannel str(interp, ch);
  if (str.valid())
    saveFitsSlice(str);
}

void Base::saveFitsSliceSocketCmd(int ss)
{
  OutFitsSocket str(ss);
  if (str.valid())
    saveFitsSlice(str);
}

void Base::saveFitsExtCubeFileCmd(const char* fn)
{
  OutFitsFile str(fn);
  if (str.valid())
    saveFitsExtCube(str);
}

void Base::saveFitsExtCubeChannelCmd(const char* ch)
{
  OutFitsChannel str(interp, ch);
  if (str.valid())
    saveFitsExtCube(str);
}

void Base::saveFitsExtCubeSocketCmd(int ss)
{
  OutFitsSocket str(ss);
  if (str.valid())
    saveFitsExtCube(str);
}

void Base::saveFitsMosaicFileCmd(const char* fn, int which)
{
  OutFitsFile str(fn);
  if (str.valid())
    saveFitsMosaic(str, which);
}

void Base::saveFitsMosaicChannelCmd(const char* ch, int which)
{
  OutFitsChannel str(interp, ch);
  if (str.valid())
    saveFitsMosaic(str, which);
}

void Base::saveFitsMosaicSocketCmd(int ss, int which)
{
  OutFitsSocket str(ss);
  if (str.valid())
    saveFitsMosaic(str, which);
}

void Base::saveFitsMosaicImageFileCmd(const char* fn)
{
  OutFitsFile str(fn);
  if (str.valid())
    saveFitsMosaicImage(str);
}

void Base::saveFitsMosaicImageChannelCmd(const char* ch)
{
  OutFitsChannel str(interp, ch);
  if (str.valid())
    saveFitsMosaicImage(str);
}

void Base::saveFitsMosaicImageSocketCmd(int ss)
{
  OutFitsSocket str(ss);
  if (str.valid())
    saveFitsMosaicImage(str);
}

void Base::saveArrayFileCmd(const char* fn, FitsFile::ArchType endian)
{
  if (!currentContext->cfits)
    return;

  OutFitsFile str(fn);
  if (str.valid())
    saveArray(str, endian);
}

void Base::saveArrayChannelCmd(const char* ch, FitsFile::ArchType endian)
{
  OutFitsChannel str(interp, ch);
  if (str.valid())
    saveArray(str, endian);
}

void Base::saveArraySocketCmd(int ss, FitsFile::ArchType endian)
{
  OutFitsSocket str(ss);
  if (str.valid())
    saveArray(str, endian);
}

void Base::saveNRRDFileCmd(const char* fn, FitsFile::ArchType endian)
{
  OutFitsFile str(fn);
  if (str.valid())
    saveNRRD(str, endian);
}

void Base::saveNRRDChannelCmd(const char* ch, FitsFile::ArchType endian)
{
  OutFitsChannel str(interp, ch);
  if (str.valid())
    saveNRRD(str, endian);
}

void Base::saveNRRDSocketCmd(int ss, FitsFile::ArchType endian)
{
  OutFitsSocket str(ss);
  if (str.valid())
    saveNRRD(str, endian);
}

void Base::saveENVIFileCmd(const char* hdr, const char* fn,
			   FitsFile::ArchType endian)
{
  ofstream str(hdr);
  OutFitsFile str2(fn);
  if (str2.valid())
    saveENVI(str, str2, endian);
}

void Base::sliceCmd(int ii, int ss)
{
  // IMAGE (ranges 1-n)
  setSlice(ii,ss);
}

void Base::sliceCmd(double dd, Coord::CoordSystem sys)
{
  if (!currentContext->fits)
    return;

  FitsImage* ptr = currentContext->fits;
  Vector3d cc = Vector3d(ptr->center(),1) * Translate3d(-.5, -.5, -.5);
  Vector3d wcc = ptr->mapFromRef(cc,sys,Coord::ICRS);
  Vector3d oo = ptr->mapToRef(Vector3d(wcc[0],wcc[1],dd),sys,Coord::ICRS);
  Vector3d out = oo * Translate3d(.5, .5, .5);

  // IMAGE (ranges 1-n)
  // be sure to round properly
  setSlice(2,int(out[2]+.5));
}

void Base::smoothCmd(int ff, int rr, int rm, double ss, double sm, double aa)
{
  currentContext->setSmooth(1, (Context::SmoothFunction)ff, rr, rm, ss, sm, aa);
  currentContext->analysis();
  updateColorScale();
  // for 3d, rebuffer
  update(MATRIX);
  regionStatsImageInvalidated();
}

// backward compatibility backup
void Base::smoothCmd(int ff, int rr)
{
  currentContext->setSmooth(1, (Context::SmoothFunction)ff, rr);
  currentContext->analysis();
  updateColorScale();
  // for 3d, rebuffer
  update(MATRIX);
  regionStatsImageInvalidated();
}

void Base::smoothDeleteCmd()
{
  currentContext->setSmooth(0);
  currentContext->analysis();
  updateColorScale();
  // for 3d, rebuffer
  update(MATRIX);
  regionStatsImageInvalidated();
}

void Base::threadsCmd(int th)
{
  if (th>=1)
    nthreads_ = th;
}

// not used
// don't know if this is used by anyone else
void Base::unloadFitsCmd()
{
  unloadAllFits();
  update(MATRIX);
}

// Refresh is meant for real-time capture: the data is rewritten in place
// (mmap or shared memory) and simply redisplayed. That is only safe if the
// layout still matches what was parsed at load time, so verify it first.
// If instead the file was replaced, or its data moved within the file, but
// the new image has the same layout, set reload: the caller must reload the
// file rather than redisplay it. That is only possible if canReload.
int Base::checkRefreshContext(Context* cx, int* reload, int canReload)
{
  FitsImage* ptr = cx->fits;
  while (ptr) {
    FitsFile* ff = ptr->fitsFile();
    if (ff) {
      volatile FitsFile::RefreshStatus rr = FitsFile::REFRESHERROR;
      const char* volatile err = "data changed while being checked";
      SETSIGBUS
      const char* msg;
      rr = ff->checkRefresh(&msg);
      err = msg;
      if (rr == FitsFile::REFRESHSTALE) {
	// the mapping is out of date, read the image as it is now
	FitsFitsMMapIncr now(ff->refSpec(), FitsFile::RELAXIMAGE);
	if (!now.isValid() || !now.head())
	  rr = FitsFile::REFRESHERROR;
	else if ((msg = FitsFile::compareLayout(ff->head(), now.head()))) {
	  rr = FitsFile::REFRESHERROR;
	  err = msg;
	}
      }
      CLEARSIGBUS

      if (rr == FitsFile::REFRESHSTALE) {
	if (canReload && !cx->fits->nextMosaic())
	  *reload = 1;
	else
	  rr = FitsFile::REFRESHERROR;
      }

      if (rr == FitsFile::REFRESHERROR) {
	const char* fn = ptr->getFileName(ROOTBASE);
	Tcl_AppendResult(interp, "Unable to refresh ", fn ? fn : "image",
			 ": ", err, ". Refresh requires the new image to have "
			 "the same size, dimensions, and data type; "
			 "please reload the image instead.", NULL);
	result = TCL_ERROR;
	return 0;
      }
    }
    ptr = ptr->nextMosaic();
  }

  return 1;
}

void Base::updateFitsCmd()
{
  int reload = 0;
  if (!checkRefreshFits(&reload))
    return;
  if (reload) {
    Tcl_AppendResult(interp, "reload", NULL);
    return;
  }

  update(MATRIX);
  regionStatsImageInvalidated();
}

// Recentre a resampled HEALPix window (zenithal/conic) on the current
// pan position, or on (lon, lat) [deg, the map's own sky system].
void Base::updateFitsCenterCmd()
{
  const char* err = hpxRecentre(HPXPAN, 0, 0);
  if (err) {
    Tcl_AppendResult(interp, err, NULL);
    result = TCL_ERROR;
  }
}

void Base::updateFitsCenterCmd(const Vector& vv)
{
  const char* err = hpxRecentre(HPXCENTER, vv[0], vv[1]);
  if (err) {
    Tcl_AppendResult(interp, err, NULL);
    result = TCL_ERROR;
  }
}

// Rebuild a HEALPix window, mode:
//   HPXPAN     around the current pan position
//   HPXCENTER  centred on (lon, lat) (for a conic, lat is its new
//              reference latitude), then pan there
//   HPXPANTO   for a pan to (lon, lat): centred there (a conic keeps its
//              reference latitude), then pan there
//   HPXFIT     for zoom to fit: the whole projection plane (fov), at the
//              pixel size that fits it in the frame (lon = the fit factor)
// (lon, lat) are in the map's own sky system [deg]. Like a slice change,
// the data under the frame changes: the load steps rerun (WCS, clip),
// contours are regenerated, and the pan and crosshair go back to the same
// sky positions in the new image. Regions are not remapped yet.
// Returns NULL, or an error message.
const char* Base::hpxRecentre(HPXMode mode, double lon, double lat,
				int drag)
{
  // The key channel drives the rebuild (REF coords are its pixels); every
  // other channel that is a window (RGB/HSV/HLS/multicolor) is rebuilt
  // with the same centre and geometry, so all of them stay on one
  // projection and the per-channel alignment (a linear fit) stays exact.
  FitsImage* ptr = hpxKeyWindow();
  if (!ptr)
    return " not a HEALPix zenithal/conic window";

  int nc = hpxContextCount();
  std::vector<Context*> cc;
  for (int ii=0; ii<nc; ii++) {
    Context* ctx = hpxContextAt(ii);
    if (ctx && ctx->fits && ctx->fits->isHPXWindow())
      cc.push_back(ctx);
  }

  // sky positions to restore afterwards
  double plon, plat, clon, clat;
  int pan = ptr->hpxNativeAtRef(cursor, &plon, &plat);
  int cross = ptr->hpxNativeAtRef(crosshair, &clon, &clat);

  // regions, listed while the old WCS is still in place (not for
  // XLON/XLAT maps, which have no sky system to go through)
  Coord::SkyFrame msky;
  int remap = ptr->hpxSkyFrame(&msky);
  std::vector<std::string> mtext[3];
  int mcount[3] = {0,0,0};
  if (remap)
    hpxListMarkers(msky, mtext, mcount);

  // During a drag, regenerating contours on every step is too slow
  // (~150 ms for a frame-sized window). Carry them into the new window
  // through the sky instead (Context::hpxCarryContours), and regenerate
  // on release. An affine fit at the pan point isn't enough: a wide TAN
  // window is far from linear, and the error builds up over a drag.
  std::vector<FitsHead*> oldHead(cc.size(), (FitsHead*)NULL);
  std::vector<Matrix> oldRefToWin(cc.size());
  for (size_t ii=0; ii<cc.size(); ii++) {
    cc[ii]->hpxSaveAuxContours(cc[ii]->fits);
    if (drag)
      oldHead[ii] = cc[ii]->fits->hpxHeadCopy();
    oldRefToWin[ii] = cc[ii]->fits->hpxRefToWindow();
  }

  // Automatic rebuilds (pan, pan to) also fit the window to the display:
  // pixels as fine as one screen pixel at the current zoom (never finer
  // than HEALPix's) and twice the visible area. A zenithal window is
  // centred on the target; a conic keeps its reference latitude and
  // slides its window across the projection to the target.
  double opix = ptr->hpxPixel();
  double npix = opix;
  int ok =0;
  // the rebuild, as applied to every channel: 0 none, 1 recentre on
  // (rlon, rlat), 2 reshape to (rlon, rlat, npix, ww, hh, centre)
  int how =0;
  double rlon =0, rlat =0;
  int ww =0, hh =0;
  double centre[2] = {0,0};
  int useCentre =0;
  switch (mode) {
  case HPXCENTER:
    how = 1;
    rlon = lon;
    rlat = lat;
    break;
  case HPXFIT:
    {
      double pw, ph;
      ptr->hpxPlane(&pw, &ph);
      double ss = lon > 0 ? lon : 1;
      // blocked, each displayed pixel is block window pixels
      Vector bf = currentContext->blockFactor();
      double fx = pw/(options->width*bf[0]);
      double fy = ph/(options->height*bf[1]);
      npix = (fx > fy ? fx : fy)/ss;
      if (npix < ptr->hpxPixelHPX())
	npix = ptr->hpxPixelHPX();
      ww = (int)ceil(pw/npix) + 2;
      hh = (int)ceil(ph/npix) + 2;
      how = 2;
      rlon = ptr->hpxLon();
      rlat = ptr->hpxLat();
      // zoom to fit sets the zoom and pan itself
      pan = 0;
    }
    break;
  case HPXPAN:
    if (!pan)
      break;
    lon = plon;
    lat = plat;
    // fall through
  case HPXPANTO:
    hpxWindowGeometry(ptr, &npix, &ww, &hh);
    how = 2;
    rlon = lon;
    if (ptr->hpxIsConic()) {
      rlat = ptr->hpxLat();
      centre[0] = lon;
      centre[1] = lat;
      useCentre = 1;
    }
    else
      rlat = lat;
    break;
  }

  // the key channel first; the rest follow it, and a channel that fails
  // to rebuild is left as it was
  std::vector<int> rebuilt(cc.size(), 0);
  for (size_t ii=0; ii<cc.size() && how; ii++) {
    FitsImage* fits = cc[ii]->fits;
    // dragging: deep tiles only from memory (panEndCmd reads the rest)
    fits->hpxSetDrag(drag);
    if (how == 1)
      rebuilt[ii] = fits->hpxRecentre(rlon, rlat);
    else
      rebuilt[ii] = fits->hpxReshape(rlon, rlat, npix, ww, hh,
				     useCentre ? centre : NULL);
    fits->hpxSetDrag(0);
    if (fits == ptr)
      ok = rebuilt[ii];
  }

  if (!ok) {
    for (size_t ii=0; ii<cc.size(); ii++) {
      if (rebuilt[ii])
	cc[ii]->hpxFinish();
      if (oldHead[ii])
	delete oldHead[ii];
    }
    return " unable to recentre";
  }
  if (mode == HPXFIT)
    opix = ptr->hpxPixel();
  npix = ptr->hpxPixel();

  for (size_t ii=0; ii<cc.size(); ii++)
    if (rebuilt[ii])
      cc[ii]->hpxFinish();

  // the other channels' REF mapping (alignment to the key channel) must
  // be current before their contours go through it
  if (cc.size() > 1) {
    alignWCS();
    updateMatrices();
  }

  for (size_t ii=0; ii<cc.size(); ii++) {
    if (rebuilt[ii]) {
      if (oldHead[ii] && cc[ii]->hpxCarryContours(cc[ii]->fits, oldHead[ii],
						    oldRefToWin[ii]))
	hpxDragStale_ = 1;
      else
	cc[ii]->contourUpdateFV();
    }
    if (oldHead[ii])
      delete oldHead[ii];
  }

  // keep the on-screen scale when the pixel size changed
  if (opix > 0 && npix != opix) {
    zoom_[0] *= npix/opix;
    zoom_[1] *= npix/opix;
  }

  // pan: an explicit centre is panned to; otherwise keep the same sky
  // position
  Vector rr;
  if (mode == HPXCENTER || mode == HPXPANTO) {
    if (ptr->hpxRefAt(lon, lat, &rr))
      cursor = rr;
  }
  else if (pan && ptr->hpxRefAt(plon, plat, &rr))
    cursor = rr;
  if (cross && ptr->hpxRefAt(clon, clat, &rr))
    crosshair = rr;

  if (remap)
    hpxRestoreMarkers(ptr, msky, mtext, mcount);
  for (size_t ii=0; ii<cc.size(); ii++)
    cc[ii]->hpxRestoreAuxContours(cc[ii]->fits);

  // not FrameBase::updateBin(), which would reset the pan to the centre
  Base::updateBin(Matrix());

  // a deep HiPS window may want tiles it doesn't have yet
  hpxRequestTiles(ptr);
  return NULL;
}

// Ask the Tcl side (HiPSDeepWant, hipsnet.tcl) to fetch the tiles a deep
// HiPS window wanted but didn't have; it fetches a remote HiPS's in the
// background and rebuilds the window when they arrive. Doesn't disturb
// this command's result.
void Base::hpxRequestTiles(FitsImage* ptr)
{
  const char* root;
  int order, slice;
  std::vector<long long> tiles;
  if (!ptr || !ptr->hpxDeepMissing(&root, &order, &slice, &tiles) || !root)
    return;

  Tcl_Obj* cmd = Tcl_NewListObj(0, NULL);
  Tcl_IncrRefCount(cmd);
  Tcl_ListObjAppendElement(interp, cmd, Tcl_NewStringObj("HiPSDeepWant", -1));
  Tcl_ListObjAppendElement(interp, cmd,
			   Tcl_NewStringObj(options->cmdName, -1));
  Tcl_ListObjAppendElement(interp, cmd, Tcl_NewStringObj(root, -1));
  Tcl_ListObjAppendElement(interp, cmd, Tcl_NewIntObj(order));
  Tcl_Obj* ll = Tcl_NewListObj(0, NULL);
  for (size_t ii=0; ii<tiles.size(); ii++)
    Tcl_ListObjAppendElement(interp, ll, Tcl_NewWideIntObj(tiles[ii]));
  Tcl_ListObjAppendElement(interp, cmd, ll);
  Tcl_ListObjAppendElement(interp, cmd, Tcl_NewIntObj(slice));

  Tcl_InterpState state = Tcl_SaveInterpState(interp, TCL_OK);
  Tcl_EvalObjEx(interp, cmd, TCL_EVAL_GLOBAL);
  Tcl_RestoreInterpState(interp, state);
  Tcl_DecrRefCount(cmd);
}

// The key channel's image, if it is a resampled HEALPix window
// (zenithal/conic). REF coords are its pixels, so it drives pans and
// rebuilds; see hpxRecentre().
FitsImage* Base::hpxKeyWindow()
{
  FitsImage* ptr = keyContext ? keyContext->fits : NULL;
  return ptr && ptr->isHPXWindow() ? ptr : NULL;
}

// The window geometry wanted for the current display: pixel size [deg]
// one screen pixel at the current zoom (never finer than HEALPix's), and
// twice the visible area in pixels (the 2x padding lets short pans show
// data without a rebuild). FitsHPXReproj::reshape clamps it.
// Blocked by b, the display shows block pixels (b x b window pixels): the
// zoom applies to those, so the window pixel wanted is the same, but each
// screen pixel covers b window pixels and the window is b times larger.
void Base::hpxWindowGeometry(FitsImage* ptr, double* pix, int* ww, int* hh)
{
  double pp = ptr->hpxPixel();
  double ph = ptr->hpxPixelHPX();
  double zz = fabs(zoom_[0]) > fabs(zoom_[1]) ? fabs(zoom_[0]) : fabs(zoom_[1]);
  if (zz <= 0)
    zz = 1;
  Vector bf = currentContext->blockFactor();
  double wanted = pp/zz;           // [deg] per window pixel per screen pixel
  *pix = wanted > ph ? wanted : ph;
  // sized in displayed (blocked) pixels, even (as reshape() makes a
  // window), then blocked up: rounding the blocked-up size instead left a
  // blocked window a displayed pixel short of an unblocked one whenever
  // the unblocked size came out odd (2*474/8 = 118.5 -> 119 -> 120, but
  // 2*474*2/8 = 237 -> 238 window pixels = 119 displayed)
  int dw = (int)ceil(2*options->width*wanted / *pix);
  int dh = (int)ceil(2*options->height*wanted / *pix);
  dw += dw % 2;
  dh += dh % 2;
  *ww = (int)ceil(dw*bf[0]);
  *hh = (int)ceil(dh*bf[1]);

  // no bigger than the projection allows
  int mw = *ww, mh = *hh;
  ptr->hpxMaxSize(*pix, &mw, &mh);
  if (*ww > mw)
    *ww = mw;
  if (*hh > mh)
    *hh = mh;
}

// After a pan or zoom has been applied (never during a drag), rebuild a
// HEALPix window when the display wants a different window: the pixel
// size wanted at this zoom differs by more than 1.5x (zoomed in or out),
// the visible area no longer fits (zoomed out, frame resized) and the
// window could be bigger, or the pan point has moved more than 1/4 of the
// window from its centre.
void Base::hpxAutoRefresh()
{
  FitsImage* ptr = hpxKeyWindow();
  if (!ptr)
    return;

  double pix;
  int ww, hh;
  hpxWindowGeometry(ptr, &pix, &ww, &hh);
  double pp = ptr->hpxPixel();
  double zz = fabs(zoom_[0]) > fabs(zoom_[1]) ? fabs(zoom_[0]) : fabs(zoom_[1]);

  int need = 0;
  if (pix > 1.5*pp || pix < pp/1.5)
    need = 1;
  else {
    // coverage: how much of the window is visible, in displayed (blocked)
    // pixels; ww/hh are window pixels
    Vector bf = currentContext->blockFactor();
    double vw = zz > 0 ? options->width/zz : ptr->width();
    double vh = zz > 0 ? options->height/zz : ptr->height();
    if ((vw > .9*ptr->width() && ww > bf[0]*(ptr->width()+2)) ||
	(vh > .9*ptr->height() && hh > bf[1]*(ptr->height()+2)))
      need = 1;
  }
  if (!need && ptr->hpxNeedsRecentre(cursor))
    need = 1;

  if (need)
    hpxRecentre(HPXPAN, 0, 0);
  else
    // the same window: its missing tiles are still wanted (after a
    // cancel, nothing is fetching them; HiPSDeepWant skips those it has
    // or is fetching)
    hpxRequestTiles(ptr);
}

// During a drag, rebuild a HEALPix window around the pan point as it
// moves, every HPX_DRAG_STEP screen pixels, so the projection's tangent
// point follows the view. Rebuilding only on release turned the whole view
// in one step: away from the tangent point the meridians lean by about
// dlon*sin(lat), and the rebuild put north back up (10 deg at b=40, 31 deg
// at b=70 for a 12 deg pan). In small steps each turn is a fraction of a
// degree. The grabbed point (panStart) goes through the sky into the new
// window, so it stays under the pointer.
// Returns 1 if the window was rebuilt (the caller then puts the grabbed
// point back under the pointer), -1 if this step can't be taken (the
// caller then undoes it).
// A window only reaches so far from its centre (SIN 90 deg): once the
// grabbed point would be beyond that from the new pan point, it can't be
// put back under the pointer, and panStart would be left in the old
// window's pixels. Every later step then re-applied the whole drag, and
// the view spun away. Like a globe whose grabbed point has reached the
// limb, the view now stops there until the pointer comes back.
#define HPX_DRAG_STEP 2
// a drag that can't follow the pointer this close to a pole [deg] stops
// at the pole (Base::hpxPanMotion)
#define HPX_DRAG_POLE 80
int Base::hpxDragRefresh()
{
  FitsImage* ptr = hpxKeyWindow();
  if (!ptr)
    return 0;

  double zz = fabs(zoom_[0]) > fabs(zoom_[1]) ? fabs(zoom_[0]) : fabs(zoom_[1]);
  if (zz <= 0)
    zz = 1;
  if (!ptr->hpxNeedsRecentre(cursor, HPX_DRAG_STEP/zz))
    return 0;

  double slon, slat;
  // grabbed off the projection (outside a SIN disk): there's no sky point
  // to carry over, so pan this window as it is; the release rebuilds it
  if (!ptr->hpxNativeAtRef(panStart, &slon, &slat))
    return 0;
  if (!ptr->hpxReachable(cursor, panStart))
    return -1;
  if (hpxRecentre(HPXPAN, 0, 0, 1))
    return 0;

  Vector rr;
  if (ptr->hpxRefAt(slon, slat, &rr)) {
    panStart = rr;
    return 1;
  }
  return 0;
}

// Start of a drag on a HEALPix window: is there a sky point under the
// pointer (panStart) to hold? Off the projection (outside a SIN disk)
// there isn't; hpxPanMotion() then waits for the pointer to come onto it.
// Returns 1 for a HEALPix window.
int Base::hpxPanBegin()
{
  FitsImage* ptr = hpxKeyWindow();
  hpxGrabLost_ = 0;
  if (!ptr)
    return 0;

  double lon, lat;
  hpxGrabLost_ = !ptr->hpxNativeAtRef(panStart, &lon, &lat);
  return 1;
}

// Unit vector of (lon, lat) [deg], and back
static void hpxUnit(double lon, double lat, double* v)
{
  double ll = lon*M_PI/180, bb = lat*M_PI/180;
  v[0] = cos(bb)*cos(ll);
  v[1] = cos(bb)*sin(ll);
  v[2] = sin(bb);
}

static void hpxLonLat(const double* v, double* lon, double* lat)
{
  double rr = sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
  *lat = asin(v[2]/rr)*180/M_PI;
  *lon = atan2(v[1], v[0])*180/M_PI;
  if (*lon < 0)
    *lon += 360;
}

// The centre (clon, clat) turned by the rotation that carries sky point
// s onto sky point g [deg]. Returns 0 if s and g are (nearly) the same.
static int hpxTurn(double slon, double slat, double glon, double glat,
		   double* clon, double* clat)
{
  double s[3], g[3], c[3], k[3];
  hpxUnit(slon, slat, s);
  hpxUnit(glon, glat, g);
  hpxUnit(*clon, *clat, c);
  k[0] = s[1]*g[2] - s[2]*g[1];
  k[1] = s[2]*g[0] - s[0]*g[2];
  k[2] = s[0]*g[1] - s[1]*g[0];
  double sn = sqrt(k[0]*k[0] + k[1]*k[1] + k[2]*k[2]);
  double cs = s[0]*g[0] + s[1]*g[1] + s[2]*g[2];
  if (sn < 1e-12)
    return 0;
  for (int ii=0; ii<3; ii++)
    k[ii] /= sn;
  // Rodrigues
  double kc[3] = {k[1]*c[2] - k[2]*c[1],
		  k[2]*c[0] - k[0]*c[2],
		  k[0]*c[1] - k[1]*c[0]};
  double kd = k[0]*c[0] + k[1]*c[1] + k[2]*c[2];
  double r[3];
  for (int ii=0; ii<3; ii++)
    r[ii] = c[ii]*cs + kc[ii]*sn + k[ii]*kd*(1-cs);
  hpxLonLat(r, clon, clat);
  return 1;
}

// A drag on a HEALPix window, like turning a globe: the grabbed sky point
// stays under the pointer, and the window is rebuilt around the pan point
// as it moves. When the grabbed point can't stay there (past the limb of
// a SIN view, see FitsHPXReproj::reachable), the pointer slips: the view
// stays put and the sky point now under the pointer is grabbed instead,
// so the drag carries on from there. Off the projection (outside the
// disk) there is nothing to grab, so the view waits until the pointer
// comes back onto it. (Panning the window as a flat image slid the pan
// point off the sky, where no rebuild could follow it.)
//
// A zenithal window is turned on the sphere: the pan point is rotated by
// the rotation that carries the sky point under the pointer onto the
// grabbed one. Moving it by the pointer's displacement in the window's
// pixels instead assumes the projection's scale at the pointer is its
// scale at the centre: SIN undershoots towards its limb, and TAN, which
// stretches by sec^2, overshoots and runs away past 45 deg. The rebuilt
// window has north up again, which turns the view about its centre (a
// lot near a pole), so the centre is then solved for exactly
// (FitsImage::hpxDragCentre), and the window rebuilt once. A conic keeps its reference latitude and only slides,
// so it still follows the pointer in pixels (hpxDragRefresh).
// Returns 1 if handled (a HEALPix window).
int Base::hpxPanMotion(const Vector& vv)
{
  FitsImage* ptr = hpxKeyWindow();
  if (!ptr)
    return 0;

  // Motion events can arrive faster than redraws (X doesn't coalesce
  // them), and mapToRef() goes through the matrices of the last redraw;
  // with a pan pending they are for the old pan point, and each event
  // would add the whole drag again.
  if (needsUpdate == MATRIX)
    updateMatrices();

  double lon, lat;
  Vector pp = mapToRef(vv,Coord::CANVAS);
  if (hpxGrabLost_) {
    if (ptr->hpxNativeAtRef(pp, &lon, &lat)) {
      panStart = pp;
      hpxGrabLost_ = 0;
    }
    return 1;
  }

  if (ptr->hpxIsConic()) {
    Vector prev = cursor;
    cursor -= pp - panStart;
    setBinCursor();
    update(MATRIX);

    switch (hpxDragRefresh()) {
    case 1:
      // the rebuild turned the view slightly about the centre, which
      // moved the grabbed point off the pointer; put it back
      if (needsUpdate == MATRIX)
	updateMatrices();
      cursor -= mapToRef(vv,Coord::CANVAS) - panStart;
      setBinCursor();
      update(MATRIX);
      break;
    case -1:
      // slip: stay put, and hold whatever is under the pointer now
      cursor = prev;
      setBinCursor();
      update(MATRIX);
      updateMatrices();
      pp = mapToRef(vv,Coord::CANVAS);
      if (ptr->hpxNativeAtRef(pp, &lon, &lat))
	panStart = pp;
      else
	hpxGrabLost_ = 1;
      break;
    }
    return 1;
  }

  double zz = fabs(zoom_[0]) > fabs(zoom_[1]) ? fabs(zoom_[0]) : fabs(zoom_[1]);
  if (zz <= 0)
    zz = 1;

  double glon, glat, slon, slat;
  if (!ptr->hpxNativeAtRef(panStart, &glon, &glat)) {
    hpxGrabLost_ = 1;
    return 1;
  }
  // the pointer is off the projection: let go
  if (!ptr->hpxNativeAtRef(pp, &slon, &slat)) {
    hpxGrabLost_ = 1;
    return 1;
  }
  // already there: under a tenth of a window pixel
  if ((pp - panStart).length() < .1)
    return 1;

  // the new centre: a first guess turned on the sphere, then solved
  // exactly, north up as the rebuilt window will be. Past a pole there is
  // no answer: north up, the view turns over as the centre crosses the
  // pole, and the drag would then pull it straight back. So the centre
  // stops at the pole, like other north-up sky viewers, and whatever ends
  // up under the pointer is grabbed; a sideways drag there spins the
  // view, and dragging back comes off the pole.
  double olon, olat;
  if (!ptr->hpxNativeAtRef(cursor, &olon, &olat)) {
    olon = glon;
    olat = glat;
  }
  double clon = olon, clat = olat;
  hpxTurn(slon, slat, glon, glat, &clon, &clat);
  int exact = ptr->hpxDragCentre(pp, cursor, glon, glat, &clon, &clat);
  if (!exact) {
    if (fabs(olat) < HPX_DRAG_POLE || fabs(olat) >= 90 - 1e-9) {
      // slip: hold whatever is under the pointer now
      panStart = pp;
      return 1;
    }
    clon = olon;
    clat = olat > 0 ? 90 : -90;
  }
  else if (!ptr->hpxReachableSky(clon, clat, glon, glat)) {
    // slip: hold whatever is under the pointer now
    panStart = pp;
    return 1;
  }

  // near the window's centre, just pan it; otherwise rebuild there
  Vector rr;
  if (ptr->hpxRefAt(clon, clat, &rr) &&
      !ptr->hpxNeedsRecentre(rr, HPX_DRAG_STEP/zz)) {
    cursor = rr;
    setBinCursor();
    update(MATRIX);
  }
  else {
    if (hpxRecentre(HPXPANTO, clon, clat, 1))
      return 1;
    // the grabbed point in the new window
    if (exact) {
      if (ptr->hpxRefAt(glon, glat, &rr))
	panStart = rr;
      else
	hpxGrabLost_ = 1;
      return 1;
    }
  }

  if (!exact) {
    updateMatrices();
    pp = mapToRef(vv,Coord::CANVAS);
    if (ptr->hpxNativeAtRef(pp, &slon, &slat))
      panStart = pp;
    else
      hpxGrabLost_ = 1;
  }
  return 1;
}

// End of a drag: the usual refresh, then regenerate contours that were
// carried approximately during the drag.
void Base::panEndCmd(const Vector& vv)
{
  panMotionCmd(vv);
  hpxAutoRefresh();
  // tiles the drag didn't read (only those in memory were used): read
  // them now, even if the window itself needn't move
  int skipped = 0;
  for (int ii=0; ii<hpxContextCount(); ii++) {
    Context* ctx = hpxContextAt(ii);
    if (ctx && ctx->fits && ctx->fits->isHPXWindow() &&
	ctx->fits->hpxDragSkipped())
      skipped = 1;
  }
  if (skipped)
    hpxRecentre(HPXPAN, 0, 0);
  if (hpxDragStale_) {
    hpxDragStale_ = 0;
    currentContext->contourUpdateFV();
    update(PIXMAP);
  }
}

// A pan to a sky position on a HEALPix window. Convert the target to the
// map's own system directly (not through the window's WCS, which can't
// place points outside the window) and, if it is outside the window or
// far from its centre, rebuild the window there. Returns 1 if handled.
int Base::hpxPanTo(const Vector& vv, Coord::CoordSystem sys,
		   Coord::SkyFrame sky)
{
  FitsImage* ptr = hpxKeyWindow();
  double lon, lat;
  if (!ptr || !ptr->hpxNativeFromSky(vv, sys, sky, &lon, &lat))
    return 0;

  Vector rr;
  if (ptr->hpxRefAt(lon, lat, &rr) && !ptr->hpxNeedsRecentre(rr))
    return 0;

  return hpxRecentre(HPXPANTO, lon, lat) ? 0 : 1;
}

void Base::updateFitsCmd(int which, BBox bb)
{
  int reload = 0;
  if (!checkRefreshFits(&reload))
    return;
  if (reload) {
    Tcl_AppendResult(interp, "reload", NULL);
    return;
  }

  // Note: bb is in IMAGE coords
  FitsImage* ptr = currentContext->fits;
  if (which > 0) {
    for (int ii=0; ii<(which-1); ii++) {
      if (ptr)
	ptr = ptr->nextMosaic();
    }
  }

  if (ptr) {
    BBox bbb = bb*ptr->imageToRef;

    Vector ll = mapFromRef(bbb.ll,Coord::CANVAS);
    Vector lr = mapFromRef(bbb.lr(),Coord::CANVAS);
    Vector ur = mapFromRef(bbb.ur,Coord::CANVAS);
    Vector ul = mapFromRef(bbb.ul(),Coord::CANVAS);

    BBox rr(ll);
    rr.bound(lr);
    rr.bound(ur);
    rr.bound(ul);

    update(BASE, rr);
    regionStatsImageInvalidated();
  }
}

void Base::updateMagnifierCmd(const Vector& v)
{
  updateMagnifier(v);
}

void Base::updatePannerCmd()
{
  updatePanner();
}

void Base::warpCmd(const Vector& vv)
{
  warp((Vector&)vv);
}

void Base::warpToCmd(const Vector& vv)
{
  Vector rr = vv*canvasToWindow;
  warpTo(rr);
}

void Base::wcsCmd(Coord::CoordSystem sys, Coord::SkyFrame sky,
		  Coord::SkyFormat format)
{
  wcsSystem_ = sys;
  wcsSkyFrame_ = sky;
  wcsSkyFormat_ = format;
}

void Base::wcsAlignCmd(int which)
{
  wcsAlign_ = which;

  alignWCS();
  update(MATRIX);
  regionStatsImageInvalidated();
}

// used by backup
void Base::wcsAlignCmd(int which, Coord::CoordSystem sys, Coord::SkyFrame sky)
{
  wcsAlign_ = which;

  alignWCS(sys, sky);
  update(MATRIX);
  regionStatsImageInvalidated();
}

void Base::wcsAlign2Cmd(int which, Coord::CoordSystem sys, Coord::SkyFrame sky)
{
  if (!fitsimageptr_ || !fitsimageparentptr_)
    return;

  wcsAlign_ = which;
  wcsSkyFrame_ = sky;

  alignWCS((FitsImage*)fitsimageptr_, sys);
  update(MATRIX);
  regionStatsImageInvalidated();
}

void Base::wcsAlignPointerClearCmd() {
  fitsimageptr_ =NULL;
  fitsimageparentptr_ =NULL;
}

// The WCS text is read once, into a string each slice then gets its own
// stream over: the loop in wcsApply() hands the text to every slice of the
// tile, and replaceWCS() seeks back over the line it sniffs for ASDF/YAML
// and then drains the rest with rdbuf(). One shared stream gave the first
// slice everything and the rest nothing. A socket can't be rewound at all,
// and before fdstream learned to recv() on Windows it gave them all
// nothing.
void Base::wcsApply(int which, const string& text, int append)
{
  FitsImage* rr = findAllFits(which);
  if (!rr) {
    result = TCL_ERROR;
    return;
  }

  while (rr) {
    istringstream str(text);
    if (append)
      rr->appendWCS(str);
    else
      rr->replaceWCS(str);
    rr=rr->nextSlice();
  }

  wcsChanged();
}

// Called after any tile's WCS has been replaced, appended to or reset.
// A WCS mosaic places each tile by its WCS (Context::processMosaicKeywords),
// so a changed WCS has to re-place the tiles: this is also how a tile left
// pending at load time - ASDF and AVM attach their WCS only after the load
// has returned - gets aligned. Re-running the whole walk, rather than just
// the one tile, covers the reference tile itself arriving late.
void Base::wcsChanged()
{
  regionStatsImageInvalidated();

  if (currentContext->isWCSMosaic())
    currentContext->realignMosaic();

  // any frame: WCS alignment, and in subclasses the RGB channel and mask
  // alignment, depend on the WCS too, and an image whose WCS arrived after
  // the load (ASDF, AVM) was aligned without one
  alignWCS();
  update(MATRIX);
}

static int wcsReadAll(istream& in, string& text)
{
  if (!in)
    return 0;
  ostringstream ss;
  ss << in.rdbuf();
  text = ss.str();
  return 1;
}

void Base::wcsAppendCmd(int which, int fd)
{
  if (!currentContext->cfits)
    return;

  boost::fdistream in(fd);
  string text;
  if (!wcsReadAll(in, text)) {
    Tcl_AppendResult(interp, " unable to read wcs infomation", NULL);
    result = TCL_ERROR;
    return;
  }
  wcsApply(which, text, 1);
}

void Base::wcsAppendCmd(int which, const char* fn)
{
  if (!currentContext->cfits)
    return;

  ifstream in(fn);
  string text;
  if (!wcsReadAll(in, text)) {
    Tcl_AppendResult(interp, " unable to load wcs file ", fn, NULL);
    result = TCL_ERROR;
    return;
  }
  wcsApply(which, text, 1);
}

void Base::wcsAppendTxtCmd(int which, const char* txt)
{
  if (!currentContext->cfits)
    return;

  wcsApply(which, txt ? txt : "", 1);
}

void Base::wcsResetCmd(int which)
{
  if (!currentContext->cfits)
    return;

  FitsImage* rr = findAllFits(which);
  if (!rr) {
    result = TCL_ERROR;
    return;
  }

  while (rr) {
    rr->resetWCS();
    rr=rr->nextSlice();
  }

  wcsChanged();
}

void Base::wcsReplaceCmd(int which, int fd)
{
  if (!currentContext->cfits)
    return;

  boost::fdistream in(fd);
  string text;
  if (!wcsReadAll(in, text)) {
    Tcl_AppendResult(interp, " unable to read wcs infomation", NULL);
    result = TCL_ERROR;
    return;
  }
  wcsApply(which, text, 0);
}

void Base::wcsReplaceCmd(int which, const char* fn)
{
  if (!currentContext->cfits)
    return;

  ifstream in(fn);
  string text;
  if (!wcsReadAll(in, text)) {
    Tcl_AppendResult(interp, " unable to load wcs file ", fn, NULL);
    result = TCL_ERROR;
    return;
  }
  wcsApply(which, text, 0);
}

void Base::wcsReplaceTxtCmd(int which, const char* txt)
{
  if (!currentContext->cfits)
    return;

  wcsApply(which, txt ? txt : "", 0);
}

void Base::zoomCmd(const Vector& z)
{
  Vector az = ((Vector&)z).abs();
  zoom_[0] *= az[0];
  zoom_[1] *= az[1];
  update(MATRIX);
  hpxAutoRefresh();
}

void Base::zoomToCmd(const Vector& z)
{
  zoom_ = ((Vector&)z).abs();
  update(MATRIX);
  hpxAutoRefresh();
}

// FrameRGB

void Base::getRGBChannelCmd()
{
  Tcl_AppendResult(interp, "red", NULL);
}

void Base::getRGBViewCmd()
{
  Tcl_AppendResult(interp, "1 1 1", NULL);
}

void Base::getRGBSystemCmd()
{
  Tcl_AppendResult(interp, "image", NULL);
}

// FrameMultiColor

void Base::getMultiColorSystemCmd()
{
  Tcl_AppendResult(interp, "image", NULL);
}

// FrameHSV

void Base::getHSVChannelCmd()
{
  Tcl_AppendResult(interp, "hue", NULL);
}

void Base::getHSVViewCmd()
{
  Tcl_AppendResult(interp, "1 1 1", NULL);
}

void Base::getHSVSystemCmd()
{
  Tcl_AppendResult(interp, "image", NULL);
}

// FrameHLS

void Base::getHLSChannelCmd()
{
  Tcl_AppendResult(interp, "hue", NULL);
}

void Base::getHLSViewCmd()
{
  Tcl_AppendResult(interp, "1 1 1", NULL);
}

void Base::getHLSSystemCmd()
{
  Tcl_AppendResult(interp, "image", NULL);
}

// Frame3d

void Base::get3dBorderCmd()
{
  Tcl_AppendResult(interp, "1", NULL);
}

void Base::get3dBorderColorCmd()
{
  Tcl_AppendResult(interp, "blue", NULL);
}

void Base::get3dCompassCmd()
{
  Tcl_AppendResult(interp, "1", NULL);
}

void Base::get3dCompassColorCmd()
{
  Tcl_AppendResult(interp, "green", NULL);
}

void Base::get3dHighliteCmd()
{
  Tcl_AppendResult(interp, "1", NULL);
}

void Base::get3dHighliteColorCmd()
{
  Tcl_AppendResult(interp, "cyan", NULL);
}

void Base::get3dRenderMethodCmd()
{
  Tcl_AppendResult(interp, "mip", NULL);
}

void Base::get3dScaleCmd()
{
  Tcl_AppendResult(interp, "1", NULL);
}

void Base::get3dViewCmd()
{
  Tcl_AppendResult(interp, "0 0", NULL);
}

void Base::get3dViewPointCmd()
{
  Tcl_AppendResult(interp, "0 0 0 0 0", NULL);
}

void Base::get3dRenderBackgroundCmd()
{
  Tcl_AppendResult(interp, "none", NULL);
}
