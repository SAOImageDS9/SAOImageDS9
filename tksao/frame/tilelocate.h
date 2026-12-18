// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#ifndef __tilelocate_h__
#define __tilelocate_h__

#include <math.h>
#include <string.h>
#include <vector>

#include "fitsimage.h"
#include "tilewarp.h"

// Finds which DATA pixel of one tile a point of some coordinate system
// (WIDGET, CANVAS, ...) lands on, for the per-pixel render loops. Gathered
// once per tile before the loop, so the loop itself only does arithmetic.
//
// Without a warp this is the tile's affine matrixToData(sys), as the render
// loops always did. A WCS mosaic tile with a warp (TileWarp,
// TODO_support_asdf_mosaics.md D-2) is located through its mesh instead:
// the affine first rejects points well clear of the tile (slack covers the
// affine's worst error), so only points near the tile pay for the mesh.

class TileLocator {
 public:
  FitsImage* ptr;
  FitsBound* params;
  long srcw;
  double ll, hh, diff;  // the tile's scale limits

 private:
  double mm[9];         // sys -> DATA, affine
  TileWarp* warp;
  double wm[9];         // sys -> the warp's ref
  double slack;         // DATA pixels

 public:
  TileLocator(FitsImage* pp, Coord::InternalSystem sys, FitsBound* bb)
  {
    ptr = pp;
    params = bb;
    srcw = pp->width();
    ll = pp->low();
    hh = pp->high();
    diff = hh - ll;
    memcpy(mm, pp->matrixToData(sys).mm(), sizeof(mm));
    warp = pp->warp();
    slack = 0;
    if (warp) {
      Matrix toWarp = pp->matrixToData(sys) * pp->dataToRef * pp->refToWarp();
      memcpy(wm, toWarp.mm(), sizeof(wm));
      slack = warp->margin()*sqrt(fabs(pp->refToData.det()))*1.5 + 2;
    }
    else
      memset(wm, 0, sizeof(wm));
  }

  // DATA coords of (ii,jj) in sys; 1 if they fall inside params.
  int locate(double ii, double jj, double* xx, double* yy) const
  {
    *xx = ii*mm[0] + jj*mm[3] + mm[6];
    *yy = ii*mm[1] + jj*mm[4] + mm[7];

    if (warp) {
      if (*xx < params->xmin-slack || *xx >= params->xmax+slack ||
	  *yy < params->ymin-slack || *yy >= params->ymax+slack)
	return 0;
      warp->toData(ii*wm[0] + jj*wm[3] + wm[6],
		   ii*wm[1] + jj*wm[4] + wm[7], xx, yy);
    }

    return *xx>=params->xmin && *xx<params->xmax &&
      *yy>=params->ymin && *yy<params->ymax;
  }
};

// One TileLocator per tile, first to last: cfits alone if the frame is
// not a mosaic. Hit-test them in order; the first hit wins, as before.
inline void tileLocators(std::vector<TileLocator>& tiles, FitsImage* cfits,
			 int mosaic, Coord::InternalSystem sys,
			 FrScale::SecMode secMode)
{
  tiles.clear();
  for (FitsImage* sptr = cfits; sptr; sptr = mosaic ? sptr->nextMosaic() : NULL)
    tiles.push_back(TileLocator(sptr, sys,
				sptr->getDataParams(secMode)));
}

#endif
