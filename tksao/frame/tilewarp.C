// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include <math.h>
#include <string.h>
#include <vector>

#include "tilewarp.h"

using namespace std;

// *** Grid ***

void TileWarp::Grid::alloc(int ww, int hh)
{
  delete [] px;
  delete [] py;
  nx = ww;
  ny = hh;
  px = new double[nx*ny];
  py = new double[nx*ny];
}

// Bilinear interpolation between the four nodes around (x, y). Outside the
// grid, the nearest edge cell is extended linearly, so points just off the
// tile still map sensibly (the caller's bounds test then rejects them).
void TileWarp::Grid::eval(double x, double y, double* ox, double* oy) const
{
  double u = (x - x0)/dx;
  double v = (y - y0)/dy;
  int ii = (int)floor(u);
  int jj = (int)floor(v);
  if (ii < 0)
    ii = 0;
  else if (ii > nx-2)
    ii = nx-2;
  if (jj < 0)
    jj = 0;
  else if (jj > ny-2)
    jj = ny-2;
  double fu = u - ii;
  double fv = v - jj;

  int kk = jj*nx + ii;
  double w00 = (1-fu)*(1-fv);
  double w10 = fu*(1-fv);
  double w01 = (1-fu)*fv;
  double w11 = fu*fv;
  *ox = w00*px[kk] + w10*px[kk+1] + w01*px[kk+nx] + w11*px[kk+nx+1];
  *oy = w00*py[kk] + w10*py[kk+1] + w01*py[kk+nx] + w11*py[kk+nx+1];
}

// jj = {dox/dx, dox/dy, doy/dx, doy/dy}
void TileWarp::Grid::jacobian(double x, double y, double jj[4]) const
{
  double u = (x - x0)/dx;
  double v = (y - y0)/dy;
  int ii = (int)floor(u);
  int kj = (int)floor(v);
  if (ii < 0)
    ii = 0;
  else if (ii > nx-2)
    ii = nx-2;
  if (kj < 0)
    kj = 0;
  else if (kj > ny-2)
    kj = ny-2;
  double fu = u - ii;
  double fv = v - kj;

  int kk = kj*nx + ii;
  // d/du and d/dv of the bilinear form, then scaled to x and y
  double xu = (1-fv)*(px[kk+1]-px[kk]) + fv*(px[kk+nx+1]-px[kk+nx]);
  double xv = (1-fu)*(px[kk+nx]-px[kk]) + fu*(px[kk+nx+1]-px[kk+1]);
  double yu = (1-fv)*(py[kk+1]-py[kk]) + fv*(py[kk+nx+1]-py[kk+nx]);
  double yv = (1-fu)*(py[kk+nx]-py[kk]) + fu*(py[kk+nx+1]-py[kk+1]);
  jj[0] = xu/dx;
  jj[1] = xv/dy;
  jj[2] = yu/dx;
  jj[3] = yv/dy;
}

// *** TileWarp ***

TileWarp::TileWarp()
{
  width_ = height_ = 0;
  err_ = 0;
  approx_ = 0;
  margin_ = 0;
  for (int ii=0; ii<6; ii++)
    affine_[ii] = 0;
}

