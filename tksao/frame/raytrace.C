// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include <string.h>
#include <float.h>
#include <math.h>

#include "raytrace.h"

void RaySampler::setPivots(const Vector3d& screen, const Vector3d& data,
                          const BBox3d& bb)
{
  screenPivot = screen;
  dataPivot = data;

  // Enclose the integer samples, including the truncated first depth.
  // For each data axis, bound the sum of absolute terms in the centered
  // transform. A short axis can still receive large cancelling terms.
  double extent[3];
  for (int i=0; i<3; i++)
    extent[i] = fmax(fabs(floor(bb.ll[i]) - screen[i]),
                     fabs(ceil(bb.ur[i]) - screen[i]));

  // Standard gamma_n roundoff estimate for the stored transform. Allow
  // for centering, multiplication, three additions and rounding the biased
  // pivot itself. This does not bound errors in constructing the matrix.
  const double u = DBL_EPSILON / 2;
  const double gamma6 = (6*u) / (1 - 6*u);
  for (int j=0; j<3; j++) {
    double magnitude = fabs(data[j]);
    for (int i=0; i<3; i++)
      magnitude += extent[i] * fabs(matrix.matrix(i,j));

    // At an integer boundary the half-open voxel interval starts here.
    dataPivot[j] += gamma6 * magnitude;
  }
}

RayTrace::RayTrace()
{
  az_ =0;
  el_ =0;
  width_ =0;
  height_ =0;
  zbuf_ =NULL;
  depthbuf_ =NULL;
  mkzbuf_ =NULL;

  next_ =NULL;
  previous_ =NULL;
}

RayTrace::RayTrace(double az, double el, int width, int height, 
		   Matrix3d mm, BBox3d bb, int depth)
{
  az_ = az;
  el_ = el;
  width_ = width;
  height_ = height;
  mm_ = mm;
  bb_ = bb;

  zbuf_ =NULL;
  depthbuf_ =NULL;
  mkzbuf_ =NULL;

  zbuf_ = new float[width_*height_];
  if (!zbuf_) 
    return;
  memset(zbuf_, 0, width_*height_*sizeof(float));

  // FIP only: allocation is intentionally omitted for MIP/AIP.  Valid
  // elements are written by the ray tracer before mkzbuf_ is set.
  depthbuf_ = depth ? new float[width_*height_] : NULL;

  mkzbuf_ = new unsigned char[width_*height_];
  if (!mkzbuf_)
    return;
  memset(mkzbuf_, 0, width_*height_);

  next_ =NULL;
  previous_ =NULL;
}

RayTrace::~RayTrace()
{
  if (zbuf_)
    delete [] zbuf_;
  if (depthbuf_)
    delete [] depthbuf_;
  if (mkzbuf_)
    delete [] mkzbuf_;
}
