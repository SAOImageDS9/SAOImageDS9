// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include "util.h"
#include "frame3d.h"
#include "fitsimage.h"
#include "sigbus.h"

#include <pthread.h>

#define FIP_NORMAL_LUT_RADIUS 32
#define FIP_NORMAL_LUT_SIZE 65
#define FIP_NORMAL_GRADIENT_SCALE 4.

// Quantized Lambert lighting avoids a square root for every visible pixel.
// The fixed view-space light points from the upper left toward the viewer.
static const unsigned char* fipNormalLightTable()
{
  static unsigned char table[FIP_NORMAL_LUT_SIZE*FIP_NORMAL_LUT_SIZE];
  static int initialized =0;

  if (!initialized) {
    const double lx =-.408248290463863;
    const double ly =-.408248290463863;
    const double lz =-.816496580927726;

    for (int yy=-FIP_NORMAL_LUT_RADIUS;
	 yy<=FIP_NORMAL_LUT_RADIUS; yy++) {
      for (int xx=-FIP_NORMAL_LUT_RADIUS;
	   xx<=FIP_NORMAL_LUT_RADIUS; xx++) {
	double gx =xx/FIP_NORMAL_GRADIENT_SCALE;
	double gy =yy/FIP_NORMAL_GRADIENT_SCALE;
	// Camera depth increases away from the viewer, so this is the
	// viewer-facing normal of P=(screen x, screen y, depth).
	double nx =gx;
	double ny =gy;
	double nz =-1;
	double light =(nx*lx + ny*ly + nz*lz) /
	  sqrt(nx*nx + ny*ny + nz*nz);
	if (light<0)
	  light =0;
	else if (light>1)
	  light =1;
	table[(yy+FIP_NORMAL_LUT_RADIUS)*FIP_NORMAL_LUT_SIZE+
	      xx+FIP_NORMAL_LUT_RADIUS] =
	  (unsigned char)(light*255. + .5);
      }
    }
    initialized =1;
  }

  return table;
}

static inline int fipNormalGradientIndex(float value)
{
  int result =value>=0 ?
    (int)(value*FIP_NORMAL_GRADIENT_SCALE+.5) :
    (int)(value*FIP_NORMAL_GRADIENT_SCALE-.5);
  if (result < -FIP_NORMAL_LUT_RADIUS)
    return -FIP_NORMAL_LUT_RADIUS;
  if (result > FIP_NORMAL_LUT_RADIUS)
    return FIP_NORMAL_LUT_RADIUS;
  return result;
}

void render3dTimer(void* ptr) {
  int rr = ((Frame3d*)ptr)->processDetach();
  if (rr) {
    Tcl_TimerToken tt = Tcl_CreateTimerHandler(125,render3dTimer,ptr);
    ((Frame3d*)ptr)->setTimer(tt);
  }
  else
    ((Frame3d*)ptr)->setTimer(0);
}

Frame3d::Frame3d(Tcl_Interp* i, Tk_Canvas c, Tk_Item* item) 
  : Frame3dBase(i,c,item)
{
  context = new Context();
  context->parent(this);

  currentContext = context;
  keyContext = context;

  cmapID = 1;
  bias = 0.5;
  contrast = 1.0;

  colorScale = NULL;

  thread_ =NULL;

  targ_ =NULL;
  status_ = 0;
  nrays_ =0;
  xid_ =NULL;
  yid_ =NULL;
  timer_ =0;

  rt_ =NULL;
  rtb_ =NULL;
  rtbcnt_ = 0;

  // scope is alway global
  keyContext->setClipScope(FrScale::GLOBAL);
}

Frame3d::~Frame3d()
{
  // be sure the timer is shutdown
  if (timer_)
    Tcl_DeleteTimerHandler(timer_);
      
  if (context)
    delete context;

  if (colorCells)
    delete [] colorCells;

  if (colorScale)
    delete colorScale;

  if (thread_)
    delete [] thread_;

  if (targ_)
    delete [] targ_;

  if (xid_)
    delete [] xid_;
  if (yid_)
    delete [] yid_;

  if (rt_)
    delete rt_;
  if (rtb_)
    delete rtb_;
}

