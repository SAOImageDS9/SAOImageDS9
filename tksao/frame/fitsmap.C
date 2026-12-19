// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#include "fitsimage.h"
#include "context.h"

// Map Point

// The 2-D maps go through refToImageV()/imageToRefV(), which honour a WCS
// mosaic tile's warp; without one they are the plain matrices. PHYSICAL,
// AMPLIFIER and DETECTOR are affine in IMAGE, so with a warp they are
// reached through it.

int FitsImage::mosaicOnTan()
{
  // tile 1 carries a warp only when the mosaic is drawn on the TAN grid,
  // and that holds from the first tile on, before a second one arrives
  FitsImage* ref = context_ ? context_->fits : NULL;
  return ref && ref->warp_ && context_->isWCSMosaic();
}

int FitsImage::mosaicHolds(const Vector& dd)
{
  FitsBound* pp = getDataParams(context_->secMode());
  return dd[0]>=pp->xmin && dd[0]<pp->xmax &&
    dd[1]>=pp->ymin && dd[1]<pp->ymax;
}

FitsImage* FitsImage::mosaicTileAtRef(const Vector& vv, Coord::CoordSystem sys)
{
  if (!mosaicOnTan() || mosaicHolds(refToDataV(vv)))
    return this;

  for (FitsImage* ptr = context_->cfits; ptr; ptr = ptr->nextMosaic())
    if (ptr != this && ptr->hasWCS(sys) && ptr->mosaicHolds(ptr->refToDataV(vv)))
      return ptr;

  return this;
}

// sky -> ref for a WCS system, through the tile that holds the sky point
// when this one does not (see mosaicOnTan())
Vector FitsImage::mosaicWcsToRef(const Vector& vv, Coord::CoordSystem sys,
				 Coord::SkyFrame sky)
{
  FitsImage* fits = this;
  Vector ii = fits->wcs2pix(vv, sys, sky);
  if (!fits->mosaicOnTan() || fits->mosaicHolds(ii*fits->imageToData))
    return fits->imageToRefV(ii);

  for (FitsImage* ptr = fits->context_->cfits; ptr; ptr = ptr->nextMosaic()) {
    if (ptr == fits || !ptr->hasWCS(sys))
      continue;
    Vector jj = ptr->wcs2pix(vv, sys, sky);
    if (ptr->mosaicHolds(jj*ptr->imageToData))
      return ptr->imageToRefV(jj);
  }

  return fits->imageToRefV(ii);
}

Vector FitsImage::mapFromRef(const Vector& vv, Coord::CoordSystem sys,
			     Coord::SkyFrame sky)
{
  switch (sys) {
  case Coord::IMAGE:
    return refToImageV(vv);
  case Coord::PHYSICAL:
    return warp_ ? refToImageV(vv) * imageToPhysical : vv * refToPhysical;
  case Coord::AMPLIFIER:
    return warp_ ? refToImageV(vv) * imageToAmplifier : vv * refToAmplifier;
  case Coord::DETECTOR:
    return warp_ ? refToImageV(vv) * imageToDetector : vv * refToDetector;
  default:
    if (hasWCS(sys)) {
      FitsImage* ptr = mosaicTileAtRef(vv, sys);
      return ptr->pix2wcs(ptr->refToImageV(vv), sys, sky);
    }
  }

  return Vector();
}      

VectorStr FitsImage::mapFromRef(const Vector& vv, Coord::CoordSystem sys,
				Coord::SkyFrame sky, Coord::SkyFormat format)
{
  switch (sys) {
  case Coord::IMAGE:
  case Coord::PHYSICAL:
  case Coord::AMPLIFIER:
  case Coord::DETECTOR:
    return VectorStr(mapFromRef(vv, sys, sky));
  default:
    if (hasWCS(sys)) {
      FitsImage* ptr = mosaicTileAtRef(vv, sys);
      return ptr->pix2wcs(ptr->refToImageV(vv), sys, sky, format);
    }
  }
  
  return VectorStr();
}

Vector3d FitsImage::mapFromRef(const Vector3d& vv, Coord::CoordSystem sys,
			       Coord::SkyFrame sky)
{
  switch (sys) {
  case Coord::IMAGE:
    return vv * refToImage3d;
  case Coord::PHYSICAL:
    return vv * refToPhysical3d;
  case Coord::AMPLIFIER:
    return vv * refToAmplifier3d;
  case Coord::DETECTOR:
    return vv * refToDetector3d;
  default:
    if (hasWCS(sys))
      return pix2wcs(vv * refToImage3d, sys, sky);
  }

  return Vector3d();
}

