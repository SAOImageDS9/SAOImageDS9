// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#ifndef __tilewarp_h__
#define __tilewarp_h__

#include <math.h>
#include "vector.h"

// Largest factor by which the 2x2 linear part of mm stretches a length
// (its largest singular value). sqrt(|det|) is the mean scale and
// undercounts along the long axis of an anisotropic or sheared map.
inline double matrixMaxScale(Matrix mm)
{
  double a = mm.matrix(0,0), b = mm.matrix(0,1);
  double c = mm.matrix(1,0), d = mm.matrix(1,1);
  double ss = a*a+b*b+c*c+d*d;
  double dd = a*d-b*c;
  double qq = ss*ss-4*dd*dd;
  if (qq<0)
    qq = 0;
  return sqrt((ss+sqrt(qq))/2);
}

// A WCS mosaic tile's exact placement in the mosaic's reference frame,
// for when one affine matrix (FitsImage::wcsToRef_) is not good enough -
// a tile with real distortion (Roman GWCS polynomials, SIP, TPV) drifts
// tens of pixels from its centre-fitted affine at the edges
// (TODO_support_asdf_mosaics.md D-0, D-2).
//
// Two regular node grids, each node holding the exact mapped position, with
// bilinear interpolation in between: a mesh, so it is continuous across
// cell edges. The forward grid covers the tile's DATA rectangle and gives
// ref coords; the inverse grid covers the tile's ref bounding box and gives
// DATA coords. The node count comes from a tolerance, checked against the
// exact map between nodes.
//
// "ref" here is the ref frame before FitsImage's rgbToRef, i.e. what
// wcsToRef_ maps DATA coords to.

class TileWarp {
 public:
  // The exact DATA -> ref map, batched: maps nn points (x[i], y[i]) into
  // (ox[i], oy[i]). Returns 0 on failure; a point it cannot map is set to
  // a non-finite value.
  typedef int (*ExactMap)(void* cd, int nn, const double* x, const double* y,
			  double* ox, double* oy);

 private:
  struct Grid {
    double x0, y0;   // first node
    double dx, dy;   // node spacing
    int nx, ny;      // nodes per side
    double* px;      // mapped x of each node, row major (ny rows of nx)
    double* py;

    Grid() : x0(0), y0(0), dx(1), dy(1), nx(0), ny(0), px(0), py(0) {}
    ~Grid() {delete [] px; delete [] py;}
    void alloc(int ww, int hh);
    void eval(double x, double y, double* ox, double* oy) const;
    int holds(double x, double y) const {
      return x>=x0 && y>=y0 && x<=x0+(nx-1)*dx && y<=y0+(ny-1)*dy;
    }
    // partial derivatives of the bilinear interpolant at (x, y)
    void jacobian(double x, double y, double jj[4]) const;
  };

  Grid fwd_;
  Grid inv_;
  double width_, height_;   // tile DATA size
  double err_;              // max |mesh - exact| found while checking, ref px
  int approx_;              // 1 if err_ is above tol: the size cap was hit
  double margin_;           // max |exact - affine| over the tile, ref px
  double affine_[6];        // footprint least-squares fit, DATA -> ref:
                            // rx = a0 + a1 x + a2 y; ry = a3 + a4 x + a5 y

  int buildForward(ExactMap, void*, int nn, double tol);
  // 1 within tol, 0 complete but above tol, -1 not built (a node could
  // not be inverted, or nothing to check): the grid must not be used
  int buildInverse(int nn, double tol, ExactMap, void*);
  int invertPoint(double rx, double ry, double* dx, double* dy) const;
  void refine(double rx, double ry, double* dx, double* dy) const;
  void fitAffine();

 public:
  TileWarp();

  // Build a warp for a tile of DATA size ww x hh. Returns NULL if the
  // footprint affine already places the whole tile within tol ref pixels
  // (no warp needed), or if the map cannot be sampled. maxn caps the
  // nodes per side. If aff is given, it gets the footprint affine in
  // affine()'s order (a..f) whenever the map could be sampled, warp or
  // not, and aff[6] is set to 1 (0 if it could not).
  //
  // *status, if given, says how it went: WARP_NONE no warp needed, WARP_OK a warp
  // within tol, WARP_APPROX a warp kept although the size cap was reached above
  // tol (error() says by how much), WARP_FAILED the map could be sampled but no
  // usable warp built - the caller falls back to the footprint affine.
  enum WarpStatus {WARP_NONE, WARP_OK, WARP_APPROX, WARP_FAILED};
  static TileWarp* build(ExactMap fwd, void* cd, double ww, double hh,
			 double tol, double* aff =NULL, int maxn =65,
			 WarpStatus* status =NULL);

  Vector toRef(const Vector& data) const {
    double x, y;
    fwd_.eval(data[0], data[1], &x, &y);
    return Vector(x, y);
  }
  // single points: the grid's answer polished by Newton on the forward
  // mesh, so toData(toRef(d)) == d to ~1e-9 px
  Vector toData(const Vector& ref) const {
    double x, y;
    toData(ref[0], ref[1], &x, &y);
    refine(ref[0], ref[1], &x, &y);
    return Vector(x, y);
  }
  // the same, unboxed, for render loops. Beyond the inverse grid (far off
  // the tile) the forward mesh is inverted exactly instead, so toRef and
  // toData stay each other's inverse there too.
  void toData(double rx, double ry, double* dx, double* dy) const {
    if (inv_.holds(rx, ry) || !invertPoint(rx, ry, dx, dy))
      inv_.eval(rx, ry, dx, dy);
  }

  // DATA -> ref footprint affine, as a row-vector Matrix argument list:
  // Matrix(a, b, c, d, e, f) with x' = a x + c y + e, y' = b x + d y + f
  void affine(double* a, double* b, double* c, double* d,
	      double* e, double* f) const;
  double margin() const {return margin_;}
  double error() const {return err_;}
  int approximate() const {return approx_;}
  int nodes() const {return fwd_.nx;}
};

#endif