unsigned char* Frame3d::fillImage(int width, int height, 
				  Coord::InternalSystem sys)
{
  // just in case
  if (!context->fits)
    return NULL;

  unsigned char* img =NULL;
  Matrix3d mm = context->fits->matrixToData3d(sys);

  switch (sys) {
  case Coord::WIDGET:
    if (sync_) {
      RayTrace* rt = findInCache(cache_, az_, el_);
      if (!rt) {
	BBox3d bb = imageBounds(width, height, mm);
	rt = new RayTrace(az_, el_, width, height, mm, bb,
			  renderMethod_ == FIP && shade_);
	if (!fillImageJoin(rt, sys))
	  return NULL;
	cacheIt(cache_, rt);
      }
      img = fillImageColor(rt);
    }
    else {
      if (!rt_) {
	RayTrace* ptr = findInCache(cache_, az_, el_);
	if (ptr) {
	  img = fillImageColor(ptr);

	  // start background
	  switch (render_) {
	  case NONE:
	    break;
	  case AZIMUTH:
	  case ELEVATION:
	    if (timer_) {
	      if (!status_)
		status_ = 2;
	    }
	    else {
	      status_ = 2;
	      render3dTimer(this);
	    }
	    break;
	  }
	}
	else {
	  // just in case
	  if (thread_)
	    cancelDetach();

	  BBox3d bb = imageBounds(width, height, mm);
	  rt_ = new RayTrace(az_, el_, width, height, mm, bb,
			     renderMethod_ == FIP && shade_);

	  // are we very small?
	  if (bb.volume() < 1.25e7*nthreads_) {
	    // yes, just do it
	    if (!fillImageJoin(rt_, sys))
	      return NULL;
	    img = fillImageColor(rt_);
	    cacheIt(cache_, rt_);
	    rt_ =NULL;

	    // start background
	    switch (render_) {
	    case NONE:
	      break;
	    case AZIMUTH:
	    case ELEVATION:
	      status_ = 2;
	      if (!timer_)
		render3dTimer(this);
	      break;
	    }
	  }
	  else {
	    // ok, start the build process
	    fillImageDetach(rt_);
	    img = fillImageColor(rt_);

	    // start primary
	    status_ = 1;
	    if (!timer_)
	      render3dTimer(this);
	  }
	}
      }
      else
	img = fillImageColor(rt_);
    }
    break;
  case Coord::PANNER:
    {
      RayTrace* rt = findInCache(pannerCache_, az_, el_);
      if (!rt) {
	BBox3d bb = imageBounds(width, height, mm);
	rt = new RayTrace(az_, el_, width, height, mm, bb,
			  renderMethod_ == FIP && shade_);
	if (!fillImageJoin(rt, sys))
	  return NULL;
	cacheIt(pannerCache_, rt);
      }
      img = fillImageColor(rt);
    }
    break;
  case Coord::PS:
    {
      BBox3d bb = imageBounds(width, height, mm);
      RayTrace* rt = new RayTrace(az_, el_, width, height, mm, bb,
				  renderMethod_ == FIP && shade_);
      if (!fillImageJoin(rt, sys))
	return NULL;
      img = fillImageColor(rt);
      if (rt)
	delete rt;
    }
    break;
  default:
    // na
    break;
  }

  return img;
}

// Intersect the integer depth range [start, stop) with one pair of
// data-space planes. Keep the sample loop's order of operations when
// checking the last discarded point: solving for k can lose precision
// for nearly parallel rays. Monotonicity then covers the entire discard.
static inline void clipRayAxis(double base, double step, double offset,
                               double pivot, double low, double high,
                               int& start, int& stop)
{
  if (step == 0) {
    double value = base + offset;
    if (value < low || value >= high)
      start = stop;
    return;
  }

  double nearPlane = step > 0 ? low : high;
  double farPlane = step > 0 ? high : low;
  double entry = pivot + ((nearPlane - offset) - base) / step;
  double exit = pivot + ((farPlane - offset) - base) / step;

  // Clamp before converting to int. Round outward and leave exact
  // boundary ownership to the existing half-open voxel tests.
  if (entry > start) {
    int first = entry >= stop ? stop : int(floor(entry));
    double prev = base + (double(first)-1-pivot)*step + offset;
    if (step > 0 ? prev < low : prev >= high)
      start = first;
  }
  if (exit < stop) {
    int last = exit < start ? start : int(floor(exit)) + 1;
    double next = base + (last-pivot)*step + offset;
    if (step > 0 ? next >= high : next < low)
      stop = last;
  }
}

