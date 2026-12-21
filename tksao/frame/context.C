// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include "util.h"
#include "context.h"
#include "fitsimage.h"
#include "fvcontour.h"
#include "convolve.h"

#include "alloc.h"
#include "allocgz.h"
#include "channel.h"
#include "colorscale.h"
#include "mmap.h"
#include "mmapincr.h"
#include "share.h"
#include "sshare.h"
#include "socket.h"
#include "socketgz.h"
#include "var.h"
#include "head.h"

extern "C" {
#include "tkbltVector.h"
}

// Contour Parser Stuff
#undef yyFlexLexer
#define yyFlexLexer ctFlexLexer
#include <FlexLexer.h>

void* ctlval;
ctFlexLexer* ctlexx;
extern int ctparse(Context*, ctFlexLexer*);

int ctlex(void* vval, ctFlexLexer* ll)
{
  ctlval = vval;
  ctlexx = ll;
  return ll ? ll->yylex() : 0;
}

void cterror(Context* ct, ctFlexLexer* ll, const char* mm)
{
  Base* fr = ct->parent_;
  fr->error(mm);
  const char* cmd = ll ? ll->YYText() : (const char*)NULL;
  if (cmd && cmd[0] != '\n') {
    fr->error(": ");
    fr->error(cmd);
  }
}

typedef struct {
  char* dest;
  char** sjv;
  int ww;
  int hh;
  int dd;
  int bz;
  int mm;
} t_reorder_arg;

ostream& operator<<(ostream& ss, const FitsZBound& bb)
{
  ss << bb.zmin << ' ' << bb.zmax;
  return ss;
}

Context::Context()
{
  parent_ = NULL;

  bfits_ =NULL;
  fits =NULL;
  cfits =NULL;

  shareWCS_ =0;

  manageAxes_ =0;
  axesOrder_ =123;

  loadInit(0, Base::NOMOSAIC, Coord::WCS);

  binFunction_ = FitsHist::SUM;
  binFactor_ = Vector(1,1);
  binBufferSize_ = 1024;
  binDepth_ = 1;

  blockFactor_ = Vector(1,1);
  blockNanZero_ =0;

  doSmooth_ =0;
  smoothFunction_ =GAUSSIAN;
  smoothRadius_ =3;
  smoothRadiusMinor_ =3;
  smoothSigma_ =1.5;
  smoothSigmaMinor_ =1.5;
  smoothAngle_ =0;

  thread_ =NULL;

  hasContour_ =0;
  auxSetSeq_ =0;
  auxLoading_ =NULL;
  auxNativeOn_ =0;
  auxNativeOK_ =0;
  auxNativeOpen_ =0;

  contourWCSSystem_ = Coord::WCS;
  contourWCSSkyFrame_ = Coord::ICRS;
}

Context::~Context()
{
}

void Context::analysis()
{
  if (DebugPerf)
    cerr << "Context::analysis()" << endl;

  // 3d raytrace threads read the analysis data about to be rebuilt
  parent_->cancelDetach();

  if (thread_)
    delete [] thread_;
  thread_ = new pthread_t[parent_->nthreads_];
  t_smooth_arg* targ = new t_smooth_arg[parent_->nthreads_];

  int cnt =0;
  FitsImage* ptr = fits;
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      sptr->analysis(doSmooth_, &thread_[cnt], &targ[cnt]);

      cnt++;
      if (cnt == parent_->nthreads_) {
	if (doSmooth_) {
	  for (int ii=0; ii<cnt; ii++) {
	    int rr = pthread_join(thread_[ii], NULL);
	    if (rr)
	      internalError("Unable to Join Thread");

	    if (targ[ii].kernel)
	      delete [] targ[ii].kernel;
	    if (targ[ii].src)
	      delete [] targ[ii].src;
	  }
	}
	cnt =0;
      }
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }

  if (doSmooth_) {
    for (int ii=0; ii<cnt; ii++) {
      int rr = pthread_join(thread_[ii], NULL);
      if (rr)
	internalError("Unable to Join Thread");

      if (targ[ii].kernel)
	delete [] targ[ii].kernel;
      if (targ[ii].src)
	delete [] targ[ii].src;
    }
  }

  delete [] targ;
  delete [] thread_;
  thread_ =NULL;

  clearHist();
  updateClip();
}

Matrix Context::bin(const Vector& vv)
{
  Matrix mm;
  if (fits) {
    mm = fits->bin(vv);
    binFinish();
  }
  return mm;
}

Matrix Context::binCenter()
{
  Matrix mm;
  if (fits) {
    mm = fits->binCenter();
    binFinish();
  }
  return mm;
}

Matrix Context::binCursor()
{
  Matrix mm;
  if (fits) {
    mm = fits->binCursor();
    binFinish();
  }
  return mm;
}

void Context::binFinish()
{
  if (DebugPerf)
    cerr << "Context::binFinish()" << endl;

  if (!fits->isHist())
    return;

  // delete any previous slices
  {
    FitsImage* ptr = fits->nextSlice();
    fits->setNextSlice(NULL);
    while (ptr) {
      FitsImage* tmp = ptr->nextSlice();
      delete ptr;
      ptr = tmp;
    }
  }

  // finish bin
  loadInit(1, Base::NOMOSAIC,Coord::WCS);
  cfits = fits;

  // bin data cube
  int bd = binDepth_;
  if (bd > 1) {
    naxis_[2] =1; // first
    shareWCS_ =1;
    FitsImage* ptr = fits;
    for (int ii=1; ii<bd; ii++) {
      FitsImage* next = new FitsImageFitsNextHist(this, parent_->interp, fits, ptr->baseFile(), ii+1);
      if (next->isValid()) {
	ptr->setNextSlice(next);
	ptr = next;
	naxis_[2]++;
      }
      else {
	delete next;
	break;
      }
    }
  }

  // params in DATA coords 0-n
  iparams.set(0,naxis_[2]);
  cparams.set(0,naxis_[2]);

  resetSecMode();
  loadFinish();
}

// After FitsImage::hpxRecentre() has rebuilt the data, redo the load
// steps (WCS, sections, analysis), as binFinish() does for bin.
void Context::hpxFinish()
{
  if (DebugPerf)
    cerr << "Context::hpxFinish()" << endl;

  if (!fits)
    return;

  loadInit(1, Base::NOMOSAIC,Coord::WCS);
  cfits = fits;

  // params in DATA coords 0-n
  iparams.set(0,naxis_[2]);
  cparams.set(0,naxis_[2]);

  resetSecMode();
  loadFinish();
}

// Aux contours (loaded from files) on a HEALPix window. Their vertices
// are in REF coords, and a recentred window's old-to-new mapping isn't
// affine, so they go through the sky. Before the rebuild, any level not
// yet in the image's sky copy is converted (its geometry is still
// complete in the current window); levels that have been deleted are
// dropped from the copy.
void Context::hpxSaveAuxContours(FitsImage* ptr)
{
  std::vector<HPXAuxLevel>& store = ptr->hpxAux();

  // every aux level, collected once: searching the sets from inside a
  // loop over them would move the list cursors
  std::vector<ContourLevel*> levels;
  if (auxsets_.head())
    do {
      List<ContourLevel>& ll = auxsets_.current()->levels();
      if (ll.head())
	do
	  levels.push_back(ll.current());
	while (ll.next());
    } while (auxsets_.next());

  // drop levels that no longer exist
  for (size_t ii=0; ii<store.size(); ) {
    int found =0;
    for (size_t jj=0; jj<levels.size() && !found; jj++)
      if (levels[jj] == store[ii].level)
	found =1;
    if (found)
      ii++;
    else
      store.erase(store.begin()+ii);
  }

  for (size_t ll=0; ll<levels.size(); ll++) {
    ContourLevel* cl = levels[ll];
    int known =0;
    for (size_t ii=0; ii<store.size(); ii++)
      if (store[ii].level == cl)
	known =1;
    if (known)
      continue;

    HPXAuxLevel al;
    al.level = cl;
    List<Contour>& lc = cl->lcontour();

    // every vertex of the level through the WCS in one batch
    std::vector<Vector> refs;
    std::vector<size_t> lens;
    if (lc.head())
      do {
	size_t nv =0;
	List<Vertex>& lv = lc.current()->lvertex();
	if (lv.head())
	  do {
	    refs.push_back(lv.current()->vector);
	    nv++;
	  } while (lv.next());
	lens.push_back(nv);
      } while (lc.next());
    std::vector<double> lon(refs.size()), lat(refs.size());
    if (refs.size() &&
	!ptr->hpxNativesAtRef(refs.size(), refs.data(), lon.data(), lat.data()))
      for (size_t ii=0; ii<refs.size(); ii++)
	lon[ii] = lat[ii] = NAN;

    size_t kk =0;
    for (size_t jj=0; jj<lens.size(); jj++) {
      std::vector<double> line;
      for (size_t vv=0; vv<lens[jj]; vv++, kk++) {
	if (isfinite(lon[kk]) && isfinite(lat[kk])) {
	  line.push_back(lon[kk]);
	  line.push_back(lat[kk]);
	}
	else if (line.size()) {
	  // a vertex off the sky: break the line
	  if (line.size() >= 4)
	    al.lines.push_back(line);
	  line.clear();
	}
      }
      if (line.size() >= 4)
	al.lines.push_back(line);
    }
    store.push_back(al);
  }
}

// After the rebuild: regenerate each level's polylines from the sky copy
// in the new window. Lines are split where a vertex can't be placed, or
// where consecutive vertices land far apart (a jump across the
// projection's seam or edge), so nothing is drawn across the image.
void Context::hpxRestoreAuxContours(FitsImage* ptr)
{
  std::vector<HPXAuxLevel>& store = ptr->hpxAux();
  for (size_t ii=0; ii<store.size(); ii++)
    hpxRestoreAuxLevel(ptr, store[ii]);
}

// one level of hpxRestoreAuxContours
void Context::hpxRestoreAuxLevel(FitsImage* ptr, HPXAuxLevel& al)
{
  double jump = .25*(ptr->width() > ptr->height() ?
		     ptr->width() : ptr->height());

  ContourLevel* cl = (ContourLevel*)al.level;
  List<Contour>& lc = cl->lcontour();
  lc.deleteAll();

  // every vertex of the level through the WCS in one batch
  std::vector<double> lon, lat;
  for (size_t jj=0; jj<al.lines.size(); jj++) {
    std::vector<double>& line = al.lines[jj];
    for (size_t kk=0; kk+1<line.size(); kk+=2) {
      lon.push_back(line[kk]);
      lat.push_back(line[kk+1]);
    }
  }
  std::vector<Vector> refs(lon.size());
  if (lon.size() &&
      !ptr->hpxRefsAt(lon.size(), lon.data(), lat.data(), refs.data()))
    for (size_t kk=0; kk<refs.size(); kk++)
      refs[kk] = Vector(NAN, NAN);

  size_t vi =0;
  for (size_t jj=0; jj<al.lines.size(); jj++) {
    std::vector<double>& line = al.lines[jj];
    Contour* cc = new Contour(cl);
    Vector prev;
    int nn =0;
    for (size_t kk=0; kk+1<line.size(); kk+=2, vi++) {
      Vector rr = refs[vi];
      int placed = isfinite(rr[0]) && isfinite(rr[1]);
      int ok = placed;
      if (ok && nn && (rr-prev).length() > jump)
	ok =0;
      if (!ok) {
	// break the line here
	if (nn >= 2)
	  lc.append(cc);
	else
	  delete cc;
	cc = new Contour(cl);
	nn =0;
	if (!placed)
	  continue;
      }
      cc->lvertex().append(new Vertex(rr));
      prev = rr;
      nn++;
    }
    if (nn >= 2)
      lc.append(cc);
    else
      delete cc;
  }
}

