// Copyright (C) 1999-2021
// Smithsonian Astrophysical Observatory, Cambridge, MA, USA
// For conditions of distribution and use, see copyright notice in "copyright"

#ifndef __fitsmask_h__
#define __fitsmask_h__

#include "vector.h"

class Base;
class Context;

class FitsMask {
 public:
  enum MaskType {ZERO, NONZERO, NaN, NONNaN, RANGE, LOGICALAND};

  static unsigned long long toBits(double);
  enum MaskBlend {
    SOURCE, MULTIPLY, SCREEN, OVERLAY, DARKEN, LIGHTEN,
    COLOR_DODGE, COLOR_BURN, HARD_LIGHT, SOFT_LIGHT,
    DIFFERENCE, EXCLUSION, HUE, SATURATION, COLOR, LUMINOSITY
  };

  static void blendRGB(const unsigned char*, const unsigned char*,
		       unsigned char*, MaskBlend);
  static const char* blendName(MaskBlend);

 private:
  Context* context_;
  Matrix mm_;

  char* colorName_;

  MaskType mark_;
  double low_;
  double high_;
  unsigned long long bits_; // LOGICALAND: marked if (value & bits_)
  int view_;

 protected:
  FitsMask* previous_;
  FitsMask* next_;

 public:
  FitsMask(Base*, char*, MaskType, double, double, unsigned long long);
  virtual ~FitsMask();

  Context* context() {return context_;}
  Matrix& mm() {return mm_;}
  char* colorName() {return colorName_;}
  MaskType mark() {return mark_;}
  double low() {return low_;}
  double high() {return high_;}
  unsigned long long bits() {return bits_;}
  int view() {return view_;}

  void setColorName(const char*);
  void setMark(MaskType mm) {mark_ = mm;}
  void setRange(double ll, double hh) {low_ = ll; high_ = hh;}
  void setBits(unsigned long long bb) {bits_ = bb;}
  void setView(int vv) {view_ = vv;}

  FitsMask* previous() {return previous_;}
  void setPrevious(FitsMask* m) {previous_ = m;}
  FitsMask* next() {return next_;}
  void setNext(FitsMask* m) {next_ = m;}
};

#endif