void* raytrace(void* arg)
{
  t_arg* targ = (t_arg*)arg;
  Frame3dBase::RenderMethod renderMethod = targ->renderMethod;
  int width = targ->width;
  float* zbuf = targ->zbuf;
  float* depthbuf = targ->depthbuf;
  unsigned char* mkzbuf = targ->mkzbuf;
  Context* context = targ->context;

  int* xid = targ->xid;
  int* yid = targ->yid;
  int start = targ->start;
  int stop = targ->stop;
  int zstart = targ->zstart;
  int zstop = targ->zstop;

  // this will be incorrect for multiple ext/file cubes
  int srcd = context->naxis(2);
  const double* mm = targ->sampler.matrix.mm();
  const Vector3d& screen = targ->sampler.screenPivot;
  const Vector3d& data = targ->sampler.dataPivot;

  FitsImage* ptr = context->fits;

  // if more than 3 axes, walk it forward
  int num = context->calcSlice();
  for (int ii=1; ii<num; ii++)
    if (ptr)
      ptr = ptr->nextSlice();

  // slice jump vector
  FitsImage* sjv[srcd];
  FitsImage* sptr = ptr;
  int ii=0;
  while (sptr) {
    sjv[ii++] = sptr;
    if (sptr)
      sptr = sptr->nextSlice();
  }

  FitsBound* params = context->fits->getDataParams(context->secMode());
  FitsZBound* zparams = context->getDataParams(context->secMode());
  int srcw = context->fits->width();

  targ->rays =0;
  for (int ll=start; ll<=stop; ll++, targ->rays++) {
    int& jj = yid[ll];
    int& ii = xid[ll];

    // Work relative to the projected pivot, especially along the depth
    // axis where absolute camera coordinates are near 100000.
    double di = ii - screen[0];
    double dj = jj - screen[1];
    double ii0 = di*mm[0];
    double ii1 = di*mm[1];
    double ii2 = di*mm[2];
    double jj4 = dj*mm[4];
    double jj5 = dj*mm[5];
    double jj6 = dj*mm[6];

    int cnt=0;
    float acc=0;
    float max = -FLT_MAX;
    float first =0;
    float depth =0;

    int kks = zstart;
    int kkt = zstop;

    // good abort point
    if (targ->abort) {
      targ->done =1;
      return 0;
    }

    // Clipping and sampling must use the same ray origin and depth axis.
    const double xbase = ii0 + jj4;
    const double ybase = ii1 + jj5;
    const double zbase = ii2 + jj6;
    clipRayAxis(xbase, mm[8], data[0], screen[2],
                params->xmin, params->xmax, kks, kkt);
    clipRayAxis(ybase, mm[9], data[1], screen[2],
                params->ymin, params->ymax, kks, kkt);
    clipRayAxis(zbase, mm[10], data[2], screen[2],
                zparams->zmin, zparams->zmax, kks, kkt);

    int inside =0;
    for (int kk=kks; kk<kkt; kk++) {
      double dk = kk - screen[2];
      double xx = xbase + dk*mm[8]  + data[0];
      double yy = ybase + dk*mm[9]  + data[1];
      double zz = zbase + dk*mm[10] + data[2];

      if (xx>=params->xmin && xx<params->xmax && 
	  yy>=params->ymin && yy<params->ymax &&
	  zz>=zparams->zmin && zz<zparams->zmax) {
	float value = sjv[int(zz)]->getValueDouble(long(yy)*srcw+long(xx));
	inside =1;

	// ignore non-finite values
	if (isfinite(value)) {
	  if (renderMethod == Frame3dBase::FIP) {
	    // First finite, non-zero sample from the viewer into the cube.
	    if (value != 0) {
	      first =value;
	      depth =kk;
	      cnt =1;
	      break;
	    }
	  }
	  else {
	    if (value>max)
	      max = value;
	    cnt++;
	    acc+=value;
	  }
	}
      }
      else {
	// early determination
	if (inside)
	  break;
      }
    }

    if (cnt) {
      float* dest = zbuf + jj*width + ii;
      unsigned char* mkdest = mkzbuf + jj*width + ii;

      switch (renderMethod) {
      case Frame3dBase::MIP:
	*dest =max;
	break;
      case Frame3dBase::AIP:
	*dest =acc/cnt;
	break;
      case Frame3dBase::FIP:
	*dest =first;
	if (depthbuf)
	  depthbuf[jj*width+ii] =depth;
	break;
      }

      *mkdest=1;
    }
  }

  targ->done=1;
  return NULL;
}

RaySampler Frame3d::makeSampler(RayTrace* rt, Coord::InternalSystem sys)
{
  // The last row maps the user origin to the screen. Obtain its data
  // position independently, without subtracting the camera translation.
  Vector3d screen;
  Vector3d pivot = vp_;
  if (sys == Coord::PANNER) {
    pivot = imageCenter3d(FrScale::IMGSEC) * Translate3d(-.5, -.5, -.5);
    screen = userToPanner3d[3];
  }
  else if (sys == Coord::PS)
    screen = psPivot_;
  else
    // Background views change the rotation, which leaves the origin fixed.
    screen = userToWidget3d[3];

  RaySampler sampler;
  sampler.matrix = rt->mm_;
  sampler.setPivots(screen, pivot * context->fits->refToData3d, rt->bb_);
  return sampler;
}