// During a drag: move the generated contours from the previous window
// (header `from`, REF->window pixels `oldRefToWin`, see
// FitsImage::hpxRefToWindow) into the current one through the sky,
// exactly, instead of regenerating them on every step. All vertices go
// through one batch transform. Lines are split where a vertex can't be
// placed, falls outside the new window, or jumps across the window, as
// for aux contours.
// Returns 0 if they couldn't be carried (the caller regenerates).
int Context::hpxCarryContours(FitsImage* ptr, FitsHead* from,
			      const Matrix& oldRefToWin)
{
  if (!hasContour_)
    return 1;
  List<ContourLevel>& ll = fvcontour_.lcontourlevel();

  std::vector<double> xx, yy;
  if (ll.head())
    do {
      List<Contour>& lc = ll.current()->lcontour();
      if (lc.head())
	do {
	  List<Vertex>& lv = lc.current()->lvertex();
	  if (lv.head())
	    do {
	      Vector img = lv.current()->vector * oldRefToWin;
	      xx.push_back(img[0]);
	      yy.push_back(img[1]);
	    } while (lv.next());
	} while (lc.next());
    } while (ll.next());
  if (xx.empty())
    return 1;
  if (!ptr->hpxRemapImage(from, xx.size(), xx.data(), yy.data()))
    return 0;

  double jump = .25*(ptr->width() > ptr->height() ?
		     ptr->width() : ptr->height());
  // Contours only cover the window they were generated for; keep the parts
  // inside the new window (the rest would hang off the image), and leave
  // newly exposed sky to the regeneration on release. Window pixels ->
  // REF here; the bounds are checked in the (blocked) image's pixels.
  Matrix winToRef = ptr->hpxWindowToRef();
  double xmax = ptr->width() + .5;
  double ymax = ptr->height() + .5;
  for (size_t ii=0; ii<xx.size(); ii++) {
    if (!(isfinite(xx[ii]) && isfinite(yy[ii])))
      continue;
    Vector rr = Vector(xx[ii],yy[ii]) * winToRef;
    Vector bi = rr * ptr->refToImage;
    if (bi[0] >= .5 && bi[0] <= xmax && bi[1] >= .5 && bi[1] <= ymax) {
      xx[ii] = rr[0];
      yy[ii] = rr[1];
    }
    else
      xx[ii] = yy[ii] = NAN;
  }
  size_t kk =0;
  if (ll.head())
    do {
      ContourLevel* cl = ll.current();
      List<Contour>& lc = cl->lcontour();
      // take the old contours out, then append the remapped pieces
      List<Contour> old;
      while (lc.head())
	old.append(lc.extract());
      if (old.head())
	do {
	  Contour* cc = new Contour(cl);
	  Vector prev;
	  int nn =0;
	  List<Vertex>& lv = old.current()->lvertex();
	  if (lv.head())
	    do {
	      double ix = xx[kk];
	      double iy = yy[kk];
	      kk++;
	      Vector rr = Vector(ix,iy);	// already REF
	      int ok = isfinite(ix) && isfinite(iy);
	      if (ok && nn && (rr-prev).length() > jump)
		ok =0;
	      if (!ok) {
		if (nn >= 2)
		  lc.append(cc);
		else
		  delete cc;
		cc = new Contour(cl);
		nn =0;
		if (!(isfinite(ix) && isfinite(iy)))
		  continue;
	      }
	      cc->lvertex().append(new Vertex(rr));
	      prev = rr;
	      nn++;
	    } while (lv.next());
	  if (nn >= 2)
	    lc.append(cc);
	  else
	    delete cc;
	} while (old.next());
      old.deleteAll();
    } while (ll.next());
  return 1;
}

int Context::block()
{
  if (DebugPerf)
    cerr << "Context::block()" << endl;

  // 3d raytrace threads read the block data about to be rebuilt
  parent_->cancelDetach();

  int doBlock = (blockFactor_[0] != 1 && blockFactor_[1] != 1) ? 1 : 0;
  int rr =1;

  // primary
  if (thread_)
    delete [] thread_;
  thread_ = new pthread_t[parent_->nthreads_];
  {
    // with fewer images than threads, let each image split its work
    int nimg =0;
    for (FitsImage* ptr=fits; ptr; ptr=ptr->nextMosaic())
      for (FitsImage* sptr=ptr; sptr; sptr=sptr->nextSlice())
	nimg++;
    int share = nimg ? parent_->nthreads_/nimg : 1;
    if (share < 1)
      share = 1;

    int cnt =0;
    FitsImage* ptr = fits;
    while (ptr) {
      FitsImage* sptr = ptr;
      while (sptr) {
	sptr->block(&thread_[cnt], share);
	cnt++;
	if (cnt == parent_->nthreads_) {
	  if (doBlock) {
	    for (int ii=0; ii<cnt; ii++) {
	      int tt = pthread_join(thread_[ii], NULL);
	      if (tt) {
		internalError("Unable to Join Thread");
		rr =0;
	      }
	    }
	  }
	  cnt =0;
	}
	sptr = sptr->nextSlice();
      }
      ptr = ptr->nextMosaic();
    }

    if (doBlock) {
      for (int ii=0; ii<cnt; ii++) {
	int tt = pthread_join(thread_[ii], NULL);
	if (tt) {
	  internalError("Unable to Join Thread");
	  rr =0;
	}
      }
    }
  }
  delete [] thread_;
  thread_ =NULL;

  resetSecMode();

  switch (mosaicType) {
  case Base::IRAF:
  case Base::WCSMOSAIC:
    rr &= processMosaicKeywords(fits);
    break;
  default:
    break;
  }

  return rr;
}

void Context::bltHist(char* xname, char* yname, int num)
{
  if (!fits)
    return;

  switch (frScale.clipScope()) {
  case FrScale::GLOBAL:
    frScale.histogram(fits,num);
    break;
  case FrScale::LOCAL:
    frScale.histogram(cfits,num);
    break;
  }

  int nn = num+1;
  double* x = frScale.histogramX();
  double* y = frScale.histogramY();

  Blt_Vector* xx;
  Blt_GetVector(parent_->interp, xname, &xx);
  Blt_ResetVector(xx, x, nn, nn*sizeof(double), TCL_VOLATILE);

  Blt_Vector* yy;
  Blt_GetVector(parent_->interp, yname, &yy);
  Blt_ResetVector(yy, y, nn, nn*sizeof(double), TCL_VOLATILE);
}

int Context::calcSlice()
{
  int cnt =1;
  for (int jj=3; jj<FTY_MAXAXES; jj++) {
    int cc =1;
    for (int ii=2; ii<jj; ii++)
      cc *= naxis_[ii];
    cnt += (slice_[jj]-1) * cc;
  }

  return cnt;
}

void Context::clearHist()
{
  frScale.clearHistogram();
  frScale.clearHistequ();
}

// called by the contour file parser for each level it completes
void Context::contourAppendAux(ContourLevel* ct)
{
  if (auxLoading_)
    auxLoading_->levels().append(ct);
  else
    delete ct;
}

// While loading aux contours onto a HEALPix window, keep each vertex's
// position in the map's own sky, before the window places it. A vertex
// the window can't place (e.g. the far side of a SIN window) is dropped
// from the window's lines but kept here, so it is drawn once a recentre
// brings it into view. A vertex with no sky position (e.g. in IMAGE
// coords) turns this off for the whole load.
void Context::auxNativeNode(ContourLevel* cl, const Vector& vv,
			    Coord::CoordSystem sys, Coord::SkyFrame sky)
{
  if (!auxNativeOn_ || !auxNativeOK_)
    return;

  double lon, lat;
  if (sys < Coord::WCS || !fits ||
      !fits->hpxNativeFromSky(vv, sys, sky, &lon, &lat) ||
      !isfinite(lon) || !isfinite(lat)) {
    auxNativeOK_ =0;
    return;
  }

  if (!auxNativeOpen_ || auxNative_.empty() || auxNative_.back().level != cl) {
    HPXAuxLevel al;
    al.level = cl;
    al.lines.push_back(std::vector<double>());
    auxNative_.push_back(al);
    auxNativeOpen_ =1;
  }
  std::vector<double>& line = auxNative_.back().lines.back();
  line.push_back(lon);
  line.push_back(lat);
}

void Context::contourCreateFV(const char* color, int width, int dash,
			      FVContour::Method method, int numlevel, 
			      int smooth, 
			      FrScale::ColorScaleType colorScaleType,
			      float expo,
			      FrScale::ClipMode clipMode, float autoCutPer,
			      FrScale::ClipScope clipScope,
			      double low, double high, const char* level)
{
  FrScale fr = frScale;
  fr.setColorScaleType(colorScaleType);
  fr.setExpo(expo);
  fr.setClipMode(clipMode);
  fr.setAutoCutPer(autoCutPer);
  fr.setClipScope(clipScope);
  fr.setLow(low);
  fr.setHigh(high);

  FitsImage* ptr = isMosaic() ? fits : cfits;
  if (!ptr)
    return;
  
  fvcontour_.create(parent_, ptr, &fr,
		    color, width, dash, method, numlevel, smooth, level);
  contourThreadFV(ptr);
  hasContour_ =1;
}

void Context::contourUpdateFV()
{
  if (!cfits)
    return;

  if (!hasContour_)
    return;

  switch (fvcontour_.frScale()->clipScope()) {
  case FrScale::GLOBAL:
    break;
  case FrScale::LOCAL:
    updateClip(fvcontour_.frScale());
    break;
  }

  FitsImage* ptr = isMosaic() ? fits : cfits;
  if (!ptr)
    return;

  fvcontour_.update(ptr);
  contourThreadFV(ptr);
}

void Context::contourThreadFV(FitsImage* ptr)
{
  if (thread_)
    delete [] thread_;
  thread_ = new pthread_t[parent_->nthreads_];
  t_fvcontour_arg* targ = new t_fvcontour_arg[parent_->nthreads_];

  int cnt =0;
  while (ptr) {
    fvcontour_.append(ptr, &thread_[cnt], &targ[cnt]);

    cnt++;
    if (cnt == parent_->nthreads_) {
      for (int ii=0; ii<cnt; ii++) {
	int rr = pthread_join(thread_[ii], NULL);
	if (rr)
	  internalError("Unable to Join Thread");

	fvcontour_.append(targ[ii].lcl);

	if (targ[ii].contour)
	  delete [] targ[ii].contour;
	if (targ[ii].lcl)
	  delete targ[ii].lcl;
	if (targ[ii].src)
	  delete [] targ[ii].src;
	if (targ[ii].dest)
	  delete [] targ[ii].dest;
      }
      cnt =0;
    }

    ptr = ptr->nextMosaic();
  }


  for (int ii=0; ii<cnt; ii++) {
    int rr = pthread_join(thread_[ii], NULL);
    if (rr)
      internalError("Unable to Join Thread");

    fvcontour_.append(targ[ii].lcl);

    if (targ[ii].contour)
      delete [] targ[ii].contour;
    if (targ[ii].lcl)
      delete targ[ii].lcl;
    if (targ[ii].src)
      delete [] targ[ii].src;
    if (targ[ii].dest)
      delete [] targ[ii].dest;
  }
  
  delete [] targ;
  delete [] thread_;
  thread_ =NULL;

  // per level styles, on the main thread
  fvcontour_.applyStyles();
}

void Context::contourDeleteFV()
{
  fvcontour_.lcontourlevel().deleteAll();
  hasContour_ =0;
}

void Context::contourDeleteAux()
{
  hpxForgetAux(NULL);
  auxsets_.deleteAll();
}

// returns 0 if there is no set with that id
int Context::contourDeleteAux(int id)
{
  AuxContourSet* set = findAuxSet(id);
  if (!set)
    return 0;

  hpxForgetAux(set);
  auxsets_.extract();
  delete set;
  return 1;
}

AuxContourSet* Context::findAuxSet(int id)
{
  if (auxsets_.head())
    do
      if (auxsets_.current()->id() == id)
	return auxsets_.current();
    while (auxsets_.next());
  return NULL;
}

// Drop a set's levels (NULL: every set's) from the HEALPix sky copies
// before the levels are deleted. Otherwise a new level allocated at a
// freed address would look already known to hpxSaveAuxContours, and get
// the old level's lines.
void Context::hpxForgetAux(AuxContourSet* set)
{
  std::vector<const void*> gone;
  if (set) {
    List<ContourLevel>& ll = set->levels();
    if (ll.head())
      do
	gone.push_back(ll.current());
      while (ll.next());
  }

  for (FitsImage* ptr = fits; ptr; ptr = ptr->nextMosaic())
    for (FitsImage* sptr = ptr; sptr; sptr = sptr->nextSlice()) {
      std::vector<HPXAuxLevel>& store = sptr->hpxAux();
      if (!set) {
	store.clear();
	continue;
      }
      for (size_t ii=0; ii<store.size(); ) {
	int found =0;
	for (size_t jj=0; jj<gone.size() && !found; jj++)
	  if (gone[jj] == store[ii].level)
	    found =1;
	if (found)
	  store.erase(store.begin()+ii);
	else
	  ii++;
      }
    }
}