// Sample the exact map at nn x nn nodes over the tile's DATA rectangle, then
// measure the mesh against it at every cell centre and every cell-edge
// midpoint - where bilinear interpolation is furthest from its nodes.
// Returns 0 if the map failed; err_ holds the largest error found.
int TileWarp::buildForward(ExactMap map, void* cd, int nn, double tol)
{
  fwd_.alloc(nn, nn);
  fwd_.x0 = 0;
  fwd_.y0 = 0;
  fwd_.dx = width_/(nn-1);
  fwd_.dy = height_/(nn-1);

  int cnt = nn*nn;
  vector<double> xx(cnt), yy(cnt);
  for (int jj=0; jj<nn; jj++)
    for (int ii=0; ii<nn; ii++) {
      xx[jj*nn+ii] = fwd_.x0 + ii*fwd_.dx;
      yy[jj*nn+ii] = fwd_.y0 + jj*fwd_.dy;
    }
  if (!map(cd, cnt, &xx[0], &yy[0], fwd_.px, fwd_.py))
    return 0;
  for (int ii=0; ii<cnt; ii++)
    if (!isfinite(fwd_.px[ii]) || !isfinite(fwd_.py[ii]))
      return 0;

  // check points: (2nn-1)^2 half-steps, skipping the nodes themselves
  int mm = 2*nn-1;
  vector<double> cx, cy;
  cx.reserve(mm*mm);
  cy.reserve(mm*mm);
  for (int jj=0; jj<mm; jj++)
    for (int ii=0; ii<mm; ii++) {
      if (!(ii&1) && !(jj&1))
	continue;
      cx.push_back(fwd_.x0 + ii*fwd_.dx/2);
      cy.push_back(fwd_.y0 + jj*fwd_.dy/2);
    }
  int nc = cx.size();
  vector<double> ex(nc), ey(nc);
  if (!map(cd, nc, &cx[0], &cy[0], &ex[0], &ey[0]))
    return 0;

  err_ = 0;
  for (int ii=0; ii<nc; ii++) {
    if (!isfinite(ex[ii]) || !isfinite(ey[ii]))
      return 0;
    double mx, my;
    fwd_.eval(cx[ii], cy[ii], &mx, &my);
    double ee = hypot(mx-ex[ii], my-ey[ii]);
    if (ee > err_)
      err_ = ee;
  }
  return 1;
}

// Least-squares affine DATA -> ref over the forward nodes, then margin_ =
// the largest distance between it and the exact (node) positions.
void TileWarp::fitAffine()
{
  // normal equations for [1 x y] against rx and ry
  double s[3][3];
  double bx[3], by[3];
  memset(s, 0, sizeof(s));
  memset(bx, 0, sizeof(bx));
  memset(by, 0, sizeof(by));
  for (int jj=0; jj<fwd_.ny; jj++)
    for (int ii=0; ii<fwd_.nx; ii++) {
      double v[3] = {1, fwd_.x0+ii*fwd_.dx, fwd_.y0+jj*fwd_.dy};
      int kk = jj*fwd_.nx+ii;
      for (int aa=0; aa<3; aa++) {
	for (int bb=0; bb<3; bb++)
	  s[aa][bb] += v[aa]*v[bb];
	bx[aa] += v[aa]*fwd_.px[kk];
	by[aa] += v[aa]*fwd_.py[kk];
      }
    }

  // 3x3 solve by Cramer's rule: well conditioned enough for a footprint
  // this size once x and y are in pixels
  double det =
    s[0][0]*(s[1][1]*s[2][2]-s[1][2]*s[2][1]) -
    s[0][1]*(s[1][0]*s[2][2]-s[1][2]*s[2][0]) +
    s[0][2]*(s[1][0]*s[2][1]-s[1][1]*s[2][0]);
  double* rhs[2] = {bx, by};
  for (int oo=0; oo<2; oo++) {
    double* b = rhs[oo];
    for (int cc=0; cc<3; cc++) {
      double m[3][3];
      memcpy(m, s, sizeof(m));
      for (int rr=0; rr<3; rr++)
	m[rr][cc] = b[rr];
      double dd =
	m[0][0]*(m[1][1]*m[2][2]-m[1][2]*m[2][1]) -
	m[0][1]*(m[1][0]*m[2][2]-m[1][2]*m[2][0]) +
	m[0][2]*(m[1][0]*m[2][1]-m[1][1]*m[2][0]);
      affine_[oo*3+cc] = dd/det;
    }
  }

  margin_ = 0;
  for (int jj=0; jj<fwd_.ny; jj++)
    for (int ii=0; ii<fwd_.nx; ii++) {
      double x = fwd_.x0+ii*fwd_.dx;
      double y = fwd_.y0+jj*fwd_.dy;
      int kk = jj*fwd_.nx+ii;
      double ax = affine_[0] + affine_[1]*x + affine_[2]*y;
      double ay = affine_[3] + affine_[4]*x + affine_[5]*y;
      double ee = hypot(ax-fwd_.px[kk], ay-fwd_.py[kk]);
      if (ee > margin_)
	margin_ = ee;
    }
}