int Frame3d::fillImageJoin(RayTrace* rt, Coord::InternalSystem sys)
{
  BBox3d& bb = rt->bb_;

  Vector3d dd=bb.size();
  int ww = dd[0];
  int hh = dd[1];
  int zz = dd[2];

  // sanity check
  if (ww<=0 || hh<=0 || zz<=0)
    return 1;

  // local var overide
  int nrays = ww*hh;
  float incr = nrays/nthreads_;
  int* xid = new int[nrays];
  int* yid = new int[nrays];
  int x=bb.ll[0]+.5; // don't know why;
  int y=bb.ll[1]+.5; // don't know why

  // init array
  for (int jj=0; jj<hh; jj++) {
    for (int ii=0; ii<ww; ii++) {
      xid[jj*ww+ii] = ii+x;
      yid[jj*ww+ii] = jj+y;
    }
  }

  // local var overide
  pthread_t thread[nthreads_];
  t_arg* targ = new t_arg[nthreads_];
  RaySampler sampler = makeSampler(rt, sys);

  for (int ii=0; ii<nthreads_; ii++) {
    targ[ii].renderMethod = renderMethod_;
    targ[ii].width = rt->width_;
    targ[ii].zbuf = rt->zbuf_;
    targ[ii].depthbuf = rt->depthbuf_;
    targ[ii].mkzbuf = rt->mkzbuf_;
    targ[ii].context = context;

    targ[ii].sampler = sampler;

    targ[ii].xid = xid;
    targ[ii].yid = yid;
    targ[ii].start = incr*ii;
    if (ii+1<nthreads_)
      targ[ii].stop = incr*(ii+1)-1;
    else
      targ[ii].stop = nrays-1;
    targ[ii].zstart = bb.ll[2];
    targ[ii].zstop = bb.ur[2];

    targ[ii].rays =0;
    targ[ii].abort =0;
    targ[ii].done =0;
  }

  for (int ii=0; ii<nthreads_; ii++) {
    int rr = pthread_create(&thread[ii], NULL, raytrace, &targ[ii]);
    if (rr)
      internalError("Unable to Create Thread");
  }

  // clean up threads
  for (int ii=0; ii<nthreads_; ii++) {
    int rr = pthread_join(thread[ii], NULL);
    if (rr)
      internalError("Unable to Join Thread");
  }

  if (targ)
    delete [] targ;
  if (xid)
    delete [] xid;
  if (yid)
    delete [] yid;

  return 1;
}

void Frame3d::fillImageDetach(RayTrace* rt)
{
  BBox3d& bb = rt->bb_;

  Vector3d dd=bb.size();
  int ww = dd[0];
  int hh = dd[1];
  int zz = dd[2];

  // sanity check
  if (ww<=0 || hh<=0 || zz<=0)
    return;

  nrays_ = ww*hh;
  float incr = nrays_/nthreads_;
  if (xid_)
    delete [] xid_;
  xid_ = new int[nrays_];
  if (yid_)
    delete [] yid_;
  yid_ = new int[nrays_];
  int x=bb.ll[0]+.5; // don't know why
  int y=bb.ll[1]+.5; // don't know why

  // init array
  for (int jj=0; jj<hh; jj++) {
    for (int ii=0; ii<ww; ii++) {
      xid_[jj*ww+ii] = ii+x;
      yid_[jj*ww+ii] = jj+y;
    }
  }

  // randomize array
  for (int kk=nrays_-1; kk>0; kk--) {
    int ll = rand() % (kk+1); // 0 <= ll <= kk
    if (ll!=kk) {
      int tx = xid_[kk];
      int ty = yid_[kk];
      xid_[kk]=xid_[ll];
      yid_[kk]=yid_[ll];
      xid_[ll]=tx;
      yid_[ll]=ty;
    }
  }

  // init threads
  thread_ = new pthread_t[nthreads_];
  targ_ = new t_arg[nthreads_];
  RaySampler sampler = makeSampler(rt, Coord::WIDGET);

  for (int ii=0; ii<nthreads_; ii++) {
    targ_[ii].renderMethod = renderMethod_;
    targ_[ii].width = rt->width_;
    targ_[ii].zbuf = rt->zbuf_;
    targ_[ii].depthbuf = rt->depthbuf_;
    targ_[ii].mkzbuf = rt->mkzbuf_;
    targ_[ii].context = context;

    targ_[ii].sampler = sampler;

    targ_[ii].xid = xid_;
    targ_[ii].yid = yid_;
    targ_[ii].start = incr*ii;
    if (ii+1<nthreads_)
      targ_[ii].stop = incr*(ii+1)-1;
    else
      targ_[ii].stop = nrays_-1;

    targ_[ii].zstart = bb.ll[2];
    targ_[ii].zstop = bb.ur[2];

    targ_[ii].rays =0;
    targ_[ii].abort =0;
    targ_[ii].done =0;
  }

  for (int ii=0; ii<nthreads_; ii++) {
    int rr = pthread_create(&thread_[ii], NULL, raytrace, &targ_[ii]);
    if (rr)
      internalError("Unable to Create Thread");
  }

  return;
}