VectorStr3d FitsImage::mapFromRef(const Vector3d& vv, Coord::CoordSystem sys,
				  Coord::SkyFrame sky, Coord::SkyFormat format)
{
  switch (sys) {
  case Coord::IMAGE:
    return VectorStr3d(vv * refToImage3d);
  case Coord::PHYSICAL:
    return VectorStr3d(vv * refToPhysical3d);
  case Coord::AMPLIFIER:
    return VectorStr3d(vv * refToAmplifier3d);
  case Coord::DETECTOR:
    return VectorStr3d(vv * refToDetector3d);
  default:
    if (hasWCS(sys))
      return pix2wcs(vv * refToImage3d, sys, sky, format);
  }

  return VectorStr3d();
}

Vector FitsImage::mapToRef(const Vector& vv, Coord::CoordSystem sys,
			   Coord::SkyFrame sky)
{
  switch (sys) {
  case Coord::IMAGE:
    return imageToRefV(vv);
  case Coord::PHYSICAL:
    return warp_ ? imageToRefV(vv * physicalToImage) : vv * physicalToRef;
  case Coord::AMPLIFIER:
    return warp_ ? imageToRefV(vv * amplifierToImage) : vv * amplifierToRef;
  case Coord::DETECTOR:
    return warp_ ? imageToRefV(vv * detectorToImage) : vv * detectorToRef;
  default:
    if (hasWCS(sys))
      return mosaicWcsToRef(vv, sys, sky);
  }

  // special case for parsing regions files
  maperr =1;
  return Vector();
}

Vector3d FitsImage::mapToRef(const Vector3d& vv, Coord::CoordSystem sys,
			     Coord::SkyFrame sky)
{
  switch (sys) {
  case Coord::IMAGE:
    return vv * imageToRef3d;
  case Coord::PHYSICAL:
    return vv * imageToPhysical3d;
  case Coord::AMPLIFIER:
    return vv * imageToAmplifier3d;
  case Coord::DETECTOR:
    return vv * imageToDetector3d;
  default:
    if (hasWCS(sys))
      return wcs2pix(vv, sys, sky) * imageToRef3d;
  }

  return Vector3d();
}

void FitsImage::listFromRef(ostream& str, const Vector& vv,
			    Coord::CoordSystem sys, Coord::SkyFrame sky, 
			    Coord::SkyFormat format)
{
  switch (sys) {
  case Coord::IMAGE:
  case Coord::PHYSICAL:
  case Coord::DETECTOR:
  case Coord::AMPLIFIER:
    str << setprecision(context_->parent_->precLinear_) << mapFromRef(vv, sys);
    break;
  default:
    {
      // no wcs: list nothing
      if (!hasWCS(sys))
	break;

      // points that do not map to the sky (e.g. outside an AIT ellipse)
      // come back as NULL strings
      VectorStr rr = mapFromRef(vv,sys,sky,format);
      if (!rr[0] || !rr[1])
	rr = VectorStr("nan","nan");
      str << rr;
    }
    break;
  }
}

void FitsImage::listFromRef(ostream& str1, ostream& str2, const Vector& vv,
			    Coord::CoordSystem sys, Coord::SkyFrame sky, 
			    Coord::SkyFormat format)
{
  switch (sys) {
  case Coord::IMAGE:
  case Coord::PHYSICAL:
  case Coord::DETECTOR:
  case Coord::AMPLIFIER:
    {
      Vector rr = mapFromRef(vv, sys);
      str1 << setprecision(context_->parent_->precLinear_) << rr[0];
      str2 << setprecision(context_->parent_->precLinear_) << rr[1];
    }
    break;
  default:
    {
      if (!hasWCS(sys))
	break;

      VectorStr rr = mapFromRef(vv,sys,sky,format);
      str1 << (rr[0] ? rr[0] : "nan");
      str2 << (rr[1] ? rr[1] : "nan");
    }
  }
}

