/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.3"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 1

/* Using locations.  */
#define YYLSP_NEEDED 0

/* Substitute the variable and function names.  */
#define yyparse frparse
#define yylex   frlex
#define yyerror frerror
#define yylval  frlval
#define yychar  frchar
#define yydebug frdebug
#define yynerrs frnerrs


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     REAL = 258,
     INT = 259,
     STRING = 260,
     ANGDEGREE = 261,
     ANGRADIAN = 262,
     SEXSTR = 263,
     HMSSTR = 264,
     DMSSTR = 265,
     ABOUT_ = 266,
     AIP_ = 267,
     ALLOC_ = 268,
     ALLOCGZ_ = 269,
     ALIGN_ = 270,
     ALL_ = 271,
     ALT_ = 272,
     AMBIENT_ = 273,
     AMPLIFIER_ = 274,
     ANALYSIS_ = 275,
     ANGLE_ = 276,
     ANNULUS_ = 277,
     APPEND_ = 278,
     ARCMIN_ = 279,
     ARCSEC_ = 280,
     ARRAY_ = 281,
     ARROW_ = 282,
     AREA_ = 283,
     ASDF_ = 284,
     ASINH_ = 285,
     AST_ = 286,
     AUTO_ = 287,
     AUX_ = 288,
     AVERAGE_ = 289,
     AXES_ = 290,
     AZIMUTH_ = 291,
     B1950_ = 292,
     BACK_ = 293,
     BACKGROUND_ = 294,
     BAR_ = 295,
     BASE_ = 296,
     BBOX_ = 297,
     BEGIN_ = 298,
     BG_ = 299,
     BIG_ = 300,
     BIGENDIAN_ = 301,
     BIN_ = 302,
     BITPIX_ = 303,
     BLEND_ = 304,
     BLOCK_ = 305,
     BORDER_ = 306,
     BOTTOM_ = 307,
     BOX_ = 308,
     BOXANNULUS_ = 309,
     BOXCAR_ = 310,
     BOXCIRCLE_ = 311,
     BPANDA_ = 312,
     BUFFER_ = 313,
     BW_ = 314,
     CALLBACK_ = 315,
     CANVAS_ = 316,
     CATALOG_ = 317,
     CELESTIAL_ = 318,
     CENTER_ = 319,
     CENTROID_ = 320,
     CHANNEL_ = 321,
     CHEVRON_ = 322,
     CIRCLE_ = 323,
     CIAO_ = 324,
     CLEAR_ = 325,
     CLIP_ = 326,
     COLOR_ = 327,
     COLORBURN_ = 328,
     COLORDODGE_ = 329,
     COLORBAR_ = 330,
     COLORMAP_ = 331,
     COLORSCALE_ = 332,
     COLORSPACE_ = 333,
     COLS_ = 334,
     COLUMN_ = 335,
     COMMAND_ = 336,
     COMPASS_ = 337,
     COMPOSITE_ = 338,
     COMPRESS_ = 339,
     CONTOUR_ = 340,
     CONTRAST_ = 341,
     COORDINATES_ = 342,
     COPY_ = 343,
     COUNT_ = 344,
     CPANDA_ = 345,
     CREATE_ = 346,
     CROP_ = 347,
     CROSS_ = 348,
     CROSSHAIR_ = 349,
     CUBE_ = 350,
     CURSOR_ = 351,
     CUT_ = 352,
     CMYK_ = 353,
     DARKEN_ = 354,
     DASH_ = 355,
     DASHLIST_ = 356,
     DATA_ = 357,
     DATAMIN_ = 358,
     DATASEC_ = 359,
     DEBUG_ = 360,
     DEGREES_ = 361,
     DEFAULT_ = 362,
     DELETE_ = 363,
     DEPTH_ = 364,
     DETECTOR_ = 365,
     DIAMOND_ = 366,
     DIFFERENCE_ = 367,
     DIM_ = 368,
     DOWN_ = 369,
     DS9_ = 370,
     EDIT_ = 371,
     ECLIPTIC_ = 372,
     ELEVATION_ = 373,
     ELLIPTIC_ = 374,
     ELLIPSE_ = 375,
     ELLIPSEANNULUS_ = 376,
     END_ = 377,
     ENVI_ = 378,
     EPANDA_ = 379,
     EPSILON_ = 380,
     EQUATORIAL_ = 381,
     ERASE_ = 382,
     EXCLUSION_ = 383,
     EXT_ = 384,
     FADE_ = 385,
     FACTOR_ = 386,
     FALSE_ = 387,
     FILE_ = 388,
     FILL_ = 389,
     FILTER_ = 390,
     FIRST_ = 391,
     FIP_ = 392,
     FIT_ = 393,
     FITS_ = 394,
     FITSY_ = 395,
     FIXED_ = 396,
     FK4_ = 397,
     FK5_ = 398,
     FONT_ = 399,
     FORMAT_ = 400,
     FOOTPRINT_ = 401,
     FROM_ = 402,
     FRONT_ = 403,
     FULL_ = 404,
     FUNCTION_ = 405,
     GALACTIC_ = 406,
     GAUSSIAN_ = 407,
     GET_ = 408,
     GHS_ = 409,
     GLOBAL_ = 410,
     GLYPH_ = 411,
     GRAPHICS_ = 412,
     GRAY_ = 413,
     GRID_ = 414,
     GZ_ = 415,
     HANDLE_ = 416,
     HARDLIGHT_ = 417,
     HAS_ = 418,
     HEAD_ = 419,
     HEADER_ = 420,
     HEIGHT_ = 421,
     HIDE_ = 422,
     HIGHLITE_ = 423,
     HISTEQU_ = 424,
     HISTOGRAM_ = 425,
     HORIZONTAL_ = 426,
     HUE_ = 427,
     HSV_ = 428,
     HLS_ = 429,
     ICRS_ = 430,
     ID_ = 431,
     IIS_ = 432,
     IMAGE_ = 433,
     INCLUDE_ = 434,
     INCR_ = 435,
     INFO_ = 436,
     ITERATION_ = 437,
     IRAF_ = 438,
     IRAFMIN_ = 439,
     J2000_ = 440,
     KEY_ = 441,
     KEYWORD_ = 442,
     LABEL_ = 443,
     LAYER_ = 444,
     LAYERNO_ = 445,
     LAST_ = 446,
     LENGTH_ = 447,
     LEVEL_ = 448,
     LIGHTEN_ = 449,
     LITTLE_ = 450,
     LITTLEENDIAN_ = 451,
     LINE_ = 452,
     LINEAR_ = 453,
     LIST_ = 454,
     LOAD_ = 455,
     LOCAL_ = 456,
     LOG_ = 457,
     LUMINOSITY_ = 458,
     MACOSX_ = 459,
     MAGNIFIER_ = 460,
     MATCH_ = 461,
     MAP_ = 462,
     MARK_ = 463,
     MARKER_ = 464,
     MASK_ = 465,
     MEDIAN_ = 466,
     MESSAGE_ = 467,
     METHOD_ = 468,
     MINMAX_ = 469,
     MINOR_ = 470,
     MIP_ = 471,
     MMAP_ = 472,
     MMAPINCR_ = 473,
     MOSAIC_ = 474,
     MODE_ = 475,
     MOTION_ = 476,
     MULTICOLOR_ = 477,
     MULTIPLY_ = 478,
     MOVE_ = 479,
     NAME_ = 480,
     NAN_ = 481,
     NATIVE_ = 482,
     NAXES_ = 483,
     NEW_ = 484,
     NEXT_ = 485,
     NO_ = 486,
     NONE_ = 487,
     NORMAL_ = 488,
     NONNAN_ = 489,
     NONZERO_ = 490,
     NOW_ = 491,
     NRRD_ = 492,
     NUMBER_ = 493,
     OBJECT_ = 494,
     OFF_ = 495,
     ON_ = 496,
     ONLY_ = 497,
     OPENARROW_ = 498,
     OPENBOX_ = 499,
     OPENCIRCLE_ = 500,
     OPENTRIANGLE_ = 501,
     OPTION_ = 502,
     ORIENT_ = 503,
     OVERLAY_ = 504,
     PAN_ = 505,
     PANNER_ = 506,
     PARSER_ = 507,
     PASTE_ = 508,
     PERF_ = 509,
     PHOTO_ = 510,
     PHYSICAL_ = 511,
     PIXEL_ = 512,
     PLOT2D_ = 513,
     PLOT3D_ = 514,
     POINT_ = 515,
     POINTER_ = 516,
     POLYGON_ = 517,
     POSTSCRIPT_ = 518,
     POW_ = 519,
     PRECISION_ = 520,
     PRINT_ = 521,
     PRESERVE_ = 522,
     PROJECTION_ = 523,
     PROPERTY_ = 524,
     PUBLICATION_ = 525,
     PROS_ = 526,
     QUERY_ = 527,
     RADIAL_ = 528,
     RADIUS_ = 529,
     RANGE_ = 530,
     REGION_ = 531,
     REPLACE_ = 532,
     RESAMPLE_ = 533,
     RESCAN_ = 534,
     RESET_ = 535,
     RESOLUTION_ = 536,
     REVEAL_ = 537,
     RGB_ = 538,
     ROOT_ = 539,
     ROTATE_ = 540,
     RULER_ = 541,
     SAMPLE_ = 542,
     SAOIMAGE_ = 543,
     SAOTNG_ = 544,
     SAVE_ = 545,
     SATURATION_ = 546,
     SCALE_ = 547,
     SCAN_ = 548,
     SCIENTIFIC_ = 549,
     SCOPE_ = 550,
     SCREEN_ = 551,
     SEGMENT_ = 552,
     SELECT_ = 553,
     SET_ = 554,
     SEXAGESIMAL_ = 555,
     SHAPE_ = 556,
     SHADE_ = 557,
     SHARED_ = 558,
     SHIFT_ = 559,
     SHMID_ = 560,
     SHOW_ = 561,
     SIGMA_ = 562,
     SINH_ = 563,
     SIZE_ = 564,
     SLICE_ = 565,
     SMMAP_ = 566,
     SMOOTH_ = 567,
     SOFTLIGHT_ = 568,
     SOCKET_ = 569,
     SOCKETGZ_ = 570,
     SOURCE_ = 571,
     SQRT_ = 572,
     SQUARED_ = 573,
     SSHARED_ = 574,
     STATS_ = 575,
     STATUS_ = 576,
     STRENGTH_ = 577,
     STYLE_ = 578,
     SUM_ = 579,
     SYNC_ = 580,
     SYSTEM_ = 581,
     TABLE_ = 582,
     TAG_ = 583,
     TEMPLATE_ = 584,
     TEXT_ = 585,
     THREADS_ = 586,
     TIFF_ = 587,
     THREED_ = 588,
     THRESHOLD_ = 589,
     THICK_ = 590,
     TOP_ = 591,
     TRANSPARENCY_ = 592,
     TRIANGLE_ = 593,
     TO_ = 594,
     TOGGLE_ = 595,
     TOPHAT_ = 596,
     TRUE_ = 597,
     TYPE_ = 598,
     UNDO_ = 599,
     UNHIGHLITE_ = 600,
     UNLOAD_ = 601,
     UNSELECT_ = 602,
     UPDATE_ = 603,
     UP_ = 604,
     USER_ = 605,
     VALUE_ = 606,
     VAR_ = 607,
     VIEW_ = 608,
     VECTOR_ = 609,
     VERSION_ = 610,
     VERTEX_ = 611,
     VERTICAL_ = 612,
     WARP_ = 613,
     WCS_ = 614,
     WCSA_ = 615,
     WCSB_ = 616,
     WCSC_ = 617,
     WCSD_ = 618,
     WCSE_ = 619,
     WCSF_ = 620,
     WCSG_ = 621,
     WCSH_ = 622,
     WCSI_ = 623,
     WCSJ_ = 624,
     WCSK_ = 625,
     WCSL_ = 626,
     WCSM_ = 627,
     WCSN_ = 628,
     WCSO_ = 629,
     WCSP_ = 630,
     WCSQ_ = 631,
     WCSR_ = 632,
     WCSS_ = 633,
     WCST_ = 634,
     WCSU_ = 635,
     WCSV_ = 636,
     WCSW_ = 637,
     WCSX_ = 638,
     WCSY_ = 639,
     WCSZ_ = 640,
     WCS0_ = 641,
     WFPC2_ = 642,
     WIDTH_ = 643,
     WIN32_ = 644,
     XISF_ = 645,
     XML_ = 646,
     XY_ = 647,
     YES_ = 648,
     ZERO_ = 649,
     ZMAX_ = 650,
     ZSCALE_ = 651,
     PIXMASK_ = 652,
     ZOOM_ = 653,
     FIELDS_ = 654
   };
#endif
/* Tokens.  */
#define REAL 258
#define INT 259
#define STRING 260
#define ANGDEGREE 261
#define ANGRADIAN 262
#define SEXSTR 263
#define HMSSTR 264
#define DMSSTR 265
#define ABOUT_ 266
#define AIP_ 267
#define ALLOC_ 268
#define ALLOCGZ_ 269
#define ALIGN_ 270
#define ALL_ 271
#define ALT_ 272
#define AMBIENT_ 273
#define AMPLIFIER_ 274
#define ANALYSIS_ 275
#define ANGLE_ 276
#define ANNULUS_ 277
#define APPEND_ 278
#define ARCMIN_ 279
#define ARCSEC_ 280
#define ARRAY_ 281
#define ARROW_ 282
#define AREA_ 283
#define ASDF_ 284
#define ASINH_ 285
#define AST_ 286
#define AUTO_ 287
#define AUX_ 288
#define AVERAGE_ 289
#define AXES_ 290
#define AZIMUTH_ 291
#define B1950_ 292
#define BACK_ 293
#define BACKGROUND_ 294
#define BAR_ 295
#define BASE_ 296
#define BBOX_ 297
#define BEGIN_ 298
#define BG_ 299
#define BIG_ 300
#define BIGENDIAN_ 301
#define BIN_ 302
#define BITPIX_ 303
#define BLEND_ 304
#define BLOCK_ 305
#define BORDER_ 306
#define BOTTOM_ 307
#define BOX_ 308
#define BOXANNULUS_ 309
#define BOXCAR_ 310
#define BOXCIRCLE_ 311
#define BPANDA_ 312
#define BUFFER_ 313
#define BW_ 314
#define CALLBACK_ 315
#define CANVAS_ 316
#define CATALOG_ 317
#define CELESTIAL_ 318
#define CENTER_ 319
#define CENTROID_ 320
#define CHANNEL_ 321
#define CHEVRON_ 322
#define CIRCLE_ 323
#define CIAO_ 324
#define CLEAR_ 325
#define CLIP_ 326
#define COLOR_ 327
#define COLORBURN_ 328
#define COLORDODGE_ 329
#define COLORBAR_ 330
#define COLORMAP_ 331
#define COLORSCALE_ 332
#define COLORSPACE_ 333
#define COLS_ 334
#define COLUMN_ 335
#define COMMAND_ 336
#define COMPASS_ 337
#define COMPOSITE_ 338
#define COMPRESS_ 339
#define CONTOUR_ 340
#define CONTRAST_ 341
#define COORDINATES_ 342
#define COPY_ 343
#define COUNT_ 344
#define CPANDA_ 345
#define CREATE_ 346
#define CROP_ 347
#define CROSS_ 348
#define CROSSHAIR_ 349
#define CUBE_ 350
#define CURSOR_ 351
#define CUT_ 352
#define CMYK_ 353
#define DARKEN_ 354
#define DASH_ 355
#define DASHLIST_ 356
#define DATA_ 357
#define DATAMIN_ 358
#define DATASEC_ 359
#define DEBUG_ 360
#define DEGREES_ 361
#define DEFAULT_ 362
#define DELETE_ 363
#define DEPTH_ 364
#define DETECTOR_ 365
#define DIAMOND_ 366
#define DIFFERENCE_ 367
#define DIM_ 368
#define DOWN_ 369
#define DS9_ 370
#define EDIT_ 371
#define ECLIPTIC_ 372
#define ELEVATION_ 373
#define ELLIPTIC_ 374
#define ELLIPSE_ 375
#define ELLIPSEANNULUS_ 376
#define END_ 377
#define ENVI_ 378
#define EPANDA_ 379
#define EPSILON_ 380
#define EQUATORIAL_ 381
#define ERASE_ 382
#define EXCLUSION_ 383
#define EXT_ 384
#define FADE_ 385
#define FACTOR_ 386
#define FALSE_ 387
#define FILE_ 388
#define FILL_ 389
#define FILTER_ 390
#define FIRST_ 391
#define FIP_ 392
#define FIT_ 393
#define FITS_ 394
#define FITSY_ 395
#define FIXED_ 396
#define FK4_ 397
#define FK5_ 398
#define FONT_ 399
#define FORMAT_ 400
#define FOOTPRINT_ 401
#define FROM_ 402
#define FRONT_ 403
#define FULL_ 404
#define FUNCTION_ 405
#define GALACTIC_ 406
#define GAUSSIAN_ 407
#define GET_ 408
#define GHS_ 409
#define GLOBAL_ 410
#define GLYPH_ 411
#define GRAPHICS_ 412
#define GRAY_ 413
#define GRID_ 414
#define GZ_ 415
#define HANDLE_ 416
#define HARDLIGHT_ 417
#define HAS_ 418
#define HEAD_ 419
#define HEADER_ 420
#define HEIGHT_ 421
#define HIDE_ 422
#define HIGHLITE_ 423
#define HISTEQU_ 424
#define HISTOGRAM_ 425
#define HORIZONTAL_ 426
#define HUE_ 427
#define HSV_ 428
#define HLS_ 429
#define ICRS_ 430
#define ID_ 431
#define IIS_ 432
#define IMAGE_ 433
#define INCLUDE_ 434
#define INCR_ 435
#define INFO_ 436
#define ITERATION_ 437
#define IRAF_ 438
#define IRAFMIN_ 439
#define J2000_ 440
#define KEY_ 441
#define KEYWORD_ 442
#define LABEL_ 443
#define LAYER_ 444
#define LAYERNO_ 445
#define LAST_ 446
#define LENGTH_ 447
#define LEVEL_ 448
#define LIGHTEN_ 449
#define LITTLE_ 450
#define LITTLEENDIAN_ 451
#define LINE_ 452
#define LINEAR_ 453
#define LIST_ 454
#define LOAD_ 455
#define LOCAL_ 456
#define LOG_ 457
#define LUMINOSITY_ 458
#define MACOSX_ 459
#define MAGNIFIER_ 460
#define MATCH_ 461
#define MAP_ 462
#define MARK_ 463
#define MARKER_ 464
#define MASK_ 465
#define MEDIAN_ 466
#define MESSAGE_ 467
#define METHOD_ 468
#define MINMAX_ 469
#define MINOR_ 470
#define MIP_ 471
#define MMAP_ 472
#define MMAPINCR_ 473
#define MOSAIC_ 474
#define MODE_ 475
#define MOTION_ 476
#define MULTICOLOR_ 477
#define MULTIPLY_ 478
#define MOVE_ 479
#define NAME_ 480
#define NAN_ 481
#define NATIVE_ 482
#define NAXES_ 483
#define NEW_ 484
#define NEXT_ 485
#define NO_ 486
#define NONE_ 487
#define NORMAL_ 488
#define NONNAN_ 489
#define NONZERO_ 490
#define NOW_ 491
#define NRRD_ 492
#define NUMBER_ 493
#define OBJECT_ 494
#define OFF_ 495
#define ON_ 496
#define ONLY_ 497
#define OPENARROW_ 498
#define OPENBOX_ 499
#define OPENCIRCLE_ 500
#define OPENTRIANGLE_ 501
#define OPTION_ 502
#define ORIENT_ 503
#define OVERLAY_ 504
#define PAN_ 505
#define PANNER_ 506
#define PARSER_ 507
#define PASTE_ 508
#define PERF_ 509
#define PHOTO_ 510
#define PHYSICAL_ 511
#define PIXEL_ 512
#define PLOT2D_ 513
#define PLOT3D_ 514
#define POINT_ 515
#define POINTER_ 516
#define POLYGON_ 517
#define POSTSCRIPT_ 518
#define POW_ 519
#define PRECISION_ 520
#define PRINT_ 521
#define PRESERVE_ 522
#define PROJECTION_ 523
#define PROPERTY_ 524
#define PUBLICATION_ 525
#define PROS_ 526
#define QUERY_ 527
#define RADIAL_ 528
#define RADIUS_ 529
#define RANGE_ 530
#define REGION_ 531
#define REPLACE_ 532
#define RESAMPLE_ 533
#define RESCAN_ 534
#define RESET_ 535
#define RESOLUTION_ 536
#define REVEAL_ 537
#define RGB_ 538
#define ROOT_ 539
#define ROTATE_ 540
#define RULER_ 541
#define SAMPLE_ 542
#define SAOIMAGE_ 543
#define SAOTNG_ 544
#define SAVE_ 545
#define SATURATION_ 546
#define SCALE_ 547
#define SCAN_ 548
#define SCIENTIFIC_ 549
#define SCOPE_ 550
#define SCREEN_ 551
#define SEGMENT_ 552
#define SELECT_ 553
#define SET_ 554
#define SEXAGESIMAL_ 555
#define SHAPE_ 556
#define SHADE_ 557
#define SHARED_ 558
#define SHIFT_ 559
#define SHMID_ 560
#define SHOW_ 561
#define SIGMA_ 562
#define SINH_ 563
#define SIZE_ 564
#define SLICE_ 565
#define SMMAP_ 566
#define SMOOTH_ 567
#define SOFTLIGHT_ 568
#define SOCKET_ 569
#define SOCKETGZ_ 570
#define SOURCE_ 571
#define SQRT_ 572
#define SQUARED_ 573
#define SSHARED_ 574
#define STATS_ 575
#define STATUS_ 576
#define STRENGTH_ 577
#define STYLE_ 578
#define SUM_ 579
#define SYNC_ 580
#define SYSTEM_ 581
#define TABLE_ 582
#define TAG_ 583
#define TEMPLATE_ 584
#define TEXT_ 585
#define THREADS_ 586
#define TIFF_ 587
#define THREED_ 588
#define THRESHOLD_ 589
#define THICK_ 590
#define TOP_ 591
#define TRANSPARENCY_ 592
#define TRIANGLE_ 593
#define TO_ 594
#define TOGGLE_ 595
#define TOPHAT_ 596
#define TRUE_ 597
#define TYPE_ 598
#define UNDO_ 599
#define UNHIGHLITE_ 600
#define UNLOAD_ 601
#define UNSELECT_ 602
#define UPDATE_ 603
#define UP_ 604
#define USER_ 605
#define VALUE_ 606
#define VAR_ 607
#define VIEW_ 608
#define VECTOR_ 609
#define VERSION_ 610
#define VERTEX_ 611
#define VERTICAL_ 612
#define WARP_ 613
#define WCS_ 614
#define WCSA_ 615
#define WCSB_ 616
#define WCSC_ 617
#define WCSD_ 618
#define WCSE_ 619
#define WCSF_ 620
#define WCSG_ 621
#define WCSH_ 622
#define WCSI_ 623
#define WCSJ_ 624
#define WCSK_ 625
#define WCSL_ 626
#define WCSM_ 627
#define WCSN_ 628
#define WCSO_ 629
#define WCSP_ 630
#define WCSQ_ 631
#define WCSR_ 632
#define WCSS_ 633
#define WCST_ 634
#define WCSU_ 635
#define WCSV_ 636
#define WCSW_ 637
#define WCSX_ 638
#define WCSY_ 639
#define WCSZ_ 640
#define WCS0_ 641
#define WFPC2_ 642
#define WIDTH_ 643
#define WIN32_ 644
#define XISF_ 645
#define XML_ 646
#define XY_ 647
#define YES_ 648
#define ZERO_ 649
#define ZMAX_ 650
#define ZSCALE_ 651
#define PIXMASK_ 652
#define ZOOM_ 653
#define FIELDS_ 654




/* Copy the first part of user declarations.  */
#line 10 "frame/parser.Y"

#define YYDEBUG 1

#include <math.h>
#include <string.h>
#include <iostream>

#include "util.h"
#include "base.h"
#include "frame3d.h"
#include "fitsimage.h"
#include "fitsmask.h"
#include "marker.h"

#undef yyFlexLexer
#define yyFlexLexer frFlexLexer
#include <FlexLexer.h>

extern int frlex(void*, frFlexLexer*);
extern void frerror(Base*, frFlexLexer*, const char*);

static Coord::CoordSystem currentCoord = Coord::IMAGE;
static Coord::SkyFrame currentSky = Coord::ICRS;

static unsigned short defaultProps = Marker::SELECT | Marker::HIGHLITE |
		Marker::EDIT | Marker::MOVE | Marker::ROTATE |
		Marker::DELETE | Marker::INCLUDE | Marker::SOURCE;
static unsigned short currentProps;
static char currentColor[16];
static int currentWidth;
static int currentDash[2];
static char currentFont[32];
static char currentText[80];

static List<Tag> taglist;
static List<CallBack> cblist;

static unsigned short propQMask;
static unsigned short propQValue;

static void setProps(unsigned short* props, unsigned short prop, int value);


/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 53 "frame/parser.Y"
{
#define FRBUFSIZE 4096
  char chr;
  char str[FRBUFSIZE];
  int integer;
  double real;
  double vector[3];
  int dash[2];
}
/* Line 193 of yacc.c.  */
#line 955 "frame/parser.C"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 968 "frame/parser.C"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int i)
#else
static int
YYID (i)
    int i;
#endif
{
  return i;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  415
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   6298

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  404
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  251
/* YYNRULES -- Number of rules.  */
#define YYNRULES  1501
/* YYNRULES -- Number of states.  */
#define YYNSTATES  3276

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   654

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint16 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   403,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   401,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   402,   400,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,   176,   177,   178,   179,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,   192,   193,   194,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
     215,   216,   217,   218,   219,   220,   221,   222,   223,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   354,
     355,   356,   357,   358,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,   388,   389,   390,   391,   392,   393,   394,
     395,   396,   397,   398,   399
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     6,     9,    13,    17,    20,    22,    24,
      27,    31,    34,    37,    40,    43,    46,    49,    52,    55,
      58,    61,    64,    67,    69,    72,    76,    79,    82,    85,
      89,    92,    95,    98,   101,   105,   108,   111,   114,   118,
     121,   124,   127,   130,   133,   136,   138,   142,   145,   148,
     151,   154,   156,   159,   162,   165,   167,   170,   172,   175,
     178,   181,   184,   186,   188,   190,   193,   196,   199,   202,
     205,   208,   211,   214,   217,   220,   222,   224,   226,   228,
     230,   232,   234,   236,   238,   239,   242,   245,   247,   249,
     250,   252,   254,   256,   258,   260,   262,   264,   267,   270,
     273,   276,   278,   280,   282,   284,   286,   288,   290,   292,
     294,   296,   298,   300,   302,   304,   306,   308,   310,   312,
     314,   316,   318,   320,   322,   324,   326,   328,   330,   332,
     334,   336,   338,   340,   342,   344,   346,   347,   349,   351,
     353,   355,   357,   358,   360,   362,   364,   366,   368,   370,
     372,   374,   376,   378,   380,   382,   384,   386,   388,   390,
     392,   394,   396,   398,   400,   402,   404,   406,   408,   410,
     412,   414,   416,   418,   419,   421,   423,   425,   427,   429,
     431,   433,   434,   436,   438,   439,   441,   443,   445,   446,
     448,   450,   451,   453,   455,   456,   458,   460,   462,   464,
     466,   468,   470,   472,   474,   476,   478,   480,   482,   484,
     485,   487,   489,   491,   493,   495,   497,   499,   501,   502,
     504,   506,   508,   510,   512,   514,   516,   517,   519,   521,
     523,   524,   526,   528,   530,   532,   534,   537,   540,   543,
     546,   549,   552,   555,   558,   561,   564,   566,   569,   572,
     575,   577,   580,   582,   585,   587,   590,   592,   595,   598,
     605,   608,   613,   616,   619,   622,   626,   629,   632,   634,
     637,   639,   642,   647,   653,   656,   660,   666,   673,   675,
     677,   679,   687,   699,   708,   721,   723,   726,   729,   733,
     735,   737,   740,   743,   746,   749,   753,   757,   760,   763,
     765,   767,   769,   771,   773,   775,   777,   780,   783,   786,
     788,   792,   795,   798,   801,   807,   817,   827,   837,   845,
     847,   850,   852,   858,   868,   878,   888,   896,   898,   901,
     908,   910,   912,   915,   919,   922,   925,   928,   931,   934,
     937,   941,   944,   948,   957,   966,   980,   994,  1007,  1020,
    1022,  1023,  1025,  1028,  1030,  1035,  1042,  1044,  1046,  1048,
    1050,  1052,  1054,  1056,  1058,  1060,  1065,  1072,  1076,  1081,
    1087,  1089,  1092,  1097,  1104,  1105,  1112,  1121,  1124,  1128,
    1132,  1136,  1137,  1142,  1147,  1152,  1157,  1161,  1165,  1167,
    1171,  1177,  1182,  1187,  1191,  1194,  1195,  1197,  1199,  1201,
    1203,  1205,  1209,  1212,  1213,  1216,  1219,  1222,  1225,  1228,
    1231,  1234,  1237,  1240,  1243,  1246,  1249,  1252,  1255,  1257,
    1260,  1263,  1266,  1271,  1275,  1278,  1281,  1284,  1287,  1290,
    1292,  1296,  1299,  1302,  1305,  1308,  1310,  1313,  1322,  1325,
    1327,  1330,  1332,  1335,  1337,  1342,  1346,  1349,  1351,  1359,
    1368,  1376,  1385,  1387,  1389,  1391,  1394,  1396,  1398,  1401,
    1403,  1404,  1407,  1410,  1412,  1415,  1416,  1419,  1422,  1424,
    1426,  1429,  1432,  1435,  1437,  1439,  1441,  1443,  1445,  1447,
    1448,  1450,  1453,  1455,  1460,  1466,  1467,  1470,  1472,  1474,
    1480,  1483,  1486,  1489,  1491,  1493,  1495,  1497,  1500,  1502,
    1505,  1507,  1509,  1512,  1514,  1518,  1520,  1521,  1523,  1525,
    1526,  1528,  1534,  1541,  1545,  1552,  1556,  1558,  1562,  1564,
    1566,  1568,  1572,  1579,  1587,  1593,  1596,  1598,  1604,  1609,
    1611,  1615,  1616,  1618,  1621,  1623,  1628,  1630,  1633,  1635,
    1638,  1642,  1645,  1647,  1650,  1652,  1657,  1660,  1662,  1664,
    1668,  1670,  1673,  1677,  1680,  1681,  1683,  1685,  1690,  1693,
    1694,  1696,  1700,  1705,  1710,  1711,  1713,  1715,  1717,  1719,
    1722,  1725,  1728,  1731,  1733,  1735,  1737,  1739,  1741,  1743,
    1745,  1746,  1748,  1750,  1752,  1754,  1756,  1758,  1760,  1762,
    1764,  1766,  1768,  1770,  1772,  1774,  1777,  1779,  1782,  1784,
    1787,  1790,  1793,  1796,  1798,  1800,  1803,  1805,  1806,  1808,
    1810,  1813,  1814,  1816,  1817,  1819,  1820,  1822,  1823,  1825,
    1826,  1828,  1829,  1832,  1834,  1837,  1838,  1840,  1843,  1845,
    1852,  1858,  1860,  1862,  1864,  1867,  1870,  1873,  1875,  1877,
    1879,  1881,  1884,  1886,  1888,  1890,  1893,  1895,  1897,  1899,
    1902,  1905,  1908,  1909,  1911,  1912,  1914,  1916,  1918,  1920,
    1922,  1924,  1926,  1928,  1931,  1934,  1937,  1939,  1941,  1944,
    1948,  1950,  1953,  1956,  1961,  1967,  1969,  1980,  1982,  1985,
    1989,  1993,  1996,  1999,  2002,  2005,  2008,  2011,  2014,  2017,
    2020,  2024,  2027,  2030,  2035,  2040,  2045,  2049,  2053,  2059,
    2064,  2069,  2074,  2078,  2082,  2086,  2090,  2094,  2098,  2101,
    2104,  2109,  2113,  2117,  2121,  2125,  2130,  2135,  2140,  2145,
    2151,  2156,  2163,  2171,  2176,  2181,  2187,  2190,  2194,  2198,
    2202,  2206,  2210,  2214,  2218,  2221,  2225,  2229,  2233,  2237,
    2242,  2246,  2252,  2259,  2263,  2267,  2272,  2276,  2280,  2284,
    2288,  2292,  2298,  2302,  2306,  2311,  2315,  2318,  2321,  2323,
    2327,  2332,  2337,  2342,  2347,  2352,  2359,  2364,  2369,  2375,
    2380,  2385,  2390,  2395,  2401,  2406,  2413,  2421,  2426,  2431,
    2437,  2443,  2449,  2455,  2461,  2467,  2475,  2481,  2487,  2494,
    2499,  2504,  2509,  2514,  2519,  2526,  2531,  2536,  2542,  2548,
    2554,  2560,  2566,  2573,  2579,  2587,  2596,  2602,  2608,  2615,
    2619,  2623,  2627,  2631,  2636,  2640,  2646,  2653,  2657,  2661,
    2666,  2670,  2674,  2678,  2682,  2686,  2692,  2696,  2700,  2705,
    2710,  2715,  2719,  2725,  2730,  2735,  2740,  2747,  2752,  2759,
    2762,  2766,  2771,  2774,  2779,  2785,  2792,  2799,  2806,  2808,
    2810,  2812,  2815,  2818,  2821,  2825,  2829,  2832,  2845,  2848,
    2851,  2853,  2857,  2862,  2865,  2866,  2870,  2872,  2875,  2878,
    2881,  2884,  2887,  2892,  2897,  2902,  2907,  2911,  2915,  2920,
    2926,  2935,  2942,  2952,  2959,  2967,  2978,  2990,  3003,  3013,
    3019,  3026,  3030,  3036,  3042,  3048,  3055,  3061,  3066,  3071,
    3076,  3086,  3097,  3109,  3119,  3126,  3133,  3140,  3147,  3154,
    3161,  3168,  3175,  3182,  3190,  3198,  3201,  3206,  3211,  3216,
    3221,  3227,  3232,  3237,  3243,  3249,  3253,  3258,  3263,  3268,
    3276,  3286,  3293,  3304,  3316,  3329,  3339,  3343,  3346,  3350,
    3356,  3362,  3370,  3375,  3379,  3383,  3390,  3398,  3407,  3415,
    3423,  3428,  3433,  3438,  3448,  3453,  3457,  3462,  3470,  3478,
    3481,  3485,  3489,  3493,  3498,  3501,  3504,  3509,  3514,  3525,
    3529,  3534,  3536,  3540,  3543,  3546,  3549,  3552,  3556,  3562,
    3567,  3573,  3576,  3579,  3582,  3585,  3589,  3592,  3595,  3598,
    3602,  3605,  3609,  3614,  3618,  3622,  3629,  3634,  3637,  3641,
    3644,  3647,  3652,  3656,  3660,  3663,  3667,  3669,  3672,  3674,
    3677,  3680,  3683,  3687,  3689,  3691,  3693,  3695,  3698,  3700,
    3703,  3706,  3708,  3711,  3714,  3716,  3719,  3721,  3723,  3725,
    3727,  3729,  3731,  3733,  3735,  3736,  3738,  3741,  3744,  3747,
    3751,  3757,  3765,  3773,  3780,  3786,  3792,  3799,  3806,  3813,
    3819,  3826,  3833,  3840,  3847,  3854,  3861,  3868,  3875,  3883,
    3895,  3903,  3911,  3919,  3929,  3939,  3950,  3963,  3976,  3980,
    3983,  3984,  3986,  3990,  3995,  4000,  4005,  4006,  4008,  4010,
    4015,  4020,  4022,  4024,  4026,  4028,  4030,  4032,  4034,  4036,
    4039,  4041,  4043,  4045,  4049,  4053,  4062,  4069,  4080,  4088,
    4096,  4102,  4109,  4116,  4120,  4123,  4126,  4130,  4135,  4141,
    4147,  4153,  4157,  4162,  4168,  4174,  4180,  4186,  4189,  4193,
    4197,  4201,  4207,  4211,  4215,  4219,  4223,  4227,  4232,  4238,
    4244,  4250,  4256,  4260,  4265,  4271,  4277,  4280,  4283,  4287,
    4291,  4297,  4304,  4311,  4315,  4319,  4323,  4330,  4337,  4343,
    4349,  4352,  4356,  4360,  4366,  4373,  4377,  4380,  4383,  4387,
    4390,  4394,  4397,  4401,  4405,  4411,  4418,  4421,  4424,  4427,
    4430,  4432,  4437,  4442,  4444,  4447,  4450,  4453,  4456,  4459,
    4462,  4465,  4469,  4472,  4476,  4479,  4483,  4485,  4487,  4489,
    4491,  4493,  4495,  4496,  4499,  4500,  4503,  4504,  4506,  4507,
    4508,  4510,  4512,  4514,  4516,  4518,  4526,  4535,  4538,  4545,
    4548,  4555,  4558,  4562,  4565,  4567,  4569,  4573,  4577,  4579,
    4584,  4587,  4589,  4593,  4597,  4602,  4606,  4610,  4614,  4616,
    4618,  4620,  4622,  4624,  4626,  4628,  4630,  4632,  4634,  4636,
    4638,  4640,  4642,  4644,  4647,  4648,  4649,  4652,  4659,  4667,
    4670,  4672,  4676,  4678,  4682,  4684,  4686,  4688,  4691,  4694,
    4696,  4700,  4701,  4702,  4705,  4708,  4710,  4714,  4720,  4721,
    4723,  4725,  4728,  4731,  4735,  4738,  4742,  4745,  4749,  4752,
    4756,  4758,  4761,  4763,  4766,  4768,  4771,  4773,  4776,  4778,
    4781,  4783,  4786,  4788,  4791,  4793,  4796,  4799,  4803,  4806,
    4809,  4812,  4815,  4817,  4819,  4821,  4823,  4828,  4831,  4835,
    4839,  4842,  4846,  4849,  4852,  4855,  4859,  4863,  4867,  4870,
    4874,  4876,  4880,  4884,  4886,  4889,  4892,  4895,  4898,  4908,
    4915,  4917,  4919,  4921,  4923,  4926,  4929,  4933,  4937,  4939,
    4942,  4946,  4950,  4952,  4955,  4957,  4959,  4961,  4963,  4965,
    4967,  4969,  4971,  4974,  4977,  4982,  4985,  4988,  4991,  4994,
    4997,  5002,  5005,  5008,  5011,  5014,  5017,  5022,  5024,  5027,
    5030,  5033,  5037,  5039,  5041,  5043,  5046,  5049,  5052,  5055,
    5058,  5061,  5064,  5067,  5070,  5074,  5078,  5082,  5086,  5090,
    5094,  5096,  5099,  5102,  5105,  5109,  5112,  5116,  5120,  5124,
    5128,  5132,  5136,  5139,  5142,  5145,  5148,  5151,  5154,  5157,
    5160,  5163,  5166,  5169,  5172,  5175,  5178,  5182,  5186,  5190,
    5193,  5196,  5199,  5203,  5207,  5211,  5214,  5217,  5220,  5223,
    5226,  5229,  5233,  5237,  5241,  5244,  5247,  5250,  5253,  5256,
    5259,  5263,  5267,  5271,  5274,  5277,  5280,  5283,  5286,  5289,
    5292,  5295,  5298,  5302,  5306,  5310,  5315,  5322,  5325,  5327,
    5329,  5331,  5333,  5335,  5336,  5342,  5344,  5351,  5355,  5358,
    5363,  5365,  5368,  5371,  5374,  5378,  5382,  5385,  5388,  5391,
    5394,  5397,  5400,  5404,  5407,  5410,  5414,  5416,  5420,  5425,
    5428,  5430,  5433,  5439,  5446,  5453,  5456,  5458,  5461,  5464,
    5470,  5477
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
     405,     0,    -1,   105,   407,    -1,    47,   442,    -1,    44,
      72,     5,    -1,    44,    72,   408,    -1,    50,   447,    -1,
      64,    -1,    70,    -1,    71,   449,    -1,    75,   328,     5,
      -1,    76,   454,    -1,    77,   456,    -1,    85,   458,    -1,
      92,   469,    -1,    94,   471,    -1,    95,   472,    -1,   104,
     408,    -1,   130,   474,    -1,   140,   475,    -1,   153,   476,
      -1,   159,   527,    -1,   163,   530,    -1,   167,    -1,   168,
     408,    -1,   168,    72,     5,    -1,   173,   618,    -1,   174,
     617,    -1,   177,   536,    -1,   183,    15,     4,    -1,   200,
     539,    -1,   204,   560,    -1,   205,   561,    -1,   206,   562,
      -1,   209,   579,   563,    -1,   210,   600,    -1,   189,   599,
      -1,   222,   616,    -1,   226,    72,     5,    -1,   248,   601,
      -1,   250,   602,    -1,   251,   605,    -1,   272,    96,    -1,
     265,   607,    -1,   263,   606,    -1,   280,    -1,   276,   579,
     609,    -1,   282,   614,    -1,   283,   615,    -1,   285,   619,
      -1,   290,   621,    -1,   306,    -1,   312,   643,    -1,   331,
       4,    -1,   333,   435,    -1,   346,    -1,   348,   645,    -1,
     355,    -1,   358,   647,    -1,   359,   648,    -1,   389,   652,
      -1,   398,   653,    -1,     3,    -1,     4,    -1,   408,    -1,
     219,   408,    -1,   252,   408,    -1,   254,   408,    -1,   359,
     408,    -1,    47,   408,    -1,    50,   408,    -1,    84,   408,
      -1,    92,   408,    -1,   160,   408,    -1,   283,   408,    -1,
       4,    -1,   393,    -1,   400,    -1,   241,    -1,   342,    -1,
     231,    -1,   401,    -1,   240,    -1,   132,    -1,    -1,   284,
      41,    -1,   149,    41,    -1,   284,    -1,   149,    -1,    -1,
     411,    -1,   406,    -1,     6,    -1,     7,    -1,     8,    -1,
       9,    -1,    10,    -1,   412,   412,    -1,   413,   414,    -1,
     414,   414,    -1,   406,   406,    -1,   178,    -1,   256,    -1,
     110,    -1,    19,    -1,   417,    -1,   359,    -1,   360,    -1,
     361,    -1,   362,    -1,   363,    -1,   364,    -1,   365,    -1,
     366,    -1,   367,    -1,   368,    -1,   369,    -1,   370,    -1,
     371,    -1,   372,    -1,   373,    -1,   374,    -1,   375,    -1,
     376,    -1,   377,    -1,   378,    -1,   379,    -1,   380,    -1,
     381,    -1,   382,    -1,   383,    -1,   384,    -1,   385,    -1,
     386,    -1,    61,    -1,   251,    -1,    -1,   394,    -1,   235,
      -1,   226,    -1,   234,    -1,   275,    -1,    -1,   316,    -1,
     223,    -1,   296,    -1,   249,    -1,    99,    -1,   194,    -1,
      74,    -1,    73,    -1,   162,    -1,   313,    -1,   112,    -1,
     128,    -1,   172,    -1,   291,    -1,    72,    -1,   203,    -1,
     198,    -1,   202,    -1,   264,    -1,   317,    -1,   318,    -1,
      30,    -1,   308,    -1,   169,    -1,   154,    -1,    32,    -1,
     293,    -1,   287,    -1,   103,    -1,   184,    -1,    -1,   142,
      -1,    37,    -1,   143,    -1,   185,    -1,   175,    -1,   151,
      -1,   117,    -1,    -1,   106,    -1,   300,    -1,    -1,   106,
      -1,    24,    -1,    25,    -1,    -1,   305,    -1,   186,    -1,
      -1,    16,    -1,   180,    -1,    -1,   178,    -1,   210,    -1,
       4,    -1,   232,    -1,    27,    -1,   243,    -1,    67,    -1,
      68,    -1,   245,    -1,    53,    -1,   244,    -1,   338,    -1,
     246,    -1,    40,    -1,    -1,    68,    -1,    53,    -1,   111,
      -1,    93,    -1,   402,    -1,    27,    -1,    56,    -1,   156,
      -1,    -1,     4,    -1,    90,    -1,   170,    -1,   258,    -1,
     259,    -1,   273,    -1,   320,    -1,    -1,    34,    -1,   324,
      -1,   211,    -1,    -1,   227,    -1,    45,    -1,    46,    -1,
     195,    -1,   196,    -1,   353,   441,    -1,    51,   438,    -1,
      82,   439,    -1,   168,   440,    -1,   213,   612,    -1,    39,
     613,    -1,   302,   436,    -1,   292,   406,    -1,   325,     4,
      -1,   334,   406,    -1,   408,    -1,    18,   406,    -1,   322,
     406,    -1,   233,   437,    -1,   408,    -1,   322,   406,    -1,
     408,    -1,    72,     5,    -1,   408,    -1,    72,     5,    -1,
     408,    -1,    72,     5,    -1,   406,   406,    -1,   260,   406,
     406,   406,   406,   406,    -1,    11,   443,    -1,    79,     5,
       5,     5,    -1,   109,     4,    -1,   131,   444,    -1,   150,
     445,    -1,    58,   309,     4,    -1,   339,   446,    -1,   135,
       5,    -1,    64,    -1,   406,   406,    -1,   406,    -1,   406,
     406,    -1,   406,    11,   406,   406,    -1,   406,   406,    11,
     406,   406,    -1,   339,   406,    -1,   339,   406,   406,    -1,
     339,   406,    11,   406,   406,    -1,   339,   406,   406,    11,
     406,   406,    -1,    34,    -1,   324,    -1,   138,    -1,   406,
     406,    11,    64,     5,     5,     5,    -1,   406,   406,     4,
     406,   406,    11,    64,     5,     5,     5,     5,    -1,   406,
     406,    11,   406,   406,     5,     5,     5,    -1,   406,   406,
       4,   406,   406,    11,   406,   406,     5,     5,     5,     5,
      -1,   406,    -1,   406,   406,    -1,   339,   448,    -1,   226,
     394,   408,    -1,   138,    -1,   406,    -1,   406,   406,    -1,
     295,   450,    -1,   220,   451,    -1,   214,   452,    -1,   350,
     406,   406,    -1,   350,   226,   226,    -1,   396,   453,    -1,
     267,   408,    -1,   155,    -1,   201,    -1,   406,    -1,   214,
      -1,   396,    -1,   395,    -1,   350,    -1,     4,   422,    -1,
     220,   422,    -1,   287,     4,    -1,   279,    -1,   406,     4,
       4,    -1,    86,   406,    -1,   287,     4,    -1,   197,     4,
      -1,     4,   406,   406,     4,     4,    -1,   283,   406,   406,
     406,   406,   406,   406,     4,     4,    -1,   173,   406,   406,
     406,   406,   406,   406,     4,     4,    -1,   174,   406,   406,
     406,   406,   406,   406,     4,     4,    -1,   222,     4,     4,
       5,     5,     5,     4,    -1,    43,    -1,   221,   455,    -1,
     122,    -1,     4,   406,   406,     4,     4,    -1,   283,   406,
     406,   406,   406,   406,   406,     4,     4,    -1,   173,   406,
     406,   406,   406,   406,   406,     4,     4,    -1,   174,   406,
     406,   406,   406,   406,   406,     4,     4,    -1,   222,     4,
       4,     5,     5,     5,     4,    -1,   421,    -1,   202,   406,
      -1,   154,   406,   406,   457,   457,   457,    -1,   406,    -1,
      32,    -1,    91,   460,    -1,   101,     4,     4,    -1,   108,
     461,    -1,   200,   462,    -1,   253,   466,    -1,   290,   467,
      -1,   323,   468,    -1,    33,   459,    -1,   225,     4,     5,
      -1,   280,     4,    -1,   280,     4,     4,    -1,   323,     4,
       4,     5,     4,     4,     4,     4,    -1,   323,     4,    16,
       5,     4,     4,     4,     4,    -1,     5,     4,     4,   465,
       4,     4,   421,   406,   463,   464,   406,   406,     5,    -1,
       5,     4,     4,   465,     4,     4,   421,   406,   406,   464,
     406,   406,     5,    -1,     5,     4,     4,   465,     4,     4,
     421,   406,   463,   406,   406,     5,    -1,     5,     4,     4,
     465,     4,     4,   421,   406,   406,   406,   406,     5,    -1,
     262,    -1,    -1,    33,    -1,    33,     4,    -1,     5,    -1,
       5,     5,     4,   408,    -1,     5,     4,   408,     5,   416,
     423,    -1,   214,    -1,   396,    -1,   395,    -1,   350,    -1,
     155,    -1,   201,    -1,   312,    -1,    50,    -1,     5,    -1,
       5,     5,     4,   408,    -1,     5,     5,     4,   408,     4,
       4,    -1,     5,   416,   423,    -1,    33,     5,   416,   423,
      -1,    33,     4,     5,   416,   423,    -1,    70,    -1,     4,
      70,    -1,     4,     5,     4,     4,    -1,     4,     5,     4,
       4,     4,     4,    -1,    -1,   406,   406,   406,   406,   416,
     423,    -1,    64,   415,   416,   423,   406,   406,   416,   425,
      -1,   333,   470,    -1,    43,   406,   406,    -1,   221,   406,
     406,    -1,   122,   406,   406,    -1,    -1,   406,   406,   416,
     423,    -1,    43,   406,   406,     4,    -1,   221,   406,   406,
       4,    -1,   122,   406,   406,     4,    -1,   418,   406,   406,
      -1,   416,   423,   415,    -1,   408,    -1,   358,   406,   406,
      -1,    43,   221,   418,   406,   406,    -1,   221,   418,   406,
     406,    -1,    43,   221,   416,   415,    -1,   221,   416,   415,
      -1,    35,     4,    -1,    -1,    34,    -1,   324,    -1,   211,
      -1,   406,    -1,    70,    -1,   163,   129,     5,    -1,   181,
       5,    -1,    -1,    44,    72,    -1,    47,   479,    -1,    50,
     481,    -1,    71,   482,    -1,    76,   486,    -1,    75,   485,
      -1,    77,   488,    -1,    85,   490,    -1,    87,   493,    -1,
      92,   494,    -1,    94,   495,    -1,    96,   497,    -1,    95,
     496,    -1,   102,   498,    -1,   104,    -1,   139,   502,    -1,
     159,   508,    -1,   168,    72,    -1,   170,     5,     5,     4,
      -1,   171,    97,   477,    -1,   173,   516,    -1,   174,   515,
      -1,   177,   500,    -1,   181,   499,    -1,   183,    15,    -1,
     214,    -1,   209,   579,   573,    -1,   210,   510,    -1,   189,
     509,    -1,   222,   514,    -1,   226,    72,    -1,   248,    -1,
     250,   512,    -1,   257,   327,   418,   406,   406,     4,     4,
       5,    -1,   283,   513,    -1,   285,    -1,   312,   517,    -1,
     331,    -1,   333,   518,    -1,   343,    -1,   351,   418,   406,
     406,    -1,   357,    97,   478,    -1,   359,   525,    -1,   398,
      -1,     5,     5,   406,   406,   418,     4,   473,    -1,     5,
       5,   406,   406,   416,   423,     4,   473,    -1,     5,     5,
     406,   406,   418,     4,   473,    -1,     5,     5,   406,   406,
     416,   423,     4,   473,    -1,   109,    -1,   131,    -1,   150,
      -1,    58,   309,    -1,    96,    -1,   135,    -1,    79,   480,
      -1,   199,    -1,    -1,   214,     5,    -1,   113,     5,    -1,
     131,    -1,   226,   394,    -1,    -1,   463,   464,    -1,   406,
     464,    -1,   295,    -1,   220,    -1,   214,   483,    -1,   350,
     193,    -1,   396,   484,    -1,   267,    -1,   220,    -1,   287,
      -1,    86,    -1,   287,    -1,   197,    -1,    -1,   328,    -1,
     193,   487,    -1,     4,    -1,     4,   418,   406,   406,    -1,
       4,   406,   406,   421,   406,    -1,    -1,   193,   489,    -1,
     202,    -1,   154,    -1,     4,   406,   406,   421,   406,    -1,
     416,   423,    -1,    33,    89,    -1,    71,   491,    -1,    72,
      -1,   100,    -1,   101,    -1,   193,    -1,   238,   193,    -1,
     213,    -1,    77,   492,    -1,   312,    -1,   323,    -1,   323,
       4,    -1,    33,    -1,    33,   323,     4,    -1,   388,    -1,
      -1,   220,    -1,   295,    -1,    -1,   202,    -1,   406,   406,
     416,   423,   424,    -1,   418,   406,   406,   416,   423,   424,
      -1,   416,   423,   424,    -1,    64,   416,   423,   424,   416,
     425,    -1,   333,   416,   423,    -1,   418,    -1,   416,   423,
     424,    -1,   321,    -1,    35,    -1,   418,    -1,   416,   423,
     424,    -1,   416,   423,   415,   406,   406,     5,    -1,     4,
     416,   423,   415,   406,   406,     5,    -1,   418,   406,   406,
       4,     4,    -1,     5,   409,    -1,    71,    -1,   418,   406,
     406,     5,   409,    -1,     4,     4,     4,     4,    -1,    96,
      -1,   133,   225,   501,    -1,    -1,     4,    -1,   406,   406,
      -1,   228,    -1,    64,   416,   423,   424,    -1,    89,    -1,
     109,   505,    -1,    48,    -1,   129,   503,    -1,   133,   225,
     506,    -1,   165,   504,    -1,   166,    -1,   239,   225,    -1,
     309,    -1,   309,   416,   423,   425,    -1,   310,   507,    -1,
     388,    -1,     4,    -1,   418,   406,   406,    -1,     4,    -1,
     187,     5,    -1,     4,   187,     5,    -1,   359,     4,    -1,
      -1,     4,    -1,   409,    -1,   409,   418,   406,   406,    -1,
     409,     4,    -1,    -1,     4,    -1,   147,   178,   416,    -1,
     147,   178,     4,   416,    -1,   339,   178,   406,   416,    -1,
      -1,   247,    -1,   352,    -1,    89,    -1,   190,    -1,    72,
     511,    -1,    49,   511,    -1,   337,   511,    -1,   353,   511,
      -1,    72,    -1,   208,    -1,   275,    -1,   326,    -1,   337,
      -1,    89,    -1,    49,    -1,    -1,     4,    -1,   267,    -1,
      66,    -1,   326,    -1,   353,    -1,   326,    -1,    66,    -1,
     326,    -1,   353,    -1,    66,    -1,   326,    -1,   353,    -1,
     150,    -1,   274,    -1,   274,   215,    -1,   307,    -1,   307,
     215,    -1,    21,    -1,   353,   524,    -1,    51,   521,    -1,
      82,   522,    -1,   168,   523,    -1,   213,    -1,    39,    -1,
     302,   519,    -1,   292,    -1,    -1,    18,    -1,   322,    -1,
     233,   520,    -1,    -1,   322,    -1,    -1,    72,    -1,    -1,
      72,    -1,    -1,    72,    -1,    -1,   260,    -1,    -1,    15,
     526,    -1,   219,    -1,   225,   417,    -1,    -1,   261,    -1,
      91,   528,    -1,   108,    -1,   416,   423,   424,   529,     5,
       5,    -1,   416,   423,   424,   529,     5,    -1,    20,    -1,
     270,    -1,    19,    -1,    44,    72,    -1,    47,   531,    -1,
      85,   532,    -1,    92,    -1,   103,    -1,   104,    -1,   110,
      -1,   139,   533,    -1,   159,    -1,   177,    -1,   184,    -1,
     209,   534,    -1,   256,    -1,   178,    -1,   312,    -1,   326,
     416,    -1,   359,   535,    -1,    80,     5,    -1,    -1,    33,
      -1,    -1,    47,    -1,    95,    -1,   219,    -1,   168,    -1,
     298,    -1,   253,    -1,   344,    -1,   416,    -1,    63,   416,
      -1,   126,   416,    -1,   198,   416,    -1,    17,    -1,   219,
      -1,   333,   416,    -1,   229,     4,     4,    -1,   127,    -1,
     212,     5,    -1,    96,   538,    -1,   299,   133,   225,   537,
      -1,   299,     4,     4,     4,     4,    -1,   348,    -1,   359,
     406,   406,   406,   406,   406,   406,   406,   406,     4,    -1,
       5,    -1,     5,     4,    -1,     4,     4,    61,    -1,     4,
       4,   416,    -1,   220,   408,    -1,    26,   540,    -1,    29,
     555,    -1,   123,   542,    -1,   139,   543,    -1,   180,   559,
      -1,   237,   554,    -1,   255,   557,    -1,     5,     5,    -1,
       5,     5,     4,    -1,   332,   558,    -1,   390,   556,    -1,
       5,    13,     5,   428,    -1,     5,    14,     5,   428,    -1,
       5,    66,     5,   428,    -1,     5,   217,   428,    -1,     5,
     218,   428,    -1,     5,   303,   426,     4,   428,    -1,     5,
     314,     4,   428,    -1,     5,   315,     4,   428,    -1,     5,
     352,     5,   428,    -1,   283,    95,   541,    -1,   174,    95,
     541,    -1,   173,    95,   541,    -1,     5,    13,     5,    -1,
       5,    14,     5,    -1,     5,    66,     5,    -1,     5,   217,
      -1,     5,   218,    -1,     5,   303,   426,     4,    -1,     5,
     314,     4,    -1,     5,   315,     4,    -1,     5,   352,     5,
      -1,     5,     5,   311,    -1,     5,    13,     5,   428,    -1,
       5,    14,     5,   428,    -1,     5,    66,     5,   428,    -1,
       5,   217,   427,   428,    -1,     5,     5,   311,   427,   428,
      -1,     5,   218,   427,   428,    -1,     5,   303,   426,     4,
     427,   428,    -1,     5,   319,   426,     4,     4,   427,   428,
      -1,     5,   314,     4,   428,    -1,     5,   315,     4,   428,
      -1,     5,   352,     5,   427,   428,    -1,   310,   544,    -1,
     129,    95,   545,    -1,   283,   178,   553,    -1,   283,    95,
     552,    -1,   174,   178,   553,    -1,   174,    95,   552,    -1,
     173,   178,   553,    -1,   173,    95,   552,    -1,   219,   546,
      -1,     5,    13,     5,    -1,     5,    14,     5,    -1,     5,
      66,     5,    -1,     5,   217,   427,    -1,     5,     5,   311,
     427,    -1,     5,   218,   427,    -1,     5,   303,   426,     4,
     427,    -1,     5,   319,   426,     4,     4,   427,    -1,     5,
     314,     4,    -1,     5,   315,     4,    -1,     5,   352,     5,
     427,    -1,     5,    13,     5,    -1,     5,    14,     5,    -1,
       5,    66,     5,    -1,     5,   217,   427,    -1,     5,   218,
     427,    -1,     5,   303,   426,     4,   427,    -1,     5,   314,
       4,    -1,     5,   315,     4,    -1,     5,   352,     5,   427,
      -1,   178,   183,   547,    -1,   183,   548,    -1,   178,   549,
      -1,   551,    -1,   178,   387,   550,    -1,     5,    13,     5,
     428,    -1,     5,    14,     5,   428,    -1,     5,    66,     5,
     428,    -1,     5,   217,   427,   428,    -1,     5,   218,   427,
     428,    -1,     5,   303,   426,     4,   427,   428,    -1,     5,
     314,     4,   428,    -1,     5,   315,     4,   428,    -1,     5,
     352,     5,   427,   428,    -1,     5,    13,     5,   428,    -1,
       5,    14,     5,   428,    -1,     5,    66,     5,   428,    -1,
       5,   217,   427,   428,    -1,     5,     5,   311,   427,   428,
      -1,     5,   218,   427,   428,    -1,     5,   303,   426,     4,
     427,   428,    -1,     5,   319,   426,     4,     4,   427,   428,
      -1,     5,   314,     4,   428,    -1,     5,   315,     4,   428,
      -1,     5,   352,     5,   427,   428,    -1,   417,     5,    13,
       5,   428,    -1,   417,     5,    14,     5,   428,    -1,   417,
       5,    66,     5,   428,    -1,   417,     5,   217,   427,   428,
      -1,   417,     5,   218,   427,   428,    -1,   417,     5,   303,
     426,     4,   427,   428,    -1,   417,     5,   314,     4,   428,
      -1,   417,     5,   315,     4,   428,    -1,   417,     5,   352,
       5,   427,   428,    -1,     5,    13,     5,   428,    -1,     5,
      14,     5,   428,    -1,     5,    66,     5,   428,    -1,     5,
     217,   427,   428,    -1,     5,   218,   427,   428,    -1,     5,
     303,   426,     4,   427,   428,    -1,     5,   314,     4,   428,
      -1,     5,   315,     4,   428,    -1,     5,   352,     5,   427,
     428,    -1,   417,     5,    13,     5,   428,    -1,   417,     5,
      14,     5,   428,    -1,   417,     5,    66,     5,   428,    -1,
     417,     5,   217,   427,   428,    -1,   417,     5,     5,   311,
     427,   428,    -1,   417,     5,   218,   427,   428,    -1,   417,
       5,   303,   426,     4,   427,   428,    -1,   417,     5,   319,
     426,     4,     4,   427,   428,    -1,   417,     5,   314,     4,
     428,    -1,   417,     5,   315,     4,   428,    -1,   417,     5,
     352,     5,   427,   428,    -1,     5,    13,     5,    -1,     5,
      14,     5,    -1,     5,    66,     5,    -1,     5,   217,   427,
      -1,     5,     5,   311,   427,    -1,     5,   218,   427,    -1,
       5,   303,   426,     4,   427,    -1,     5,   319,   426,     4,
       4,   427,    -1,     5,   314,     4,    -1,     5,   315,     4,
      -1,     5,   352,     5,   427,    -1,     5,    13,     5,    -1,
       5,    14,     5,    -1,     5,    66,     5,    -1,     5,   217,
     427,    -1,     5,   218,   427,    -1,     5,   303,   426,     4,
     427,    -1,     5,   314,     4,    -1,     5,   315,     4,    -1,
       5,   352,     5,   427,    -1,     5,    13,     5,   428,    -1,
       5,    66,     5,   428,    -1,     5,   217,   428,    -1,     5,
     303,   426,     4,   428,    -1,     5,   314,     4,   428,    -1,
       5,   352,     5,   428,    -1,     5,     5,     5,   428,    -1,
     219,   417,     5,     5,     5,   428,    -1,     5,     5,     5,
     428,    -1,   219,   417,     5,     5,     5,   428,    -1,     5,
       5,    -1,   310,     5,     5,    -1,   219,   417,     5,     5,
      -1,     5,   428,    -1,     5,    13,     5,   428,    -1,   310,
       5,    13,     5,   428,    -1,   219,   417,     5,    13,     5,
     428,    -1,   102,     4,     4,     4,     4,     4,    -1,   214,
       4,     4,     4,     4,     4,    -1,   122,    -1,   266,    -1,
     408,    -1,   157,   408,    -1,    96,   408,    -1,    72,     5,
      -1,     5,     4,     4,    -1,   348,   406,   406,    -1,   398,
     406,    -1,     5,     5,   417,   423,     5,     5,   417,   423,
     406,   417,   425,     5,    -1,    65,   566,    -1,    72,     5,
      -1,    88,    -1,    81,   572,     5,    -1,    81,   572,   352,
       5,    -1,    83,   108,    -1,    -1,    91,   564,   567,    -1,
      97,    -1,   108,   570,    -1,   116,   571,    -1,   125,     4,
      -1,   144,     5,    -1,   168,    16,    -1,   168,   242,   406,
     406,    -1,   168,   340,   406,   406,    -1,     4,    20,   432,
     408,    -1,    20,   320,    60,     5,    -1,    20,   320,    60,
      -1,     4,    21,   411,    -1,     4,    21,   411,   418,    -1,
       4,    21,   411,   416,   423,    -1,     4,    22,   274,   406,
     406,     4,   416,   425,    -1,     4,    22,   274,     5,   416,
     425,    -1,     4,    54,   274,   406,   406,   406,     4,   416,
     425,    -1,     4,    54,   274,     5,   416,   425,    -1,     4,
      53,   274,   406,   406,   416,   425,    -1,     4,    57,   116,
     411,   411,     4,   406,   406,   406,     4,    -1,     4,    57,
     116,   411,   411,     4,   406,   406,   406,     4,   418,    -1,
       4,    57,   116,   411,   411,     4,   406,   406,   406,     4,
     416,   423,    -1,     4,    57,   116,     5,     5,   416,   423,
     416,   425,    -1,     4,    60,   565,     5,     5,    -1,     4,
      68,   274,   406,   416,   425,    -1,     4,    72,     5,    -1,
       4,    82,    27,   408,   408,    -1,     4,    82,   122,   429,
     429,    -1,     4,    82,   188,     5,     5,    -1,     4,    82,
     274,   406,   416,   425,    -1,     4,    82,   326,   416,   423,
      -1,     4,    83,   155,   408,    -1,     4,    83,    28,   408,
      -1,     4,    83,   343,     5,    -1,     4,    90,   116,   411,
     411,     4,   406,   406,     4,    -1,     4,    90,   116,   411,
     411,     4,   406,   406,     4,   418,    -1,     4,    90,   116,
     411,   411,     4,   406,   406,     4,   416,   423,    -1,     4,
      90,   116,     5,     5,   416,   423,   416,   425,    -1,     4,
      91,    22,   274,   406,   406,    -1,     4,    91,    54,   274,
     406,   406,    -1,     4,    91,    57,    21,   406,   406,    -1,
       4,    91,    57,   274,   406,   406,    -1,     4,    91,   121,
     274,   406,   406,    -1,     4,    91,   124,    21,   406,   406,
      -1,     4,    91,   124,   274,   406,   406,    -1,     4,    91,
      90,    21,   406,   406,    -1,     4,    91,    90,   274,   406,
     406,    -1,     4,    91,   262,   356,     4,   406,   406,    -1,
       4,    91,   297,   356,     4,   406,   406,    -1,     4,   108,
      -1,     4,   108,    22,     4,    -1,     4,   108,    54,     4,
      -1,     4,   108,    57,     4,    -1,     4,   108,   121,     4,
      -1,     4,   108,    60,   565,     5,    -1,     4,   108,   124,
       4,    -1,     4,   108,    90,     4,    -1,     4,   108,   262,
     356,     4,    -1,     4,   108,   297,   356,     4,    -1,     4,
     108,   328,    -1,     4,   108,   328,     5,    -1,     4,   108,
     328,     4,    -1,     4,   116,    43,     4,    -1,     4,   120,
     274,   406,   406,   416,   425,    -1,     4,   121,   274,   406,
     406,   406,     4,   416,   425,    -1,     4,   121,   274,     5,
     416,   425,    -1,     4,   124,   116,   411,   411,     4,   406,
     406,   406,     4,    -1,     4,   124,   116,   411,   411,     4,
     406,   406,   406,     4,   418,    -1,     4,   124,   116,   411,
     411,     4,   406,   406,   406,     4,   416,   423,    -1,     4,
     124,   116,     5,     5,   416,   423,   416,   425,    -1,     4,
     144,     5,    -1,     4,   168,    -1,     4,   168,   242,    -1,
       4,   197,    27,   408,   408,    -1,     4,   197,   122,   429,
     429,    -1,     4,   197,   260,   416,   423,   415,   415,    -1,
       4,   224,   406,   406,    -1,     4,   224,   148,    -1,     4,
     224,    38,    -1,     4,   224,   339,   416,   423,   415,    -1,
       4,   262,   260,   416,   423,   424,     5,    -1,     4,   262,
     260,   416,   423,   424,   352,     5,    -1,     4,   262,   280,
     406,   406,   416,   425,    -1,     4,   297,   280,   406,   406,
     416,   425,    -1,     4,   260,   301,   430,    -1,     4,   260,
     309,     4,    -1,     4,   260,   156,     5,    -1,     4,   268,
     416,   423,   415,   415,   406,   416,   425,    -1,     4,   269,
     585,   408,    -1,     4,   285,    43,    -1,     4,   286,   145,
       5,    -1,     4,   286,   260,   416,   423,   415,   415,    -1,
       4,   286,   326,   416,   423,   416,   425,    -1,     4,   298,
      -1,     4,   298,   242,    -1,     4,   328,     5,    -1,     4,
     330,     5,    -1,     4,   330,   285,   408,    -1,     4,   345,
      -1,     4,   347,    -1,     4,   354,    27,   408,    -1,     4,
     354,   122,   429,    -1,     4,   354,   260,   416,   423,   415,
     416,   425,   406,   411,    -1,     4,   388,     4,    -1,     4,
     101,     4,     4,    -1,   186,    -1,   186,   406,   406,    -1,
     199,   580,    -1,   200,   581,    -1,   224,   582,    -1,   267,
     408,    -1,   269,   585,   408,    -1,   269,   585,   408,   406,
     406,    -1,   285,    43,   406,   406,    -1,   285,   221,   406,
     406,     4,    -1,   285,   122,    -1,   290,   589,    -1,   298,
     590,    -1,   306,   591,    -1,     5,    72,     5,    -1,     5,
      88,    -1,     5,   108,    -1,     5,    97,    -1,     5,   144,
       5,    -1,     5,   168,    -1,     5,   168,   242,    -1,     5,
     224,   406,   406,    -1,     5,   224,   148,    -1,     5,   224,
      38,    -1,     5,   224,   339,   416,   423,   415,    -1,     5,
     269,   585,   408,    -1,     5,   298,    -1,     5,   298,   242,
      -1,     5,   345,    -1,     5,   347,    -1,   328,   116,     5,
       5,    -1,   328,   108,     5,    -1,   328,   108,    16,    -1,
     328,     5,    -1,   328,   348,     5,    -1,   253,    -1,   253,
     416,    -1,   344,    -1,   345,    16,    -1,   347,    16,    -1,
     388,     4,    -1,   101,     4,     4,    -1,   298,    -1,   347,
      -1,   168,    -1,   345,    -1,    43,   224,    -1,   224,    -1,
     122,   224,    -1,    43,   116,    -1,   116,    -1,   122,   116,
      -1,    43,   285,    -1,   285,    -1,   122,   285,    -1,   108,
      -1,   330,    -1,    72,    -1,   388,    -1,   269,    -1,   144,
      -1,   186,    -1,   348,    -1,    -1,     4,    -1,    32,   408,
      -1,   274,   406,    -1,   182,     4,    -1,   247,     4,   406,
      -1,    68,   406,   406,   406,   586,    -1,   120,   406,   406,
     406,   406,   410,   586,    -1,    53,   406,   406,   406,   406,
     410,   586,    -1,   262,   406,   406,   406,   406,   586,    -1,
     262,    61,   352,     5,   586,    -1,   297,    61,   352,     5,
     586,    -1,   297,   406,   406,   406,   406,   586,    -1,   197,
     406,   406,   406,   406,   586,    -1,   354,   406,   406,   406,
     406,   586,    -1,   330,   406,   406,   410,   586,    -1,    68,
     260,   406,   406,   431,   586,    -1,    53,   260,   406,   406,
     431,   586,    -1,   111,   260,   406,   406,   431,   586,    -1,
      93,   260,   406,   406,   431,   586,    -1,   402,   260,   406,
     406,   431,   586,    -1,    27,   260,   406,   406,   431,   586,
      -1,    56,   260,   406,   406,   431,   586,    -1,   156,   260,
     406,   406,     5,   586,    -1,   156,   260,   406,   406,     4,
       5,   586,    -1,   286,   406,   406,   406,   406,   416,   423,
     416,   425,     5,   586,    -1,    82,   406,   406,   406,   416,
     423,   586,    -1,   268,   406,   406,   406,   406,   406,   586,
      -1,    22,   406,   406,   406,   406,     4,   586,    -1,   121,
     406,   406,   406,   406,   406,     4,   410,   586,    -1,    54,
     406,   406,   406,   406,   406,     4,   410,   586,    -1,    90,
     406,   406,   411,   411,     4,   406,   406,     4,   586,    -1,
     124,   406,   406,   411,   411,     4,   406,   406,   406,     4,
     410,   586,    -1,    57,   406,   406,   411,   411,     4,   406,
     406,   406,     4,   410,   586,    -1,    83,   568,   586,    -1,
     329,   569,    -1,    -1,     4,    -1,     5,   406,   406,    -1,
     352,     5,   406,   406,    -1,   406,   406,   352,     5,    -1,
       5,   416,   423,   415,    -1,    -1,   298,    -1,    16,    -1,
      43,   406,   406,     4,    -1,   221,   406,   406,     4,    -1,
     122,    -1,   115,    -1,   391,    -1,    69,    -1,   289,    -1,
     288,    -1,   271,    -1,   392,    -1,    65,   574,    -1,    72,
      -1,   144,    -1,   125,    -1,   161,   406,   406,    -1,   176,
     406,   406,    -1,     4,    20,    90,     5,     5,     5,   416,
       4,    -1,     4,    20,   170,     5,     5,     4,    -1,     4,
      20,   258,     5,     5,     5,     5,   416,   423,   433,    -1,
       4,    20,   259,     5,     5,   416,   433,    -1,     4,    20,
     273,     5,     5,     5,   416,    -1,     4,    20,   320,   416,
     423,    -1,     4,    20,   320,   102,   416,   423,    -1,    20,
     320,    16,   102,   416,   423,    -1,    20,   320,   399,    -1,
     176,    16,    -1,     4,    21,    -1,     4,    21,   418,    -1,
       4,    21,   416,   423,    -1,     4,    22,   274,   416,   425,
      -1,     4,    54,   274,   416,   425,    -1,     4,    53,   274,
     416,   425,    -1,     4,    57,    21,    -1,     4,    57,    21,
     418,    -1,     4,    57,    21,   416,   423,    -1,     4,    57,
     274,   416,   425,    -1,     4,    64,   416,   423,   424,    -1,
       4,    68,   274,   416,   425,    -1,     4,    72,    -1,     4,
      82,    27,    -1,     4,    82,   122,    -1,     4,    82,   188,
      -1,     4,    82,   274,   416,   425,    -1,     4,    82,   326,
      -1,     4,    83,   155,    -1,     4,    83,    28,    -1,     4,
      83,   343,    -1,     4,    90,    21,    -1,     4,    90,    21,
     418,    -1,     4,    90,    21,   416,   423,    -1,     4,    90,
     274,   416,   425,    -1,     4,   120,   274,   416,   425,    -1,
       4,   121,   274,   416,   425,    -1,     4,   124,    21,    -1,
       4,   124,    21,   418,    -1,     4,   124,    21,   416,   423,
      -1,     4,   124,   274,   416,   425,    -1,     4,   144,    -1,
       4,   168,    -1,     4,   197,    27,    -1,     4,   197,   122,
      -1,     4,   197,   192,   416,   425,    -1,     4,   197,   260,
     416,   423,   424,    -1,     4,   207,   192,   406,   416,   425,
      -1,     4,   260,   301,    -1,     4,   260,   309,    -1,     4,
     260,   156,    -1,     4,   262,   260,   416,   423,   424,    -1,
       4,   268,   260,   416,   423,   424,    -1,     4,   268,   192,
     416,   425,    -1,     4,   268,   335,   416,   425,    -1,     4,
     269,    -1,     4,   269,   585,    -1,     4,   286,   145,    -1,
       4,   286,   192,   416,   425,    -1,     4,   286,   260,   416,
     423,   424,    -1,     4,   286,   326,    -1,     4,   298,    -1,
       4,   328,    -1,     4,   328,     4,    -1,     4,   330,    -1,
       4,   330,   285,    -1,     4,   343,    -1,     4,   354,    27,
      -1,     4,   354,   122,    -1,     4,   354,   192,   416,   425,
      -1,     4,   354,   260,   416,   423,   424,    -1,     4,   388,
      -1,     4,   101,    -1,   168,   575,    -1,   168,   238,    -1,
     238,    -1,   262,   297,   406,   406,    -1,   297,   297,   406,
     406,    -1,   267,    -1,   269,   585,    -1,   298,   576,    -1,
     298,   238,    -1,   306,   577,    -1,     5,    72,    -1,     5,
     144,    -1,     5,   176,    -1,     5,   269,   585,    -1,     5,
     328,    -1,     5,   328,   238,    -1,   328,    16,    -1,   328,
     107,   225,    -1,   388,    -1,   101,    -1,    32,    -1,   274,
      -1,   182,    -1,   247,    -1,    -1,   406,   406,    -1,    -1,
     406,   406,    -1,    -1,   330,    -1,    -1,    -1,   261,    -1,
     276,    -1,   350,    -1,    62,    -1,   146,    -1,   572,   416,
     423,   424,   408,   587,   594,    -1,   298,   572,   416,   423,
     424,   408,   587,   594,    -1,   572,     5,    -1,   572,     5,
       4,     5,   416,   423,    -1,   572,     4,    -1,   572,     4,
       4,     5,   416,   423,    -1,   139,     5,    -1,   139,     5,
       5,    -1,   406,   406,    -1,   148,    -1,    38,    -1,    43,
     406,   406,    -1,   221,   406,   406,    -1,   122,    -1,   339,
     416,   423,   415,    -1,   583,   584,    -1,   584,    -1,   585,
     403,   408,    -1,    72,   403,     5,    -1,   101,   403,     4,
       4,    -1,   388,   403,     4,    -1,   144,   403,     5,    -1,
     330,   403,     5,    -1,   597,    -1,   598,    -1,   232,    -1,
     298,    -1,   168,    -1,   100,    -1,   141,    -1,   116,    -1,
     224,    -1,   285,    -1,   108,    -1,   179,    -1,   316,    -1,
     134,    -1,   578,    -1,   578,   583,    -1,    -1,    -1,   588,
     592,    -1,     5,   572,   416,   423,   424,   408,    -1,   298,
       5,   572,   416,   423,   424,   408,    -1,   329,     5,    -1,
      16,    -1,   242,   406,   406,    -1,   340,    -1,   340,   406,
     406,    -1,   136,    -1,   191,    -1,   408,    -1,   330,   408,
      -1,   592,   593,    -1,   593,    -1,   585,   403,   408,    -1,
      -1,    -1,   595,   596,    -1,   596,   597,    -1,   597,    -1,
     328,   403,     5,    -1,    60,   403,   565,     5,     5,    -1,
      -1,    91,    -1,     4,    -1,   190,     4,    -1,    72,     5,
      -1,     4,    72,     5,    -1,    49,   420,    -1,     4,    49,
     420,    -1,   337,   406,    -1,     4,   337,   406,    -1,   353,
     408,    -1,     4,   353,   408,    -1,   306,    -1,     4,   306,
      -1,   167,    -1,     4,   167,    -1,   108,    -1,     4,   108,
      -1,   349,    -1,     4,   349,    -1,   114,    -1,     4,   114,
      -1,   336,    -1,     4,   336,    -1,    52,    -1,     4,    52,
      -1,    70,    -1,    72,     5,    -1,   208,   419,    -1,   275,
     406,   406,    -1,   326,   416,    -1,   337,   406,    -1,    49,
     420,    -1,   208,     4,    -1,   402,    -1,   400,    -1,   392,
      -1,   232,    -1,   406,   406,   406,   406,    -1,   406,   406,
      -1,   418,   406,   406,    -1,   416,   423,   415,    -1,   339,
     603,    -1,    42,   406,   406,    -1,   221,   604,    -1,   267,
     408,    -1,   406,   406,    -1,   418,   406,   406,    -1,   416,
     423,   415,    -1,    43,   406,   406,    -1,   406,   406,    -1,
     122,   406,   406,    -1,   408,    -1,   359,   417,   423,    -1,
       5,     4,     4,    -1,   348,    -1,    78,   608,    -1,   193,
       4,    -1,   281,     4,    -1,   292,   406,    -1,     4,     4,
       4,     4,     4,     4,     4,     4,     4,    -1,     4,     4,
       4,     4,     4,     4,    -1,    59,    -1,   158,    -1,   283,
      -1,    98,    -1,   168,   610,    -1,   298,   611,    -1,    43,
     406,   406,    -1,   221,   406,   406,    -1,   122,    -1,   304,
     122,    -1,    43,   406,   406,    -1,   221,   406,   406,    -1,
     122,    -1,   304,   122,    -1,   216,    -1,    12,    -1,   137,
      -1,   232,    -1,    36,    -1,   118,    -1,     4,    -1,    70,
      -1,    66,     5,    -1,   326,   416,    -1,   353,     4,     4,
       4,    -1,   326,   416,    -1,    66,     5,    -1,    66,   172,
      -1,    66,   291,    -1,   326,   416,    -1,   353,     4,     4,
       4,    -1,    66,     5,    -1,    66,   172,    -1,    66,   291,
      -1,    66,   351,    -1,   326,   416,    -1,   353,     4,     4,
       4,    -1,   406,    -1,   406,   106,    -1,   221,   620,    -1,
     339,   406,    -1,   339,   406,   106,    -1,    43,    -1,   406,
      -1,   122,    -1,    26,   623,    -1,   139,   624,    -1,   397,
     622,    -1,   237,   641,    -1,   123,   642,    -1,   255,     5,
      -1,   133,     5,    -1,    66,     5,    -1,   314,     4,    -1,
     133,     5,   434,    -1,    66,     5,   434,    -1,   314,     4,
     434,    -1,   283,    95,   631,    -1,   174,    95,   634,    -1,
     173,    95,   637,    -1,   625,    -1,   178,   625,    -1,   327,
     626,    -1,   310,   627,    -1,   129,    95,   628,    -1,   219,
     629,    -1,   283,   178,   632,    -1,   283,    95,   633,    -1,
     174,   178,   635,    -1,   174,    95,   636,    -1,   173,   178,
     638,    -1,   173,    95,   639,    -1,   278,   640,    -1,   133,
       5,    -1,    66,     5,    -1,   314,     4,    -1,   133,     5,
      -1,    66,     5,    -1,   314,     4,    -1,   133,     5,    -1,
      66,     5,    -1,   314,     4,    -1,   133,     5,    -1,    66,
       5,    -1,   314,     4,    -1,   178,   630,    -1,   133,     5,
       4,    -1,    66,     5,     4,    -1,   314,     4,     4,    -1,
     133,     5,    -1,    66,     5,    -1,   314,     4,    -1,   133,
       5,   434,    -1,    66,     5,   434,    -1,   314,     4,   434,
      -1,   133,     5,    -1,    66,     5,    -1,   314,     4,    -1,
     133,     5,    -1,    66,     5,    -1,   314,     4,    -1,   133,
       5,   434,    -1,    66,     5,   434,    -1,   314,     4,   434,
      -1,   133,     5,    -1,    66,     5,    -1,   314,     4,    -1,
     133,     5,    -1,    66,     5,    -1,   314,     4,    -1,   133,
       5,   434,    -1,    66,     5,   434,    -1,   314,     4,   434,
      -1,   133,     5,    -1,    66,     5,    -1,   314,     4,    -1,
     133,     5,    -1,    66,     5,    -1,   314,     4,    -1,   133,
       5,    -1,    66,     5,    -1,   314,     4,    -1,   133,     5,
     434,    -1,    66,     5,   434,    -1,   314,     4,   434,    -1,
     133,     5,     5,   434,    -1,   644,     4,     4,   406,   406,
     411,    -1,   644,     4,    -1,   108,    -1,    55,    -1,   341,
      -1,   152,    -1,   119,    -1,    -1,     4,   406,   406,   406,
     406,    -1,   236,    -1,   236,     4,   406,   406,   406,   406,
      -1,   139,   310,   646,    -1,   139,    64,    -1,   139,    64,
     406,   406,    -1,     4,    -1,     4,     4,    -1,   406,   416,
      -1,   406,   406,    -1,   339,   406,   406,    -1,   417,   423,
     424,    -1,    15,   651,    -1,   280,     4,    -1,   277,   650,
      -1,    23,   649,    -1,     4,     4,    -1,     4,     5,    -1,
     330,     4,     5,    -1,     4,     4,    -1,     4,     5,    -1,
     330,     4,     5,    -1,     4,    -1,     4,   417,   423,    -1,
     339,     4,   417,   423,    -1,   261,    70,    -1,   266,    -1,
     406,   406,    -1,   406,   406,    11,   406,   406,    -1,   406,
     406,    11,   418,   406,   406,    -1,   406,   406,    11,   416,
     423,   415,    -1,   339,   654,    -1,   138,    -1,   138,   406,
      -1,   406,   406,    -1,   406,   406,    11,   406,   406,    -1,
     406,   406,    11,   418,   406,   406,    -1,   406,   406,    11,
     416,   423,   415,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   512,   512,   513,   514,   515,   516,   517,   518,   519,
     520,   521,   522,   523,   524,   525,   526,   527,   528,   529,
     530,   531,   532,   533,   534,   535,   536,   537,   538,   539,
     540,   541,   542,   543,   544,   545,   546,   547,   548,   549,
     550,   551,   552,   553,   554,   555,   556,   557,   558,   559,
     560,   561,   562,   563,   564,   565,   566,   567,   568,   569,
     570,   571,   574,   575,   578,   579,   580,   581,   582,   583,
     584,   585,   586,   587,   588,   591,   593,   594,   595,   596,
     598,   599,   600,   601,   604,   605,   606,   607,   608,   611,
     612,   615,   616,   617,   620,   623,   626,   629,   641,   648,
     655,   663,   664,   665,   666,   667,   670,   671,   672,   673,
     674,   675,   676,   677,   678,   679,   680,   681,   682,   683,
     684,   685,   686,   687,   688,   689,   690,   691,   692,   693,
     694,   695,   696,   697,   700,   701,   704,   705,   706,   707,
     708,   709,   712,   713,   714,   715,   716,   717,   718,   719,
     720,   721,   722,   723,   724,   725,   726,   727,   728,   731,
     732,   733,   734,   735,   736,   737,   738,   739,   742,   743,
     744,   745,   746,   749,   750,   751,   752,   753,   754,   755,
     756,   759,   760,   761,   764,   765,   766,   767,   770,   771,
     772,   775,   776,   777,   780,   781,   782,   786,   787,   788,
     789,   790,   791,   792,   793,   794,   795,   796,   797,   800,
     801,   802,   803,   804,   805,   806,   807,   808,   811,   812,
     815,   816,   817,   818,   819,   820,   823,   824,   825,   826,
     829,   830,   831,   832,   833,   834,   837,   838,   839,   840,
     841,   842,   843,   844,   845,   846,   850,   851,   852,   853,
     856,   857,   860,   861,   864,   865,   868,   869,   872,   873,
     877,   878,   879,   880,   881,   882,   883,   884,   887,   888,
     891,   892,   893,   895,   897,   898,   899,   901,   905,   906,
     909,   910,   912,   915,   917,   923,   924,   925,   926,   929,
     930,   931,   934,   935,   936,   937,   938,   939,   940,   946,
     947,   950,   951,   952,   953,   954,   957,   958,   959,   960,
     963,   964,   969,   974,   981,   983,   985,   987,   989,   991,
     992,   993,   996,   998,  1000,  1002,  1004,  1007,  1008,  1009,
    1013,  1014,  1017,  1018,  1019,  1020,  1021,  1022,  1023,  1024,
    1027,  1028,  1029,  1030,  1032,  1036,  1039,  1042,  1048,  1054,
    1057,  1058,  1059,  1062,  1063,  1064,  1071,  1072,  1073,  1074,
    1077,  1078,  1081,  1082,  1085,  1086,  1087,  1091,  1093,  1095,
    1099,  1100,  1101,  1102,  1105,  1106,  1109,  1111,  1112,  1113,
    1114,  1117,  1118,  1120,  1121,  1122,  1125,  1127,  1129,  1130,
    1132,  1134,  1136,  1138,  1142,  1145,  1146,  1147,  1148,  1151,
    1152,  1155,  1156,  1159,  1160,  1161,  1162,  1163,  1164,  1165,
    1166,  1167,  1168,  1169,  1170,  1171,  1172,  1173,  1174,  1175,
    1176,  1177,  1178,  1179,  1180,  1181,  1182,  1183,  1184,  1185,
    1186,  1187,  1188,  1189,  1190,  1191,  1192,  1193,  1195,  1196,
    1197,  1198,  1199,  1200,  1201,  1203,  1204,  1205,  1208,  1210,
    1214,  1216,  1220,  1221,  1222,  1223,  1224,  1225,  1226,  1227,
    1230,  1231,  1232,  1235,  1236,  1239,  1240,  1242,  1244,  1245,
    1246,  1247,  1248,  1249,  1256,  1257,  1260,  1261,  1262,  1265,
    1266,  1269,  1272,  1273,  1275,  1279,  1280,  1281,  1282,  1285,
    1289,  1291,  1292,  1293,  1294,  1295,  1296,  1297,  1298,  1299,
    1300,  1301,  1302,  1303,  1304,  1305,  1308,  1309,  1310,  1313,
    1314,  1317,  1319,  1327,  1329,  1331,  1335,  1336,  1338,  1341,
    1344,  1345,  1349,  1351,  1354,  1359,  1360,  1361,  1365,  1366,
    1367,  1370,  1371,  1372,  1375,  1376,  1378,  1379,  1380,  1381,
    1382,  1383,  1384,  1385,  1386,  1387,  1389,  1390,  1393,  1394,
    1397,  1398,  1399,  1400,  1403,  1404,  1407,  1409,  1412,  1416,
    1417,  1418,  1420,  1422,  1426,  1427,  1428,  1431,  1432,  1433,
    1434,  1435,  1436,  1439,  1440,  1441,  1442,  1443,  1444,  1445,
    1448,  1449,  1452,  1455,  1456,  1457,  1460,  1463,  1464,  1465,
    1468,  1469,  1470,  1473,  1474,  1475,  1476,  1477,  1478,  1481,
    1482,  1483,  1484,  1485,  1486,  1487,  1488,  1491,  1492,  1493,
    1494,  1497,  1498,  1501,  1502,  1505,  1506,  1509,  1510,  1513,
    1514,  1517,  1518,  1519,  1520,  1523,  1524,  1527,  1528,  1531,
    1534,  1542,  1543,  1546,  1547,  1548,  1549,  1550,  1551,  1552,
    1553,  1554,  1555,  1556,  1557,  1558,  1559,  1560,  1561,  1562,
    1563,  1566,  1569,  1570,  1573,  1574,  1575,  1576,  1579,  1580,
    1581,  1582,  1585,  1586,  1587,  1588,  1589,  1590,  1591,  1594,
    1595,  1596,  1597,  1598,  1599,  1601,  1602,  1607,  1608,  1611,
    1613,  1615,  1618,  1619,  1620,  1621,  1622,  1623,  1624,  1627,
    1639,  1648,  1649,  1652,  1654,  1656,  1658,  1659,  1661,  1663,
    1665,  1667,  1669,  1670,  1671,  1674,  1675,  1676,  1677,  1678,
    1679,  1681,  1682,  1683,  1686,  1689,  1691,  1693,  1695,  1697,
    1699,  1701,  1703,  1706,  1708,  1710,  1712,  1713,  1714,  1715,
    1716,  1717,  1718,  1719,  1720,  1723,  1724,  1725,  1726,  1727,
    1728,  1729,  1731,  1733,  1734,  1735,  1738,  1739,  1740,  1741,
    1742,  1743,  1745,  1746,  1747,  1750,  1751,  1752,  1753,  1754,
    1757,  1760,  1763,  1766,  1769,  1772,  1775,  1778,  1781,  1786,
    1789,  1792,  1795,  1798,  1801,  1804,  1807,  1810,  1813,  1816,
    1821,  1824,  1827,  1830,  1833,  1836,  1839,  1842,  1845,  1850,
    1852,  1854,  1856,  1858,  1860,  1865,  1867,  1869,  1873,  1876,
    1879,  1882,  1885,  1888,  1891,  1894,  1897,  1900,  1903,  1908,
    1909,  1910,  1911,  1912,  1913,  1914,  1916,  1918,  1919,  1920,
    1923,  1924,  1925,  1926,  1927,  1928,  1930,  1931,  1932,  1935,
    1937,  1939,  1940,  1942,  1944,  1951,  1955,  1963,  1966,  1971,
    1972,  1974,  1982,  1983,  1985,  1987,  1992,  1993,  1994,  1997,
    2000,  2001,  2002,  2003,  2004,  2005,  2006,  2009,  2017,  2018,
    2019,  2020,  2022,  2024,  2025,  2025,  2026,  2027,  2028,  2029,
    2030,  2032,  2033,  2035,  2038,  2040,  2042,  2045,  2046,  2047,
    2050,  2053,  2056,  2060,  2063,  2066,  2069,  2073,  2078,  2083,
    2085,  2087,  2088,  2090,  2092,  2094,  2096,  2098,  2099,  2100,
    2102,  2104,  2106,  2110,  2115,  2117,  2119,  2121,  2123,  2125,
    2127,  2129,  2131,  2133,  2135,  2138,  2139,  2141,  2143,  2144,
    2146,  2148,  2149,  2150,  2152,  2154,  2155,  2156,  2158,  2159,
    2162,  2166,  2169,  2172,  2176,  2181,  2187,  2188,  2189,  2191,
    2192,  2193,  2197,  2199,  2200,  2201,  2204,  2207,  2210,  2213,
    2216,  2218,  2219,  2221,  2226,  2229,  2230,  2231,  2234,  2238,
    2239,  2241,  2242,  2243,  2245,  2246,  2248,  2249,  2250,  2255,
    2256,  2258,  2259,  2261,  2262,  2263,  2264,  2265,  2266,  2268,
    2270,  2272,  2273,  2274,  2276,  2278,  2279,  2280,  2281,  2282,
    2283,  2284,  2285,  2286,  2287,  2288,  2290,  2292,  2293,  2294,
    2295,  2297,  2298,  2299,  2300,  2301,  2303,  2304,  2305,  2306,
    2307,  2308,  2309,  2312,  2313,  2314,  2315,  2316,  2317,  2318,
    2319,  2320,  2321,  2322,  2323,  2324,  2325,  2326,  2327,  2328,
    2329,  2330,  2331,  2332,  2335,  2336,  2337,  2338,  2339,  2340,
    2348,  2355,  2364,  2373,  2380,  2385,  2390,  2397,  2405,  2413,
    2420,  2425,  2430,  2435,  2440,  2445,  2450,  2455,  2460,  2466,
    2476,  2486,  2496,  2503,  2513,  2523,  2532,  2544,  2557,  2563,
    2566,  2567,  2576,  2578,  2580,  2585,  2589,  2590,  2591,  2597,
    2599,  2601,  2604,  2605,  2606,  2607,  2608,  2609,  2610,  2613,
    2614,  2615,  2616,  2617,  2618,  2620,  2622,  2624,  2626,  2628,
    2630,  2632,  2634,  2636,  2639,  2640,  2641,  2642,  2644,  2647,
    2649,  2651,  2652,  2653,  2655,  2658,  2661,  2663,  2664,  2665,
    2666,  2667,  2669,  2670,  2671,  2672,  2673,  2674,  2675,  2677,
    2679,  2681,  2684,  2685,  2686,  2688,  2691,  2692,  2693,  2694,
    2695,  2697,  2700,  2704,  2705,  2706,  2707,  2710,  2713,  2716,
    2718,  2719,  2720,  2721,  2723,  2726,  2727,  2729,  2730,  2731,
    2732,  2733,  2735,  2736,  2737,  2739,  2742,  2743,  2744,  2745,
    2746,  2747,  2749,  2751,  2752,  2753,  2754,  2756,  2758,  2759,
    2760,  2761,  2762,  2763,  2765,  2766,  2768,  2769,  2772,  2773,
    2774,  2775,  2778,  2779,  2782,  2783,  2786,  2787,  2790,  2803,
    2804,  2808,  2809,  2813,  2814,  2817,  2821,  2827,  2829,  2832,
    2834,  2837,  2839,  2843,  2844,  2845,  2846,  2847,  2848,  2849,
    2853,  2854,  2857,  2858,  2859,  2860,  2861,  2862,  2863,  2864,
    2867,  2868,  2869,  2870,  2871,  2872,  2873,  2874,  2875,  2876,
    2877,  2878,  2881,  2882,  2885,  2886,  2886,  2889,  2891,  2893,
    2896,  2897,  2898,  2899,  2900,  2901,  2904,  2905,  2908,  2909,
    2912,  2916,  2917,  2917,  2920,  2921,  2924,  2927,  2931,  2932,
    2933,  2934,  2935,  2936,  2937,  2938,  2939,  2940,  2941,  2942,
    2944,  2945,  2946,  2947,  2948,  2949,  2950,  2951,  2952,  2953,
    2954,  2955,  2956,  2957,  2960,  2961,  2962,  2963,  2964,  2965,
    2966,  2967,  2973,  2974,  2975,  2976,  2979,  2981,  2982,  2987,
    2989,  2990,  2991,  2992,  2995,  2996,  3001,  3005,  3006,  3007,
    3010,  3011,  3016,  3017,  3020,  3022,  3023,  3024,  3029,  3031,
    3037,  3038,  3039,  3040,  3043,  3044,  3047,  3049,  3051,  3052,
    3055,  3057,  3058,  3059,  3062,  3063,  3064,  3067,  3068,  3069,
    3072,  3073,  3076,  3077,  3078,  3081,  3085,  3086,  3087,  3088,
    3089,  3092,  3093,  3094,  3095,  3096,  3097,  3100,  3101,  3102,
    3103,  3104,  3107,  3108,  3109,  3112,  3113,  3114,  3115,  3116,
    3117,  3120,  3121,  3122,  3125,  3127,  3129,  3131,  3132,  3133,
    3136,  3137,  3138,  3139,  3140,  3141,  3142,  3143,  3144,  3145,
    3146,  3147,  3148,  3151,  3152,  3153,  3156,  3157,  3158,  3161,
    3162,  3163,  3166,  3167,  3168,  3171,  3172,  3173,  3174,  3177,
    3178,  3179,  3182,  3184,  3186,  3190,  3191,  3192,  3195,  3196,
    3197,  3200,  3202,  3204,  3208,  3209,  3210,  3213,  3214,  3215,
    3218,  3220,  3222,  3226,  3227,  3228,  3231,  3232,  3233,  3236,
    3237,  3238,  3241,  3243,  3245,  3249,  3253,  3255,  3260,  3263,
    3264,  3265,  3266,  3269,  3270,  3273,  3275,  3277,  3278,  3279,
    3283,  3284,  3285,  3288,  3289,  3292,  3294,  3295,  3296,  3297,
    3300,  3301,  3302,  3305,  3306,  3307,  3310,  3311,  3316,  3318,
    3321,  3328,  3329,  3331,  3336,  3338,  3341,  3342,  3343,  3344,
    3346,  3351
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "REAL", "INT", "STRING", "ANGDEGREE",
  "ANGRADIAN", "SEXSTR", "HMSSTR", "DMSSTR", "ABOUT_", "AIP_", "ALLOC_",
  "ALLOCGZ_", "ALIGN_", "ALL_", "ALT_", "AMBIENT_", "AMPLIFIER_",
  "ANALYSIS_", "ANGLE_", "ANNULUS_", "APPEND_", "ARCMIN_", "ARCSEC_",
  "ARRAY_", "ARROW_", "AREA_", "ASDF_", "ASINH_", "AST_", "AUTO_", "AUX_",
  "AVERAGE_", "AXES_", "AZIMUTH_", "B1950_", "BACK_", "BACKGROUND_",
  "BAR_", "BASE_", "BBOX_", "BEGIN_", "BG_", "BIG_", "BIGENDIAN_", "BIN_",
  "BITPIX_", "BLEND_", "BLOCK_", "BORDER_", "BOTTOM_", "BOX_",
  "BOXANNULUS_", "BOXCAR_", "BOXCIRCLE_", "BPANDA_", "BUFFER_", "BW_",
  "CALLBACK_", "CANVAS_", "CATALOG_", "CELESTIAL_", "CENTER_", "CENTROID_",
  "CHANNEL_", "CHEVRON_", "CIRCLE_", "CIAO_", "CLEAR_", "CLIP_", "COLOR_",
  "COLORBURN_", "COLORDODGE_", "COLORBAR_", "COLORMAP_", "COLORSCALE_",
  "COLORSPACE_", "COLS_", "COLUMN_", "COMMAND_", "COMPASS_", "COMPOSITE_",
  "COMPRESS_", "CONTOUR_", "CONTRAST_", "COORDINATES_", "COPY_", "COUNT_",
  "CPANDA_", "CREATE_", "CROP_", "CROSS_", "CROSSHAIR_", "CUBE_",
  "CURSOR_", "CUT_", "CMYK_", "DARKEN_", "DASH_", "DASHLIST_", "DATA_",
  "DATAMIN_", "DATASEC_", "DEBUG_", "DEGREES_", "DEFAULT_", "DELETE_",
  "DEPTH_", "DETECTOR_", "DIAMOND_", "DIFFERENCE_", "DIM_", "DOWN_",
  "DS9_", "EDIT_", "ECLIPTIC_", "ELEVATION_", "ELLIPTIC_", "ELLIPSE_",
  "ELLIPSEANNULUS_", "END_", "ENVI_", "EPANDA_", "EPSILON_", "EQUATORIAL_",
  "ERASE_", "EXCLUSION_", "EXT_", "FADE_", "FACTOR_", "FALSE_", "FILE_",
  "FILL_", "FILTER_", "FIRST_", "FIP_", "FIT_", "FITS_", "FITSY_",
  "FIXED_", "FK4_", "FK5_", "FONT_", "FORMAT_", "FOOTPRINT_", "FROM_",
  "FRONT_", "FULL_", "FUNCTION_", "GALACTIC_", "GAUSSIAN_", "GET_", "GHS_",
  "GLOBAL_", "GLYPH_", "GRAPHICS_", "GRAY_", "GRID_", "GZ_", "HANDLE_",
  "HARDLIGHT_", "HAS_", "HEAD_", "HEADER_", "HEIGHT_", "HIDE_",
  "HIGHLITE_", "HISTEQU_", "HISTOGRAM_", "HORIZONTAL_", "HUE_", "HSV_",
  "HLS_", "ICRS_", "ID_", "IIS_", "IMAGE_", "INCLUDE_", "INCR_", "INFO_",
  "ITERATION_", "IRAF_", "IRAFMIN_", "J2000_", "KEY_", "KEYWORD_",
  "LABEL_", "LAYER_", "LAYERNO_", "LAST_", "LENGTH_", "LEVEL_", "LIGHTEN_",
  "LITTLE_", "LITTLEENDIAN_", "LINE_", "LINEAR_", "LIST_", "LOAD_",
  "LOCAL_", "LOG_", "LUMINOSITY_", "MACOSX_", "MAGNIFIER_", "MATCH_",
  "MAP_", "MARK_", "MARKER_", "MASK_", "MEDIAN_", "MESSAGE_", "METHOD_",
  "MINMAX_", "MINOR_", "MIP_", "MMAP_", "MMAPINCR_", "MOSAIC_", "MODE_",
  "MOTION_", "MULTICOLOR_", "MULTIPLY_", "MOVE_", "NAME_", "NAN_",
  "NATIVE_", "NAXES_", "NEW_", "NEXT_", "NO_", "NONE_", "NORMAL_",
  "NONNAN_", "NONZERO_", "NOW_", "NRRD_", "NUMBER_", "OBJECT_", "OFF_",
  "ON_", "ONLY_", "OPENARROW_", "OPENBOX_", "OPENCIRCLE_", "OPENTRIANGLE_",
  "OPTION_", "ORIENT_", "OVERLAY_", "PAN_", "PANNER_", "PARSER_", "PASTE_",
  "PERF_", "PHOTO_", "PHYSICAL_", "PIXEL_", "PLOT2D_", "PLOT3D_", "POINT_",
  "POINTER_", "POLYGON_", "POSTSCRIPT_", "POW_", "PRECISION_", "PRINT_",
  "PRESERVE_", "PROJECTION_", "PROPERTY_", "PUBLICATION_", "PROS_",
  "QUERY_", "RADIAL_", "RADIUS_", "RANGE_", "REGION_", "REPLACE_",
  "RESAMPLE_", "RESCAN_", "RESET_", "RESOLUTION_", "REVEAL_", "RGB_",
  "ROOT_", "ROTATE_", "RULER_", "SAMPLE_", "SAOIMAGE_", "SAOTNG_", "SAVE_",
  "SATURATION_", "SCALE_", "SCAN_", "SCIENTIFIC_", "SCOPE_", "SCREEN_",
  "SEGMENT_", "SELECT_", "SET_", "SEXAGESIMAL_", "SHAPE_", "SHADE_",
  "SHARED_", "SHIFT_", "SHMID_", "SHOW_", "SIGMA_", "SINH_", "SIZE_",
  "SLICE_", "SMMAP_", "SMOOTH_", "SOFTLIGHT_", "SOCKET_", "SOCKETGZ_",
  "SOURCE_", "SQRT_", "SQUARED_", "SSHARED_", "STATS_", "STATUS_",
  "STRENGTH_", "STYLE_", "SUM_", "SYNC_", "SYSTEM_", "TABLE_", "TAG_",
  "TEMPLATE_", "TEXT_", "THREADS_", "TIFF_", "THREED_", "THRESHOLD_",
  "THICK_", "TOP_", "TRANSPARENCY_", "TRIANGLE_", "TO_", "TOGGLE_",
  "TOPHAT_", "TRUE_", "TYPE_", "UNDO_", "UNHIGHLITE_", "UNLOAD_",
  "UNSELECT_", "UPDATE_", "UP_", "USER_", "VALUE_", "VAR_", "VIEW_",
  "VECTOR_", "VERSION_", "VERTEX_", "VERTICAL_", "WARP_", "WCS_", "WCSA_",
  "WCSB_", "WCSC_", "WCSD_", "WCSE_", "WCSF_", "WCSG_", "WCSH_", "WCSI_",
  "WCSJ_", "WCSK_", "WCSL_", "WCSM_", "WCSN_", "WCSO_", "WCSP_", "WCSQ_",
  "WCSR_", "WCSS_", "WCST_", "WCSU_", "WCSV_", "WCSW_", "WCSX_", "WCSY_",
  "WCSZ_", "WCS0_", "WFPC2_", "WIDTH_", "WIN32_", "XISF_", "XML_", "XY_",
  "YES_", "ZERO_", "ZMAX_", "ZSCALE_", "PIXMASK_", "ZOOM_", "FIELDS_",
  "'Y'", "'N'", "'X'", "'='", "$accept", "command", "numeric", "debug",
  "yesno", "fileNameType", "optangle", "angle", "sexagesimal", "hms",
  "dms", "coord", "coordSystem", "wcsSystem", "internalSystem", "maskType",
  "maskBlend", "scaleType", "minmaxMode", "skyFrame", "skyFormat",
  "skyDist", "shmType", "incrLoad", "layerType", "lineEnd", "pointShape",
  "pointSize", "analysisTask", "analysisMethod", "endian", "threed",
  "threedShade", "threedShadeNormal", "threedBorder", "threedCompass",
  "threedHighlite", "threedView", "bin", "binAbout", "binFactor",
  "binFunction", "binTo", "block", "blockTo", "clip", "clipScope",
  "clipMode", "clipMinMax", "clipZScale", "colormap", "colormapMotion",
  "colorscale", "ghsValue", "contour", "contourAux", "contourCreate",
  "contourDelete", "contourLoad", "contourClipMode", "contourClipScope",
  "contourMethod", "contourPaste", "contourSave", "contourStyle", "crop",
  "crop3d", "crosshair", "cube", "cutMethod", "fade", "fitsy", "get",
  "getHorzCut", "getVertCut", "getBin", "getBinCols", "getBlock",
  "getClip", "getClipMinMax", "getClipZScale", "getColorbar",
  "getColorMap", "getColorMapLevel", "getColorScale", "getColorScaleLevel",
  "getContour", "getContourClip", "getContourColorScale", "getCoord",
  "getCrop", "getCrosshair", "getCube", "getCursor", "getData", "getInfo",
  "getiis", "getIISFileName", "getFits", "getFitsExt", "getFitsHeader",
  "getFitsDepth", "getFitsFileName", "getFitsSlice", "getGrid", "getLayer",
  "getMask", "layerRef", "getPan", "getRGB", "getMultiColor", "getHLS",
  "getHSV", "getSmooth", "getThreed", "getThreedShade",
  "getThreedShadeNormal", "getThreedBorder", "getThreedCompass",
  "getThreedHighlite", "getThreedView", "getWCS", "getWCSAlign", "grid",
  "gridCreate", "gridType", "has", "hasBin", "hasContour", "hasFits",
  "hasMarker", "hasWCS", "iis", "iisSetFileName", "iiscursor", "load",
  "loadArr", "loadArrayRGBCube", "loadENVI", "loadFits", "loadFitsSlice",
  "loadFitsExtCube", "loadFitsMosaic", "loadFitsMosaicImageIRAF",
  "loadFitsMosaicIRAF", "loadFitsMosaicImageWCS",
  "loadFitsMosaicImageWFPC2", "loadFitsMosaicWCS", "loadFitsRGBCube",
  "loadFitsRGBImage", "loadNRRD", "loadAsdf", "loadXisf", "loadPhoto",
  "loadTiff", "loadIncr", "macosx", "magnifier", "match", "marker", "@1",
  "markerCallBack", "markerCentroid", "markerCreate", "compositeOperation",
  "markerCreateTemplate", "markerDelete", "markerEdit", "markerFormat",
  "markerGet", "markerGetCentroid", "markerGetHighlite", "markerGetSelect",
  "markerGetShow", "markerInitProp", "markerLayer", "markerList",
  "markerLoad", "markerMoveSelected", "markerProps", "markerProp",
  "markerProperty", "markerProperties", "markerQuery", "@2", "markerSave",
  "markerSelect", "markerShow", "queries", "query", "markerTags", "@3",
  "tags", "tag", "callback", "layer", "mask", "orient", "pan", "panTo",
  "panMotion", "panner", "postscript", "precision", "pscolorspace",
  "region", "regionHighlite", "regionSelect", "renderMethod",
  "renderBackground", "reveal", "rgb", "multicolor", "hls", "hsv",
  "rotate", "rotateMotion", "save", "savePixelMask", "saveArray",
  "saveFits", "saveFitsImage", "saveFitsTable", "saveFitsSlice",
  "saveFitsExtCube", "saveFitsMosaic", "saveFitsMosaicImage",
  "saveArrayRGBCube", "saveFitsRGBImage", "saveFitsRGBCube",
  "saveArrayHLSCube", "saveFitsHLSImage", "saveFitsHLSCube",
  "saveArrayHSVCube", "saveFitsHSVImage", "saveFitsHSVCube",
  "saveFitsResample", "saveNRRD", "saveENVI", "smooth", "smoothFunction",
  "update", "updateFitsSlice", "warp", "wcs", "wcsAppend", "wcsReplace",
  "wcsAlign", "win32", "zoom", "zoomTo", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   354,
     355,   356,   357,   358,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,   388,   389,   390,   391,   392,   393,   394,
     395,   396,   397,   398,   399,   400,   401,   402,   403,   404,
     405,   406,   407,   408,   409,   410,   411,   412,   413,   414,
     415,   416,   417,   418,   419,   420,   421,   422,   423,   424,
     425,   426,   427,   428,   429,   430,   431,   432,   433,   434,
     435,   436,   437,   438,   439,   440,   441,   442,   443,   444,
     445,   446,   447,   448,   449,   450,   451,   452,   453,   454,
     455,   456,   457,   458,   459,   460,   461,   462,   463,   464,
     465,   466,   467,   468,   469,   470,   471,   472,   473,   474,
     475,   476,   477,   478,   479,   480,   481,   482,   483,   484,
     485,   486,   487,   488,   489,   490,   491,   492,   493,   494,
     495,   496,   497,   498,   499,   500,   501,   502,   503,   504,
     505,   506,   507,   508,   509,   510,   511,   512,   513,   514,
     515,   516,   517,   518,   519,   520,   521,   522,   523,   524,
     525,   526,   527,   528,   529,   530,   531,   532,   533,   534,
     535,   536,   537,   538,   539,   540,   541,   542,   543,   544,
     545,   546,   547,   548,   549,   550,   551,   552,   553,   554,
     555,   556,   557,   558,   559,   560,   561,   562,   563,   564,
     565,   566,   567,   568,   569,   570,   571,   572,   573,   574,
     575,   576,   577,   578,   579,   580,   581,   582,   583,   584,
     585,   586,   587,   588,   589,   590,   591,   592,   593,   594,
     595,   596,   597,   598,   599,   600,   601,   602,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   629,   630,   631,   632,   633,   634,
     635,   636,   637,   638,   639,   640,   641,   642,   643,   644,
     645,   646,   647,   648,   649,   650,   651,   652,   653,   654,
      89,    78,    88,    61
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint16 yyr1[] =
{
       0,   404,   405,   405,   405,   405,   405,   405,   405,   405,
     405,   405,   405,   405,   405,   405,   405,   405,   405,   405,
     405,   405,   405,   405,   405,   405,   405,   405,   405,   405,
     405,   405,   405,   405,   405,   405,   405,   405,   405,   405,
     405,   405,   405,   405,   405,   405,   405,   405,   405,   405,
     405,   405,   405,   405,   405,   405,   405,   405,   405,   405,
     405,   405,   406,   406,   407,   407,   407,   407,   407,   407,
     407,   407,   407,   407,   407,   408,   408,   408,   408,   408,
     408,   408,   408,   408,   409,   409,   409,   409,   409,   410,
     410,   411,   411,   411,   412,   413,   414,   415,   415,   415,
     415,   416,   416,   416,   416,   416,   417,   417,   417,   417,
     417,   417,   417,   417,   417,   417,   417,   417,   417,   417,
     417,   417,   417,   417,   417,   417,   417,   417,   417,   417,
     417,   417,   417,   417,   418,   418,   419,   419,   419,   419,
     419,   419,   420,   420,   420,   420,   420,   420,   420,   420,
     420,   420,   420,   420,   420,   420,   420,   420,   420,   421,
     421,   421,   421,   421,   421,   421,   421,   421,   422,   422,
     422,   422,   422,   423,   423,   423,   423,   423,   423,   423,
     423,   424,   424,   424,   425,   425,   425,   425,   426,   426,
     426,   427,   427,   427,   428,   428,   428,   429,   429,   429,
     429,   429,   429,   429,   429,   429,   429,   429,   429,   430,
     430,   430,   430,   430,   430,   430,   430,   430,   431,   431,
     432,   432,   432,   432,   432,   432,   433,   433,   433,   433,
     434,   434,   434,   434,   434,   434,   435,   435,   435,   435,
     435,   435,   435,   435,   435,   435,   436,   436,   436,   436,
     437,   437,   438,   438,   439,   439,   440,   440,   441,   441,
     442,   442,   442,   442,   442,   442,   442,   442,   443,   443,
     444,   444,   444,   444,   444,   444,   444,   444,   445,   445,
     446,   446,   446,   446,   446,   447,   447,   447,   447,   448,
     448,   448,   449,   449,   449,   449,   449,   449,   449,   450,
     450,   451,   451,   451,   451,   451,   452,   452,   452,   452,
     453,   453,   453,   453,   454,   454,   454,   454,   454,   454,
     454,   454,   455,   455,   455,   455,   455,   456,   456,   456,
     457,   457,   458,   458,   458,   458,   458,   458,   458,   458,
     459,   459,   459,   459,   459,   460,   460,   460,   460,   460,
     461,   461,   461,   462,   462,   462,   463,   463,   463,   463,
     464,   464,   465,   465,   466,   466,   466,   467,   467,   467,
     468,   468,   468,   468,   469,   469,   469,   469,   469,   469,
     469,   470,   470,   470,   470,   470,   471,   471,   471,   471,
     471,   471,   471,   471,   472,   473,   473,   473,   473,   474,
     474,   475,   475,   476,   476,   476,   476,   476,   476,   476,
     476,   476,   476,   476,   476,   476,   476,   476,   476,   476,
     476,   476,   476,   476,   476,   476,   476,   476,   476,   476,
     476,   476,   476,   476,   476,   476,   476,   476,   476,   476,
     476,   476,   476,   476,   476,   476,   476,   476,   477,   477,
     478,   478,   479,   479,   479,   479,   479,   479,   479,   479,
     480,   480,   480,   481,   481,   482,   482,   482,   482,   482,
     482,   482,   482,   482,   483,   483,   484,   484,   484,   485,
     485,   486,   487,   487,   487,   488,   488,   488,   488,   489,
     490,   490,   490,   490,   490,   490,   490,   490,   490,   490,
     490,   490,   490,   490,   490,   490,   491,   491,   491,   492,
     492,   493,   493,   494,   494,   494,   495,   495,   495,   496,
     497,   497,   498,   498,   498,   499,   499,   499,   500,   500,
     500,   501,   501,   501,   502,   502,   502,   502,   502,   502,
     502,   502,   502,   502,   502,   502,   502,   502,   503,   503,
     504,   504,   504,   504,   505,   505,   506,   506,   506,   507,
     507,   507,   507,   507,   508,   508,   508,   509,   509,   509,
     509,   509,   509,   510,   510,   510,   510,   510,   510,   510,
     511,   511,   512,   513,   513,   513,   514,   515,   515,   515,
     516,   516,   516,   517,   517,   517,   517,   517,   517,   518,
     518,   518,   518,   518,   518,   518,   518,   519,   519,   519,
     519,   520,   520,   521,   521,   522,   522,   523,   523,   524,
     524,   525,   525,   525,   525,   526,   526,   527,   527,   528,
     528,   529,   529,   530,   530,   530,   530,   530,   530,   530,
     530,   530,   530,   530,   530,   530,   530,   530,   530,   530,
     530,   531,   532,   532,   533,   533,   533,   533,   534,   534,
     534,   534,   535,   535,   535,   535,   535,   535,   535,   536,
     536,   536,   536,   536,   536,   536,   536,   537,   537,   538,
     538,   538,   539,   539,   539,   539,   539,   539,   539,   539,
     539,   539,   539,   540,   540,   540,   540,   540,   540,   540,
     540,   540,   540,   540,   540,   541,   541,   541,   541,   541,
     541,   541,   541,   541,   542,   543,   543,   543,   543,   543,
     543,   543,   543,   543,   543,   543,   543,   543,   543,   543,
     543,   543,   543,   543,   543,   544,   544,   544,   544,   544,
     544,   544,   544,   544,   544,   544,   545,   545,   545,   545,
     545,   545,   545,   545,   545,   546,   546,   546,   546,   546,
     547,   547,   547,   547,   547,   547,   547,   547,   547,   548,
     548,   548,   548,   548,   548,   548,   548,   548,   548,   548,
     549,   549,   549,   549,   549,   549,   549,   549,   549,   550,
     550,   550,   550,   550,   550,   550,   550,   550,   551,   551,
     551,   551,   551,   551,   551,   551,   551,   551,   551,   552,
     552,   552,   552,   552,   552,   552,   552,   552,   552,   552,
     553,   553,   553,   553,   553,   553,   553,   553,   553,   554,
     554,   554,   554,   554,   554,   555,   555,   556,   556,   557,
     557,   557,   558,   558,   558,   558,   559,   559,   559,   560,
     561,   561,   561,   561,   561,   561,   561,   562,   563,   563,
     563,   563,   563,   563,   564,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   563,   565,   565,   565,   565,   565,   565,   565,
     565,   565,   565,   565,   565,   565,   565,   565,   565,   565,
     565,   565,   565,   565,   566,   566,   566,   566,   566,   566,
     567,   567,   567,   567,   567,   567,   567,   567,   567,   567,
     567,   567,   567,   567,   567,   567,   567,   567,   567,   567,
     567,   567,   567,   567,   567,   567,   567,   567,   567,   567,
     568,   568,   569,   569,   569,   569,   570,   570,   570,   571,
     571,   571,   572,   572,   572,   572,   572,   572,   572,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   574,   574,
     574,   574,   575,   575,   576,   576,   577,   577,   578,   579,
     579,   579,   579,   579,   579,   580,   580,   581,   581,   581,
     581,   581,   581,   582,   582,   582,   582,   582,   582,   582,
     583,   583,   584,   584,   584,   584,   584,   584,   584,   584,
     585,   585,   585,   585,   585,   585,   585,   585,   585,   585,
     585,   585,   586,   586,   587,   588,   587,   589,   589,   589,
     590,   590,   590,   590,   590,   590,   591,   591,   592,   592,
     593,   594,   595,   594,   596,   596,   597,   598,   599,   599,
     599,   599,   599,   599,   599,   599,   599,   599,   599,   599,
     599,   599,   599,   599,   599,   599,   599,   599,   599,   599,
     599,   599,   599,   599,   600,   600,   600,   600,   600,   600,
     600,   600,   601,   601,   601,   601,   602,   602,   602,   602,
     602,   602,   602,   602,   603,   603,   603,   604,   604,   604,
     605,   605,   605,   605,   606,   606,   606,   606,   607,   607,
     608,   608,   608,   608,   609,   609,   610,   610,   610,   610,
     611,   611,   611,   611,   612,   612,   612,   613,   613,   613,
     614,   614,   615,   615,   615,   616,   617,   617,   617,   617,
     617,   618,   618,   618,   618,   618,   618,   619,   619,   619,
     619,   619,   620,   620,   620,   621,   621,   621,   621,   621,
     621,   622,   622,   622,   623,   623,   623,   623,   623,   623,
     624,   624,   624,   624,   624,   624,   624,   624,   624,   624,
     624,   624,   624,   625,   625,   625,   626,   626,   626,   627,
     627,   627,   628,   628,   628,   629,   629,   629,   629,   630,
     630,   630,   631,   631,   631,   632,   632,   632,   633,   633,
     633,   634,   634,   634,   635,   635,   635,   636,   636,   636,
     637,   637,   637,   638,   638,   638,   639,   639,   639,   640,
     640,   640,   641,   641,   641,   642,   643,   643,   643,   644,
     644,   644,   644,   645,   645,   645,   645,   645,   645,   645,
     646,   646,   646,   647,   647,   648,   648,   648,   648,   648,
     649,   649,   649,   650,   650,   650,   651,   651,   651,   651,
     652,   653,   653,   653,   653,   653,   654,   654,   654,   654,
     654,   654
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     2,     2,     3,     3,     2,     1,     1,     2,
       3,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     1,     2,     3,     2,     2,     2,     3,
       2,     2,     2,     2,     3,     2,     2,     2,     3,     2,
       2,     2,     2,     2,     2,     1,     3,     2,     2,     2,
       2,     1,     2,     2,     2,     1,     2,     1,     2,     2,
       2,     2,     1,     1,     1,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     0,     2,     2,     1,     1,     0,
       1,     1,     1,     1,     1,     1,     1,     2,     2,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     0,     1,     1,     1,
       1,     1,     0,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     0,     1,     1,     1,     1,     1,     1,
       1,     0,     1,     1,     0,     1,     1,     1,     0,     1,
       1,     0,     1,     1,     0,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       1,     1,     1,     1,     1,     1,     1,     1,     0,     1,
       1,     1,     1,     1,     1,     1,     0,     1,     1,     1,
       0,     1,     1,     1,     1,     1,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     2,     2,
       1,     2,     1,     2,     1,     2,     1,     2,     2,     6,
       2,     4,     2,     2,     2,     3,     2,     2,     1,     2,
       1,     2,     4,     5,     2,     3,     5,     6,     1,     1,
       1,     7,    11,     8,    12,     1,     2,     2,     3,     1,
       1,     2,     2,     2,     2,     3,     3,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     2,     2,     2,     1,
       3,     2,     2,     2,     5,     9,     9,     9,     7,     1,
       2,     1,     5,     9,     9,     9,     7,     1,     2,     6,
       1,     1,     2,     3,     2,     2,     2,     2,     2,     2,
       3,     2,     3,     8,     8,    13,    13,    12,    12,     1,
       0,     1,     2,     1,     4,     6,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     4,     6,     3,     4,     5,
       1,     2,     4,     6,     0,     6,     8,     2,     3,     3,
       3,     0,     4,     4,     4,     4,     3,     3,     1,     3,
       5,     4,     4,     3,     2,     0,     1,     1,     1,     1,
       1,     3,     2,     0,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     1,     2,
       2,     2,     4,     3,     2,     2,     2,     2,     2,     1,
       3,     2,     2,     2,     2,     1,     2,     8,     2,     1,
       2,     1,     2,     1,     4,     3,     2,     1,     7,     8,
       7,     8,     1,     1,     1,     2,     1,     1,     2,     1,
       0,     2,     2,     1,     2,     0,     2,     2,     1,     1,
       2,     2,     2,     1,     1,     1,     1,     1,     1,     0,
       1,     2,     1,     4,     5,     0,     2,     1,     1,     5,
       2,     2,     2,     1,     1,     1,     1,     2,     1,     2,
       1,     1,     2,     1,     3,     1,     0,     1,     1,     0,
       1,     5,     6,     3,     6,     3,     1,     3,     1,     1,
       1,     3,     6,     7,     5,     2,     1,     5,     4,     1,
       3,     0,     1,     2,     1,     4,     1,     2,     1,     2,
       3,     2,     1,     2,     1,     4,     2,     1,     1,     3,
       1,     2,     3,     2,     0,     1,     1,     4,     2,     0,
       1,     3,     4,     4,     0,     1,     1,     1,     1,     2,
       2,     2,     2,     1,     1,     1,     1,     1,     1,     1,
       0,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     1,     2,     1,     2,
       2,     2,     2,     1,     1,     2,     1,     0,     1,     1,
       2,     0,     1,     0,     1,     0,     1,     0,     1,     0,
       1,     0,     2,     1,     2,     0,     1,     2,     1,     6,
       5,     1,     1,     1,     2,     2,     2,     1,     1,     1,
       1,     2,     1,     1,     1,     2,     1,     1,     1,     2,
       2,     2,     0,     1,     0,     1,     1,     1,     1,     1,
       1,     1,     1,     2,     2,     2,     1,     1,     2,     3,
       1,     2,     2,     4,     5,     1,    10,     1,     2,     3,
       3,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       3,     2,     2,     4,     4,     4,     3,     3,     5,     4,
       4,     4,     3,     3,     3,     3,     3,     3,     2,     2,
       4,     3,     3,     3,     3,     4,     4,     4,     4,     5,
       4,     6,     7,     4,     4,     5,     2,     3,     3,     3,
       3,     3,     3,     3,     2,     3,     3,     3,     3,     4,
       3,     5,     6,     3,     3,     4,     3,     3,     3,     3,
       3,     5,     3,     3,     4,     3,     2,     2,     1,     3,
       4,     4,     4,     4,     4,     6,     4,     4,     5,     4,
       4,     4,     4,     5,     4,     6,     7,     4,     4,     5,
       5,     5,     5,     5,     5,     7,     5,     5,     6,     4,
       4,     4,     4,     4,     6,     4,     4,     5,     5,     5,
       5,     5,     6,     5,     7,     8,     5,     5,     6,     3,
       3,     3,     3,     4,     3,     5,     6,     3,     3,     4,
       3,     3,     3,     3,     3,     5,     3,     3,     4,     4,
       4,     3,     5,     4,     4,     4,     6,     4,     6,     2,
       3,     4,     2,     4,     5,     6,     6,     6,     1,     1,
       1,     2,     2,     2,     3,     3,     2,    12,     2,     2,
       1,     3,     4,     2,     0,     3,     1,     2,     2,     2,
       2,     2,     4,     4,     4,     4,     3,     3,     4,     5,
       8,     6,     9,     6,     7,    10,    11,    12,     9,     5,
       6,     3,     5,     5,     5,     6,     5,     4,     4,     4,
       9,    10,    11,     9,     6,     6,     6,     6,     6,     6,
       6,     6,     6,     7,     7,     2,     4,     4,     4,     4,
       5,     4,     4,     5,     5,     3,     4,     4,     4,     7,
       9,     6,    10,    11,    12,     9,     3,     2,     3,     5,
       5,     7,     4,     3,     3,     6,     7,     8,     7,     7,
       4,     4,     4,     9,     4,     3,     4,     7,     7,     2,
       3,     3,     3,     4,     2,     2,     4,     4,    10,     3,
       4,     1,     3,     2,     2,     2,     2,     3,     5,     4,
       5,     2,     2,     2,     2,     3,     2,     2,     2,     3,
       2,     3,     4,     3,     3,     6,     4,     2,     3,     2,
       2,     4,     3,     3,     2,     3,     1,     2,     1,     2,
       2,     2,     3,     1,     1,     1,     1,     2,     1,     2,
       2,     1,     2,     2,     1,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     0,     1,     2,     2,     2,     3,
       5,     7,     7,     6,     5,     5,     6,     6,     6,     5,
       6,     6,     6,     6,     6,     6,     6,     6,     7,    11,
       7,     7,     7,     9,     9,    10,    12,    12,     3,     2,
       0,     1,     3,     4,     4,     4,     0,     1,     1,     4,
       4,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       1,     1,     1,     3,     3,     8,     6,    10,     7,     7,
       5,     6,     6,     3,     2,     2,     3,     4,     5,     5,
       5,     3,     4,     5,     5,     5,     5,     2,     3,     3,
       3,     5,     3,     3,     3,     3,     3,     4,     5,     5,
       5,     5,     3,     4,     5,     5,     2,     2,     3,     3,
       5,     6,     6,     3,     3,     3,     6,     6,     5,     5,
       2,     3,     3,     5,     6,     3,     2,     2,     3,     2,
       3,     2,     3,     3,     5,     6,     2,     2,     2,     2,
       1,     4,     4,     1,     2,     2,     2,     2,     2,     2,
       2,     3,     2,     3,     2,     3,     1,     1,     1,     1,
       1,     1,     0,     2,     0,     2,     0,     1,     0,     0,
       1,     1,     1,     1,     1,     7,     8,     2,     6,     2,
       6,     2,     3,     2,     1,     1,     3,     3,     1,     4,
       2,     1,     3,     3,     4,     3,     3,     3,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     2,     0,     0,     2,     6,     7,     2,
       1,     3,     1,     3,     1,     1,     1,     2,     2,     1,
       3,     0,     0,     2,     2,     1,     3,     5,     0,     1,
       1,     2,     2,     3,     2,     3,     2,     3,     2,     3,
       1,     2,     1,     2,     1,     2,     1,     2,     1,     2,
       1,     2,     1,     2,     1,     2,     2,     3,     2,     2,
       2,     2,     1,     1,     1,     1,     4,     2,     3,     3,
       2,     3,     2,     2,     2,     3,     3,     3,     2,     3,
       1,     3,     3,     1,     2,     2,     2,     2,     9,     6,
       1,     1,     1,     1,     2,     2,     3,     3,     1,     2,
       3,     3,     1,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     4,     2,     2,     2,     2,     2,
       4,     2,     2,     2,     2,     2,     4,     1,     2,     2,
       2,     3,     1,     1,     1,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     3,     3,     3,     3,     3,     3,
       1,     2,     2,     2,     3,     2,     3,     3,     3,     3,
       3,     3,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     3,     3,     3,     2,
       2,     2,     3,     3,     3,     2,     2,     2,     2,     2,
       2,     3,     3,     3,     2,     2,     2,     2,     2,     2,
       3,     3,     3,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     3,     3,     3,     4,     6,     2,     1,     1,
       1,     1,     1,     0,     5,     1,     6,     3,     2,     4,
       1,     2,     2,     2,     3,     3,     2,     2,     2,     2,
       2,     2,     3,     2,     2,     3,     1,     3,     4,     2,
       1,     2,     5,     6,     6,     2,     1,     2,     2,     5,
       6,     6
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,     0,     7,     8,     0,     0,     0,     0,
       0,   374,     0,     0,     0,     0,     0,     0,   403,     0,
       0,    23,     0,     0,     0,     0,     0,  1268,     0,     0,
       0,     0,  1199,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1199,    45,     0,     0,     0,     0,    51,     0,
       0,     0,    55,  1463,    57,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     3,
      62,    63,     0,     0,   285,     6,     0,     0,     0,     0,
       0,     0,     9,     0,     0,   319,   321,     0,     0,     0,
       0,     0,    11,   164,   167,   166,   159,   160,   161,   165,
     162,   163,   327,    12,     0,     0,     0,   350,     0,     0,
       0,     0,    13,     0,     0,     0,     0,   381,     0,    14,
      75,   104,     0,   134,   103,    83,   101,     0,    80,    82,
      78,   135,   102,    79,     0,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   129,   130,
     131,   132,   133,    76,    77,    81,   388,   173,   105,     0,
      15,     0,    16,    17,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     2,    64,   400,   399,    18,     0,
       0,    19,     0,     0,     0,   465,   479,     0,   485,     0,
       0,     0,     0,     0,     0,     0,   418,     0,   564,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1199,     0,
     429,     0,     0,   435,     0,     0,     0,   439,     0,   441,
       0,   443,     0,     0,   621,   447,    20,     0,   628,    21,
     633,     0,     0,   652,   637,   638,   639,   640,   654,   642,
     643,   647,   644,     0,   646,   648,     0,     0,    22,     0,
      24,     0,     0,     0,    26,     0,     0,     0,    27,     0,
     670,     0,     0,     0,   675,     0,    28,     0,  1270,   142,
    1292,     0,  1269,  1284,  1288,  1282,     0,  1280,  1290,     0,
    1286,     0,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,   849,    31,     0,     0,     0,     0,
       0,     0,   850,    32,     0,    33,  1203,  1204,  1200,  1201,
    1202,     0,   142,  1294,     0,   136,     0,     0,     0,    35,
       0,    37,     0,  1305,  1304,  1303,  1302,    39,     0,     0,
       0,     0,     0,   173,     0,    40,     0,  1323,     0,  1320,
      41,     0,     0,     0,     0,    44,     0,    43,    42,     0,
    1350,  1351,    47,     0,     0,     0,    48,     0,     0,  1367,
      49,     0,     0,     0,     0,     0,     0,    50,  1459,  1458,
    1462,  1461,  1460,    52,     0,    53,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    54,     0,     0,  1465,
      56,     0,     0,    58,     0,     0,     0,     0,   173,    59,
    1490,    60,     0,     0,    61,     1,     4,     5,   268,     0,
     260,     0,     0,   262,     0,   270,   263,   267,   278,   279,
     264,   280,     0,   266,     0,   289,   290,   287,   286,     0,
       0,   309,     0,   294,   302,   305,   304,   303,   301,   293,
     298,   299,   300,   292,     0,     0,     0,     0,     0,     0,
     297,    10,     0,     0,     0,     0,     0,     0,     0,     0,
     320,     0,     0,     0,   328,     0,     0,     0,   339,     0,
     349,   332,     0,   351,   334,   353,   335,   364,   336,     0,
       0,   337,     0,   370,   338,     0,    94,    95,    96,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     377,     0,     0,     0,     0,     0,   175,   180,   174,   176,
     179,   178,   177,     0,     0,   394,    69,    70,    71,    72,
      73,    65,    66,    67,    74,    68,     0,   402,   404,     0,
     460,   456,   452,   453,   457,   454,   459,   405,   463,     0,
     406,   356,   469,   473,   468,   359,   358,   357,     0,     0,
     407,   480,   409,     0,   408,   488,     0,   487,   410,   503,
     506,   493,   509,   494,   495,   496,   498,     0,   500,   501,
     505,   173,   411,     0,     0,   412,     0,     0,   173,   413,
     518,   173,   516,   414,   519,   416,   173,   520,   415,     0,
     173,     0,   417,   538,     0,   536,   554,     0,     0,     0,
     542,   534,     0,   544,   559,   547,   419,   565,   566,   420,
     421,     0,     0,   590,   591,   592,   424,   587,   588,   589,
     425,     0,   529,     0,   426,    84,   526,     0,   427,   428,
     580,   580,   567,   568,   580,   580,   432,     0,   579,   573,
     578,   574,   575,   576,   577,   431,   586,   433,   434,   582,
     436,     0,   583,   584,   585,   438,   598,   593,   594,   596,
     440,   604,   613,   615,   617,   603,   606,   607,   619,   442,
       0,     0,   625,   623,     0,   446,   173,   627,   634,     0,
     635,   653,   636,   655,   656,   657,   641,   658,   660,   659,
     661,   645,   649,   666,     0,     0,     0,   667,     0,   662,
     650,    25,  1361,  1362,  1363,  1364,  1365,     0,  1356,  1357,
    1358,  1359,     0,     0,     0,   672,   671,     0,     0,     0,
       0,    29,   142,  1293,     0,  1285,  1289,  1283,  1281,  1291,
       0,  1287,     0,   157,   150,   149,   147,   153,   154,   151,
     155,   148,   158,   144,   146,   156,   145,   152,   143,  1274,
    1272,  1271,  1276,  1278,   689,     0,     0,     0,     0,   682,
       0,     0,   683,     0,   684,     0,     0,     0,     0,     0,
       0,     0,   685,     0,   848,     0,   686,     0,   687,     0,
       0,     0,   688,   194,     0,     0,   691,     0,     0,   692,
       0,   853,   852,   851,     0,   856,     0,     0,     0,     0,
    1034,     0,     0,     0,   860,   864,   866,     0,  1076,     0,
       0,     0,     0,   971,     0,     0,     0,  1006,     0,     0,
       0,     0,     0,     0,     0,  1008,     0,     0,     0,    34,
    1300,  1295,  1301,   139,   140,   138,   141,   137,  1296,     0,
    1298,  1299,  1355,    38,     0,     0,     0,     0,  1312,  1313,
       0,   173,     0,  1310,  1307,     0,     0,     0,   173,  1330,
    1333,  1331,  1332,  1324,  1325,  1326,  1327,     0,     0,     0,
      46,  1352,  1353,     0,  1372,  1374,  1373,  1369,  1370,  1368,
       0,     0,     0,     0,     0,     0,  1375,     0,  1379,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1376,  1390,     0,     0,     0,  1378,  1380,     0,     0,
       0,  1377,  1457,  1348,  1349,  1347,   241,     0,   252,   237,
       0,   254,   238,     0,   256,   239,  1345,  1346,  1344,   240,
     243,     0,     0,     0,   246,   242,   244,   245,     0,     0,
     236,     0,  1468,     0,     0,     0,  1473,  1486,     0,     0,
    1476,     0,     0,  1479,     0,     0,  1478,  1477,   181,  1496,
       0,  1495,  1491,   269,   265,     0,   274,     0,   271,     0,
     288,   291,   168,   171,   172,   170,   169,   306,   307,   308,
     296,   295,   311,   313,   312,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   341,     0,
       0,   333,   352,     0,     0,     0,   173,     0,     0,     0,
     371,   378,   100,    97,    98,    99,   173,   380,   379,     0,
       0,     0,     0,     0,     0,     0,   393,     0,   389,   387,
     386,   401,   455,     0,     0,   458,   464,   474,   475,   470,
     471,   476,   478,   477,   472,   360,   361,   467,   466,   482,
     481,     0,   486,   491,     0,   507,   508,   492,   510,   499,
     497,   502,   490,     0,     0,   173,   173,   181,   181,   181,
     173,     0,     0,   173,   555,   537,   548,     0,   539,    84,
     550,     0,     0,   541,   543,   173,   560,     0,     0,   546,
       0,     0,   423,     0,   531,    88,    87,   525,     0,   581,
     570,   569,   571,   572,     0,     0,     0,     0,  1090,  1187,
    1092,  1091,     0,  1192,     0,  1170,     0,  1173,     0,     0,
    1194,  1196,     0,  1186,   430,     0,   595,   597,   614,   600,
     616,   601,   618,   602,   608,   611,   609,   605,   620,   599,
       0,     0,   445,   626,   622,   624,   181,   651,   663,   664,
     665,   668,     0,     0,     0,   681,   669,     0,     0,     0,
    1275,  1273,  1277,  1279,   690,     0,     0,     0,   194,   194,
     188,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   191,   191,   188,     0,     0,   188,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   734,
     758,     0,     0,     0,   726,     0,     0,     0,     0,   194,
     188,     0,     0,   839,     0,     0,     0,   195,   196,   842,
       0,     0,     0,     0,   854,   855,   173,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   915,     0,     0,     0,     0,     0,   937,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   959,     0,     0,
     964,   965,     0,     0,     0,   986,   988,   987,     0,   990,
       0,     0,   997,   999,  1000,     0,  1035,     0,     0,     0,
       0,   858,   859,  1084,  1082,  1087,  1086,  1085,  1083,  1088,
       0,   863,     0,     0,  1078,  1077,   867,     0,  1081,     0,
     868,   869,   870,   871,     0,     0,     0,     0,     0,   973,
       0,     0,   974,  1215,     0,  1218,  1214,     0,     0,     0,
     975,  1007,   976,  1233,  1238,  1235,  1241,  1234,  1232,  1239,
    1236,  1230,  1237,  1231,  1240,     0,     0,   981,     0,     0,
       0,     0,   982,  1250,  1254,  1255,     0,  1252,   983,     0,
    1256,   984,  1004,     0,     0,     0,  1009,  1010,  1011,  1297,
    1311,     0,     0,  1318,  1314,     0,     0,     0,  1309,  1308,
    1322,  1321,     0,     0,  1338,     0,     0,  1334,     0,  1342,
       0,     0,  1335,     0,  1371,   230,   230,     0,     0,     0,
     230,     0,  1404,     0,  1403,     0,     0,     0,     0,  1391,
       0,     0,     0,     0,  1395,     0,     0,     0,  1402,     0,
       0,     0,     0,     0,  1393,  1405,     0,     0,     0,  1392,
     230,   230,   230,  1382,  1381,  1383,     0,   253,   255,   257,
     247,     0,   250,   249,   248,     0,   258,     0,     0,    63,
       0,  1467,     0,  1474,   173,  1489,     0,  1480,  1481,     0,
    1483,  1484,     0,   182,   183,  1475,  1497,  1498,     0,   261,
       0,   275,     0,     0,     0,     0,   310,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   331,   330,     0,
     340,   342,     0,     0,     0,     0,     0,     0,   367,     0,
     173,     0,     0,     0,     0,     0,   173,     0,   392,     0,
     391,   462,   461,     0,     0,     0,   504,   173,     0,   181,
     515,   513,   517,   521,     0,     0,     0,   181,     0,   556,
     540,     0,   551,   553,   184,     0,     0,   422,     0,     0,
      63,     0,   530,    86,    85,     0,     0,  1105,     0,     0,
       0,     0,     0,     0,  1117,     0,     0,     0,  1167,     0,
       0,     0,  1136,  1137,     0,     0,     0,     0,     0,  1150,
       0,  1156,  1157,  1159,  1161,     0,  1166,  1178,  1179,  1180,
       0,  1182,     0,  1188,  1190,  1191,  1189,  1089,     0,  1169,
       0,  1168,  1104,     0,     0,  1174,     0,  1176,     0,  1175,
    1197,  1177,  1184,     0,     0,   612,   610,   444,     0,     0,
    1366,  1360,   679,   680,     0,   677,   673,     0,   194,   194,
     194,   696,   697,   190,   189,     0,   194,   194,   194,     0,
     704,   703,   702,   194,     0,   714,   191,   194,   194,   194,
     192,   193,   194,   194,     0,   194,   194,     0,   191,     0,
     727,     0,   733,     0,   732,   731,   730,     0,     0,     0,
     757,     0,   756,     0,   729,   728,     0,     0,     0,     0,
     191,   191,   188,     0,     0,   188,     0,     0,     0,   194,
     194,   831,     0,   194,   194,     0,   840,   194,     0,     0,
     194,     0,     0,   220,   221,   222,   223,   224,   225,     0,
      92,    93,    91,   877,     0,     0,     0,     0,     0,  1028,
    1026,  1021,     0,  1031,  1015,  1032,  1018,  1030,  1024,  1013,
    1027,  1016,  1014,  1033,  1029,     0,     0,   891,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   925,     0,     0,     0,     0,
     936,   938,     0,     0,     0,   944,   943,     0,     0,     0,
     209,     0,     0,     0,   173,     0,   955,     0,     0,     0,
       0,   960,   961,   962,     0,     0,     0,     0,   969,   985,
     989,   991,   994,   993,     0,     0,     0,   998,   876,  1036,
    1038,     0,  1037,   861,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1070,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     865,  1012,     0,     0,     0,     0,   972,     0,   173,  1211,
    1209,  1207,     0,     0,   173,  1213,   977,     0,     0,     0,
       0,  1249,     0,     0,  1257,  1002,  1003,     0,  1005,  1317,
    1319,  1316,  1315,  1306,     0,     0,     0,  1339,     0,     0,
    1343,  1354,   232,   233,   234,   235,   231,  1385,  1384,     0,
       0,     0,  1389,     0,     0,     0,  1388,     0,     0,     0,
    1387,  1386,   230,     0,     0,     0,  1394,     0,     0,     0,
    1401,     0,     0,     0,  1400,     0,     0,     0,  1399,     0,
       0,     0,  1398,     0,     0,     0,     0,     0,  1415,     0,
    1450,  1449,  1451,     0,     0,     0,  1397,     0,     0,     0,
    1396,  1410,  1409,  1411,  1407,  1406,  1408,  1453,  1452,  1454,
       0,   251,     0,     0,  1469,  1471,  1472,     0,  1487,   173,
    1482,  1485,     0,     0,   173,     0,     0,     0,   272,     0,
       0,     0,     0,   314,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   363,   362,     0,     0,
     354,   365,   173,   368,   372,     0,   383,   385,   384,   382,
     173,   390,     0,     0,     0,   181,   173,     0,     0,     0,
       0,   535,   549,   558,     0,   552,   186,   187,   185,   545,
       0,   561,     0,     0,   528,   533,    84,     0,     0,     0,
       0,     0,     0,   173,  1106,     0,     0,     0,  1111,     0,
     173,     0,  1118,  1119,  1120,     0,  1122,  1124,  1123,  1125,
    1126,     0,     0,     0,  1132,     0,  1138,  1139,     0,     0,
       0,  1145,  1143,  1144,     0,     0,     0,     0,  1151,  1152,
       0,     0,  1155,  1158,  1160,  1162,  1163,     0,     0,  1181,
    1183,     0,  1103,  1093,  1193,  1094,     0,     0,  1195,  1185,
       0,     0,   631,   632,     0,   674,   678,     0,   693,   694,
     695,   194,   699,   700,   701,     0,     0,     0,   708,   709,
     188,     0,     0,     0,   835,     0,   194,   715,   716,   717,
     718,   720,   191,   723,   724,     0,   194,     0,     0,     0,
     191,   191,   188,     0,     0,     0,     0,     0,     0,     0,
     191,   191,   188,     0,     0,   188,     0,     0,     0,     0,
     191,   191,   188,     0,     0,     0,     0,   755,     0,   759,
       0,     0,     0,     0,     0,   191,   191,   188,     0,     0,
     188,     0,     0,     0,     0,     0,   191,   191,   188,     0,
       0,   188,     0,   191,   735,   736,   737,   738,   740,     0,
     743,   744,     0,   191,     0,     0,   829,   830,   194,   833,
     834,   841,   843,     0,   194,   837,     0,     0,   874,   173,
     878,     0,     0,     0,     0,     0,     0,     0,  1020,  1017,
    1023,  1022,  1019,  1025,     0,     0,     0,   197,   199,   208,
     204,   201,   202,   198,   200,   205,   203,   207,   206,     0,
       0,     0,   173,   898,   897,   899,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   970,
     916,   917,   918,     0,   922,   919,   921,     0,     0,   927,
     926,   928,     0,     0,     0,     0,     0,     0,     0,   173,
     173,   942,   952,   215,   211,   216,   210,   213,   212,   217,
     214,   950,   951,   173,     0,     0,   954,   956,   173,   173,
       0,   963,   966,   967,   173,   173,   992,   996,   875,  1039,
     862,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1071,  1198,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1069,     0,     0,     0,     0,     0,   872,   873,   173,   181,
    1212,     0,     0,  1216,  1217,     0,     0,   979,     0,   173,
       0,  1251,  1253,  1001,     0,  1336,  1337,  1340,  1341,   230,
     230,   230,   230,   230,   230,   230,   230,   230,  1455,  1413,
    1412,  1414,  1447,  1446,  1448,  1444,  1443,  1445,  1438,  1437,
    1439,  1435,  1434,  1436,  1417,  1416,  1420,  1419,  1421,  1418,
    1429,  1428,  1430,  1426,  1425,  1427,     0,     0,  1464,     0,
    1488,     0,   173,     0,  1492,     0,     0,   276,     0,   273,
       0,     0,     0,     0,     0,   322,     0,     0,     0,     0,
       0,     0,   329,     0,     0,     0,   173,     0,   369,     0,
       0,   375,   167,   160,     0,   483,     0,   511,   181,   184,
       0,     0,   524,     0,   562,   563,     0,   527,     0,     0,
       0,     0,     0,     0,   173,  1107,   184,   184,   184,   173,
    1112,   184,   181,   184,   184,   173,  1127,   184,   184,   184,
     173,  1133,   184,   184,   173,     0,   173,   184,   173,   184,
     184,   173,   184,   173,     0,  1171,  1172,     0,     0,   630,
       0,   698,   705,   706,   707,     0,   711,   712,   713,   194,
     719,   194,   191,   725,   746,   747,   748,   749,   750,     0,
     752,   753,   191,   191,   809,   810,   811,   812,   814,     0,
     817,   818,     0,   191,   820,   821,   822,   823,   824,     0,
     826,   827,   191,     0,     0,     0,   191,   191,   188,     0,
       0,     0,     0,     0,     0,   191,   191,   188,     0,     0,
       0,     0,     0,     0,   191,   191,   188,     0,     0,     0,
     191,   194,   194,   194,   194,   194,     0,   194,   194,     0,
     191,   191,   194,   194,   194,   194,   194,     0,   194,   194,
       0,   191,   739,   191,     0,   745,     0,     0,   832,   194,
     844,   194,     0,   879,   184,     0,     0,   184,     0,     0,
       0,   889,   184,   892,   893,   894,   184,   896,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   920,   923,   924,     0,   184,     0,     0,     0,   939,
     940,     0,     0,   181,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1242,  1068,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   173,     0,
       0,    89,     0,     0,  1079,  1080,   181,     0,     0,     0,
    1219,   978,   980,   181,   173,  1329,  1441,  1440,  1442,  1432,
    1431,  1433,  1423,  1422,  1424,  1456,     0,  1466,  1499,     0,
       0,  1494,  1493,   277,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   318,     0,     0,     0,     0,   355,   366,
     373,   184,   484,   489,   512,   514,     0,   522,   557,   173,
       0,     0,     0,     0,     0,     0,   173,  1100,  1108,  1110,
    1109,  1113,  1114,  1115,  1116,  1121,  1128,  1129,  1130,  1131,
    1134,  1135,  1140,   181,   184,   181,  1148,   181,  1149,  1153,
     181,  1164,   181,   173,     0,   173,     0,   629,     0,   710,
     836,   721,   194,   191,   754,   813,   191,     0,   819,   191,
     828,   194,   194,   194,   194,   194,     0,   194,   194,   191,
     194,   194,   194,   194,   194,     0,   194,   194,   191,   194,
     194,   194,   194,   194,     0,   194,   194,   191,   194,   769,
     770,   771,   772,   774,   191,   777,   778,     0,   194,   194,
     798,   799,   800,   801,   803,   191,   806,   807,     0,   194,
     741,   191,   846,   847,   845,   838,   173,   881,     0,   184,
     883,     0,   173,     0,   890,   895,   173,     0,   904,   905,
     906,   907,   911,   912,   908,   909,   910,     0,     0,   184,
     931,     0,   173,     0,     0,   945,     0,   184,     0,     0,
     184,   184,     0,   995,     0,   218,   218,     0,     0,   218,
       0,   218,  1198,     0,     0,     0,     0,     0,     0,     0,
       0,  1243,  1221,     0,  1228,  1229,     0,   218,   218,     0,
       0,     0,     0,     0,  1198,     0,     0,     0,  1198,     0,
    1072,     0,     0,     0,  1198,    90,     0,   218,     0,  1245,
     173,   173,     0,   181,     0,   259,  1501,  1500,     0,     0,
     281,     0,     0,     0,     0,     0,   326,     0,     0,     0,
       0,     0,   376,   523,     0,   395,     0,  1096,     0,   226,
       0,  1101,  1141,  1142,  1146,  1147,  1154,  1165,  1102,   437,
       0,   395,     0,   722,   751,   815,   191,   825,   760,   761,
     762,   763,   764,   191,   766,   767,   194,   789,   790,   791,
     792,   793,   191,   795,   796,   194,   780,   781,   782,   783,
     784,   191,   786,   787,   194,   773,   194,   191,   779,   802,
     194,   191,   808,   742,     0,   184,   884,     0,     0,     0,
       0,     0,   913,   914,   929,     0,     0,     0,   941,   946,
       0,   948,     0,   957,   958,   949,   184,     0,   219,  1198,
    1198,    89,     0,  1198,     0,  1198,  1040,   173,     0,     0,
       0,     0,     0,     0,     0,  1220,     0,     0,  1198,  1198,
      89,     0,     0,     0,  1198,  1198,  1044,  1198,     0,     0,
    1045,  1198,  1075,  1073,  1074,  1049,  1198,  1198,  1245,  1261,
       0,  1210,  1208,  1247,     0,     0,     0,     0,   283,   316,
     317,     0,     0,     0,   315,   343,   344,     0,   395,   396,
     398,   397,   448,     0,     0,   227,   229,   228,  1098,  1099,
     395,   450,     0,   816,   194,   768,   194,   797,   194,   788,
     775,   194,   804,   194,     0,   880,   184,   184,     0,   184,
       0,   184,   184,     0,   947,   184,     0,  1198,  1055,  1051,
    1198,     0,  1056,     0,  1050,  1198,     0,  1223,     0,  1226,
    1266,  1227,  1225,  1222,     0,  1053,  1052,  1198,     0,     0,
    1198,  1057,  1047,  1043,  1198,   173,  1046,  1048,  1054,  1261,
    1205,     0,     0,  1246,  1259,  1248,  1328,     0,     0,   324,
     325,   323,   356,   359,   357,     0,     0,   449,  1095,   173,
     451,   676,   765,   794,   785,   776,   805,   184,   882,   888,
       0,   903,   900,   930,   935,     0,   953,     0,  1062,  1042,
      89,     0,  1060,     0,  1224,     0,  1041,    89,     0,  1058,
    1061,     0,  1206,  1263,  1265,     0,  1258,     0,     0,     0,
       0,     0,     0,   226,     0,   885,   173,   901,   932,   968,
    1198,     0,  1267,     0,  1198,     0,   184,  1264,  1260,   282,
       0,     0,     0,     0,     0,  1097,   857,   173,   886,   902,
     173,   933,  1064,     0,  1198,  1063,     0,     0,   284,   348,
       0,   347,     0,   887,   934,    89,  1065,    89,  1198,   346,
     345,  1198,  1198,  1059,  1067,  1066
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    59,  1702,   184,   166,  1107,  2914,  2915,   500,   501,
     502,   503,   167,   168,   169,   848,   759,   102,   987,   523,
    1465,  2009,  1625,  1642,  1229,  2229,  2281,  3029,  1699,  3098,
    1877,   396,   945,  1443,   929,   932,   935,   950,    69,   420,
     426,   430,   433,    75,   437,    82,   453,   449,   443,   460,
      92,   470,   103,  1489,   112,   478,   481,   484,   486,   559,
    1057,  1978,   488,   491,   494,   119,   510,   170,   172,  3092,
     188,   191,   236,  1102,  1152,   547,  1045,   550,   560,  1049,
    1054,   562,   564,  1060,   568,  1062,   582,  1067,  1069,   585,
     589,   593,   595,   598,   602,   638,   634,  1542,   616,  1088,
    1093,  1085,  1530,  1099,   619,   646,   655,  1110,   660,   665,
     657,   630,   626,   670,   679,  1147,  1606,  1139,  1141,  1143,
    1149,   685,  1154,   239,   687,  2084,   258,   690,   692,   696,
     701,   710,   276,  1616,   725,   303,   769,  1630,   774,   782,
    1214,  1650,  1209,  2147,  1662,  1660,  2149,  1210,  1652,  1654,
     788,   772,   799,   792,   796,   786,   305,   313,   315,   839,
    1302,  1725,  1291,  1830,  2312,  2330,  1306,  1310,  1300,  1134,
    1587,  1591,  1599,  1601,  2651,   321,  1319,  1322,  1330,  2891,
    2892,  2893,  2652,  3069,  3070,  1352,  1358,  1361,  3163,  3164,
    3160,  3161,  3213,  2894,  2895,   292,   329,   337,   345,   863,
     858,   350,   355,   357,   873,   880,  1387,  1392,   939,   926,
     362,   366,   331,   268,   264,   370,   887,   377,   921,   896,
     911,   912,  1429,  1424,  1896,  1414,  1918,  1890,  1930,  1926,
    1886,  1912,  1908,  1882,  1904,  1900,  1418,   916,   898,   383,
     384,   400,  1451,   403,   409,   963,   966,   960,   411,   414,
     971
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -2987
static const yytype_int16 yypact[] =
{
    5760,    52,   486,    89, -2987, -2987,  1337,  -253,  1280,  1078,
    1208,   226,   407,   143,   362,    13,   864,   534,  5900,   508,
    1530, -2987,    44,    -9,   208,  1400,   173,   793,    25,   -73,
     482,   235,   550,   746,  -110,   176,   526,  3350,    42,   970,
     322,   422,   550, -2987,   505,   244,   211,     5, -2987,   468,
     562,  1296, -2987,   837, -2987,   117,  4011,   233,   136,   631,
     156,  1046,   297,   668,   653,   146,   689,     3,   974, -2987,
   -2987, -2987,   287,   988,  1001, -2987,   391,     8,   362,   504,
     119,    69, -2987,   706,  1001, -2987, -2987,  1001,  1001,   676,
     716,  1001, -2987, -2987,  1001, -2987, -2987,  1001, -2987, -2987,
   -2987, -2987, -2987, -2987,   328,    62,   732,   711,   745,   749,
     152,   606, -2987,  1001,  1652,  1001,  1001,  1346,  1001, -2987,
   -2987, -2987,   583, -2987, -2987, -2987, -2987,  5139, -2987, -2987,
   -2987, -2987, -2987, -2987,  1001, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987,  1525, -2987,  1001,
   -2987,   802, -2987, -2987,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362, -2987, -2987, -2987, -2987, -2987,   681,
     853, -2987,   759,  1703,   448,    35,   578,   768,    11,  4389,
     216,  5193,  5110,   936,  5139,  3406, -2987,   879,  -140,   903,
    1008,   892,   262,   266,   597,   566,   994,   511,   550,  1321,
   -2987,   692,   943, -2987,   757,   724,   372, -2987,   339, -2987,
    1035, -2987,    43,   958,   821, -2987, -2987,  5417, -2987, -2987,
   -2987,   998,   995,  1067, -2987, -2987, -2987, -2987,   594, -2987,
   -2987, -2987, -2987,   -99, -2987, -2987,  5417,  4613, -2987,  1106,
   -2987,    56,  5417,  1127, -2987,    63,  5417,  1133, -2987,    36,
   -2987,  1135,  1146,    75, -2987,  1001, -2987,  1158,  1551,  1786,
   -2987,  1181, -2987, -2987, -2987, -2987,  1178, -2987, -2987,  1001,
   -2987,   362, -2987,  1191,   756,   300,  1199,   980,   811,  1204,
     131,   258,   495, -2987, -2987, -2987,  1198,  1207,   362,   362,
    1001,  1001, -2987, -2987,  1209, -2987, -2987, -2987, -2987, -2987,
   -2987,  3217,  1786, -2987,  1215,   133,  1001,  5417,  1001, -2987,
    5417, -2987,  1222, -2987, -2987, -2987, -2987, -2987,  1001,  1291,
     362,  3378,  1001,  1525,  1001, -2987,  1235, -2987,  4170, -2987,
   -2987,   532,  1242,  1250,  1001, -2987,  1274, -2987, -2987,   356,
   -2987, -2987, -2987,  1286,  5417,  1281, -2987,  1396,  1001,  1187,
   -2987,  1370,  1168,  1719,   -38,  1298,   605, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987,  1304, -2987,     9,   242,   291,   333,
     882,  1001,    78,  1306,  1001,   288, -2987,  1001,    83,  1310,
   -2987,  1001,  1001, -2987,    10,    32,    40,  1340,  1525, -2987,
   -2987, -2987,  1086,  1001, -2987, -2987, -2987, -2987, -2987,  1001,
   -2987,  1344,  1300, -2987,  1001,  1486, -2987, -2987, -2987, -2987,
   -2987, -2987,  1001, -2987,   362, -2987,  1001, -2987, -2987,   628,
     628, -2987,  1347, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987,  1115,  1001,  1001,  1367,  1377,  1390,
   -2987, -2987,  1001,  1001,  1001,  1001,  1001,  1001,  1393,  1001,
   -2987,  1405,  1001,  1001, -2987,  1407,  1411,  1418, -2987,  1428,
   -2987, -2987,  1430,  1444, -2987,  1229, -2987,  1399, -2987,  5417,
    1351, -2987,   125, -2987, -2987,  1001, -2987, -2987, -2987,  1001,
    1442,  1445,  1445,  5417,  1001,  1001,  1001,  1001,  1001,  1001,
   -2987,  1001,  5139,  1652,  1001,  1001, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987,  1652,  1001, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987,  1454, -2987, -2987,  1153,
     120, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,  1072,
   -2987,   -85, -2987, -2987, -2987,  1287, -2987,   601,   731,   731,
   -2987, -2987, -2987,  1480, -2987, -2987,  1483, -2987, -2987,   -23,
     -34, -2987,  1311, -2987, -2987, -2987, -2987,  1307, -2987,  1511,
   -2987,  1525, -2987,  1001,  1001, -2987,  5417,  5417,  1525, -2987,
   -2987,  1525, -2987, -2987, -2987, -2987,  1525, -2987, -2987,  5417,
    1525,  1001, -2987, -2987,  5417, -2987,  1520,   543,  1305,    16,
   -2987, -2987,  1309,  5417,   154, -2987, -2987, -2987, -2987, -2987,
   -2987,  1527,  1541, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987,  1537, -2987,  1325, -2987,   -41, -2987,  1001, -2987, -2987,
    1548,  1548, -2987, -2987,  1548,  1548, -2987,  1154, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987,    43, -2987, -2987, -2987, -2987, -2987, -2987,  1358,  1361,
   -2987, -2987,  1512,  1514,  1517, -2987, -2987,    31,  1334, -2987,
    1001,  1592,  1338, -2987,  4170, -2987,  1525, -2987, -2987,  1597,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987,  5417,  5417,  5417, -2987,  5417, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987,  1602, -2987, -2987,
   -2987, -2987,  1609,  1615,   362, -2987, -2987,  1622,  1624,  1406,
    1001, -2987,  1786, -2987,  1643, -2987, -2987, -2987, -2987, -2987,
    1001, -2987,   362, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987,  1646,   237,  1556,  1557,  1559, -2987,
    1659,  4170, -2987,  1661, -2987,   524,  1576,   440,   501,  5351,
     510,  1665, -2987,  1671, -2987,  1677, -2987,   255, -2987,  1678,
    4170,  1680, -2987,   727,  4170,  1681, -2987,  1683,  4170, -2987,
    1693, -2987, -2987, -2987,  1001, -2987,  4170,  5078,  1448,  1378,
     978,  1699,   411,  1598, -2987, -2987, -2987,  1701,    71,   539,
    1705,  1707,    37,  1001,   274,   826,   831,  5417,   362,  2051,
     607,    54,    87,   302,    30, -2987,  1700,  1704,  1715, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,  1001,
   -2987, -2987, -2987, -2987,  1001,  1001,  1001,  1001, -2987, -2987,
    1001,  1525,  1001, -2987,  1001,  1652,  1001,  1720,  1525, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987,  1721,   191,   403,
   -2987, -2987, -2987,  1732, -2987, -2987, -2987, -2987,  1632, -2987,
    1738,  1739,  1642,  1650,  1655,  1743, -2987,  1748, -2987,  1753,
    1667,  1755,   808,   815,   771,   579,   873,   904,   896,  1759,
     924, -2987, -2987,  1764,  1766,  1768, -2987, -2987,  1770,  1771,
    1769, -2987,  1774, -2987, -2987, -2987, -2987,  1775, -2987, -2987,
    1778, -2987, -2987,  1789, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987,  1001,   477,  1001, -2987, -2987, -2987, -2987,  1001,  1001,
   -2987,  1001,  1001,  1373,  1001,  1001, -2987,  4170,  1709,  1793,
   -2987,  1386,  1796, -2987,  1402,  1797, -2987, -2987,   -42,  1001,
    1001, -2987,  1792, -2987, -2987,  1801,  1536,  1001,  1799,   158,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987,  1813,  1822,  1001,  1001,  1001,
    1001,  1001,  1823,  1001,  1828,  1001,  1285,  1830,  1824,  1088,
    1832, -2987, -2987,   362,  1833,  1842,  1525,  1846,  5417,  1843,
   -2987, -2987, -2987, -2987, -2987, -2987,  1525, -2987, -2987,  1001,
    1001,  1001,  5417,  1001,  1652,  1001, -2987,  1001, -2987, -2987,
   -2987, -2987, -2987,  1850,  1856, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,   216,
   -2987,  1001, -2987, -2987,  1860, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987,  5417,  1001,  1525,  1525,   -42,   -42,   -42,
    1525,  1652,  1001,  1525, -2987, -2987, -2987,  1001, -2987,   -41,
    1682,  1862,  1864, -2987, -2987,  1525, -2987,  1676,  1692, -2987,
    1867,  1868, -2987,  1870,  1561,  1831,  1834, -2987,  1001, -2987,
   -2987, -2987, -2987, -2987,  2871,  1004,  1558,   640, -2987, -2987,
   -2987, -2987,  1001,   622,  1219, -2987,  1579, -2987,  2051,  1580,
     682,  1549,   110, -2987, -2987,  1001, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987,  1560, -2987, -2987, -2987, -2987,
    1001,  1875, -2987, -2987, -2987, -2987,   -42, -2987, -2987, -2987,
   -2987, -2987,  1877,  1879,  5272, -2987, -2987,  1880,  1885,  1001,
   -2987, -2987, -2987, -2987, -2987,  1886,  1889,  1890,   -10,   -10,
     -67,  1892,  1895,  1898,  1900,  1900,  1900,  1901,  1903,  1599,
    1600,  1904,  1907,  1908,   101,   101,   -67,  1911,  1912,   -67,
    1913,  1914,  1915,  1916,  1915,  1916,  5901,  1917,  1918, -2987,
   -2987,  1915,  1916,   842, -2987,  1920,  1922,  1923,  1924,   -10,
     -67,  1926,  1927, -2987,  1928,  1929,  1931, -2987, -2987, -2987,
    1936,  1930,  1937,  1940, -2987, -2987,  1525,  1476,  1723,  1653,
    1672,  1673,  1835,  2380,  1686,  1950,   540,    81,  1847,  1121,
    1962,  1383,  1874,  1694,  1697,  1857,  1967,  1733,    29,   149,
     -70,   636,  5417,  2051,  1934,   -69,  1706,  1737,  1976,   151,
   -2987, -2987,   637,  1979,  1982, -2987, -2987, -2987,  1983,  1742,
     168,  2051,  1749, -2987, -2987,  1932, -2987,   362,  1989,  1990,
    1001, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
      19, -2987,  3964,  1994, -2987, -2987, -2987,  1001, -2987,  1001,
   -2987, -2987, -2987, -2987,  1001,  1001,  1001,   411,  5417, -2987,
    1995,  1564, -2987, -2987,  1001, -2987, -2987,  1001,  5417,  1001,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987,   362,  1001, -2987,  1001,   411,
    1998,  1999, -2987, -2987, -2987, -2987,  1001,  1001, -2987,   362,
   -2987, -2987, -2987,   931,  2000,  2001, -2987, -2987, -2987, -2987,
   -2987,  1001,  1001, -2987, -2987,  1652,  1001,  1001, -2987, -2987,
   -2987, -2987,  2004,  1001, -2987,  1001,  1891, -2987,  1001, -2987,
    1001,  1893, -2987,  2008, -2987,  1412,  1412,   969,  1011,  1022,
    1412,  2009, -2987,  1098, -2987,  1103,  1117,  1142,  1163, -2987,
    2012,  2013,  1174,  2016, -2987,  2017,  2019,  2021, -2987,  1200,
    1234,  2022,  2023,  2026, -2987, -2987,  2027,  2029,  2032, -2987,
    1412,  1412,  1412, -2987, -2987, -2987,  1001, -2987, -2987, -2987,
   -2987,  1001, -2987, -2987, -2987,  1001, -2987,  1001,  1001,   159,
    5417, -2987,  1001, -2987,  1525, -2987,  4170, -2987, -2987,  2033,
   -2987, -2987,  2034, -2987, -2987, -2987, -2987,  1988,  3378, -2987,
    1001,  2010,  1001,  1001,  1001,  1254, -2987,  2036,  1001,  1001,
    2037,  1001,  1001,  2038,  1001,  2039,  1001, -2987, -2987,  1285,
   -2987, -2987,  2040,  2044,     0,  2047,   362,   362, -2987,  5417,
    1525,  2052,  1001,  2054,  2056,  2057,  1525,  5417, -2987,  1001,
   -2987, -2987, -2987,  1001,  1001,  1001, -2987,  1525,  5417,   -42,
   -2987, -2987, -2987, -2987,  1652,  1001,  2059,   -42,  1001,   648,
   -2987,  2060, -2987, -2987,   118,  3979,  1001, -2987,  1001,  2062,
    2031,  1001, -2987, -2987, -2987,  2063,  1493,  5139,  1752,  1763,
    1795,    59,  5417,  1798, -2987,   813,    97,    68, -2987,  1802,
    1805,   108, -2987, -2987,   984,  1878,   608,  1782,   652,  2051,
    1301, -2987,  2067,  1790, -2987,  1014, -2987, -2987, -2987, -2987,
    2051,  1829,    26, -2987, -2987, -2987, -2987, -2987,  1001, -2987,
    1001, -2987, -2987,  1001,  1001, -2987,  1001, -2987,  1001, -2987,
   -2987, -2987, -2987,  1855,  1001, -2987, -2987, -2987,  1001,    70,
   -2987, -2987, -2987, -2987,  2077,  2079, -2987,  1001,   -10,   -10,
     -10, -2987, -2987, -2987, -2987,  2081,   -10,   -10,   -10,   655,
   -2987, -2987, -2987,   -10,  2082, -2987,   101,   -10,   -10,   -10,
   -2987, -2987,   -10,   -10,  2084,   -10,   -10,  2085,   101,   739,
   -2987,   876, -2987,   819, -2987, -2987, -2987,  2086,  2087,  2088,
   -2987,   950, -2987,   967, -2987, -2987,  1779,  2089,  2090,  2091,
     101,   101,   -67,  2093,  2094,   -67,  2095,  2097,  2100,   -10,
     -10, -2987,  2103,   -10,   -10,  2104, -2987,   -10,  2099,  2105,
     -10,  2111,  2112, -2987, -2987, -2987, -2987, -2987, -2987,   362,
   -2987, -2987, -2987,  5139,  1335,  1001,  1424,  1575,     2, -2987,
   -2987, -2987,   425, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987,  2113,  1001, -2987,   362,   679,
    2114,  1001,  5417,   362,   362,  2115,  1687,  1848,  1852,   175,
     177,  1865,   200,  1765,  1767,  2125,  2126,  2130,  2136,  2380,
    2137,  2138,  2139,  1788,  1794,  1620,  2141,  1001,  1606,  1784,
   -2987, -2987,   362,   679,  5417, -2987, -2987,  5417,  1001,  2143,
     114,  2145,  5417,  1001,  1525,   362, -2987,  2147,  5417,  5417,
    1001, -2987, -2987, -2987,   362,   362,   679,  5417, -2987, -2987,
   -2987, -2987, -2987, -2987,  5417,  1001,   362, -2987,  2148, -2987,
   -2987,  1001, -2987, -2987,  2149,  1001,  1897,   295,  1001,  1902,
    1001,   619,  1001,  2154,  1001,  1905,  1906,  1001,  1001,  1001,
    1909,  1001,   186,  1001,  1001,  1019,    96,  1001,  1001,  1910,
   -2987, -2987,  1001,  1001,  1001,  1001, -2987,  5417,  1525,  2155,
    2159,  2160,  1001,  1001,  1525, -2987,  1001,  1001,  1001,  5417,
     411, -2987,  1001,  1001, -2987, -2987, -2987,  2163, -2987, -2987,
   -2987, -2987, -2987, -2987,  2169,  1001,  1001, -2987,  1001,  1001,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,  2172,
    2173,  2171, -2987,  2175,  2176,  2179, -2987,  2181,  2182,  2184,
   -2987, -2987,  1412,  2186,  2188,  2185, -2987,  2189,  2192,  2194,
   -2987,  2196,  2198,  2200, -2987,  2201,  2202,  2204, -2987,  2205,
    2206,  2208, -2987,  2210,  2211,  2212,  2213,  2216, -2987,  2217,
   -2987, -2987, -2987,  2218,  2219,  2222, -2987,  2223,  2224,  2227,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
    1001, -2987,  1001,  1001, -2987, -2987, -2987,  1001, -2987,  1525,
   -2987, -2987,  3378,  1001,  1525,  1001,  1001,  1001, -2987,  1001,
    1001,  2228,  1001, -2987,  1001,  1001,  2230,  1001,  1001,  2239,
    1001,  2240,  1001,  1285,  2243,  2244, -2987, -2987,  2245,  5417,
   -2987,  2246,  1525, -2987,  2247,  1001, -2987, -2987, -2987, -2987,
    1525, -2987,  1177,  1001,  1177,   -42,  1525,  5417,  1001,  1001,
    2248, -2987, -2987, -2987,  1001, -2987, -2987, -2987, -2987, -2987,
    5417, -2987,  5417,  1001, -2987, -2987,   -41,  2249,  2250,  2251,
    2252,  2253,  5241,  1525, -2987,  5417,  5417,  5417,  5139,  5417,
    1525,  5417, -2987, -2987, -2987,  5417, -2987, -2987, -2987, -2987,
    5139,  5417,  5417,  5417,  5139,  5417, -2987, -2987,  5417,  5417,
    1001, -2987, -2987, -2987,  5417,  5417,  5417,  5417, -2987, -2987,
    5417,  5417, -2987, -2987, -2987, -2987, -2987,  5417,  5417, -2987,
   -2987,  2006, -2987, -2987, -2987, -2987,  1001,  1001, -2987, -2987,
    2256,  1001, -2987, -2987,  2257, -2987, -2987,  1001, -2987, -2987,
   -2987,   -10, -2987, -2987, -2987,  2258,  2259,  2260, -2987, -2987,
     -67,  2262,  2263,  2264, -2987,  2265,   -10, -2987, -2987, -2987,
   -2987, -2987,   101, -2987, -2987,  2267,   -10,  2268,  2269,  2271,
     101,   101,   -67,  2273,  2274,  2275,  1863,  2279,  2280,  2281,
     101,   101,   -67,  2284,  2285,   -67,  2286,  2287,  2288,  2289,
     101,   101,   -67,  2291,  2292,  2303,   878, -2987,  1111, -2987,
    1202,  1894,  2304,  2313,  2317,   101,   101,   -67,  2293,  2321,
     -67,  2326,  1921,  2327,  2328,  2329,   101,   101,   -67,  2323,
    2331,   -67,  2332,   101, -2987, -2987, -2987, -2987, -2987,  2336,
   -2987, -2987,  2337,   101,  2340,  2341, -2987, -2987,   -10, -2987,
   -2987, -2987, -2987,  2342,   -10, -2987,  2343,  2345, -2987,  1525,
   -2987,  5417,  1001,  1001,  5417,  1001,  2346,  1723, -2987, -2987,
   -2987, -2987, -2987, -2987,  2348,  5417,   362, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,   679,
    2349,  5417,  1525, -2987, -2987, -2987,  2350,  1723,  1001,  1001,
    1001,  1001,  1001,  1001,  1001,  1001,  1001,  2352,  2353, -2987,
   -2987, -2987, -2987,  2354, -2987, -2987, -2987,  2358,  2359, -2987,
   -2987, -2987,  1001,  5417,  1001,  2361,  1723,   362,   679,  1525,
    1525, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987,  1525,  1001,  1652, -2987, -2987,  1525,  1525,
    1001, -2987, -2987, -2987,  1525,  1525, -2987, -2987, -2987, -2987,
   -2987,  1001,  1001,  1001,  1001,  1001,  1001,  1001,  1001,  1001,
    1001, -2987, -2987,  1001,  1001,  1001,  1001,  1001,  1001,  1001,
    1001,  1938,  1001,  1001,  1001,  2018,  1001,  2446,  2363,  1001,
   -2987,  1001,  1001,  1001,  2360,  2365, -2987, -2987,  1525,   -42,
   -2987,  2366,  2367, -2987, -2987,  1652,  1001, -2987,  2369,  1525,
    5417, -2987, -2987, -2987,  2371, -2987, -2987, -2987, -2987,  1412,
    1412,  1412,  1412,  1412,  1412,  1412,  1412,  1412, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987,  1723,  1001, -2987,  1001,
   -2987,  1001,  1525,  1001, -2987,  1652,  1001, -2987,  1001, -2987,
    2242,  2373,  2374,  1001,  1001, -2987,  1001,  1001,  2376,  1001,
    2372,  1001, -2987,  2378,  2379,  2381,  1525,  2382, -2987,  2383,
    5417, -2987, -2987, -2987,  1001, -2987,  1001, -2987,   -42,   118,
    1001,  2384, -2987,  1001, -2987, -2987,  5139, -2987,  2386,  2387,
    2388,  2390,  2392,  5417,  1525, -2987,   118,   118,   118,  1525,
   -2987,   118,   -42,   118,   118,  1525, -2987,   118,   118,   118,
    1525, -2987,   118,   118,  1525,  5417,  1525,   118,  1525,   118,
     118,  1525,   118,  1525,  5417, -2987, -2987,  2397,  5139,  2399,
    1001, -2987, -2987, -2987, -2987,  2402, -2987, -2987, -2987,   -10,
   -2987,   -10,   101, -2987, -2987, -2987, -2987, -2987, -2987,  2405,
   -2987, -2987,   101,   101, -2987, -2987, -2987, -2987, -2987,  2408,
   -2987, -2987,  2413,   101, -2987, -2987, -2987, -2987, -2987,  2415,
   -2987, -2987,   101,  2416,  2417,  2419,   101,   101,   -67,  2423,
    2424,  2425,  2429,  2433,  2434,   101,   101,   -67,  2437,  2438,
    2439,  2440,  2441,  2442,   101,   101,   -67,  2447,  2450,  2451,
     101,   -10,   -10,   -10,   -10,   -10,  2453,   -10,   -10,  2454,
     101,   101,   -10,   -10,   -10,   -10,   -10,  2455,   -10,   -10,
    2456,   101, -2987,   101,  2457, -2987,  2459,  2460, -2987,   -10,
   -2987,   -10,  4170, -2987,   118,  2462,  5417,   118,  1001,  5417,
    2464, -2987,   118, -2987, -2987, -2987,   118, -2987,  5417,  2465,
    1001,  1001,  1001,  1001,  1001,  1001,  1001,  1001,  1001,  1001,
    1001, -2987, -2987, -2987,  5417,   118,  1001,  5417,  2467, -2987,
   -2987,  1652,  1652,   -42,  5417,  1652,  1652,  5417,  5417,  1652,
    1652,  1001,  1001,  1001,  1001,  1001,  1001,  1723,  1001,  1001,
    1001,  3194, -2987,  1723,  1001,  1001,  1001,  1001,  1723,  1001,
    1001,  2468,  1001,  1001,  1001,  2469,  1001,  1001,  1525,  1001,
    2068,  1723,  1001,  1001, -2987, -2987,   -42,   362,  5417,  5417,
   -2987, -2987, -2987,   -42,  1525,  2471, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987,  1001, -2987, -2987,  1652,
    1001, -2987, -2987, -2987,  1256,  2472,  2473,  2475,  2476,  1001,
    1001,  2477,  1001, -2987,  2478,  2479,  2480,  1177, -2987, -2987,
   -2987,   118, -2987, -2987, -2987, -2987,  2481, -2987, -2987,  1525,
    2485,  2486,  2488,  2489,  5417,  2490,  1525, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987,   -42,   118,   -42, -2987,   -42, -2987, -2987,
     -42, -2987,   -42,  1525,  2492,  1525,  2494, -2987,  1001, -2987,
   -2987, -2987,   -10,   101, -2987, -2987,   101,  2495, -2987,   101,
   -2987,   -10,   -10,   -10,   -10,   -10,  2496,   -10,   -10,   101,
     -10,   -10,   -10,   -10,   -10,  2497,   -10,   -10,   101,   -10,
     -10,   -10,   -10,   -10,  2499,   -10,   -10,   101,   -10, -2987,
   -2987, -2987, -2987, -2987,   101, -2987, -2987,  2500,   -10,   -10,
   -2987, -2987, -2987, -2987, -2987,   101, -2987, -2987,  2501,   -10,
   -2987,   101, -2987, -2987, -2987, -2987,  1525, -2987,  5417,   118,
   -2987,  2502,  1525,  1001, -2987, -2987,  1525,  1001, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987,  1001,  1001,   118,
   -2987,  2503,  1525,  1001,  1652, -2987,    24,   118,  1001,  1652,
     118,   118,  5417, -2987,  1001,  2504,  2504,  1001,  1001,  2504,
    1723,  2504, -2987,  5417,  1806,  1819,  1869,  1876,  1943,  1955,
    1981,  3194, -2987,  1985, -2987, -2987,  1723,  2504,  2504,  1001,
    1001,  1723,  1631,  1001, -2987,  1001,  1001,  1001, -2987,  1001,
   -2987,  1652,  1001,  2505, -2987, -2987,  1001,  2504,   362,    18,
    1525,  1525,   362,   -42,  2507, -2987, -2987, -2987,  2509,  1001,
   -2987,  2510,  2508,  2512,  2513,  2514, -2987,  2515,  2516,  2517,
    2518,  1001, -2987, -2987,  2519,    -2,  5417, -2987,  2520,     7,
    5417, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
    2522,    -2,  1001, -2987, -2987, -2987,   101, -2987, -2987, -2987,
   -2987, -2987, -2987,   101, -2987, -2987,   -10, -2987, -2987, -2987,
   -2987, -2987,   101, -2987, -2987,   -10, -2987, -2987, -2987, -2987,
   -2987,   101, -2987, -2987,   -10, -2987,   -10,   101, -2987, -2987,
     -10,   101, -2987, -2987,  1001,   118, -2987,  5417,  5417,  1001,
    5417,  1001, -2987, -2987, -2987,  5417,  5417,  1001, -2987, -2987,
    2524, -2987,  5417, -2987, -2987, -2987,   118,  2523, -2987, -2987,
   -2987,  1723,  1001, -2987,  2526, -2987, -2987,  1525,  2380,  2527,
    2529,  2530,  2531,  2533,  2535, -2987,   362,  2536, -2987, -2987,
    1723,  1001,  2537,  2538, -2987, -2987, -2987, -2987,  1001,  5417,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,    18,  1888,
    2051, -2987, -2987, -2987,   362,  2540,  2541,  2542, -2987, -2987,
   -2987,  2545,  2546,  2547, -2987, -2987, -2987,    23,    -2, -2987,
   -2987, -2987, -2987,  2548,  5417, -2987, -2987, -2987, -2987, -2987,
      -2, -2987,  2554, -2987,   -10, -2987,   -10, -2987,   -10, -2987,
   -2987,   -10, -2987,   -10,  4170, -2987,   118,   118,  1001,   118,
    2555,   118,   118,  1001, -2987,   118,  1001, -2987, -2987, -2987,
   -2987,  2556, -2987,  1001, -2987, -2987,  2557, -2987,  2559, -2987,
   -2987, -2987, -2987, -2987,  1001, -2987, -2987, -2987,  2560,  1001,
   -2987, -2987, -2987, -2987, -2987,  1525, -2987, -2987, -2987,  1888,
   -2987,  1899,  2069,  2051, -2987, -2987, -2987,  2563,  2564, -2987,
   -2987, -2987, -2987, -2987, -2987,  1197,  1197, -2987, -2987,  1525,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987,   118, -2987, -2987,
    2561, -2987,  5139, -2987, -2987,  2566, -2987,  1723, -2987, -2987,
    1723,  1001, -2987,  2567, -2987,  1001, -2987,  1723,  1001, -2987,
   -2987,  5417, -2987,  1899, -2987,   362, -2987,  2568,  2570,  1001,
    1001,  1001,  1001,     7,  2571,  5139,  1525, -2987,  5139, -2987,
   -2987,  1001, -2987,  2573, -2987,  1001,   118, -2987, -2987, -2987,
    2574,  2575,  1001,  2576,  1001, -2987, -2987,  1525, -2987, -2987,
    1525, -2987, -2987,  2578, -2987, -2987,  2580,  2581, -2987, -2987,
    2582, -2987,  2583, -2987, -2987,  1723, -2987,  1723, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -2987, -2987,    -3, -2987,  1183, -1085, -1647, -1223,  1993, -2987,
    1136,  -504,  1849,   -55,   -21, -2987,  -315, -1969,  2003,  2170,
    -698,   321, -1019,  -399,  2322, -1753, -2987, -1202, -2987,  -955,
   -1298, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -1483, -2987, -2987, -2987, -2987, -2987,  -658,
    -557, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2433,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987,   914, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987,   458, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,   -76,   -40,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -1746, -2987, -2987, -2987, -2987, -2987, -2987,  -803, -2987,
   -2987, -2987, -2987, -2987, -2987,    41, -2987, -2987, -2987, -2987,
    -436,  -824,   -45,  -592, -2987, -2987, -2987, -2987, -2987,  -678,
    -669, -2987, -2987, -2986, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987,  1605, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987, -2987,
   -2987
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1471
static const yytype_int16 yytable[] =
{
      74,   408,  1058,  2253,  1529,  1345,  1973,   840,   118,  1036,
    2268,    70,    71,   187,   957,  1703,   344,   120, -1244,  1039,
    1090,  1318,  1321,  2434,  1803,  2436,    70,    71,   913,  3019,
     293,   371,  3089,  2293,   342,  1362,   961,   428,    70,    71,
     723,  3095,  2071,   369,   964,   923,   120,   346,   120,  1144,
    1976,   294,   402,  1313,   295,   413,  1762,   261,   419,  1349,
     174,   712,   425,   175,  1463,   432,  1063,   479,   718,   697,
     436,   438,    70,    71,   448,    83,  1777,   455,   459,   728,
    2028,   462,   120,   359,   463,   464,  1769,  1304,   472,  2040,
    2082,   473,    70,    71,   474,   914,   941,   176,  1878,    70,
      71,  2327,  1891,  1353,   123,   177,   514,   617,  1105,  1733,
     495,   499,   504,   505,   509,   511,   259,  1640,  2208,  1623,
      70,    71,    70,    71,    60,  2037,  1602,   924,   372,  2044,
    1019,   515,  1937,  1938,  1939,  1047,   789,   842,  1363,    70,
      71,  2273,  2006,  2007,   373,   125,  1364,   952,   296,    70,
      71,  1763,    70,    71,   698,   456,  1783,   489,  1096, -1470,
     120,   416,  1474,  1945,   297,   565,   524,  2274,  1227,  1475,
    2275,    70,    71,   178,   125,  3214,   125,  1644,   171,   584,
    1647,   592,  2276,   597,   601,   490,  1065,  1765,   277,    70,
      71,  1778,   558,   304,   637,  1020,  2240,   583,  2242,   699,
    1228,  1682,  1048,  1091,   566,   298,  1792,  2277,   729,  3090,
     125,   680,   618,   567,    70,    71,   330,  1603,  3096,    70,
      71,  2245,   444,  1354,  2008,  2278,  2209,  3237,   713,    70,
      71,  1770,   179,  1043,  1383,   719,  1734,  3172,  1624,  1771,
     314,   925,   374,  1106,   128,   700,   120,  2321,   332,   551,
    1175,  1176,  2038,   129,   130,   552,   724,  1779,  1464,   647,
     375,  1066,   299,   793,  1145,   180,   457,   181,  1217,   113,
    2279,   958,   730,   128,   265,   128,   915,   123,  1355,  1314,
     300,  1641,   129,   130,   129,   130,   762,  2210,   125,  1764,
     114,    70,    71,   868,   131,   120,   182,  1766,    70,    71,
    1064,  1097,   553,  1177,  1595,   770,   120,   804,   805,   128,
     363,   942,  1977,  1384,   927,    72,  1793,   262,   129,   130,
     862,  1218,  3091,   849,   480,   851,   356,   429,   623,  1356,
     554,  3097,   627,  2029,  1044,   854,   857,   120,   860,   864,
    2083,   866,  2041,  1293,   263,   454, -1244,   714,   115,   959,
     790,   876,  1350,  1146,   720,   133,   458,   301,   445,   843,
     666,  1378,   962,   930,   886,   888,   120,   844,   845,  1305,
     965,  1804,   183,  3173,   125,  1092,  3020,  1315,  1365,  1521,
    1522,  1523,  2045,  1351,   133,   555,   133,   128,   940,  1294,
     347,   947,   949,   953,   951,   439,   129,   130,   955,   956,
     943,   348,   376,   446,   447,   933,   163,   715,   846,   970,
     972,   120,  1385,   164,   165,   302,   973,  1170,   556,  3174,
     133,   976,   978,   125,  1735,  2072,   121,  1357,    73,   979,
     556,   557,   367,   981,   125,   163,  1784,   163,   662,  1775,
    2039,   791,   164,   165,   164,   165,  1388,   116,  2328,  2241,
     122,  2243,   991,   992,  1178,  1179,   401,  1796,  1609,   996,
     997,   998,   999,  1000,  1001,   125,  1003,   131,   123,  1005,
    1006,   163,  1219,   128,  2246,   412,  2604,   794,   164,   165,
    1293,   120,   129,   130,  2207,   424,   120,   306,  1767,   667,
    2422,  1035,  1021,  1098,   125,  1386,  1022,    61,   133,   410,
     797,  1027,  1028,  1029,  1030,  1031,  1032,  1794,  1033,   360,
     499,  1037,  1038,  2237,  1837,  2630,  2280,   124,   358,   771,
     499,  1040,   128,   378,   878,  1389,  1294,   847,  3101,  1190,
    1508,   129,   130,   128,   266,  1202,  2266,  1191,  1192,   125,
    1180,  2211,   129,   130,    62,  1295,  1849,  1086,   948,   163,
     368,  1181,  1182,   475,   307,  2303,   164,   165,  1220,   117,
     640,   267,  1296,  1297,   128,    63,   385,  1728,   795,  1221,
     364,   635,  1317,   129,   130,   361,   379,  1525,   308,   548,
    1073,  1074,  1307,   641,   133,   126,  1087,   380,   624,  1183,
    1193,   869,   628,   128,  2368,    64,  1204,   365,  1082,   237,
     642,   631,   129,   130,   123,  1211,   421,  1222,   476,   125,
     492,   440,   316,   668,   125,   625,   238,    65,  1203,   629,
     381,    66,    70,    71,  1390,    70,    71,   123,   127,  1155,
     870,   415,  1359,   133,  1108,   163,    67,   636,   128,   309,
    1135,   693,   164,   165,   133,  1410,   669,   129,   130,  2212,
    1346,   477,  2003,  2179,   879,  3177,  2182,   423,   131,   451,
     982,  1308,  1729,   132,  1785,  1298,  1299,  3180,  2095,  2096,
     441,   918,  1583,   422,   549,   133,   493,  1150,   442,  1205,
     465,   434,  1295,  2217,   163,    70,    71,  1051,  1212,   694,
     871,   164,   165,   632,   427,   163,   317,   189,   663,  1296,
    1297,   643,   164,   165,   133,   452,  2218,  1391,   128,   123,
    2213,   461,  1411,   128,   798,   190,  1188,   129,   130,  2219,
     471,  2097,   129,   130,  1208,   664,   163,  1169,  1730,  1347,
     633,   983,  2220,   164,   165,  1224,   482,  1172,   919,  1230,
    1226,  1194,  1195,  1233,   483,  2058,  2221,  2222,  2941,   133,
     485,  1236,  2117,  2118,   487,   163,  2069,  1412,   333,  1786,
    1309,   765,   164,   165,  2051,   134,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   131,   322,  1643,   278,  1052,  1441,
     163,  1235,  1298,  1299,   512,  2119,   525,   164,   165,   382,
     536,   318,   984,   695,  1731,   872,   323,   131,   324,   133,
    1316,  1997,  1584,  1329,   133,    68,   319,  1196,  1348,  2001,
     310,   538,  2137,  2138,    70,    71,   682,   899,  1197,  1198,
    2032,   397,   279,  1199,  2055,   280,  1369,  1666,   644,   466,
     467,  1370,  1371,  1372,  1373,  1667,  1668,  1374,   537,  1376,
    1589,  1377,   499,  1379,   645,   281,  1732,    70,    71,  1323,
     163,  1861,  2098,  2099,  1324,   163,  1200,   164,   165,  2308,
     311,  2126,   164,   165,   282,  2139,  1055,  1585,  1053,  2127,
    2128,  2533,  2534,  1413,   936,  1293,  1772,  1787,   468,   131,
     320,   283,  1454,  1405,   901,  1227,   561,   284,  1669,  2052,
    1407,  2223,  2056,   783,  1586,   985,  1773,  2053,   334,   920,
    1597,   986,  2224,  2225,  2226,  2227,   335,   603,   336,   766,
     767,  2447,  1056,   784,   186,  2033,  1855,  1228,  1440,  1415,
    1444,  1294,  2129,   604,  2535,  1445,  1446,  1856,  1447,  1448,
    1450,  1452,  1453,  1325,   325,  2151,  2120,  2121,  2100,   469,
     285,   563,  1421,  2152,  2153,  1320,  1466,  1467,   605,  2101,
    2102,   594,  2162,  1471,  1472,   620,   398,    70,    71,  1326,
    2163,  2164,  1286,   286,  2600,   775,  1406,  2057,   606,   622,
    1426,    70,    71,  1408,  1478,  1479,  1480,  1481,  1482,  1419,
    1484,  2034,  1486,  1488,    70,    71,  1416,  2103,   607,   639,
    1287,  2046,   608,   621,  2609,   658,  2154,  2228,   656,   937,
    1998,   326,    70,    71,   659,   785,  1503,  1504,  1505,  1422,
    1507,   499,  1509,  2165,  1510,  1879,  2140,  2141,  1514,   768,
     683,  2065,  2122,  2628,   609,   610,   684,  2350,   351,    70,
      71,   661,  1327,  2123,  2124,   681,  1513,  1427,  1515,  1670,
    1671,  2686,  2687,  2688,  2689,  2690,  2691,  2692,  2693,  2694,
     688,  1518,   327,   399,   671,   689,  1577,  1883,   499,  1526,
    2325,  2495,  1420,   328,  1528,   909,   672,  2035,  1887,    70,
      71,  2125,  1492,  2130,  2131,  2536,  2537,  1295,   938,   287,
     691,  1541,  1880,  2509,  1493,  1545,  2047,   611,    93,   776,
     418,   711,   431,  2519,  1296,  1297,  2522,   673,   612,  1588,
    1590,  1593,  2142,  2529,  2542,  2543,   435,  1598,  1655,   288,
     289,   717,  1604,  2143,  2144,  1664,  2066,   722,  2566,  2036,
     726,  2569,   290,  1737,  1884,  1672,   291,  1607,  1578,  2577,
     727,  1659,  2580,   777,   778,  1888,  1673,  1674,  1114,  1115,
    1288,  1675,   731,   352,  1893,  1656,  1617,  2155,  2156,  1897,
    1328,  2145,  1665,  2695,  1116,  1738,  2048,  2544,  1739,  2132,
    1579,  2538,   761,  1901,  2166,  2167,   760,  1417,   613,   614,
    2133,  2134,  2539,  2540,  1676,  2135,   764,   173,   185,   779,
      70,    71,   800,   674,   773,   260,  2067,    93,  1905,   787,
    1423,  1740,   801,   312,   806,  2551,  2552,  1298,  1299,  1117,
     841,   349,    70,    71,   969,  1289,  1118,   853,  2136,  1909,
    2541,  1894,    94,  1013,  1014,  1592,  1898,  2106,  1428,   867,
    1915,   104,  1741,   417,  2049,  1742,   874,    95,   675,  2116,
    1902,   353,  1290,  2157,   875,  1119,  1768,    70,    71,    70,
      71,   450,   354,   780,  2158,  2159,  1923,   615,  2553,  2160,
    2168,  2177,  2178,  1580,  2068,  1906,    96,  1795,   877,  1120,
      97,  2169,  2170,  1881,    84,   883,  2171,  1802,    70,    71,
     781,   881,  3136,   889,    70,    71,  1910,  2437,  1121,   105,
    1927,   897,  2161,   917,  1832,   975,  1833,  1916,   922,   106,
     946,  1834,  1835,  1836,   954,  1122,   107,  1487,  1961,  2172,
    2928,  1842,  1123,    85,  1843,  1885,  1845,   676,  2545,  2546,
    1124,  2432,  1581,  1924,   855,   386,  1889,   677,    70,    71,
    2201,   990,    98,  1847,   967,  1848,    95,   387,   974,    70,
      71,   989,  1055,  1852,  1853,  1017,  1018,   526,   527,   528,
     529,   530,   531,   532,   533,   534,   535,  1928,  1859,  1860,
     648,   993,   499,  1862,  1863,    96,    70,  1449,   388,  2433,
    1865,   994,  1866,  1743,  3130,  1868,    99,  1869,   678,   506,
    1457,  1458,  1125,   649,   995,   100,   101,  1002,  1056,    70,
      71,  1949,    86,  3147,  1015,  1746,  1460,  1461,   108,  1004,
     650,  1007,  1895,   856,  2547,  1008,  1126,  1899,  1744,  2554,
    2555,  1127,  1009,  1128,  2880,  2548,  2549,    70,    71,  2204,
    2896,  1903,  1010,  1940,  1011,  2901,   890,  1747,  1941,   884,
    1748,    98,  1942,  1749,  1943,  1944,  2059,  1955,  1012,  1947,
     496,  1129,  1130,    87,    88,   498,  1907,  1872,  1873,  1041,
    1131,   109,  1042,  2550,   389,  1953,  1046,  1956,   507,  1958,
    1959,  1960,  1962,  1750,   763,  1964,  1965,  1911,  1967,  1968,
    1050,  1970,  1132,  1972,  1059,    99,  1488,  1061,  1917,    70,
      71,   802,   803,  2060,   100,   101,   269,   977,   110,  1985,
    1070,    89,    90,   891,  1751,  2556,  1991,  1752,  2004,   390,
    1992,  1993,  1994,  1068,  1925,  1071,  2557,  2558,   885,  2786,
    1274,   499,  1999,   859,  1084,  2002,  2024,   270,  2795,   651,
    1089,   111,  1100,  2012,  1094,  2013,  1275,  2804,  2015,    70,
      71,  1103,  1133,   892,   893,  1276,  1101,  1470,  1929,   240,
    1104,    76,  1109,  3230,  2559,  1111,  1277,    77,  1112,  1113,
    3234,  2061,   516,    91,    70,  1540,  1693,   508,  1840,  1841,
     928,   931,   934,  1136,   241,   944,  1137,   242,    70,    71,
    2206,  1700,  1701,  2017,  1138,  2073,  1140,  2074,   391,  1142,
    2075,  2076,  1278,  2077,  1148,  2078,   652,  1151,   392,  1153,
     732,  2080,  1157,   733,    78,  2081,  1162,  1874,  1875,    70,
      71,  2263,   271,  1163,  2087,   243,  1279,   980,  3271,  1164,
    3272,   393,   244,   734,  2259,  2260,  1166,  2062,  1167,   272,
     394,  1168,    79,   245,   246,  3053,  3054,  1024,  1025,  1876,
     247,  2677,   517,  1631,  1632,  1753,  1694,   653,  1171,   395,
    1174,  1184,  1185,   894,  1186,    70,    71,  3034,   654,   735,
     496,   497,   498,  2018,  1187,   736,  1189,   518,   519,   248,
    1213,  1201,  1280,  3047,  3030,  1215,   520,  3033,  3052,  3035,
    1754,  1216,  2200,  1223,   895,  1225,  1231,    80,  1232,   249,
      70,    71,  2236,  1700,  1701,  3048,  3049,  1234,  1285,   273,
     521,  2202,  2203,  2205,  1292,  1303,  1301,   250,   251,  1311,
     522,  1755,  1312,  2501,   252,  3067,  1366,  1281,   737,  1368,
    1367,  2507,  2508,  2215,  1380,  1382,    70,    71,  2231,  1700,
    1701,  2517,  2518,    81,  1695,  1696,  1393,  1397,  1394,   253,
    2724,  2527,  2528,  1395,  1396,  1398,  1282,  1400,   274,  1697,
    1399,  2019,  2020,  1401,  2262,  2264,  2564,  2565,  1402,   275,
    1404,   539,  1403,  1425,  2743,  2271,  2021,  2575,  2576,  1430,
    2284,  1431,  1432,  1435,  2582,  1433,  1434,  2290,  1436,  1455,
    1437,  2635,   540,  1438,  2585,   899,   254,    70,    71,  2265,
    1700,  1701,  2296,  1283,  1439,  1284,  1698,  1456,  2299,   541,
    1459,  1462,  2301,  1468,  2304,  2305,  1469,  2307,  2309,  2310,
    1473,  2313,   542,  2022,  2316,  2317,  2318,  1476,  2320,  2322,
    2323,  2324,  2326,  2329,  2331,  2332,  1477,  1483,  1491,  2334,
    2335,  2336,  2337,  1485,   543,  1490,  1494,  1496,   544,  2343,
    2344,  2680,   255,  2346,  2347,  2348,  1497,  1501,   900,  2351,
    2352,  1499,   901,   545,  1535,  1511,   256,   738,   743,   744,
     745,  1512,  2355,  2356,  1516,  2357,  2358,  1532,  1533,  1531,
    1536,  1537,  1543,  1538,  1539,  1544,  1594,  1596,  1582,  1600,
    1608,  1610,  1605,  1611,  1614,   746,   343,   739,   740,   257,
    1615,  1618,   902,   903,  1619,  1620,  1626,   904,   747,  1627,
     741,  2701,   546,  1628,   742,  1629,  1633,  1165,  1634,  1637,
    1635,  1636,  1638,  1639,   748,  1645,  1646,  1756,  1648,  1649,
    1651,  1653,  1661,  1663,  1677,  1173,  1678,  1704,  1679,  1680,
    1683,  2403,  1684,  1685,  1686,  2866,  1687,  2396,   905,  2397,
    2398,  1688,  1690,  1689,  2399,  1691,  1705,  1706,   749,  2401,
    2404,  1707,  2406,  2407,  2408,  1727,  2409,  2410,   750,  2412,
    1726,  2413,  2414,  1736,  2416,  2417,  1745,  2419,  1757,  2421,
    1488,  1758,  1760,  1759,  3229,  1761,   513,  1776,  2918,  1781,
     751,  1782,  2430,  1788,  1791,  2922,  1780,  1789,  1790,   752,
    2435,  1797,  1798,  1800,  1801,  2440,  2441,   906,  1831,  1952,
    1839,  2443,   907,  1850,  1851,  1857,  1858,  2460,  1864,   753,
    2446,  1332,  1871,  1867,  1892,  1870,  1360,  1913,  1914,  2466,
    1919,  1957,  1920,  2471,  1921,  1922,  2025,  1931,  1932,   908,
    1933,  -532,  1934,   909,  1935,   754,  1936,  2026,  1950,  1951,
    1963,  1966,  2054,  1969,  1971,  1974,   910,  2475,   581,  1975,
     588,   591,  1979,   596,   600,  2952,  1984,  2954,  1986,  2955,
    1987,  1988,  2956,  2000,  2957,  2005,  2014,  2070,  2016,  2027,
    2050,  2063,  2031,  2485,  2486,  2064,  2042,   755,  2488,  2043,
    2079,  2085,   756,  2086,  2490,  2091,   686,  2105,  2112,  2115,
    2173,  2146,  2148,  2150,  2174,  2175,  2176,  2180,  2181,   757,
    2183,  2184,   758,  2772,  2185,   702,   709,  2188,  2484,  2191,
    2194,   716,  2193,  2774,  2775,   721,  2196,  2197,  2214,  2230,
    2235,  2247,  2238,  2248,  2778,  1442,  2239,  2864,  2865,  2249,
    2250,  2868,  2869,  2780,  2251,  2872,  2873,  2784,  2785,  2244,
    2252,  2254,  2255,  2256,  2257,  2261,  2793,  2794,  2272,  2282,
    2258,  1333,  2287,  2298,  2300,  2802,  2803,  2302,  2311,  1334,
    2340,  2808,  2306,  2341,  2342,  2314,  2315,  1335,  2353,  2319,
    2333,  2818,  2819,  2354,  2513,  2361,   850,  2359,  2360,   852,
    2362,  2363,  2829,  2364,  2830,  1336,  2365,  2366,  2367,  2371,
     861,  2369,  1337,  2370,  2372,  2926,  1495,  2373,  2374,  2595,
    2596,  2375,  2598,  2376,  2377,  2560,  2378,  2379,  2380,  3038,
    2381,  2382,  2383,   882,  2384,  2385, -1262,  2386,  2387,  1338,
    2388,  2389,  3039,  2390,  2391,  3074,  2392,  2888,  2393,  2394,
    1339,  2395,  2571,  2411,  2415,  2610,  2611,  2612,  2613,  2614,
    2615,  2616,  2617,  2618,  2418,  2420,  3162,  2423,  2424,  2425,
    2427,  2429,  2442,  2704,  2448,  2449,  2450,  2451,  2452,  2624,
    2487,  2626,  2489,  2492,  2493,  2494,  2496,  2497,  3245,  2498,
    2499,  2502,  3040,  2504,  2505,  1340,  2506,  2510,  2511,  3041,
    2512,  2634,   499,  1341,  2514,  2515,  2516,  2638,  2520,  2521,
    2661,  2523,  2524,  2525,  2526,  2530,  2531,  2567,  2641,  2642,
    2643,  2644,  2645,  2646,  2647,  2648,  2649,  2650,  2532,  2561,
    2653,  2654,  2655,  2656,  2657,  2658,  2659,  2660,  2562,  2662,
    2663,  2664,  2563,  2666,  2667,  2568,  2670,  2578,  2671,  2672,
    2673,  2570,  2572,  2573,  2574,  2579,  1342,  2581,  1016,  3162,
    2583,  2584,   499,  2681,  2586,  2587,  3042,  2589,  2591,  1343,
    2592,  2599,  1026,  2601,  2605,  2608,  2619,  2620,  3043,  2621,
    3018,  1034,  2622,  2623,  2674,  3023,  2627,  1344,  2669,  2675,
    2665,  2678,  2679,  2682,  2964,  2685,  2713,  2965,  2705,  2706,
    2967,  2711,  2715,  2716,  3044,  2717,  2719,  2720,  3046,  2727,
    2976,  2731,  2732,  2733,  2696,  2734,  2697,  2735,  2698,  2985,
    2700,  2764,   499,  2702,  2767,  2703,  2769,  3062,  2994,  2773,
    2707,  2708,  2776,  2709,  2710,  2996,  2712,  2777,  2714,  2779,
    2913,  2781,  2782,  1708,  2783,  2730,  3000,  2787,  2788,  3176,
    2789,  2722,  3003,  2723,  2790,  1075,  1076,  2726,  2791,  2792,
    2728,  2796,  2797,   988,  2798,  2799,  2800,  2801,  1080,    70,
      71,  2805,  1709,  1083,  2806,  3045,  2807,  2814,  2817,  2825,
    2828,  2831,  1095,  2832,  2833,   121,  2838,  2766,  2843,  2847,
    1799,  2863,  3215,  2904,  2908,  2924,  3159,  2930,  2931,  2932,
    2933,  2936,  2938,  2939,  2940,  3216,  2943,  2768,  1710,  2945,
    3212,  2946,  2947,  1023,  2948,  2950,  1711,  2959,  2961,  2966,
    2973,  2982,  1712,  2991,  2997,  3001,  3007,  3015,  3028,  1409,
    3064,  3075,  3079,   865,  3076,  3078,  3080,  3081,  3082,  3083,
    3084,  3085,  3086,  3088,  1713,  3094,  3100,  3127,  1846,  3124,
    3133,     0,  3137,  3138,     0,  3139,  3140,  2836,  3141,  3142,
    3144,  3149,  1854,  3150,  3166,     0,  3167,  3168,  1714,  3169,
    3170,  3171,  3178,  1158,  1159,  1160,   124,  1161,  3181,  3192,
    3200,     0,  3203,  3204,  3207,  3225,  1715,  3103,  3217,  3218,
    3228,     0,  3232,  3239,  3104,  3240,  3246,  3254,   968,  3258,
    3259,  3261,  3265,  3106,  3267,     0,  3268,  3269,  3270,     0,
       0,     0,  3108,     0,     0,  2841,     0,     0,  3111,     0,
       0,     0,  3113,     0,  1716,     0,     0,  2848,  2849,  2850,
    2851,  2852,  2853,  2854,  2855,  2856,  2857,  2858,  3220,  3222,
       0,     0,     0,  2861,   126,     0,     0,     0,   499,   499,
       0,     0,   499,   499,     0,     0,   499,   499,  2874,  2875,
    2876,  2877,  2878,  2879,     0,  2881,  2882,  2883,     0,  1717,
       0,  2897,  2898,  2899,  2900,     0,  2902,  2903,     0,  2905,
    2906,  2907,     0,  2909,  2910,  1718,  2912,     0,     0,  2916,
    2917,     0,     0,     0,     0,     0,  1331,     0,  1719,  1980,
    1981,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2925,     0,     0,   499,  2927,     0,     0,
       0,  2929,   132,     0,     0,     0,  2934,  2935,     0,  2937,
    1720,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1721,     0,  1722,  1723,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1072,     0,     0,     0,     0,     0,     0,  1077,     0,
    2725,  1078,     0,     0,     0,  2962,  1079,     0,  1724,     0,
    1081,     0,     0,     0,     0,     0,     0,  2738,  2739,  2740,
       0,     0,  2742,     0,  2744,  2745,     0,     0,  2747,  2748,
    2749,     0,     0,  2751,  2752,     0,     0,     0,  2756,     0,
    2758,  2759,     0,  2761,     0,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,     0,     0,     0,     0,  3036,     0,     0,
    3009,     0,     0,     0,  3011,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  3012,  3013,  1156,     0,     0,  3056,
    3017,   499,     0,  3060,     0,  3022,   499,  1500,     0,  3065,
       0,  3027,     0,     0,  3031,  3032,     0,     0,     0,     0,
       0,  1506,  2198,     0,     0,     0,     0,     0,     0,     0,
       0,  1546,  1547,  1548,     0,     0,  3050,  3051,     0,     0,
    3055,     0,  3057,  3058,  3059,     0,  3061,     0,   499,  3063,
       0,  2216,     0,  3066,     0,  2837,  2233,  2234,  2840,     0,
       0,     0,  1517,  2844,  1549,  1550,  3077,  2845,  1551,     0,
       0,     0,     0,     0,     0,  1552,     0,     0,  3087,  1553,
       0,     0,     0,  1554,     0,  2267,  2860,     0,     0,     0,
       0,     0,     0,  1555,  1556,     0,     0,     0,  2286,  3102,
       0,  1557,     0,     0,     0,     0,     0,  2291,  2292,     0,
       0,     0,  1558,     0,     0,     0,     0,     0,     0,  2297,
       0,     0,     0,     0,  3128,  3129,     0,     0,  3132,     0,
    3134,  1559,  1560,     0,     0,  1561,     0,     0,     0,     0,
       0,  3114,     0,  3145,  3146,     0,  3118,     0,  3120,  3151,
    3152,     0,  3153,  1613,  3123,  1562,  3156,     0,     0,     0,
       0,  3157,  3158,     0,     0,     0,     0,     0,     0,  3131,
       0,  1375,     0,     0,     0,     0,     0,     0,  1381,  1563,
       0,     0,  2942,     0,     0,     0,     0,     0,  3148,     0,
       0,     0,     0,     0,     0,  3154,     0,     0,     0,  3187,
       0,     0,     0,     0,     0,     0,     0,     0,  1564,     0,
       0,     0,     0,     0,     0,  2953,     0,     0,  1565,     0,
       0,     0,  3198,     0,  3175,  3199,     0,     0,     0,     0,
    3202,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  3206,     0,     0,  3209,     0,     0,     0,  3210,
       0,  1774,     0,     0,     0,  3190,     0,     0,     0,     0,
    3195,     0,     0,  3197,     0,     0,     0,     0,     0,     0,
    3201,  1566,     0,  1567,     0,     0,     0,     0,     0,  1568,
    1569,  3205,     0,     0,     0,     0,  3208,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1570,     0,     0,
    3006,     0,     0,     0,     0,     0,     0,  1838,     0,  1571,
       0,  3227,  3219,  3221,     0,     0,     0,  1844,     0,     0,
    3014,     0,     0,     0,     0,  3252,  1498,     0,  3021,  3255,
       0,  3024,  3025,     0,     0,     0,  1502,     0,  3231,  1572,
       0,  1573,  3233,     0,  3248,  3235,     0,  3251,     0,  3266,
       0,     0,     0,     0,  1574,     0,  3241,  3242,  3243,  3244,
       0,   807,   808,  3273,     0,  1575,  3274,  3275,  3253,     0,
       0,     0,  3256,     0,     0,     0,     0,   809,     0,  3260,
       0,  3262,     0,     0,     0,  1519,  1520,     0,     0,     0,
    1524,     0,     0,  1527,  2884,     0,     0,     0,     0,  1576,
       0,     0,     0,     0,     0,  1534,  2885,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   810,     0,     0,     0,     0,     0,     0,   811,
       0,     0,     0,     0,  1333,  2886,     0,     0,   812,  1946,
     813,     0,  1334,     0,     0,   814,     0,     0,   815,     0,
    1335,     0,     0,     0,   816,     0,     0,  1954,   817,     0,
       0,     0,     0,     0,     0,   818,  3115,     0,  1336,     0,
       0,     0,     0,   819,     0,  1337,     0,     0,  2887,     0,
       0,     0,   820,     0,     0,     0,     0,  3126,  1982,     0,
       0,     0,     0,    70,    71,     0,  1990,     0,     0,     0,
       0,   821,  1338,     0,     0,     0,     0,  1996,     0,   121,
       0,     0,     0,  1339,     0,     0,     0,     0,     0,     0,
       0,    70,    71,     0,  2011,   822,     0,     0,     0,     0,
       0,     0,   338,     0,     0,     0,  2023,   121,     0,  2603,
       0,  2030,     0,   823,     0,     0,  1692,     0,     0,     0,
     599,   123,     0,     0,     0,     0,   824,   825,  1340,     0,
       0,     0,     0,     0,     0,   121,  1341,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3188,  3189,   123,
    3191,   826,  3193,  3194,     0,     0,  3196,     0,     0,     0,
    2629,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     124,     0,     0,     0,     0,     0,     0,   123,     0,     0,
     827,     0,     0,     0,     0,     0,     0,     0,     0,  1342,
       0,     0,     0,     0,   828,     0,   829,     0,   124,     0,
       0,     0,  1343,     0,     0,     0,     0,     0,     0,     0,
    1621,  1622,   830,     0,     0,     0,     0,   831,  3224,     0,
    1344,     0,     0,     0,     0,   832,   124,     0,     0,     0,
       0,     0,  2888,   833,  2889,     0,     0,     0,   126,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1681,     0,     0,     0,   834,     0,     0,     0,     0,
       0,     0,  2199,     0,     0,     0,   126,  3257,     0,     0,
       0,   835,   836,     0,   837,     0,     0,     0,     0,     0,
       0,   339,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2232,  2890,     0,   126,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   131,     0,     0,     0,   838,   132,     0,     0,     0,
       0,     0,     0,  2269,     0,     0,  2270,   340,     0,     0,
       0,  2283,     0,     0,  1948,     0,     0,  2288,  2289,   131,
       0,     0,     0,     0,   132,     0,  2294,     0,     0,     0,
       0,     0,     0,  2295,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   131,     0,     0,
       0,     0,   132,     0,     0,     0,     0,     0,     0,     0,
    1983,     0,     0,     0,     0,     0,  1989,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2338,  1995,     0,   341,
       0,     0,     0,     0,     0,     0,     0,     0,  2349,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,     0,     0,     0,     0,     0,     0,     0,
       0,  2402,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2426,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2439,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2444,
    2919,  2445,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2454,     0,     0,  2456,  2457,  2458,  2459,  2461,     0,
    2463,     0,     0,     0,  2464,     0,     0,     0,     0,  2465,
    2467,  2468,  2469,  2470,  2472,     0,     0,  2473,  2474,     0,
       0,     0,     0,  2476,  2477,  2478,  2479,     0,     0,  2480,
    2481,     0,     0,     0,     0,     0,  2482,  2483,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2088,  2089,  2090,     0,  2285,     0,     0,     0,  2092,  2093,
    2094,     0,     0,     0,     0,  2104,     0,     0,     0,  2107,
    2108,  2109,     0,     0,  2110,  2111,     0,  2113,  2114,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2010,     0,     0,  1805,     0,     0,     0,
       0,  1806,     0,     0,     0,     0,     0,     0,   121,     0,
       0,  2186,  2187,     0,     0,  2189,  2190,     0,  2339,  2192,
       0,     0,  2195,     0,  2345,     0,     0,  1807,  1808,     0,
    1809,  1810,     0,     0,     0,     0,   404,     0,     0,     0,
       0,     0,  1811,     0,   405,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1812,  1813,     0,     0,
    2594,     0,     0,  2597,  1814,     0,     0,  1815,     0,     0,
       0,     0,     0,     0,  2602,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1816,     0,     0,     0,     0,
    2606,     0,     0,     0,  1817,  1818,     0,     0,  1819,   124,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  3068,     0,     0,     0,  3073,     0,     0,     0,     0,
       0,     0,  2625,     0,     0,     0,     0,     0,     0,  2400,
    1820,     0,     0,     0,  2405,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2428,     0,     0,     0,     0,   126,     0,     0,
    2431,  1821,     0,     0,     0,     0,  2438,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2668,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2455,     0,     0,     0,     0,     0,  2684,
    2462,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1822,     0,     0,  3143,
       0,     0,  1823,     0,     0,   132,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1824,     0,     0,     0,     0,     0,     0,  3165,     0,     0,
       0,  1825,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2721,
       0,     0,     0,     0,     0,     0,     0,     0,   406,     0,
       0,   407,     0,  1826,  1827,  2729,     0,     0,     0,     0,
       0,     0,  2736,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1828,     0,
       0,     0,     0,     0,  2754,     0,     0,     0,     0,     0,
       0,     0,     0,  2763,     0,     0,     0,  2765,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,  1829,     0,     0,  2593,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,  3238,     0,
       0,     0,  2607,     0,     0,     0,     0,     0,   121,     0,
       0,     0,     0,  2491,     0,     0,     0,     0,     0,     0,
       0,     0,   569,     0,     0,     0,     0,     0,  2500,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2503,  2631,
    2632,     0,     0,     0,     0,  2839,     0,     0,  2842,     0,
       0,     0,     0,  2633,     0,     0,     0,  2846,  2636,  2637,
     570,   571,     0,     0,  2639,  2640,   572,     0,     0,     0,
       0,     0,     0,  2859,     0,     0,  2862,     0,     0,     0,
       0,     0,     0,  2867,     0,     0,  2870,  2871,     0,   573,
     574,     0,     0,     0,     0,     0,     0,     0,     0,   124,
       0,     0,     0,     0,     0,     0,     0,     0,  2676,     0,
    2588,     0,     0,     0,     0,     0,  2590,     0,     0,  2683,
       0,     0,     0,     0,     0,     0,     0,  2920,  2921,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   126,     0,     0,
       0,     0,  2699,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   575,  2949,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2718,     0,     0,     0,
       0,     0,   576,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2737,     0,     0,   577,     0,  2741,
     703,     0,   121,     0,     0,  2746,     0,     0,     0,     0,
    2750,     0,     0,     0,  2753,   132,  2755,     0,  2757,     0,
       0,  2760,     0,  2762,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   704,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3005,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   578,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   579,     0,     0,     0,     0,     0,     0,     0,
       0,  3026,     0,   124,     0,     0,     0,     0,     0,     0,
       0,     0,  3037,     0,     0,     0,     0,     0,     0,   705,
       0,     0,     0,     0,     0,     0,     0,     0,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,     0,   580,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   126,     0,     0,     0,  3093,     0,     0,     0,  3099,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   706,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2770,     0,  2771,     0,     0,     0,     0,     0,     0,
       0,     0,   707,     0,     0,     0,     0,     0,  2911,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2923,     0,  3116,  3117,     0,  3119,
       0,     0,     0,     0,  3121,  3122,     0,     0,     0,   132,
       0,  3125,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2809,  2810,  2811,  2812,  2813,     0,  2815,
    2816,     0,     0,     0,  2820,  2821,  2822,  2823,  2824,  2944,
    2826,  2827,     0,     0,     0,     0,  2951,     0,  3155,     0,
       0,  2834,     0,  2835,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2958,     0,  2960,     0,     0,     0,     0,
       0,     0,     0,  3179,     0,     0,   708,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
       0,     0,     0,     0,     0,     0,  3004,     0,     0,     0,
       0,     0,  3008,     0,     0,     0,  3010,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  3016,     0,     0,     0,     0,     0,     0,     0,
       0,  3226,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    3236,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  3247,     0,     0,  3250,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    3071,  3072,     0,     0,  2963,     0,     0,     0,  1237,  1238,
    1239,     0,     0,  2968,  2969,  2970,  2971,  2972,     0,  2974,
    2975,     0,  2977,  2978,  2979,  2980,  2981,     0,  2983,  2984,
       0,  2986,  2987,  2988,  2989,  2990,     0,  2992,  2993,   121,
    2995,  1240,  1241,     0,     0,  1242,     0,     0,  1243,     0,
    2998,  2999,     0,     0,     0,     0,  1244,     0,     0,     0,
    1245,  3002,     0,     0,     0,     0,     0,     0,   121,     0,
    1246,  1247,     0,     0,     0,     0,     0,     0,  1248,  1249,
       0,   123,     0,     0,     0,     0,     0,     0,     0,  1250,
       0,     0,     0,     0,     0,     0,  1251,     0,     0,     0,
       0,     0,     0,     0,  1252,     0,     0,     0,  1253,  1254,
     123,     0,  1255,     0,     0,     0,     0,  3135,     0,     0,
       0,     0,   121,     0,     0,     0,     0,     0,     0,     0,
     124,     0,  1256,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1257,     0,     0,   124,
       0,     0,     0,     0,     0,     0,     0,   586,     0,     0,
     121,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1258,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   126,     0,
       0,   121,     0,     0,     0,     0,     0,     0,  3105,     0,
       0,     0,  1259,   124,     0,     0,     0,  3107,     0,     0,
       0,     0,     0,     0,     0,     0,  3109,   126,  3110,     0,
       0,     0,  3112,     0,     0,  3211,     0,     0,     0,     0,
       0,     0,     0,  1612,     0,     0,     0,     0,  1260,     0,
    1261,     0,     0,  2453,     0,     0,  1262,  1263,     0,  3223,
       0,   124,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   131,     0,  1264,  1265,     0,   132,     0,     0,     0,
       0,   126,     0,     0,     0,  1266,  1267,     0,     0,     0,
       0,     0,   124,     0,     0,     0,     0,     0,     0,     0,
     131,     0,     0,     0,     0,   132,  3249,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1268,     0,  1269,     0,
       0,     0,     0,     0,     0,     0,     0,  3263,     0,   126,
    3264,     0,     0,  1270,     0,  1271,  3182,     0,  3183,     0,
    3184,   590,  1272,  3185,     0,  3186,   121,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   132,
     126,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1273,     0,     0,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   132,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,   587,   124,   132,  1206,
       0,     0,     0,     0,  1207,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   126,     0,     0,     0,     0,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,     0,     0,
       0,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   132,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,     1,     0,     0,     2,     0,     0,
       3,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     4,     0,     0,     0,     0,     0,
       5,     6,     0,     0,     0,     7,     8,     9,     0,     0,
       0,     0,     0,     0,     0,    10,     0,     0,     0,     0,
       0,     0,    11,     0,    12,    13,     0,     0,     0,     0,
       0,     0,     0,     0,    14,    15,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      16,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      17,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    18,     0,     0,     0,     0,     0,    19,
       0,     0,     0,    20,     0,     0,     0,    21,    22,     0,
       0,     0,     0,    23,    24,     0,     0,    25,     0,     0,
       0,     0,     0,    26,   192,     0,     0,   193,     0,    27,
     194,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      28,     0,     0,     0,    29,    30,    31,     0,     0,    32,
      33,   195,     0,     0,     0,   196,   197,   198,     0,     0,
       0,     0,    34,     0,     0,   199,    35,   200,     0,     0,
       0,     0,   201,     0,   202,   203,   204,     0,     0,     0,
       0,     0,   205,     0,   206,     0,     0,     0,    36,     0,
      37,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    39,     0,    40,     0,     0,     0,     0,
       0,     0,    41,     0,     0,     0,    42,     0,     0,   207,
      43,     0,    44,    45,     0,    46,     0,     0,     0,     0,
      47,     0,     0,     0,     0,     0,     0,     0,     0,   208,
       0,     0,     0,     0,     0,     0,    48,     0,   209,     0,
     210,   211,    49,   212,   213,     0,     0,   214,     0,     0,
       0,   215,     0,   216,  1657,     0,     0,     0,     0,   217,
       0,    50,     0,    51,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    52,     0,    53,   218,
     219,     0,     0,     0,   220,    54,     0,     0,    55,    56,
       0,     0,   221,     0,     0,     0,   222,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   223,    57,
     224,     0,     0,     0,     0,     0,     0,   225,    58,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   226,     0,   227,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   228,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,     0,   230,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   231,     0,     0,     0,     0,     0,     0,
       0,   232,     0,     0,     0,     0,     0,   233,     0,   234,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,  1658,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   235
};

static const yytype_int16 yycheck[] =
{
       3,    56,   559,  1749,  1089,   829,  1489,   322,    11,   513,
    1763,     3,     4,    16,     4,  1238,    37,     4,     0,   523,
       4,   824,   825,  1992,     5,  1994,     3,     4,    66,     5,
       5,    26,    34,  1786,    37,     5,     4,    34,     3,     4,
       4,    34,    16,    46,     4,    36,     4,     5,     4,    18,
      50,    26,    55,    16,    29,    58,    27,    66,    61,     5,
      47,     5,    65,    50,   106,    68,    89,     5,     5,   168,
      73,    74,     3,     4,    77,   328,   145,    80,    81,     4,
      21,    84,     4,    42,    87,    88,   156,    16,    91,    21,
      20,    94,     3,     4,    97,   133,    18,    84,  1396,     3,
       4,     5,  1400,    16,    61,    92,   127,   247,   149,    28,
     113,   114,   115,   116,   117,   118,    72,    16,   116,   186,
       3,     4,     3,     4,    72,    28,    16,   118,   123,    21,
       5,   134,  1430,  1431,  1432,   220,     5,     4,   108,     3,
       4,    27,    24,    25,   139,   132,   116,    64,   123,     3,
       4,   122,     3,     4,   253,    86,     5,     5,     4,     0,
       4,     5,     4,     4,   139,   154,   169,    53,   178,    11,
      56,     3,     4,   160,   132,  3161,   132,  1196,    35,   200,
    1199,   202,    68,   204,   205,    33,   220,    38,    15,     3,
       4,   260,   195,   266,   215,    70,    21,   200,    21,   298,
     210,  1220,   287,   187,   193,   180,    38,    93,   133,   211,
     132,   232,   352,   202,     3,     4,   326,   107,   211,     3,
       4,    21,   214,   136,   106,   111,   224,  3213,   172,     3,
       4,   301,   219,   113,    43,   172,   155,   214,   305,   309,
       5,   232,   237,   284,   231,   344,     4,    61,    72,   214,
      13,    14,   155,   240,   241,   220,   220,   326,   300,   218,
     255,   295,   237,     5,   233,   252,   197,   254,    13,    43,
     156,   261,   275,   231,    66,   231,   314,    61,   191,   242,
     255,   180,   240,   241,   240,   241,   289,   285,   132,   260,
      64,     3,     4,   348,   251,     4,   283,   148,     3,     4,
     323,   147,   267,    66,  1128,     5,     4,   310,   311,   231,
      66,   233,   312,   122,    72,   226,   148,   326,   240,   241,
     341,    66,   324,   326,   262,   328,     4,   324,    66,   242,
     295,   324,    66,   274,   214,   338,   339,     4,   341,   342,
     270,   344,   274,    69,   353,   226,   328,   291,   122,   339,
     219,   354,   298,   322,   291,   342,   287,   332,   350,   226,
      21,   865,   330,    72,   367,   368,     4,   234,   235,   298,
     330,   352,   359,   350,   132,   359,   352,   340,   348,  1077,
    1078,  1079,   274,   329,   342,   350,   342,   231,   391,   115,
     348,   394,   395,   310,   397,     4,   240,   241,   401,   402,
     322,   359,   397,   395,   396,    72,   393,   351,   275,   412,
     413,     4,   221,   400,   401,   390,   419,   732,   395,   396,
     342,   424,   425,   132,   343,   399,    19,   340,   339,   432,
     395,   396,   221,   436,   132,   393,   285,   393,    66,  1263,
     343,   310,   400,   401,   400,   401,    43,   221,   352,   274,
      43,   274,   455,   456,   217,   218,   339,  1281,  1156,   462,
     463,   464,   465,   466,   467,   132,   469,   251,    61,   472,
     473,   393,   217,   231,   274,   339,  2229,   219,   400,   401,
      69,     4,   240,   241,  1707,   339,     4,     5,   339,   150,
    1973,   512,   495,   339,   132,   304,   499,    11,   342,   266,
       5,   504,   505,   506,   507,   508,   509,   339,   511,     4,
     513,   514,   515,  1736,  1317,  2268,   402,   110,    96,   219,
     523,   524,   231,    55,   168,   122,   115,   394,  2961,     5,
    1034,   240,   241,   231,   326,    95,  1759,    13,    14,   132,
     303,   116,   240,   241,    58,   271,  1349,     4,   260,   393,
     339,   314,   315,   225,    72,   260,   400,   401,   303,   333,
      49,   353,   288,   289,   231,    79,     4,    27,   310,   314,
     326,     5,   298,   240,   241,    70,   108,  1081,    96,   131,
     583,   584,    43,    72,   342,   178,   607,   119,   326,   352,
      66,    59,   326,   231,  1892,   109,    95,   353,   601,    91,
      89,     4,   240,   241,    61,    95,   309,   352,   280,   132,
       4,   220,    62,   274,   132,   353,   108,   131,   178,   353,
     152,   135,     3,     4,   221,     3,     4,    61,   221,   684,
      98,     0,   330,   342,   637,   393,   150,    71,   231,   157,
     661,    47,   400,   401,   342,    66,   307,   240,   241,   224,
      43,   323,     4,  1672,   298,  3088,  1675,     4,   251,   155,
      32,   122,   122,   256,    27,   391,   392,  3100,    13,    14,
     279,    66,    32,     5,   226,   342,    70,   680,   287,   178,
       4,   394,   271,     4,   393,     3,     4,    86,   178,    95,
     158,   400,   401,    96,     5,   393,   146,   163,   326,   288,
     289,   190,   400,   401,   342,   201,    27,   304,   231,    61,
     285,     5,   133,   231,   219,   181,   771,   240,   241,    40,
       4,    66,   240,   241,   779,   353,   393,   730,   188,   122,
     133,   103,    53,   400,   401,   790,     4,   740,   133,   794,
      13,   217,   218,   798,    33,  1569,    67,    68,  2717,   342,
       5,   806,    13,    14,     5,   393,  1580,   178,   232,   122,
     221,     5,   400,   401,   156,   358,   359,   360,   361,   362,
     363,   364,   365,   366,   367,   368,   369,   370,   371,   372,
     373,   374,   375,   376,   377,   378,   379,   380,   381,   382,
     383,   384,   385,   386,   251,    49,  1195,     4,   197,   322,
     393,   804,   391,   392,   221,    66,     4,   400,   401,   341,
     129,   261,   184,   219,   274,   283,    70,   251,    72,   342,
     823,  1519,   182,   826,   342,   339,   276,   303,   221,  1527,
     348,    72,    13,    14,     3,     4,    15,    66,   314,   315,
      27,     4,    49,   319,   192,    52,   849,     5,   337,   173,
     174,   854,   855,   856,   857,    13,    14,   860,     5,   862,
     238,   864,   865,   866,   353,    72,   326,     3,     4,    38,
     393,  1375,   217,   218,    43,   393,   352,   400,   401,   260,
     398,     5,   400,   401,    91,    66,   155,   247,   287,    13,
      14,    13,    14,   314,    12,    69,   260,   260,   222,   251,
     350,   108,   957,    95,   133,   178,   328,   114,    66,   301,
      95,   232,   260,   102,   274,   287,   280,   309,   392,   314,
     238,   293,   243,   244,   245,   246,   400,    48,   402,   173,
     174,  2016,   201,   122,    70,   122,     5,   210,   941,    66,
     943,   115,    66,    64,    66,   948,   949,    16,   951,   952,
     953,   954,   955,   122,   208,     5,   217,   218,   303,   283,
     167,   193,    66,    13,    14,   139,   969,   970,    89,   314,
     315,    35,     5,   976,   977,    72,   139,     3,     4,   148,
      13,    14,     4,   190,  2207,     5,   178,   335,   109,    97,
      66,     3,     4,   178,   997,   998,   999,  1000,  1001,    95,
    1003,   188,  1005,  1006,     3,     4,   133,   352,   129,    15,
      32,    27,   133,     5,  2237,    72,    66,   338,   326,   137,
    1524,   275,     3,     4,   267,   214,  1029,  1030,  1031,   133,
    1033,  1034,  1035,    66,  1037,    66,   217,   218,  1059,   283,
     219,    27,   303,  2266,   165,   166,   225,  1850,    78,     3,
       4,   327,   221,   314,   315,    97,  1059,   133,  1061,   217,
     218,  2359,  2360,  2361,  2362,  2363,  2364,  2365,  2366,  2367,
      72,  1074,   326,   236,    39,    80,    72,    66,  1081,  1082,
      61,  2100,   178,   337,  1087,   314,    51,   274,    66,     3,
       4,   352,     4,   217,   218,   217,   218,   271,   216,   306,
      33,  1104,   133,  2122,    16,  1108,   122,   228,    30,   129,
      64,     5,   138,  2132,   288,   289,  2135,    82,   239,  1122,
    1123,  1124,   303,  2142,    13,    14,   138,  1130,  1204,   336,
     337,     4,  1135,   314,   315,  1211,   122,     4,  2157,   326,
       5,  2160,   349,    22,   133,   303,   353,  1150,   144,  2168,
       4,  1206,  2171,   173,   174,   133,   314,   315,     4,     5,
     182,   319,     4,   193,    66,  1205,  1169,   217,   218,    66,
     339,   352,  1212,  2396,    20,    54,   192,    66,    57,   303,
     176,   303,     4,    66,   217,   218,     5,   314,   309,   310,
     314,   315,   314,   315,   352,   319,     5,    14,    15,   219,
       3,     4,     4,   168,     5,    22,   192,    30,    66,     5,
     314,    90,     5,    30,     5,    13,    14,   391,   392,    65,
       5,    38,     3,     4,   138,   247,    72,     5,   352,    66,
     352,   133,   154,     4,     5,    16,   133,  1636,   314,     4,
      66,    33,   121,    60,   260,   124,     4,   169,   213,  1648,
     133,   281,   274,   303,     4,   101,  1259,     3,     4,     3,
       4,    78,   292,   283,   314,   315,    66,   388,    66,   319,
     303,  1670,  1671,   269,   260,   133,   198,  1280,     4,   125,
     202,   314,   315,   314,     4,     4,   319,  1290,     3,     4,
     310,     5,  3038,   106,     3,     4,   133,  1995,   144,    91,
      66,   133,   352,     5,  1307,     5,  1309,   133,     4,   101,
       4,  1314,  1315,  1316,     4,   161,   108,    32,    64,   352,
      64,  1324,   168,    43,  1327,   314,  1329,   292,   217,   218,
     176,   154,   328,   133,    43,    39,   314,   302,     3,     4,
       5,   226,   264,  1346,     4,  1348,   169,    51,     4,     3,
       4,     4,   155,  1356,  1357,     4,     5,   174,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   133,  1371,  1372,
      49,     4,  1375,  1376,  1377,   198,     3,     4,    82,   202,
    1383,     4,  1385,   262,  3031,  1388,   308,  1390,   353,    43,
       4,     5,   238,    72,     4,   317,   318,     4,   201,     3,
       4,  1456,   122,  3050,     5,    22,     4,     5,   200,     4,
      89,     4,   314,   122,   303,     4,   262,   314,   297,   217,
     218,   267,     4,   269,  2647,   314,   315,     3,     4,     5,
    2653,   314,     4,  1436,     4,  2658,    66,    54,  1441,    43,
      57,   264,  1445,    60,  1447,  1448,   145,  1468,     4,  1452,
       8,   297,   298,   173,   174,    10,   314,    45,    46,     5,
     306,   253,   309,   352,   168,  1468,   394,  1470,   122,  1472,
    1473,  1474,  1475,    90,   291,  1478,  1479,   314,  1481,  1482,
     193,  1484,   328,  1486,     4,   308,  1489,     4,   314,     3,
       4,   308,   309,   192,   317,   318,    96,    11,   290,  1502,
     193,   221,   222,   133,   121,   303,  1509,   124,  1529,   213,
    1513,  1514,  1515,   202,   314,     4,   314,   315,   122,  2538,
      72,  1524,  1525,   340,     4,  1528,  1547,   127,  2547,   208,
     225,   323,     5,  1536,   225,  1538,    88,  2556,  1541,     3,
       4,     4,   388,   173,   174,    97,     5,    11,   314,    19,
     225,   214,     4,  3200,   352,   641,   108,   220,   644,   645,
    3207,   260,    37,   283,     3,     4,    90,   221,     4,     5,
     387,   388,   389,   215,    44,   392,   215,    47,     3,     4,
       5,     6,     7,    90,    72,  1588,    72,  1590,   292,    72,
    1593,  1594,   144,  1596,   260,  1598,   275,     5,   302,   261,
      49,  1604,     5,    52,   267,  1608,     4,   195,   196,     3,
       4,     5,   212,     4,  1617,    85,   168,   434,  3265,     4,
    3267,   325,    92,    72,     4,     5,     4,   326,     4,   229,
     334,   225,   295,   103,   104,     4,     5,   501,   502,   227,
     110,  2339,   117,  1185,  1186,   262,   170,   326,     5,   353,
       4,    95,    95,   283,    95,     3,     4,  2880,   337,   108,
       8,     9,    10,   170,     5,   114,     5,   142,   143,   139,
       5,    95,   224,  2896,  2876,     4,   151,  2879,  2901,  2881,
     297,     4,  1703,     5,   314,     5,     5,   350,     5,   159,
       3,     4,     5,     6,     7,  2897,  2898,     4,   320,   299,
     175,  1704,  1705,  1706,     5,     4,   108,   177,   178,     4,
     185,   328,     5,  2112,   184,  2917,    16,   269,   167,     4,
      16,  2120,  2121,  1726,     4,     4,     3,     4,  1731,     6,
       7,  2130,  2131,   396,   258,   259,     4,    95,   106,   209,
    2438,  2140,  2141,     5,     5,    95,   298,     4,   348,   273,
      95,   258,   259,     5,  1757,  1758,  2155,  2156,     5,   359,
       5,    58,    95,     4,  2462,  1768,   273,  2166,  2167,     5,
    1773,     5,     4,     4,  2173,     5,     5,  1780,     4,    70,
       5,  2285,    79,     5,  2183,    66,   256,     3,     4,     5,
       6,     7,  1795,   345,     5,   347,   320,     4,  1801,    96,
       4,     4,  1805,    11,  1807,  1808,     5,  1810,  1811,  1812,
      11,  1814,   109,   320,  1817,  1818,  1819,     4,  1821,  1822,
    1823,  1824,  1825,  1826,  1827,  1828,     4,     4,     4,  1832,
    1833,  1834,  1835,     5,   131,     5,     4,     4,   135,  1842,
    1843,  2345,   312,  1846,  1847,  1848,     4,     4,   129,  1852,
    1853,     5,   133,   150,   178,     5,   326,   306,    72,    73,
      74,     5,  1865,  1866,     4,  1868,  1869,     5,     4,   187,
     178,     4,    41,     5,     4,    41,   297,   297,   320,   330,
       5,     4,   322,     4,     4,    99,    37,   336,   337,   359,
       5,     5,   173,   174,     5,     5,     4,   178,   112,     4,
     349,  2405,   199,     5,   353,     5,     5,   724,     5,     5,
     311,   311,     5,     5,   128,     4,     4,    43,     5,     5,
       5,     5,     5,     5,     4,   742,     4,   274,     5,     5,
       4,  1952,     5,     5,     5,  2633,     5,  1940,   219,  1942,
    1943,     5,     5,    13,  1947,     5,   274,   274,   162,  1952,
    1953,   116,  1955,  1956,  1957,     5,  1959,  1960,   172,  1962,
     274,  1964,  1965,   116,  1967,  1968,     4,  1970,   274,  1972,
    1973,   274,     5,   116,  3197,   242,   127,    43,  2676,   242,
     194,     5,  1985,     4,   242,  2683,   280,     5,     5,   203,
    1993,   242,    60,     4,     4,  1998,  1999,   278,     4,    11,
       5,  2004,   283,     5,     5,     5,     5,  2028,     4,   223,
    2013,   828,     4,   122,     5,   122,   833,     5,     5,  2040,
       4,    11,     5,  2044,     5,     4,   274,     5,     5,   310,
       4,     0,     5,   314,     5,   249,     4,   274,     5,     5,
       4,     4,   260,     5,     5,     5,   327,  2050,   199,     5,
     201,   202,     5,   204,   205,  2753,     4,  2755,     4,  2757,
       4,     4,  2760,     4,  2762,     5,     4,   238,     5,   274,
     192,     4,   274,  2076,  2077,   285,   274,   291,  2081,   274,
     225,     4,   296,     4,  2087,     4,   237,     5,     4,     4,
     311,     5,     5,     5,     5,     5,     5,     4,     4,   313,
       5,     4,   316,  2502,     4,   256,   257,     4,   102,     5,
       5,   262,    13,  2512,  2513,   266,     5,     5,     5,     5,
       5,   356,   274,   356,  2523,   942,   274,  2631,  2632,     4,
       4,  2635,  2636,  2532,     4,  2639,  2640,  2536,  2537,   274,
       4,     4,     4,     4,   356,     4,  2545,  2546,     5,     4,
     356,   100,     5,     5,     5,  2554,  2555,   260,     4,   108,
       5,  2560,   260,     4,     4,   260,   260,   116,     5,   260,
     260,  2570,  2571,     4,   311,     4,   327,     5,     5,   330,
       5,     5,  2581,     4,  2583,   134,     5,     5,     4,     4,
     341,     5,   141,     5,     5,  2699,  1013,     5,     4,  2202,
    2203,     5,  2205,     5,     4,   311,     5,     5,     4,   403,
       5,     5,     4,   364,     4,     4,   328,     5,     5,   168,
       4,     4,   403,     5,     5,  2923,     4,   328,     5,     5,
     179,     4,   311,     5,     4,  2238,  2239,  2240,  2241,  2242,
    2243,  2244,  2245,  2246,     5,     5,  3070,     4,     4,     4,
       4,     4,     4,    11,     5,     5,     5,     5,     5,  2262,
       4,  2264,     5,     5,     5,     5,     4,     4,  3223,     5,
       5,     4,   403,     5,     5,   224,     5,     4,     4,   403,
       5,  2284,  2285,   232,     5,     5,     5,  2290,     4,     4,
     352,     5,     5,     5,     5,     4,     4,     4,  2301,  2302,
    2303,  2304,  2305,  2306,  2307,  2308,  2309,  2310,     5,     5,
    2313,  2314,  2315,  2316,  2317,  2318,  2319,  2320,     5,  2322,
    2323,  2324,     5,  2326,  2327,     4,  2329,     4,  2331,  2332,
    2333,     5,     5,     5,     5,     4,   285,     5,   489,  3163,
       4,     4,  2345,  2346,     4,     4,   403,     5,     5,   298,
       5,     5,   503,     5,     5,     5,     4,     4,   403,     5,
    2864,   512,     4,     4,     4,  2869,     5,   316,     5,     4,
     352,     5,     5,     4,  2773,     4,     4,  2776,     5,     5,
    2779,     5,     4,     4,   403,     4,     4,     4,   403,     5,
    2789,     5,     5,     5,  2397,     5,  2399,     5,  2401,  2798,
    2403,     4,  2405,  2406,     5,  2408,     4,  2911,  2807,     4,
    2413,  2414,     4,  2416,  2417,  2814,  2419,     4,  2421,     4,
     352,     5,     5,    43,     5,  2446,  2825,     4,     4,  3087,
       5,  2434,  2831,  2436,     5,   586,   587,  2440,     5,     5,
    2443,     4,     4,   440,     5,     5,     5,     5,   599,     3,
       4,     4,    72,   604,     4,  2891,     5,     4,     4,     4,
       4,     4,   613,     4,     4,    19,     4,  2488,     4,     4,
    1287,     4,   403,     5,     5,     4,  3068,     5,     5,     4,
       4,     4,     4,     4,     4,  3163,     5,  2490,   108,     4,
    3159,     5,     4,   500,     5,     5,   116,     5,     4,     4,
       4,     4,   122,     4,     4,     4,     4,     4,     4,   904,
       5,     4,     4,   343,     5,     5,     4,     4,     4,     4,
       4,     4,     4,     4,   144,     5,     4,     4,  1345,     5,
       4,    -1,     5,     4,    -1,     5,     5,  2592,     5,     4,
       4,     4,  1359,     5,     4,    -1,     5,     5,   168,     4,
       4,     4,     4,   704,   705,   706,   110,   708,     4,     4,
       4,    -1,     5,     4,     4,     4,   186,  2966,     5,     5,
       4,    -1,     5,     5,  2973,     5,     5,     4,   408,     5,
       5,     5,     4,  2982,     4,    -1,     5,     5,     5,    -1,
      -1,    -1,  2991,    -1,    -1,  2598,    -1,    -1,  2997,    -1,
      -1,    -1,  3001,    -1,   224,    -1,    -1,  2610,  2611,  2612,
    2613,  2614,  2615,  2616,  2617,  2618,  2619,  2620,  3175,  3176,
      -1,    -1,    -1,  2626,   178,    -1,    -1,    -1,  2631,  2632,
      -1,    -1,  2635,  2636,    -1,    -1,  2639,  2640,  2641,  2642,
    2643,  2644,  2645,  2646,    -1,  2648,  2649,  2650,    -1,   269,
      -1,  2654,  2655,  2656,  2657,    -1,  2659,  2660,    -1,  2662,
    2663,  2664,    -1,  2666,  2667,   285,  2669,    -1,    -1,  2672,
    2673,    -1,    -1,    -1,    -1,    -1,   827,    -1,   298,  1496,
    1497,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2696,    -1,    -1,  2699,  2700,    -1,    -1,
      -1,  2704,   256,    -1,    -1,    -1,  2709,  2710,    -1,  2712,
     330,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   345,    -1,   347,   348,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   581,    -1,    -1,    -1,    -1,    -1,    -1,   588,    -1,
    2439,   591,    -1,    -1,    -1,  2768,   596,    -1,   388,    -1,
     600,    -1,    -1,    -1,    -1,    -1,    -1,  2456,  2457,  2458,
      -1,    -1,  2461,    -1,  2463,  2464,    -1,    -1,  2467,  2468,
    2469,    -1,    -1,  2472,  2473,    -1,    -1,    -1,  2477,    -1,
    2479,  2480,    -1,  2482,    -1,   359,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,    -1,    -1,    -1,    -1,  2882,    -1,    -1,
    2843,    -1,    -1,    -1,  2847,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2857,  2858,   686,    -1,    -1,  2904,
    2863,  2864,    -1,  2908,    -1,  2868,  2869,  1018,    -1,  2914,
      -1,  2874,    -1,    -1,  2877,  2878,    -1,    -1,    -1,    -1,
      -1,  1032,  1699,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    20,    21,    22,    -1,    -1,  2899,  2900,    -1,    -1,
    2903,    -1,  2905,  2906,  2907,    -1,  2909,    -1,  2911,  2912,
      -1,  1728,    -1,  2916,    -1,  2594,  1733,  1734,  2597,    -1,
      -1,    -1,  1073,  2602,    53,    54,  2929,  2606,    57,    -1,
      -1,    -1,    -1,    -1,    -1,    64,    -1,    -1,  2941,    68,
      -1,    -1,    -1,    72,    -1,  1762,  2625,    -1,    -1,    -1,
      -1,    -1,    -1,    82,    83,    -1,    -1,    -1,  1775,  2962,
      -1,    90,    -1,    -1,    -1,    -1,    -1,  1784,  1785,    -1,
      -1,    -1,   101,    -1,    -1,    -1,    -1,    -1,    -1,  1796,
      -1,    -1,    -1,    -1,  3029,  3030,    -1,    -1,  3033,    -1,
    3035,   120,   121,    -1,    -1,   124,    -1,    -1,    -1,    -1,
      -1,  3004,    -1,  3048,  3049,    -1,  3009,    -1,  3011,  3054,
    3055,    -1,  3057,  1164,  3017,   144,  3061,    -1,    -1,    -1,
      -1,  3066,  3067,    -1,    -1,    -1,    -1,    -1,    -1,  3032,
      -1,   861,    -1,    -1,    -1,    -1,    -1,    -1,   868,   168,
      -1,    -1,  2721,    -1,    -1,    -1,    -1,    -1,  3051,    -1,
      -1,    -1,    -1,    -1,    -1,  3058,    -1,    -1,    -1,  3114,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   197,    -1,
      -1,    -1,    -1,    -1,    -1,  2754,    -1,    -1,   207,    -1,
      -1,    -1,  3127,    -1,  3087,  3130,    -1,    -1,    -1,    -1,
    3135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  3147,    -1,    -1,  3150,    -1,    -1,    -1,  3154,
      -1,  1262,    -1,    -1,    -1,  3118,    -1,    -1,    -1,    -1,
    3123,    -1,    -1,  3126,    -1,    -1,    -1,    -1,    -1,    -1,
    3133,   260,    -1,   262,    -1,    -1,    -1,    -1,    -1,   268,
     269,  3144,    -1,    -1,    -1,    -1,  3149,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   286,    -1,    -1,
    2839,    -1,    -1,    -1,    -1,    -1,    -1,  1318,    -1,   298,
      -1,  3192,  3175,  3176,    -1,    -1,    -1,  1328,    -1,    -1,
    2859,    -1,    -1,    -1,    -1,  3230,  1016,    -1,  2867,  3234,
      -1,  2870,  2871,    -1,    -1,    -1,  1026,    -1,  3201,   328,
      -1,   330,  3205,    -1,  3225,  3208,    -1,  3228,    -1,  3254,
      -1,    -1,    -1,    -1,   343,    -1,  3219,  3220,  3221,  3222,
      -1,     4,     5,  3268,    -1,   354,  3271,  3272,  3231,    -1,
      -1,    -1,  3235,    -1,    -1,    -1,    -1,    20,    -1,  3242,
      -1,  3244,    -1,    -1,    -1,  1075,  1076,    -1,    -1,    -1,
    1080,    -1,    -1,  1083,    60,    -1,    -1,    -1,    -1,   388,
      -1,    -1,    -1,    -1,    -1,  1095,    72,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    65,    -1,    -1,    -1,    -1,    -1,    -1,    72,
      -1,    -1,    -1,    -1,   100,   101,    -1,    -1,    81,  1450,
      83,    -1,   108,    -1,    -1,    88,    -1,    -1,    91,    -1,
     116,    -1,    -1,    -1,    97,    -1,    -1,  1468,   101,    -1,
      -1,    -1,    -1,    -1,    -1,   108,  3005,    -1,   134,    -1,
      -1,    -1,    -1,   116,    -1,   141,    -1,    -1,   144,    -1,
      -1,    -1,   125,    -1,    -1,    -1,    -1,  3026,  1499,    -1,
      -1,    -1,    -1,     3,     4,    -1,  1507,    -1,    -1,    -1,
      -1,   144,   168,    -1,    -1,    -1,    -1,  1518,    -1,    19,
      -1,    -1,    -1,   179,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,     4,    -1,  1535,   168,    -1,    -1,    -1,    -1,
      -1,    -1,    42,    -1,    -1,    -1,  1547,    19,    -1,  2216,
      -1,  1552,    -1,   186,    -1,    -1,  1236,    -1,    -1,    -1,
       4,    61,    -1,    -1,    -1,    -1,   199,   200,   224,    -1,
      -1,    -1,    -1,    -1,    -1,    19,   232,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3116,  3117,    61,
    3119,   224,  3121,  3122,    -1,    -1,  3125,    -1,    -1,    -1,
    2267,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     110,    -1,    -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,
     253,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   285,
      -1,    -1,    -1,    -1,   267,    -1,   269,    -1,   110,    -1,
      -1,    -1,   298,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1178,  1179,   285,    -1,    -1,    -1,    -1,   290,  3187,    -1,
     316,    -1,    -1,    -1,    -1,   298,   110,    -1,    -1,    -1,
      -1,    -1,   328,   306,   330,    -1,    -1,    -1,   178,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1219,    -1,    -1,    -1,   328,    -1,    -1,    -1,    -1,
      -1,    -1,  1703,    -1,    -1,    -1,   178,  3236,    -1,    -1,
      -1,   344,   345,    -1,   347,    -1,    -1,    -1,    -1,    -1,
      -1,   221,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1732,   388,    -1,   178,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   251,    -1,    -1,    -1,   388,   256,    -1,    -1,    -1,
      -1,    -1,    -1,  1764,    -1,    -1,  1767,   267,    -1,    -1,
      -1,  1772,    -1,    -1,  1454,    -1,    -1,  1778,  1779,   251,
      -1,    -1,    -1,    -1,   256,    -1,  1787,    -1,    -1,    -1,
      -1,    -1,    -1,  1794,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   251,    -1,    -1,
      -1,    -1,   256,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1500,    -1,    -1,    -1,    -1,    -1,  1506,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1837,  1517,    -1,   339,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1849,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   359,
     360,   361,   362,   363,   364,   365,   366,   367,   368,   369,
     370,   371,   372,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,   359,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,   359,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1952,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1979,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1997,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2010,
    2677,  2012,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2022,    -1,    -1,  2025,  2026,  2027,  2028,  2029,    -1,
    2031,    -1,    -1,    -1,  2035,    -1,    -1,    -1,    -1,  2040,
    2041,  2042,  2043,  2044,  2045,    -1,    -1,  2048,  2049,    -1,
      -1,    -1,    -1,  2054,  2055,  2056,  2057,    -1,    -1,  2060,
    2061,    -1,    -1,    -1,    -1,    -1,  2067,  2068,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1618,  1619,  1620,    -1,  1774,    -1,    -1,    -1,  1626,  1627,
    1628,    -1,    -1,    -1,    -1,  1633,    -1,    -1,    -1,  1637,
    1638,  1639,    -1,    -1,  1642,  1643,    -1,  1645,  1646,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     4,    -1,    -1,    22,    -1,    -1,    -1,
      -1,    27,    -1,    -1,    -1,    -1,    -1,    -1,    19,    -1,
      -1,  1679,  1680,    -1,    -1,  1683,  1684,    -1,  1838,  1687,
      -1,    -1,  1690,    -1,  1844,    -1,    -1,    53,    54,    -1,
      56,    57,    -1,    -1,    -1,    -1,    15,    -1,    -1,    -1,
      -1,    -1,    68,    -1,    23,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    82,    83,    -1,    -1,
    2201,    -1,    -1,  2204,    90,    -1,    -1,    93,    -1,    -1,
      -1,    -1,    -1,    -1,  2215,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   111,    -1,    -1,    -1,    -1,
    2231,    -1,    -1,    -1,   120,   121,    -1,    -1,   124,   110,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2918,    -1,    -1,    -1,  2922,    -1,    -1,    -1,    -1,
      -1,    -1,  2263,    -1,    -1,    -1,    -1,    -1,    -1,  1949,
     156,    -1,    -1,    -1,  1954,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1982,    -1,    -1,    -1,    -1,   178,    -1,    -1,
    1990,   197,    -1,    -1,    -1,    -1,  1996,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2327,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2023,    -1,    -1,    -1,    -1,    -1,  2350,
    2030,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,  3046,
      -1,    -1,   268,    -1,    -1,   256,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     286,    -1,    -1,    -1,    -1,    -1,    -1,  3074,    -1,    -1,
      -1,   297,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2430,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,    -1,
      -1,   280,    -1,   329,   330,  2446,    -1,    -1,    -1,    -1,
      -1,    -1,  2453,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   354,    -1,
      -1,    -1,    -1,    -1,  2475,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2484,    -1,    -1,    -1,  2488,   359,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   402,    -1,    -1,  2199,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,  3215,    -1,
      -1,    -1,  2232,    -1,    -1,    -1,    -1,    -1,    19,    -1,
      -1,    -1,    -1,  2091,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    33,    -1,    -1,    -1,    -1,    -1,  2106,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2116,  2269,
    2270,    -1,    -1,    -1,    -1,  2596,    -1,    -1,  2599,    -1,
      -1,    -1,    -1,  2283,    -1,    -1,    -1,  2608,  2288,  2289,
      71,    72,    -1,    -1,  2294,  2295,    77,    -1,    -1,    -1,
      -1,    -1,    -1,  2624,    -1,    -1,  2627,    -1,    -1,    -1,
      -1,    -1,    -1,  2634,    -1,    -1,  2637,  2638,    -1,   100,
     101,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2338,    -1,
    2188,    -1,    -1,    -1,    -1,    -1,  2194,    -1,    -1,  2349,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2678,  2679,   359,
     360,   361,   362,   363,   364,   365,   366,   367,   368,   369,
     370,   371,   372,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   178,    -1,    -1,
      -1,    -1,  2402,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   193,  2734,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2426,    -1,    -1,    -1,
      -1,    -1,   213,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2454,    -1,    -1,   238,    -1,  2459,
      17,    -1,    19,    -1,    -1,  2465,    -1,    -1,    -1,    -1,
    2470,    -1,    -1,    -1,  2474,   256,  2476,    -1,  2478,    -1,
      -1,  2481,    -1,  2483,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    63,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2838,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   312,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   323,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2872,    -1,   110,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2883,    -1,    -1,    -1,    -1,    -1,    -1,   126,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   359,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,    -1,   388,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   178,    -1,    -1,    -1,  2946,    -1,    -1,    -1,  2950,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   198,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2499,    -1,  2501,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   219,    -1,    -1,    -1,    -1,    -1,  2668,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2684,    -1,  3007,  3008,    -1,  3010,
      -1,    -1,    -1,    -1,  3015,  3016,    -1,    -1,    -1,   256,
      -1,  3022,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2561,  2562,  2563,  2564,  2565,    -1,  2567,
    2568,    -1,    -1,    -1,  2572,  2573,  2574,  2575,  2576,  2729,
    2578,  2579,    -1,    -1,    -1,    -1,  2736,    -1,  3059,    -1,
      -1,  2589,    -1,  2591,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2763,    -1,  2765,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  3094,    -1,    -1,   333,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   359,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
      -1,    -1,    -1,    -1,    -1,    -1,  2836,    -1,    -1,    -1,
      -1,    -1,  2842,    -1,    -1,    -1,  2846,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2862,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3192,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    3211,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  3225,    -1,    -1,  3228,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2920,  2921,    -1,    -1,  2772,    -1,    -1,    -1,    20,    21,
      22,    -1,    -1,  2781,  2782,  2783,  2784,  2785,    -1,  2787,
    2788,    -1,  2790,  2791,  2792,  2793,  2794,    -1,  2796,  2797,
      -1,  2799,  2800,  2801,  2802,  2803,    -1,  2805,  2806,    19,
    2808,    53,    54,    -1,    -1,    57,    -1,    -1,    60,    -1,
    2818,  2819,    -1,    -1,    -1,    -1,    68,    -1,    -1,    -1,
      72,  2829,    -1,    -1,    -1,    -1,    -1,    -1,    19,    -1,
      82,    83,    -1,    -1,    -1,    -1,    -1,    -1,    90,    91,
      -1,    61,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   101,
      -1,    -1,    -1,    -1,    -1,    -1,   108,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,   121,
      61,    -1,   124,    -1,    -1,    -1,    -1,  3037,    -1,    -1,
      -1,    -1,    19,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     110,    -1,   144,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   168,    -1,    -1,   110,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    64,    -1,    -1,
      19,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   197,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   178,    -1,
      -1,    19,    -1,    -1,    -1,    -1,    -1,    -1,  2976,    -1,
      -1,    -1,   224,   110,    -1,    -1,    -1,  2985,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2994,   178,  2996,    -1,
      -1,    -1,  3000,    -1,    -1,  3155,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    61,    -1,    -1,    -1,    -1,   260,    -1,
     262,    -1,    -1,   102,    -1,    -1,   268,   269,    -1,  3179,
      -1,   110,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   251,    -1,   285,   286,    -1,   256,    -1,    -1,    -1,
      -1,   178,    -1,    -1,    -1,   297,   298,    -1,    -1,    -1,
      -1,    -1,   110,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     251,    -1,    -1,    -1,    -1,   256,  3226,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   328,    -1,   330,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3247,    -1,   178,
    3250,    -1,    -1,   345,    -1,   347,  3104,    -1,  3106,    -1,
    3108,   321,   354,  3111,    -1,  3113,    19,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   256,
     178,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   388,    -1,    -1,   359,
     360,   361,   362,   363,   364,   365,   366,   367,   368,   369,
     370,   371,   372,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,   256,   359,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   333,   110,   256,   178,
      -1,    -1,    -1,    -1,   183,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   359,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   178,    -1,    -1,    -1,    -1,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,    -1,    -1,
      -1,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   256,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   359,   360,   361,   362,
     363,   364,   365,   366,   367,   368,   369,   370,   371,   372,
     373,   374,   375,   376,   377,   378,   379,   380,   381,   382,
     383,   384,   385,   386,    44,    -1,    -1,    47,    -1,    -1,
      50,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    64,    -1,    -1,    -1,    -1,    -1,
      70,    71,    -1,    -1,    -1,    75,    76,    77,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    -1,    -1,    -1,
      -1,    -1,    92,    -1,    94,    95,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   104,   105,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   153,    -1,    -1,    -1,    -1,    -1,   159,
      -1,    -1,    -1,   163,    -1,    -1,    -1,   167,   168,    -1,
      -1,    -1,    -1,   173,   174,    -1,    -1,   177,    -1,    -1,
      -1,    -1,    -1,   183,    44,    -1,    -1,    47,    -1,   189,
      50,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     200,    -1,    -1,    -1,   204,   205,   206,    -1,    -1,   209,
     210,    71,    -1,    -1,    -1,    75,    76,    77,    -1,    -1,
      -1,    -1,   222,    -1,    -1,    85,   226,    87,    -1,    -1,
      -1,    -1,    92,    -1,    94,    95,    96,    -1,    -1,    -1,
      -1,    -1,   102,    -1,   104,    -1,    -1,    -1,   248,    -1,
     250,   251,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   263,    -1,   265,    -1,    -1,    -1,    -1,
      -1,    -1,   272,    -1,    -1,    -1,   276,    -1,    -1,   139,
     280,    -1,   282,   283,    -1,   285,    -1,    -1,    -1,    -1,
     290,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   159,
      -1,    -1,    -1,    -1,    -1,    -1,   306,    -1,   168,    -1,
     170,   171,   312,   173,   174,    -1,    -1,   177,    -1,    -1,
      -1,   181,    -1,   183,   183,    -1,    -1,    -1,    -1,   189,
      -1,   331,    -1,   333,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   346,    -1,   348,   209,
     210,    -1,    -1,    -1,   214,   355,    -1,    -1,   358,   359,
      -1,    -1,   222,    -1,    -1,    -1,   226,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   248,   389,
     250,    -1,    -1,    -1,    -1,    -1,    -1,   257,   398,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   283,    -1,   285,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   312,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   331,    -1,   333,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   343,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   351,    -1,    -1,    -1,    -1,    -1,   357,    -1,   359,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,   387,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   398
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint16 yystos[] =
{
       0,    44,    47,    50,    64,    70,    71,    75,    76,    77,
      85,    92,    94,    95,   104,   105,   130,   140,   153,   159,
     163,   167,   168,   173,   174,   177,   183,   189,   200,   204,
     205,   206,   209,   210,   222,   226,   248,   250,   251,   263,
     265,   272,   276,   280,   282,   283,   285,   290,   306,   312,
     331,   333,   346,   348,   355,   358,   359,   389,   398,   405,
      72,    11,    58,    79,   109,   131,   135,   150,   339,   442,
       3,     4,   226,   339,   406,   447,   214,   220,   267,   295,
     350,   396,   449,   328,     4,    43,   122,   173,   174,   221,
     222,   283,   454,    30,   154,   169,   198,   202,   264,   308,
     317,   318,   421,   456,    33,    91,   101,   108,   200,   253,
     290,   323,   458,    43,    64,   122,   221,   333,   406,   469,
       4,    19,    43,    61,   110,   132,   178,   221,   231,   240,
     241,   251,   256,   342,   358,   359,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,   393,   400,   401,   408,   416,   417,   418,
     471,    35,   472,   408,    47,    50,    84,    92,   160,   219,
     252,   254,   283,   359,   407,   408,    70,   406,   474,   163,
     181,   475,    44,    47,    50,    71,    75,    76,    77,    85,
      87,    92,    94,    95,    96,   102,   104,   139,   159,   168,
     170,   171,   173,   174,   177,   181,   183,   189,   209,   210,
     214,   222,   226,   248,   250,   257,   283,   285,   312,   331,
     333,   343,   351,   357,   359,   398,   476,    91,   108,   527,
      19,    44,    47,    85,    92,   103,   104,   110,   139,   159,
     177,   178,   184,   209,   256,   312,   326,   359,   530,    72,
     408,    66,   326,   353,   618,    66,   326,   353,   617,    96,
     127,   212,   229,   299,   348,   359,   536,    15,     4,    49,
      52,    72,    91,   108,   114,   167,   190,   306,   336,   337,
     349,   353,   599,     5,    26,    29,   123,   139,   180,   237,
     255,   332,   390,   539,   266,   560,     5,    72,    96,   157,
     348,   398,   408,   561,     5,   562,    62,   146,   261,   276,
     350,   579,    49,    70,    72,   208,   275,   326,   337,   600,
     326,   616,    72,   232,   392,   400,   402,   601,    42,   221,
     267,   339,   406,   416,   418,   602,     5,   348,   359,   408,
     605,    78,   193,   281,   292,   606,     4,   607,    96,   579,
       4,    70,   614,    66,   326,   353,   615,   221,   339,   406,
     619,    26,   123,   139,   237,   255,   397,   621,    55,   108,
     119,   152,   341,   643,   644,     4,    39,    51,    82,   168,
     213,   292,   302,   325,   334,   353,   435,     4,   139,   236,
     645,   339,   406,   647,    15,    23,   277,   280,   417,   648,
     266,   652,   339,   406,   653,     0,     5,   408,    64,   406,
     443,   309,     5,     4,   339,   406,   444,     5,    34,   324,
     445,   138,   406,   446,   394,   138,   406,   448,   406,     4,
     220,   279,   287,   452,   214,   350,   395,   396,   406,   451,
     408,   155,   201,   450,   226,   406,    86,   197,   287,   406,
     453,     5,   406,   406,   406,     4,   173,   174,   222,   283,
     455,     4,   406,   406,   406,   225,   280,   323,   459,     5,
     262,   460,     4,    33,   461,     5,   462,     5,   466,     5,
      33,   467,     4,    70,   468,   406,     8,     9,    10,   406,
     412,   413,   414,   415,   406,   406,    43,   122,   221,   406,
     470,   406,   221,   416,   418,   406,    37,   117,   142,   143,
     151,   175,   185,   423,   406,     4,   408,   408,   408,   408,
     408,   408,   408,   408,   408,   408,   129,     5,    72,    58,
      79,    96,   109,   131,   135,   150,   199,   479,   131,   226,
     481,   214,   220,   267,   295,   350,   395,   396,   406,   463,
     482,   328,   485,   193,   486,   154,   193,   202,   488,    33,
      71,    72,    77,   100,   101,   193,   213,   238,   312,   323,
     388,   416,   490,   406,   418,   493,    64,   333,   416,   494,
     321,   416,   418,   495,    35,   496,   416,   418,   497,     4,
     416,   418,   498,    48,    64,    89,   109,   129,   133,   165,
     166,   228,   239,   309,   310,   388,   502,   247,   352,   508,
      72,     5,    97,    66,   326,   353,   516,    66,   326,   353,
     515,     4,    96,   133,   500,     5,    71,   418,   499,    15,
      49,    72,    89,   190,   337,   353,   509,   579,    49,    72,
      89,   208,   275,   326,   337,   510,   326,   514,    72,   267,
     512,   327,    66,   326,   353,   513,    21,   150,   274,   307,
     517,    39,    51,    82,   168,   213,   292,   302,   353,   518,
     418,    97,    15,   219,   225,   525,   416,   528,    72,    80,
     531,    33,   532,    47,    95,   219,   533,   168,   253,   298,
     344,   534,   416,    17,    63,   126,   198,   219,   333,   416,
     535,     5,     5,   172,   291,   351,   416,     4,     5,   172,
     291,   416,     4,     4,   220,   538,     5,     4,     4,   133,
     406,     4,    49,    52,    72,   108,   114,   167,   306,   336,
     337,   349,   353,    72,    73,    74,    99,   112,   128,   162,
     172,   194,   203,   223,   249,   291,   296,   313,   316,   420,
       5,     4,   406,   408,     5,     5,   173,   174,   283,   540,
       5,   219,   555,     5,   542,     5,   129,   173,   174,   219,
     283,   310,   543,   102,   122,   214,   559,     5,   554,     5,
     219,   310,   557,     5,   219,   310,   558,     5,   219,   556,
       4,     5,   408,   408,   406,   406,     5,     4,     5,    20,
      65,    72,    81,    83,    88,    91,    97,   101,   108,   116,
     125,   144,   168,   186,   199,   200,   224,   253,   267,   269,
     285,   290,   298,   306,   328,   344,   345,   347,   388,   563,
     420,     5,     4,   226,   234,   235,   275,   394,   419,   406,
     416,   406,   416,     5,   406,    43,   122,   406,   604,   408,
     406,   416,   418,   603,   406,   423,   406,     4,   417,    59,
      98,   158,   283,   608,     4,     4,   406,     4,   168,   298,
     609,     5,   416,     4,    43,   122,   406,   620,   406,   106,
      66,   133,   173,   174,   283,   314,   623,   133,   642,    66,
     129,   133,   173,   174,   178,   219,   278,   283,   310,   314,
     327,   624,   625,    66,   133,   314,   641,     5,    66,   133,
     314,   622,     4,    36,   118,   232,   613,    72,   408,   438,
      72,   408,   439,    72,   408,   440,    12,   137,   216,   612,
     406,    18,   233,   322,   408,   436,     4,   406,   260,   406,
     441,   406,    64,   310,     4,   406,   406,     4,   261,   339,
     651,     4,   330,   649,     4,   330,   650,     4,   423,   138,
     406,   654,   406,   406,     4,     5,   406,    11,   406,   406,
     408,   406,    32,   103,   184,   287,   293,   422,   422,     4,
     226,   406,   406,     4,     4,     4,   406,   406,   406,   406,
     406,   406,     4,   406,     4,   406,   406,     4,     4,     4,
       4,     4,     4,     4,     5,     5,   416,     4,     5,     5,
      70,   406,   406,   412,   414,   414,   416,   406,   406,   406,
     406,   406,   406,   406,   416,   418,   415,   406,   406,   415,
     406,     5,   309,   113,   214,   480,   394,   220,   287,   483,
     193,    86,   197,   287,   484,   155,   201,   464,   464,     4,
     487,     4,   489,    89,   323,   220,   295,   491,   202,   492,
     193,     4,   423,   406,   406,   416,   416,   423,   423,   423,
     416,   423,   406,   416,     4,   505,     4,   418,   503,   225,
       4,   187,   359,   504,   225,   416,     4,   147,   339,   507,
       5,     5,   477,     4,   225,   149,   284,   409,   406,     4,
     511,   511,   511,   511,     4,     5,    20,    65,    72,   101,
     125,   144,   161,   168,   176,   238,   262,   267,   269,   297,
     298,   306,   328,   388,   573,   418,   215,   215,    72,   521,
      72,   522,    72,   523,    18,   233,   322,   519,   260,   524,
     406,     5,   478,   261,   526,   417,   423,     5,   416,   416,
     416,   416,     4,     4,     4,   408,     4,     4,   225,   406,
     420,     5,   406,   408,     4,    13,    14,    66,   217,   218,
     303,   314,   315,   352,    95,    95,    95,     5,   417,     5,
       5,    13,    14,    66,   217,   218,   303,   314,   315,   319,
     352,    95,    95,   178,    95,   178,   178,   183,   417,   546,
     551,    95,   178,     5,   544,     4,     4,    13,    66,   217,
     303,   314,   352,     5,   417,     5,    13,   178,   210,   428,
     417,     5,     5,   417,     4,   406,   417,    20,    21,    22,
      53,    54,    57,    60,    68,    72,    82,    83,    90,    91,
     101,   108,   116,   120,   121,   124,   144,   168,   197,   224,
     260,   262,   268,   269,   285,   286,   297,   298,   328,   330,
     345,   347,   354,   388,    72,    88,    97,   108,   144,   168,
     224,   269,   298,   345,   347,   320,     4,    32,   182,   247,
     274,   566,     5,    69,   115,   271,   288,   289,   391,   392,
     572,   108,   564,     4,    16,   298,   570,    43,   122,   221,
     571,     4,     5,    16,   242,   340,   406,   298,   572,   580,
     139,   572,   581,    38,    43,   122,   148,   221,   339,   406,
     582,   416,   408,   100,   108,   116,   134,   141,   168,   179,
     224,   232,   285,   298,   316,   585,    43,   122,   221,     5,
     298,   329,   589,    16,   136,   191,   242,   340,   590,   330,
     408,   591,     5,   108,   116,   348,    16,    16,     4,   406,
     406,   406,   406,   406,   406,   423,   406,   406,   415,   406,
       4,   423,     4,    43,   122,   221,   304,   610,    43,   122,
     221,   304,   611,     4,   106,     5,     5,    95,    95,    95,
       4,     5,     5,    95,     5,    95,   178,    95,   178,   625,
      66,   133,   178,   314,   629,    66,   133,   314,   640,    95,
     178,    66,   133,   314,   627,     4,    66,   133,   314,   626,
       5,     5,     4,     5,     5,     4,     4,     5,     5,     5,
     406,   322,   408,   437,   406,   406,   406,   406,   406,     4,
     406,   646,   406,   406,   417,    70,     4,     4,     5,     4,
       4,     5,     4,   106,   300,   424,   406,   406,    11,     5,
      11,   406,   406,    11,     4,    11,     4,     4,   406,   406,
     406,   406,   406,     4,   406,     5,   406,    32,   406,   457,
       5,     4,     4,    16,     4,   408,     4,     4,   423,     5,
     416,     4,   423,   406,   406,   406,   416,   406,   415,   406,
     406,     5,     5,   406,   418,   406,     4,   416,   406,   423,
     423,   424,   424,   424,   423,   415,   406,   423,   406,   409,
     506,   187,     5,     4,   423,   178,   178,     4,     5,     4,
       4,   406,   501,    41,    41,   406,    20,    21,    22,    53,
      54,    57,    64,    68,    72,    82,    83,    90,   101,   120,
     121,   124,   144,   168,   197,   207,   260,   262,   268,   269,
     286,   298,   328,   330,   343,   354,   388,    72,   144,   176,
     269,   328,   320,    32,   182,   247,   274,   574,   406,   238,
     406,   575,    16,   406,   297,   585,   297,   238,   406,   576,
     330,   577,    16,   107,   406,   322,   520,   406,     5,   424,
       4,     4,    61,   416,     4,     5,   537,   406,     5,     5,
       5,   428,   428,   186,   305,   426,     4,     4,     5,     5,
     541,   541,   541,     5,     5,   311,   311,     5,     5,     5,
      16,   180,   427,   427,   426,     4,     4,   426,     5,     5,
     545,     5,   552,     5,   553,   552,   553,   183,   387,   417,
     549,     5,   548,     5,   552,   553,     5,    13,    14,    66,
     217,   218,   303,   314,   315,   319,   352,     4,     4,     5,
       5,   428,   426,     4,     5,     5,     5,     5,     5,    13,
       5,     5,   423,    90,   170,   258,   259,   273,   320,   432,
       6,     7,   406,   411,   274,   274,   274,   116,    43,    72,
     108,   116,   122,   144,   168,   186,   224,   269,   285,   298,
     330,   345,   347,   348,   388,   565,   274,     5,    27,   122,
     188,   274,   326,    28,   155,   343,   116,    22,    54,    57,
      90,   121,   124,   262,   297,     4,    22,    54,    57,    60,
      90,   121,   124,   262,   297,   328,    43,   274,   274,   116,
       5,   242,    27,   122,   260,    38,   148,   339,   406,   156,
     301,   309,   260,   280,   416,   585,    43,   145,   260,   326,
     280,   242,     5,     5,   285,    27,   122,   260,     4,     5,
       5,   242,    38,   148,   339,   406,   585,   242,    60,   408,
       4,     4,   406,     5,   352,    22,    27,    53,    54,    56,
      57,    68,    82,    83,    90,    93,   111,   120,   121,   124,
     156,   197,   262,   268,   286,   297,   329,   330,   354,   402,
     567,     4,   406,   406,   406,   406,   406,   572,   416,     5,
       4,     5,   406,   406,   416,   406,   408,   406,   406,   572,
       5,     5,   406,   406,   408,     5,    16,     5,     5,   406,
     406,   415,   406,   406,     4,   406,   406,   122,   406,   406,
     122,     4,    45,    46,   195,   196,   227,   434,   434,    66,
     133,   314,   637,    66,   133,   314,   634,    66,   133,   314,
     631,   434,     5,    66,   133,   314,   628,    66,   133,   314,
     639,    66,   133,   314,   638,    66,   133,   314,   636,    66,
     133,   314,   635,     5,     5,    66,   133,   314,   630,     4,
       5,     5,     4,    66,   133,   314,   633,    66,   133,   314,
     632,     5,     5,     4,     5,     5,     4,   434,   434,   434,
     406,   406,   406,   406,   406,     4,   416,   406,   423,   417,
       5,     5,    11,   406,   416,   418,   406,    11,   406,   406,
     406,    64,   406,     4,   406,   406,     4,   406,   406,     5,
     406,     5,   406,   457,     5,     5,    50,   312,   465,     5,
     408,   408,   416,   423,     4,   406,     4,     4,     4,   423,
     416,   406,   406,   406,   406,   423,   416,   424,   415,   406,
       4,   424,   406,     4,   418,     5,    24,    25,   106,   425,
       4,   416,   406,   406,     4,   406,     5,    90,   170,   258,
     259,   273,   320,   416,   418,   274,   274,   274,    21,   274,
     416,   274,    27,   122,   188,   274,   326,    28,   155,   343,
      21,   274,   274,   274,    21,   274,    27,   122,   192,   260,
     192,   156,   301,   309,   260,   192,   260,   335,   585,   145,
     192,   260,   326,     4,   285,    27,   122,   192,   260,   585,
     238,    16,   399,   406,   406,   406,   406,   406,   406,   225,
     406,   406,    20,   270,   529,     4,     4,   406,   428,   428,
     428,     4,   428,   428,   428,    13,    14,    66,   217,   218,
     303,   314,   315,   352,   428,     5,   427,   428,   428,   428,
     428,   428,     4,   428,   428,     4,   427,    13,    14,    66,
     217,   218,   303,   314,   315,   352,     5,    13,    14,    66,
     217,   218,   303,   314,   315,   319,   352,    13,    14,    66,
     217,   218,   303,   314,   315,   352,     5,   547,     5,   550,
       5,     5,    13,    14,    66,   217,   218,   303,   314,   315,
     319,   352,     5,    13,    14,    66,   217,   218,   303,   314,
     315,   319,   352,   311,     5,     5,     5,   427,   427,   426,
       4,     4,   426,     5,     4,     4,   428,   428,     4,   428,
     428,     5,   428,    13,     5,   428,     5,     5,   408,   416,
     418,     5,   406,   406,     5,   406,     5,   411,   116,   224,
     285,   116,   224,   285,     5,   406,   408,     4,    27,    40,
      53,    67,    68,   232,   243,   244,   245,   246,   338,   429,
       5,   406,   416,   408,   408,     5,     5,   411,   274,   274,
      21,   274,    21,   274,   274,    21,   274,   356,   356,     4,
       4,     4,     4,   565,     4,     4,     4,   356,   356,     4,
       5,     4,   406,     5,   406,     5,   411,   408,   429,   416,
     416,   406,     5,    27,    53,    56,    68,    93,   111,   156,
     402,   430,     4,   416,   406,   423,   408,     5,   416,   416,
     406,   408,   408,   429,   416,   416,   406,   408,     5,   406,
       5,   406,   260,   260,   406,   406,   260,   406,   260,   406,
     406,     4,   568,   406,   260,   260,   406,   406,   406,   260,
     406,    61,   406,   406,   406,    61,   406,     5,   352,   406,
     569,   406,   406,   260,   406,   406,   406,   406,   416,   423,
       5,     4,     4,   406,   406,   423,   406,   406,   406,   416,
     572,   406,   406,     5,     4,   406,   406,   406,   406,     5,
       5,     4,     5,     5,     4,     5,     5,     4,   434,     5,
       5,     4,     5,     5,     4,     5,     5,     4,     5,     5,
       4,     5,     5,     4,     4,     4,     5,     5,     4,     4,
       5,     5,     4,     5,     5,     4,   406,   406,   406,   406,
     423,   406,   416,   418,   406,   423,   406,   406,   406,   406,
     406,     5,   406,   406,   406,     4,   406,   406,     5,   406,
       5,   406,   457,     4,     4,     4,   416,     4,   423,     4,
     406,   423,   154,   202,   421,   406,   421,   424,   423,   416,
     406,   406,     4,   406,   416,   416,   406,   409,     5,     5,
       5,     5,     5,   102,   416,   423,   416,   416,   416,   416,
     418,   416,   423,   416,   416,   416,   418,   416,   416,   416,
     416,   418,   416,   416,   416,   406,   416,   416,   416,   416,
     416,   416,   416,   416,   102,   406,   406,     4,   406,     5,
     406,   428,     5,     5,     5,   426,     4,     4,     5,     5,
     428,   427,     4,   428,     5,     5,     5,   427,   427,   426,
       4,     4,     5,   311,     5,     5,     5,   427,   427,   426,
       4,     4,   426,     5,     5,     5,     5,   427,   427,   426,
       4,     4,     5,    13,    14,    66,   217,   218,   303,   314,
     315,   352,    13,    14,    66,   217,   218,   303,   314,   315,
     352,    13,    14,    66,   217,   218,   303,   314,   315,   352,
     311,     5,     5,     5,   427,   427,   426,     4,     4,   426,
       5,   311,     5,     5,     5,   427,   427,   426,     4,     4,
     426,     5,   427,     4,     4,   427,     4,     4,   428,     5,
     428,     5,     5,   423,   416,   406,   406,   416,   406,     5,
     411,     5,   416,   408,   429,     5,   416,   423,     5,   411,
     406,   406,   406,   406,   406,   406,   406,   406,   406,     4,
       4,     5,     4,     4,   406,   416,   406,     5,   411,   408,
     429,   423,   423,   423,   406,   415,   423,   423,   406,   423,
     423,   406,   406,   406,   406,   406,   406,   406,   406,   406,
     406,   578,   586,   406,   406,   406,   406,   406,   406,   406,
     406,   352,   406,   406,   406,   352,   406,   406,   416,     5,
     406,   406,   406,   406,     4,     4,   423,   424,     5,     5,
     415,   406,     4,   423,   416,     4,   434,   434,   434,   434,
     434,   434,   434,   434,   434,   411,   406,   406,   406,   423,
     406,   415,   406,   406,    11,     5,     5,   406,   406,   406,
     406,     5,   406,     4,   406,     4,     4,     4,   423,     4,
       4,   416,   406,   406,   424,   425,   406,     5,   406,   416,
     418,     5,     5,     5,     5,     5,   416,   423,   425,   425,
     425,   423,   425,   424,   425,   425,   423,   425,   425,   425,
     423,   425,   425,   423,   416,   423,   425,   423,   425,   425,
     423,   425,   423,   416,     4,   416,   418,     5,   406,     4,
     428,   428,   427,     4,   427,   427,     4,     4,   427,     4,
     427,     5,     5,     5,   427,   427,   426,     4,     4,     5,
       5,     5,     5,   427,   427,   426,     4,     4,     5,     5,
       5,     5,   427,   427,   426,     4,     4,     5,   427,   428,
     428,   428,   428,   428,     4,   428,   428,     4,   427,   427,
     428,   428,   428,   428,   428,     4,   428,   428,     4,   427,
     427,     4,     4,     4,   428,   428,   417,   425,     4,   416,
     425,   406,   416,     4,   425,   425,   416,     4,   406,   406,
     406,   406,   406,   406,   406,   406,   406,   406,   406,   416,
     425,   406,   416,     4,   415,   415,   424,   416,   415,   415,
     416,   416,   415,   415,   406,   406,   406,   406,   406,   406,
     411,   406,   406,   406,    60,    72,   101,   144,   328,   330,
     388,   583,   584,   585,   597,   598,   411,   406,   406,   406,
     406,   411,   406,   406,     5,   406,   406,   406,     5,   406,
     406,   423,   406,   352,   410,   411,   406,   406,   424,   408,
     416,   416,   424,   423,     4,   406,   415,   406,    64,   406,
       5,     5,     4,     4,   406,   406,     4,   406,     4,     4,
       4,   421,   425,     5,   423,     4,     5,     4,     5,   416,
       5,   423,   424,   425,   424,   424,   424,   424,   423,     5,
     423,     4,   406,   428,   427,   427,     4,   427,   428,   428,
     428,   428,   428,     4,   428,   428,   427,   428,   428,   428,
     428,   428,     4,   428,   428,   427,   428,   428,   428,   428,
     428,     4,   428,   428,   427,   428,   427,     4,   428,   428,
     427,     4,   428,   427,   423,   416,   425,     4,   423,   406,
     423,   406,   406,   406,   425,     4,   423,   406,   415,     5,
     352,   425,   406,   415,   425,   425,   416,   406,     4,   431,
     431,   406,   406,   431,   411,   431,   586,   416,   403,   403,
     403,   403,   403,   403,   403,   584,   403,   411,   431,   431,
     406,   406,   411,     4,     5,   406,   586,   406,   406,   406,
     586,   406,   415,   406,     5,   586,   406,   431,   408,   587,
     588,   423,   423,   408,   424,     4,     5,   406,     5,     4,
       4,     4,     4,     4,     4,     4,     4,   406,     4,    34,
     211,   324,   473,   416,     5,    34,   211,   324,   433,   416,
       4,   473,   406,   427,   427,   428,   427,   428,   427,   428,
     428,   427,   428,   427,   406,   425,   416,   416,   406,   416,
     406,   416,   416,   406,     5,   416,   425,     4,   586,   586,
     410,   406,   586,     4,   586,   423,   565,     5,     4,     5,
       5,     5,     4,   408,     4,   586,   586,   410,   406,     4,
       5,   586,   586,   586,   406,   416,   586,   586,   586,   587,
     594,   595,   585,   592,   593,   408,     4,     5,     5,     4,
       4,     4,   214,   350,   396,   406,   463,   473,     4,   416,
     473,     4,   428,   428,   428,   428,   428,   417,   425,   425,
     406,   425,     4,   425,   425,   406,   425,   406,   586,   586,
       4,   406,   586,     5,     4,   406,   586,     4,   406,   586,
     586,   423,   594,   596,   597,   403,   593,     5,     5,   406,
     464,   406,   464,   423,   425,     4,   416,   418,     4,   411,
     410,   406,     5,   406,   410,   406,   416,   597,   408,     5,
       5,   406,   406,   406,   406,   433,     5,   416,   418,   423,
     416,   418,   586,   406,     4,   586,   406,   425,     5,     5,
     406,     5,   406,   423,   423,     4,   586,     4,     5,     5,
       5,   410,   410,   586,   586,   586
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (fr, ll, YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (&yylval, YYLEX_PARAM)
#else
# define YYLEX yylex (&yylval, ll)
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value, fr, ll); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep, Base* fr, frFlexLexer* ll)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep, fr, ll)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
    Base* fr;
    frFlexLexer* ll;
#endif
{
  if (!yyvaluep)
    return;
  YYUSE (fr);
  YYUSE (ll);
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep, Base* fr, frFlexLexer* ll)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep, fr, ll)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
    Base* fr;
    frFlexLexer* ll;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep, fr, ll);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *bottom, yytype_int16 *top)
#else
static void
yy_stack_print (bottom, top)
    yytype_int16 *bottom;
    yytype_int16 *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule, Base* fr, frFlexLexer* ll)
#else
static void
yy_reduce_print (yyvsp, yyrule, fr, ll)
    YYSTYPE *yyvsp;
    int yyrule;
    Base* fr;
    frFlexLexer* ll;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      fprintf (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       , fr, ll);
      fprintf (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule, fr, ll); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep, Base* fr, frFlexLexer* ll)
#else
static void
yydestruct (yymsg, yytype, yyvaluep, fr, ll)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
    Base* fr;
    frFlexLexer* ll;
#endif
{
  YYUSE (yyvaluep);
  YYUSE (fr);
  YYUSE (ll);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (Base* fr, frFlexLexer* ll);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */






/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (Base* fr, frFlexLexer* ll)
#else
int
yyparse (fr, ll)
    Base* fr;
    frFlexLexer* ll;
#endif
#endif
{
  /* The look-ahead symbol.  */
int yychar;

/* The semantic value of the look-ahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;

  int yystate;
  int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Look-ahead token as an internal (translated) token number.  */
  int yytoken = 0;
#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  yytype_int16 yyssa[YYINITDEPTH];
  yytype_int16 *yyss = yyssa;
  yytype_int16 *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  YYSTYPE *yyvsp;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     look-ahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to look-ahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a look-ahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid look-ahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the look-ahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 4:
#line 514 "frame/parser.Y"
    {fr->bgColorCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 5:
#line 515 "frame/parser.Y"
    {fr->useBgColorCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 7:
#line 517 "frame/parser.Y"
    {fr->centerCmd();;}
    break;

  case 8:
#line 518 "frame/parser.Y"
    {fr->clearCmd();;}
    break;

  case 10:
#line 520 "frame/parser.Y"
    {fr->colorbarTagCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 17:
#line 527 "frame/parser.Y"
    {fr->DATASECCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 23:
#line 533 "frame/parser.Y"
    {fr->hideCmd();;}
    break;

  case 24:
#line 534 "frame/parser.Y"
    {fr->highliteCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 25:
#line 535 "frame/parser.Y"
    {fr->highliteColorCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 29:
#line 539 "frame/parser.Y"
    {fr->irafAlignCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 38:
#line 548 "frame/parser.Y"
    {fr->nanColorCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 42:
#line 552 "frame/parser.Y"
    {fr->queryCursorCmd();;}
    break;

  case 45:
#line 555 "frame/parser.Y"
    {fr->resetCmd();;}
    break;

  case 51:
#line 561 "frame/parser.Y"
    {fr->showCmd();;}
    break;

  case 53:
#line 563 "frame/parser.Y"
    {fr->threadsCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 55:
#line 565 "frame/parser.Y"
    {fr->unloadFitsCmd();;}
    break;

  case 57:
#line 567 "frame/parser.Y"
    {fr->msg("Frame 1.0");;}
    break;

  case 62:
#line 574 "frame/parser.Y"
    {(yyval.real)=(yyvsp[(1) - (1)].real);;}
    break;

  case 63:
#line 575 "frame/parser.Y"
    {(yyval.real)=(yyvsp[(1) - (1)].integer);;}
    break;

  case 64:
#line 578 "frame/parser.Y"
    {yydebug=(yyvsp[(1) - (1)].integer);;}
    break;

  case 65:
#line 579 "frame/parser.Y"
    {DebugMosaic=(yyvsp[(2) - (2)].integer);;}
    break;

  case 66:
#line 580 "frame/parser.Y"
    {yydebug=(yyvsp[(2) - (2)].integer);;}
    break;

  case 67:
#line 581 "frame/parser.Y"
    {DebugPerf=(yyvsp[(2) - (2)].integer);;}
    break;

  case 68:
#line 582 "frame/parser.Y"
    {DebugWCS=(yyvsp[(2) - (2)].integer);;}
    break;

  case 69:
#line 583 "frame/parser.Y"
    {DebugBin=(yyvsp[(2) - (2)].integer);;}
    break;

  case 70:
#line 584 "frame/parser.Y"
    {DebugBlock=(yyvsp[(2) - (2)].integer);;}
    break;

  case 71:
#line 585 "frame/parser.Y"
    {DebugCompress=(yyvsp[(2) - (2)].integer);;}
    break;

  case 72:
#line 586 "frame/parser.Y"
    {DebugCrop=(yyvsp[(2) - (2)].integer);;}
    break;

  case 73:
#line 587 "frame/parser.Y"
    {DebugGZ=(yyvsp[(2) - (2)].integer);;}
    break;

  case 74:
#line 588 "frame/parser.Y"
    {DebugRGB=(yyvsp[(2) - (2)].integer);;}
    break;

  case 75:
#line 591 "frame/parser.Y"
    {(yyval.integer)=((yyvsp[(1) - (1)].integer) ? 1 : 0);;}
    break;

  case 76:
#line 593 "frame/parser.Y"
    {(yyval.integer)=1;;}
    break;

  case 77:
#line 594 "frame/parser.Y"
    {(yyval.integer)=1;;}
    break;

  case 78:
#line 595 "frame/parser.Y"
    {(yyval.integer)=1;;}
    break;

  case 79:
#line 596 "frame/parser.Y"
    {(yyval.integer)=1;;}
    break;

  case 80:
#line 598 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 81:
#line 599 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 82:
#line 600 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 83:
#line 601 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 84:
#line 604 "frame/parser.Y"
    {(yyval.integer) = Base::ROOTBASE;;}
    break;

  case 85:
#line 605 "frame/parser.Y"
    {(yyval.integer) = Base::ROOTBASE;;}
    break;

  case 86:
#line 606 "frame/parser.Y"
    {(yyval.integer) = Base::FULLBASE;;}
    break;

  case 87:
#line 607 "frame/parser.Y"
    {(yyval.integer) = Base::ROOT;;}
    break;

  case 88:
#line 608 "frame/parser.Y"
    {(yyval.integer) = Base::FULL;;}
    break;

  case 89:
#line 611 "frame/parser.Y"
    {(yyval.real) = 0;;}
    break;

  case 90:
#line 612 "frame/parser.Y"
    {(yyval.real) = (yyvsp[(1) - (1)].real);;}
    break;

  case 91:
#line 615 "frame/parser.Y"
    {(yyval.real) = zeroTWOPI(degToRad((yyvsp[(1) - (1)].real)));;}
    break;

  case 92:
#line 616 "frame/parser.Y"
    {(yyval.real) = zeroTWOPI(degToRad((yyvsp[(1) - (1)].real)));;}
    break;

  case 93:
#line 617 "frame/parser.Y"
    {(yyval.real)=(yyvsp[(1) - (1)].real);;}
    break;

  case 94:
#line 620 "frame/parser.Y"
    {(yyval.real) = parseSEXStr((yyvsp[(1) - (1)].str));;}
    break;

  case 95:
#line 623 "frame/parser.Y"
    {(yyval.real) = parseHMSStr((yyvsp[(1) - (1)].str));;}
    break;

  case 96:
#line 626 "frame/parser.Y"
    {(yyval.real) = parseDMSStr((yyvsp[(1) - (1)].str));;}
    break;

  case 97:
#line 630 "frame/parser.Y"
    {
	  Vector r;
	  if (currentSky == Coord::GALACTIC || currentSky == Coord::ECLIPTIC)
	    r = Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real));
	  else
	    r = Vector((yyvsp[(1) - (2)].real)*360./24.,(yyvsp[(2) - (2)].real));

	  (yyval.vector)[0] = r[0];
	  (yyval.vector)[1] = r[1];
	  (yyval.vector)[2] = r[2];
	;}
    break;

  case 98:
#line 642 "frame/parser.Y"
    {
	  Vector r = Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real));
	  (yyval.vector)[0] = r[0];
	  (yyval.vector)[1] = r[1];
	  (yyval.vector)[2] = r[2];
	;}
    break;

  case 99:
#line 649 "frame/parser.Y"
    {
	  Vector r = Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real));
	  (yyval.vector)[0] = r[0];
	  (yyval.vector)[1] = r[1];
	  (yyval.vector)[2] = r[2];
	;}
    break;

  case 100:
#line 656 "frame/parser.Y"
    {
	  (yyval.vector)[0] = (yyvsp[(1) - (2)].real);
	  (yyval.vector)[1] = (yyvsp[(2) - (2)].real);
	  (yyval.vector)[2] = 1;
	;}
    break;

  case 101:
#line 663 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::IMAGE;;}
    break;

  case 102:
#line 664 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::PHYSICAL;;}
    break;

  case 103:
#line 665 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::DETECTOR;;}
    break;

  case 104:
#line 666 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::AMPLIFIER;;}
    break;

  case 105:
#line 667 "frame/parser.Y"
    {(yyval.integer) = (Coord::CoordSystem)(yyvsp[(1) - (1)].integer);;}
    break;

  case 106:
#line 670 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCS;;}
    break;

  case 107:
#line 671 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSA;;}
    break;

  case 108:
#line 672 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSB;;}
    break;

  case 109:
#line 673 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSC;;}
    break;

  case 110:
#line 674 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSD;;}
    break;

  case 111:
#line 675 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSE;;}
    break;

  case 112:
#line 676 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSF;;}
    break;

  case 113:
#line 677 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSG;;}
    break;

  case 114:
#line 678 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSH;;}
    break;

  case 115:
#line 679 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSI;;}
    break;

  case 116:
#line 680 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSJ;;}
    break;

  case 117:
#line 681 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSK;;}
    break;

  case 118:
#line 682 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSL;;}
    break;

  case 119:
#line 683 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSM;;}
    break;

  case 120:
#line 684 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSN;;}
    break;

  case 121:
#line 685 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSO;;}
    break;

  case 122:
#line 686 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSP;;}
    break;

  case 123:
#line 687 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSQ;;}
    break;

  case 124:
#line 688 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSR;;}
    break;

  case 125:
#line 689 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSS;;}
    break;

  case 126:
#line 690 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCST;;}
    break;

  case 127:
#line 691 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSU;;}
    break;

  case 128:
#line 692 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSV;;}
    break;

  case 129:
#line 693 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSW;;}
    break;

  case 130:
#line 694 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSX;;}
    break;

  case 131:
#line 695 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSY;;}
    break;

  case 132:
#line 696 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSZ;;}
    break;

  case 133:
#line 697 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCS0;;}
    break;

  case 134:
#line 700 "frame/parser.Y"
    {(yyval.integer) = Coord::CANVAS;;}
    break;

  case 135:
#line 701 "frame/parser.Y"
    {(yyval.integer) = Coord::PANNER;;}
    break;

  case 136:
#line 704 "frame/parser.Y"
    {(yyval.integer) = FitsMask::NONZERO;;}
    break;

  case 137:
#line 705 "frame/parser.Y"
    {(yyval.integer) = FitsMask::ZERO;;}
    break;

  case 138:
#line 706 "frame/parser.Y"
    {(yyval.integer) = FitsMask::NONZERO;;}
    break;

  case 139:
#line 707 "frame/parser.Y"
    {(yyval.integer) = FitsMask::NaN;;}
    break;

  case 140:
#line 708 "frame/parser.Y"
    {(yyval.integer) = FitsMask::NONNaN;;}
    break;

  case 141:
#line 709 "frame/parser.Y"
    {(yyval.integer) = FitsMask::RANGE;;}
    break;

  case 142:
#line 712 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SOURCE;;}
    break;

  case 143:
#line 713 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SOURCE;;}
    break;

  case 144:
#line 714 "frame/parser.Y"
    {(yyval.integer) = FitsMask::MULTIPLY;;}
    break;

  case 145:
#line 715 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SCREEN;;}
    break;

  case 146:
#line 716 "frame/parser.Y"
    {(yyval.integer) = FitsMask::OVERLAY;;}
    break;

  case 147:
#line 717 "frame/parser.Y"
    {(yyval.integer) = FitsMask::DARKEN;;}
    break;

  case 148:
#line 718 "frame/parser.Y"
    {(yyval.integer) = FitsMask::LIGHTEN;;}
    break;

  case 149:
#line 719 "frame/parser.Y"
    {(yyval.integer) = FitsMask::COLOR_DODGE;;}
    break;

  case 150:
#line 720 "frame/parser.Y"
    {(yyval.integer) = FitsMask::COLOR_BURN;;}
    break;

  case 151:
#line 721 "frame/parser.Y"
    {(yyval.integer) = FitsMask::HARD_LIGHT;;}
    break;

  case 152:
#line 722 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SOFT_LIGHT;;}
    break;

  case 153:
#line 723 "frame/parser.Y"
    {(yyval.integer) = FitsMask::DIFFERENCE;;}
    break;

  case 154:
#line 724 "frame/parser.Y"
    {(yyval.integer) = FitsMask::EXCLUSION;;}
    break;

  case 155:
#line 725 "frame/parser.Y"
    {(yyval.integer) = FitsMask::HUE;;}
    break;

  case 156:
#line 726 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SATURATION;;}
    break;

  case 157:
#line 727 "frame/parser.Y"
    {(yyval.integer) = FitsMask::COLOR;;}
    break;

  case 158:
#line 728 "frame/parser.Y"
    {(yyval.integer) = FitsMask::LUMINOSITY;;}
    break;

  case 159:
#line 731 "frame/parser.Y"
    {(yyval.integer) = FrScale::LINEARSCALE;;}
    break;

  case 160:
#line 732 "frame/parser.Y"
    {(yyval.integer) = FrScale::LOGSCALE;;}
    break;

  case 161:
#line 733 "frame/parser.Y"
    {(yyval.integer) = FrScale::POWSCALE;;}
    break;

  case 162:
#line 734 "frame/parser.Y"
    {(yyval.integer) = FrScale::SQRTSCALE;;}
    break;

  case 163:
#line 735 "frame/parser.Y"
    {(yyval.integer) = FrScale::SQUAREDSCALE;;}
    break;

  case 164:
#line 736 "frame/parser.Y"
    {(yyval.integer) = FrScale::ASINHSCALE;;}
    break;

  case 165:
#line 737 "frame/parser.Y"
    {(yyval.integer) = FrScale::SINHSCALE;;}
    break;

  case 166:
#line 738 "frame/parser.Y"
    {(yyval.integer) = FrScale::HISTEQUSCALE;;}
    break;

  case 167:
#line 739 "frame/parser.Y"
    {(yyval.integer) = FrScale::GHSSCALE;;}
    break;

  case 168:
#line 742 "frame/parser.Y"
    {(yyval.integer)=FrScale::SCAN;;}
    break;

  case 169:
#line 743 "frame/parser.Y"
    {(yyval.integer)=FrScale::SCAN;;}
    break;

  case 170:
#line 744 "frame/parser.Y"
    {(yyval.integer)=FrScale::SAMPLE;;}
    break;

  case 171:
#line 745 "frame/parser.Y"
    {(yyval.integer)=FrScale::DATAMIN;;}
    break;

  case 172:
#line 746 "frame/parser.Y"
    {(yyval.integer)=FrScale::IRAFMIN;;}
    break;

  case 173:
#line 749 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::ICRS;;}
    break;

  case 174:
#line 750 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::FK4;;}
    break;

  case 175:
#line 751 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::FK4;;}
    break;

  case 176:
#line 752 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::FK5;;}
    break;

  case 177:
#line 753 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::FK5;;}
    break;

  case 178:
#line 754 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::ICRS;;}
    break;

  case 179:
#line 755 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::GALACTIC;;}
    break;

  case 180:
#line 756 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::ECLIPTIC;;}
    break;

  case 181:
#line 759 "frame/parser.Y"
    {(yyval.integer)=Coord::DEGREES;;}
    break;

  case 182:
#line 760 "frame/parser.Y"
    {(yyval.integer)=Coord::DEGREES;;}
    break;

  case 183:
#line 761 "frame/parser.Y"
    {(yyval.integer)=Coord::SEXAGESIMAL;;}
    break;

  case 184:
#line 764 "frame/parser.Y"
    {(yyval.integer)=Coord::DEGREE;;}
    break;

  case 185:
#line 765 "frame/parser.Y"
    {(yyval.integer)=Coord::DEGREE;;}
    break;

  case 186:
#line 766 "frame/parser.Y"
    {(yyval.integer)=Coord::ARCMIN;;}
    break;

  case 187:
#line 767 "frame/parser.Y"
    {(yyval.integer)=Coord::ARCSEC;;}
    break;

  case 188:
#line 770 "frame/parser.Y"
    {(yyval.integer) = Base::SHMID;;}
    break;

  case 189:
#line 771 "frame/parser.Y"
    {(yyval.integer) = Base::SHMID;;}
    break;

  case 190:
#line 772 "frame/parser.Y"
    {(yyval.integer) = Base::KEY;;}
    break;

  case 191:
#line 775 "frame/parser.Y"
    {;}
    break;

  case 192:
#line 776 "frame/parser.Y"
    {;}
    break;

  case 193:
#line 777 "frame/parser.Y"
    {;}
    break;

  case 194:
#line 780 "frame/parser.Y"
    {(yyval.integer) = Base::IMG;;}
    break;

  case 195:
#line 781 "frame/parser.Y"
    {(yyval.integer) = Base::IMG;;}
    break;

  case 196:
#line 782 "frame/parser.Y"
    {(yyval.integer) = Base::MASK;;}
    break;

  case 197:
#line 786 "frame/parser.Y"
    {(yyval.integer) = (yyvsp[(1) - (1)].integer) ? Marker::ARROW : Marker::NOEND;;}
    break;

  case 198:
#line 787 "frame/parser.Y"
    {(yyval.integer) = Marker::NOEND;;}
    break;

  case 199:
#line 788 "frame/parser.Y"
    {(yyval.integer) = Marker::ARROW;;}
    break;

  case 200:
#line 789 "frame/parser.Y"
    {(yyval.integer) = Marker::OPENARROW;;}
    break;

  case 201:
#line 790 "frame/parser.Y"
    {(yyval.integer) = Marker::CHEVRON;;}
    break;

  case 202:
#line 791 "frame/parser.Y"
    {(yyval.integer) = Marker::CIRCLE;;}
    break;

  case 203:
#line 792 "frame/parser.Y"
    {(yyval.integer) = Marker::OPENCIRCLE;;}
    break;

  case 204:
#line 793 "frame/parser.Y"
    {(yyval.integer) = Marker::BOX;;}
    break;

  case 205:
#line 794 "frame/parser.Y"
    {(yyval.integer) = Marker::OPENBOX;;}
    break;

  case 206:
#line 795 "frame/parser.Y"
    {(yyval.integer) = Marker::TRIANGLE;;}
    break;

  case 207:
#line 796 "frame/parser.Y"
    {(yyval.integer) = Marker::OPENTRIANGLE;;}
    break;

  case 208:
#line 797 "frame/parser.Y"
    {(yyval.integer) = Marker::BAR;;}
    break;

  case 209:
#line 800 "frame/parser.Y"
    {(yyval.integer) = Point::CIRCLE;;}
    break;

  case 210:
#line 801 "frame/parser.Y"
    {(yyval.integer) = Point::CIRCLE;;}
    break;

  case 211:
#line 802 "frame/parser.Y"
    {(yyval.integer) = Point::BOX;;}
    break;

  case 212:
#line 803 "frame/parser.Y"
    {(yyval.integer) = Point::DIAMOND;;}
    break;

  case 213:
#line 804 "frame/parser.Y"
    {(yyval.integer) = Point::CROSS;;}
    break;

  case 214:
#line 805 "frame/parser.Y"
    {(yyval.integer) = Point::EX;;}
    break;

  case 215:
#line 806 "frame/parser.Y"
    {(yyval.integer) = Point::ARROW;;}
    break;

  case 216:
#line 807 "frame/parser.Y"
    {(yyval.integer) = Point::BOXCIRCLE;;}
    break;

  case 217:
#line 808 "frame/parser.Y"
    {(yyval.integer) = Point::GLYPH;;}
    break;

  case 218:
#line 811 "frame/parser.Y"
    {(yyval.integer) = POINTSIZE;;}
    break;

  case 219:
#line 812 "frame/parser.Y"
    {(yyval.integer) = (yyvsp[(1) - (1)].integer);;}
    break;

  case 220:
#line 815 "frame/parser.Y"
    {(yyval.integer) = Marker::PANDA;;}
    break;

  case 221:
#line 816 "frame/parser.Y"
    {(yyval.integer) = Marker::HISTOGRAM;;}
    break;

  case 222:
#line 817 "frame/parser.Y"
    {(yyval.integer) = Marker::PLOT2D;;}
    break;

  case 223:
#line 818 "frame/parser.Y"
    {(yyval.integer) = Marker::PLOT3D;;}
    break;

  case 224:
#line 819 "frame/parser.Y"
    {(yyval.integer) = Marker::RADIAL;;}
    break;

  case 225:
#line 820 "frame/parser.Y"
    {(yyval.integer) = Marker::STATS;;}
    break;

  case 226:
#line 823 "frame/parser.Y"
    {(yyval.integer) = Marker::AVERAGE;;}
    break;

  case 227:
#line 824 "frame/parser.Y"
    {(yyval.integer) = Marker::AVERAGE;;}
    break;

  case 228:
#line 825 "frame/parser.Y"
    {(yyval.integer) = Marker::SUM;;}
    break;

  case 229:
#line 826 "frame/parser.Y"
    {(yyval.integer) = Marker::MEDIAN;;}
    break;

  case 230:
#line 829 "frame/parser.Y"
    {(yyval.integer) = FitsFile::NATIVE;;}
    break;

  case 231:
#line 830 "frame/parser.Y"
    {(yyval.integer) = FitsFile::NATIVE;;}
    break;

  case 232:
#line 831 "frame/parser.Y"
    {(yyval.integer) = FitsFile::BIG;;}
    break;

  case 233:
#line 832 "frame/parser.Y"
    {(yyval.integer) = FitsFile::BIG;;}
    break;

  case 234:
#line 833 "frame/parser.Y"
    {(yyval.integer) = FitsFile::LITTLE;;}
    break;

  case 235:
#line 834 "frame/parser.Y"
    {(yyval.integer) = FitsFile::LITTLE;;}
    break;

  case 240:
#line 841 "frame/parser.Y"
    {fr->set3dRenderMethodCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 241:
#line 842 "frame/parser.Y"
    {fr->set3dRenderBackgroundCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 243:
#line 844 "frame/parser.Y"
    {fr->set3dScaleCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 244:
#line 845 "frame/parser.Y"
    {fr->set3dSyncCmd((yyvsp[(2) - (2)].integer));}
    break;

  case 245:
#line 847 "frame/parser.Y"
    {/* needed for compatibility with old version of backup */;}
    break;

  case 246:
#line 850 "frame/parser.Y"
    {fr->set3dShadeCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 247:
#line 851 "frame/parser.Y"
    {fr->set3dShadeAmbientCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 248:
#line 852 "frame/parser.Y"
    {fr->set3dShadeStrengthCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 250:
#line 856 "frame/parser.Y"
    {fr->set3dShadeNormalCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 251:
#line 857 "frame/parser.Y"
    {fr->set3dShadeNormalStrengthCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 252:
#line 860 "frame/parser.Y"
    {fr->set3dBorderCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 253:
#line 861 "frame/parser.Y"
    {fr->set3dBorderColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 254:
#line 864 "frame/parser.Y"
    {fr->set3dCompassCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 255:
#line 865 "frame/parser.Y"
    {fr->set3dCompassColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 256:
#line 868 "frame/parser.Y"
    {fr->set3dHighliteCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 257:
#line 869 "frame/parser.Y"
    {fr->set3dHighliteColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 258:
#line 872 "frame/parser.Y"
    {fr->set3dViewCmd((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real));;}
    break;

  case 259:
#line 874 "frame/parser.Y"
    {fr->set3dViewPointCmd(Vector3d((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 261:
#line 878 "frame/parser.Y"
    {fr->binColsCmd((yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].str),(yyvsp[(4) - (4)].str));;}
    break;

  case 262:
#line 879 "frame/parser.Y"
    {fr->binDepthCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 265:
#line 882 "frame/parser.Y"
    {fr->binBufferSizeCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 267:
#line 884 "frame/parser.Y"
    {fr->binFilterCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 268:
#line 887 "frame/parser.Y"
    {fr->binAboutCmd();;}
    break;

  case 269:
#line 888 "frame/parser.Y"
    {fr->binAboutCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 270:
#line 891 "frame/parser.Y"
    {fr->binFactorCmd(Vector((yyvsp[(1) - (1)].real),(yyvsp[(1) - (1)].real)));;}
    break;

  case 271:
#line 892 "frame/parser.Y"
    {fr->binFactorCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 272:
#line 894 "frame/parser.Y"
    {fr->binFactorAboutCmd(Vector((yyvsp[(1) - (4)].real),(yyvsp[(1) - (4)].real)), Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 273:
#line 896 "frame/parser.Y"
    {fr->binFactorAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)), Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 274:
#line 897 "frame/parser.Y"
    {fr->binFactorToCmd(Vector((yyvsp[(2) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 275:
#line 898 "frame/parser.Y"
    {fr->binFactorToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 276:
#line 900 "frame/parser.Y"
    {fr->binFactorToAboutCmd(Vector((yyvsp[(2) - (5)].real),(yyvsp[(2) - (5)].real)), Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 277:
#line 902 "frame/parser.Y"
    {fr->binFactorToAboutCmd(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)), Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 278:
#line 905 "frame/parser.Y"
    {fr->binFunctionCmd(FitsHist::AVERAGE);;}
    break;

  case 279:
#line 906 "frame/parser.Y"
    {fr->binFunctionCmd(FitsHist::SUM);;}
    break;

  case 280:
#line 909 "frame/parser.Y"
    {fr->binToFitCmd();;}
    break;

  case 281:
#line 911 "frame/parser.Y"
    {fr->binCmd(Vector((yyvsp[(1) - (7)].real),(yyvsp[(2) - (7)].real)), (yyvsp[(5) - (7)].str), (yyvsp[(6) - (7)].str), (yyvsp[(7) - (7)].str));;}
    break;

  case 282:
#line 914 "frame/parser.Y"
    {fr->binCmd(Vector((yyvsp[(1) - (11)].real),(yyvsp[(2) - (11)].real)), (yyvsp[(3) - (11)].integer), Vector((yyvsp[(4) - (11)].real),(yyvsp[(5) - (11)].real)), (yyvsp[(8) - (11)].str), (yyvsp[(9) - (11)].str), (yyvsp[(10) - (11)].str), (yyvsp[(11) - (11)].str));;}
    break;

  case 283:
#line 916 "frame/parser.Y"
    {fr->binCmd(Vector((yyvsp[(1) - (8)].real),(yyvsp[(2) - (8)].real)), Vector((yyvsp[(4) - (8)].real),(yyvsp[(5) - (8)].real)), (yyvsp[(6) - (8)].str), (yyvsp[(7) - (8)].str), (yyvsp[(8) - (8)].str));;}
    break;

  case 284:
#line 919 "frame/parser.Y"
    {fr->binCmd(Vector((yyvsp[(1) - (12)].real),(yyvsp[(2) - (12)].real)), (yyvsp[(3) - (12)].integer), Vector((yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real)), Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    (yyvsp[(9) - (12)].str), (yyvsp[(10) - (12)].str), (yyvsp[(11) - (12)].str), (yyvsp[(12) - (12)].str));;}
    break;

  case 285:
#line 923 "frame/parser.Y"
    {fr->blockCmd(Vector((yyvsp[(1) - (1)].real),(yyvsp[(1) - (1)].real)));;}
    break;

  case 286:
#line 924 "frame/parser.Y"
    {fr->blockCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 288:
#line 926 "frame/parser.Y"
    {fr->blockNanZeroCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 289:
#line 929 "frame/parser.Y"
    {fr->blockToFitCmd();;}
    break;

  case 290:
#line 930 "frame/parser.Y"
    {fr->blockToCmd(Vector((yyvsp[(1) - (1)].real),(yyvsp[(1) - (1)].real)));;}
    break;

  case 291:
#line 931 "frame/parser.Y"
    {fr->blockToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 295:
#line 937 "frame/parser.Y"
    {fr->clipUserCmd((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real));;}
    break;

  case 296:
#line 938 "frame/parser.Y"
    {fr->clipUserCmd(NAN,NAN);;}
    break;

  case 298:
#line 941 "frame/parser.Y"
    {
	  // backward compatibility with backup
	;}
    break;

  case 299:
#line 946 "frame/parser.Y"
    {fr->clipScopeCmd(FrScale::GLOBAL);;}
    break;

  case 300:
#line 947 "frame/parser.Y"
    {fr->clipScopeCmd(FrScale::LOCAL);;}
    break;

  case 301:
#line 950 "frame/parser.Y"
    {fr->clipModeCmd((yyvsp[(1) - (1)].real));;}
    break;

  case 302:
#line 951 "frame/parser.Y"
    {fr->clipModeCmd(FrScale::MINMAX);;}
    break;

  case 303:
#line 952 "frame/parser.Y"
    {fr->clipModeCmd(FrScale::ZSCALE);;}
    break;

  case 304:
#line 953 "frame/parser.Y"
    {fr->clipModeCmd(FrScale::ZMAX);;}
    break;

  case 305:
#line 954 "frame/parser.Y"
    {fr->clipModeCmd(FrScale::USERCLIP);;}
    break;

  case 306:
#line 957 "frame/parser.Y"
    {fr->clipMinMaxCmd((FrScale::MinMaxMode)(yyvsp[(2) - (2)].integer),(yyvsp[(1) - (2)].integer));;}
    break;

  case 307:
#line 958 "frame/parser.Y"
    {fr->clipMinMaxModeCmd((FrScale::MinMaxMode)(yyvsp[(2) - (2)].integer));;}
    break;

  case 308:
#line 959 "frame/parser.Y"
    {fr->clipMinMaxSampleCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 309:
#line 960 "frame/parser.Y"
    {fr->clipMinMaxRescanCmd();;}
    break;

  case 310:
#line 963 "frame/parser.Y"
    {fr->clipZScaleCmd((yyvsp[(1) - (3)].real),(yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 311:
#line 965 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->clipZScaleContrastCmd((yyvsp[(2) - (2)].real));
        ;}
    break;

  case 312:
#line 970 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->clipZScaleSampleCmd((yyvsp[(2) - (2)].integer));
        ;}
    break;

  case 313:
#line 975 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->clipZScaleLineCmd((yyvsp[(2) - (2)].integer));
        ;}
    break;

  case 314:
#line 982 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(1) - (5)].integer), (yyvsp[(2) - (5)].real), (yyvsp[(3) - (5)].real), (yyvsp[(4) - (5)].integer), (yyvsp[(5) - (5)].integer));;}
    break;

  case 315:
#line 984 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real),(yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real),(yyvsp[(6) - (9)].real),(yyvsp[(7) - (9)].real),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 316:
#line 986 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real),(yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real),(yyvsp[(6) - (9)].real),(yyvsp[(7) - (9)].real),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 317:
#line 988 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real),(yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real),(yyvsp[(6) - (9)].real),(yyvsp[(7) - (9)].real),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 318:
#line 990 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (7)].integer),(yyvsp[(3) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(yyvsp[(6) - (7)].str),(yyvsp[(7) - (7)].integer));;}
    break;

  case 322:
#line 997 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(1) - (5)].integer), (yyvsp[(2) - (5)].real), (yyvsp[(3) - (5)].real), (yyvsp[(4) - (5)].integer), (yyvsp[(5) - (5)].integer));;}
    break;

  case 323:
#line 999 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real),(yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real),(yyvsp[(6) - (9)].real),(yyvsp[(7) - (9)].real),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 324:
#line 1001 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real),(yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real),(yyvsp[(6) - (9)].real),(yyvsp[(7) - (9)].real),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 325:
#line 1003 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real),(yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real),(yyvsp[(6) - (9)].real),(yyvsp[(7) - (9)].real),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 326:
#line 1005 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (7)].integer),(yyvsp[(3) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(yyvsp[(6) - (7)].str),(yyvsp[(7) - (7)].integer));;}
    break;

  case 327:
#line 1007 "frame/parser.Y"
    {fr->colorScaleCmd((FrScale::ColorScaleType)(yyvsp[(1) - (1)].integer));;}
    break;

  case 328:
#line 1008 "frame/parser.Y"
    {fr->colorScaleLogCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 329:
#line 1010 "frame/parser.Y"
    {fr->colorScaleGhsCmd((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real));;}
    break;

  case 330:
#line 1013 "frame/parser.Y"
    {(yyval.real)=(yyvsp[(1) - (1)].real);;}
    break;

  case 331:
#line 1014 "frame/parser.Y"
    {(yyval.real)=NAN;;}
    break;

  case 333:
#line 1018 "frame/parser.Y"
    {fr->contourDashListCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 340:
#line 1027 "frame/parser.Y"
    {fr->contourAuxNameCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 341:
#line 1028 "frame/parser.Y"
    {fr->contourAuxResetCmd((yyvsp[(2) - (2)].integer),-1);;}
    break;

  case 342:
#line 1029 "frame/parser.Y"
    {fr->contourAuxResetCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 343:
#line 1031 "frame/parser.Y"
    {fr->contourAuxStyleCmd((yyvsp[(2) - (8)].integer),(yyvsp[(3) - (8)].integer),(yyvsp[(4) - (8)].str),(yyvsp[(5) - (8)].integer),(yyvsp[(6) - (8)].integer),(yyvsp[(7) - (8)].integer),(yyvsp[(8) - (8)].integer));;}
    break;

  case 344:
#line 1033 "frame/parser.Y"
    {fr->contourAuxStyleCmd((yyvsp[(2) - (8)].integer),-1,(yyvsp[(4) - (8)].str),(yyvsp[(5) - (8)].integer),(yyvsp[(6) - (8)].integer),(yyvsp[(7) - (8)].integer),(yyvsp[(8) - (8)].integer));;}
    break;

  case 345:
#line 1037 "frame/parser.Y"
    {fr->contourCreateCmd((yyvsp[(1) - (13)].str),(yyvsp[(2) - (13)].integer),(yyvsp[(3) - (13)].integer),(FVContour::Method)(yyvsp[(4) - (13)].integer),(yyvsp[(5) - (13)].integer),(yyvsp[(6) - (13)].integer),(FrScale::ColorScaleType)(yyvsp[(7) - (13)].integer),(yyvsp[(8) - (13)].real),(FrScale::ClipMode)(yyvsp[(9) - (13)].integer),100,(FrScale::ClipScope)(yyvsp[(10) - (13)].integer),(yyvsp[(11) - (13)].real),(yyvsp[(12) - (13)].real),(yyvsp[(13) - (13)].str));;}
    break;

  case 346:
#line 1040 "frame/parser.Y"
    {fr->contourCreateCmd((yyvsp[(1) - (13)].str),(yyvsp[(2) - (13)].integer),(yyvsp[(3) - (13)].integer),(FVContour::Method)(yyvsp[(4) - (13)].integer),(yyvsp[(5) - (13)].integer),(yyvsp[(6) - (13)].integer),(FrScale::ColorScaleType)(yyvsp[(7) - (13)].integer),(yyvsp[(8) - (13)].real),FrScale::AUTOCUT,(yyvsp[(9) - (13)].real),(FrScale::ClipScope)(yyvsp[(10) - (13)].integer),(yyvsp[(11) - (13)].real),(yyvsp[(12) - (13)].real),(yyvsp[(13) - (13)].str));;}
    break;

  case 347:
#line 1043 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->contourCreateCmd((yyvsp[(1) - (12)].str),(yyvsp[(2) - (12)].integer),(yyvsp[(3) - (12)].integer),(FVContour::Method)(yyvsp[(4) - (12)].integer),(yyvsp[(5) - (12)].integer),(yyvsp[(6) - (12)].integer),(FrScale::ColorScaleType)(yyvsp[(7) - (12)].integer),(yyvsp[(8) - (12)].real),(FrScale::ClipMode)(yyvsp[(9) - (12)].integer),100,FrScale::LOCAL,(yyvsp[(10) - (12)].real),(yyvsp[(11) - (12)].real),(yyvsp[(12) - (12)].str));
	;}
    break;

  case 348:
#line 1049 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->contourCreateCmd((yyvsp[(1) - (12)].str),(yyvsp[(2) - (12)].integer),(yyvsp[(3) - (12)].integer),(FVContour::Method)(yyvsp[(4) - (12)].integer),(yyvsp[(5) - (12)].integer),(yyvsp[(6) - (12)].integer),(FrScale::ColorScaleType)(yyvsp[(7) - (12)].integer),(yyvsp[(8) - (12)].real),FrScale::AUTOCUT,(yyvsp[(9) - (12)].real),FrScale::LOCAL,(yyvsp[(10) - (12)].real),(yyvsp[(11) - (12)].real),(yyvsp[(12) - (12)].str));
	;}
    break;

  case 349:
#line 1054 "frame/parser.Y"
    {fr->contourCreatePolygonCmd();;}
    break;

  case 350:
#line 1057 "frame/parser.Y"
    {fr->contourDeleteCmd();;}
    break;

  case 351:
#line 1058 "frame/parser.Y"
    {fr->contourDeleteAuxCmd();;}
    break;

  case 352:
#line 1059 "frame/parser.Y"
    {fr->contourDeleteAuxCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 353:
#line 1062 "frame/parser.Y"
    {fr->contourLoadCmd((yyvsp[(1) - (1)].str));;}
    break;

  case 354:
#line 1063 "frame/parser.Y"
    {fr->contourLoadCmd((yyvsp[(1) - (4)].str),(yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 355:
#line 1065 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->contourLoadCmd((yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer),(yyvsp[(1) - (6)].str),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer));
	;}
    break;

  case 356:
#line 1071 "frame/parser.Y"
    {(yyval.integer) = FrScale::MINMAX;;}
    break;

  case 357:
#line 1072 "frame/parser.Y"
    {(yyval.integer) = FrScale::ZSCALE;;}
    break;

  case 358:
#line 1073 "frame/parser.Y"
    {(yyval.integer) = FrScale::ZMAX;;}
    break;

  case 359:
#line 1074 "frame/parser.Y"
    {(yyval.integer) = FrScale::USERCLIP;;}
    break;

  case 360:
#line 1077 "frame/parser.Y"
    {(yyval.integer) = FrScale::GLOBAL;;}
    break;

  case 361:
#line 1078 "frame/parser.Y"
    {(yyval.integer) = FrScale::LOCAL;;}
    break;

  case 362:
#line 1081 "frame/parser.Y"
    {(yyval.integer) = FVContour::SMOOTH;;}
    break;

  case 363:
#line 1082 "frame/parser.Y"
    {(yyval.integer) = FVContour::BLOCK;;}
    break;

  case 364:
#line 1085 "frame/parser.Y"
    {fr->contourPasteCmd((yyvsp[(1) - (1)].str));;}
    break;

  case 365:
#line 1086 "frame/parser.Y"
    {fr->contourPasteCmd((yyvsp[(1) - (4)].str),(yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 366:
#line 1088 "frame/parser.Y"
    {fr->contourPasteCmd((yyvsp[(1) - (6)].str),(yyvsp[(2) - (6)].str),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 367:
#line 1092 "frame/parser.Y"
    {fr->contourSaveCmd((yyvsp[(1) - (3)].str), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));;}
    break;

  case 368:
#line 1094 "frame/parser.Y"
    {fr->contourSaveAuxCmd((yyvsp[(2) - (4)].str),(Coord::CoordSystem)(yyvsp[(3) - (4)].integer),(Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 369:
#line 1096 "frame/parser.Y"
    {fr->contourSaveAuxCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].str),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 370:
#line 1099 "frame/parser.Y"
    {fr->contourStyleClearCmd();;}
    break;

  case 371:
#line 1100 "frame/parser.Y"
    {fr->contourStyleClearCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 372:
#line 1101 "frame/parser.Y"
    {fr->contourStyleCmd((yyvsp[(1) - (4)].integer),(yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer),0,0);;}
    break;

  case 373:
#line 1102 "frame/parser.Y"
    {fr->contourStyleCmd((yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].str),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 374:
#line 1105 "frame/parser.Y"
    {fr->cropCmd();;}
    break;

  case 375:
#line 1107 "frame/parser.Y"
    {fr->cropCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)), Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 376:
#line 1110 "frame/parser.Y"
    {fr->cropCenterCmd(Vector((yyvsp[(2) - (8)].vector)), (Coord::CoordSystem)(yyvsp[(3) - (8)].integer), (Coord::SkyFrame)(yyvsp[(4) - (8)].integer), Vector((yyvsp[(5) - (8)].real),(yyvsp[(6) - (8)].real)), (Coord::CoordSystem)(yyvsp[(7) - (8)].integer), (Coord::DistFormat)(yyvsp[(8) - (8)].integer));;}
    break;

  case 378:
#line 1112 "frame/parser.Y"
    {fr->cropBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 379:
#line 1113 "frame/parser.Y"
    {fr->cropMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 380:
#line 1114 "frame/parser.Y"
    {fr->cropEndCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 381:
#line 1117 "frame/parser.Y"
    {fr->crop3dCmd();;}
    break;

  case 382:
#line 1119 "frame/parser.Y"
    {fr->crop3dCmd((yyvsp[(1) - (4)].real), (yyvsp[(2) - (4)].real), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 383:
#line 1120 "frame/parser.Y"
    {fr->crop3dBeginCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 384:
#line 1121 "frame/parser.Y"
    {fr->crop3dMotionCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 385:
#line 1122 "frame/parser.Y"
    {fr->crop3dEndCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 386:
#line 1126 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)), (Coord::InternalSystem)(yyvsp[(1) - (3)].integer));;}
    break;

  case 387:
#line 1128 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 388:
#line 1129 "frame/parser.Y"
    {fr->crosshairCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 389:
#line 1130 "frame/parser.Y"
    {fr->crosshairWarpCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 390:
#line 1133 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)), (Coord::InternalSystem)(yyvsp[(3) - (5)].integer));;}
    break;

  case 391:
#line 1135 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)), (Coord::InternalSystem)(yyvsp[(2) - (4)].integer));;}
    break;

  case 392:
#line 1137 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(4) - (4)].vector)), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer));;}
    break;

  case 393:
#line 1139 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer));;}
    break;

  case 394:
#line 1142 "frame/parser.Y"
    {fr->axesOrderCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 395:
#line 1145 "frame/parser.Y"
    {(yyval.integer) = Base::AVERAGE;;}
    break;

  case 396:
#line 1146 "frame/parser.Y"
    {(yyval.integer) = Base::AVERAGE;;}
    break;

  case 397:
#line 1147 "frame/parser.Y"
    {(yyval.integer) = Base::SUM;;}
    break;

  case 398:
#line 1148 "frame/parser.Y"
    {(yyval.integer) = Base::MEDIAN;;}
    break;

  case 399:
#line 1151 "frame/parser.Y"
    {fr->fadeCmd((yyvsp[(1) - (1)].real));;}
    break;

  case 400:
#line 1152 "frame/parser.Y"
    {fr->fadeClearCmd();;}
    break;

  case 401:
#line 1155 "frame/parser.Y"
    {fr->fitsyHasExtCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 402:
#line 1156 "frame/parser.Y"
    {fr->fitsyInfoCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 403:
#line 1159 "frame/parser.Y"
    {fr->getCmd();;}
    break;

  case 404:
#line 1160 "frame/parser.Y"
    {fr->getBgColorCmd();;}
    break;

  case 418:
#line 1174 "frame/parser.Y"
    {fr->getDATASECCmd();;}
    break;

  case 421:
#line 1177 "frame/parser.Y"
    {fr->getHighliteColorCmd();;}
    break;

  case 422:
#line 1178 "frame/parser.Y"
    {fr->getHistogramCmd((yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].str),(yyvsp[(4) - (4)].integer));;}
    break;

  case 428:
#line 1184 "frame/parser.Y"
    {fr->getIRAFAlignCmd();;}
    break;

  case 429:
#line 1185 "frame/parser.Y"
    {fr->getMinMaxCmd();;}
    break;

  case 434:
#line 1190 "frame/parser.Y"
    {fr->getNANColorCmd();;}
    break;

  case 435:
#line 1191 "frame/parser.Y"
    {fr->getOrientCmd();;}
    break;

  case 437:
#line 1194 "frame/parser.Y"
    {fr->getPixelTableCmd(Vector((yyvsp[(4) - (8)].real),(yyvsp[(5) - (8)].real)), (Coord::InternalSystem)(yyvsp[(3) - (8)].integer), (yyvsp[(6) - (8)].integer), (yyvsp[(7) - (8)].integer), (yyvsp[(8) - (8)].str));;}
    break;

  case 439:
#line 1196 "frame/parser.Y"
    {fr->getRotateCmd();;}
    break;

  case 441:
#line 1198 "frame/parser.Y"
    {fr->getThreadsCmd();;}
    break;

  case 443:
#line 1200 "frame/parser.Y"
    {fr->getTypeCmd();;}
    break;

  case 444:
#line 1202 "frame/parser.Y"
    {fr->getValueCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)),(Coord::InternalSystem)(yyvsp[(2) - (4)].integer));;}
    break;

  case 447:
#line 1205 "frame/parser.Y"
    {fr->getZoomCmd();;}
    break;

  case 448:
#line 1209 "frame/parser.Y"
    {fr->getHorzCutCmd((yyvsp[(1) - (7)].str),(yyvsp[(2) - (7)].str),Vector((yyvsp[(3) - (7)].real),(yyvsp[(4) - (7)].real)),(Coord::InternalSystem)(yyvsp[(5) - (7)].integer),(yyvsp[(6) - (7)].integer),(Base::CutMethod)(yyvsp[(7) - (7)].integer));;}
    break;

  case 449:
#line 1211 "frame/parser.Y"
    {fr->getHorzCutCmd((yyvsp[(1) - (8)].str),(yyvsp[(2) - (8)].str),Vector((yyvsp[(3) - (8)].real),(yyvsp[(4) - (8)].real)),(Coord::CoordSystem)(yyvsp[(5) - (8)].integer),(Coord::SkyFrame)(yyvsp[(6) - (8)].integer),(yyvsp[(7) - (8)].integer),(Base::CutMethod)(yyvsp[(8) - (8)].integer));;}
    break;

  case 450:
#line 1215 "frame/parser.Y"
    {fr->getVertCutCmd((yyvsp[(1) - (7)].str),(yyvsp[(2) - (7)].str),Vector((yyvsp[(3) - (7)].real),(yyvsp[(4) - (7)].real)),(Coord::InternalSystem)(yyvsp[(5) - (7)].integer),(yyvsp[(6) - (7)].integer),(Base::CutMethod)(yyvsp[(7) - (7)].integer));;}
    break;

  case 451:
#line 1217 "frame/parser.Y"
    {fr->getVertCutCmd((yyvsp[(1) - (8)].str),(yyvsp[(2) - (8)].str),Vector((yyvsp[(3) - (8)].real),(yyvsp[(4) - (8)].real)),(Coord::CoordSystem)(yyvsp[(5) - (8)].integer),(Coord::SkyFrame)(yyvsp[(6) - (8)].integer),(yyvsp[(7) - (8)].integer),(Base::CutMethod)(yyvsp[(8) - (8)].integer));;}
    break;

  case 452:
#line 1220 "frame/parser.Y"
    {fr->getBinDepthCmd();;}
    break;

  case 453:
#line 1221 "frame/parser.Y"
    {fr->getBinFactorCmd();;}
    break;

  case 454:
#line 1222 "frame/parser.Y"
    {fr->getBinFunctionCmd();;}
    break;

  case 455:
#line 1223 "frame/parser.Y"
    {fr->getBinBufferSizeCmd();;}
    break;

  case 456:
#line 1224 "frame/parser.Y"
    {fr->getBinCursorCmd();;}
    break;

  case 457:
#line 1225 "frame/parser.Y"
    {fr->getBinFilterCmd();;}
    break;

  case 459:
#line 1227 "frame/parser.Y"
    {fr->getBinListCmd();;}
    break;

  case 460:
#line 1230 "frame/parser.Y"
    {fr->getBinColsCmd();;}
    break;

  case 461:
#line 1231 "frame/parser.Y"
    {fr->getBinColsMinMaxCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 462:
#line 1232 "frame/parser.Y"
    {fr->getBinColsDimCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 463:
#line 1235 "frame/parser.Y"
    {fr->getBlockCmd();;}
    break;

  case 464:
#line 1236 "frame/parser.Y"
    {fr->getBlockNanZeroCmd();;}
    break;

  case 465:
#line 1239 "frame/parser.Y"
    {fr->getClipCmd();;}
    break;

  case 466:
#line 1241 "frame/parser.Y"
    {fr->getClipCmd((FrScale::ClipMode)(yyvsp[(1) - (2)].integer), (FrScale::ClipScope)(yyvsp[(2) - (2)].integer));;}
    break;

  case 467:
#line 1243 "frame/parser.Y"
    {fr->getClipCmd((yyvsp[(1) - (2)].real), (FrScale::ClipScope)(yyvsp[(2) - (2)].integer));;}
    break;

  case 468:
#line 1244 "frame/parser.Y"
    {fr->getClipScopeCmd();;}
    break;

  case 469:
#line 1245 "frame/parser.Y"
    {fr->getClipModeCmd();;}
    break;

  case 471:
#line 1247 "frame/parser.Y"
    {fr->getClipUserCmd();;}
    break;

  case 473:
#line 1250 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->getClipPreserveCmd();
	;}
    break;

  case 474:
#line 1256 "frame/parser.Y"
    {fr->getClipMinMaxModeCmd();;}
    break;

  case 475:
#line 1257 "frame/parser.Y"
    {fr->getClipMinMaxSampleCmd();;}
    break;

  case 476:
#line 1260 "frame/parser.Y"
    {fr->getClipZScaleContrastCmd();;}
    break;

  case 477:
#line 1261 "frame/parser.Y"
    {fr->getClipZScaleSampleCmd();;}
    break;

  case 478:
#line 1262 "frame/parser.Y"
    {fr->getClipZScaleLineCmd();;}
    break;

  case 479:
#line 1265 "frame/parser.Y"
    {fr->getColorbarCmd();;}
    break;

  case 480:
#line 1266 "frame/parser.Y"
    {fr->getColorbarTagCmd();;}
    break;

  case 482:
#line 1272 "frame/parser.Y"
    {fr->getColorMapLevelCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 483:
#line 1274 "frame/parser.Y"
    {fr->getColorMapLevelCmd((yyvsp[(1) - (4)].integer),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)),(Coord::InternalSystem)(yyvsp[(2) - (4)].integer));;}
    break;

  case 484:
#line 1276 "frame/parser.Y"
    {fr->getColorMapLevelCmd((yyvsp[(1) - (5)].integer),(yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(FrScale::ColorScaleType)(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].real));;}
    break;

  case 485:
#line 1279 "frame/parser.Y"
    {fr->getColorScaleCmd();;}
    break;

  case 487:
#line 1281 "frame/parser.Y"
    {fr->getColorScaleLogCmd();;}
    break;

  case 488:
#line 1282 "frame/parser.Y"
    {fr->getColorScaleGhsCmd();;}
    break;

  case 489:
#line 1286 "frame/parser.Y"
    {fr->getColorScaleLevelCmd((yyvsp[(1) - (5)].integer),(yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(FrScale::ColorScaleType)(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].real));;}
    break;

  case 490:
#line 1290 "frame/parser.Y"
    {fr->getContourCmd((Coord::CoordSystem)(yyvsp[(1) - (2)].integer),(Coord::SkyFrame)(yyvsp[(2) - (2)].integer));;}
    break;

  case 491:
#line 1291 "frame/parser.Y"
    {fr->getContourAuxCountCmd();;}
    break;

  case 493:
#line 1293 "frame/parser.Y"
    {fr->getContourColorNameCmd();;}
    break;

  case 494:
#line 1294 "frame/parser.Y"
    {fr->getContourDashCmd();;}
    break;

  case 495:
#line 1295 "frame/parser.Y"
    {fr->getContourDashListCmd();;}
    break;

  case 496:
#line 1296 "frame/parser.Y"
    {fr->getContourLevelCmd();;}
    break;

  case 497:
#line 1297 "frame/parser.Y"
    {fr->getContourNumLevelCmd();;}
    break;

  case 498:
#line 1298 "frame/parser.Y"
    {fr->getContourMethodCmd();;}
    break;

  case 500:
#line 1300 "frame/parser.Y"
    {fr->getContourSmoothCmd();;}
    break;

  case 501:
#line 1301 "frame/parser.Y"
    {fr->getContourStyleCmd();;}
    break;

  case 502:
#line 1302 "frame/parser.Y"
    {fr->getContourStyleCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 503:
#line 1303 "frame/parser.Y"
    {fr->getContourAuxCmd();;}
    break;

  case 504:
#line 1304 "frame/parser.Y"
    {fr->getContourAuxStyleCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 505:
#line 1305 "frame/parser.Y"
    {fr->getContourLineWidthCmd();;}
    break;

  case 506:
#line 1308 "frame/parser.Y"
    {fr->getContourClipCmd();;}
    break;

  case 507:
#line 1309 "frame/parser.Y"
    {fr->getContourClipModeCmd();;}
    break;

  case 508:
#line 1310 "frame/parser.Y"
    {fr->getContourClipScopeCmd();;}
    break;

  case 509:
#line 1313 "frame/parser.Y"
    {fr->getContourScaleCmd();;}
    break;

  case 510:
#line 1314 "frame/parser.Y"
    {fr->getContourScaleLogCmd();;}
    break;

  case 511:
#line 1318 "frame/parser.Y"
    {fr->getCoordCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)), (Coord::CoordSystem)(yyvsp[(3) - (5)].integer), (Coord::SkyFrame)(yyvsp[(4) - (5)].integer), (Coord::SkyFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 512:
#line 1320 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->getCoordCmd(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer), (Coord::SkyFrame)(yyvsp[(5) - (6)].integer),
	    (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));
	;}
    break;

  case 513:
#line 1328 "frame/parser.Y"
    {fr->getCropCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 514:
#line 1330 "frame/parser.Y"
    {fr->getCropCenterCmd((Coord::CoordSystem)(yyvsp[(2) - (6)].integer), (Coord::SkyFrame)(yyvsp[(3) - (6)].integer), (Coord::SkyFormat)(yyvsp[(4) - (6)].integer), (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 515:
#line 1332 "frame/parser.Y"
    {fr->getCrop3dCmd((Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));;}
    break;

  case 516:
#line 1335 "frame/parser.Y"
    {fr->getCrosshairCmd((Coord::InternalSystem)(yyvsp[(1) - (1)].integer));;}
    break;

  case 517:
#line 1337 "frame/parser.Y"
    {fr->getCrosshairCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 518:
#line 1338 "frame/parser.Y"
    {fr->getCrosshairStatusCmd();;}
    break;

  case 519:
#line 1341 "frame/parser.Y"
    {fr->getAxesOrderCmd();;}
    break;

  case 520:
#line 1344 "frame/parser.Y"
    {fr->getCursorCmd((Coord::InternalSystem)(yyvsp[(1) - (1)].integer));;}
    break;

  case 521:
#line 1346 "frame/parser.Y"
    {fr->getCursorCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 522:
#line 1350 "frame/parser.Y"
    {fr->getDataValuesCmd(1, Vector((yyvsp[(3) - (6)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer), (Coord::SkyFrame)(yyvsp[(2) - (6)].integer), Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)), (yyvsp[(6) - (6)].str));;}
    break;

  case 523:
#line 1352 "frame/parser.Y"
    {fr->getDataValuesCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(2) - (7)].integer), (Coord::SkyFrame)(yyvsp[(3) - (7)].integer), Vector((yyvsp[(5) - (7)].real),(yyvsp[(6) - (7)].real)), (yyvsp[(7) - (7)].str));;}
    break;

  case 524:
#line 1355 "frame/parser.Y"
    {fr->getDataValuesCmd(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),(Coord::InternalSystem)(yyvsp[(1) - (5)].integer),
	    Vector((yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer)));;}
    break;

  case 525:
#line 1359 "frame/parser.Y"
    {fr->getInfoCmd((yyvsp[(1) - (2)].str), (Base::FileNameType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 526:
#line 1360 "frame/parser.Y"
    {fr->getInfoClipCmd();;}
    break;

  case 527:
#line 1362 "frame/parser.Y"
    {fr->getInfoCmd(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)), (Coord::InternalSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (Base::FileNameType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 528:
#line 1365 "frame/parser.Y"
    {fr->iisGetCmd((yyvsp[(1) - (4)].integer),(yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 529:
#line 1366 "frame/parser.Y"
    {fr->iisGetCursorCmd();;}
    break;

  case 531:
#line 1370 "frame/parser.Y"
    {fr->iisGetFileNameCmd();;}
    break;

  case 532:
#line 1371 "frame/parser.Y"
    {fr->iisGetFileNameCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 533:
#line 1372 "frame/parser.Y"
    {fr->iisGetFileNameCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 534:
#line 1375 "frame/parser.Y"
    {fr->getFitsNAxesCmd();;}
    break;

  case 535:
#line 1377 "frame/parser.Y"
    {fr->getFitsCenterCmd((Coord::CoordSystem)(yyvsp[(2) - (4)].integer),(Coord::SkyFrame)(yyvsp[(3) - (4)].integer),(Coord::SkyFormat)(yyvsp[(4) - (4)].integer));;}
    break;

  case 536:
#line 1378 "frame/parser.Y"
    {fr->getFitsCountCmd();;}
    break;

  case 538:
#line 1380 "frame/parser.Y"
    {fr->getBitpixCmd();;}
    break;

  case 542:
#line 1384 "frame/parser.Y"
    {fr->getFitsHeightCmd();;}
    break;

  case 543:
#line 1385 "frame/parser.Y"
    {fr->getFitsObjectNameCmd();;}
    break;

  case 544:
#line 1386 "frame/parser.Y"
    {fr->getFitsSizeCmd();;}
    break;

  case 545:
#line 1388 "frame/parser.Y"
    {fr->getFitsSizeCmd((Coord::CoordSystem)(yyvsp[(2) - (4)].integer),(Coord::SkyFrame)(yyvsp[(3) - (4)].integer),(Coord::DistFormat)(yyvsp[(4) - (4)].integer));;}
    break;

  case 547:
#line 1390 "frame/parser.Y"
    {fr->getFitsWidthCmd();;}
    break;

  case 548:
#line 1393 "frame/parser.Y"
    {fr->getFitsExtCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 549:
#line 1395 "frame/parser.Y"
    {fr->getFitsExtCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)),(Coord::InternalSystem)(yyvsp[(1) - (3)].integer));;}
    break;

  case 550:
#line 1397 "frame/parser.Y"
    {fr->getFitsHeaderCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 551:
#line 1398 "frame/parser.Y"
    {fr->getFitsHeaderKeywordCmd(1,(yyvsp[(2) - (2)].str));;}
    break;

  case 552:
#line 1399 "frame/parser.Y"
    {fr->getFitsHeaderKeywordCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 553:
#line 1400 "frame/parser.Y"
    {fr->getFitsHeaderWCSCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 554:
#line 1403 "frame/parser.Y"
    {fr->getFitsDepthCmd(2);;}
    break;

  case 555:
#line 1404 "frame/parser.Y"
    {fr->getFitsDepthCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 556:
#line 1408 "frame/parser.Y"
    {fr->getFitsFileNameCmd((Base::FileNameType)(yyvsp[(1) - (1)].integer));;}
    break;

  case 557:
#line 1410 "frame/parser.Y"
    {fr->getFitsFileNameCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)), (Coord::InternalSystem)(yyvsp[(2) - (4)].integer),
	    (Base::FileNameType)(yyvsp[(1) - (4)].integer));;}
    break;

  case 558:
#line 1413 "frame/parser.Y"
    {fr->getFitsFileNameCmd((yyvsp[(2) - (2)].integer), (Base::FileNameType)(yyvsp[(1) - (2)].integer));;}
    break;

  case 559:
#line 1416 "frame/parser.Y"
    {fr->getFitsSliceCmd(2);;}
    break;

  case 560:
#line 1417 "frame/parser.Y"
    {fr->getFitsSliceCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 561:
#line 1419 "frame/parser.Y"
    {fr->getFitsSliceFromImageCmd((Coord::CoordSystem)(yyvsp[(3) - (3)].integer));;}
    break;

  case 562:
#line 1421 "frame/parser.Y"
    {fr->getFitsSliceFromImageCmd((yyvsp[(3) - (4)].integer), (Coord::CoordSystem)(yyvsp[(4) - (4)].integer));;}
    break;

  case 563:
#line 1423 "frame/parser.Y"
    {fr->getFitsSliceToImageCmd((yyvsp[(3) - (4)].real), (Coord::CoordSystem)(yyvsp[(4) - (4)].integer));;}
    break;

  case 564:
#line 1426 "frame/parser.Y"
    {fr->getGridCmd();;}
    break;

  case 565:
#line 1427 "frame/parser.Y"
    {fr->getGridOptionCmd();;}
    break;

  case 566:
#line 1428 "frame/parser.Y"
    {fr->getGridVarsCmd();;}
    break;

  case 567:
#line 1431 "frame/parser.Y"
    {fr->getLayerCountCmd();;}
    break;

  case 568:
#line 1432 "frame/parser.Y"
    {fr->getLayerNoCmd();;}
    break;

  case 569:
#line 1433 "frame/parser.Y"
    {fr->getLayerColorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 570:
#line 1434 "frame/parser.Y"
    {fr->getLayerBlendCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 571:
#line 1435 "frame/parser.Y"
    {fr->getLayerTransparencyCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 572:
#line 1436 "frame/parser.Y"
    {fr->getLayerViewCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 573:
#line 1439 "frame/parser.Y"
    {fr->getMaskColorCmd();;}
    break;

  case 574:
#line 1440 "frame/parser.Y"
    {fr->getMaskMarkCmd();;}
    break;

  case 575:
#line 1441 "frame/parser.Y"
    {fr->getMaskRangeCmd();;}
    break;

  case 576:
#line 1442 "frame/parser.Y"
    {fr->getMaskSystemCmd();;}
    break;

  case 577:
#line 1443 "frame/parser.Y"
    {fr->getMaskTransparencyCmd();;}
    break;

  case 578:
#line 1444 "frame/parser.Y"
    {fr->getMaskCountCmd();;}
    break;

  case 579:
#line 1445 "frame/parser.Y"
    {fr->getMaskBlendCmd();;}
    break;

  case 580:
#line 1448 "frame/parser.Y"
    {(yyval.integer) = 0;;}
    break;

  case 581:
#line 1449 "frame/parser.Y"
    {(yyval.integer) = (yyvsp[(1) - (1)].integer);;}
    break;

  case 582:
#line 1452 "frame/parser.Y"
    {fr->getPanPreserveCmd();;}
    break;

  case 583:
#line 1455 "frame/parser.Y"
    {fr->getRGBChannelCmd();;}
    break;

  case 584:
#line 1456 "frame/parser.Y"
    {fr->getRGBSystemCmd();;}
    break;

  case 585:
#line 1457 "frame/parser.Y"
    {fr->getRGBViewCmd();;}
    break;

  case 586:
#line 1460 "frame/parser.Y"
    {fr->getMultiColorSystemCmd();;}
    break;

  case 587:
#line 1463 "frame/parser.Y"
    {fr->getHLSChannelCmd();;}
    break;

  case 588:
#line 1464 "frame/parser.Y"
    {fr->getHLSSystemCmd();;}
    break;

  case 589:
#line 1465 "frame/parser.Y"
    {fr->getHLSViewCmd();;}
    break;

  case 590:
#line 1468 "frame/parser.Y"
    {fr->getHSVChannelCmd();;}
    break;

  case 591:
#line 1469 "frame/parser.Y"
    {fr->getHSVSystemCmd();;}
    break;

  case 592:
#line 1470 "frame/parser.Y"
    {fr->getHSVViewCmd();;}
    break;

  case 593:
#line 1473 "frame/parser.Y"
    {fr->getSmoothFunctionCmd();;}
    break;

  case 594:
#line 1474 "frame/parser.Y"
    {fr->getSmoothRadiusCmd();;}
    break;

  case 595:
#line 1475 "frame/parser.Y"
    {fr->getSmoothRadiusMinorCmd();;}
    break;

  case 596:
#line 1476 "frame/parser.Y"
    {fr->getSmoothSigmaCmd();;}
    break;

  case 597:
#line 1477 "frame/parser.Y"
    {fr->getSmoothSigmaMinorCmd();;}
    break;

  case 598:
#line 1478 "frame/parser.Y"
    {fr->getSmoothAngleCmd();;}
    break;

  case 603:
#line 1485 "frame/parser.Y"
    {fr->get3dRenderMethodCmd();;}
    break;

  case 604:
#line 1486 "frame/parser.Y"
    {fr->get3dRenderBackgroundCmd();;}
    break;

  case 606:
#line 1488 "frame/parser.Y"
    {fr->get3dScaleCmd();;}
    break;

  case 607:
#line 1491 "frame/parser.Y"
    {fr->get3dShadeCmd();;}
    break;

  case 608:
#line 1492 "frame/parser.Y"
    {fr->get3dShadeAmbientCmd();;}
    break;

  case 609:
#line 1493 "frame/parser.Y"
    {fr->get3dShadeStrengthCmd();;}
    break;

  case 611:
#line 1497 "frame/parser.Y"
    {fr->get3dShadeNormalCmd();;}
    break;

  case 612:
#line 1498 "frame/parser.Y"
    {fr->get3dShadeNormalStrengthCmd();;}
    break;

  case 613:
#line 1501 "frame/parser.Y"
    {fr->get3dBorderCmd();;}
    break;

  case 614:
#line 1502 "frame/parser.Y"
    {fr->get3dBorderColorCmd();;}
    break;

  case 615:
#line 1505 "frame/parser.Y"
    {fr->get3dCompassCmd();;}
    break;

  case 616:
#line 1506 "frame/parser.Y"
    {fr->get3dCompassColorCmd();;}
    break;

  case 617:
#line 1509 "frame/parser.Y"
    {fr->get3dHighliteCmd();;}
    break;

  case 618:
#line 1510 "frame/parser.Y"
    {fr->get3dHighliteColorCmd();;}
    break;

  case 619:
#line 1513 "frame/parser.Y"
    {fr->get3dViewCmd();;}
    break;

  case 620:
#line 1514 "frame/parser.Y"
    {fr->get3dViewPointCmd();;}
    break;

  case 621:
#line 1517 "frame/parser.Y"
    {fr->getWCSCmd();;}
    break;

  case 623:
#line 1519 "frame/parser.Y"
    {fr->getWCSMosaicCmd();;}
    break;

  case 624:
#line 1520 "frame/parser.Y"
    {fr->getWCSNameCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 625:
#line 1523 "frame/parser.Y"
    {fr->getWCSAlignCmd();;}
    break;

  case 626:
#line 1524 "frame/parser.Y"
    {fr->getWCSAlignPointerCmd();;}
    break;

  case 628:
#line 1528 "frame/parser.Y"
    {fr->gridDeleteCmd();;}
    break;

  case 629:
#line 1532 "frame/parser.Y"
    {fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (6)].integer), (Coord::SkyFrame)(yyvsp[(2) - (6)].integer),
	    (Coord::SkyFormat)(yyvsp[(3) - (6)].integer), (Grid2d::GridType)(yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].str), (yyvsp[(6) - (6)].str));;}
    break;

  case 630:
#line 1535 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (Coord::SkyFrame)(yyvsp[(2) - (5)].integer),
		      (Coord::SkyFormat)(yyvsp[(3) - (5)].integer), (Grid2d::GridType)(yyvsp[(4) - (5)].integer), (yyvsp[(5) - (5)].str), "");
	;}
    break;

  case 631:
#line 1542 "frame/parser.Y"
    {(yyval.integer)=Grid2d::ANALYSIS;;}
    break;

  case 632:
#line 1543 "frame/parser.Y"
    {(yyval.integer)=Grid2d::PUBLICATION;;}
    break;

  case 633:
#line 1546 "frame/parser.Y"
    {fr->hasAmplifierCmd();;}
    break;

  case 634:
#line 1547 "frame/parser.Y"
    {fr->hasBgColorCmd();;}
    break;

  case 637:
#line 1550 "frame/parser.Y"
    {fr->hasCropCmd();;}
    break;

  case 638:
#line 1551 "frame/parser.Y"
    {fr->hasDATAMINCmd();;}
    break;

  case 639:
#line 1552 "frame/parser.Y"
    {fr->hasDATASECCmd();;}
    break;

  case 640:
#line 1553 "frame/parser.Y"
    {fr->hasDetectorCmd();;}
    break;

  case 642:
#line 1555 "frame/parser.Y"
    {fr->hasGridCmd();;}
    break;

  case 643:
#line 1556 "frame/parser.Y"
    {fr->hasIISCmd();;}
    break;

  case 644:
#line 1557 "frame/parser.Y"
    {fr->hasIRAFMINCmd();;}
    break;

  case 646:
#line 1559 "frame/parser.Y"
    {fr->hasPhysicalCmd();;}
    break;

  case 647:
#line 1560 "frame/parser.Y"
    {fr->hasImageCmd();;}
    break;

  case 648:
#line 1561 "frame/parser.Y"
    {fr->hasSmoothCmd();;}
    break;

  case 649:
#line 1562 "frame/parser.Y"
    {fr->hasSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 651:
#line 1566 "frame/parser.Y"
    {fr->hasBinColCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 652:
#line 1569 "frame/parser.Y"
    {fr->hasContourCmd();;}
    break;

  case 653:
#line 1570 "frame/parser.Y"
    {fr->hasContourAuxCmd();;}
    break;

  case 654:
#line 1573 "frame/parser.Y"
    {fr->hasFitsCmd();;}
    break;

  case 655:
#line 1574 "frame/parser.Y"
    {fr->hasFitsBinCmd();;}
    break;

  case 656:
#line 1575 "frame/parser.Y"
    {fr->hasFitsCubeCmd();;}
    break;

  case 657:
#line 1576 "frame/parser.Y"
    {fr->hasFitsMosaicCmd();;}
    break;

  case 658:
#line 1579 "frame/parser.Y"
    {fr->hasMarkerHighlitedCmd();;}
    break;

  case 659:
#line 1580 "frame/parser.Y"
    {fr->hasMarkerSelectedCmd();;}
    break;

  case 660:
#line 1581 "frame/parser.Y"
    {fr->hasMarkerPasteCmd();;}
    break;

  case 661:
#line 1582 "frame/parser.Y"
    {fr->hasMarkerUndoCmd();;}
    break;

  case 662:
#line 1585 "frame/parser.Y"
    {fr->hasWCSCmd((Coord::CoordSystem)(yyvsp[(1) - (1)].integer));;}
    break;

  case 663:
#line 1586 "frame/parser.Y"
    {fr->hasWCSCelCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 664:
#line 1587 "frame/parser.Y"
    {fr->hasWCSEquCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 665:
#line 1588 "frame/parser.Y"
    {fr->hasWCSLinearCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 666:
#line 1589 "frame/parser.Y"
    {fr->hasWCSAltCmd();;}
    break;

  case 667:
#line 1590 "frame/parser.Y"
    {fr->hasWCSMosaicCmd();;}
    break;

  case 668:
#line 1591 "frame/parser.Y"
    {fr->hasWCS3DCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 669:
#line 1594 "frame/parser.Y"
    {fr->iisCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 670:
#line 1595 "frame/parser.Y"
    {fr->iisEraseCmd();;}
    break;

  case 671:
#line 1596 "frame/parser.Y"
    {fr->iisMessageCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 674:
#line 1600 "frame/parser.Y"
    {fr->iisSetCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 675:
#line 1601 "frame/parser.Y"
    {fr->iisUpdateCmd();;}
    break;

  case 676:
#line 1604 "frame/parser.Y"
    {fr->iisWCSCmd(Matrix((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real),(yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].real),(yyvsp[(7) - (10)].real)),Vector((yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].real)),(yyvsp[(10) - (10)].integer));;}
    break;

  case 677:
#line 1607 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (1)].str));;}
    break;

  case 678:
#line 1608 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].integer));;}
    break;

  case 679:
#line 1612 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),Coord::CANVAS);;}
    break;

  case 680:
#line 1614 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),(Coord::CoordSystem)(yyvsp[(3) - (3)].integer));;}
    break;

  case 681:
#line 1615 "frame/parser.Y"
    {fr->iisCursorModeCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 689:
#line 1628 "frame/parser.Y"
    {
	  if (!strcmp((yyvsp[(1) - (2)].str),"hips"))
	    fr->loadHiPSCmd((yyvsp[(2) - (2)].str));
	  else {
	    // YYERROR alone says nothing: the command looked fine
	    fr->error("load: unknown type (array, envi, fits, hips, incr, nrrd, photo)");
	    YYERROR;
	  }
	;}
    break;

  case 690:
#line 1640 "frame/parser.Y"
    {
	  if (!strcmp((yyvsp[(1) - (3)].str),"hips"))
	    fr->loadHiPSCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));
	  else {
	    fr->error("load: unknown type (array, envi, fits, hips, incr, nrrd, photo)");
	    YYERROR;
	  }
	;}
    break;

  case 693:
#line 1653 "frame/parser.Y"
    {fr->loadArrAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 694:
#line 1655 "frame/parser.Y"
    {fr->loadArrAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 695:
#line 1657 "frame/parser.Y"
    {fr->loadArrChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 696:
#line 1658 "frame/parser.Y"
    {fr->loadArrMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 697:
#line 1660 "frame/parser.Y"
    {fr->loadArrMMapIncrCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 698:
#line 1662 "frame/parser.Y"
    {fr->loadArrShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 699:
#line 1664 "frame/parser.Y"
    {fr->loadArrSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 700:
#line 1666 "frame/parser.Y"
    {fr->loadArrSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 701:
#line 1668 "frame/parser.Y"
    {fr->loadArrVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 705:
#line 1674 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 706:
#line 1675 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 707:
#line 1676 "frame/parser.Y"
    {fr->loadRGBArrayCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 708:
#line 1677 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 709:
#line 1678 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapIncrCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 710:
#line 1680 "frame/parser.Y"
    {fr->loadRGBArrayCubeShareCmd((Base::ShmType)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 711:
#line 1681 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 712:
#line 1682 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 713:
#line 1683 "frame/parser.Y"
    {fr->loadRGBArrayCubeVarCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 714:
#line 1686 "frame/parser.Y"
    {fr->loadENVISMMapCmd((yyvsp[(1) - (3)].str),(yyvsp[(2) - (3)].str));;}
    break;

  case 715:
#line 1690 "frame/parser.Y"
    {fr->loadFitsAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 716:
#line 1692 "frame/parser.Y"
    {fr->loadFitsAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 717:
#line 1694 "frame/parser.Y"
    {fr->loadFitsChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 718:
#line 1696 "frame/parser.Y"
    {fr->loadFitsMMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 719:
#line 1698 "frame/parser.Y"
    {fr->loadFitsSMMapCmd((yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 720:
#line 1700 "frame/parser.Y"
    {fr->loadFitsMMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 721:
#line 1702 "frame/parser.Y"
    {fr->loadFitsShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 722:
#line 1704 "frame/parser.Y"
    {fr->loadFitsSShareCmd((Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str),
	  (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 723:
#line 1707 "frame/parser.Y"
    {fr->loadFitsSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 724:
#line 1709 "frame/parser.Y"
    {fr->loadFitsSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 725:
#line 1711 "frame/parser.Y"
    {fr->loadFitsVarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 735:
#line 1723 "frame/parser.Y"
    {fr->loadSliceAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 736:
#line 1724 "frame/parser.Y"
    {fr->loadSliceAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 737:
#line 1725 "frame/parser.Y"
    {fr->loadSliceChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 738:
#line 1726 "frame/parser.Y"
    {fr->loadSliceMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 739:
#line 1727 "frame/parser.Y"
    {fr->loadSliceSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 740:
#line 1728 "frame/parser.Y"
    {fr->loadSliceMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 741:
#line 1730 "frame/parser.Y"
    {fr->loadSliceShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 742:
#line 1732 "frame/parser.Y"
    {fr->loadSliceSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 743:
#line 1733 "frame/parser.Y"
    {fr->loadSliceSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 744:
#line 1734 "frame/parser.Y"
    {fr->loadSliceSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 745:
#line 1735 "frame/parser.Y"
    {fr->loadSliceVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 746:
#line 1738 "frame/parser.Y"
    {fr->loadExtCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 747:
#line 1739 "frame/parser.Y"
    {fr->loadExtCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 748:
#line 1740 "frame/parser.Y"
    {fr->loadExtCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 749:
#line 1741 "frame/parser.Y"
    {fr->loadExtCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 750:
#line 1742 "frame/parser.Y"
    {fr->loadExtCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 751:
#line 1744 "frame/parser.Y"
    {fr->loadExtCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 752:
#line 1745 "frame/parser.Y"
    {fr->loadExtCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 753:
#line 1746 "frame/parser.Y"
    {fr->loadExtCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 754:
#line 1747 "frame/parser.Y"
    {fr->loadExtCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 760:
#line 1758 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 761:
#line 1761 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 762:
#line 1764 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 763:
#line 1767 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 764:
#line 1770 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 765:
#line 1773 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 766:
#line 1776 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 767:
#line 1779 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 768:
#line 1782 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 769:
#line 1787 "frame/parser.Y"
    {fr->loadMosaicAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 770:
#line 1790 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 771:
#line 1793 "frame/parser.Y"
    {fr->loadMosaicChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 772:
#line 1796 "frame/parser.Y"
    {fr->loadMosaicMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 773:
#line 1799 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 774:
#line 1802 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 775:
#line 1805 "frame/parser.Y"
    {fr->loadMosaicShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 776:
#line 1808 "frame/parser.Y"
    {fr->loadMosaicSShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 777:
#line 1811 "frame/parser.Y"
    {fr->loadMosaicSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 778:
#line 1814 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 779:
#line 1817 "frame/parser.Y"
    {fr->loadMosaicVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 780:
#line 1822 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 781:
#line 1825 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 782:
#line 1828 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 783:
#line 1831 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 784:
#line 1834 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 785:
#line 1837 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 786:
#line 1840 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 787:
#line 1843 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 788:
#line 1846 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 789:
#line 1851 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 790:
#line 1853 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 791:
#line 1855 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2ChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 792:
#line 1857 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 793:
#line 1859 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 794:
#line 1861 "frame/parser.Y"
    {
	  fr->loadMosaicImageWFPC2ShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str),
					   (Base::LayerType)(yyvsp[(6) - (6)].integer));
        ;}
    break;

  case 795:
#line 1866 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 796:
#line 1868 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 797:
#line 1870 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2VarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 798:
#line 1874 "frame/parser.Y"
    {fr->loadMosaicAllocCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 799:
#line 1877 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 800:
#line 1880 "frame/parser.Y"
    {fr->loadMosaicChannelCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 801:
#line 1883 "frame/parser.Y"
    {fr->loadMosaicMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 802:
#line 1886 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(2) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 803:
#line 1889 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 804:
#line 1892 "frame/parser.Y"
    {fr->loadMosaicShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 805:
#line 1895 "frame/parser.Y"
    {fr->loadMosaicSShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (8)].integer),
	    (Base::ShmType)(yyvsp[(4) - (8)].integer), (yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), (yyvsp[(2) - (8)].str), (Base::LayerType)(yyvsp[(8) - (8)].integer));;}
    break;

  case 806:
#line 1898 "frame/parser.Y"
    {fr->loadMosaicSocketCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 807:
#line 1901 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 808:
#line 1904 "frame/parser.Y"
    {fr->loadMosaicVarCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 809:
#line 1908 "frame/parser.Y"
    {fr->loadRGBCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 810:
#line 1909 "frame/parser.Y"
    {fr->loadRGBCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 811:
#line 1910 "frame/parser.Y"
    {fr->loadRGBCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 812:
#line 1911 "frame/parser.Y"
    {fr->loadRGBCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 813:
#line 1912 "frame/parser.Y"
    {fr->loadRGBCubeSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 814:
#line 1913 "frame/parser.Y"
    {fr->loadRGBCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 815:
#line 1915 "frame/parser.Y"
    {fr->loadRGBCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 816:
#line 1917 "frame/parser.Y"
    {fr->loadRGBCubeSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 817:
#line 1918 "frame/parser.Y"
    {fr->loadRGBCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 818:
#line 1919 "frame/parser.Y"
    {fr->loadRGBCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 819:
#line 1920 "frame/parser.Y"
    {fr->loadRGBCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 820:
#line 1923 "frame/parser.Y"
    {fr->loadRGBImageAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 821:
#line 1924 "frame/parser.Y"
    {fr->loadRGBImageAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 822:
#line 1925 "frame/parser.Y"
    {fr->loadRGBImageChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 823:
#line 1926 "frame/parser.Y"
    {fr->loadRGBImageMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 824:
#line 1927 "frame/parser.Y"
    {fr->loadRGBImageMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 825:
#line 1929 "frame/parser.Y"
    {fr->loadRGBImageShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 826:
#line 1930 "frame/parser.Y"
    {fr->loadRGBImageSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 827:
#line 1931 "frame/parser.Y"
    {fr->loadRGBImageSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 828:
#line 1932 "frame/parser.Y"
    {fr->loadRGBImageVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 829:
#line 1936 "frame/parser.Y"
    {fr->loadNRRDAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 830:
#line 1938 "frame/parser.Y"
    {fr->loadNRRDChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 831:
#line 1939 "frame/parser.Y"
    {fr->loadNRRDMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 832:
#line 1941 "frame/parser.Y"
    {fr->loadNRRDShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 833:
#line 1943 "frame/parser.Y"
    {fr->loadNRRDSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 834:
#line 1945 "frame/parser.Y"
    {fr->loadNRRDVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 835:
#line 1952 "frame/parser.Y"
    {fr->loadAsdfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 836:
#line 1956 "frame/parser.Y"
    {fr->loadMosaicAsdfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 837:
#line 1964 "frame/parser.Y"
    {fr->loadXisfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 838:
#line 1967 "frame/parser.Y"
    {fr->loadMosaicXisfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 839:
#line 1971 "frame/parser.Y"
    {fr->loadPhotoCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].str));;}
    break;

  case 840:
#line 1972 "frame/parser.Y"
    {fr->loadSlicePhotoCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 841:
#line 1975 "frame/parser.Y"
    {fr->loadMosaicPhotoCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (4)].integer),
	    (yyvsp[(3) - (4)].str), (yyvsp[(4) - (4)].str));;}
    break;

  case 842:
#line 1982 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(1) - (2)].str), (yyvsp[(1) - (2)].str), (Base::LayerType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 843:
#line 1984 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 844:
#line 1986 "frame/parser.Y"
    {fr->loadSliceTiffCmd((yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str));;}
    break;

  case 845:
#line 1988 "frame/parser.Y"
    {fr->loadMosaicTiffCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 846:
#line 1992 "frame/parser.Y"
    {fr->loadIncrDataCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 847:
#line 1993 "frame/parser.Y"
    {fr->loadIncrMinMaxCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 848:
#line 1994 "frame/parser.Y"
    {fr->loadIncrEndCmd();;}
    break;

  case 849:
#line 1997 "frame/parser.Y"
    {;}
    break;

  case 850:
#line 2000 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 851:
#line 2001 "frame/parser.Y"
    {fr->magnifierGraphicsCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 852:
#line 2002 "frame/parser.Y"
    {fr->magnifierCursorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 853:
#line 2003 "frame/parser.Y"
    {fr->magnifierColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 854:
#line 2004 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 855:
#line 2005 "frame/parser.Y"
    {fr->updateMagnifierCmd(Vector((yyvsp[(2) - (3)].real), (yyvsp[(3) - (3)].real)));;}
    break;

  case 856:
#line 2006 "frame/parser.Y"
    {fr->magnifierZoomCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 857:
#line 2010 "frame/parser.Y"
    {
	  fr->matchCmd((yyvsp[(1) - (12)].str),(yyvsp[(2) - (12)].str),(Coord::CoordSystem)(yyvsp[(3) - (12)].integer),(Coord::SkyFrame)(yyvsp[(4) - (12)].integer),
		       (yyvsp[(5) - (12)].str),(yyvsp[(6) - (12)].str),(Coord::CoordSystem)(yyvsp[(7) - (12)].integer),(Coord::SkyFrame)(yyvsp[(8) - (12)].integer),
		       (yyvsp[(9) - (12)].real),(Coord::CoordSystem)(yyvsp[(10) - (12)].integer),(Coord::DistFormat)(yyvsp[(11) - (12)].integer),
		       (yyvsp[(12) - (12)].str));
	;}
    break;

  case 859:
#line 2018 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 860:
#line 2019 "frame/parser.Y"
    {fr->markerCopyCmd();;}
    break;

  case 861:
#line 2021 "frame/parser.Y"
    {fr->markerCommandCmd((Base::MarkerFormat)(yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 862:
#line 2023 "frame/parser.Y"
    {fr->markerCommandVarCmd((Base::MarkerFormat)(yyvsp[(2) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 863:
#line 2024 "frame/parser.Y"
    {fr->markerCompositeDeleteCmd();;}
    break;

  case 864:
#line 2025 "frame/parser.Y"
    {maperr =0;;}
    break;

  case 866:
#line 2026 "frame/parser.Y"
    {fr->markerCutCmd();;}
    break;

  case 869:
#line 2029 "frame/parser.Y"
    {fr->markerEpsilonCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 870:
#line 2030 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 871:
#line 2032 "frame/parser.Y"
    {fr->markerHighliteAllCmd();;}
    break;

  case 872:
#line 2034 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 873:
#line 2036 "frame/parser.Y"
    {fr->markerHighliteToggleCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 874:
#line 2039 "frame/parser.Y"
    {fr->markerAnalysisCmd((yyvsp[(1) - (4)].integer), (Marker::AnalysisTask)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer));;}
    break;

  case 875:
#line 2041 "frame/parser.Y"
    {fr->regionStatsCallbackCmd((yyvsp[(4) - (4)].str));;}
    break;

  case 876:
#line 2043 "frame/parser.Y"
    {fr->regionStatsCallbackCmd(NULL);;}
    break;

  case 877:
#line 2045 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 878:
#line 2046 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].real));;}
    break;

  case 879:
#line 2048 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (5)].integer),(yyvsp[(3) - (5)].real),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 880:
#line 2051 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (8)].integer), (yyvsp[(4) - (8)].real), (yyvsp[(5) - (8)].real), (yyvsp[(6) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(7) - (8)].integer), (Coord::DistFormat)(yyvsp[(8) - (8)].integer));;}
    break;

  case 881:
#line 2054 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 882:
#line 2058 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real), (yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 883:
#line 2061 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 884:
#line 2064 "frame/parser.Y"
    {fr->markerBoxRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 885:
#line 2067 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 886:
#line 2071 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 887:
#line 2075 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 888:
#line 2080 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 889:
#line 2084 "frame/parser.Y"
    {fr->markerCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 890:
#line 2086 "frame/parser.Y"
    {fr->markerCircleRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real), (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 891:
#line 2087 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 892:
#line 2089 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 893:
#line 2091 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 894:
#line 2093 "frame/parser.Y"
    {fr->markerCompassLabelCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 895:
#line 2095 "frame/parser.Y"
    {fr->markerCompassRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].real),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 896:
#line 2097 "frame/parser.Y"
    {fr->markerCompassSystemCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 897:
#line 2098 "frame/parser.Y"
    {fr->markerCompositeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 898:
#line 2099 "frame/parser.Y"
    {fr->markerCompositeAreaCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 899:
#line 2101 "frame/parser.Y"
    {fr->markerCompositeOperationCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 900:
#line 2103 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real), (yyvsp[(6) - (9)].integer), (yyvsp[(7) - (9)].real), (yyvsp[(8) - (9)].real), (yyvsp[(9) - (9)].integer));;}
    break;

  case 901:
#line 2105 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer), (yyvsp[(7) - (10)].real), (yyvsp[(8) - (10)].real), (yyvsp[(9) - (10)].integer));;}
    break;

  case 902:
#line 2108 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer), (yyvsp[(7) - (11)].real), (yyvsp[(8) - (11)].real), (yyvsp[(9) - (11)].integer),
	    (Coord::CoordSystem)(yyvsp[(10) - (11)].integer), (Coord::SkyFrame)(yyvsp[(11) - (11)].integer));;}
    break;

  case 903:
#line 2112 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str), (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 904:
#line 2116 "frame/parser.Y"
    {fr->markerAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 905:
#line 2118 "frame/parser.Y"
    {fr->markerBoxAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 906:
#line 2120 "frame/parser.Y"
    {fr->markerBpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 907:
#line 2122 "frame/parser.Y"
    {fr->markerBpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 908:
#line 2124 "frame/parser.Y"
    {fr->markerEllipseAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 909:
#line 2126 "frame/parser.Y"
    {fr->markerEpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 910:
#line 2128 "frame/parser.Y"
    {fr->markerEpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 911:
#line 2130 "frame/parser.Y"
    {fr->markerCpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 912:
#line 2132 "frame/parser.Y"
    {fr->markerCpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 913:
#line 2134 "frame/parser.Y"
    {fr->markerPolygonCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 914:
#line 2136 "frame/parser.Y"
    {fr->markerSegmentCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 915:
#line 2138 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 916:
#line 2140 "frame/parser.Y"
    {fr->markerAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 917:
#line 2142 "frame/parser.Y"
    {fr->markerBoxAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 918:
#line 2143 "frame/parser.Y"
    {fr->markerBpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 919:
#line 2145 "frame/parser.Y"
    {fr->markerEllipseAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 920:
#line 2147 "frame/parser.Y"
    {fr->markerDeleteCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].str));;}
    break;

  case 921:
#line 2148 "frame/parser.Y"
    {fr->markerEpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 922:
#line 2149 "frame/parser.Y"
    {fr->markerCpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 923:
#line 2151 "frame/parser.Y"
    {fr->markerPolygonDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 924:
#line 2153 "frame/parser.Y"
    {fr->markerSegmentDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 925:
#line 2154 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 926:
#line 2155 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 927:
#line 2156 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 928:
#line 2158 "frame/parser.Y"
    {fr->markerEditBeginCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 929:
#line 2160 "frame/parser.Y"
    {fr->markerEllipseRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real), (yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 930:
#line 2164 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 931:
#line 2167 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 932:
#line 2170 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 933:
#line 2174 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 934:
#line 2178 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 935:
#line 2183 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 936:
#line 2187 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 937:
#line 2188 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 938:
#line 2189 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 939:
#line 2191 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 940:
#line 2192 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 941:
#line 2194 "frame/parser.Y"
    {fr->markerLineCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 942:
#line 2198 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].integer), Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 943:
#line 2199 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 944:
#line 2200 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 945:
#line 2202 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 946:
#line 2205 "frame/parser.Y"
    {fr->markerPolygonPointCmd((yyvsp[(1) - (7)].integer),(yyvsp[(7) - (7)].str),(Coord::CoordSystem)(yyvsp[(4) - (7)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),(Coord::SkyFormat)(yyvsp[(6) - (7)].integer));;}
    break;

  case 947:
#line 2208 "frame/parser.Y"
    {fr->markerPolygonPointVarCmd((yyvsp[(1) - (8)].integer),(yyvsp[(8) - (8)].str),(Coord::CoordSystem)(yyvsp[(4) - (8)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (8)].integer),(Coord::SkyFormat)(yyvsp[(6) - (8)].integer));;}
    break;

  case 948:
#line 2211 "frame/parser.Y"
    {fr->markerPolygonResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 949:
#line 2214 "frame/parser.Y"
    {fr->markerSegmentResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 950:
#line 2217 "frame/parser.Y"
    {fr->markerPointShapeCmd((yyvsp[(1) - (4)].integer),(Point::PointShape)(yyvsp[(4) - (4)].integer));;}
    break;

  case 951:
#line 2218 "frame/parser.Y"
    {fr->markerPointSizeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 952:
#line 2219 "frame/parser.Y"
    {fr->markerPointGlyphCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 953:
#line 2223 "frame/parser.Y"
    {fr->markerProjectionCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(5) - (9)].vector)), Vector((yyvsp[(6) - (9)].vector)),
	    (Coord::CoordSystem)(yyvsp[(3) - (9)].integer), (Coord::SkyFrame)(yyvsp[(4) - (9)].integer), (yyvsp[(7) - (9)].real),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 954:
#line 2227 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 955:
#line 2229 "frame/parser.Y"
    {fr->markerRotateBeginCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 956:
#line 2230 "frame/parser.Y"
    {fr->markerRulerDistSpecCmd((yyvsp[(1) - (4)].integer), (yyvsp[(4) - (4)].str));;}
    break;

  case 957:
#line 2232 "frame/parser.Y"
    {fr->markerRulerPointCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 958:
#line 2235 "frame/parser.Y"
    {fr->markerRulerSystemCmd((yyvsp[(1) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 959:
#line 2238 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 960:
#line 2239 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 961:
#line 2241 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 962:
#line 2242 "frame/parser.Y"
    {fr->markerTextCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 963:
#line 2243 "frame/parser.Y"
    {fr->markerTextRotateCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 964:
#line 2245 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 965:
#line 2246 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 966:
#line 2248 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 967:
#line 2249 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 968:
#line 2252 "frame/parser.Y"
    {fr->markerVectorCmd((yyvsp[(1) - (10)].integer), Vector((yyvsp[(6) - (10)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (10)].integer), (Coord::SkyFrame)(yyvsp[(5) - (10)].integer),
	    (yyvsp[(9) - (10)].real), (Coord::CoordSystem)(yyvsp[(7) - (10)].integer), (Coord::DistFormat)(yyvsp[(8) - (10)].integer), (yyvsp[(10) - (10)].real));;}
    break;

  case 969:
#line 2255 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 970:
#line 2256 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 971:
#line 2258 "frame/parser.Y"
    {fr->markerKeyCmd();;}
    break;

  case 972:
#line 2259 "frame/parser.Y"
    {fr->markerKeyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 976:
#line 2264 "frame/parser.Y"
    {fr->markerPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 977:
#line 2265 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 978:
#line 2267 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 979:
#line 2269 "frame/parser.Y"
    {fr->markerRotateBeginCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 980:
#line 2271 "frame/parser.Y"
    {fr->markerRotateMotionCmd(Vector((yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real)),(yyvsp[(5) - (5)].integer));;}
    break;

  case 981:
#line 2272 "frame/parser.Y"
    {fr->markerRotateEndCmd();;}
    break;

  case 985:
#line 2278 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 986:
#line 2279 "frame/parser.Y"
    {fr->markerCopyCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 987:
#line 2280 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 988:
#line 2281 "frame/parser.Y"
    {fr->markerCutCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 989:
#line 2282 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 990:
#line 2283 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 991:
#line 2284 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 992:
#line 2285 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].str),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 993:
#line 2286 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 994:
#line 2287 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 995:
#line 2289 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].str),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 996:
#line 2291 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 997:
#line 2292 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 998:
#line 2293 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 999:
#line 2294 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1000:
#line 2295 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1001:
#line 2297 "frame/parser.Y"
    {fr->markerTagEditCmd((yyvsp[(3) - (4)].str),(yyvsp[(4) - (4)].str));;}
    break;

  case 1002:
#line 2298 "frame/parser.Y"
    {fr->markerTagDeleteCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1003:
#line 2299 "frame/parser.Y"
    {fr->markerTagDeleteAllCmd();;}
    break;

  case 1004:
#line 2300 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1005:
#line 2301 "frame/parser.Y"
    {fr->markerTagUpdateCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1006:
#line 2303 "frame/parser.Y"
    {fr->markerPasteCmd();;}
    break;

  case 1007:
#line 2304 "frame/parser.Y"
    {fr->markerPasteCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1008:
#line 2305 "frame/parser.Y"
    {fr->markerUndoCmd();;}
    break;

  case 1009:
#line 2306 "frame/parser.Y"
    {fr->markerUnhighliteAllCmd();;}
    break;

  case 1010:
#line 2307 "frame/parser.Y"
    {fr->markerUnselectAllCmd();;}
    break;

  case 1011:
#line 2308 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1012:
#line 2309 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1013:
#line 2312 "frame/parser.Y"
    {(yyval.integer) = CallBack::SELECTCB;;}
    break;

  case 1014:
#line 2313 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNSELECTCB;;}
    break;

  case 1015:
#line 2314 "frame/parser.Y"
    {(yyval.integer) = CallBack::HIGHLITECB;;}
    break;

  case 1016:
#line 2315 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNHIGHLITECB;;}
    break;

  case 1017:
#line 2316 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEBEGINCB;;}
    break;

  case 1018:
#line 2317 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVECB;;}
    break;

  case 1019:
#line 2318 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEENDCB;;}
    break;

  case 1020:
#line 2319 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITBEGINCB;;}
    break;

  case 1021:
#line 2320 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITCB;;}
    break;

  case 1022:
#line 2321 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITENDCB;;}
    break;

  case 1023:
#line 2322 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEBEGINCB;;}
    break;

  case 1024:
#line 2323 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATECB;;}
    break;

  case 1025:
#line 2324 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEENDCB;;}
    break;

  case 1026:
#line 2325 "frame/parser.Y"
    {(yyval.integer) = CallBack::DELETECB;;}
    break;

  case 1027:
#line 2326 "frame/parser.Y"
    {(yyval.integer) = CallBack::TEXTCB;;}
    break;

  case 1028:
#line 2327 "frame/parser.Y"
    {(yyval.integer) = CallBack::COLORCB;;}
    break;

  case 1029:
#line 2328 "frame/parser.Y"
    {(yyval.integer) = CallBack::LINEWIDTHCB;;}
    break;

  case 1030:
#line 2329 "frame/parser.Y"
    {(yyval.integer) = CallBack::PROPERTYCB;;}
    break;

  case 1031:
#line 2330 "frame/parser.Y"
    {(yyval.integer) = CallBack::FONTCB;;}
    break;

  case 1032:
#line 2331 "frame/parser.Y"
    {(yyval.integer) = CallBack::KEYCB;;}
    break;

  case 1033:
#line 2332 "frame/parser.Y"
    {(yyval.integer) = CallBack::UPDATECB;;}
    break;

  case 1034:
#line 2335 "frame/parser.Y"
    {fr->markerCentroidCmd();;}
    break;

  case 1035:
#line 2336 "frame/parser.Y"
    {fr->markerCentroidCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1036:
#line 2337 "frame/parser.Y"
    {fr->markerCentroidAutoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1037:
#line 2338 "frame/parser.Y"
    {fr->markerCentroidRadiusCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1038:
#line 2339 "frame/parser.Y"
    {fr->markerCentroidIterationCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1039:
#line 2341 "frame/parser.Y"
    {
	  fr->markerCentroidIterationCmd((yyvsp[(2) - (3)].integer));
	  fr->markerCentroidRadiusCmd((yyvsp[(3) - (3)].real));
	;}
    break;

  case 1040:
#line 2351 "frame/parser.Y"
    {fr->createCircleCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1041:
#line 2359 "frame/parser.Y"
    {fr->createEllipseCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1042:
#line 2368 "frame/parser.Y"
    {fr->createBoxCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1043:
#line 2376 "frame/parser.Y"
    {fr->createPolygonCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
            Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1044:
#line 2382 "frame/parser.Y"
    {fr->createPolygonCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1045:
#line 2387 "frame/parser.Y"
    {fr->createSegmentCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1046:
#line 2393 "frame/parser.Y"
    {fr->createSegmentCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1047:
#line 2400 "frame/parser.Y"
    {fr->createLineCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    0, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1048:
#line 2408 "frame/parser.Y"
    {fr->createVectCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1049:
#line 2416 "frame/parser.Y"
    {fr->createTextCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real), 1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1050:
#line 2421 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1051:
#line 2426 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1052:
#line 2431 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::DIAMOND, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1053:
#line 2436 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CROSS, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1054:
#line 2441 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::EX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1055:
#line 2446 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::ARROW, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1056:
#line 2451 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOXCIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1057:
#line 2456 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::GLYPH, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(5) - (6)].str));;}
    break;

  case 1058:
#line 2461 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (7)].real),(yyvsp[(4) - (7)].real)),Coord::CANVAS),
	    Point::GLYPH, (yyvsp[(5) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(6) - (7)].str));;}
    break;

  case 1059:
#line 2470 "frame/parser.Y"
    {fr->createRulerCmd(fr->mapToRef(Vector((yyvsp[(2) - (11)].real),(yyvsp[(3) - (11)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (11)].real),(yyvsp[(5) - (11)].real)),Coord::CANVAS),
            (Coord::CoordSystem)(yyvsp[(6) - (11)].integer), (Coord::SkyFrame)(yyvsp[(7) - (11)].integer),
            (Coord::CoordSystem)(yyvsp[(8) - (11)].integer), (Coord::DistFormat)(yyvsp[(9) - (11)].integer), (yyvsp[(10) - (11)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1060:
#line 2480 "frame/parser.Y"
    {fr->createCompassCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),
	    "N", "E", 1, 1,
	    (Coord::CoordSystem)(yyvsp[(5) - (7)].integer), (Coord::SkyFrame)(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1061:
#line 2490 "frame/parser.Y"
    {fr->createProjectionCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1062:
#line 2499 "frame/parser.Y"
    {fr->createAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real),(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1063:
#line 2507 "frame/parser.Y"
    {fr->createEllipseAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1064:
#line 2517 "frame/parser.Y"
    {fr->createBoxAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1065:
#line 2527 "frame/parser.Y"
    {fr->createCpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].integer),
	    (yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1066:
#line 2537 "frame/parser.Y"
    {fr->createEpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1067:
#line 2549 "frame/parser.Y"
    {fr->createBpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1068:
#line 2558 "frame/parser.Y"
    {fr->createCompositeCmd(
	    (yyvsp[(2) - (3)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1070:
#line 2566 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 1071:
#line 2568 "frame/parser.Y"
    {
	  if ((yyvsp[(1) - (1)].integer) < 0 || (yyvsp[(1) - (1)].integer) > 1) {
	    fr->error("composite operation must be 0 (union) or 1 (intersection)");
	    YYERROR;
	  }
	  (yyval.integer)=(yyvsp[(1) - (1)].integer);
	;}
    break;

  case 1072:
#line 2577 "frame/parser.Y"
    {fr->createTemplateCmd(fr->mapToRef(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)),Coord::CANVAS), (yyvsp[(1) - (3)].str));;}
    break;

  case 1073:
#line 2579 "frame/parser.Y"
    {fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)),Coord::CANVAS), (yyvsp[(2) - (4)].str));;}
    break;

  case 1074:
#line 2581 "frame/parser.Y"
    {
	    // backward compatibility
	    fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Coord::CANVAS), (yyvsp[(4) - (4)].str));
	  ;}
    break;

  case 1075:
#line 2586 "frame/parser.Y"
    {fr->createTemplateCmd(Vector((yyvsp[(4) - (4)].vector)),(Coord::CoordSystem)(yyvsp[(2) - (4)].integer),(Coord::SkyFrame)(yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 1076:
#line 2589 "frame/parser.Y"
    {fr->markerDeleteAllCmd(0);;}
    break;

  case 1077:
#line 2590 "frame/parser.Y"
    {fr->markerDeleteAllCmd(1);;}
    break;

  case 1078:
#line 2591 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerDeleteAllCmd(0);
        ;}
    break;

  case 1079:
#line 2598 "frame/parser.Y"
    {fr->markerEditBeginCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1080:
#line 2600 "frame/parser.Y"
    {fr->markerEditMotionCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1081:
#line 2601 "frame/parser.Y"
    {fr->markerEditEndCmd();;}
    break;

  case 1082:
#line 2604 "frame/parser.Y"
    {(yyval.integer) = Base::DS9;;}
    break;

  case 1083:
#line 2605 "frame/parser.Y"
    {(yyval.integer) = Base::XML;;}
    break;

  case 1084:
#line 2606 "frame/parser.Y"
    {(yyval.integer) = Base::CIAO;;}
    break;

  case 1085:
#line 2607 "frame/parser.Y"
    {(yyval.integer) = Base::SAOTNG;;}
    break;

  case 1086:
#line 2608 "frame/parser.Y"
    {(yyval.integer) = Base::SAOIMAGE;;}
    break;

  case 1087:
#line 2609 "frame/parser.Y"
    {(yyval.integer) = Base::PROS;;}
    break;

  case 1088:
#line 2610 "frame/parser.Y"
    {(yyval.integer) = Base::RAWXY;;}
    break;

  case 1090:
#line 2614 "frame/parser.Y"
    {fr->getMarkerColorCmd();;}
    break;

  case 1091:
#line 2615 "frame/parser.Y"
    {fr->getMarkerFontCmd();;}
    break;

  case 1092:
#line 2616 "frame/parser.Y"
    {fr->getMarkerEpsilonCmd();;}
    break;

  case 1093:
#line 2617 "frame/parser.Y"
    {fr->getMarkerHandleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1094:
#line 2618 "frame/parser.Y"
    {fr->getMarkerIdCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1095:
#line 2621 "frame/parser.Y"
    {fr->getMarkerAnalysisPandaCmd((yyvsp[(1) - (8)].integer),(yyvsp[(4) - (8)].str),(yyvsp[(5) - (8)].str),(yyvsp[(6) - (8)].str),(Coord::CoordSystem)(yyvsp[(7) - (8)].integer),(yyvsp[(8) - (8)].integer));;}
    break;

  case 1096:
#line 2623 "frame/parser.Y"
    {fr->getMarkerAnalysisHistogramCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(yyvsp[(5) - (6)].str),(yyvsp[(6) - (6)].integer));;}
    break;

  case 1097:
#line 2625 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot2dCmd((yyvsp[(1) - (10)].integer),(yyvsp[(4) - (10)].str),(yyvsp[(5) - (10)].str),(yyvsp[(6) - (10)].str),(yyvsp[(7) - (10)].str),(Coord::CoordSystem)(yyvsp[(8) - (10)].integer), (Coord::SkyFrame)(yyvsp[(9) - (10)].integer), (Marker::AnalysisMethod)(yyvsp[(10) - (10)].integer));;}
    break;

  case 1098:
#line 2627 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot3dCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Marker::AnalysisMethod)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1099:
#line 2629 "frame/parser.Y"
    {fr->getMarkerAnalysisRadialCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(yyvsp[(6) - (7)].str),(Coord::CoordSystem)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1100:
#line 2631 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1101:
#line 2633 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1102:
#line 2635 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataAllCmd((Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1103:
#line 2637 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsFieldsCmd();;}
    break;

  case 1104:
#line 2639 "frame/parser.Y"
    {fr->getMarkerIdAllCmd();;}
    break;

  case 1105:
#line 2640 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1106:
#line 2641 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1107:
#line 2643 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (4)].integer),(Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1108:
#line 2645 "frame/parser.Y"
    {fr->getMarkerAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1109:
#line 2648 "frame/parser.Y"
    {fr->getMarkerBoxAnnulusRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1110:
#line 2650 "frame/parser.Y"
    {fr->getMarkerBoxRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1111:
#line 2651 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1112:
#line 2652 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1113:
#line 2654 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1114:
#line 2656 "frame/parser.Y"
    {fr->getMarkerBpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1115:
#line 2659 "frame/parser.Y"
    {fr->getMarkerCenterCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(3) - (5)].integer), (Coord::SkyFrame)(yyvsp[(4) - (5)].integer),
	    (Coord::SkyFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1116:
#line 2662 "frame/parser.Y"
    {fr->getMarkerCircleRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1117:
#line 2663 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1118:
#line 2664 "frame/parser.Y"
    {fr->getMarkerCompassArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1119:
#line 2665 "frame/parser.Y"
    {fr->getMarkerCompassEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1120:
#line 2666 "frame/parser.Y"
    {fr->getMarkerCompassLabelCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1121:
#line 2668 "frame/parser.Y"
    {fr->getMarkerCompassRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1122:
#line 2669 "frame/parser.Y"
    {fr->getMarkerCompassSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1123:
#line 2670 "frame/parser.Y"
    {fr->getMarkerCompositeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1124:
#line 2671 "frame/parser.Y"
    {fr->getMarkerCompositeAreaCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1125:
#line 2672 "frame/parser.Y"
    {fr->getMarkerCompositeOperationCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1126:
#line 2673 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1127:
#line 2674 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1128:
#line 2676 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1129:
#line 2678 "frame/parser.Y"
    {fr->getMarkerCpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1130:
#line 2680 "frame/parser.Y"
    {fr->getMarkerEllipseRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1131:
#line 2682 "frame/parser.Y"
    {fr->getMarkerEllipseAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1132:
#line 2684 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1133:
#line 2685 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1134:
#line 2687 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1135:
#line 2689 "frame/parser.Y"
    {fr->getMarkerEpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1136:
#line 2691 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1137:
#line 2692 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1138:
#line 2693 "frame/parser.Y"
    {fr->getMarkerLineArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1139:
#line 2694 "frame/parser.Y"
    {fr->getMarkerLineEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1140:
#line 2696 "frame/parser.Y"
    {fr->getMarkerLineLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1141:
#line 2698 "frame/parser.Y"
    {fr->getMarkerLineCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1142:
#line 2701 "frame/parser.Y"
    {fr->getMarkerMapLenFromRefCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1143:
#line 2704 "frame/parser.Y"
    {fr->getMarkerPointShapeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1144:
#line 2705 "frame/parser.Y"
    {fr->getMarkerPointSizeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1145:
#line 2706 "frame/parser.Y"
    {fr->getMarkerPointGlyphCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1146:
#line 2708 "frame/parser.Y"
    {fr->getMarkerPolygonPointCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer),(Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1147:
#line 2711 "frame/parser.Y"
    {fr->getMarkerProjectionPointsCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1148:
#line 2714 "frame/parser.Y"
    {fr->getMarkerProjectionLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1149:
#line 2717 "frame/parser.Y"
    {fr->getMarkerProjectionWidthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1150:
#line 2718 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1151:
#line 2719 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1152:
#line 2720 "frame/parser.Y"
    {fr->getMarkerRulerDistSpecCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1153:
#line 2722 "frame/parser.Y"
    {fr->getMarkerRulerLengthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1154:
#line 2724 "frame/parser.Y"
    {fr->getMarkerRulerPointCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1155:
#line 2726 "frame/parser.Y"
    {fr->getMarkerRulerSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1156:
#line 2727 "frame/parser.Y"
    {fr->getMarkerSelectedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1157:
#line 2729 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1158:
#line 2730 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1159:
#line 2731 "frame/parser.Y"
    {fr->getMarkerTextCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1160:
#line 2732 "frame/parser.Y"
    {fr->getMarkerTextRotateCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1161:
#line 2733 "frame/parser.Y"
    {fr->getMarkerTypeCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1162:
#line 2735 "frame/parser.Y"
    {fr->getMarkerVectorArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1163:
#line 2736 "frame/parser.Y"
    {fr->getMarkerVectorEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1164:
#line 2738 "frame/parser.Y"
    {fr->getMarkerVectorLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1165:
#line 2740 "frame/parser.Y"
    {fr->getMarkerVectorCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1166:
#line 2742 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1167:
#line 2743 "frame/parser.Y"
    {fr->getMarkerDashListCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1169:
#line 2745 "frame/parser.Y"
    {fr->getMarkerHighlitedNumberCmd();;}
    break;

  case 1170:
#line 2746 "frame/parser.Y"
    {fr->getMarkerNumberCmd();;}
    break;

  case 1171:
#line 2748 "frame/parser.Y"
    {fr->getMarkerPolygonSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1172:
#line 2750 "frame/parser.Y"
    {fr->getMarkerSegmentSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1173:
#line 2751 "frame/parser.Y"
    {fr->getMarkerPreserveCmd();;}
    break;

  case 1174:
#line 2752 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1176:
#line 2754 "frame/parser.Y"
    {fr->getMarkerSelectedNumberCmd();;}
    break;

  case 1178:
#line 2758 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1179:
#line 2759 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1180:
#line 2760 "frame/parser.Y"
    {fr->getMarkerIdCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1181:
#line 2761 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1182:
#line 2762 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1183:
#line 2763 "frame/parser.Y"
    {fr->getMarkerTagNumberCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1184:
#line 2765 "frame/parser.Y"
    {fr->getMarkerTagsCmd();;}
    break;

  case 1185:
#line 2766 "frame/parser.Y"
    {fr->getMarkerTagDefaultNameCmd();;}
    break;

  case 1186:
#line 2768 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd();;}
    break;

  case 1187:
#line 2769 "frame/parser.Y"
    {fr->getMarkerDashListCmd();;}
    break;

  case 1188:
#line 2772 "frame/parser.Y"
    {fr->getMarkerCentroidAutoCmd();;}
    break;

  case 1189:
#line 2773 "frame/parser.Y"
    {fr->getMarkerCentroidRadiusCmd();;}
    break;

  case 1190:
#line 2774 "frame/parser.Y"
    {fr->getMarkerCentroidIterationCmd();;}
    break;

  case 1191:
#line 2775 "frame/parser.Y"
    {fr->getMarkerCentroidOptionCmd();;}
    break;

  case 1192:
#line 2778 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd();;}
    break;

  case 1193:
#line 2779 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1194:
#line 2782 "frame/parser.Y"
    {fr->getMarkerSelectedCmd();;}
    break;

  case 1195:
#line 2783 "frame/parser.Y"
    {fr->getMarkerSelectedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1196:
#line 2786 "frame/parser.Y"
    {fr->getMarkerShowCmd();;}
    break;

  case 1197:
#line 2787 "frame/parser.Y"
    {fr->getMarkerShowTextCmd();;}
    break;

  case 1198:
#line 2790 "frame/parser.Y"
    {
	  strncpy(currentFont, "helvetica 10 normal roman", 32);
	  strncpy(currentColor, "green", 16);
	  currentDash[0] = 8;
	  currentDash[1] = 3;
	  currentWidth = 1;
	  strncpy(currentText, "", 80);
	  currentProps = defaultProps;
	  taglist.deleteAll();
	  cblist.deleteAll();
	;}
    break;

  case 1199:
#line 2803 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1200:
#line 2804 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1201:
#line 2808 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1202:
#line 2809 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1203:
#line 2813 "frame/parser.Y"
    {fr->markerLayerCmd(Base::CATALOG);;}
    break;

  case 1204:
#line 2814 "frame/parser.Y"
    {fr->markerLayerCmd(Base::FOOTPRINT);;}
    break;

  case 1205:
#line 2819 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(1) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(2) - (7)].integer), (Coord::SkyFrame)(yyvsp[(3) - (7)].integer), (Coord::SkyFormat)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), 0, propQMask, propQValue, taglist);;}
    break;

  case 1206:
#line 2823 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(2) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(3) - (8)].integer), (Coord::SkyFrame)(yyvsp[(4) - (8)].integer), (Coord::SkyFormat)(yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), 1, propQMask, propQValue, taglist);;}
    break;

  case 1207:
#line 2828 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1208:
#line 2830 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].str),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1209:
#line 2833 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1210:
#line 2835 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1211:
#line 2838 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (2)].str), "green");;}
    break;

  case 1212:
#line 2840 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (3)].str), (yyvsp[(3) - (3)].str));;}
    break;

  case 1213:
#line 2843 "frame/parser.Y"
    {fr->markerMoveCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1214:
#line 2844 "frame/parser.Y"
    {fr->markerFrontCmd();;}
    break;

  case 1215:
#line 2845 "frame/parser.Y"
    {fr->markerBackCmd();;}
    break;

  case 1216:
#line 2846 "frame/parser.Y"
    {fr->markerMoveBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1217:
#line 2847 "frame/parser.Y"
    {fr->markerMoveMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1218:
#line 2848 "frame/parser.Y"
    {fr->markerMoveEndCmd();;}
    break;

  case 1219:
#line 2850 "frame/parser.Y"
    {fr->markerMoveToCmd(Vector((yyvsp[(4) - (4)].vector)), (Coord::CoordSystem)(yyvsp[(2) - (4)].integer), (Coord::SkyFrame)(yyvsp[(3) - (4)].integer));;}
    break;

  case 1222:
#line 2857 "frame/parser.Y"
    {setProps(&currentProps,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1223:
#line 2858 "frame/parser.Y"
    {strncpy(currentColor,(yyvsp[(3) - (3)].str),16);;}
    break;

  case 1224:
#line 2859 "frame/parser.Y"
    {currentDash[0]=(yyvsp[(3) - (4)].integer);currentDash[1]=(yyvsp[(4) - (4)].integer);;}
    break;

  case 1225:
#line 2860 "frame/parser.Y"
    {currentWidth = (yyvsp[(3) - (3)].integer);;}
    break;

  case 1226:
#line 2861 "frame/parser.Y"
    {strncpy(currentFont,(yyvsp[(3) - (3)].str),32);;}
    break;

  case 1227:
#line 2862 "frame/parser.Y"
    {strncpy(currentText,(yyvsp[(3) - (3)].str),80);;}
    break;

  case 1230:
#line 2867 "frame/parser.Y"
    {(yyval.integer) = Marker::NONE;;}
    break;

  case 1231:
#line 2868 "frame/parser.Y"
    {(yyval.integer) = Marker::SELECT;;}
    break;

  case 1232:
#line 2869 "frame/parser.Y"
    {(yyval.integer) = Marker::HIGHLITE;;}
    break;

  case 1233:
#line 2870 "frame/parser.Y"
    {(yyval.integer) = Marker::DASH;;}
    break;

  case 1234:
#line 2871 "frame/parser.Y"
    {(yyval.integer) = Marker::FIXED;;}
    break;

  case 1235:
#line 2872 "frame/parser.Y"
    {(yyval.integer) = Marker::EDIT;;}
    break;

  case 1236:
#line 2873 "frame/parser.Y"
    {(yyval.integer) = Marker::MOVE;;}
    break;

  case 1237:
#line 2874 "frame/parser.Y"
    {(yyval.integer) = Marker::ROTATE;;}
    break;

  case 1238:
#line 2875 "frame/parser.Y"
    {(yyval.integer) = Marker::DELETE;;}
    break;

  case 1239:
#line 2876 "frame/parser.Y"
    {(yyval.integer) = Marker::INCLUDE;;}
    break;

  case 1240:
#line 2877 "frame/parser.Y"
    {(yyval.integer) = Marker::SOURCE;;}
    break;

  case 1241:
#line 2878 "frame/parser.Y"
    {(yyval.integer) = Marker::FILL;;}
    break;

  case 1244:
#line 2885 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1245:
#line 2886 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1247:
#line 2890 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(1) - (6)].str), (Base::MarkerFormat)(yyvsp[(2) - (6)].integer), (Coord::CoordSystem)(yyvsp[(3) - (6)].integer), (Coord::SkyFrame)(yyvsp[(4) - (6)].integer), (Coord::SkyFormat)(yyvsp[(5) - (6)].integer), (yyvsp[(6) - (6)].integer), 0);;}
    break;

  case 1248:
#line 2892 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(2) - (7)].str), (Base::MarkerFormat)(yyvsp[(3) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer), (Coord::SkyFormat)(yyvsp[(6) - (7)].integer), (yyvsp[(7) - (7)].integer), 1);;}
    break;

  case 1249:
#line 2893 "frame/parser.Y"
    {fr->markerSaveTemplateCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1250:
#line 2896 "frame/parser.Y"
    {fr->markerSelectAllCmd();;}
    break;

  case 1251:
#line 2897 "frame/parser.Y"
    {fr->markerSelectOnlyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1252:
#line 2898 "frame/parser.Y"
    {fr->markerSelectToggleCmd();;}
    break;

  case 1253:
#line 2899 "frame/parser.Y"
    {fr->markerSelectToggleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1254:
#line 2900 "frame/parser.Y"
    {fr->markerSelectFirstCmd();;}
    break;

  case 1255:
#line 2901 "frame/parser.Y"
    {fr->markerSelectLastCmd();;}
    break;

  case 1256:
#line 2904 "frame/parser.Y"
    {fr->markerShowCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1257:
#line 2905 "frame/parser.Y"
    {fr->markerShowTextCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1260:
#line 2913 "frame/parser.Y"
    {propQMask |= (yyvsp[(1) - (3)].integer); setProps(&propQValue,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1261:
#line 2916 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1262:
#line 2917 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1266:
#line 2924 "frame/parser.Y"
    {taglist.append(new Tag((yyvsp[(3) - (3)].str)));;}
    break;

  case 1267:
#line 2927 "frame/parser.Y"
    {cblist.append(
	new CallBack(fr->getInterp(),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str)));;}
    break;

  case 1268:
#line 2931 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1269:
#line 2932 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1270:
#line 2933 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1271:
#line 2934 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1272:
#line 2935 "frame/parser.Y"
    {fr->layerColorCmd(0,(yyvsp[(2) - (2)].str));;}
    break;

  case 1273:
#line 2936 "frame/parser.Y"
    {fr->layerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1274:
#line 2937 "frame/parser.Y"
    {fr->layerBlendCmd(0,(FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1275:
#line 2938 "frame/parser.Y"
    {fr->layerBlendCmd((yyvsp[(1) - (3)].integer),(FitsMask::MaskBlend)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1276:
#line 2939 "frame/parser.Y"
    {fr->layerTransparencyCmd(0,(yyvsp[(2) - (2)].real));;}
    break;

  case 1277:
#line 2940 "frame/parser.Y"
    {fr->layerTransparencyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 1278:
#line 2941 "frame/parser.Y"
    {fr->layerViewCmd(0,(yyvsp[(2) - (2)].integer));;}
    break;

  case 1279:
#line 2942 "frame/parser.Y"
    {fr->layerViewCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1280:
#line 2944 "frame/parser.Y"
    {fr->layerShowCmd(0);;}
    break;

  case 1281:
#line 2945 "frame/parser.Y"
    {fr->layerShowCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1282:
#line 2946 "frame/parser.Y"
    {fr->layerHideCmd(0);;}
    break;

  case 1283:
#line 2947 "frame/parser.Y"
    {fr->layerHideCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1284:
#line 2948 "frame/parser.Y"
    {fr->layerDeleteCmd(0);;}
    break;

  case 1285:
#line 2949 "frame/parser.Y"
    {fr->layerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1286:
#line 2950 "frame/parser.Y"
    {fr->layerUpCmd(0);;}
    break;

  case 1287:
#line 2951 "frame/parser.Y"
    {fr->layerUpCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1288:
#line 2952 "frame/parser.Y"
    {fr->layerDownCmd(0);;}
    break;

  case 1289:
#line 2953 "frame/parser.Y"
    {fr->layerDownCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1290:
#line 2954 "frame/parser.Y"
    {fr->layerTopCmd(0);;}
    break;

  case 1291:
#line 2955 "frame/parser.Y"
    {fr->layerTopCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1292:
#line 2956 "frame/parser.Y"
    {fr->layerBottomCmd(0);;}
    break;

  case 1293:
#line 2957 "frame/parser.Y"
    {fr->layerBottomCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1294:
#line 2960 "frame/parser.Y"
    {fr->maskClearCmd();;}
    break;

  case 1295:
#line 2961 "frame/parser.Y"
    {fr->maskColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1296:
#line 2962 "frame/parser.Y"
    {fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1297:
#line 2963 "frame/parser.Y"
    {fr->maskRangeCmd((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real));;}
    break;

  case 1298:
#line 2964 "frame/parser.Y"
    {fr->maskSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1299:
#line 2965 "frame/parser.Y"
    {fr->maskTransparencyCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1300:
#line 2966 "frame/parser.Y"
    {fr->maskBlendCmd((FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1301:
#line 2967 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1302:
#line 2973 "frame/parser.Y"
    {fr->orientCmd(Coord::XX);;}
    break;

  case 1303:
#line 2974 "frame/parser.Y"
    {fr->orientCmd(Coord::YY);;}
    break;

  case 1304:
#line 2975 "frame/parser.Y"
    {fr->orientCmd(Coord::XY);;}
    break;

  case 1305:
#line 2976 "frame/parser.Y"
    {fr->orientCmd(Coord::NORMAL);;}
    break;

  case 1306:
#line 2980 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1307:
#line 2981 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1308:
#line 2983 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1309:
#line 2988 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1311:
#line 2990 "frame/parser.Y"
    {fr->panBBoxCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1313:
#line 2992 "frame/parser.Y"
    {fr->panPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1314:
#line 2995 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1315:
#line 2997 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1316:
#line 3002 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1317:
#line 3005 "frame/parser.Y"
    {fr->panBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1318:
#line 3006 "frame/parser.Y"
    {fr->panMotionCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1319:
#line 3007 "frame/parser.Y"
    {fr->panEndCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1320:
#line 3010 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1321:
#line 3012 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->pannerCmd((Coord::CoordSystem)(yyvsp[(2) - (3)].integer),(Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1322:
#line 3016 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 1323:
#line 3017 "frame/parser.Y"
    {fr->updatePannerCmd();;}
    break;

  case 1324:
#line 3021 "frame/parser.Y"
    {fr->psColorSpaceCmd((PSColorSpace)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1325:
#line 3022 "frame/parser.Y"
    {fr->psLevelCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1326:
#line 3023 "frame/parser.Y"
    {fr->psResolutionCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1327:
#line 3024 "frame/parser.Y"
    {
	  // backward compatibility with backup
	;}
    break;

  case 1328:
#line 3030 "frame/parser.Y"
    {fr->precCmd((yyvsp[(1) - (9)].integer),(yyvsp[(2) - (9)].integer),(yyvsp[(3) - (9)].integer),(yyvsp[(4) - (9)].integer),(yyvsp[(5) - (9)].integer),(yyvsp[(6) - (9)].integer),(yyvsp[(7) - (9)].integer),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 1329:
#line 3031 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->precCmd((yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));
	;}
    break;

  case 1330:
#line 3037 "frame/parser.Y"
    {(yyval.integer) = BW;;}
    break;

  case 1331:
#line 3038 "frame/parser.Y"
    {(yyval.integer) = GRAY;;}
    break;

  case 1332:
#line 3039 "frame/parser.Y"
    {(yyval.integer) = RGB;;}
    break;

  case 1333:
#line 3040 "frame/parser.Y"
    {(yyval.integer) = CMYK;;}
    break;

  case 1336:
#line 3048 "frame/parser.Y"
    {fr->regionHighliteBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1337:
#line 3050 "frame/parser.Y"
    {fr->regionHighliteMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1338:
#line 3051 "frame/parser.Y"
    {fr->regionHighliteEndCmd();;}
    break;

  case 1339:
#line 3052 "frame/parser.Y"
    {fr->regionHighliteShiftEndCmd();;}
    break;

  case 1340:
#line 3056 "frame/parser.Y"
    {fr->regionSelectBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1341:
#line 3057 "frame/parser.Y"
    {fr->regionSelectMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1342:
#line 3058 "frame/parser.Y"
    {fr->regionSelectEndCmd();;}
    break;

  case 1343:
#line 3059 "frame/parser.Y"
    {fr->regionSelectShiftEndCmd();;}
    break;

  case 1344:
#line 3062 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::MIP;;}
    break;

  case 1345:
#line 3063 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AIP;;}
    break;

  case 1346:
#line 3064 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::FIP;;}
    break;

  case 1347:
#line 3067 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::NONE;;}
    break;

  case 1348:
#line 3068 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AZIMUTH;;}
    break;

  case 1349:
#line 3069 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::ELEVATION;;}
    break;

  case 1350:
#line 3072 "frame/parser.Y"
    {fr->revealCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1351:
#line 3073 "frame/parser.Y"
    {fr->revealClearCmd();;}
    break;

  case 1352:
#line 3076 "frame/parser.Y"
    {fr->setRGBChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1353:
#line 3077 "frame/parser.Y"
    {fr->setRGBSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1354:
#line 3078 "frame/parser.Y"
    {fr->setRGBViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1355:
#line 3082 "frame/parser.Y"
    {fr->setMultiColorSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1356:
#line 3085 "frame/parser.Y"
    {fr->setHLSChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1357:
#line 3086 "frame/parser.Y"
    {fr->setHLSChannelCmd("hue");;}
    break;

  case 1358:
#line 3087 "frame/parser.Y"
    {fr->setHLSChannelCmd("saturation");;}
    break;

  case 1359:
#line 3088 "frame/parser.Y"
    {fr->setHLSSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1360:
#line 3089 "frame/parser.Y"
    {fr->setHLSViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1361:
#line 3092 "frame/parser.Y"
    {fr->setHSVChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1362:
#line 3093 "frame/parser.Y"
    {fr->setHSVChannelCmd("hue");;}
    break;

  case 1363:
#line 3094 "frame/parser.Y"
    {fr->setHSVChannelCmd("saturation");;}
    break;

  case 1364:
#line 3095 "frame/parser.Y"
    {fr->setHSVChannelCmd("value");;}
    break;

  case 1365:
#line 3096 "frame/parser.Y"
    {fr->setHSVSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1366:
#line 3097 "frame/parser.Y"
    {fr->setHSVViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1367:
#line 3100 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1368:
#line 3101 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (2)].real))));;}
    break;

  case 1370:
#line 3103 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (2)].real))));;}
    break;

  case 1371:
#line 3104 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (3)].real))));;}
    break;

  case 1372:
#line 3107 "frame/parser.Y"
    {fr->rotateBeginCmd();;}
    break;

  case 1373:
#line 3108 "frame/parser.Y"
    {fr->rotateMotionCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1374:
#line 3109 "frame/parser.Y"
    {fr->rotateEndCmd();;}
    break;

  case 1380:
#line 3117 "frame/parser.Y"
    {fr->savePhotoCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1381:
#line 3120 "frame/parser.Y"
    {fr->savePixelMaskFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1382:
#line 3121 "frame/parser.Y"
    {fr->savePixelMaskChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1383:
#line 3122 "frame/parser.Y"
    {fr->savePixelMaskSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1384:
#line 3126 "frame/parser.Y"
    {fr->saveArrayFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1385:
#line 3128 "frame/parser.Y"
    {fr->saveArrayChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1386:
#line 3130 "frame/parser.Y"
    {fr->saveArraySocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1403:
#line 3151 "frame/parser.Y"
    {fr->saveFitsFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1404:
#line 3152 "frame/parser.Y"
    {fr->saveFitsChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1405:
#line 3153 "frame/parser.Y"
    {fr->saveFitsSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1406:
#line 3156 "frame/parser.Y"
    {fr->saveFitsTableFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1407:
#line 3157 "frame/parser.Y"
    {fr->saveFitsTableChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1408:
#line 3158 "frame/parser.Y"
    {fr->saveFitsTableSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1409:
#line 3161 "frame/parser.Y"
    {fr->saveFitsSliceFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1410:
#line 3162 "frame/parser.Y"
    {fr->saveFitsSliceChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1411:
#line 3163 "frame/parser.Y"
    {fr->saveFitsSliceSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1412:
#line 3166 "frame/parser.Y"
    {fr->saveFitsExtCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1413:
#line 3167 "frame/parser.Y"
    {fr->saveFitsExtCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1414:
#line 3168 "frame/parser.Y"
    {fr->saveFitsExtCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1416:
#line 3172 "frame/parser.Y"
    {fr->saveFitsMosaicFileCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1417:
#line 3173 "frame/parser.Y"
    {fr->saveFitsMosaicChannelCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1418:
#line 3174 "frame/parser.Y"
    {fr->saveFitsMosaicSocketCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1419:
#line 3177 "frame/parser.Y"
    {fr->saveFitsMosaicImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1420:
#line 3178 "frame/parser.Y"
    {fr->saveFitsMosaicImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1421:
#line 3179 "frame/parser.Y"
    {fr->saveFitsMosaicImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1422:
#line 3183 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1423:
#line 3185 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1424:
#line 3187 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1425:
#line 3190 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1426:
#line 3191 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1427:
#line 3192 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1428:
#line 3195 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1429:
#line 3196 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1430:
#line 3197 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1431:
#line 3201 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1432:
#line 3203 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1433:
#line 3205 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1434:
#line 3208 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1435:
#line 3209 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1436:
#line 3210 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1437:
#line 3213 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1438:
#line 3214 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1439:
#line 3215 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1440:
#line 3219 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1441:
#line 3221 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1442:
#line 3223 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1443:
#line 3226 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1444:
#line 3227 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1445:
#line 3228 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1446:
#line 3231 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1447:
#line 3232 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1448:
#line 3233 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1449:
#line 3236 "frame/parser.Y"
    {fr->saveFitsResampleFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1450:
#line 3237 "frame/parser.Y"
    {fr->saveFitsResampleChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1451:
#line 3238 "frame/parser.Y"
    {fr->saveFitsResampleSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1452:
#line 3242 "frame/parser.Y"
    {fr->saveNRRDFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1453:
#line 3244 "frame/parser.Y"
    {fr->saveNRRDChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1454:
#line 3246 "frame/parser.Y"
    {fr->saveNRRDSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1455:
#line 3250 "frame/parser.Y"
    {fr->saveENVIFileCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (FitsFile::ArchType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1456:
#line 3254 "frame/parser.Y"
    {fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real));;}
    break;

  case 1457:
#line 3256 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1458:
#line 3260 "frame/parser.Y"
    {fr->smoothDeleteCmd();;}
    break;

  case 1459:
#line 3263 "frame/parser.Y"
    {(yyval.integer) = Context::BOXCAR;;}
    break;

  case 1460:
#line 3264 "frame/parser.Y"
    {(yyval.integer) = Context::TOPHAT;;}
    break;

  case 1461:
#line 3265 "frame/parser.Y"
    {(yyval.integer) = Context::GAUSSIAN;;}
    break;

  case 1462:
#line 3266 "frame/parser.Y"
    {(yyval.integer) = Context::ELLIPTIC;;}
    break;

  case 1463:
#line 3269 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1464:
#line 3271 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(1) - (5)].integer),BBox((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1465:
#line 3273 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1466:
#line 3276 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(2) - (6)].integer),BBox((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 1468:
#line 3278 "frame/parser.Y"
    {fr->updateFitsCenterCmd();;}
    break;

  case 1469:
#line 3280 "frame/parser.Y"
    {fr->updateFitsCenterCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1470:
#line 3283 "frame/parser.Y"
    {fr->sliceCmd(2,(yyvsp[(1) - (1)].integer));;}
    break;

  case 1471:
#line 3284 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1472:
#line 3285 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].real), (Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1473:
#line 3288 "frame/parser.Y"
    {fr->warpCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1474:
#line 3289 "frame/parser.Y"
    {fr->warpToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1475:
#line 3293 "frame/parser.Y"
    {fr->wcsCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1477:
#line 3295 "frame/parser.Y"
    {fr->wcsResetCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1480:
#line 3300 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1481:
#line 3301 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1482:
#line 3302 "frame/parser.Y"
    {fr->wcsAppendTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1483:
#line 3305 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1484:
#line 3306 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1485:
#line 3307 "frame/parser.Y"
    {fr->wcsReplaceTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1486:
#line 3310 "frame/parser.Y"
    {fr->wcsAlignCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1487:
#line 3312 "frame/parser.Y"
    {
	  // used by backup
	  fr->wcsAlignCmd((yyvsp[(1) - (3)].integer), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1488:
#line 3317 "frame/parser.Y"
    {fr->wcsAlign2Cmd((yyvsp[(2) - (4)].integer), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1489:
#line 3318 "frame/parser.Y"
    {fr->wcsAlignPointerClearCmd();;}
    break;

  case 1490:
#line 3321 "frame/parser.Y"
    {
#ifdef __WIN32
	  fr->win32PrintCmd();
#endif
	;}
    break;

  case 1491:
#line 3328 "frame/parser.Y"
    {fr->zoomCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1492:
#line 3330 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1493:
#line 3332 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1494:
#line 3337 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(6) - (6)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 1496:
#line 3341 "frame/parser.Y"
    {fr->zoomToFitCmd(1);;}
    break;

  case 1497:
#line 3342 "frame/parser.Y"
    {fr->zoomToFitCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1498:
#line 3343 "frame/parser.Y"
    {fr->zoomToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1499:
#line 3345 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1500:
#line 3347 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1501:
#line 3352 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)), Vector((yyvsp[(6) - (6)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (6)].integer), (Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;


/* Line 1267 of yacc.c.  */
#line 12570 "frame/parser.C"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (fr, ll, YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (fr, ll, yymsg);
	  }
	else
	  {
	    yyerror (fr, ll, YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse look-ahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval, fr, ll);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse look-ahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp, fr, ll);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (fr, ll, YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEOF && yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval, fr, ll);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp, fr, ll);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}


#line 3356 "frame/parser.Y"


static void setProps(unsigned short* props, unsigned short prop, int value)
{
  if (value)
    *props |= prop;
  else
    *props &= ~prop;
}