void Frame3d::cancelDetach()
{
  // this will only be called for fillImageDetach()

  // abort any threads
  if (thread_) {
    // set cancel flag
    for (int ii=0; ii<nthreads_; ii++)
      targ_[ii].abort =1;

    // now wait until done
    for (int ii=0; ii<nthreads_; ii++) {
      int rr = pthread_join(thread_[ii], NULL);
      if (rr)
	internalError("Unable to Join Thread");
    }
  }

  if (thread_)
    delete [] thread_;
  thread_ = NULL;
  if (targ_)
    delete [] targ_;
  targ_ = NULL;

  status_ =0;
  nrays_ =0;

  if (xid_)
    delete [] xid_;
  xid_ =NULL;
  if (yid_)
    delete [] yid_;
  yid_ =NULL;

  // delete primary
  if (rt_)
    delete rt_;
  rt_ = NULL;

  // delete background
  if (rtb_)
    delete rtb_;
  rtb_ = NULL;
  rtbcnt_ =0;
}

int Frame3d::processDetach()
{
  // this will only be called for fillImageDetach()

  switch (status_) {
  case 0:
    // clear progress bar
    Tcl_SetVar2(interp,"ithreed","status","0",TCL_GLOBAL_ONLY);

    // make sure magnifier is updated
    updateMagnifier();

    // stop running
    return 0;

  case 1:
    // process primary image
    {
      // anything running?
      // should not see this
      if (!thread_) {
	status_ = 0;
	return 1;
      }

      // we done yet?
      int sum=0;
      for (int ii=0; ii<nthreads_; ii++)
	sum += targ_[ii].done;

      if (sum == nthreads_) {
	for (int ii=0; ii<nthreads_; ii++) {
	  int rr = pthread_join(thread_[ii], NULL);
	  if (rr)
	    internalError("Unable to Join Thread");
	}

	if (thread_)
	  delete [] thread_;
	thread_ = NULL;
	if (targ_)
	  delete [] targ_;
	targ_ = NULL;

	status_ =0;
	nrays_ =0;

	if (xid_)
	  delete [] xid_;
	xid_ = NULL;
	if (yid_)
	  delete [] yid_;
	yid_ =NULL;

	// cache
	cacheIt(cache_, rt_);
	rt_ =NULL;

	// clear progress bar
	Tcl_SetVar2(interp,"ithreed","status","0",TCL_GLOBAL_ONLY);

	// update image
	update(BASEONLY);

	status_ = 2;
	return 1;
      }
      else {
	//progressbar
	int rays=0;
	for (int ii=0; ii<nthreads_; ii++)
	  rays += targ_[ii].rays;

	ostringstream str;
	str << int(float(rays)/nrays_*100.) << ends;
	Tcl_SetVar2(interp,"ithreed","status",str.str().c_str(),
		    TCL_GLOBAL_ONLY);

	// update image
	update(BASEONLY);
      }
    }
    return 1;

  case 2:
    // anything running?
    // should not see this
    if (thread_) {
      status_ = 0;
      return 1;
    }

    // init background
    {
      rtbcnt_ =0;

      // alternate back in forth about current position,
      // looking for unrendered postions
      switch (render_) {
      case NONE:
	break;

      case AZIMUTH:
	{
	  int org = floor(radToDeg(az_));
	  if (org>180)
	    org = org-360;
	  int cnt =1;
	  while (!((org+cnt)>180 && (org-cnt)<-180)) {
	    if ((org+cnt)<=180)
	      if (bkgDetach(degToRad(org+cnt),el_))
		return 1;

	    if ((org-cnt)>=-180)
	      if (bkgDetach(degToRad(org-cnt),el_))
		return 1;

	    cnt++;
	  }
	}
	break;

      case ELEVATION:
	{
	  int org = floor(radToDeg(el_));
	  if (org>180)
	    org = org-360;
	  int cnt =1;
	  while (!((org+cnt)>90 && (org-cnt)<-90)) {
	    if ((org+cnt)<=90)
	      if (bkgDetach(az_,degToRad(org+cnt)))
		return 1;

	    if ((org-cnt)>=-90)
	      if (bkgDetach(az_,degToRad(org-cnt)))
		return 1;

	    cnt++;
	  }
	}
	break;
      }

      status_ = 0;
      return 1;
    }

  case 3:
    // process background
    {
      if (!thread_) {
	// cache
	cacheIt(cache_, rtb_);
	rtb_ =NULL;

	// and do the next one
	status_ = 2;
      }
      else {
	// we done yet?
	int sum=0;
	for (int ii=0; ii<nthreads_; ii++)
	  sum += targ_[ii].done;

	if (sum == nthreads_) {
	  for (int ii=0; ii<nthreads_; ii++) {
	    int rr = pthread_join(thread_[ii], NULL);
	    if (rr)
	      internalError("Unable to Join Thread");
	  }

	  if (thread_)
	    delete [] thread_;
	  thread_ = NULL;
	  if (targ_)
	    delete [] targ_;
	  targ_ = NULL;

	  status_ =0;
	  nrays_ =0;

	  if (xid_)
	    delete [] xid_;
	  xid_ = NULL;
	  if (yid_)
	    delete [] yid_;
	  yid_ =NULL;

	  // cache
	  cacheIt(cache_, rtb_);
	  rtb_ =NULL;

	  // and do the next one
	  status_ = 2;
	}
      }

      //progressbar
      int nn=0;
      switch (render_) {
      case NONE:
	break;
      case AZIMUTH:
	nn = 360+1;
	break;
      case ELEVATION:
	nn = 180+1;
	break;
      }

      ostringstream str;
      str << int(float(rtbcnt_)/nn*100.) << ends;
      Tcl_SetVar2(interp,"ithreed","status",str.str().c_str(),TCL_GLOBAL_ONLY);
    }

    return 1;
  }

  return 0;
}