// A WCS mosaic tile writes and reads its IMAGE (PHYSICAL, ...) lengths and
// angles through the sky, the way the tile loaded on its own would: a
// region that lists as 20" at 30 deg in fk5 lists in a tile's image
// coordinates exactly as that tile alone lists the same fk5 region. The
// frame's ref is tile 1's (blocked) pixels, or the TAN grid built from
// them, so a ref length gains tile 1's pixel size over this tile's, and a
// ref angle tile 1's WCS rotation less this tile's. Returns 0 -- use
// refToImage as before -- for anything else: a single image, an IRAF
// mosaic, a tile without a celestial WCS, or one flipped against tile 1.
int FitsImage::wcsTileToImage(double* ratio, double* rot)
{
  if (!context_ || !context_->isMosaic() || !context_->isWCSMosaic())
    return 0;
  FitsImage* key = context_->fits;
  // the system the tiles were aligned in (mosaic wcsa ... places by wcsa)
  Coord::CoordSystem ws = context_->getMosaicSystem();
  if (!key || !hasWCSCel(ws) || !key->hasWCSCel(ws))
    return 0;
  if (getWCSOrientation(ws,Coord::FK5) != Coord::NORMAL ||
      key->getWCSOrientation(ws,Coord::FK5) != Coord::NORMAL)
    return 0;
  double s1 = key->getWCSSize(ws);
  double sk = getWCSSize(ws);
  if (!(s1>0) || !(sk>0))
    return 0;

  if (ratio)
    *ratio = s1/sk;
  if (rot)
    *rot = key->getWCSRotation(ws,Coord::FK5) -
      getWCSRotation(ws,Coord::FK5);
  return 1;
}

void FitsImage::boundFootprint(BBox& rr, int& first, FitsBound* params,
				 const Matrix& post)
{
  Vector cc[4] = {Vector(params->xmin,params->ymin),
		  Vector(params->xmax,params->ymin),
		  Vector(params->xmax,params->ymax),
		  Vector(params->xmin,params->ymax)};
  // the warp lands in ref; back through the affine part of dataToRef that
  // follows wcsToRef, so the point is in wcsToRef's output space
  Matrix mm = wcsToRef_ * post;
  Matrix back;
  if (warp_)
    back = dataToRef.invert() * mm;
  int nn = warp_ ? 16 : 1;
  for (int ii=0; ii<4; ii++) {
    Vector aa = cc[ii];
    Vector bb = cc[(ii+1)%4];
    for (int jj=0; jj<nn; jj++) {
      Vector dd = aa + (bb-aa)*(double(jj)/nn);
      Vector vv = warp_ ? dataToRefV(dd)*back : dd*mm;
      if (first) {
	rr = BBox(vv,vv);
	first = 0;
      }
      else
	rr.bound(vv);
    }
  }
}

// Map Length

Vector FitsImage::mapLen(const Vector& vv, const Matrix& mx)
{
  // imageToPhysical/Amplifier/Dector have no rotation, only scale/translation
  // just grap scale
  return vv*Scale(mx);

  // remove translation
  //  Vector tt = Vector() * mx;
  //  Matrix sr = mx * Translate(-tt);

  // remove rotation
  //  Vector rr = Vector(1,0) * sr;
  //  Matrix ss = sr * Rotate(rr.angle());

  // all that is left is Scaling
  //  return (vv*ss).abs();
}

double FitsImage::mapLenFromRef(double dd, Coord::CoordSystem sys,
				Coord::DistFormat dist)
{
  Vector rr = mapLenFromRef(Vector(0,dd),sys,dist);
  return rr[1];
}

Vector FitsImage::mapLenFromRef(const Vector& vv, Coord::CoordSystem sys,
				Coord::DistFormat dist)
{
  double ratio;
  if (sys>=Coord::IMAGE && sys<Coord::WCS && wcsTileToImage(&ratio,NULL)) {
    // ref lengths are tile 1's image lengths (blocking does not change
    // them), so ratio takes them to this tile's image lengths
    switch (sys) {
    case Coord::IMAGE:
      return vv*ratio;
    case Coord::PHYSICAL:
      return mapLen(vv*ratio,imageToPhysical);
    case Coord::AMPLIFIER:
      return mapLen(vv*ratio,imageToPhysical * physicalToAmplifier);
    case Coord::DETECTOR:
      return mapLen(vv*ratio,imageToPhysical * physicalToDetector);
    default:
      break;
    }
  }

  switch (sys) {
  case Coord::IMAGE:
    return mapLen(vv,refToImage);
  case Coord::PHYSICAL:
    return mapLen(vv,refToPhysical);
  case Coord::AMPLIFIER:
    return mapLen(vv,refToPhysical * physicalToAmplifier);
  case Coord::DETECTOR:
    return mapLen(vv,refToPhysical * physicalToDetector);
  default:
    if (hasWCS(sys)) {
      Vector out = vv*getWCSSize(sys);
      if (hasWCSCel(sys)) {
	switch (dist) {
	case Coord::DEGREE:
	  break;
	case Coord::ARCMIN:
	  out *= 60;
	  break;
	case Coord::ARCSEC:
	  out *=60*60;
	  break;
	}
      }
      return out;
    }
  }

  return Vector();
}