// Newton's method on the forward mesh: the DATA point whose mesh image is
// (rx, ry), starting from the affine's inverse. Inverting the mesh rather
// than asking AST for the inverse map keeps the two grids consistent, and
// does not depend on the WCS having a usable inverse at all.
int TileWarp::invertPoint(double rx, double ry, double* ox, double* oy) const
{
  // affine inverse as the starting point
  double a = affine_[1], b = affine_[2], c = affine_[4], d = affine_[5];
  double det = a*d - b*c;
  if (det == 0)
    return 0;
  double tx = rx - affine_[0];
  double ty = ry - affine_[3];
  double x = ( d*tx - b*ty)/det;
  double y = (-c*tx + a*ty)/det;

  int done = 0;
  for (int it=0; it<30; it++) {
    double fx, fy;
    fwd_.eval(x, y, &fx, &fy);
    fx -= rx;
    fy -= ry;
    if (fabs(fx) < 1e-9 && fabs(fy) < 1e-9) {
      done = 1;
      break;
    }
    double jj[4];
    fwd_.jacobian(x, y, jj);
    double dj = jj[0]*jj[3] - jj[1]*jj[2];
    if (dj == 0 || !isfinite(dj))
      return 0;
    x -= ( jj[3]*fx - jj[1]*fy)/dj;
    y -= (-jj[2]*fx + jj[0]*fy)/dj;
  }
  if (!isfinite(x) || !isfinite(y))
    return 0;
  // 30 steps without meeting 1e-9: accept only a residual that is still
  // far below any tolerance in use, never just the last iterate
  if (!done) {
    double fx, fy;
    fwd_.eval(x, y, &fx, &fy);
    if (hypot(fx-rx, fy-ry) > 1e-6)
      return 0;
  }
  *ox = x;
  *oy = y;
  return 1;
}

// A few Newton steps on the forward mesh from (*ox, *oy), which is already
// close; left alone if they do not converge.
void TileWarp::refine(double rx, double ry, double* ox, double* oy) const
{
  double x = *ox, y = *oy;
  for (int it=0; it<4; it++) {
    double fx, fy;
    fwd_.eval(x, y, &fx, &fy);
    fx -= rx;
    fy -= ry;
    if (fabs(fx) < 1e-9 && fabs(fy) < 1e-9)
      break;
    double jj[4];
    fwd_.jacobian(x, y, jj);
    double dj = jj[0]*jj[3] - jj[1]*jj[2];
    if (dj == 0)
      return;
    x -= ( jj[3]*fx - jj[1]*fy)/dj;
    y -= (-jj[2]*fx + jj[0]*fy)/dj;
  }
  if (isfinite(x) && isfinite(y) && fabs(x-*ox) < 1 && fabs(y-*oy) < 1) {
    *ox = x;
    *oy = y;
  }
}