int Frame3d::bkgDetach(double az, double el) {
  if (!findInCache(cache_, az,el)) {
    if (rtb_)
      delete rtb_;

    // hardcoded for WIDGET
    Matrix3d userToWidget3d =
      Matrix3d(wcsOrientationMatrix) *
      Matrix3d(orientationMatrix) *
      RotateZ3d(-wcsRotation) *
      RotateZ3d(-rotation) *

      RotateY3d(az) * 
      RotateX3d(el) *

      Translate3d(viewCursor_) *
      Scale3d(zoom_, depthZoom(az, el)) *

      // must be int to align with screen pixels
      Translate3d((int)(options->width/2.), (int)(options->height/2.), 
		  (int)(zdepth_/2.));

    Matrix3d refToWidget3d = refToUser3d * userToWidget3d;
    Matrix3d mm = (context->fits->dataToRef3d * refToWidget3d).invert();
    BBox3d bb = imageBounds(options->width, options->height, mm);

    rtb_ = new RayTrace(az, el, options->width, options->height, mm, bb,
			renderMethod_ == FIP && shade_);
    fillImageDetach(rtb_);

    status_ =3;
    return 1;
  }

  rtbcnt_++;
  return 0;
}

void Frame3d::cacheIt(List<RayTrace>& cache, RayTrace* rt)
{
  // hard coded
  int max = (render_ == NONE) ? 256 : 361+181;

  if (rt) {
    cache.append(rt);
    if (cache.count() >= max) {
      RayTrace* ptr = cache.fifo();
      if (ptr)
	delete ptr;
    }
  }
}