void Context::contourListFV(ostream& str, Coord::CoordSystem sys,
			    Coord::SkyFrame sky)
{
  if (!cfits)
    return;

  if (!hasContour_)
    return;

  contourList(str, sys, sky, fvcontour_.lcontourlevel());
}

void Context::contourListAux(ostream& str, Coord::CoordSystem sys, 
			     Coord::SkyFrame sky)
{
  if (!cfits)
    return;

  if (!auxsets_.head())
    return;

  // one file: a single header listing every level of every set, then the
  // sets' levels in order
  std::vector<double> lev;
  int any =0;
  do {
    List<ContourLevel>& cl = auxsets_.current()->levels();
    if (cl.head()) {
      any =1;
      do
	lev.push_back(cl.current()->level());
      while (cl.next());
    }
  } while (auxsets_.next());
  if (!any)
    return;

  contourListHeader(str, sys, sky, lev);
  auxsets_.head();
  do
    contourListAuxLevels(str, sys, sky, auxsets_.current());
  while (auxsets_.next());
}

// one set, as a file of its own
void Context::contourListAux(ostream& str, Coord::CoordSystem sys,
			     Coord::SkyFrame sky, int id)
{
  if (!cfits)
    return;

  AuxContourSet* set = findAuxSet(id);
  if (!set || !set->levels().head())
    return;

  List<ContourLevel>& cl = set->levels();
  std::vector<double> lev;
  do
    lev.push_back(cl.current()->level());
  while (cl.next());

  contourListHeader(str, sys, sky, lev);
  contourListAuxLevels(str, sys, sky, set);
}

void Context::contourListAuxLevels(ostream& str, Coord::CoordSystem sys,
				   Coord::SkyFrame sky, AuxContourSet* set)
{
  List<ContourLevel>& cl = set->levels();
  if (cl.head())
    do
      cl.current()->list(str, cfits, sys, sky);
    while (cl.next());
}

void Context::contourList(ostream& str, Coord::CoordSystem sys,
			  Coord::SkyFrame sky, List<ContourLevel>& cl)
{
  if (cl.head()) {
    std::vector<double> lev;
    do
      lev.push_back(cl.current()->level());
    while (cl.next());

    contourListHeader(str, sys, sky, lev);
    cl.head();
    do
      cl.current()->list(str, cfits, sys, sky);
    while (cl.next());
  }
}

void Context::contourListHeader(ostream& str, Coord::CoordSystem sys,
				Coord::SkyFrame sky, std::vector<double>& lev)
{
  str << "# Contour file format: DS9 version 7.5" << endl;

  str << "# levels=( ";
  for (size_t ii=0; ii<lev.size(); ii++)
    str << lev[ii] << ' ';
  str << ')' << endl;

  str << "global color=green width=1 dash=no dashlist=8 3" << endl;
  coord.listCoordSystem(str, sys, sky, cfits);
  str << endl;
}

// Parse one contour file into a new set, optionally overriding the
// file's line style (color != NULL). Returns the set, or NULL if the
// file held no levels (nothing is added then).
AuxContourSet* Context::contourLoadAuxSet(istream& str, const char* name,
					  Coord::CoordSystem sys,
					  Coord::SkyFrame sky,
					  const char* color, int width,
					  int dash, int* dlist)
{
  contourWCSSystem_ = sys;
  contourWCSSkyFrame_ = sky;

  // the id is handed out only if the set is kept
  auxLoading_ = new AuxContourSet(0, name);
  auxNative_.clear();
  auxNativeOn_ = fits && fits->isHPXWindow();
  auxNativeOK_ =1;
  auxNativeOpen_ =0;
  ctFlexLexer* ll = new ctFlexLexer(&str);
  ctparse(this, ll);
  delete ll;
  AuxContourSet* set = auxLoading_;
  auxLoading_ =NULL;
  int native = auxNativeOn_ && auxNativeOK_;
  auxNativeOn_ =0;

  if (!set->levels().head()) {
    auxNative_.clear();
    delete set;
    return NULL;
  }

  // a HEALPix window: seed the sky copy from the file's own sky
  // positions, and draw the levels from it. hpxSaveAuxContours then
  // sees them as known and won't redo them from the window's lines,
  // which lack the parts it couldn't place.
  if (native && !auxNative_.empty()) {
    std::vector<HPXAuxLevel>& store = fits->hpxAux();
    List<ContourLevel>& lvl = set->levels();
    if (lvl.head())
      do {
	HPXAuxLevel al;
	al.level = lvl.current();
	for (size_t ii=0; ii<auxNative_.size(); ii++)
	  if (auxNative_[ii].level == al.level &&
	      auxNative_[ii].lines.back().size() >= 4)
	    al.lines.push_back(auxNative_[ii].lines.back());
	store.push_back(al);
	hpxRestoreAuxLevel(fits, store.back());
      } while (lvl.next());
  }
  auxNative_.clear();

  if (color)
    set->setStyle(color, width, dash, dlist);
  // what "as loaded" goes back to includes the override
  set->captureLoaded();

  set->setId(++auxSetSeq_);
  auxsets_.append(set);
  return set;
}

void Context::contourLoadAux(istream& str, const char* name)
{
  if (!cfits)
    return;

  contourLoadAuxSet(str, name,
		    parent_->getWCSSystem(), parent_->getWCSSkyFrame());
}

void Context::contourLoadAux(istream& str, const char* name,
			     const char* color, int width, int dash,
			     int* dlist)
{
  if (!cfits)
    return;

  contourLoadAuxSet(str, name,
		    parent_->getWCSSystem(), parent_->getWCSSkyFrame(),
		    color, width, dash, dlist);
}

// backward compatibility
void Context::contourLoadAux(istream& str, const char* name,
			     Coord::CoordSystem sys, Coord::SkyFrame sky,
			     const char* color, int width, int dash)
{
  contourLoadAuxSet(str, name, sys, sky, color, width, dash, NULL);
}

void Context::contourPS(PSColorSpace cs)
{
  if (!cfits)
    return;
  
  // render back to front
  // aux contours
  if (auxsets_.tail())
    do
      auxsets_.current()->ps(cs);
    while (auxsets_.previous());

  if (hasContour_) {
    List<ContourLevel>& cc = fvcontour_.lcontourlevel();
    if (cc.head())
      do
	cc.current()->ps(cs);
      while (cc.next());
  }
}

void Context::contourX11(Pixmap pm, Coord::InternalSystem sys, const BBox& bbox)
{
  if (!cfits)
    return;
  
  // render back to front
  // aux contours
  if (auxsets_.tail())
    do
      auxsets_.current()->render(pm, sys, bbox);
    while (auxsets_.previous());

  if (hasContour_) {
    List<ContourLevel>& cc = fvcontour_.lcontourlevel();
    if (cc.head())
      do
	cc.current()->render(pm, sys, bbox);
      while (cc.next());
  }
}

#ifdef __WIN32
void Context::contourWin32()
{
  if (!cfits)
    return;
  
  // render back to front
  // aux contours
  if (auxsets_.tail())
    do
      auxsets_.current()->win32();
    while (auxsets_.previous());

  if (hasContour_) {
    List<ContourLevel>& cc = fvcontour_.lcontourlevel();
    if (cc.head())
      do
	cc.current()->win32();
      while (cc.next());
  }
}
#endif

int Context::fitsCount()
{
  int cnt =1;
  for (int ii=2; ii<FTY_MAXAXES; ii++)
    if (naxis_[ii])
      cnt *= naxis_[ii];
  return mosaicCount_ * cnt;
}

void Context::deleteFits(FitsImage* img)
{
  FitsImage* ptr = img;
  while (ptr) {
    FitsImage* sptr = ptr->nextSlice();
    while (sptr) {
      FitsImage* stmp = sptr->nextSlice();
      delete sptr;
      sptr = stmp;
    }

    FitsImage* tmp = ptr->nextMosaic();
    delete ptr;
    ptr = tmp;
  }
}

Vector Context::getClip()
{
  return Vector(frScale.low(), frScale.high());
}

Vector Context::getClip(FrScale::ClipMode cm, FrScale::ClipScope sc, float ac)
{
  if (DebugPerf)
    cerr << "Context::getClip()" << endl;

  // we already have the scale?
  if (frScale.clipMode() == cm && 
      frScale.clipScope() == sc && 
      frScale.autoCutPer() == ac)
    return Vector(frScale.low(),frScale.high());

  FrScale cl = frScale;
  cl.setClipMode(cm);
  cl.setClipScope(sc);
  cl.setAutoCutPer(ac);
  updateClip(&cl);

  // now reset
  updateClip(&frScale);

  return Vector(cl.low(),cl.high());
}

FitsZBound* Context::getDataParams(FrScale::SecMode which)
{
  // params in DATA coords 0-n
  switch (which) {
  case FrScale::IMGSEC:
  case FrScale::DATASEC:
    return &iparams;
  case FrScale::CROPSEC:
    return &cparams;
  }
}

Vector Context::getMinMax()
{
  return Vector(frScale.min(), frScale.max());
}