double FitsImage::mapLenToRef(double dd, Coord::CoordSystem sys, 
			      Coord::DistFormat dist)
{
  Vector rr = mapLenToRef(Vector(0,dd), sys, dist);
  return rr[1];
}

Vector FitsImage::mapLenToRef(const Vector& vv, Coord::CoordSystem sys,
			      Coord::DistFormat dist)
{
  double ratio;
  if (sys>=Coord::IMAGE && sys<Coord::WCS && wcsTileToImage(&ratio,NULL)) {
    switch (sys) {
    case Coord::IMAGE:
      return vv/ratio;
    case Coord::PHYSICAL:
      return mapLen(vv,physicalToImage)/ratio;
    case Coord::AMPLIFIER:
      return mapLen(vv,amplifierToPhysical * physicalToImage)/ratio;
    case Coord::DETECTOR:
      return mapLen(vv,detectorToPhysical * physicalToImage)/ratio;
    default:
      break;
    }
  }

  switch (sys) {
  case Coord::IMAGE:
    return mapLen(vv,imageToRef);
  case Coord::PHYSICAL:
    return mapLen(vv,physicalToRef);
  case Coord::AMPLIFIER:
    return mapLen(vv,amplifierToPhysical * physicalToRef);
  case Coord::DETECTOR:
    return mapLen(vv,detectorToPhysical * physicalToRef);
  default:
    if (hasWCS(sys)) {
      Vector out = vv/getWCSSize(sys);
      if (hasWCSCel(sys)) {
	switch (dist) {
	case Coord::DEGREE:
	  break;
	case Coord::ARCMIN:
	  out /= 60;
	  break;
	case Coord::ARCSEC:
	  out /= 60*60;
	  break;
	}
      }
      return out;
    }
  }

  return Vector();
}

void FitsImage::listLenFromRef(ostream& str, double dd,
			       Coord::CoordSystem sys, Coord::DistFormat dist)
{
  double out = mapLenFromRef(dd, sys, dist);

  switch (sys) {
  case Coord::IMAGE:
  case Coord::PHYSICAL:
  case Coord::DETECTOR:
  case Coord::AMPLIFIER:
    str << setprecision(context_->parent_->precLenLinear_) << out;
    break;
  default:
    if (hasWCS(sys)) {
      if (hasWCSCel(sys)) {
	switch (dist) {
	case Coord::DEGREE:
	  str << setprecision(context_->parent_->precLenDeg_);
	  break;
	case Coord::ARCMIN:
	  str << setprecision(context_->parent_->precArcmin_);
	  break;
	case Coord::ARCSEC:
	  str << setprecision(context_->parent_->precArcsec_);
	  break;
	}
	str << fixed << out;
	str.unsetf(ios_base::floatfield);
      }
      else
	str << setprecision(context_->parent_->precLenLinear_) << out;
    }
    else
      str << "0";
  }
}

void FitsImage::listLenFromRef(ostream& str, const Vector& vv,
			       Coord::CoordSystem sys, Coord::DistFormat dist)
{
  Vector out = mapLenFromRef(vv, sys, dist);

  switch (sys) {
  case Coord::IMAGE:
  case Coord::PHYSICAL:
  case Coord::DETECTOR:
  case Coord::AMPLIFIER:
    str << setprecision(context_->parent_->precLenLinear_) << out;
    break;
  default:
    if (hasWCS(sys)) {
      if (hasWCSCel(sys)) {
	switch (dist) {
	case Coord::DEGREE:
	  str << setprecision(context_->parent_->precLenDeg_);
	  break;
	case Coord::ARCMIN:
	  str << setprecision(context_->parent_->precArcmin_);
	  break;
	case Coord::ARCSEC:
	  str << setprecision(context_->parent_->precArcsec_);
	  break;
	}
	str << fixed << out;
	str.unsetf(ios_base::floatfield);
      }
      else
	str << setprecision(context_->parent_->precLenLinear_) << out;
    }
    else
      str << "0 0";
  }
}