unsigned char* Frame3d::fillImageColor(RayTrace* rt)
{
  int width = rt->width_;
  int height = rt->height_;
  float* zbuf = rt->zbuf_;
  float* depthbuf = rt->depthbuf_;
  unsigned char* mkzbuf = rt->mkzbuf_;

  unsigned char* img = new unsigned char[width*height*3];
  if (!img)
    return NULL;
  memset(img, 0, width*height*3);

  int length = colorScale->size() - 1;
  const unsigned char* table = colorScale->psColors();

  double ll = keyContext->fits->low();
  double hh = keyContext->fits->high();
  double diff = hh - ll;

  // MIP/AIP never allocate depthbuf_, so they bypass shading completely.
  // Normal lighting uses quantized depth gradients and a small Lambert LUT;
  // there are no square roots in the per-pixel path.
  double shadeNear =rt->bb_.ll[2];
  double shadeRange =rt->bb_.ur[2] - shadeNear;
  int doDepthShade =shadeStrength_>0 && shadeRange>0;
  int doNormalShade =shadeNormal_ && shadeNormalStrength_>0;
  int doShade =shade_ && depthbuf && shadeAmbient_<1 &&
    (doDepthShade || doNormalShade);
  double depthSlope =doShade && doDepthShade ?
    255.*shadeStrength_/shadeRange : 0;
  int ambient =(int)(shadeAmbient_*255. + .5);
  int normalStrength =(int)(shadeNormalStrength_*255. + .5);
  const unsigned char* normalTable =doShade && doNormalShade ?
    fipNormalLightTable() : NULL;

  XColor* bgColor = useBgColor? getXColor(bgColourName) :
    ((WidgetOptions*)options)->bgColor;

  unsigned char* dest = img;
  float* src = zbuf;
  unsigned char* mksrc = mkzbuf;
  int offset =0;

  for (int jj=0; jj<height; jj++) {
    for (int ii=0; ii<width;
	 ii++, dest+=3, src++, mksrc++, offset++) {
      *dest = (unsigned char)bgColor->red;
      *(dest+1) = (unsigned char)bgColor->green;
      *(dest+2) = (unsigned char)bgColor->blue;

      // will not see nan
      if (isfinite(diff)) {
	if (*mksrc) {
	  float value = *src;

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

	  if (doShade) {
	    int surface =255;
	    if (doDepthShade) {
	      surface =255 -
		(int)((depthbuf[offset]-shadeNear)*depthSlope + .5);
	      if (surface<0)
		surface =0;
	      else if (surface>255)
		surface =255;
	    }

	    if (normalTable) {
	      float center =depthbuf[offset];
	      float dx =0;
	      float dy =0;
	      if (ii>0 && ii+1<width && jj>0 && jj+1<height) {
		// A 3x3 Sobel derivative smooths the integer ray-step depth
		// while estimating the normal.  Missing FIP neighbors use the
		// center depth so lighting does not bleed across empty pixels.
		float tl =mkzbuf[offset-width-1] ?
		  depthbuf[offset-width-1] : center;
		float tt =mkzbuf[offset-width] ?
		  depthbuf[offset-width] : center;
		float tr =mkzbuf[offset-width+1] ?
		  depthbuf[offset-width+1] : center;
		float ll =mkzbuf[offset-1] ? depthbuf[offset-1] : center;
		float rr =mkzbuf[offset+1] ? depthbuf[offset+1] : center;
		float bl =mkzbuf[offset+width-1] ?
		  depthbuf[offset+width-1] : center;
		float bb =mkzbuf[offset+width] ?
		  depthbuf[offset+width] : center;
		float br =mkzbuf[offset+width+1] ?
		  depthbuf[offset+width+1] : center;

		dx =(tr + 2*rr + br - tl - 2*ll - bl)*.125;
		dy =(bl + 2*bb + br - tl - 2*tt - tr)*.125;
	      }
	      else {
		// The image boundary is uncommon; retain a one-sided estimate.
		int hasLeft =ii>0 && mkzbuf[offset-1];
		int hasRight =ii+1<width && mkzbuf[offset+1];
		int hasUp =jj>0 && mkzbuf[offset-width];
		int hasDown =jj+1<height && mkzbuf[offset+width];
		if (hasLeft && hasRight)
		  dx =(depthbuf[offset+1]-depthbuf[offset-1])*.5;
		else if (hasRight)
		  dx =depthbuf[offset+1]-center;
		else if (hasLeft)
		  dx =center-depthbuf[offset-1];

		if (hasUp && hasDown)
		  dy =(depthbuf[offset+width]-depthbuf[offset-width])*.5;
		else if (hasDown)
		  dy =depthbuf[offset+width]-center;
		else if (hasUp)
		  dy =center-depthbuf[offset-width];
	      }

	      int gx =fipNormalGradientIndex(dx);
	      int gy =fipNormalGradientIndex(dy);
	      int light =normalTable[
		(gy+FIP_NORMAL_LUT_RADIUS)*FIP_NORMAL_LUT_SIZE+
		gx+FIP_NORMAL_LUT_RADIUS];
	      int normal =255 -
		((255-light)*normalStrength + 127)/255;
	      surface =(surface*normal + 127)/255;
	    }

	    int shade =ambient +
	      ((255-ambient)*surface + 127)/255;
	    *dest =(*dest*shade + 127)/255;
	    *(dest+1) =(*(dest+1)*shade + 127)/255;
	    *(dest+2) =(*(dest+2)*shade + 127)/255;
	  }
	}
      }
    }
  }

  return img;
}

RayTrace* Frame3d::findInCache(List<RayTrace>& cache, double az, double el)
{
  double rr = degToRad(.5);
  RayTrace* ptr = cache.head();
  while (ptr) {
    double raz = ptr->az_ - az;
    double rel = ptr->el_ - el;
    if ((raz*raz + rel*rel) < rr*rr)
      return ptr;
    ptr=ptr->next();
  }

  return NULL;
}