// The inverse grid covers the forward nodes' ref bounding box, plus a cell
// all round so a point just off the tile still lands on a mesh cell. Checked
// like the forward grid, at cell centres and edge midpoints, but only where
// the result lies on the tile: off the tile, nothing is drawn from it.
int TileWarp::buildInverse(int nn, double tol, ExactMap map, void* cd)
{
  double xmin=fwd_.px[0], xmax=xmin, ymin=fwd_.py[0], ymax=ymin;
  for (int ii=1; ii<fwd_.nx*fwd_.ny; ii++) {
    if (fwd_.px[ii]<xmin) xmin=fwd_.px[ii];
    if (fwd_.px[ii]>xmax) xmax=fwd_.px[ii];
    if (fwd_.py[ii]<ymin) ymin=fwd_.py[ii];
    if (fwd_.py[ii]>ymax) ymax=fwd_.py[ii];
  }
  double sx = (xmax-xmin)/(nn-3);
  double sy = (ymax-ymin)/(nn-3);

  inv_.alloc(nn, nn);
  inv_.x0 = xmin - sx;
  inv_.y0 = ymin - sy;
  inv_.dx = sx;
  inv_.dy = sy;
  for (int jj=0; jj<nn; jj++)
    for (int ii=0; ii<nn; ii++) {
      int kk = jj*nn+ii;
      if (!invertPoint(inv_.x0+ii*sx, inv_.y0+jj*sy, inv_.px+kk, inv_.py+kk))
	return -1;
    }

  // check: inverse mesh at the half-steps, mapped back by the exact map
  int mm = 2*nn-1;
  vector<double> rx, ry, dx, dy;
  for (int jj=0; jj<mm; jj++)
    for (int ii=0; ii<mm; ii++) {
      if (!(ii&1) && !(jj&1))
	continue;
      double x = inv_.x0 + ii*sx/2;
      double y = inv_.y0 + jj*sy/2;
      double ox, oy;
      inv_.eval(x, y, &ox, &oy);
      if (ox < -1 || ox > width_+1 || oy < -1 || oy > height_+1)
	continue;
      rx.push_back(x);
      ry.push_back(y);
      dx.push_back(ox);
      dy.push_back(oy);
    }
  int nc = rx.size();
  if (!nc)
    return -1;
  vector<double> ex(nc), ey(nc);
  if (!map(cd, nc, &dx[0], &dy[0], &ex[0], &ey[0]))
    return -1;
  for (int ii=0; ii<nc; ii++) {
    if (!isfinite(ex[ii]) || !isfinite(ey[ii]))
      continue;
    double ee = hypot(ex[ii]-rx[ii], ey[ii]-ry[ii]);
    if (ee > err_)
      err_ = ee;
  }
  return err_ <= tol ? 1 : 0;
}

TileWarp* TileWarp::build(ExactMap map, void* cd, double ww, double hh,
			  double tol, double* aff, int maxn, WarpStatus* status)
{
  if (aff)
    aff[6] = 0;
  if (status)
    *status = WARP_FAILED;
  if (ww < 2 || hh < 2 || tol <= 0)
    return NULL;

  TileWarp* rr = new TileWarp();
  rr->width_ = ww;
  rr->height_ = hh;

  // forward: 5, 9, 17, 33, 65 nodes per side, until it is within tol
  int nn = 5;
  for (;;) {
    if (!rr->buildForward(map, cd, nn, tol)) {
      delete rr;
      return NULL;
    }
    if (rr->err_ <= tol || 2*nn-1 > maxn)
      break;
    nn = 2*nn-1;
  }
  double ferr = rr->err_;

  // no warp needed: the footprint affine is already good enough
  rr->fitAffine();
  if (aff) {
    rr->affine(aff, aff+1, aff+2, aff+3, aff+4, aff+5);
    aff[6] = 1;
  }
  if (rr->margin_ <= tol) {
    delete rr;
    if (status)
      *status = WARP_NONE;
    return NULL;
  }

  // inverse: start a little denser than the forward grid, since its cells
  // also cover the bounding box's corners off the tile. A grid that could
  // not be completed (a node Newton could not invert) is never kept: its
  // remaining nodes would be uninitialised. Then there is no warp, and
  // the caller places the tile by the footprint affine alone.
  int ni = nn+2;
  int ok;
  for (;;) {
    rr->err_ = ferr;
    ok = rr->buildInverse(ni, tol, map, cd);
    if (ok < 0) {
      delete rr;
      return NULL;
    }
    if (ok || 2*ni-3 > maxn+2)
      break;
    ni = 2*ni-3;
  }

  rr->approx_ = rr->err_ > tol;
  if (status)
    *status = rr->approx_ ? WARP_APPROX : WARP_OK;
  return rr;
}

void TileWarp::affine(double* a, double* b, double* c, double* d,
		      double* e, double* f) const
{
  // rx = a0 + a1 x + a2 y; ry = a3 + a4 x + a5 y, as a row-vector matrix
  *a = affine_[1];
  *b = affine_[4];
  *c = affine_[2];
  *d = affine_[5];
  *e = affine_[0];
  *f = affine_[3];
}