void FitsImage::listLenFromRef(ostream& str1, ostream& str2,
			       const Vector& vv,
			       Coord::CoordSystem sys, Coord::DistFormat dist)
{
  Vector out = mapLenFromRef(vv, sys, dist);

  switch (sys) {
  case Coord::IMAGE:
  case Coord::PHYSICAL:
  case Coord::DETECTOR:
  case Coord::AMPLIFIER:
    str1 << setprecision(context_->parent_->precLenLinear_) << out[0];
    str2 << setprecision(context_->parent_->precLenLinear_) << out[1];
    break;
  default:
    if (hasWCS(sys)) {
      if (hasWCSCel(sys)) {
	switch (dist) {
	case Coord::DEGREE:
	  str1 << setprecision(context_->parent_->precLenDeg_);
	  str2 << setprecision(context_->parent_->precLenDeg_);
	  break;
	case Coord::ARCMIN:
	  str1 << setprecision(context_->parent_->precArcmin_);
	  str2 << setprecision(context_->parent_->precArcmin_);
	  break;
	case Coord::ARCSEC:
	  str1 << setprecision(context_->parent_->precArcsec_);
	  str2 << setprecision(context_->parent_->precArcsec_);
	  break;
	}
	str1 << fixed << out[0];
	str2 << fixed << out[1];
	str1.unsetf(ios_base::floatfield);
	str2.unsetf(ios_base::floatfield);
      }
      else {
	str1 << setprecision(context_->parent_->precLenLinear_) << out[0];
	str2 << setprecision(context_->parent_->precLenLinear_) << out[1];
      }
    }
    else {
      str1 << "0";
      str2 << "0";
    }
  }
}

// Map Distance

double FitsImage::mapDistFromRef(const Vector& vv1, const Vector& vv2, 
				 Coord::CoordSystem sys, Coord::DistFormat dist)
{
  switch (sys) {
  case Coord::IMAGE:
    {
      Vector v1 = vv1 * refToImage;
      Vector v2 = vv2 * refToImage;
      return (v2-v1).length();
    }
  case Coord::PHYSICAL:
    {
      Vector v1 = vv1 * refToPhysical;
      Vector v2 = vv2 * refToPhysical;
      return (v2-v1).length();
    }
  case Coord::AMPLIFIER:
    {
      Vector v1 = vv1 * refToPhysical * physicalToAmplifier;
      Vector v2 = vv2 * refToPhysical * physicalToAmplifier;
      return (v2-v1).length();
    }
  case Coord::DETECTOR:
    {
      Vector v1 = vv1 * refToPhysical * physicalToDetector;
      Vector v2 = vv2 * refToPhysical * physicalToDetector;
      return (v2-v1).length();
    }
  default:
    if (hasWCS(sys)) {
      Vector v1 = pix2wcs(vv1 * refToImage, sys, Coord::ICRS);
      Vector v2 = pix2wcs(vv2 * refToImage, sys, Coord::ICRS);

      double rr = getWCSDist(v1,v2,sys);
      if (hasWCSCel(sys)) {
	switch (dist) {
	case Coord::DEGREE:
	  break;
	case Coord::ARCMIN:
	  rr *= 60;
	  break;
	case Coord::ARCSEC:
	  rr *= 60*60;
	  break;
	}
      }
      return rr;
    }
  }

  return 0;
}

void FitsImage::listDistFromRef(ostream& str,
				const Vector& vv1, const Vector& vv2,
				Coord::CoordSystem sys, Coord::DistFormat dist)
{
  double out = mapDistFromRef(vv1, vv2, sys, dist);

  switch (sys) {
  case Coord::IMAGE:
  case Coord::PHYSICAL:
  case Coord::DETECTOR:
  case Coord::AMPLIFIER:
    str << setprecision(context_->parent_->precLenLinear_) << out;
    break;
  default:
    if (hasWCS(sys)) {
      if (hasWCSCel(sys)) {
	switch (dist) {
	case Coord::DEGREE:
	  str << setprecision(context_->parent_->precLenDeg_);
	  break;	case Coord::ARCMIN:
	  str << setprecision(context_->parent_->precArcmin_);
	  break;
	case Coord::ARCSEC:
	  str << setprecision(context_->parent_->precArcsec_);
	  break;
	}
	str << fixed << out;
	str.unsetf(ios_base::floatfield);
      }
      else
	str << setprecision(context_->parent_->precLenLinear_) << out;
    }
    else
      str << "0 0";
  }
}