BBox3d Frame3d::imageBounds(int width, int height, Matrix3d mm)
{
  Matrix3d mx = mm.invert();

  FitsBound* params = keyContext->fits->getDataParams(keyContext->secMode());
  FitsZBound* zparams = keyContext->getDataParams(keyContext->secMode());

  // add a buffer around due to round off
  int xmin = params->xmin -1;
  int xmax = params->xmax +1;
  int ymin = params->ymin -1;
  int ymax = params->ymax +1;
  int zmin = zparams->zmin -1;
  int zmax = zparams->zmax +1;

  Vector3d llf = Vector3d(xmin,ymin,zmin) * mx;
  Vector3d lrf = Vector3d(xmax,ymin,zmin) * mx;
  Vector3d urf = Vector3d(xmax,ymax,zmin) * mx;
  Vector3d ulf = Vector3d(xmin,ymax,zmin) * mx;

  Vector3d llb = Vector3d(xmin,ymin,zmax) * mx;
  Vector3d lrb = Vector3d(xmax,ymin,zmax) * mx;
  Vector3d urb = Vector3d(xmax,ymax,zmax) * mx;
  Vector3d ulb = Vector3d(xmin,ymax,zmax) * mx;

  BBox3d bb(llf);
  bb.bound(lrf);
  bb.bound(urf);
  bb.bound(ulf);
  bb.bound(llb);
  bb.bound(lrb);
  bb.bound(urb);
  bb.bound(ulb);

  if (bb.ll[0]<0)
    bb.ll[0] = 0;
  if (bb.ll[1]<0)
    bb.ll[1] = 0;
    
  if (bb.ur[0]>width)
    bb.ur[0] = width;
  if (bb.ur[1]>height)
    bb.ur[1] = height;
    
  // Keep the full projected depth for shading and the outer ray bounds.
  // At high zoom none of a slice's corners need be visible. Clip each
  // ray against the data volume instead of inferring depth from corners.
  return bb;
}

void Frame3d::reset()
{
  // don't change cmap
  //  cmapID = 1;
  //  bias = 0.5;
  //  contrast = 1.0;
  keyContext->resetSecMode();
  keyContext->updateClip();

  Base::reset();
}

void Frame3d::pushMatrices()
{
  // alway identity
  Matrix rgbToRef; 
  Base::pushMatrices(keyContext->fits, rgbToRef);

  FitsImage* ptr = keyContext->fits;
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      sptr->updateMatrices(refToUser3d, userToWidget3d, widgetToCanvas3d,
			   canvasToWindow3d);
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }
}

void Frame3d::pushPannerMatrices()
{
  Base::pushPannerMatrices(keyContext->fits);

  FitsImage* ptr = keyContext->fits;
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      sptr->updatePannerMatrices(refToPanner3d);
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }
}

void Frame3d::pushMagnifierMatrices()
{
  Base::pushMagnifierMatrices(keyContext->fits);

  FitsImage* ptr = keyContext->fits;
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      sptr->updateMagnifierMatrices(refToMagnifier3d);
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }
}

void Frame3d::pushPSMatrices(float scale, int width, int height)
{
  Base::pushPSMatrices(keyContext->fits, scale, width, height);

  Matrix3d mx = psMatrix(scale, width, height);
  FitsImage* ptr = keyContext->fits;
  while (ptr) {
    FitsImage* sptr = ptr;
    while (sptr) {
      sptr->updatePS(mx);
      sptr = sptr->nextSlice();
    }
    ptr = ptr->nextMosaic();
  }
}

void Frame3d::unloadFits()
{
  if (DebugPerf)
    cerr << "Frame3d::unloadFits()" << endl;

  // kill any active threads
  cancelDetach();

  keyContext->unload();

  Base::unloadFits();
}

void Frame3d::updateColorCells(int cnt)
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

void Frame3d::updateColorScale()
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

void Frame3d::colormapCmd(int id, float b, float c, int i, int cnt)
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

void Frame3d::getColorbarCmd()
{
  ostringstream str;
  str << cmapID << ' ' << bias << ' ' << contrast << ' ' << invert << ends;
  Tcl_AppendResult(interp, str.str().c_str(), NULL);
}

void Frame3d::getTypeCmd()
{
  Tcl_AppendResult(interp, "3d", NULL);
}

void Frame3d::savePhotoCmd(const char* ph)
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

  XColor* nanColor = getXColor(nanColourName);

  // main loop
  SETSIGBUS
  unsigned char* dest = block.pixelPtr;
  for (long jj=params->ymax-1; jj>=params->ymin; jj--) {
    for (long ii=params->xmin; ii<params->xmax; ii++, dest += block.pixelSize) {
      double value = fits->getValueDouble(Vector(ii,jj));

      if (isfinite(value)) {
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