int Context::load(Base::MemType which, const char* fn, 
		  FitsImage* img)
{
  if (!img || !img->isValid()) {
    if (img)
      delete img;
    
    unload();
    return 0;
  }

  bfits_ = img;
  loadInit(1, Base::NOMOSAIC,Coord::WCS);
  for (int ii=2; ii<FTY_MAXAXES; ii++) {
    int nn = img->naxis(ii);
    baxis_[ii] = nn ? nn : 1;
  }

  // params in DATA coords 0-n
  // do it here because of fits section
  iparams.set(0,baxis_[2]);
  cparams.set(0,baxis_[2]);

  if (img->isHist())
    which = Base::HIST;
  else if (img->isPost())
    which = Base::POST;

  if (img->nhdu() > 1)
    shareWCS_ =1;

  FitsImage* ptr = img;
  for (int ii=1; ii<img->nhdu(); ii++) {
    FitsImage* next = NULL;
    switch (which) {
    case Base::ALLOC:
      next = new FitsImageFitsNextAlloc(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::ALLOCGZ:
      next = new FitsImageFitsNextAllocGZ(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::CHANNEL:
      next = new FitsImageFitsNextChannel(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::MMAP:
      next = new FitsImageFitsNextMMap(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::SMMAP:
      next = new FitsImageFitsNextSMMap(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::MMAPINCR:
      next = new FitsImageFitsNextMMapIncr(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::SHARE:
      next = new FitsImageFitsNextShare(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::SSHARE:
      next = new FitsImageFitsNextSShare(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::SOCKET:
      next = new FitsImageFitsNextSocket(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::SOCKETGZ:
      next = new FitsImageFitsNextSocketGZ(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::VAR:
      next = new FitsImageFitsNextVar(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::ASDF:
      next = new FitsImageAsdfNext(this, parent_->interp, fn, ptr, ii+1);
      break;
    case Base::XISF:
      next = new FitsImageXisfNext(this, parent_->interp, fn, ptr->fitsFile(), ii+1);
      break;
    case Base::POST:
      next = new FitsImageFitsNextPost(this, parent_->interp, img, ptr->baseFile(), ii+1);
      break;
    case Base::PHOTO:
      next = new FitsImagePhotoCubeNext(this, parent_->interp, fn, ptr->baseFile(), ii+1);
      break;
    default:
      // na
      break;
    }

    if (next && next->isValid()) {
      ptr->setNextSlice(next);
      ptr = next;
    }
    else {
      delete next;
      break;
    }
  }

  // finish up
  img->close();
  loadFinish();

  return 1;
}

int Context::loadExtCube(Base::MemType which, const char* fn, FitsImage* img)
{
  if (!img || !img->isValid()) {
    if (img)
      delete img;
    
    unload();
    return 0;
  }

  bfits_ = img;
  loadInit(1, Base::NOMOSAIC,Coord::WCS);

  // get the rest
  FitsImage* ptr = img;
  FitsImage* mptr = ptr;
  FitsImage* tmp =NULL;
  while (1) {
    FitsImage* next = NULL;
    switch (which) {
    case Base::ALLOC:
      next = new FitsImageMosaicNextAlloc(this, parent_->interp, fn, ptr->fitsFile(), FitsFile::NOFLUSH ,1);
      break;
    case Base::ALLOCGZ:
      next = new FitsImageMosaicNextAllocGZ(this, parent_->interp,fn,ptr->fitsFile(), FitsFile::NOFLUSH ,1);
      break;
    case Base::CHANNEL:
      next = new FitsImageMosaicNextChannel(this, parent_->interp,fn,ptr->fitsFile(), FitsFile::NOFLUSH, 1);
      break;
    case Base::MMAP:
      next = new FitsImageMosaicNextMMap(this, parent_->interp, fn, ptr->fitsFile(), 1);
      break;
    case Base::MMAPINCR:
      next = new FitsImageMosaicNextMMapIncr(this, parent_->interp, fn, ptr->fitsFile(), 1);
      break;
    case Base::SHARE:
      next = new FitsImageMosaicNextShare(this, parent_->interp, fn, ptr->fitsFile(), 1);
      break;
    case Base::SOCKET:
      next = new FitsImageMosaicNextSocket(this, parent_->interp, fn,ptr->fitsFile(), FitsFile::FLUSH,1 );
      break;
    case Base::SOCKETGZ:
      next =new FitsImageMosaicNextSocketGZ(this, parent_->interp,fn,ptr->fitsFile(), FitsFile::FLUSH,1 );
      break;
    case Base::VAR:
      next = new FitsImageMosaicNextVar(this, parent_->interp, fn, ptr->fitsFile(), 1);
      break;
    default:
      // na
      break;
    }

    // if previous was a unknown table, delete now, we're done with it
    if (tmp) {
      delete tmp;
      tmp =NULL;
    }

    // first check if fits_ is a known extension, aka we loaded something
    if (next && (next->isImage() || next->isTable())) {
      // now check to see if it resolved into an image, no event tables
      // since any table can be a valid event table
      if (next->isValid() && !next->isHist()) {
	mptr->setNextSlice(next);
	ptr = next;
	mptr = ptr;
	baxis_[2]++;
      }
      else {
	// must be a unknown table, just ignore, and delete next time thru
	ptr = next;
	tmp = next;
      }
    }
    else {
      delete next;
      break;
    }
  }

  // finish up
  img->close();

  // params in DATA coords 0-n
  // must wait untill all loaded
  iparams.set(0,baxis_[2]);
  cparams.set(0,baxis_[2]);

  loadFinish();
  return 1;
}

void Context::loadInit(int cnt, Base::MosaicType type, Coord::CoordSystem sys)
{
  shareWCS_ =0;

  mosaicCount_ = cnt;
  mosaicType = type;
  mosaicSystem = sys;
  for (int ii=0; ii<FTY_MAXAXES; ii++) {
    baxis_[ii] =1;
    slice_[ii] =1;
  }
  naxis_ = baxis_;

  // params in DATA coords 0-n
  iparams.set(0,1);
  cparams.set(0,1);
}

int Context::loadMosaic(Base::MemType which, const char* fn, 
			FitsImage* img, Base::MosaicType type,
			Coord::CoordSystem sys)
{
  if (!img || !img->isValid()) {
    if (img)
      delete img;
    return 0;
  }

  if (bfits_) {
    FitsImage* ptr = bfits_;
    while (ptr && ptr->nextMosaic())
      ptr = ptr->nextMosaic();
    ptr->setNextMosaic(img);
    mosaicCount_++;
  }
  else {
    bfits_ = img;
    loadInit(1, type,sys);
    for (int ii=2; ii<FTY_MAXAXES; ii++) {
      int nn = img->naxis(ii);
      baxis_[ii] = nn ? nn : 1;
    }

    // params in DATA coords 0-n
    // do it here because of fits section
    iparams.set(0,baxis_[2]);
    cparams.set(0,baxis_[2]);
  }

  if (img->isPost())
    which = Base::POST;

  // get the rest of slices
  if (img->nhdu() > 1)
    shareWCS_ =1;

  FitsImage* sptr = img;
  for (int ii=1; ii<img->nhdu(); ii++) {
    FitsImage* next = NULL;
    switch (which) {
    case Base::ALLOC:
      next = new FitsImageFitsNextAlloc(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::ALLOCGZ:
      next = new FitsImageFitsNextAllocGZ(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::CHANNEL:
      next = new FitsImageFitsNextChannel(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::MMAP:
      next = new FitsImageFitsNextMMap(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SMMAP:
      next = new FitsImageFitsNextSMMap(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::MMAPINCR:
      next = new FitsImageFitsNextMMapIncr(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SHARE:
      next = new FitsImageFitsNextShare(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SSHARE:
      next = new FitsImageFitsNextSShare(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SOCKET:
      next = new FitsImageFitsNextSocket(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SOCKETGZ:
      next = new FitsImageFitsNextSocketGZ(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::VAR:
      next = new FitsImageFitsNextVar(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::POST:
      next = new FitsImageFitsNextPost(this, parent_->interp, img, sptr->baseFile(), ii+1);
      break;
    case Base::PHOTO:
      next = new FitsImagePhotoCubeNext(this, parent_->interp, fn, sptr->baseFile(), ii+1);
      break;
    case Base::ASDF:
      next = new FitsImageAsdfNext(this, parent_->interp, fn, sptr, ii+1);
      break;
    case Base::XISF:
      next = new FitsImageXisfNext(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    default:
      // na
      break;
    }

    if (next && next->isValid()) {
      sptr->setNextSlice(next);
      sptr = next;
    }
    else {
      delete next;
      break;
    }
  }

  // finish up
  img->close();

  // every tile must have as many slices as the first: the slice chains are
  // linked tile to tile below, and the frame's depth is the first tile's.
  // A tile with a different depth is refused; the tiles already loaded stay.
  if (img != bfits_) {
    int n0=0, n1=0;
    for (FitsImage* ss=bfits_; ss; ss=ss->nextSlice())
      n0++;
    for (FitsImage* ss=img; ss; ss=ss->nextSlice())
      n1++;
    if (n0 != n1) {
      FitsImage* ptr = bfits_;
      while (ptr->nextMosaic() && ptr->nextMosaic() != img)
	ptr = ptr->nextMosaic();
      ptr->setNextMosaic(NULL);
      mosaicCount_--;
      deleteFits(img);
      internalError("Mosaic tile has a different number of slices than the first tile");
      return 0;
    }
  }

  loadFinishMosaic(fits);
  if (!loadFinish()) {
    unload();
    return 0;
  }

  return 1;
}

int Context::loadMosaicImage(Base::MemType which, const char* fn,
			     FitsImage* img, Base::MosaicType type,
			     Coord::CoordSystem sys)
{
  if (!img || !img->isValid()) {
    if (img)
      delete img;

      unload();
      return 0;
  }

  bfits_ = img;
  loadInit(1, type,sys);
  for (int ii=2; ii<FTY_MAXAXES; ii++) {
    int nn = img->naxis(ii);
    baxis_[ii] = nn ? nn : 1;
  }

  // params in DATA coords 0-n
  // do it here because of fits section
  iparams.set(0,baxis_[2]);
  cparams.set(0,baxis_[2]);

  Base::MemType sav = which;

  // get the rest of slices
  FitsImage* sptr = img;
  if (img->isPost())
    which = Base::POST;

  if (img->nhdu() > 1)
    shareWCS_ =1;

  for (int ii=1; ii<img->nhdu(); ii++) {
    FitsImage* next = NULL;
    switch (which) {
    case Base::ALLOC:
      next = new FitsImageFitsNextAlloc(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::ALLOCGZ:
      next = new FitsImageFitsNextAllocGZ(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::CHANNEL:
      next = new FitsImageFitsNextChannel(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::MMAP:
      next = new FitsImageFitsNextMMap(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SMMAP:
      next = new FitsImageFitsNextSMMap(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::MMAPINCR:
      next = new FitsImageFitsNextMMapIncr(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SHARE:
      next = new FitsImageFitsNextShare(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SSHARE:
      next = new FitsImageFitsNextSShare(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SOCKET:
      next = new FitsImageFitsNextSocket(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::SOCKETGZ:
      next = new FitsImageFitsNextSocketGZ(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::VAR:
      next = new FitsImageFitsNextVar(this, parent_->interp, fn, sptr->fitsFile(), ii+1);
      break;
    case Base::POST:
      next = new FitsImageFitsNextPost(this, parent_->interp, img, sptr->baseFile(), ii+1);
      break;
    default:
      // na
      break;
    }

    if (next && next->isValid()) {
      sptr->setNextSlice(next);
      sptr = next;
    }
    else {
      delete next;
      break;
    }
  }

  // get the rest of mosaic
  FitsImage* ptr = img;
  FitsImage* tmp =NULL;
  while (1) {
    // restore which
    which = sav;

    FitsImage* next = NULL;
    switch (which) {
    case Base::ALLOC:
      next = new FitsImageMosaicNextAlloc(this, parent_->interp, fn, ptr->fitsFile(), FitsFile::NOFLUSH, 1);
      break;
    case Base::ALLOCGZ:
      next = new FitsImageMosaicNextAllocGZ(this, parent_->interp,fn,ptr->fitsFile(), FitsFile::NOFLUSH, 1);
      break;
    case Base::CHANNEL:
      next = new FitsImageMosaicNextChannel(this, parent_->interp,fn,ptr->fitsFile(), FitsFile::NOFLUSH, 1);
      break;
    case Base::MMAP:
      next = new FitsImageMosaicNextMMap(this, parent_->interp, fn, ptr->fitsFile(), 1);
      break;
    case Base::MMAPINCR:
      next = new FitsImageMosaicNextMMapIncr(this, parent_->interp, fn, ptr->fitsFile(), 1);
      break;
    case Base::SHARE:
      next = new FitsImageMosaicNextShare(this, parent_->interp, fn, ptr->fitsFile(), 1);
      break;
    case Base::SOCKET:
      next = new FitsImageMosaicNextSocket(this, parent_->interp, fn,ptr->fitsFile(), FitsFile::FLUSH, 1);
      break;
    case Base::SOCKETGZ:
      next = new FitsImageMosaicNextSocketGZ(this, parent_->interp,fn,ptr->fitsFile(), FitsFile::FLUSH, 1);
      break;
    case Base::VAR:
      next = new FitsImageMosaicNextVar(this, parent_->interp, fn, ptr->fitsFile(), 1);
      break;
    default:
      // na
      break;
    }

    // if previous was a unknown table, delete now, we're done with it
    if (tmp) {
      delete tmp;
      tmp =NULL;
    }

    // first check if fits_ is a known extension, aka we loaded something
    if (!next || (!next->isImage() && !next->isTable())) {
      // ok, we're done
      delete next;
      break;
    }

    // now check to see if it resolved into an image, no event tables
    // since any table can be a valid event table
    if (!next->isValid() || next->isHist()) {
      // must be a unknown table, just ignore, and delete next time thru
	ptr = next;
	tmp = next;
      }
    else {
      ptr->setNextMosaic(next);
      ptr = next;

      mosaicCount_++;

      if (img->isPost())
	which = Base::POST;

      // get rest of slices
      for (int ii=1; ii<img->nhdu(); ii++) {
	FitsImage* snext = NULL;
	switch (which) {
	case Base::ALLOC:
	  snext = new FitsImageFitsNextAlloc(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::ALLOCGZ:
	  snext = new FitsImageFitsNextAllocGZ(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::CHANNEL:
	  snext = new FitsImageFitsNextChannel(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::MMAP:
	  snext = new FitsImageFitsNextMMap(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::SMMAP:
	  snext = new FitsImageFitsNextSMMap(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::MMAPINCR:
	  snext = new FitsImageFitsNextMMapIncr(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::SHARE:
	  snext = new FitsImageFitsNextShare(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::SSHARE:
	  snext = new FitsImageFitsNextSShare(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::SOCKET:
	  snext = new FitsImageFitsNextSocket(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::SOCKETGZ:
	  snext = new FitsImageFitsNextSocketGZ(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::VAR:
	  snext = new FitsImageFitsNextVar(this, parent_->interp, fn, next->fitsFile(),ii+1);
	  break;
	case Base::POST:
	  snext = new FitsImageFitsNextPost(this, parent_->interp, ptr, next->baseFile(),ii+1);
	  break;
	default:
	  // na
	  break;
	}

	if (snext && snext->isValid()) {
	  next->setNextSlice(snext);
	  next = snext;
	}
	else {
	  delete snext;
	  break;
	}
      }
    }
  }
  
  // finish up
  img->close();

  loadFinishMosaic(fits);
  if (!loadFinish()) {
    unload();
    return 0;
  }

  return 1;
}

int Context::loadMosaicWFPC2(Base::MemType which, const char* fn,
			     FitsImage* img)
{
  if (!img || !img->isValid()) {
    if (img)
      delete img;

    unload();
    return 0;
  }

  // Its legal, save it
  bfits_ = img;
  loadInit(1, Base::WCSMOSAIC, Coord::WCS);

  // remember in case of compress
  Base::MemType sav = which;

  if (img->isPost())
    which = Base::POST;

  // get the rest
  {
    FitsImage* ptr = img;
    for (int i=1; i<4; i++) {
      FitsImage* next = NULL;
      switch (which) {
      case Base::ALLOC:
	next = new FitsImageFitsNextAlloc(this, parent_->interp, fn, ptr->fitsFile(), 1);
	break;
      case Base::ALLOCGZ:
	next = new FitsImageFitsNextAllocGZ(this, parent_->interp, fn, ptr->fitsFile(), 1);
	break;
      case Base::CHANNEL:
	next = new FitsImageFitsNextChannel(this, parent_->interp, fn, ptr->fitsFile(), 1);
	break;
      case Base::MMAP:
	next = new FitsImageFitsNextMMap(this, parent_->interp, fn, ptr->fitsFile(), 1);
	break;
      case Base::MMAPINCR:
	next = new FitsImageFitsNextMMapIncr(this, parent_->interp, fn, ptr->fitsFile(), 1);
	break;
      case Base::SHARE:
	next = new FitsImageFitsNextShare(this, parent_->interp, fn, ptr->fitsFile(), 1);
	break;
      case Base::SOCKET:
	next = new FitsImageFitsNextSocket(this, parent_->interp, fn, ptr->fitsFile(), 1);
	break;
      case Base::SOCKETGZ:
	next = new FitsImageFitsNextSocketGZ(this, parent_->interp, fn, ptr->fitsFile(), 1);
	break;
      case Base::VAR:
	next = new FitsImageFitsNextVar(this, parent_->interp, fn, ptr->fitsFile(), 1);
	break;
      case Base::POST:
	next = new FitsImageFitsNextPost(this, parent_->interp, img, ptr->baseFile(), 1);
	break;
      default:
	// na
	break;
      }

      if (next && next->isValid()) {
	ptr->setNextMosaic(next);
	ptr = next;
	mosaicCount_++;
      }
      else {
	delete next;
	break;
      }
    }
  }

  // restore which
  which = sav;

  // ok, do we have 4 images?
  if (mosaicCount_ != 4) {
    unload();
    return 0;
  }

  // now, find WCS table
  FitsFile* table =NULL;
  switch (which) {
  case Base::ALLOC:
    table = new FitsMosaicNextAlloc(img->fitsFile(), FitsFile::NOFLUSH);
    break;
  case Base::ALLOCGZ:
    table = new FitsMosaicNextAllocGZ(img->fitsFile(), FitsFile::NOFLUSH);
    break;
  case Base::CHANNEL:
    table = new FitsMosaicNextChannel(img->fitsFile(), FitsFile::NOFLUSH);
    break;
  case Base::MMAP:
    table = new FitsMosaicNextMMap(img->fitsFile());
    break;
  case Base::MMAPINCR:
    table = new FitsMosaicNextMMapIncr(img->fitsFile());
    break;
  case Base::SHARE:
    table = new FitsMosaicNextShare(img->fitsFile());
    break;
  case Base::SOCKET:
    table = new FitsMosaicNextSocket(img->fitsFile(), FitsFile::FLUSH);
    break;
  case Base::SOCKETGZ:
    table = new FitsMosaicNextSocketGZ(img->fitsFile(), FitsFile::FLUSH);
    break;
  case Base::VAR:
    table = new FitsMosaicNextVar(img->fitsFile());
    break;
  default:
    // na
    break;
  }

  if (!table || !table->isValid() || !table->isAsciiTable()) {
    if (table)
      delete table;

    unload();
    return 0;
  }

  // read WCS from table
  {
    FitsHead* th = table->head();
    if (th->naxes() != 2) {
      if (table)
	delete table;

      unload();
      return 0;
    }

    FitsAsciiTableHDU* thdu = (FitsAsciiTableHDU*)th->hdu();

    FitsColumn* crval1 = thdu->find("CRVAL1");
    FitsColumn* crval2 = thdu->find("CRVAL2");
    FitsColumn* crpix1 = thdu->find("CRPIX1");
    FitsColumn* crpix2 = thdu->find("CRPIX2");

    FitsColumn* cd1_1 = thdu->find("CD1_1");
    FitsColumn* cd1_2 = thdu->find("CD1_2");
    FitsColumn* cd2_1 = thdu->find("CD2_1");
    FitsColumn* cd2_2 = thdu->find("CD2_2");

    FitsColumn* ctype1 = thdu->find("CTYPE1");
    FitsColumn* ctype2 = thdu->find("CTYPE2");

    char* tptr = (char*)table->data();
    int rows = thdu->rows();
    int rowlen = thdu->width();

    if (rows != 4) {
      unload();
      return 0;
    }

    FitsImage* ptr = bfits_;

    // reset count for processKeyWords()
    mosaicCount_ =0;

    for (int ii=0; ii<rows; ii++, tptr+=rowlen) {
      istringstream istr(ios::in|ios::out);
      ostream ostr(istr.rdbuf());
      ostr << "CRVAL1 = " << crval1->str(tptr) << endl
	   << "CRVAL2 = " << crval2->str(tptr) << endl
	   << "CRPIX1 = " << crpix1->str(tptr) << endl
	   << "CRPIX2 = " << crpix2->str(tptr) << endl
	   << "CD1_1  = " <<  cd1_1->str(tptr) << endl
	   << "CD1_2  = " <<  cd1_2->str(tptr) << endl
	   << "CD2_1  = " <<  cd2_1->str(tptr) << endl
	   << "CD2_2  = " <<  cd2_2->str(tptr) << endl
	   << "CTYPE1 = " << '\'' << ctype1->str(tptr) << '\'' << endl
	   << "CTYPE2 = " << '\'' << ctype2->str(tptr) << '\'' << endl
	   << ends;

      // fix fitsimage params
      ptr->wfpc2WCS(bfits_->head(), istr);

      Matrix mm = parent_->calcAlignWCS(bfits_, ptr, Coord::WCS,
					Coord::WCS, Coord::ICRS);
      ptr->setwcsToRef(mm);

      ptr = ptr->nextMosaic();
      mosaicCount_++;
    }
  }

  if (table)
    delete table;

  // finish up
  img->close();

  loadFinish();
  return 1;
}

int Context::loadFinish()
{
  if (DebugPerf)
    cerr << "Context::loadFinish()" << endl;

  // just in case of 3d
  parent_->cancelDetach();

  if (manageAxes_) {
    delete [] naxis_;
    deleteFits(fits);
    manageAxes_ =0;
  }
  fits = bfits_;
  naxis_ = baxis_;

  if (axesOrder_ != 123)
    reorderAxes();
  else {
    iparams.set(0,baxis_[2]);
    cparams.set(0,baxis_[2]);
  }
  
  for (int ii=0; ii<FTY_MAXAXES; ii++)
    slice_[ii] =1;
  cfits = fits;

  if (!block())
    return 0;

  FitsImage* ptr = fits;
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      sptr->processKeywordsFitsSection();
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }

  analysis();

  return 1;
}

void Context::loadFinishMosaic(FitsImage* ptr)
{
  while (ptr && ptr->nextMosaic()) {
    int jj=0;
    FitsImage* sptr = ptr;
    while (sptr) {
      if (sptr->nextMosaic() == NULL) {
	// ok, let's figure out next inline
	FitsImage* mptr = ptr->nextMosaic();
	for (int nn=0; nn<jj && mptr; nn++)
	  mptr = mptr->nextSlice();
	sptr->setNextMosaic(mptr);
      }
      jj++;
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }
}

int Context::loadSlice(Base::MemType which, const char* fn,
		       FitsImage* img)
{
  if (!img || !img->isValid()) {
    if (img)
      delete img;
    return 0;
  }

  if (bfits_) {
    FitsImage* ptr = bfits_;
    while (ptr && ptr->nextSlice())
      ptr = ptr->nextSlice();
    ptr->setNextSlice(img);
    baxis_[2]++;
  }
  else {
    bfits_ = img;
    loadInit(1, Base::NOMOSAIC,Coord::WCS);
  }

  // finish up
  img->close();

  // params in DATA coords 0-n
  // must wait untill all loaded
  iparams.set(0,baxis_[2]);
  cparams.set(0,baxis_[2]);

  loadFinish();
  return 1;
}

int Context::naxes()
{
  for (int ii=FTY_MAXAXES-1; ii>=2; ii--) {
    if (naxis_[ii]>1)
      return ii+1;
  }
  return 2;
}

int Context::nhdu()
{
  int dd =1;
  for (int ii=2; ii<FTY_MAXAXES; ii++)
    if (naxis_[ii]>1)
      dd *= naxis_[ii];
  return dd;
}

// ref pixels: how closely a WCS mosaic tile must be placed before it
// needs no warp, and how closely the warp must then place it. Measured
// meshes land at 0.05-0.07 px (TODO_support_asdf_mosaics.md 2.5/2.6) and
// cost no measurable render time, so this is fixed rather than a
// preference. 0 would turn warps (and the TAN reference) off.
double Context::mosaicWarpTol()
{
  return .1;
}
#define MOSAIC_WARP_TOL mosaicWarpTol()

// Records how sptr was placed, from TileWarp::build's status.
void Context::setPlacement(FitsImage* sptr, TileWarp* ww, int st)
{
  if (ww)
    sptr->setPlacement(ww->approximate() ? FitsImage::APPROX :
		       FitsImage::WARPED, ww->error());
  else if (st == TileWarp::WARP_NONE)
    sptr->setPlacement(FitsImage::AFFINE);
  else
    sptr->setPlacement(FitsImage::FALLBACK);
}

// D-2a: which reference a WCS mosaic is placed on. If the reference tile
// (fits) is itself distorted beyond tol against an undistorted TAN grid
// tangent at its centre, every tile, fits included, is placed on that TAN
// grid; then no tile goes through fits's distortion polynomial outside
// fits's own footprint. Otherwise fits's own pixels stay the reference, as
// before D-2a, so undistorted mosaics come out exactly as they always
// have. Sets fits's placement (and its cache) either way, and returns 1 for
// TAN, 0 for fits's pixels. *tan gets the TAN grid when it was built.
int Context::mosaicUseTan(double tol, void** tan)
{
  if (tol <= 0)
    return 0;

  // decided, and fits placed, on an earlier walk
  if (fits->warpCached(fits->wcsKey(), mosaicSystem, tol))
    return fits->warp() ? 1 : 0;

  Matrix aff;
  TileWarp* ww = NULL;
  *tan = parent_->mosaicTanRef(fits, mosaicSystem, Coord::ICRS);
  if (*tan && parent_->calcAlignWarpTan(*tan, fits, mosaicSystem, Coord::ICRS,
					tol, &aff, &ww) && ww) {
    fits->setwcsToRef(aff);
    fits->setWarp(ww);
    fits->setWarpCached(fits->wcsKey(), mosaicSystem, tol);
    fits->setPlacement(ww->approximate() ? FitsImage::APPROX :
		       FitsImage::WARPED, ww->error());
    return 1;
  }

  fits->setwcsToRef(Matrix());
  fits->setWarp(NULL);
  fits->setWarpCached(fits->wcsKey(), mosaicSystem, tol);
  fits->setPlacement(FitsImage::REFERENCE);
  return 0;
}

int Context::processMosaicKeywords(FitsImage* ptr)
{
  void* tan = NULL;
  int rr = processMosaicKeywordsWalk(ptr, &tan);
  parent_->mosaicTanFree(tan);
  return rr;
}

int Context::processMosaicKeywordsWalk(FitsImage* ptr, void** tan)
{
  int useTan = -1; // undecided
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      switch (mosaicType) {
      case Base::IRAF:
	if (!sptr->processKeywordsIRAF(fits))
	  return 0;
	break;
      case Base::WCSMOSAIC:
	{
	  // A tile with no WCS yet is left pending - placed unaligned, at
	  // the reference tile's origin - rather than failing the load.
	  // ASDF and AVM attach their WCS from Tcl only after the C++ load
	  // has returned, and a failure here would unload every tile, not
	  // just this one. The `wcs replace/append/reset' commands re-run
	  // this walk, which aligns the tile once its WCS is there. The
	  // reference tile (fits) is checked too: until it has a WCS,
	  // nothing can be aligned to it. See mosaicPending().
	  if (!fits->hasWCS(mosaicSystem) || !sptr->hasWCS(mosaicSystem)) {
	    sptr->setwcsToRef(Matrix());
	    sptr->setWarp(NULL);
	    sptr->clearWarpCached();
	    sptr->setPlacement(FitsImage::PENDING);
	    break;
	  }

	  // Placing a distorted tile costs a few hundred thousand WCS
	  // evaluations; reuse the last result when neither this tile's
	  // WCS nor the reference tile's has been rebuilt since.
	  double tol = MOSAIC_WARP_TOL;
	  if (useTan < 0)
	    useTan = mosaicUseTan(tol, tan);
	  if (sptr->warpCached(fits->wcsKey(), mosaicSystem, tol))
	    break;

	  // D-2a: placed on the TAN grid, like fits
	  if (useTan) {
	    if (!*tan)
	      *tan = parent_->mosaicTanRef(fits, mosaicSystem,
						 Coord::ICRS);
	    Matrix aff;
	    TileWarp* ww = NULL;
	    int st;
	    if (parent_->calcAlignWarpTan(*tan, sptr, mosaicSystem,
					  Coord::ICRS, tol, &aff, &ww, &st)) {
	      sptr->setwcsToRef(aff);
	      sptr->setWarp(ww);
	      sptr->setWarpCached(fits->wcsKey(), mosaicSystem, tol);
	      setPlacement(sptr, ww, st);
	      break;
	    }

	    // can't reach the TAN grid: approximate, through fits's pixels
	    // and fits's own affine onto the grid
	    Matrix mm = parent_->calcAlignWCS(fits, sptr, mosaicSystem,
					     mosaicSystem, Coord::ICRS);
	    sptr->setwcsToRef(mm * fits->wcsToRef());
	    sptr->setWarp(NULL);
	    sptr->setWarpCached(fits->wcsKey(), mosaicSystem, tol);
	    sptr->setPlacement(FitsImage::FALLBACK);
	    break;
	  }

	  if (sptr == fits) {
	    // fits's own pixels are the reference
	    sptr->setwcsToRef(Matrix());
	    sptr->setWarp(NULL);
	    sptr->setWarpCached(fits->wcsKey(), mosaicSystem, tol);
	    sptr->setPlacement(FitsImage::REFERENCE);
	    break;
	  }

	  Matrix mm = parent_->calcAlignWCS(fits, sptr, mosaicSystem, 
					   mosaicSystem, Coord::ICRS);

	  // A tile with real distortion gets an exact mesh as well (D-2).
	  // Either way, when the map could be sampled, the affine is the
	  // footprint fit that was measured against tol - not calcAlignWCS's
	  // centre-based one, which nothing checked.
	  int st = TileWarp::WARP_FAILED;
	  Matrix aff;
	  aff.identity();
	  int haveAff = 0;
	  TileWarp* ww = NULL;
	  if (tol > 0) {
	    Matrix fa;
	    fa.identity();
	    ww = parent_->calcAlignWarp(fits, sptr, mosaicSystem, mosaicSystem,
					Coord::ICRS, tol, &st, &fa);
	    if (ww || st == TileWarp::WARP_NONE) {
	      aff = fa;
	      haveAff = 1;
	    }
	  }
	  sptr->setwcsToRef(haveAff ? aff : mm);
	  sptr->setWarp(ww);
	  sptr->setWarpCached(fits->wcsKey(), mosaicSystem, tol);
	  setPlacement(sptr, ww, tol > 0 ? st : TileWarp::WARP_FAILED);
	}
	break;
      default:
	// na
	break;
      }
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }

  return 1;
}

// Number of tiles of a WCS mosaic that processMosaicKeywords() left
// pending (unaligned) because the tile, or the reference tile, has no WCS
// in mosaicSystem. 0 for any other kind of frame.
int Context::mosaicPending()
{
  if (mosaicType != Base::WCSMOSAIC || !fits)
    return 0;

  int cnt =0;
  int refok = fits->hasWCS(mosaicSystem);
  for (FitsImage* ptr=fits; ptr; ptr=ptr->nextMosaic())
    if (!refok || !ptr->hasWCS(mosaicSystem))
      cnt++;

  return cnt;
}

void* reorder132(void* tt)
{
  t_reorder_arg* targ = (t_reorder_arg*)tt;
  char* dest = targ->dest;
  char** sjv = targ->sjv;
  int ww = targ->ww;
  //  int hh = targ->hh;
  int dd = targ->dd;
  int bz = targ->bz;
  int jj = targ->mm;

  for (int kk=0; kk<dd; kk++) {
    memcpy(dest, sjv[kk]+(jj*ww)*bz, ww*bz);
    dest += ww*bz;
    /*
      for (int ii=0; ii<ww; ii++) {
      memcpy(dest, sjv[kk]+(jj*ww+ii)*bz, bz);
      dest += bz;
      }
    */
  }
  return NULL;
}

void* reorder213(void* tt)
{
  t_reorder_arg* targ = (t_reorder_arg*)tt;
  char* dest = targ->dest;
  char** sjv = targ->sjv;
  int ww = targ->ww;
  int hh = targ->hh;
  //  int dd = targ->dd;
  int bz = targ->bz;
  int kk = targ->mm;

  for (int ii=0; ii<ww; ii++) {
    for (int jj=0; jj<hh; jj++) {
      memcpy(dest, sjv[kk]+(jj*ww+ii)*bz, bz);
      dest += bz;
    }
  }
  return NULL;
}

void* reorder231(void* tt)
{
  t_reorder_arg* targ = (t_reorder_arg*)tt;
  char* dest = targ->dest;
  char** sjv = targ->sjv;
  int ww = targ->ww;
  int hh = targ->hh;
  int dd = targ->dd;
  int bz = targ->bz;
  int ii = targ->mm;

  for (int kk=0; kk<dd; kk++) {
    for (int jj=0; jj<hh; jj++) {
      memcpy(dest, sjv[kk]+(jj*ww+ii)*bz, bz);
      dest += bz;
    }
  }
  return NULL;
}

void* reorder312(void* tt)
{
  t_reorder_arg* targ = (t_reorder_arg*)tt;
  char* dest = targ->dest;
  char** sjv = targ->sjv;
  int ww = targ->ww;
  //  int hh = targ->hh;
  int dd = targ->dd;
  int bz = targ->bz;
  int jj = targ->mm;

  for (int ii=0; ii<ww; ii++) {
    for (int kk=0; kk<dd; kk++) {
      memcpy(dest, sjv[kk]+(jj*ww+ii)*bz, bz);
      dest += bz;
    }
  }
  return NULL;
}

void* reorder321(void* tt)
{
  t_reorder_arg* targ = (t_reorder_arg*)tt;
  char* dest = targ->dest;
  char** sjv = targ->sjv;
  int ww = targ->ww;
  int hh = targ->hh;
  int dd = targ->dd;
  int bz = targ->bz;
  int ii = targ->mm;

  for (int jj=0; jj<hh; jj++) {
    for (int kk=0; kk<dd; kk++) {
      memcpy(dest, sjv[kk]+(jj*ww+ii)*bz, bz);
      dest += bz;
    }
  }
  return NULL;
}

void Context::reorderThread(void* tt, char* data, void* proc(void*), int* cnt)
{
  t_reorder_arg* targ = (t_reorder_arg*)tt;
  
  for (int mm=0; mm<naxis_[2]; mm++) {
    targ[*cnt].dest = data + (size_t)naxis_[0]*naxis_[1]*mm*targ[*cnt].bz;
    targ[*cnt].mm = mm;
    if (pthread_create(&thread_[*cnt], NULL, proc, &targ[*cnt]))
      internalError("Unable to Create Thread");

    (*cnt)++;
    if (*cnt == parent_->nthreads_) {
      for (int pp=0; pp<*cnt; pp++) {
	if (pthread_join(thread_[pp], NULL))
	  internalError("Unable to Join Thread");
      }
      *cnt =0;
    }
  }
}

void Context::reorderAxis(char* data, char** sjv, int ww, int hh, int dd, 
			  size_t bz)
{
  if (thread_)
    delete [] thread_;
  thread_ = new pthread_t[parent_->nthreads_];
  t_reorder_arg* targ = new t_reorder_arg[parent_->nthreads_];

  for (int ii=0; ii<parent_->nthreads_; ii++) {
    targ[ii].sjv = sjv;
    targ[ii].ww = ww;
    targ[ii].hh = hh;
    targ[ii].dd = dd;
    targ[ii].bz = bz;
  }

  int cnt =0;
  switch (axesOrder_) {
  case 123:
    return;
  case 132:
    naxis_[0] =ww;
    naxis_[1] =dd;
    naxis_[2] =hh;
    reorderThread(targ, data, reorder132, &cnt);
    break;
  case 213:
    naxis_[0] =hh;
    naxis_[1] =ww;
    naxis_[2] =dd;
    reorderThread(targ, data, reorder213, &cnt);
    break;
  case 231:
    naxis_[0] =hh;
    naxis_[1] =dd;
    naxis_[2] =ww;
    reorderThread(targ, data, reorder231, &cnt);
    break;
  case 312:
    naxis_[0] =dd;
    naxis_[1] =ww;
    naxis_[2] =hh;
    reorderThread(targ, data, reorder312, &cnt);
    break;
  case 321:
    naxis_[0] =dd;
    naxis_[1] =hh;
    naxis_[2] =ww;
    reorderThread(targ, data, reorder321, &cnt);
    break;
  }

  for (int pp=0; pp<cnt; pp++)
    if (pthread_join(thread_[pp], NULL))
      internalError("Unable to Join Thread");

  delete [] targ;
  delete [] thread_;
  thread_ =NULL;
}

void Context::reorderAxes()
{
  if (DebugPerf)
    cerr << "Context::reorderAxes()" << endl;

  int bitpix = bfits_->baseFile()->head()->bitpix();
  int bz = abs(bitpix)/8;

  int ww = bfits_->baseFile()->head()->naxis(0);
  int hh = bfits_->baseFile()->head()->naxis(1);
  int dd = baxis_[2];
  size_t sz = (size_t)ww*hh*dd*bz;

  // Data
  char* data = new char[sz];
  if (!data)
    return;
  memset(data,0,sz);

  naxis_ = new int[FTY_MAXAXES];
  for (int ii=0; ii<FTY_MAXAXES; ii++)
    naxis_[ii] =1;

  // slice jump vector
  char* sjv[dd];
  FitsImage* sptr = bfits_;
  int ii=0;
  while (sptr) {
    sjv[ii++] = (char*)sptr->basedata();
    if (sptr)
      sptr = sptr->nextSlice();
  }

  reorderAxis(data, sjv, ww, hh, dd, bz);

  // Header
  FitsHead* hdr = new FitsHead(*(bfits_->baseFile()->head()));
  hdr->setInteger("NAXES", 3, "");
  hdr->setInteger("NAXIS1", naxis_[0], "");
  hdr->setInteger("NAXIS2", naxis_[1], "");
  if (hdr->find("NAXIS3"))
    hdr->setInteger("NAXIS3", naxis_[2], "");
  else {
    char* n2= hdr->find("NAXIS2");
    hdr->insertInteger("NAXIS3", naxis_[2], "", n2);
  }

  for (int ii=0; ii<MULTWCS; ii++) {
    char alt = (ii==0) ? ' ' : (char)('@'+ii);

    reorderWCSi(hdr, (char*)"CROTA  ", 5, alt); // real

    reorderWCSi(hdr, (char*)"CRVAL  ", 5, alt); // real
    reorderWCSi(hdr, (char*)"CRPIX  ", 5, alt); // real
    reorderWCSi(hdr, (char*)"CDELT  ", 5, alt); // real
    reorderWCSi(hdr, (char*)"CTYPE  ", 5, alt); // str
    reorderWCSi(hdr, (char*)"CUNIT  ", 5, alt); // str
    reorderWCSi(hdr, (char*)"CRDER  ", 5, alt); // real
    reorderWCSi(hdr, (char*)"CSYER  ", 5, alt); // real

    reorderWCSij(hdr, (char*)"CD _  ", 2, alt); // real
    reorderWCSij(hdr, (char*)"PC _  ", 2, alt); // real
    reorderWCSij(hdr, (char*)"PV _  ", 2, alt); // real

    reorderWCSi(hdr, (char*)"LTV  ", 3, alt); // real
    reorderWCSij(hdr, (char*)"LTM _  ", 3, alt); // real
    reorderWCSi(hdr, (char*)"ATV  ", 3, alt); // real
    reorderWCSij(hdr, (char*)"ATM _  ", 3, alt); // real
    reorderWCSi(hdr, (char*)"DTV  ", 3, alt); // real
    reorderWCSij(hdr, (char*)"DTM _  ", 3, alt); // real
  }

  // be sure to have CTYPE1/CTYPE2 or wcs will not process
  if (!hdr->find("CTYPE1") && hdr->find("CTYPE2")) {
    char* c2= hdr->find("CTYPE2");
    hdr->insertString("CTYPE1", "LINEAR", "", c2);
  }
  else if (!hdr->find("CTYPE2") && hdr->find("CTYPE1")) {
    char* c1= hdr->find("CTYPE1");
    hdr->insertString("CTYPE2", "LINEAR", "", c1);
  }

  // Load it
  fits = new FitsImageFitsOrder(this, parent_->interp, bfits_, hdr, data, sz, 1);
  FitsImage* ptr = fits;
  for (int ii=1; ii<naxis_[2]; ii++) {
    FitsImage* next = new FitsImageFitsNextOrder(this, parent_->interp, fits, ptr->fitsFile(), ii+1);

    if (next->isValid()) {
      ptr->setNextSlice(next);
      ptr = next;
    }
    else {
      delete next;
      break;
    }
  }

  // params in DATA coords 0-n
  iparams.set(0,naxis_[2]);
  cparams.set(0,naxis_[2]);

  manageAxes_ =1;
}

void Context::reorderWCSi(FitsHead* hdr, char* kk, int ii, char ww)
{
  char key[8];
  strcpy(key,kk);

  key[ii+1] = ww;

  key[ii] = '1';
  char* c1 = hdr->find(key);
  key[ii] = '2';
  char* c2 = hdr->find(key);
  key[ii] = '3';
  char* c3 = hdr->find(key);

  switch (axesOrder_) {
  case 123:
    return;
  case 132:
    {
      if (c1) {
	key[ii] = '1';
	FitsCard(c1).setKey(key);
      }
      if (c2) {
	key[ii] = '3';
	FitsCard(c2).setKey(key);
      }
      if (c3) {
	key[ii] = '2';
	FitsCard(c3).setKey(key);
      }
    }
    break;
  case 213:
    {
      if (c1) {
	key[ii] = '2';
	FitsCard(c1).setKey(key);
      }
      if (c2) {
	key[ii] = '1';
	FitsCard(c2).setKey(key);
      }
      if (c3) {
	key[ii] = '3';
	FitsCard(c3).setKey(key);
      }
    }
    break;
  case 231:
    {
      if (c1) {
	key[ii] = '3';
	FitsCard(c1).setKey(key);
      }
      if (c2) {
	key[ii] = '1';
	FitsCard(c2).setKey(key);
      }
      if (c3) {
	key[ii] = '2';
	FitsCard(c3).setKey(key);
      }
    }
    break;
  case 312:
    {
      if (c1) {
	key[ii] = '2';
	FitsCard(c1).setKey(key);
      }
      if (c2) {
	key[ii] = '3';
	FitsCard(c2).setKey(key);
      }
      if (c3) {
	key[ii] = '1';
	FitsCard(c3).setKey(key);
      }
    }
    break;
  case 321:
    {
      if (c1) {
	key[ii] = '3';
	FitsCard(c1).setKey(key);
      }
      if (c2) {
	key[ii] = '2';
	FitsCard(c2).setKey(key);
      }
      if (c3) {
	key[ii] = '1';
	FitsCard(c3).setKey(key);
      }
    }
    break;
  }
}

void Context::reorderWCSij(FitsHead* hdr, char* kk, int ii, char ww)
{
  char key[8];
  strcpy(key,kk);

  key[ii+3] = ww;

  key[ii] = '1';
  key[ii+2] = '1';
  char* c11 = hdr->find(key);
  key[ii+2] = '2';
  char* c12 = hdr->find(key);
  key[ii+2] = '3';
  char* c13 = hdr->find(key);

  key[ii] = '2';
  key[ii+2] = '1';
  char* c21 = hdr->find(key);
  key[ii+2] = '2';
  char* c22 = hdr->find(key);
  key[ii+2] = '3';
  char* c23 = hdr->find(key);

  key[ii] = '3';
  key[ii+2] = '1';
  char* c31 = hdr->find(key);
  key[ii+2] = '2';
  char* c32 = hdr->find(key);
  key[ii+2] = '3';
  char* c33 = hdr->find(key);

  switch (axesOrder_) {
  case 123:
    return;
  case 132:
    {
      if (c11) {
	key[ii] = '1';
	key[ii+2] = '1';
	FitsCard(c11).setKey(key);
      }
      if (c12) {
	key[ii] = '1';
	key[ii+2] = '3';
	FitsCard(c12).setKey(key);
      }
      if (c13) {
	key[ii] = '1';
	key[ii+2] = '2';
	FitsCard(c13).setKey(key);
      }

      if (c21) {
	key[ii] = '3';
	key[ii+2] = '1';
	FitsCard(c21).setKey(key);
      }
      if (c22) {
	key[ii] = '3';
	key[ii+2] = '3';
	FitsCard(c22).setKey(key);
      }
      if (c23) {
	key[ii] = '3';
	key[ii+2] = '2';
	FitsCard(c23).setKey(key);
      }

      if (c31) {
	key[ii] = '2';
	key[ii+2] = '1';
	FitsCard(c31).setKey(key);
      }
      if (c32) {
	key[ii] = '2';
	key[ii+2] = '3';
	FitsCard(c32).setKey(key);
      }
      if (c33) {
	key[ii] = '2';
	key[ii+2] = '2';
	FitsCard(c33).setKey(key);
      }
    }
    break;
  case 213:
    {
      if (c11) {
	key[ii] = '2';
	key[ii+2] = '2';
	FitsCard(c11).setKey(key);
      }
      if (c12) {
	key[ii] = '2';
	key[ii+2] = '1';
	FitsCard(c12).setKey(key);
      }
      if (c13) {
	key[ii] = '2';
	key[ii+2] = '3';
	FitsCard(c13).setKey(key);
      }

      if (c21) {
	key[ii] = '1';
	key[ii+2] = '2';
	FitsCard(c21).setKey(key);
      }
      if (c22) {
	key[ii] = '1';
	key[ii+2] = '1';
	FitsCard(c22).setKey(key);
      }
      if (c23) {
	key[ii] = '1';
	key[ii+2] = '3';
	FitsCard(c23).setKey(key);
      }

      if (c31) {
	key[ii] = '3';
	key[ii+2] = '2';
	FitsCard(c31).setKey(key);
      }
      if (c32) {
	key[ii] = '3';
	key[ii+2] = '1';
	FitsCard(c32).setKey(key);
      }
      if (c33) {
	key[ii] = '3';
	key[ii+2] = '3';
	FitsCard(c33).setKey(key);
      }
    }
    break;
  case 231:
    {
      if (c11) {
	key[ii] = '3';
	key[ii+2] = '3';
	FitsCard(c11).setKey(key);
      }
      if (c12) {
	key[ii] = '3';
	key[ii+2] = '1';
	FitsCard(c12).setKey(key);
      }
      if (c13) {
	key[ii] = '3';
	key[ii+2] = '2';
	FitsCard(c13).setKey(key);
      }

      if (c21) {
	key[ii] = '1';
	key[ii+2] = '3';
	FitsCard(c21).setKey(key);
      }
      if (c22) {
	key[ii] = '1';
	key[ii+2] = '1';
	FitsCard(c22).setKey(key);
      }
      if (c23) {
	key[ii] = '1';
	key[ii+2] = '2';
	FitsCard(c23).setKey(key);
      }

      if (c31) {
	key[ii] = '2';
	key[ii+2] = '3';
	FitsCard(c31).setKey(key);
      }
      if (c32) {
	key[ii] = '2';
	key[ii+2] = '1';
	FitsCard(c32).setKey(key);
      }
      if (c33) {
	key[ii] = '2';
	key[ii+2] = '2';
	FitsCard(c33).setKey(key);
      }
    }
    break;
  case 312:
    {
      if (c11) {
	key[ii] = '2';
	key[ii+2] = '2';
	FitsCard(c11).setKey(key);
      }
      if (c12) {
	key[ii] = '2';
	key[ii+2] = '3';
	FitsCard(c12).setKey(key);
      }
      if (c13) {
	key[ii] = '2';
	key[ii+2] = '1';
	FitsCard(c13).setKey(key);
      }

      if (c21) {
	key[ii] = '3';
	key[ii+2] = '2';
	FitsCard(c21).setKey(key);
      }
      if (c22) {
	key[ii] = '3';
	key[ii+2] = '3';
	FitsCard(c22).setKey(key);
      }
      if (c23) {
	key[ii] = '3';
	key[ii+2] = '1';
	FitsCard(c23).setKey(key);
      }

      if (c31) {
	key[ii] = '1';
	key[ii+2] = '2';
	FitsCard(c31).setKey(key);
      }
      if (c32) {
	key[ii] = '1';
	key[ii+2] = '3';
	FitsCard(c32).setKey(key);
      }
      if (c33) {
	key[ii] = '1';
	key[ii+2] = '1';
	FitsCard(c33).setKey(key);
      }
    }
    break;
  case 321:
    {
      if (c11) {
	key[ii] = '3';
	key[ii+2] = '3';
	FitsCard(c11).setKey(key);
      }
      if (c12) {
	key[ii] = '3';
	key[ii+2] = '2';
	FitsCard(c12).setKey(key);
      }
      if (c13) {
	key[ii] = '3';
	key[ii+2] = '1';
	FitsCard(c13).setKey(key);
      }

      if (c21) {
	key[ii] = '2';
	key[ii+2] = '3';
	FitsCard(c21).setKey(key);
      }
      if (c22) {
	key[ii] = '2';
	key[ii+2] = '2';
	FitsCard(c22).setKey(key);
      }
      if (c23) {
	key[ii] = '2';
	key[ii+2] = '1';
	FitsCard(c23).setKey(key);
      }

      if (c31) {
	key[ii] = '1';
	key[ii+2] = '3';
	FitsCard(c31).setKey(key);
      }
      if (c32) {
	key[ii] = '1';
	key[ii+2] = '2';
	FitsCard(c32).setKey(key);
      }
      if (c33) {
	key[ii] = '1';
	key[ii+2] = '1';
	FitsCard(c33).setKey(key);
      }
    }
    break;
  }

  hdr->buildIndex();
}

void Context::resetIIS()
{
  frScale.setClipMode(FrScale::MINMAX);
  frScale.setMinMaxMode(FrScale::SCAN);
  frScale.setULow(DEFAULTLOW);
  frScale.setUHigh(DEFAULTHIGH);
  frScale.setColorScaleType(FrScale::LINEARSCALE);
}

void Context::resetSecMode()
{
  frScale.resetSecMode();
  clearHist();
}

void Context::setAxesOrder(int order)
{
  switch (order) {
  case 123:
  case 132:
  case 213:
  case 231:
  case 312:
  case 321:
    axesOrder_ = order;
    break;
  default:
    axesOrder_ = 123;
    break;
  }

  if (bfits_)
    loadFinish();
}

void Context::setBinFactor(const Vector& b) {
  Vector bb = b;
  binFactor_[0] *= bb[0] <= 0 ? 1 : bb[0];
  binFactor_[1] *= bb[1] <= 0 ? 1 : bb[1];
}

void Context::setBinToFactor(const Vector& b) {
  Vector bb = b;
  binFactor_[0] = bb[0] <= 0 ? 1 : bb[0];
  binFactor_[1] = bb[1] <= 0 ? 1 : bb[1];
}

Vector Context::setBlockFactor(const Vector& b) {
  Vector bb = b;
  Vector old = blockFactor_;
  blockFactor_[0] *= bb[0] <= 0 ? 1 : bb[0];
  blockFactor_[1] *= bb[1] <= 0 ? 1 : bb[1];

  return Vector(old[0]/blockFactor_[0],old[1]/blockFactor_[1]);
}

Vector Context::setBlockToFactor(const Vector& b) {
  Vector bb = b;
  Vector old = blockFactor_;
  blockFactor_[0] = bb[0] <= 0 ? 1 : bb[0];
  blockFactor_[1] = bb[1] <= 0 ? 1 : bb[1];

  return Vector(old[0]/blockFactor_[0],old[1]/blockFactor_[1]);
}

void Context::setCrop3dParams()
{
  // params in DATA coords 0-n
  cparams = iparams;
}

void Context::setCrop3dParams(double z0, double z1)
{
  // params in DATA coords 0-n
  double zmin = z0;
  double zmax = z1;

  // always have at least 1
  if (zmin+1>zmax)
    zmax = z0+1;

  // round to int
  cparams.set(int(zmin+.5), int(zmax+.5));
}

void Context::setCrop3dParams(int z0, int z1)
{
  // params in DATA coords 0-n
  if (z0<iparams.zmin) {
    z0=iparams.zmin;
    if (z0+1>z1)
      z1=z0+1;
  }

  if (z1>iparams.zmax) {
    z1=iparams.zmax;
    if (z0+1>z1)
      z0=z1-1;
  }

  cparams.set(z0,z1);
}

void Context::setIIS()
{
  frScale.setClipMode(FrScale::USERCLIP);
  frScale.setMinMaxMode(FrScale::SCAN);
  frScale.setULow(0);
  frScale.setUHigh(IISSIZE);
  frScale.setColorScaleType(FrScale::IISSCALE);
}

void Context::setSecMode(FrScale::SecMode mode)
{
  frScale.setSecMode(mode);
  clearHist();
}

void Context::setSmooth(int dd, SmoothFunction ff, int rr, int rm, 
			double ss, double sm, double aa)
{
  doSmooth_=dd;
  smoothFunction_=ff;
  smoothRadius_=rr;
  smoothRadiusMinor_=rm;
  smoothSigma_=ss;
  smoothSigmaMinor_=sm;
  smoothAngle_=aa;
}

// backward compatibility backup
void Context::setSmooth(int dd, SmoothFunction ff, int rr)
{
  doSmooth_=dd;
  smoothFunction_=ff;
  smoothRadius_=rr;
}

void Context::unload()
{
  if (DebugPerf)
    cerr << "Context::unload()" << endl;

  deleteFits(bfits_);

  if (manageAxes_) {
    delete [] naxis_;
    deleteFits(fits);
    manageAxes_ =0;
  }

  bfits_ =NULL;
  fits =NULL;
  cfits =NULL;

  loadInit(0, Base::NOMOSAIC, Coord::WCS);

  fvcontour_.lcontourlevel().deleteAll();
  auxsets_.deleteAll();
  hasContour_ =0;

  resetSecMode();
  updateClip();
}

void Context::updateClip()
{
  if (DebugPerf)
    cerr << "Context::updateClip()" << endl;

  updateClip(&frScale);
}

void Context::rescanClip()
{
  if (DebugPerf)
    cerr << "Context::rescanClip()" << endl;

  frScale.setForce(1);
  updateClip(&frScale);
}

void Context::updateClip(FrScale* fr)
{
  if (DebugPerf)
    cerr << "Context::updateClip(FrScale*)" << endl;

  // no fits
  if (!fits) {
    if (fr->clipMode() != FrScale::USERCLIP) {
      fr->setLow(DEFAULTLOW);
      fr->setHigh(DEFAULTHIGH);
    }
    else {
      fr->setLow(fr->ulow());
      fr->setHigh(fr->uhigh());
    }

    return;
  }

  // find min/max
  fr->setMin(DBL_MAX, Vector());
  fr->setMax(-DBL_MAX, Vector());
  fr->setLow(DBL_MAX);
  fr->setHigh(-DBL_MAX);

  switch (fr->clipScope()) {
  case FrScale::GLOBAL:
    updateClipGlobal(fr);
    break;
  case FrScale::LOCAL:
    updateClipLocal(fr);
    break;
  }

  if (DebugPerf)
    cerr << *fr << endl;
}

void Context::updateClipGlobal(FrScale* fr)
{
  if (thread_)
    delete [] thread_;
  thread_ = new pthread_t[parent_->nthreads_];
  t_clip_arg* targ = new t_clip_arg[parent_->nthreads_];

  int cnt =0;
  FitsImage* ptr = fits;
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      sptr->updateClip(fr, &thread_[cnt], &targ[cnt]);

      cnt++;
      if (cnt == parent_->nthreads_) {
	for (int ii=0; ii<cnt; ii++) {
	  int rr = pthread_join(thread_[ii], NULL);
	  if (rr)
	    internalError("Unable to Join Thread");
	}
	cnt =0;
      }
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }

  for (int ii=0; ii<cnt; ii++) {
    int rr = pthread_join(thread_[ii], NULL);
    if (rr)
      internalError("Unable to Join Thread");
  }

  delete [] targ;
  delete [] thread_;
  thread_ =NULL;

  // set min/max low/high
  ptr = fits;
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      if (fr->min() > sptr->min())
	fr->setMin(sptr->min(), sptr->minXY());
      if (fr->max() < sptr->max())
	fr->setMax(sptr->max(), sptr->maxXY());

      if (fr->low() > sptr->low())
	fr->setLow(sptr->low());
      if (fr->high() < sptr->high())
	fr->setHigh(sptr->high());

      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }

  // sanity check
  if (fr->min() == DBL_MAX && fr->max() == -DBL_MAX) {
    fr->setMin(NAN, Vector());
    fr->setMax(NAN, Vector());
  }
  if (fr->low() == DBL_MAX && fr->high() == -DBL_MAX) {
    fr->setLow(NAN);
    fr->setHigh(NAN);
  }

  ptr = fits;
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      sptr->setClip(fr->low(), fr->high());
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }
}

void Context::updateClipLocal(FrScale* fr)
{
  if (thread_)
    delete [] thread_;
  thread_ = new pthread_t[parent_->nthreads_];
  t_clip_arg* targ = new t_clip_arg[parent_->nthreads_];

  int cnt =0;
  FitsImage* ptr = cfits;
  while (ptr) {
    ptr->updateClip(fr, &thread_[cnt], &targ[cnt]);

    cnt++;
    if (cnt == parent_->nthreads_) {
      for (int ii=0; ii<cnt; ii++) {
	int rr = pthread_join(thread_[ii], NULL);
	if (rr)
	  internalError("Unable to Join Thread");
      }
      cnt =0;
    }
    ptr = ptr->nextMosaic();
  }

  for (int ii=0; ii<cnt; ii++) {
    int rr = pthread_join(thread_[ii], NULL);
    if (rr)
      internalError("Unable to Join Thread");
  }

  delete [] targ;
  delete [] thread_;
  thread_ =NULL;

  // set min/max low/high
  ptr = cfits;
  while (ptr) {
    if (fr->min() > ptr->min())
      fr->setMin(ptr->min(), ptr->minXY());
    if (fr->max() < ptr->max())
      fr->setMax(ptr->max(), ptr->maxXY());

    if (fr->low() > ptr->low())
      fr->setLow(ptr->low());
    if (fr->high() < ptr->high())
      fr->setHigh(ptr->high());

    ptr = ptr->nextMosaic();
  }

  // sanity check
  if (fr->min() == DBL_MAX && fr->max() == -DBL_MAX) {
    fr->setMin(NAN, Vector());
    fr->setMax(NAN, Vector());
  }
  if (fr->low() == DBL_MAX && fr->high() == -DBL_MAX) {
    fr->setLow(NAN);
    fr->setHigh(NAN);
  }
}

void Context::updateContours(const Matrix& mx)
{
  if (!cfits)
    return;
  
  // aux contours
  if (auxsets_.head())
    do
      auxsets_.current()->updateCoords(mx);
    while (auxsets_.next());

  if (hasContour_) {
    List<ContourLevel>& cc = fvcontour_.lcontourlevel();
    if (cc.head())
      do
	cc.current()->updateCoords(mx);
      while (cc.next());
  }
}

void Context::updateSlice(int id, int ss)
{
  // ranges 1-n
  if (!fits)
    return;

  // check bounds
  if (ss<1)
    ss = 1;
  else if (ss>naxis_[id])
    ss = naxis_[id];

  slice_[id] = ss;

  int cnt =slice_[2];
  for (int jj=3; jj<FTY_MAXAXES; jj++) {
    int cc =1;
    for (int ii=2; ii<jj; ii++)
      cc *= naxis_[ii];
    cnt += (slice_[jj]-1) * cc;
  }

  cfits = fits;
  for (int ii=1; ii<cnt; ii++)
    if (cfits)
      cfits = cfits->nextSlice();
}

int Context::updateClipScope(FrScale::ClipScope ss)
{
  if (frScale.clipScope() != ss) {
    frScale.setClipScope(ss);
    return 1;
  }
  return 0;
}

int Context::updateClipMode(FrScale::ClipMode mm)
{
  if (frScale.clipMode() != mm) {
    frScale.setClipMode(mm);
    return 1;
  }
  return 0;
}

int Context::updateClipMode(float per)
{
  if (per == 100)
    return updateClipMode(FrScale::MINMAX);
  else {
    if (frScale.clipMode() != FrScale::AUTOCUT || frScale.autoCutPer() != per) {
      frScale.setClipMode(FrScale::AUTOCUT);
      frScale.setAutoCutPer(per);
      return 1;
    }
  }
  return 0;
}

int Context::updateMinMax(FrScale::MinMaxMode mm, int ss)
{
  if (frScale.minmaxMode() != mm || frScale.minmaxSample() != ss) {
    frScale.setMinMaxMode(mm);
    frScale.setMinMaxSample(ss);
    return 1;
  }
  return 0;
}

// backward compatibility backup
int Context::updateMinMaxMode(FrScale::MinMaxMode mm)
{
  if (frScale.minmaxMode() != mm) {
    frScale.setMinMaxMode(mm);
    return 1;
  }
  return 0;
}

// backward compatibility backup
int Context::updateMinMaxSample(int ss)
{
  if (frScale.minmaxSample() != ss) {
    frScale.setMinMaxSample(ss);
    return 1;
  }
  return 0;
}

int Context::updateUser(float ll, float hh)
{
  if (frScale.ulow() != ll || frScale.uhigh() != hh) {
    frScale.setULow(ll);
    frScale.setUHigh(hh);
    return 1;
  }
  return 0;
}

int Context::updateZscale(float cc, int ss, int ll)
{
  if (frScale.zContrast() != cc ||
      frScale.zSample() != ss ||
      frScale.zLine() != ll) {
    frScale.setZContrast(cc);
    frScale.setZSample(ss);
    frScale.setZLine(ll);
    return 1;
  } 
  return 0;
}

// backward compatibility backup
int Context::updateZscaleContrast(float cc)
{
  if (frScale.zContrast() != cc) {
    frScale.setZContrast(cc);
    return 1;
  } 
  return 0;
}

// backward compatibility backup
int Context::updateZscaleSample(int ss)
{
  if (frScale.zSample() != ss) {
    frScale.setZSample(ss);
    return 1;
  } 
  return 0;
}

// backward compatibility backup
int Context::updateZscaleLine(int ll)
{
  if (frScale.zLine() != ll) {
    frScale.setZLine(ll);
    return 1;
  } 
  return 0;
}

int Context::updateDataSec(int ii)
{
  if (frScale.datasec() != ii) {
    frScale.setDataSec(ii);
    return 1;
  }
  return 0;
}

int Context::updateGhs(const GhsParams& g)
{
  if (frScale.ghs() != g) {
    frScale.setGhs(g);
    return 1;
  }
  return 0;
}

int Context::updateExpo(double exp)
{
  if (frScale.expo() != exp) {
    frScale.setExpo(exp);
    return 1;
  }
  return 0;
}
