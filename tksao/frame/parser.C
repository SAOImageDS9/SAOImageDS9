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
#define YYFINAL  416
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   6117

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  404
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  251
/* YYNRULES -- Number of rules.  */
#define YYNRULES  1513
/* YYNRULES -- Number of states.  */
#define YYNSTATES  3298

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
    1745,  1748,  1751,  1754,  1757,  1762,  1763,  1765,  1767,  1769,
    1771,  1773,  1775,  1777,  1779,  1781,  1783,  1785,  1787,  1789,
    1791,  1794,  1796,  1799,  1801,  1804,  1807,  1810,  1813,  1815,
    1817,  1820,  1822,  1823,  1825,  1827,  1830,  1831,  1833,  1834,
    1836,  1837,  1839,  1840,  1842,  1843,  1845,  1846,  1849,  1851,
    1854,  1855,  1857,  1860,  1862,  1869,  1875,  1877,  1879,  1881,
    1884,  1887,  1890,  1892,  1894,  1896,  1898,  1901,  1903,  1905,
    1907,  1910,  1912,  1914,  1916,  1919,  1922,  1925,  1926,  1928,
    1929,  1931,  1933,  1935,  1937,  1939,  1941,  1943,  1945,  1948,
    1951,  1954,  1956,  1958,  1961,  1965,  1967,  1970,  1973,  1978,
    1984,  1986,  1997,  1999,  2002,  2006,  2010,  2013,  2016,  2019,
    2022,  2025,  2028,  2031,  2034,  2037,  2041,  2044,  2047,  2052,
    2057,  2062,  2066,  2070,  2076,  2081,  2086,  2091,  2095,  2099,
    2103,  2107,  2111,  2115,  2118,  2121,  2126,  2130,  2134,  2138,
    2142,  2147,  2152,  2157,  2162,  2168,  2173,  2180,  2188,  2193,
    2198,  2204,  2207,  2211,  2215,  2219,  2223,  2227,  2231,  2235,
    2238,  2242,  2246,  2250,  2254,  2259,  2263,  2269,  2276,  2280,
    2284,  2289,  2293,  2297,  2301,  2305,  2309,  2315,  2319,  2323,
    2328,  2332,  2335,  2338,  2340,  2344,  2349,  2354,  2359,  2364,
    2369,  2376,  2381,  2386,  2392,  2397,  2402,  2407,  2412,  2418,
    2423,  2430,  2438,  2443,  2448,  2454,  2460,  2466,  2472,  2478,
    2484,  2492,  2498,  2504,  2511,  2516,  2521,  2526,  2531,  2536,
    2543,  2548,  2553,  2559,  2565,  2571,  2577,  2583,  2590,  2596,
    2604,  2613,  2619,  2625,  2632,  2636,  2640,  2644,  2648,  2653,
    2657,  2663,  2670,  2674,  2678,  2683,  2687,  2691,  2695,  2699,
    2703,  2709,  2713,  2717,  2722,  2727,  2732,  2736,  2742,  2747,
    2752,  2757,  2764,  2769,  2776,  2779,  2783,  2788,  2791,  2796,
    2802,  2809,  2816,  2823,  2825,  2827,  2829,  2832,  2835,  2838,
    2842,  2846,  2849,  2862,  2865,  2868,  2870,  2874,  2879,  2882,
    2883,  2887,  2889,  2892,  2895,  2898,  2901,  2904,  2909,  2914,
    2919,  2924,  2928,  2932,  2937,  2943,  2952,  2959,  2969,  2976,
    2984,  2995,  3007,  3020,  3030,  3036,  3043,  3047,  3053,  3059,
    3065,  3072,  3078,  3083,  3088,  3093,  3103,  3114,  3126,  3136,
    3143,  3150,  3157,  3164,  3171,  3178,  3185,  3192,  3199,  3207,
    3215,  3218,  3223,  3228,  3233,  3238,  3244,  3249,  3254,  3260,
    3266,  3270,  3275,  3280,  3285,  3293,  3303,  3310,  3321,  3333,
    3346,  3356,  3360,  3363,  3367,  3373,  3379,  3387,  3392,  3396,
    3400,  3407,  3415,  3424,  3432,  3440,  3445,  3450,  3455,  3465,
    3470,  3474,  3479,  3487,  3495,  3498,  3502,  3506,  3510,  3515,
    3518,  3521,  3526,  3531,  3542,  3546,  3551,  3553,  3557,  3560,
    3563,  3566,  3569,  3573,  3579,  3584,  3590,  3593,  3596,  3599,
    3602,  3606,  3609,  3612,  3615,  3619,  3622,  3626,  3631,  3635,
    3639,  3646,  3651,  3654,  3658,  3661,  3664,  3669,  3673,  3677,
    3680,  3684,  3686,  3689,  3691,  3694,  3697,  3700,  3704,  3706,
    3708,  3710,  3712,  3715,  3717,  3720,  3723,  3725,  3728,  3731,
    3733,  3736,  3738,  3740,  3742,  3744,  3746,  3748,  3750,  3752,
    3753,  3755,  3758,  3761,  3764,  3768,  3774,  3782,  3790,  3797,
    3803,  3809,  3816,  3823,  3830,  3836,  3843,  3850,  3857,  3864,
    3871,  3878,  3885,  3892,  3900,  3912,  3920,  3928,  3936,  3946,
    3956,  3967,  3980,  3993,  3997,  4000,  4001,  4003,  4007,  4012,
    4017,  4022,  4023,  4025,  4027,  4032,  4037,  4039,  4041,  4043,
    4045,  4047,  4049,  4051,  4053,  4056,  4058,  4060,  4062,  4066,
    4070,  4079,  4086,  4097,  4105,  4113,  4119,  4126,  4133,  4137,
    4140,  4143,  4147,  4152,  4158,  4164,  4170,  4174,  4179,  4185,
    4191,  4197,  4203,  4206,  4210,  4214,  4218,  4224,  4228,  4232,
    4236,  4240,  4244,  4249,  4255,  4261,  4267,  4273,  4277,  4282,
    4288,  4294,  4297,  4300,  4304,  4308,  4314,  4321,  4328,  4332,
    4336,  4340,  4347,  4354,  4360,  4366,  4369,  4373,  4377,  4383,
    4390,  4394,  4397,  4400,  4404,  4407,  4411,  4414,  4418,  4422,
    4428,  4435,  4438,  4441,  4444,  4447,  4449,  4454,  4459,  4461,
    4464,  4467,  4470,  4473,  4476,  4479,  4482,  4486,  4489,  4493,
    4496,  4500,  4502,  4504,  4506,  4508,  4510,  4512,  4513,  4516,
    4517,  4520,  4521,  4523,  4524,  4525,  4527,  4529,  4531,  4533,
    4535,  4543,  4552,  4555,  4562,  4565,  4572,  4575,  4579,  4582,
    4584,  4586,  4590,  4594,  4596,  4601,  4604,  4606,  4610,  4614,
    4619,  4623,  4627,  4631,  4633,  4635,  4637,  4639,  4641,  4643,
    4645,  4647,  4649,  4651,  4653,  4655,  4657,  4659,  4661,  4664,
    4665,  4666,  4669,  4676,  4684,  4687,  4689,  4693,  4695,  4699,
    4701,  4703,  4705,  4708,  4711,  4713,  4717,  4718,  4719,  4722,
    4725,  4727,  4731,  4737,  4738,  4740,  4742,  4745,  4748,  4752,
    4755,  4759,  4762,  4766,  4769,  4773,  4775,  4778,  4780,  4783,
    4785,  4788,  4790,  4793,  4795,  4798,  4800,  4803,  4805,  4808,
    4810,  4813,  4816,  4820,  4823,  4826,  4829,  4832,  4836,  4840,
    4845,  4849,  4852,  4855,  4858,  4860,  4862,  4864,  4866,  4871,
    4874,  4878,  4882,  4885,  4889,  4892,  4895,  4898,  4902,  4906,
    4910,  4913,  4917,  4919,  4923,  4927,  4929,  4932,  4935,  4938,
    4941,  4951,  4958,  4960,  4962,  4964,  4966,  4969,  4972,  4976,
    4980,  4982,  4985,  4989,  4993,  4995,  4998,  5000,  5002,  5004,
    5006,  5008,  5010,  5012,  5014,  5017,  5020,  5025,  5028,  5031,
    5034,  5037,  5040,  5045,  5048,  5051,  5054,  5057,  5060,  5065,
    5067,  5070,  5073,  5076,  5080,  5082,  5084,  5086,  5089,  5092,
    5095,  5098,  5101,  5104,  5107,  5110,  5113,  5117,  5121,  5125,
    5129,  5133,  5137,  5139,  5142,  5145,  5148,  5152,  5155,  5159,
    5163,  5167,  5171,  5175,  5179,  5182,  5185,  5188,  5191,  5194,
    5197,  5200,  5203,  5206,  5209,  5212,  5215,  5218,  5221,  5225,
    5229,  5233,  5236,  5239,  5242,  5246,  5250,  5254,  5257,  5260,
    5263,  5266,  5269,  5272,  5276,  5280,  5284,  5287,  5290,  5293,
    5296,  5299,  5302,  5306,  5310,  5314,  5317,  5320,  5323,  5326,
    5329,  5332,  5335,  5338,  5341,  5345,  5349,  5353,  5358,  5365,
    5368,  5370,  5372,  5374,  5376,  5378,  5379,  5385,  5387,  5394,
    5398,  5401,  5406,  5408,  5411,  5414,  5417,  5421,  5425,  5428,
    5431,  5434,  5437,  5440,  5443,  5447,  5450,  5453,  5457,  5459,
    5463,  5468,  5471,  5473,  5476,  5482,  5489,  5496,  5499,  5501,
    5504,  5507,  5513,  5520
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
      -1,    89,    -1,    49,    -1,    72,     4,    -1,   208,     4,
      -1,   275,     4,    -1,   353,     4,    -1,   133,   225,   409,
       4,    -1,    -1,     4,    -1,   267,    -1,    66,    -1,   326,
      -1,   353,    -1,   326,    -1,    66,    -1,   326,    -1,   353,
      -1,    66,    -1,   326,    -1,   353,    -1,   150,    -1,   274,
      -1,   274,   215,    -1,   307,    -1,   307,   215,    -1,    21,
      -1,   353,   524,    -1,    51,   521,    -1,    82,   522,    -1,
     168,   523,    -1,   213,    -1,    39,    -1,   302,   519,    -1,
     292,    -1,    -1,    18,    -1,   322,    -1,   233,   520,    -1,
      -1,   322,    -1,    -1,    72,    -1,    -1,    72,    -1,    -1,
      72,    -1,    -1,   260,    -1,    -1,    15,   526,    -1,   219,
      -1,   225,   417,    -1,    -1,   261,    -1,    91,   528,    -1,
     108,    -1,   416,   423,   424,   529,     5,     5,    -1,   416,
     423,   424,   529,     5,    -1,    20,    -1,   270,    -1,    19,
      -1,    44,    72,    -1,    47,   531,    -1,    85,   532,    -1,
      92,    -1,   103,    -1,   104,    -1,   110,    -1,   139,   533,
      -1,   159,    -1,   177,    -1,   184,    -1,   209,   534,    -1,
     256,    -1,   178,    -1,   312,    -1,   326,   416,    -1,   359,
     535,    -1,    80,     5,    -1,    -1,    33,    -1,    -1,    47,
      -1,    95,    -1,   219,    -1,   168,    -1,   298,    -1,   253,
      -1,   344,    -1,   416,    -1,    63,   416,    -1,   126,   416,
      -1,   198,   416,    -1,    17,    -1,   219,    -1,   333,   416,
      -1,   229,     4,     4,    -1,   127,    -1,   212,     5,    -1,
      96,   538,    -1,   299,   133,   225,   537,    -1,   299,     4,
       4,     4,     4,    -1,   348,    -1,   359,   406,   406,   406,
     406,   406,   406,   406,   406,     4,    -1,     5,    -1,     5,
       4,    -1,     4,     4,    61,    -1,     4,     4,   416,    -1,
     220,   408,    -1,    26,   540,    -1,    29,   555,    -1,   123,
     542,    -1,   139,   543,    -1,   180,   559,    -1,   237,   554,
      -1,   255,   557,    -1,     5,     5,    -1,     5,     5,     4,
      -1,   332,   558,    -1,   390,   556,    -1,     5,    13,     5,
     428,    -1,     5,    14,     5,   428,    -1,     5,    66,     5,
     428,    -1,     5,   217,   428,    -1,     5,   218,   428,    -1,
       5,   303,   426,     4,   428,    -1,     5,   314,     4,   428,
      -1,     5,   315,     4,   428,    -1,     5,   352,     5,   428,
      -1,   283,    95,   541,    -1,   174,    95,   541,    -1,   173,
      95,   541,    -1,     5,    13,     5,    -1,     5,    14,     5,
      -1,     5,    66,     5,    -1,     5,   217,    -1,     5,   218,
      -1,     5,   303,   426,     4,    -1,     5,   314,     4,    -1,
       5,   315,     4,    -1,     5,   352,     5,    -1,     5,     5,
     311,    -1,     5,    13,     5,   428,    -1,     5,    14,     5,
     428,    -1,     5,    66,     5,   428,    -1,     5,   217,   427,
     428,    -1,     5,     5,   311,   427,   428,    -1,     5,   218,
     427,   428,    -1,     5,   303,   426,     4,   427,   428,    -1,
       5,   319,   426,     4,     4,   427,   428,    -1,     5,   314,
       4,   428,    -1,     5,   315,     4,   428,    -1,     5,   352,
       5,   427,   428,    -1,   310,   544,    -1,   129,    95,   545,
      -1,   283,   178,   553,    -1,   283,    95,   552,    -1,   174,
     178,   553,    -1,   174,    95,   552,    -1,   173,   178,   553,
      -1,   173,    95,   552,    -1,   219,   546,    -1,     5,    13,
       5,    -1,     5,    14,     5,    -1,     5,    66,     5,    -1,
       5,   217,   427,    -1,     5,     5,   311,   427,    -1,     5,
     218,   427,    -1,     5,   303,   426,     4,   427,    -1,     5,
     319,   426,     4,     4,   427,    -1,     5,   314,     4,    -1,
       5,   315,     4,    -1,     5,   352,     5,   427,    -1,     5,
      13,     5,    -1,     5,    14,     5,    -1,     5,    66,     5,
      -1,     5,   217,   427,    -1,     5,   218,   427,    -1,     5,
     303,   426,     4,   427,    -1,     5,   314,     4,    -1,     5,
     315,     4,    -1,     5,   352,     5,   427,    -1,   178,   183,
     547,    -1,   183,   548,    -1,   178,   549,    -1,   551,    -1,
     178,   387,   550,    -1,     5,    13,     5,   428,    -1,     5,
      14,     5,   428,    -1,     5,    66,     5,   428,    -1,     5,
     217,   427,   428,    -1,     5,   218,   427,   428,    -1,     5,
     303,   426,     4,   427,   428,    -1,     5,   314,     4,   428,
      -1,     5,   315,     4,   428,    -1,     5,   352,     5,   427,
     428,    -1,     5,    13,     5,   428,    -1,     5,    14,     5,
     428,    -1,     5,    66,     5,   428,    -1,     5,   217,   427,
     428,    -1,     5,     5,   311,   427,   428,    -1,     5,   218,
     427,   428,    -1,     5,   303,   426,     4,   427,   428,    -1,
       5,   319,   426,     4,     4,   427,   428,    -1,     5,   314,
       4,   428,    -1,     5,   315,     4,   428,    -1,     5,   352,
       5,   427,   428,    -1,   417,     5,    13,     5,   428,    -1,
     417,     5,    14,     5,   428,    -1,   417,     5,    66,     5,
     428,    -1,   417,     5,   217,   427,   428,    -1,   417,     5,
     218,   427,   428,    -1,   417,     5,   303,   426,     4,   427,
     428,    -1,   417,     5,   314,     4,   428,    -1,   417,     5,
     315,     4,   428,    -1,   417,     5,   352,     5,   427,   428,
      -1,     5,    13,     5,   428,    -1,     5,    14,     5,   428,
      -1,     5,    66,     5,   428,    -1,     5,   217,   427,   428,
      -1,     5,   218,   427,   428,    -1,     5,   303,   426,     4,
     427,   428,    -1,     5,   314,     4,   428,    -1,     5,   315,
       4,   428,    -1,     5,   352,     5,   427,   428,    -1,   417,
       5,    13,     5,   428,    -1,   417,     5,    14,     5,   428,
      -1,   417,     5,    66,     5,   428,    -1,   417,     5,   217,
     427,   428,    -1,   417,     5,     5,   311,   427,   428,    -1,
     417,     5,   218,   427,   428,    -1,   417,     5,   303,   426,
       4,   427,   428,    -1,   417,     5,   319,   426,     4,     4,
     427,   428,    -1,   417,     5,   314,     4,   428,    -1,   417,
       5,   315,     4,   428,    -1,   417,     5,   352,     5,   427,
     428,    -1,     5,    13,     5,    -1,     5,    14,     5,    -1,
       5,    66,     5,    -1,     5,   217,   427,    -1,     5,     5,
     311,   427,    -1,     5,   218,   427,    -1,     5,   303,   426,
       4,   427,    -1,     5,   319,   426,     4,     4,   427,    -1,
       5,   314,     4,    -1,     5,   315,     4,    -1,     5,   352,
       5,   427,    -1,     5,    13,     5,    -1,     5,    14,     5,
      -1,     5,    66,     5,    -1,     5,   217,   427,    -1,     5,
     218,   427,    -1,     5,   303,   426,     4,   427,    -1,     5,
     314,     4,    -1,     5,   315,     4,    -1,     5,   352,     5,
     427,    -1,     5,    13,     5,   428,    -1,     5,    66,     5,
     428,    -1,     5,   217,   428,    -1,     5,   303,   426,     4,
     428,    -1,     5,   314,     4,   428,    -1,     5,   352,     5,
     428,    -1,     5,     5,     5,   428,    -1,   219,   417,     5,
       5,     5,   428,    -1,     5,     5,     5,   428,    -1,   219,
     417,     5,     5,     5,   428,    -1,     5,     5,    -1,   310,
       5,     5,    -1,   219,   417,     5,     5,    -1,     5,   428,
      -1,     5,    13,     5,   428,    -1,   310,     5,    13,     5,
     428,    -1,   219,   417,     5,    13,     5,   428,    -1,   102,
       4,     4,     4,     4,     4,    -1,   214,     4,     4,     4,
       4,     4,    -1,   122,    -1,   266,    -1,   408,    -1,   157,
     408,    -1,    96,   408,    -1,    72,     5,    -1,     5,     4,
       4,    -1,   348,   406,   406,    -1,   398,   406,    -1,     5,
       5,   417,   423,     5,     5,   417,   423,   406,   417,   425,
       5,    -1,    65,   566,    -1,    72,     5,    -1,    88,    -1,
      81,   572,     5,    -1,    81,   572,   352,     5,    -1,    83,
     108,    -1,    -1,    91,   564,   567,    -1,    97,    -1,   108,
     570,    -1,   116,   571,    -1,   125,     4,    -1,   144,     5,
      -1,   168,    16,    -1,   168,   242,   406,   406,    -1,   168,
     340,   406,   406,    -1,     4,    20,   432,   408,    -1,    20,
     320,    60,     5,    -1,    20,   320,    60,    -1,     4,    21,
     411,    -1,     4,    21,   411,   418,    -1,     4,    21,   411,
     416,   423,    -1,     4,    22,   274,   406,   406,     4,   416,
     425,    -1,     4,    22,   274,     5,   416,   425,    -1,     4,
      54,   274,   406,   406,   406,     4,   416,   425,    -1,     4,
      54,   274,     5,   416,   425,    -1,     4,    53,   274,   406,
     406,   416,   425,    -1,     4,    57,   116,   411,   411,     4,
     406,   406,   406,     4,    -1,     4,    57,   116,   411,   411,
       4,   406,   406,   406,     4,   418,    -1,     4,    57,   116,
     411,   411,     4,   406,   406,   406,     4,   416,   423,    -1,
       4,    57,   116,     5,     5,   416,   423,   416,   425,    -1,
       4,    60,   565,     5,     5,    -1,     4,    68,   274,   406,
     416,   425,    -1,     4,    72,     5,    -1,     4,    82,    27,
     408,   408,    -1,     4,    82,   122,   429,   429,    -1,     4,
      82,   188,     5,     5,    -1,     4,    82,   274,   406,   416,
     425,    -1,     4,    82,   326,   416,   423,    -1,     4,    83,
     155,   408,    -1,     4,    83,    28,   408,    -1,     4,    83,
     343,     5,    -1,     4,    90,   116,   411,   411,     4,   406,
     406,     4,    -1,     4,    90,   116,   411,   411,     4,   406,
     406,     4,   418,    -1,     4,    90,   116,   411,   411,     4,
     406,   406,     4,   416,   423,    -1,     4,    90,   116,     5,
       5,   416,   423,   416,   425,    -1,     4,    91,    22,   274,
     406,   406,    -1,     4,    91,    54,   274,   406,   406,    -1,
       4,    91,    57,    21,   406,   406,    -1,     4,    91,    57,
     274,   406,   406,    -1,     4,    91,   121,   274,   406,   406,
      -1,     4,    91,   124,    21,   406,   406,    -1,     4,    91,
     124,   274,   406,   406,    -1,     4,    91,    90,    21,   406,
     406,    -1,     4,    91,    90,   274,   406,   406,    -1,     4,
      91,   262,   356,     4,   406,   406,    -1,     4,    91,   297,
     356,     4,   406,   406,    -1,     4,   108,    -1,     4,   108,
      22,     4,    -1,     4,   108,    54,     4,    -1,     4,   108,
      57,     4,    -1,     4,   108,   121,     4,    -1,     4,   108,
      60,   565,     5,    -1,     4,   108,   124,     4,    -1,     4,
     108,    90,     4,    -1,     4,   108,   262,   356,     4,    -1,
       4,   108,   297,   356,     4,    -1,     4,   108,   328,    -1,
       4,   108,   328,     5,    -1,     4,   108,   328,     4,    -1,
       4,   116,    43,     4,    -1,     4,   120,   274,   406,   406,
     416,   425,    -1,     4,   121,   274,   406,   406,   406,     4,
     416,   425,    -1,     4,   121,   274,     5,   416,   425,    -1,
       4,   124,   116,   411,   411,     4,   406,   406,   406,     4,
      -1,     4,   124,   116,   411,   411,     4,   406,   406,   406,
       4,   418,    -1,     4,   124,   116,   411,   411,     4,   406,
     406,   406,     4,   416,   423,    -1,     4,   124,   116,     5,
       5,   416,   423,   416,   425,    -1,     4,   144,     5,    -1,
       4,   168,    -1,     4,   168,   242,    -1,     4,   197,    27,
     408,   408,    -1,     4,   197,   122,   429,   429,    -1,     4,
     197,   260,   416,   423,   415,   415,    -1,     4,   224,   406,
     406,    -1,     4,   224,   148,    -1,     4,   224,    38,    -1,
       4,   224,   339,   416,   423,   415,    -1,     4,   262,   260,
     416,   423,   424,     5,    -1,     4,   262,   260,   416,   423,
     424,   352,     5,    -1,     4,   262,   280,   406,   406,   416,
     425,    -1,     4,   297,   280,   406,   406,   416,   425,    -1,
       4,   260,   301,   430,    -1,     4,   260,   309,     4,    -1,
       4,   260,   156,     5,    -1,     4,   268,   416,   423,   415,
     415,   406,   416,   425,    -1,     4,   269,   585,   408,    -1,
       4,   285,    43,    -1,     4,   286,   145,     5,    -1,     4,
     286,   260,   416,   423,   415,   415,    -1,     4,   286,   326,
     416,   423,   416,   425,    -1,     4,   298,    -1,     4,   298,
     242,    -1,     4,   328,     5,    -1,     4,   330,     5,    -1,
       4,   330,   285,   408,    -1,     4,   345,    -1,     4,   347,
      -1,     4,   354,    27,   408,    -1,     4,   354,   122,   429,
      -1,     4,   354,   260,   416,   423,   415,   416,   425,   406,
     411,    -1,     4,   388,     4,    -1,     4,   101,     4,     4,
      -1,   186,    -1,   186,   406,   406,    -1,   199,   580,    -1,
     200,   581,    -1,   224,   582,    -1,   267,   408,    -1,   269,
     585,   408,    -1,   269,   585,   408,   406,   406,    -1,   285,
      43,   406,   406,    -1,   285,   221,   406,   406,     4,    -1,
     285,   122,    -1,   290,   589,    -1,   298,   590,    -1,   306,
     591,    -1,     5,    72,     5,    -1,     5,    88,    -1,     5,
     108,    -1,     5,    97,    -1,     5,   144,     5,    -1,     5,
     168,    -1,     5,   168,   242,    -1,     5,   224,   406,   406,
      -1,     5,   224,   148,    -1,     5,   224,    38,    -1,     5,
     224,   339,   416,   423,   415,    -1,     5,   269,   585,   408,
      -1,     5,   298,    -1,     5,   298,   242,    -1,     5,   345,
      -1,     5,   347,    -1,   328,   116,     5,     5,    -1,   328,
     108,     5,    -1,   328,   108,    16,    -1,   328,     5,    -1,
     328,   348,     5,    -1,   253,    -1,   253,   416,    -1,   344,
      -1,   345,    16,    -1,   347,    16,    -1,   388,     4,    -1,
     101,     4,     4,    -1,   298,    -1,   347,    -1,   168,    -1,
     345,    -1,    43,   224,    -1,   224,    -1,   122,   224,    -1,
      43,   116,    -1,   116,    -1,   122,   116,    -1,    43,   285,
      -1,   285,    -1,   122,   285,    -1,   108,    -1,   330,    -1,
      72,    -1,   388,    -1,   269,    -1,   144,    -1,   186,    -1,
     348,    -1,    -1,     4,    -1,    32,   408,    -1,   274,   406,
      -1,   182,     4,    -1,   247,     4,   406,    -1,    68,   406,
     406,   406,   586,    -1,   120,   406,   406,   406,   406,   410,
     586,    -1,    53,   406,   406,   406,   406,   410,   586,    -1,
     262,   406,   406,   406,   406,   586,    -1,   262,    61,   352,
       5,   586,    -1,   297,    61,   352,     5,   586,    -1,   297,
     406,   406,   406,   406,   586,    -1,   197,   406,   406,   406,
     406,   586,    -1,   354,   406,   406,   406,   406,   586,    -1,
     330,   406,   406,   410,   586,    -1,    68,   260,   406,   406,
     431,   586,    -1,    53,   260,   406,   406,   431,   586,    -1,
     111,   260,   406,   406,   431,   586,    -1,    93,   260,   406,
     406,   431,   586,    -1,   402,   260,   406,   406,   431,   586,
      -1,    27,   260,   406,   406,   431,   586,    -1,    56,   260,
     406,   406,   431,   586,    -1,   156,   260,   406,   406,     5,
     586,    -1,   156,   260,   406,   406,     4,     5,   586,    -1,
     286,   406,   406,   406,   406,   416,   423,   416,   425,     5,
     586,    -1,    82,   406,   406,   406,   416,   423,   586,    -1,
     268,   406,   406,   406,   406,   406,   586,    -1,    22,   406,
     406,   406,   406,     4,   586,    -1,   121,   406,   406,   406,
     406,   406,     4,   410,   586,    -1,    54,   406,   406,   406,
     406,   406,     4,   410,   586,    -1,    90,   406,   406,   411,
     411,     4,   406,   406,     4,   586,    -1,   124,   406,   406,
     411,   411,     4,   406,   406,   406,     4,   410,   586,    -1,
      57,   406,   406,   411,   411,     4,   406,   406,   406,     4,
     410,   586,    -1,    83,   568,   586,    -1,   329,   569,    -1,
      -1,     4,    -1,     5,   406,   406,    -1,   352,     5,   406,
     406,    -1,   406,   406,   352,     5,    -1,     5,   416,   423,
     415,    -1,    -1,   298,    -1,    16,    -1,    43,   406,   406,
       4,    -1,   221,   406,   406,     4,    -1,   122,    -1,   115,
      -1,   391,    -1,    69,    -1,   289,    -1,   288,    -1,   271,
      -1,   392,    -1,    65,   574,    -1,    72,    -1,   144,    -1,
     125,    -1,   161,   406,   406,    -1,   176,   406,   406,    -1,
       4,    20,    90,     5,     5,     5,   416,     4,    -1,     4,
      20,   170,     5,     5,     4,    -1,     4,    20,   258,     5,
       5,     5,     5,   416,   423,   433,    -1,     4,    20,   259,
       5,     5,   416,   433,    -1,     4,    20,   273,     5,     5,
       5,   416,    -1,     4,    20,   320,   416,   423,    -1,     4,
      20,   320,   102,   416,   423,    -1,    20,   320,    16,   102,
     416,   423,    -1,    20,   320,   399,    -1,   176,    16,    -1,
       4,    21,    -1,     4,    21,   418,    -1,     4,    21,   416,
     423,    -1,     4,    22,   274,   416,   425,    -1,     4,    54,
     274,   416,   425,    -1,     4,    53,   274,   416,   425,    -1,
       4,    57,    21,    -1,     4,    57,    21,   418,    -1,     4,
      57,    21,   416,   423,    -1,     4,    57,   274,   416,   425,
      -1,     4,    64,   416,   423,   424,    -1,     4,    68,   274,
     416,   425,    -1,     4,    72,    -1,     4,    82,    27,    -1,
       4,    82,   122,    -1,     4,    82,   188,    -1,     4,    82,
     274,   416,   425,    -1,     4,    82,   326,    -1,     4,    83,
     155,    -1,     4,    83,    28,    -1,     4,    83,   343,    -1,
       4,    90,    21,    -1,     4,    90,    21,   418,    -1,     4,
      90,    21,   416,   423,    -1,     4,    90,   274,   416,   425,
      -1,     4,   120,   274,   416,   425,    -1,     4,   121,   274,
     416,   425,    -1,     4,   124,    21,    -1,     4,   124,    21,
     418,    -1,     4,   124,    21,   416,   423,    -1,     4,   124,
     274,   416,   425,    -1,     4,   144,    -1,     4,   168,    -1,
       4,   197,    27,    -1,     4,   197,   122,    -1,     4,   197,
     192,   416,   425,    -1,     4,   197,   260,   416,   423,   424,
      -1,     4,   207,   192,   406,   416,   425,    -1,     4,   260,
     301,    -1,     4,   260,   309,    -1,     4,   260,   156,    -1,
       4,   262,   260,   416,   423,   424,    -1,     4,   268,   260,
     416,   423,   424,    -1,     4,   268,   192,   416,   425,    -1,
       4,   268,   335,   416,   425,    -1,     4,   269,    -1,     4,
     269,   585,    -1,     4,   286,   145,    -1,     4,   286,   192,
     416,   425,    -1,     4,   286,   260,   416,   423,   424,    -1,
       4,   286,   326,    -1,     4,   298,    -1,     4,   328,    -1,
       4,   328,     4,    -1,     4,   330,    -1,     4,   330,   285,
      -1,     4,   343,    -1,     4,   354,    27,    -1,     4,   354,
     122,    -1,     4,   354,   192,   416,   425,    -1,     4,   354,
     260,   416,   423,   424,    -1,     4,   388,    -1,     4,   101,
      -1,   168,   575,    -1,   168,   238,    -1,   238,    -1,   262,
     297,   406,   406,    -1,   297,   297,   406,   406,    -1,   267,
      -1,   269,   585,    -1,   298,   576,    -1,   298,   238,    -1,
     306,   577,    -1,     5,    72,    -1,     5,   144,    -1,     5,
     176,    -1,     5,   269,   585,    -1,     5,   328,    -1,     5,
     328,   238,    -1,   328,    16,    -1,   328,   107,   225,    -1,
     388,    -1,   101,    -1,    32,    -1,   274,    -1,   182,    -1,
     247,    -1,    -1,   406,   406,    -1,    -1,   406,   406,    -1,
      -1,   330,    -1,    -1,    -1,   261,    -1,   276,    -1,   350,
      -1,    62,    -1,   146,    -1,   572,   416,   423,   424,   408,
     587,   594,    -1,   298,   572,   416,   423,   424,   408,   587,
     594,    -1,   572,     5,    -1,   572,     5,     4,     5,   416,
     423,    -1,   572,     4,    -1,   572,     4,     4,     5,   416,
     423,    -1,   139,     5,    -1,   139,     5,     5,    -1,   406,
     406,    -1,   148,    -1,    38,    -1,    43,   406,   406,    -1,
     221,   406,   406,    -1,   122,    -1,   339,   416,   423,   415,
      -1,   583,   584,    -1,   584,    -1,   585,   403,   408,    -1,
      72,   403,     5,    -1,   101,   403,     4,     4,    -1,   388,
     403,     4,    -1,   144,   403,     5,    -1,   330,   403,     5,
      -1,   597,    -1,   598,    -1,   232,    -1,   298,    -1,   168,
      -1,   100,    -1,   141,    -1,   116,    -1,   224,    -1,   285,
      -1,   108,    -1,   179,    -1,   316,    -1,   134,    -1,   578,
      -1,   578,   583,    -1,    -1,    -1,   588,   592,    -1,     5,
     572,   416,   423,   424,   408,    -1,   298,     5,   572,   416,
     423,   424,   408,    -1,   329,     5,    -1,    16,    -1,   242,
     406,   406,    -1,   340,    -1,   340,   406,   406,    -1,   136,
      -1,   191,    -1,   408,    -1,   330,   408,    -1,   592,   593,
      -1,   593,    -1,   585,   403,   408,    -1,    -1,    -1,   595,
     596,    -1,   596,   597,    -1,   597,    -1,   328,   403,     5,
      -1,    60,   403,   565,     5,     5,    -1,    -1,    91,    -1,
       4,    -1,   190,     4,    -1,    72,     5,    -1,     4,    72,
       5,    -1,    49,   420,    -1,     4,    49,   420,    -1,   337,
     406,    -1,     4,   337,   406,    -1,   353,   408,    -1,     4,
     353,   408,    -1,   306,    -1,     4,   306,    -1,   167,    -1,
       4,   167,    -1,   108,    -1,     4,   108,    -1,   349,    -1,
       4,   349,    -1,   114,    -1,     4,   114,    -1,   336,    -1,
       4,   336,    -1,    52,    -1,     4,    52,    -1,    70,    -1,
      72,     5,    -1,   208,   419,    -1,   275,   406,   406,    -1,
     326,   416,    -1,   337,   406,    -1,    49,   420,    -1,   208,
       4,    -1,     4,    72,     5,    -1,     4,   208,   419,    -1,
       4,   275,   406,   406,    -1,     4,   353,   408,    -1,     4,
     108,    -1,     4,   349,    -1,     4,   114,    -1,   402,    -1,
     400,    -1,   392,    -1,   232,    -1,   406,   406,   406,   406,
      -1,   406,   406,    -1,   418,   406,   406,    -1,   416,   423,
     415,    -1,   339,   603,    -1,    42,   406,   406,    -1,   221,
     604,    -1,   267,   408,    -1,   406,   406,    -1,   418,   406,
     406,    -1,   416,   423,   415,    -1,    43,   406,   406,    -1,
     406,   406,    -1,   122,   406,   406,    -1,   408,    -1,   359,
     417,   423,    -1,     5,     4,     4,    -1,   348,    -1,    78,
     608,    -1,   193,     4,    -1,   281,     4,    -1,   292,   406,
      -1,     4,     4,     4,     4,     4,     4,     4,     4,     4,
      -1,     4,     4,     4,     4,     4,     4,    -1,    59,    -1,
     158,    -1,   283,    -1,    98,    -1,   168,   610,    -1,   298,
     611,    -1,    43,   406,   406,    -1,   221,   406,   406,    -1,
     122,    -1,   304,   122,    -1,    43,   406,   406,    -1,   221,
     406,   406,    -1,   122,    -1,   304,   122,    -1,   216,    -1,
      12,    -1,   137,    -1,   232,    -1,    36,    -1,   118,    -1,
       4,    -1,    70,    -1,    66,     5,    -1,   326,   416,    -1,
     353,     4,     4,     4,    -1,   326,   416,    -1,    66,     5,
      -1,    66,   172,    -1,    66,   291,    -1,   326,   416,    -1,
     353,     4,     4,     4,    -1,    66,     5,    -1,    66,   172,
      -1,    66,   291,    -1,    66,   351,    -1,   326,   416,    -1,
     353,     4,     4,     4,    -1,   406,    -1,   406,   106,    -1,
     221,   620,    -1,   339,   406,    -1,   339,   406,   106,    -1,
      43,    -1,   406,    -1,   122,    -1,    26,   623,    -1,   139,
     624,    -1,   397,   622,    -1,   237,   641,    -1,   123,   642,
      -1,   255,     5,    -1,   133,     5,    -1,    66,     5,    -1,
     314,     4,    -1,   133,     5,   434,    -1,    66,     5,   434,
      -1,   314,     4,   434,    -1,   283,    95,   631,    -1,   174,
      95,   634,    -1,   173,    95,   637,    -1,   625,    -1,   178,
     625,    -1,   327,   626,    -1,   310,   627,    -1,   129,    95,
     628,    -1,   219,   629,    -1,   283,   178,   632,    -1,   283,
      95,   633,    -1,   174,   178,   635,    -1,   174,    95,   636,
      -1,   173,   178,   638,    -1,   173,    95,   639,    -1,   278,
     640,    -1,   133,     5,    -1,    66,     5,    -1,   314,     4,
      -1,   133,     5,    -1,    66,     5,    -1,   314,     4,    -1,
     133,     5,    -1,    66,     5,    -1,   314,     4,    -1,   133,
       5,    -1,    66,     5,    -1,   314,     4,    -1,   178,   630,
      -1,   133,     5,     4,    -1,    66,     5,     4,    -1,   314,
       4,     4,    -1,   133,     5,    -1,    66,     5,    -1,   314,
       4,    -1,   133,     5,   434,    -1,    66,     5,   434,    -1,
     314,     4,   434,    -1,   133,     5,    -1,    66,     5,    -1,
     314,     4,    -1,   133,     5,    -1,    66,     5,    -1,   314,
       4,    -1,   133,     5,   434,    -1,    66,     5,   434,    -1,
     314,     4,   434,    -1,   133,     5,    -1,    66,     5,    -1,
     314,     4,    -1,   133,     5,    -1,    66,     5,    -1,   314,
       4,    -1,   133,     5,   434,    -1,    66,     5,   434,    -1,
     314,     4,   434,    -1,   133,     5,    -1,    66,     5,    -1,
     314,     4,    -1,   133,     5,    -1,    66,     5,    -1,   314,
       4,    -1,   133,     5,    -1,    66,     5,    -1,   314,     4,
      -1,   133,     5,   434,    -1,    66,     5,   434,    -1,   314,
       4,   434,    -1,   133,     5,     5,   434,    -1,   644,     4,
       4,   406,   406,   411,    -1,   644,     4,    -1,   108,    -1,
      55,    -1,   341,    -1,   152,    -1,   119,    -1,    -1,     4,
     406,   406,   406,   406,    -1,   236,    -1,   236,     4,   406,
     406,   406,   406,    -1,   139,   310,   646,    -1,   139,    64,
      -1,   139,    64,   406,   406,    -1,     4,    -1,     4,     4,
      -1,   406,   416,    -1,   406,   406,    -1,   339,   406,   406,
      -1,   417,   423,   424,    -1,    15,   651,    -1,   280,     4,
      -1,   277,   650,    -1,    23,   649,    -1,     4,     4,    -1,
       4,     5,    -1,   330,     4,     5,    -1,     4,     4,    -1,
       4,     5,    -1,   330,     4,     5,    -1,     4,    -1,     4,
     417,   423,    -1,   339,     4,   417,   423,    -1,   261,    70,
      -1,   266,    -1,   406,   406,    -1,   406,   406,    11,   406,
     406,    -1,   406,   406,    11,   418,   406,   406,    -1,   406,
     406,    11,   416,   423,   415,    -1,   339,   654,    -1,   138,
      -1,   138,   406,    -1,   406,   406,    -1,   406,   406,    11,
     406,   406,    -1,   406,   406,    11,   418,   406,   406,    -1,
     406,   406,    11,   416,   423,   415,    -1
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
    1447,  1448,  1449,  1450,  1451,  1455,  1456,  1459,  1462,  1463,
    1464,  1467,  1470,  1471,  1472,  1475,  1476,  1477,  1480,  1481,
    1482,  1483,  1484,  1485,  1488,  1489,  1490,  1491,  1492,  1493,
    1494,  1495,  1498,  1499,  1500,  1501,  1504,  1505,  1508,  1509,
    1512,  1513,  1516,  1517,  1520,  1521,  1524,  1525,  1526,  1527,
    1530,  1531,  1534,  1535,  1538,  1541,  1549,  1550,  1553,  1554,
    1555,  1556,  1557,  1558,  1559,  1560,  1561,  1562,  1563,  1564,
    1565,  1566,  1567,  1568,  1569,  1570,  1573,  1576,  1577,  1580,
    1581,  1582,  1583,  1586,  1587,  1588,  1589,  1592,  1593,  1594,
    1595,  1596,  1597,  1598,  1601,  1602,  1603,  1604,  1605,  1606,
    1608,  1609,  1614,  1615,  1618,  1620,  1622,  1625,  1626,  1627,
    1628,  1629,  1630,  1631,  1634,  1646,  1655,  1656,  1659,  1661,
    1663,  1665,  1666,  1668,  1670,  1672,  1674,  1676,  1677,  1678,
    1681,  1682,  1683,  1684,  1685,  1686,  1688,  1689,  1690,  1693,
    1696,  1698,  1700,  1702,  1704,  1706,  1708,  1710,  1713,  1715,
    1717,  1719,  1720,  1721,  1722,  1723,  1724,  1725,  1726,  1727,
    1730,  1731,  1732,  1733,  1734,  1735,  1736,  1738,  1740,  1741,
    1742,  1745,  1746,  1747,  1748,  1749,  1750,  1752,  1753,  1754,
    1757,  1758,  1759,  1760,  1761,  1764,  1767,  1770,  1773,  1776,
    1779,  1782,  1785,  1788,  1793,  1796,  1799,  1802,  1805,  1808,
    1811,  1814,  1817,  1820,  1823,  1828,  1831,  1834,  1837,  1840,
    1843,  1846,  1849,  1852,  1857,  1859,  1861,  1863,  1865,  1867,
    1872,  1874,  1876,  1880,  1883,  1886,  1889,  1892,  1895,  1898,
    1901,  1904,  1907,  1910,  1915,  1916,  1917,  1918,  1919,  1920,
    1921,  1923,  1925,  1926,  1927,  1930,  1931,  1932,  1933,  1934,
    1935,  1937,  1938,  1939,  1942,  1944,  1946,  1947,  1949,  1951,
    1958,  1962,  1970,  1973,  1978,  1979,  1981,  1989,  1990,  1992,
    1994,  1999,  2000,  2001,  2004,  2007,  2008,  2009,  2010,  2011,
    2012,  2013,  2016,  2024,  2025,  2026,  2027,  2029,  2031,  2032,
    2032,  2033,  2034,  2035,  2036,  2037,  2039,  2040,  2042,  2045,
    2047,  2049,  2052,  2053,  2054,  2057,  2060,  2063,  2067,  2070,
    2073,  2076,  2080,  2085,  2090,  2092,  2094,  2095,  2097,  2099,
    2101,  2103,  2105,  2106,  2107,  2109,  2111,  2113,  2117,  2122,
    2124,  2126,  2128,  2130,  2132,  2134,  2136,  2138,  2140,  2142,
    2145,  2146,  2148,  2150,  2151,  2153,  2155,  2156,  2157,  2159,
    2161,  2162,  2163,  2165,  2166,  2169,  2173,  2176,  2179,  2183,
    2188,  2194,  2195,  2196,  2198,  2199,  2200,  2204,  2206,  2207,
    2208,  2211,  2214,  2217,  2220,  2223,  2225,  2226,  2228,  2233,
    2236,  2237,  2238,  2241,  2245,  2246,  2248,  2249,  2250,  2252,
    2253,  2255,  2256,  2257,  2262,  2263,  2265,  2266,  2268,  2269,
    2270,  2271,  2272,  2273,  2275,  2277,  2279,  2280,  2281,  2283,
    2285,  2286,  2287,  2288,  2289,  2290,  2291,  2292,  2293,  2294,
    2295,  2297,  2299,  2300,  2301,  2302,  2304,  2305,  2306,  2307,
    2308,  2310,  2311,  2312,  2313,  2314,  2315,  2316,  2319,  2320,
    2321,  2322,  2323,  2324,  2325,  2326,  2327,  2328,  2329,  2330,
    2331,  2332,  2333,  2334,  2335,  2336,  2337,  2338,  2339,  2342,
    2343,  2344,  2345,  2346,  2347,  2355,  2362,  2371,  2380,  2387,
    2392,  2397,  2404,  2412,  2420,  2427,  2432,  2437,  2442,  2447,
    2452,  2457,  2462,  2467,  2473,  2483,  2493,  2503,  2510,  2520,
    2530,  2539,  2551,  2564,  2570,  2573,  2574,  2583,  2585,  2587,
    2592,  2596,  2597,  2598,  2604,  2606,  2608,  2611,  2612,  2613,
    2614,  2615,  2616,  2617,  2620,  2621,  2622,  2623,  2624,  2625,
    2627,  2629,  2631,  2633,  2635,  2637,  2639,  2641,  2643,  2646,
    2647,  2648,  2649,  2651,  2654,  2656,  2658,  2659,  2660,  2662,
    2665,  2668,  2670,  2671,  2672,  2673,  2674,  2676,  2677,  2678,
    2679,  2680,  2681,  2682,  2684,  2686,  2688,  2691,  2692,  2693,
    2695,  2698,  2699,  2700,  2701,  2702,  2704,  2707,  2711,  2712,
    2713,  2714,  2717,  2720,  2723,  2725,  2726,  2727,  2728,  2730,
    2733,  2734,  2736,  2737,  2738,  2739,  2740,  2742,  2743,  2744,
    2746,  2749,  2750,  2751,  2752,  2753,  2754,  2756,  2758,  2759,
    2760,  2761,  2763,  2765,  2766,  2767,  2768,  2769,  2770,  2772,
    2773,  2775,  2776,  2779,  2780,  2781,  2782,  2785,  2786,  2789,
    2790,  2793,  2794,  2797,  2810,  2811,  2815,  2816,  2820,  2821,
    2824,  2828,  2834,  2836,  2839,  2841,  2844,  2846,  2850,  2851,
    2852,  2853,  2854,  2855,  2856,  2860,  2861,  2864,  2865,  2866,
    2867,  2868,  2869,  2870,  2871,  2874,  2875,  2876,  2877,  2878,
    2879,  2880,  2881,  2882,  2883,  2884,  2885,  2888,  2889,  2892,
    2893,  2893,  2896,  2898,  2900,  2903,  2904,  2905,  2906,  2907,
    2908,  2911,  2912,  2915,  2916,  2919,  2923,  2924,  2924,  2927,
    2928,  2931,  2934,  2938,  2939,  2940,  2941,  2942,  2943,  2944,
    2945,  2946,  2947,  2948,  2949,  2951,  2952,  2953,  2954,  2955,
    2956,  2957,  2958,  2959,  2960,  2961,  2962,  2963,  2964,  2967,
    2968,  2969,  2970,  2971,  2972,  2973,  2974,  2979,  2980,  2981,
    2982,  2983,  2984,  2985,  2988,  2989,  2990,  2991,  2994,  2996,
    2997,  3002,  3004,  3005,  3006,  3007,  3010,  3011,  3016,  3020,
    3021,  3022,  3025,  3026,  3031,  3032,  3035,  3037,  3038,  3039,
    3044,  3046,  3052,  3053,  3054,  3055,  3058,  3059,  3062,  3064,
    3066,  3067,  3070,  3072,  3073,  3074,  3077,  3078,  3079,  3082,
    3083,  3084,  3087,  3088,  3091,  3092,  3093,  3096,  3100,  3101,
    3102,  3103,  3104,  3107,  3108,  3109,  3110,  3111,  3112,  3115,
    3116,  3117,  3118,  3119,  3122,  3123,  3124,  3127,  3128,  3129,
    3130,  3131,  3132,  3135,  3136,  3137,  3140,  3142,  3144,  3146,
    3147,  3148,  3151,  3152,  3153,  3154,  3155,  3156,  3157,  3158,
    3159,  3160,  3161,  3162,  3163,  3166,  3167,  3168,  3171,  3172,
    3173,  3176,  3177,  3178,  3181,  3182,  3183,  3186,  3187,  3188,
    3189,  3192,  3193,  3194,  3197,  3199,  3201,  3205,  3206,  3207,
    3210,  3211,  3212,  3215,  3217,  3219,  3223,  3224,  3225,  3228,
    3229,  3230,  3233,  3235,  3237,  3241,  3242,  3243,  3246,  3247,
    3248,  3251,  3252,  3253,  3256,  3258,  3260,  3264,  3268,  3270,
    3275,  3278,  3279,  3280,  3281,  3284,  3285,  3288,  3290,  3292,
    3293,  3294,  3298,  3299,  3300,  3303,  3304,  3307,  3309,  3310,
    3311,  3312,  3315,  3316,  3317,  3320,  3321,  3322,  3325,  3326,
    3331,  3333,  3336,  3343,  3344,  3346,  3351,  3353,  3356,  3357,
    3358,  3359,  3361,  3366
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
     510,   510,   510,   510,   510,   511,   511,   512,   513,   513,
     513,   514,   515,   515,   515,   516,   516,   516,   517,   517,
     517,   517,   517,   517,   518,   518,   518,   518,   518,   518,
     518,   518,   519,   519,   519,   519,   520,   520,   521,   521,
     522,   522,   523,   523,   524,   524,   525,   525,   525,   525,
     526,   526,   527,   527,   528,   528,   529,   529,   530,   530,
     530,   530,   530,   530,   530,   530,   530,   530,   530,   530,
     530,   530,   530,   530,   530,   530,   531,   532,   532,   533,
     533,   533,   533,   534,   534,   534,   534,   535,   535,   535,
     535,   535,   535,   535,   536,   536,   536,   536,   536,   536,
     536,   536,   537,   537,   538,   538,   538,   539,   539,   539,
     539,   539,   539,   539,   539,   539,   539,   539,   540,   540,
     540,   540,   540,   540,   540,   540,   540,   540,   540,   540,
     541,   541,   541,   541,   541,   541,   541,   541,   541,   542,
     543,   543,   543,   543,   543,   543,   543,   543,   543,   543,
     543,   543,   543,   543,   543,   543,   543,   543,   543,   543,
     544,   544,   544,   544,   544,   544,   544,   544,   544,   544,
     544,   545,   545,   545,   545,   545,   545,   545,   545,   545,
     546,   546,   546,   546,   546,   547,   547,   547,   547,   547,
     547,   547,   547,   547,   548,   548,   548,   548,   548,   548,
     548,   548,   548,   548,   548,   549,   549,   549,   549,   549,
     549,   549,   549,   549,   550,   550,   550,   550,   550,   550,
     550,   550,   550,   551,   551,   551,   551,   551,   551,   551,
     551,   551,   551,   551,   552,   552,   552,   552,   552,   552,
     552,   552,   552,   552,   552,   553,   553,   553,   553,   553,
     553,   553,   553,   553,   554,   554,   554,   554,   554,   554,
     555,   555,   556,   556,   557,   557,   557,   558,   558,   558,
     558,   559,   559,   559,   560,   561,   561,   561,   561,   561,
     561,   561,   562,   563,   563,   563,   563,   563,   563,   564,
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
     563,   563,   563,   563,   563,   563,   563,   563,   565,   565,
     565,   565,   565,   565,   565,   565,   565,   565,   565,   565,
     565,   565,   565,   565,   565,   565,   565,   565,   565,   566,
     566,   566,   566,   566,   566,   567,   567,   567,   567,   567,
     567,   567,   567,   567,   567,   567,   567,   567,   567,   567,
     567,   567,   567,   567,   567,   567,   567,   567,   567,   567,
     567,   567,   567,   567,   567,   568,   568,   569,   569,   569,
     569,   570,   570,   570,   571,   571,   571,   572,   572,   572,
     572,   572,   572,   572,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   574,   574,   574,   574,   575,   575,   576,
     576,   577,   577,   578,   579,   579,   579,   579,   579,   579,
     580,   580,   581,   581,   581,   581,   581,   581,   582,   582,
     582,   582,   582,   582,   582,   583,   583,   584,   584,   584,
     584,   584,   584,   584,   584,   585,   585,   585,   585,   585,
     585,   585,   585,   585,   585,   585,   585,   586,   586,   587,
     588,   587,   589,   589,   589,   590,   590,   590,   590,   590,
     590,   591,   591,   592,   592,   593,   594,   595,   594,   596,
     596,   597,   598,   599,   599,   599,   599,   599,   599,   599,
     599,   599,   599,   599,   599,   599,   599,   599,   599,   599,
     599,   599,   599,   599,   599,   599,   599,   599,   599,   600,
     600,   600,   600,   600,   600,   600,   600,   600,   600,   600,
     600,   600,   600,   600,   601,   601,   601,   601,   602,   602,
     602,   602,   602,   602,   602,   602,   603,   603,   603,   604,
     604,   604,   605,   605,   605,   605,   606,   606,   606,   606,
     607,   607,   608,   608,   608,   608,   609,   609,   610,   610,
     610,   610,   611,   611,   611,   611,   612,   612,   612,   613,
     613,   613,   614,   614,   615,   615,   615,   616,   617,   617,
     617,   617,   617,   618,   618,   618,   618,   618,   618,   619,
     619,   619,   619,   619,   620,   620,   620,   621,   621,   621,
     621,   621,   621,   622,   622,   622,   623,   623,   623,   623,
     623,   623,   624,   624,   624,   624,   624,   624,   624,   624,
     624,   624,   624,   624,   624,   625,   625,   625,   626,   626,
     626,   627,   627,   627,   628,   628,   628,   629,   629,   629,
     629,   630,   630,   630,   631,   631,   631,   632,   632,   632,
     633,   633,   633,   634,   634,   634,   635,   635,   635,   636,
     636,   636,   637,   637,   637,   638,   638,   638,   639,   639,
     639,   640,   640,   640,   641,   641,   641,   642,   643,   643,
     643,   644,   644,   644,   644,   645,   645,   645,   645,   645,
     645,   645,   646,   646,   646,   647,   647,   648,   648,   648,
     648,   648,   649,   649,   649,   650,   650,   650,   651,   651,
     651,   651,   652,   653,   653,   653,   653,   653,   654,   654,
     654,   654,   654,   654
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
       2,     2,     2,     2,     4,     0,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       2,     1,     2,     1,     2,     2,     2,     2,     1,     1,
       2,     1,     0,     1,     1,     2,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     2,     1,     2,
       0,     1,     2,     1,     6,     5,     1,     1,     1,     2,
       2,     2,     1,     1,     1,     1,     2,     1,     1,     1,
       2,     1,     1,     1,     2,     2,     2,     0,     1,     0,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       2,     1,     1,     2,     3,     1,     2,     2,     4,     5,
       1,    10,     1,     2,     3,     3,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     3,     2,     2,     4,     4,
       4,     3,     3,     5,     4,     4,     4,     3,     3,     3,
       3,     3,     3,     2,     2,     4,     3,     3,     3,     3,
       4,     4,     4,     4,     5,     4,     6,     7,     4,     4,
       5,     2,     3,     3,     3,     3,     3,     3,     3,     2,
       3,     3,     3,     3,     4,     3,     5,     6,     3,     3,
       4,     3,     3,     3,     3,     3,     5,     3,     3,     4,
       3,     2,     2,     1,     3,     4,     4,     4,     4,     4,
       6,     4,     4,     5,     4,     4,     4,     4,     5,     4,
       6,     7,     4,     4,     5,     5,     5,     5,     5,     5,
       7,     5,     5,     6,     4,     4,     4,     4,     4,     6,
       4,     4,     5,     5,     5,     5,     5,     6,     5,     7,
       8,     5,     5,     6,     3,     3,     3,     3,     4,     3,
       5,     6,     3,     3,     4,     3,     3,     3,     3,     3,
       5,     3,     3,     4,     4,     4,     3,     5,     4,     4,
       4,     6,     4,     6,     2,     3,     4,     2,     4,     5,
       6,     6,     6,     1,     1,     1,     2,     2,     2,     3,
       3,     2,    12,     2,     2,     1,     3,     4,     2,     0,
       3,     1,     2,     2,     2,     2,     2,     4,     4,     4,
       4,     3,     3,     4,     5,     8,     6,     9,     6,     7,
      10,    11,    12,     9,     5,     6,     3,     5,     5,     5,
       6,     5,     4,     4,     4,     9,    10,    11,     9,     6,
       6,     6,     6,     6,     6,     6,     6,     6,     7,     7,
       2,     4,     4,     4,     4,     5,     4,     4,     5,     5,
       3,     4,     4,     4,     7,     9,     6,    10,    11,    12,
       9,     3,     2,     3,     5,     5,     7,     4,     3,     3,
       6,     7,     8,     7,     7,     4,     4,     4,     9,     4,
       3,     4,     7,     7,     2,     3,     3,     3,     4,     2,
       2,     4,     4,    10,     3,     4,     1,     3,     2,     2,
       2,     2,     3,     5,     4,     5,     2,     2,     2,     2,
       3,     2,     2,     2,     3,     2,     3,     4,     3,     3,
       6,     4,     2,     3,     2,     2,     4,     3,     3,     2,
       3,     1,     2,     1,     2,     2,     2,     3,     1,     1,
       1,     1,     2,     1,     2,     2,     1,     2,     2,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       1,     2,     2,     2,     3,     5,     7,     7,     6,     5,
       5,     6,     6,     6,     5,     6,     6,     6,     6,     6,
       6,     6,     6,     7,    11,     7,     7,     7,     9,     9,
      10,    12,    12,     3,     2,     0,     1,     3,     4,     4,
       4,     0,     1,     1,     4,     4,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     1,     1,     1,     3,     3,
       8,     6,    10,     7,     7,     5,     6,     6,     3,     2,
       2,     3,     4,     5,     5,     5,     3,     4,     5,     5,
       5,     5,     2,     3,     3,     3,     5,     3,     3,     3,
       3,     3,     4,     5,     5,     5,     5,     3,     4,     5,
       5,     2,     2,     3,     3,     5,     6,     6,     3,     3,
       3,     6,     6,     5,     5,     2,     3,     3,     5,     6,
       3,     2,     2,     3,     2,     3,     2,     3,     3,     5,
       6,     2,     2,     2,     2,     1,     4,     4,     1,     2,
       2,     2,     2,     2,     2,     2,     3,     2,     3,     2,
       3,     1,     1,     1,     1,     1,     1,     0,     2,     0,
       2,     0,     1,     0,     0,     1,     1,     1,     1,     1,
       7,     8,     2,     6,     2,     6,     2,     3,     2,     1,
       1,     3,     3,     1,     4,     2,     1,     3,     3,     4,
       3,     3,     3,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     0,
       0,     2,     6,     7,     2,     1,     3,     1,     3,     1,
       1,     1,     2,     2,     1,     3,     0,     0,     2,     2,
       1,     3,     5,     0,     1,     1,     2,     2,     3,     2,
       3,     2,     3,     2,     3,     1,     2,     1,     2,     1,
       2,     1,     2,     1,     2,     1,     2,     1,     2,     1,
       2,     2,     3,     2,     2,     2,     2,     3,     3,     4,
       3,     2,     2,     2,     1,     1,     1,     1,     4,     2,
       3,     3,     2,     3,     2,     2,     2,     3,     3,     3,
       2,     3,     1,     3,     3,     1,     2,     2,     2,     2,
       9,     6,     1,     1,     1,     1,     2,     2,     3,     3,
       1,     2,     3,     3,     1,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     4,     2,     2,     2,
       2,     2,     4,     2,     2,     2,     2,     2,     4,     1,
       2,     2,     2,     3,     1,     1,     1,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     3,     3,     3,     3,
       3,     3,     1,     2,     2,     2,     3,     2,     3,     3,
       3,     3,     3,     3,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     3,     3,
       3,     2,     2,     2,     3,     3,     3,     2,     2,     2,
       2,     2,     2,     3,     3,     3,     2,     2,     2,     2,
       2,     2,     3,     3,     3,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     3,     3,     3,     4,     6,     2,
       1,     1,     1,     1,     1,     0,     5,     1,     6,     3,
       2,     4,     1,     2,     2,     2,     3,     3,     2,     2,
       2,     2,     2,     2,     3,     2,     2,     3,     1,     3,
       4,     2,     1,     2,     5,     6,     6,     2,     1,     2,
       2,     5,     6,     6
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,     0,     7,     8,     0,     0,     0,     0,
       0,   374,     0,     0,     0,     0,     0,     0,   403,     0,
       0,    23,     0,     0,     0,     0,     0,  1273,     0,     0,
       0,     0,  1204,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1204,    45,     0,     0,     0,     0,    51,     0,
       0,     0,    55,  1475,    57,     0,     0,     0,     0,     0,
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
       0,     0,     0,     0,     0,     0,     0,     0,  1204,     0,
     429,     0,     0,   435,     0,     0,     0,   439,     0,   441,
       0,   443,     0,     0,   626,   447,    20,     0,   633,    21,
     638,     0,     0,   657,   642,   643,   644,   645,   659,   647,
     648,   652,   649,     0,   651,   653,     0,     0,    22,     0,
      24,     0,     0,     0,    26,     0,     0,     0,    27,     0,
     675,     0,     0,     0,   680,     0,    28,     0,  1275,   142,
    1297,     0,  1274,  1289,  1293,  1287,     0,  1285,  1295,     0,
    1291,     0,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,   854,    31,     0,     0,     0,     0,
       0,     0,   855,    32,     0,    33,  1208,  1209,  1205,  1206,
    1207,     0,     0,   142,  1299,     0,   136,     0,     0,     0,
      35,     0,    37,     0,  1317,  1316,  1315,  1314,    39,     0,
       0,     0,     0,     0,   173,     0,    40,     0,  1335,     0,
    1332,    41,     0,     0,     0,     0,    44,     0,    43,    42,
       0,  1362,  1363,    47,     0,     0,     0,    48,     0,     0,
    1379,    49,     0,     0,     0,     0,     0,     0,    50,  1471,
    1470,  1474,  1473,  1472,    52,     0,    53,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    54,     0,     0,
    1477,    56,     0,     0,    58,     0,     0,     0,     0,   173,
      59,  1502,    60,     0,     0,    61,     1,     4,     5,   268,
       0,   260,     0,     0,   262,     0,   270,   263,   267,   278,
     279,   264,   280,     0,   266,     0,   289,   290,   287,   286,
       0,     0,   309,     0,   294,   302,   305,   304,   303,   301,
     293,   298,   299,   300,   292,     0,     0,     0,     0,     0,
       0,   297,    10,     0,     0,     0,     0,     0,     0,     0,
       0,   320,     0,     0,     0,   328,     0,     0,     0,   339,
       0,   349,   332,     0,   351,   334,   353,   335,   364,   336,
       0,     0,   337,     0,   370,   338,     0,    94,    95,    96,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   377,     0,     0,     0,     0,     0,   175,   180,   174,
     176,   179,   178,   177,     0,     0,   394,    69,    70,    71,
      72,    73,    65,    66,    67,    74,    68,     0,   402,   404,
       0,   460,   456,   452,   453,   457,   454,   459,   405,   463,
       0,   406,   356,   469,   473,   468,   359,   358,   357,     0,
       0,   407,   480,   409,     0,   408,   488,     0,   487,   410,
     503,   506,   493,   509,   494,   495,   496,   498,     0,   500,
     501,   505,   173,   411,     0,     0,   412,     0,     0,   173,
     413,   518,   173,   516,   414,   519,   416,   173,   520,   415,
       0,   173,     0,   417,   538,     0,   536,   554,     0,     0,
       0,   542,   534,     0,   544,   559,   547,   419,   565,   566,
     420,   421,     0,     0,   595,   596,   597,   424,   592,   593,
     594,   425,     0,   529,     0,   426,    84,   526,     0,   427,
     428,   585,   585,   567,   568,   585,   585,   432,     0,   579,
     573,   578,     0,   574,   575,   576,   577,     0,   431,   591,
     433,   434,   587,   436,     0,   588,   589,   590,   438,   603,
     598,   599,   601,   440,   609,   618,   620,   622,   608,   611,
     612,   624,   442,     0,     0,   630,   628,     0,   446,   173,
     632,   639,     0,   640,   658,   641,   660,   661,   662,   646,
     663,   665,   664,   666,   650,   654,   671,     0,     0,     0,
     672,     0,   667,   655,    25,  1373,  1374,  1375,  1376,  1377,
       0,  1368,  1369,  1370,  1371,     0,     0,     0,   677,   676,
       0,     0,     0,     0,    29,   142,  1298,     0,  1290,  1294,
    1288,  1286,  1296,     0,  1292,     0,   157,   150,   149,   147,
     153,   154,   151,   155,   148,   158,   144,   146,   156,   145,
     152,   143,  1279,  1277,  1276,  1281,  1283,   694,     0,     0,
       0,     0,   687,     0,     0,   688,     0,   689,     0,     0,
       0,     0,     0,     0,     0,   690,     0,   853,     0,   691,
       0,   692,     0,     0,     0,   693,   194,     0,     0,   696,
       0,     0,   697,     0,   858,   857,   856,     0,   861,     0,
       0,     0,     0,  1039,     0,     0,     0,   865,   869,   871,
       0,  1081,     0,     0,     0,     0,   976,     0,     0,     0,
    1011,     0,     0,     0,     0,     0,     0,     0,  1013,     0,
       0,     0,    34,     0,  1311,  1313,   136,     0,  1312,     0,
    1305,  1300,  1306,   139,   140,   138,   141,   137,  1301,     0,
    1303,  1304,  1367,    38,     0,     0,     0,     0,  1324,  1325,
       0,   173,     0,  1322,  1319,     0,     0,     0,   173,  1342,
    1345,  1343,  1344,  1336,  1337,  1338,  1339,     0,     0,     0,
      46,  1364,  1365,     0,  1384,  1386,  1385,  1381,  1382,  1380,
       0,     0,     0,     0,     0,     0,  1387,     0,  1391,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1388,  1402,     0,     0,     0,  1390,  1392,     0,     0,
       0,  1389,  1469,  1360,  1361,  1359,   241,     0,   252,   237,
       0,   254,   238,     0,   256,   239,  1357,  1358,  1356,   240,
     243,     0,     0,     0,   246,   242,   244,   245,     0,     0,
     236,     0,  1480,     0,     0,     0,  1485,  1498,     0,     0,
    1488,     0,     0,  1491,     0,     0,  1490,  1489,   181,  1508,
       0,  1507,  1503,   269,   265,     0,   274,     0,   271,     0,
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
       0,     0,   423,     0,   531,    88,    87,   525,     0,   586,
     570,   569,   571,   572,     0,     0,     0,     0,  1095,  1192,
    1097,  1096,     0,  1197,     0,  1175,     0,  1178,     0,     0,
    1199,  1201,     0,  1191,   430,   580,    84,   581,   582,   583,
       0,   600,   602,   619,   605,   621,   606,   623,   607,   613,
     616,   614,   610,   625,   604,     0,     0,   445,   631,   627,
     629,   181,   656,   668,   669,   670,   673,     0,     0,     0,
     686,   674,     0,     0,     0,  1280,  1278,  1282,  1284,   695,
       0,     0,     0,   194,   194,   188,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   191,
     191,   188,     0,     0,   188,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   739,   763,     0,     0,     0,   731,
       0,     0,     0,     0,   194,   188,     0,     0,   844,     0,
       0,     0,   195,   196,   847,     0,     0,     0,     0,   859,
     860,   173,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   920,     0,     0,     0,
       0,     0,   942,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   964,     0,     0,   969,   970,     0,     0,     0,
     991,   993,   992,     0,   995,     0,     0,  1002,  1004,  1005,
       0,  1040,     0,     0,     0,     0,   863,   864,  1089,  1087,
    1092,  1091,  1090,  1088,  1093,     0,   868,     0,     0,  1083,
    1082,   872,     0,  1086,     0,   873,   874,   875,   876,     0,
       0,     0,     0,     0,   978,     0,     0,   979,  1220,     0,
    1223,  1219,     0,     0,     0,   980,  1012,   981,  1238,  1243,
    1240,  1246,  1239,  1237,  1244,  1241,  1235,  1242,  1236,  1245,
       0,     0,   986,     0,     0,     0,     0,   987,  1255,  1259,
    1260,     0,  1257,   988,     0,  1261,   989,  1009,     0,     0,
       0,  1014,  1015,  1016,  1307,  1308,     0,  1310,  1302,  1323,
       0,     0,  1330,  1326,     0,     0,     0,  1321,  1320,  1334,
    1333,     0,     0,  1350,     0,     0,  1346,     0,  1354,     0,
       0,  1347,     0,  1383,   230,   230,     0,     0,     0,   230,
       0,  1416,     0,  1415,     0,     0,     0,     0,  1403,     0,
       0,     0,     0,  1407,     0,     0,     0,  1414,     0,     0,
       0,     0,     0,  1405,  1417,     0,     0,     0,  1404,   230,
     230,   230,  1394,  1393,  1395,     0,   253,   255,   257,   247,
       0,   250,   249,   248,     0,   258,     0,     0,    63,     0,
    1479,     0,  1486,   173,  1501,     0,  1492,  1493,     0,  1495,
    1496,     0,   182,   183,  1487,  1509,  1510,     0,   261,     0,
     275,     0,     0,     0,     0,   310,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   331,   330,     0,   340,
     342,     0,     0,     0,     0,     0,     0,   367,     0,   173,
       0,     0,     0,     0,     0,   173,     0,   392,     0,   391,
     462,   461,     0,     0,     0,   504,   173,     0,   181,   515,
     513,   517,   521,     0,     0,     0,   181,     0,   556,   540,
       0,   551,   553,   184,     0,     0,   422,     0,     0,    63,
       0,   530,    86,    85,     0,     0,  1110,     0,     0,     0,
       0,     0,     0,  1122,     0,     0,     0,  1172,     0,     0,
       0,  1141,  1142,     0,     0,     0,     0,     0,  1155,     0,
    1161,  1162,  1164,  1166,     0,  1171,  1183,  1184,  1185,     0,
    1187,     0,  1193,  1195,  1196,  1194,  1094,     0,  1174,     0,
    1173,  1109,     0,     0,  1179,     0,  1181,     0,  1180,  1202,
    1182,  1189,     0,     0,     0,   617,   615,   444,     0,     0,
    1378,  1372,   684,   685,     0,   682,   678,     0,   194,   194,
     194,   701,   702,   190,   189,     0,   194,   194,   194,     0,
     709,   708,   707,   194,     0,   719,   191,   194,   194,   194,
     192,   193,   194,   194,     0,   194,   194,     0,   191,     0,
     732,     0,   738,     0,   737,   736,   735,     0,     0,     0,
     762,     0,   761,     0,   734,   733,     0,     0,     0,     0,
     191,   191,   188,     0,     0,   188,     0,     0,     0,   194,
     194,   836,     0,   194,   194,     0,   845,   194,     0,     0,
     194,     0,     0,   220,   221,   222,   223,   224,   225,     0,
      92,    93,    91,   882,     0,     0,     0,     0,     0,  1033,
    1031,  1026,     0,  1036,  1020,  1037,  1023,  1035,  1029,  1018,
    1032,  1021,  1019,  1038,  1034,     0,     0,   896,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   930,     0,     0,     0,     0,
     941,   943,     0,     0,     0,   949,   948,     0,     0,     0,
     209,     0,     0,     0,   173,     0,   960,     0,     0,     0,
       0,   965,   966,   967,     0,     0,     0,     0,   974,   990,
     994,   996,   999,   998,     0,     0,     0,  1003,   881,  1041,
    1043,     0,  1042,   866,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1075,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     870,  1017,     0,     0,     0,     0,   977,     0,   173,  1216,
    1214,  1212,     0,     0,   173,  1218,   982,     0,     0,     0,
       0,  1254,     0,     0,  1262,  1007,  1008,     0,  1010,  1309,
    1329,  1331,  1328,  1327,  1318,     0,     0,     0,  1351,     0,
       0,  1355,  1366,   232,   233,   234,   235,   231,  1397,  1396,
       0,     0,     0,  1401,     0,     0,     0,  1400,     0,     0,
       0,  1399,  1398,   230,     0,     0,     0,  1406,     0,     0,
       0,  1413,     0,     0,     0,  1412,     0,     0,     0,  1411,
       0,     0,     0,  1410,     0,     0,     0,     0,     0,  1427,
       0,  1462,  1461,  1463,     0,     0,     0,  1409,     0,     0,
       0,  1408,  1422,  1421,  1423,  1419,  1418,  1420,  1465,  1464,
    1466,     0,   251,     0,     0,  1481,  1483,  1484,     0,  1499,
     173,  1494,  1497,     0,     0,   173,     0,     0,     0,   272,
       0,     0,     0,     0,   314,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   363,   362,     0,
       0,   354,   365,   173,   368,   372,     0,   383,   385,   384,
     382,   173,   390,     0,     0,     0,   181,   173,     0,     0,
       0,     0,   535,   549,   558,     0,   552,   186,   187,   185,
     545,     0,   561,     0,     0,   528,   533,    84,     0,     0,
       0,     0,     0,     0,   173,  1111,     0,     0,     0,  1116,
       0,   173,     0,  1123,  1124,  1125,     0,  1127,  1129,  1128,
    1130,  1131,     0,     0,     0,  1137,     0,  1143,  1144,     0,
       0,     0,  1150,  1148,  1149,     0,     0,     0,     0,  1156,
    1157,     0,     0,  1160,  1163,  1165,  1167,  1168,     0,     0,
    1186,  1188,     0,  1108,  1098,  1198,  1099,     0,     0,  1200,
    1190,   584,     0,     0,   636,   637,     0,   679,   683,     0,
     698,   699,   700,   194,   704,   705,   706,     0,     0,     0,
     713,   714,   188,     0,     0,     0,   840,     0,   194,   720,
     721,   722,   723,   725,   191,   728,   729,     0,   194,     0,
       0,     0,   191,   191,   188,     0,     0,     0,     0,     0,
       0,     0,   191,   191,   188,     0,     0,   188,     0,     0,
       0,     0,   191,   191,   188,     0,     0,     0,     0,   760,
       0,   764,     0,     0,     0,     0,     0,   191,   191,   188,
       0,     0,   188,     0,     0,     0,     0,     0,   191,   191,
     188,     0,     0,   188,     0,   191,   740,   741,   742,   743,
     745,     0,   748,   749,     0,   191,     0,     0,   834,   835,
     194,   838,   839,   846,   848,     0,   194,   842,     0,     0,
     879,   173,   883,     0,     0,     0,     0,     0,     0,     0,
    1025,  1022,  1028,  1027,  1024,  1030,     0,     0,     0,   197,
     199,   208,   204,   201,   202,   198,   200,   205,   203,   207,
     206,     0,     0,     0,   173,   903,   902,   904,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   975,   921,   922,   923,     0,   927,   924,   926,     0,
       0,   932,   931,   933,     0,     0,     0,     0,     0,     0,
       0,   173,   173,   947,   957,   215,   211,   216,   210,   213,
     212,   217,   214,   955,   956,   173,     0,     0,   959,   961,
     173,   173,     0,   968,   971,   972,   173,   173,   997,  1001,
     880,  1044,   867,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1076,  1203,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1074,     0,     0,     0,     0,     0,   877,   878,
     173,   181,  1217,     0,     0,  1221,  1222,     0,     0,   984,
       0,   173,     0,  1256,  1258,  1006,     0,  1348,  1349,  1352,
    1353,   230,   230,   230,   230,   230,   230,   230,   230,   230,
    1467,  1425,  1424,  1426,  1459,  1458,  1460,  1456,  1455,  1457,
    1450,  1449,  1451,  1447,  1446,  1448,  1429,  1428,  1432,  1431,
    1433,  1430,  1441,  1440,  1442,  1438,  1437,  1439,     0,     0,
    1476,     0,  1500,     0,   173,     0,  1504,     0,     0,   276,
       0,   273,     0,     0,     0,     0,     0,   322,     0,     0,
       0,     0,     0,     0,   329,     0,     0,     0,   173,     0,
     369,     0,     0,   375,   167,   160,     0,   483,     0,   511,
     181,   184,     0,     0,   524,     0,   562,   563,     0,   527,
       0,     0,     0,     0,     0,     0,   173,  1112,   184,   184,
     184,   173,  1117,   184,   181,   184,   184,   173,  1132,   184,
     184,   184,   173,  1138,   184,   184,   173,     0,   173,   184,
     173,   184,   184,   173,   184,   173,     0,  1176,  1177,     0,
       0,   635,     0,   703,   710,   711,   712,     0,   716,   717,
     718,   194,   724,   194,   191,   730,   751,   752,   753,   754,
     755,     0,   757,   758,   191,   191,   814,   815,   816,   817,
     819,     0,   822,   823,     0,   191,   825,   826,   827,   828,
     829,     0,   831,   832,   191,     0,     0,     0,   191,   191,
     188,     0,     0,     0,     0,     0,     0,   191,   191,   188,
       0,     0,     0,     0,     0,     0,   191,   191,   188,     0,
       0,     0,   191,   194,   194,   194,   194,   194,     0,   194,
     194,     0,   191,   191,   194,   194,   194,   194,   194,     0,
     194,   194,     0,   191,   744,   191,     0,   750,     0,     0,
     837,   194,   849,   194,     0,   884,   184,     0,     0,   184,
       0,     0,     0,   894,   184,   897,   898,   899,   184,   901,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   925,   928,   929,     0,   184,     0,     0,
       0,   944,   945,     0,     0,   181,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1247,  1073,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     173,     0,     0,    89,     0,     0,  1084,  1085,   181,     0,
       0,     0,  1224,   983,   985,   181,   173,  1341,  1453,  1452,
    1454,  1444,  1443,  1445,  1435,  1434,  1436,  1468,     0,  1478,
    1511,     0,     0,  1506,  1505,   277,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   318,     0,     0,     0,     0,
     355,   366,   373,   184,   484,   489,   512,   514,     0,   522,
     557,   173,     0,     0,     0,     0,     0,     0,   173,  1105,
    1113,  1115,  1114,  1118,  1119,  1120,  1121,  1126,  1133,  1134,
    1135,  1136,  1139,  1140,  1145,   181,   184,   181,  1153,   181,
    1154,  1158,   181,  1169,   181,   173,     0,   173,     0,   634,
       0,   715,   841,   726,   194,   191,   759,   818,   191,     0,
     824,   191,   833,   194,   194,   194,   194,   194,     0,   194,
     194,   191,   194,   194,   194,   194,   194,     0,   194,   194,
     191,   194,   194,   194,   194,   194,     0,   194,   194,   191,
     194,   774,   775,   776,   777,   779,   191,   782,   783,     0,
     194,   194,   803,   804,   805,   806,   808,   191,   811,   812,
       0,   194,   746,   191,   851,   852,   850,   843,   173,   886,
       0,   184,   888,     0,   173,     0,   895,   900,   173,     0,
     909,   910,   911,   912,   916,   917,   913,   914,   915,     0,
       0,   184,   936,     0,   173,     0,     0,   950,     0,   184,
       0,     0,   184,   184,     0,  1000,     0,   218,   218,     0,
       0,   218,     0,   218,  1203,     0,     0,     0,     0,     0,
       0,     0,     0,  1248,  1226,     0,  1233,  1234,     0,   218,
     218,     0,     0,     0,     0,     0,  1203,     0,     0,     0,
    1203,     0,  1077,     0,     0,     0,  1203,    90,     0,   218,
       0,  1250,   173,   173,     0,   181,     0,   259,  1513,  1512,
       0,     0,   281,     0,     0,     0,     0,     0,   326,     0,
       0,     0,     0,     0,   376,   523,     0,   395,     0,  1101,
       0,   226,     0,  1106,  1146,  1147,  1151,  1152,  1159,  1170,
    1107,   437,     0,   395,     0,   727,   756,   820,   191,   830,
     765,   766,   767,   768,   769,   191,   771,   772,   194,   794,
     795,   796,   797,   798,   191,   800,   801,   194,   785,   786,
     787,   788,   789,   191,   791,   792,   194,   778,   194,   191,
     784,   807,   194,   191,   813,   747,     0,   184,   889,     0,
       0,     0,     0,     0,   918,   919,   934,     0,     0,     0,
     946,   951,     0,   953,     0,   962,   963,   954,   184,     0,
     219,  1203,  1203,    89,     0,  1203,     0,  1203,  1045,   173,
       0,     0,     0,     0,     0,     0,     0,  1225,     0,     0,
    1203,  1203,    89,     0,     0,     0,  1203,  1203,  1049,  1203,
       0,     0,  1050,  1203,  1080,  1078,  1079,  1054,  1203,  1203,
    1250,  1266,     0,  1215,  1213,  1252,     0,     0,     0,     0,
     283,   316,   317,     0,     0,     0,   315,   343,   344,     0,
     395,   396,   398,   397,   448,     0,     0,   227,   229,   228,
    1103,  1104,   395,   450,     0,   821,   194,   773,   194,   802,
     194,   793,   780,   194,   809,   194,     0,   885,   184,   184,
       0,   184,     0,   184,   184,     0,   952,   184,     0,  1203,
    1060,  1056,  1203,     0,  1061,     0,  1055,  1203,     0,  1228,
       0,  1231,  1271,  1232,  1230,  1227,     0,  1058,  1057,  1203,
       0,     0,  1203,  1062,  1052,  1048,  1203,   173,  1051,  1053,
    1059,  1266,  1210,     0,     0,  1251,  1264,  1253,  1340,     0,
       0,   324,   325,   323,   356,   359,   357,     0,     0,   449,
    1100,   173,   451,   681,   770,   799,   790,   781,   810,   184,
     887,   893,     0,   908,   905,   935,   940,     0,   958,     0,
    1067,  1047,    89,     0,  1065,     0,  1229,     0,  1046,    89,
       0,  1063,  1066,     0,  1211,  1268,  1270,     0,  1263,     0,
       0,     0,     0,     0,     0,   226,     0,   890,   173,   906,
     937,   973,  1203,     0,  1272,     0,  1203,     0,   184,  1269,
    1265,   282,     0,     0,     0,     0,     0,  1102,   862,   173,
     891,   907,   173,   938,  1069,     0,  1203,  1068,     0,     0,
     284,   348,     0,   347,     0,   892,   939,    89,  1070,    89,
    1203,   346,   345,  1203,  1203,  1064,  1072,  1071
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    59,  1722,   184,   166,  1117,  2936,  2937,   501,   502,
     503,   504,   167,   168,   169,   858,   762,   102,   997,   524,
    1484,  2030,  1645,  1662,  1244,  2251,  2303,  3051,  1719,  3120,
    1898,   397,   955,  1462,   939,   942,   945,   960,    69,   421,
     427,   431,   434,    75,   438,    82,   454,   450,   444,   461,
      92,   471,   103,  1508,   112,   479,   482,   485,   487,   560,
    1067,  1999,   489,   492,   495,   119,   511,   170,   172,  3114,
     188,   191,   236,  1112,  1167,   548,  1055,   551,   561,  1059,
    1064,   563,   565,  1070,   569,  1072,   583,  1077,  1079,   586,
     590,   594,   596,   599,   603,   639,   635,  1561,   617,  1098,
    1103,  1095,  1549,  1109,   620,   647,   658,  1120,   663,   668,
     660,   631,   627,   673,   682,  1162,  1626,  1154,  1156,  1158,
    1164,   688,  1169,   239,   690,  2106,   258,   693,   695,   699,
     704,   713,   276,  1636,   728,   303,   772,  1650,   777,   785,
    1229,  1670,  1224,  2169,  1682,  1680,  2171,  1225,  1672,  1674,
     791,   775,   802,   795,   799,   789,   305,   313,   315,   842,
    1317,  1745,  1306,  1850,  2334,  2352,  1321,  1325,  1315,  1144,
    1606,  1610,  1618,  1620,  2673,   321,  1334,  1337,  1345,  2913,
    2914,  2915,  2674,  3091,  3092,  1367,  1373,  1376,  3185,  3186,
    3182,  3183,  3235,  2916,  2917,   292,   330,   338,   346,   873,
     868,   351,   356,   358,   883,   890,  1406,  1411,   949,   936,
     363,   367,   332,   268,   264,   371,   897,   378,   931,   906,
     921,   922,  1448,  1443,  1917,  1433,  1939,  1911,  1951,  1947,
    1907,  1933,  1929,  1903,  1925,  1921,  1437,   926,   908,   384,
     385,   401,  1470,   404,   410,   973,   976,   970,   412,   415,
     981
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -2882
static const yytype_int16 yypact[] =
{
    5439,    81,   169,   201, -2882, -2882,   840,  -199,   548,  1615,
     553,   656,  1811,   137,   392,    42,  1224,   862,  5662,  1008,
    3113, -2882,    25,     9,   191,  1205,   185,  1018,   543,   -41,
     138,   257,   145,   931,   -55,   330,  1134,  3254,   209,   994,
     344,   463,   145, -2882,   211,   264,    69,    94, -2882,   567,
     510,  1428, -2882,   675, -2882,    44,  2211,   337,    92,   627,
     238,   917,   306,   635,   648,   100,   703,    -2,   891, -2882,
   -2882, -2882,   271,   962,  1359, -2882,   448,    41,   392,   530,
     660,   752, -2882,   731,  1359, -2882, -2882,  1359,  1359,   823,
     754,  1359, -2882, -2882,  1359, -2882, -2882,  1359, -2882, -2882,
   -2882, -2882, -2882, -2882,   -84,   102,   757,   740,   796,   806,
     134,   479, -2882,  1359,  1643,  1359,  1359,   814,  1359, -2882,
   -2882, -2882,   630, -2882, -2882, -2882, -2882,  4962, -2882, -2882,
   -2882, -2882, -2882, -2882,  1359, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882,  1549, -2882,  1359,
   -2882,   876, -2882, -2882,   392,   392,   392,   392,   392,   392,
     392,   392,   392,   392, -2882, -2882, -2882, -2882, -2882,   737,
     914, -2882,   866,  1498,   657,   276,   664,   760,  1379,  4006,
     829,  5022,  3487,   943,  4962,  3192, -2882,   540,  -115,   916,
    1009,   927,   267,   350,  1180,   744,  1031,   438,   145,   930,
   -2882,   702,  1004, -2882,   819,   775,   358, -2882,   338, -2882,
      18, -2882,   516,  1022,   621, -2882, -2882,  4929, -2882, -2882,
   -2882,  1033,  1041,  1090, -2882, -2882, -2882, -2882,   104, -2882,
   -2882, -2882, -2882,  1234, -2882, -2882,  4929,  4221, -2882,  1135,
   -2882,    26,  4929,  1147, -2882,   269,  4929,  1152, -2882,    83,
   -2882,  1155,  1166,   178, -2882,  1359, -2882,  1175,  1541,  2311,
   -2882,  1159, -2882, -2882, -2882, -2882,  1179, -2882, -2882,  1359,
   -2882,   392, -2882,  1189,    78,   402,  1191,   571,   476,  1193,
      45,   119,   541, -2882, -2882, -2882,  1230,  1233,   392,   392,
    1359,  1359, -2882, -2882,  1239, -2882, -2882, -2882, -2882, -2882,
   -2882,  1053,  1221,  2311, -2882,  1246,    34,  1359,  4929,  1359,
   -2882,  4929, -2882,  1250, -2882, -2882, -2882, -2882, -2882,  1359,
    1520,   392,  1748,  1359,  1549,  1359, -2882,  1257, -2882,  5731,
   -2882, -2882,  1127,  1269,  1280,  1359, -2882,  1283, -2882, -2882,
     -45, -2882, -2882, -2882,  1285,  4929,  1301, -2882,  1562,  1359,
    1104, -2882,  1089,  1182,  2185,   545,  1318,   596, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882,  1321, -2882,   750,   174,   288,
     314,   721,  1359,   241,  1327,  1359,   215, -2882,  1359,    -5,
    1338, -2882,  1359,  1359, -2882,   187,    38,    52,  1340,  1549,
   -2882, -2882, -2882,  1214,  1359, -2882, -2882, -2882, -2882, -2882,
    1359, -2882,  1346,  1377, -2882,  1359,  1424, -2882, -2882, -2882,
   -2882, -2882, -2882,  1359, -2882,   392, -2882,  1359, -2882, -2882,
     625,   625, -2882,  1391, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882,  1181,  1359,  1359,  1405,  1408,
    1416, -2882, -2882,  1359,  1359,  1359,  1359,  1359,  1359,  1422,
    1359, -2882,  1432,  1359,  1359, -2882,  1449,  1458,  1466, -2882,
    1471, -2882, -2882,  1473,  1478, -2882,  1261, -2882,  1480, -2882,
    4929,  1455, -2882,   696, -2882, -2882,  1359, -2882, -2882, -2882,
    1359,  1491,  1493,  1493,  4929,  1359,  1359,  1359,  1359,  1359,
    1359, -2882,  1359,  4962,  1643,  1359,  1359, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882,  1643,  1359, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882,  1506, -2882, -2882,
    1208,    49, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
    1120, -2882,   -43, -2882, -2882, -2882,  1326, -2882,    70,   634,
     634, -2882, -2882, -2882,  1534, -2882, -2882,  1567, -2882, -2882,
     143,  -130, -2882,  1381, -2882, -2882, -2882, -2882,  1394, -2882,
    1599, -2882,  1549, -2882,  1359,  1359, -2882,  4929,  4929,  1549,
   -2882, -2882,  1549, -2882, -2882, -2882, -2882,  1549, -2882, -2882,
    4929,  1549,  1359, -2882, -2882,  4929, -2882,  1607,    76,  1390,
      21, -2882, -2882,  1399,  4929,   181, -2882, -2882, -2882, -2882,
   -2882, -2882,  1621,  1625, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882,  1636, -2882,  1425, -2882,   -81, -2882,  1359, -2882,
   -2882,  1650,  1650, -2882, -2882,  1650,  1650, -2882,  1209, -2882,
    1652, -2882,  1435,  1653,  1659, -2882, -2882,  1661, -2882, -2882,
   -2882, -2882, -2882, -2882,   516, -2882, -2882, -2882, -2882, -2882,
   -2882,  1454,  1464, -2882, -2882,  1598,  1617,  1618, -2882, -2882,
      68,  1407, -2882,  1359,  1681,  1438, -2882,  5731, -2882,  1549,
   -2882, -2882,  1691, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882,  4929,  4929,  4929,
   -2882,  4929, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
    1697, -2882, -2882, -2882, -2882,  1699,  1706,   392, -2882, -2882,
    1707,  1711,  1481,  1359, -2882,  2311, -2882,  1722, -2882, -2882,
   -2882, -2882, -2882,  1359, -2882,   392, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882,  1724,   582,  1646,
    1647,  1649, -2882,  1726,  5731, -2882,  1728, -2882,   611,  1651,
      50,   513,  5663,   669,  1740, -2882,  1745, -2882,  1746, -2882,
      95, -2882,  1754,  5731,  1755, -2882,  1013,  5731,  1758, -2882,
    1759,  5731, -2882,  1761, -2882, -2882, -2882,  1359, -2882,  5731,
    4617,  1933,  1446,   642,  1763,   318,  1662, -2882, -2882, -2882,
    1767,    47,   889,  1768,  1777,     7,  1359,   532,   878,   615,
    4929,   392,  2386,   901,    56,   111,   325,    28, -2882,  1757,
    1770,  1779, -2882,  1783, -2882, -2882,  1114,  1359, -2882,   392,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,  1359,
   -2882, -2882, -2882, -2882,  1359,  1359,  1359,  1359, -2882, -2882,
    1359,  1549,  1359, -2882,  1359,  1643,  1359,  1785,  1549, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882,  1787,   491,   492,
   -2882, -2882, -2882,  1788, -2882, -2882, -2882, -2882,  1687, -2882,
    1789,  1791,  1708,  1709,  1710,  1802, -2882,  1803, -2882,  1805,
    1712,  1806,   682,   692,   638,   706,   650,   779,   686,  1810,
     782, -2882, -2882,  1814,  1815,  1812, -2882, -2882,  1816,  1818,
    1822, -2882,  1828, -2882, -2882, -2882, -2882,  1832, -2882, -2882,
    1841, -2882, -2882,  1843, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882,  1359,   452,  1359, -2882, -2882, -2882, -2882,  1359,  1359,
   -2882,  1359,  1359,  1469,  1359,  1359, -2882,  5731,  1792,  1829,
   -2882,  1488,  1849, -2882,  1544,  1853, -2882, -2882,   -46,  1359,
    1359, -2882,  1850, -2882, -2882,  1861,  1558,  1359,  1857,  1005,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882,  1870,  1876,  1359,  1359,  1359,
    1359,  1359,  1877,  1359,  1880,  1359,  1172,  1883,  1878,   219,
    1885, -2882, -2882,   392,  1888,  1891,  1549,  1892,  4929,  1894,
   -2882, -2882, -2882, -2882, -2882, -2882,  1549, -2882, -2882,  1359,
    1359,  1359,  4929,  1359,  1643,  1359, -2882,  1359, -2882, -2882,
   -2882, -2882, -2882,  1896,  1898, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,   829,
   -2882,  1359, -2882, -2882,  1895, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882,  4929,  1359,  1549,  1549,   -46,   -46,   -46,
    1549,  1643,  1359,  1549, -2882, -2882, -2882,  1359, -2882,   -81,
    1718,  1901,  1903, -2882, -2882,  1549, -2882,  1730,  1731, -2882,
    1906,  1907, -2882,  1909,  1564,  1855,  1873, -2882,  1359, -2882,
   -2882, -2882, -2882, -2882,  4869,   429,  1596,   805, -2882, -2882,
   -2882, -2882,  1359,   118,  1442, -2882,  1620, -2882,  2386,  1622,
     691,  1588,   109, -2882, -2882, -2882,   -81, -2882, -2882, -2882,
    1359, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
    1600, -2882, -2882, -2882, -2882,  1359,  1915, -2882, -2882, -2882,
   -2882,   -46, -2882, -2882, -2882, -2882, -2882,  1920,  1921,  5096,
   -2882, -2882,  1923,  1924,  1359, -2882, -2882, -2882, -2882, -2882,
    1925,  1926,  1931,   375,   375,   -69,  1934,  1935,  1932,  1936,
    1936,  1936,  1939,  1940,  1629,  1635,  1942,  1943,  1944,    60,
      60,   -69,  1946,  1947,   -69,  1948,  1949,  1950,  1951,  1950,
    1951,  5702,  1952,  1957, -2882, -2882,  1950,  1951,   874, -2882,
    1959,  1960,  1962,  1963,   375,   -69,  1965,  1967, -2882,  1971,
    1974,  1979, -2882, -2882, -2882,  1982,  1980,  1987,  1989, -2882,
   -2882,  1549,  1160,  1733,  1654,  1721,  1723,  1882,  2773,  1727,
    1991,    24,    51,  1884,  1111,  1998,  1614,  1966,  1732,  1734,
    1897,  2007,  1772,   565,   184,   -51,   562,  4929,  2386,  1972,
     605,  1738,  1781,  2019,    59, -2882, -2882,   770,  2021,  2022,
   -2882, -2882, -2882,  2024,  1793,   186,  2386,  1794, -2882, -2882,
    1973, -2882,   392,  2030,  2033,  1359, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882,    22, -2882,  1605,  2034, -2882,
   -2882, -2882,  1359, -2882,  1359, -2882, -2882, -2882, -2882,  1359,
    1359,  1359,   318,  4929, -2882,  2038,  1571, -2882, -2882,  1359,
   -2882, -2882,  1359,  4929,  1359, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
     392,  1359, -2882,  1359,   318,  2040,  2041, -2882, -2882, -2882,
   -2882,  1359,  1359, -2882,   392, -2882, -2882, -2882,  1088,  2042,
    2043, -2882, -2882, -2882, -2882, -2882,  1359, -2882, -2882, -2882,
    1359,  1359, -2882, -2882,  1643,  1359,  1359, -2882, -2882, -2882,
   -2882,  2035,  1359, -2882,  1359,  1927, -2882,  1359, -2882,  1359,
    1928, -2882,  2049, -2882,  1393,  1393,   789,   885,   968,  1393,
    2050, -2882,   995, -2882,  1019,  1082,  1091,  1097, -2882,  2051,
    2052,  1107,  2054, -2882,  2055,  2056,  2059, -2882,  1108,  1116,
    2060,  2061,  2065, -2882, -2882,  2066,  2067,  2069, -2882,  1393,
    1393,  1393, -2882, -2882, -2882,  1359, -2882, -2882, -2882, -2882,
    1359, -2882, -2882, -2882,  1359, -2882,  1359,  1359,   909,  4929,
   -2882,  1359, -2882,  1549, -2882,  5731, -2882, -2882,  2070, -2882,
   -2882,  2071, -2882, -2882, -2882, -2882,  2048,  1748, -2882,  1359,
    2053,  1359,  1359,  1359,  1376, -2882,  2074,  1359,  1359,  2075,
    1359,  1359,  2076,  1359,  2077,  1359, -2882, -2882,  1172, -2882,
   -2882,  2078,  2080,   126,  2081,   392,   392, -2882,  4929,  1549,
    2083,  1359,  2084,  2085,  2086,  1549,  4929, -2882,  1359, -2882,
   -2882, -2882,  1359,  1359,  1359, -2882,  1549,  4929,   -46, -2882,
   -2882, -2882, -2882,  1643,  1359,  2087,   -46,  1359,   590, -2882,
    2088, -2882, -2882,  1272,  3036,  1359, -2882,  1359,  2092,  2097,
    1359, -2882, -2882, -2882,  2094,  1358,  4962,  1780,  1796,  1800,
      72,  4929,  1830, -2882,   376,    54,    77, -2882,  1831,  1862,
     107, -2882, -2882,  1126,  1900,  1002,  1820,   -59,  2386,   932,
   -2882,  2098,  1852, -2882,  1262, -2882, -2882, -2882, -2882,  2386,
    1865,     5, -2882, -2882, -2882, -2882, -2882,  1359, -2882,  1359,
   -2882, -2882,  1359,  1359, -2882,  1359, -2882,  1359, -2882, -2882,
   -2882, -2882,  1910,  2134,  1359, -2882, -2882, -2882,  1359,   149,
   -2882, -2882, -2882, -2882,  2135,  2136, -2882,  1359,   375,   375,
     375, -2882, -2882, -2882, -2882,  2139,   375,   375,   375,   768,
   -2882, -2882, -2882,   375,  2142, -2882,    60,   375,   375,   375,
   -2882, -2882,   375,   375,  2140,   375,   375,  2144,    60,   928,
   -2882,   985, -2882,  1061, -2882, -2882, -2882,  2146,  2147,  2149,
   -2882,  1042, -2882,  1232, -2882, -2882,  1844,  2151,  2153,  2154,
      60,    60,   -69,  2156,  2157,   -69,  2158,  2160,  2161,   375,
     375, -2882,  2162,   375,   375,  2163, -2882,   375,  2186,  2193,
     375,  2195,  2196, -2882, -2882, -2882, -2882, -2882, -2882,   392,
   -2882, -2882, -2882,  4962,  1634,  1359,  1678,  1595,     2, -2882,
   -2882, -2882,   948, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882,  2198,  1359, -2882,   392,  1555,
    2200,  1359,  4929,   392,   392,  2201,  1751,  1893,  1941,   263,
     268,  1945,   423,  1851,  1854,  2209,  2210,  2212,  2213,  2773,
    2214,  2216,  2219,  1869,  1871,  1575,  2224,  1359,  1714,  1773,
   -2882, -2882,   392,  1555,  4929, -2882, -2882,  4929,  1359,  2203,
      82,  2225,  4929,  1359,  1549,   392, -2882,  2227,  4929,  4929,
    1359, -2882, -2882, -2882,   392,   392,  1555,  4929, -2882, -2882,
   -2882, -2882, -2882, -2882,  4929,  1359,   392, -2882,  2228, -2882,
   -2882,  1359, -2882, -2882,  2230,  1359,  1902,   217,  1359,  1970,
    1359,   310,  1359,  2232,  1359,  1977,  1978,  1359,  1359,  1359,
    1983,  1359,  1304,  1359,  1359,  1313,    36,  1359,  1359,  1984,
   -2882, -2882,  1359,  1359,  1359,  1359, -2882,  4929,  1549,  2237,
    2241,  2242,  1359,  1359,  1549, -2882,  1359,  1359,  1359,  4929,
     318, -2882,  1359,  1359, -2882, -2882, -2882,  2243, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882,  2245,  1359,  1359, -2882,  1359,
    1359, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
    2247,  2248,  2246, -2882,  2249,  2250,  2252, -2882,  2261,  2262,
    2264, -2882, -2882,  1393,  2265,  2266,  2268, -2882,  2269,  2270,
    2272, -2882,  2274,  2277,  2273, -2882,  2279,  2280,  2282, -2882,
    2283,  2284,  2286, -2882,  2287,  2288,  2289,  2290,  2292, -2882,
    2293, -2882, -2882, -2882,  2294,  2295,  2297, -2882,  2300,  2301,
    2298, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882,  1359, -2882,  1359,  1359, -2882, -2882, -2882,  1359, -2882,
    1549, -2882, -2882,  1748,  1359,  1549,  1359,  1359,  1359, -2882,
    1359,  1359,  2302,  1359, -2882,  1359,  1359,  2304,  1359,  1359,
    2305,  1359,  2306,  1359,  1172,  2308,  2309, -2882, -2882,  2312,
    4929, -2882,  2313,  1549, -2882,  2315,  1359, -2882, -2882, -2882,
   -2882,  1549, -2882,  1702,  1359,  1702,   -46,  1549,  4929,  1359,
    1359,  2326, -2882, -2882, -2882,  1359, -2882, -2882, -2882, -2882,
   -2882,  4929, -2882,  4929,  1359, -2882, -2882,   -81,  2310,  2335,
    2339,  2342,  2344,  3334,  1549, -2882,  4929,  4929,  4929,  4962,
    4929,  1549,  4929, -2882, -2882, -2882,  4929, -2882, -2882, -2882,
   -2882,  4962,  4929,  4929,  4929,  4962,  4929, -2882, -2882,  4929,
    4929,  1359, -2882, -2882, -2882,  4929,  4929,  4929,  4929, -2882,
   -2882,  4929,  4929, -2882, -2882, -2882, -2882, -2882,  4929,  4929,
   -2882, -2882,  2145, -2882, -2882, -2882, -2882,  1359,  1359, -2882,
   -2882, -2882,  2349,  1359, -2882, -2882,  2350, -2882, -2882,  1359,
   -2882, -2882, -2882,   375, -2882, -2882, -2882,  2351,  2352,  2355,
   -2882, -2882,   -69,  2357,  2362,  2363, -2882,  2364,   375, -2882,
   -2882, -2882, -2882, -2882,    60, -2882, -2882,  2366,   375,  2367,
    2368,  2370,    60,    60,   -69,  2372,  2373,  2375,  1976,  2376,
    2377,  2381,    60,    60,   -69,  2374,  2383,   -69,  2384,  2385,
    2389,  2390,    60,    60,   -69,  2392,  2393,  2394,  1129, -2882,
    1198, -2882,  1206,  2082,  2395,  2396,  2397,    60,    60,   -69,
    2407,  2408,   -69,  2409,  2102,  2410,  2412,  2414,    60,    60,
     -69,  2422,  2424,   -69,  2425,    60, -2882, -2882, -2882, -2882,
   -2882,  2427, -2882, -2882,  2430,    60,  2433,  2438, -2882, -2882,
     375, -2882, -2882, -2882, -2882,  2439,   375, -2882,  2440,  2441,
   -2882,  1549, -2882,  4929,  1359,  1359,  4929,  1359,  2443,  1733,
   -2882, -2882, -2882, -2882, -2882, -2882,  2444,  4929,   392, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882,  1555,  2445,  4929,  1549, -2882, -2882, -2882,  2446,  1733,
    1359,  1359,  1359,  1359,  1359,  1359,  1359,  1359,  1359,  2448,
    2450, -2882, -2882, -2882, -2882,  2451, -2882, -2882, -2882,  2453,
    2454, -2882, -2882, -2882,  1359,  4929,  1359,  2459,  1733,   392,
    1555,  1549,  1549, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882,  1549,  1359,  1643, -2882, -2882,
    1549,  1549,  1359, -2882, -2882, -2882,  1549,  1549, -2882, -2882,
   -2882, -2882, -2882,  1359,  1359,  1359,  1359,  1359,  1359,  1359,
    1359,  1359,  1359, -2882, -2882,  1359,  1359,  1359,  1359,  1359,
    1359,  1359,  1359,  2002,  1359,  1359,  1359,  2015,  1359,  2388,
    2460,  1359, -2882,  1359,  1359,  1359,  2463,  2465, -2882, -2882,
    1549,   -46, -2882,  2466,  2469, -2882, -2882,  1643,  1359, -2882,
    2471,  1549,  4929, -2882, -2882, -2882,  2472, -2882, -2882, -2882,
   -2882,  1393,  1393,  1393,  1393,  1393,  1393,  1393,  1393,  1393,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,  1733,  1359,
   -2882,  1359, -2882,  1359,  1549,  1359, -2882,  1643,  1359, -2882,
    1359, -2882,  2360,  2474,  2475,  1359,  1359, -2882,  1359,  1359,
    2476,  1359,  2478,  1359, -2882,  2480,  2481,  2483,  1549,  2486,
   -2882,  2488,  4929, -2882, -2882, -2882,  1359, -2882,  1359, -2882,
     -46,  1272,  1359,  2491, -2882,  1359, -2882, -2882,  4962, -2882,
    2492,  2495,  2498,  2499,  2502,  4929,  1549, -2882,  1272,  1272,
    1272,  1549, -2882,  1272,   -46,  1272,  1272,  1549, -2882,  1272,
    1272,  1272,  1549, -2882,  1272,  1272,  1549,  4929,  1549,  1272,
    1549,  1272,  1272,  1549,  1272,  1549,  4929, -2882, -2882,  2489,
    4962,  2503,  1359, -2882, -2882, -2882, -2882,  2497, -2882, -2882,
   -2882,   375, -2882,   375,    60, -2882, -2882, -2882, -2882, -2882,
   -2882,  2509, -2882, -2882,    60,    60, -2882, -2882, -2882, -2882,
   -2882,  2511, -2882, -2882,  2512,    60, -2882, -2882, -2882, -2882,
   -2882,  2513, -2882, -2882,    60,  2516,  2517,  2518,    60,    60,
     -69,  2514,  2520,  2521,  2525,  2526,  2528,    60,    60,   -69,
    2532,  2533,  2534,  2536,  2537,  2538,    60,    60,   -69,  2540,
    2541,  2542,    60,   375,   375,   375,   375,   375,  2544,   375,
     375,  2545,    60,    60,   375,   375,   375,   375,   375,  2546,
     375,   375,  2548,    60, -2882,    60,  2549, -2882,  2551,  2552,
   -2882,   375, -2882,   375,  5731, -2882,  1272,  2553,  4929,  1272,
    1359,  4929,  2554, -2882,  1272, -2882, -2882, -2882,  1272, -2882,
    4929,  2555,  1359,  1359,  1359,  1359,  1359,  1359,  1359,  1359,
    1359,  1359,  1359, -2882, -2882, -2882,  4929,  1272,  1359,  4929,
    2557, -2882, -2882,  1643,  1643,   -46,  4929,  1643,  1643,  4929,
    4929,  1643,  1643,  1359,  1359,  1359,  1359,  1359,  1359,  1733,
    1359,  1359,  1359,  4393, -2882,  1733,  1359,  1359,  1359,  1359,
    1733,  1359,  1359,  2558,  1359,  1359,  1359,  2562,  1359,  1359,
    1549,  1359,  2036,  1733,  1359,  1359, -2882, -2882,   -46,   392,
    4929,  4929, -2882, -2882, -2882,   -46,  1549,  2564, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,  1359, -2882,
   -2882,  1643,  1359, -2882, -2882, -2882,  1452,  2593,  2594,  2596,
    2597,  1359,  1359,  2599,  1359, -2882,  2600,  2601,  2602,  1702,
   -2882, -2882, -2882,  1272, -2882, -2882, -2882, -2882,  2603, -2882,
   -2882,  1549,  2605,  2606,  2608,  2609,  4929,  2610,  1549, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882,   -46,  1272,   -46, -2882,   -46,
   -2882, -2882,   -46, -2882,   -46,  1549,  2611,  1549,  2615, -2882,
    1359, -2882, -2882, -2882,   375,    60, -2882, -2882,    60,  2616,
   -2882,    60, -2882,   375,   375,   375,   375,   375,  2617,   375,
     375,    60,   375,   375,   375,   375,   375,  2618,   375,   375,
      60,   375,   375,   375,   375,   375,  2619,   375,   375,    60,
     375, -2882, -2882, -2882, -2882, -2882,    60, -2882, -2882,  2621,
     375,   375, -2882, -2882, -2882, -2882, -2882,    60, -2882, -2882,
    2622,   375, -2882,    60, -2882, -2882, -2882, -2882,  1549, -2882,
    4929,  1272, -2882,  2624,  1549,  1359, -2882, -2882,  1549,  1359,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,  1359,
    1359,  1272, -2882,  2638,  1549,  1359,  1643, -2882,    23,  1272,
    1359,  1643,  1272,  1272,  4929, -2882,  1359,  2639,  2639,  1359,
    1359,  2639,  1733,  2639, -2882,  4929,  1890,  1995,  2026,  2122,
    2159,  2244,  2253,  4393, -2882,  2254, -2882, -2882,  1733,  2639,
    2639,  1359,  1359,  1733,  1587,  1359, -2882,  1359,  1359,  1359,
   -2882,  1359, -2882,  1643,  1359,  2641, -2882, -2882,  1359,  2639,
     392,    30,  1549,  1549,   392,   -46,  2644, -2882, -2882, -2882,
    2647,  1359, -2882,  2648,  2645,  2662,  2666,  2668, -2882,  2673,
    2676,  2683,  2685,  1359, -2882, -2882,  2686,    19,  4929, -2882,
    2688,   161,  4929, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882,  2691,    19,  1359, -2882, -2882, -2882,    60, -2882,
   -2882, -2882, -2882, -2882, -2882,    60, -2882, -2882,   375, -2882,
   -2882, -2882, -2882, -2882,    60, -2882, -2882,   375, -2882, -2882,
   -2882, -2882, -2882,    60, -2882, -2882,   375, -2882,   375,    60,
   -2882, -2882,   375,    60, -2882, -2882,  1359,  1272, -2882,  4929,
    4929,  1359,  4929,  1359, -2882, -2882, -2882,  4929,  4929,  1359,
   -2882, -2882,  2692, -2882,  4929, -2882, -2882, -2882,  1272,  2694,
   -2882, -2882, -2882,  1733,  1359, -2882,  2695, -2882, -2882,  1549,
    2773,  2696,  2699,  2700,  2701,  2702,  2705, -2882,   392,  2706,
   -2882, -2882,  1733,  1359,  2707,  2708, -2882, -2882, -2882, -2882,
    1359,  4929, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
      30,  2285,  2386, -2882, -2882, -2882,   392,  2710,  2711,  2715,
   -2882, -2882, -2882,  2717,  2718,  2720, -2882, -2882, -2882,    63,
      19, -2882, -2882, -2882, -2882,  2721,  4929, -2882, -2882, -2882,
   -2882, -2882,    19, -2882,  2722, -2882,   375, -2882,   375, -2882,
     375, -2882, -2882,   375, -2882,   375,  5731, -2882,  1272,  1272,
    1359,  1272,  2723,  1272,  1272,  1359, -2882,  1272,  1359, -2882,
   -2882, -2882, -2882,  2726, -2882,  1359, -2882, -2882,  2727, -2882,
    2729, -2882, -2882, -2882, -2882, -2882,  1359, -2882, -2882, -2882,
    2730,  1359, -2882, -2882, -2882, -2882, -2882,  1549, -2882, -2882,
   -2882,  2285, -2882,  2411,  2332,  2386, -2882, -2882, -2882,  2731,
    2732, -2882, -2882, -2882, -2882, -2882, -2882,   738,   738, -2882,
   -2882,  1549, -2882, -2882, -2882, -2882, -2882, -2882, -2882,  1272,
   -2882, -2882,  2734, -2882,  4962, -2882, -2882,  2736, -2882,  1733,
   -2882, -2882,  1733,  1359, -2882,  2737, -2882,  1359, -2882,  1733,
    1359, -2882, -2882,  4929, -2882,  2411, -2882,   392, -2882,  2738,
    2739,  1359,  1359,  1359,  1359,   161,  2740,  4962,  1549, -2882,
    4962, -2882, -2882,  1359, -2882,  2742, -2882,  1359,  1272, -2882,
   -2882, -2882,  2770,  2771,  1359,  2772,  1359, -2882, -2882,  1549,
   -2882, -2882,  1549, -2882, -2882,  2774, -2882, -2882,  2775,  2776,
   -2882, -2882,  2777, -2882,  2778, -2882, -2882,  1733, -2882,  1733,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -2882, -2882,    -3, -2882,   724, -1092, -1975, -1238,  1797, -2882,
    1141,  -512,  2204,   -50,   -21,  1427,  -303, -1991,  2255,  2496,
   -1070, -2331, -1095,  1638,  1317, -1757, -2882, -1226, -2882,  -707,
   -1414, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -1494, -2882, -2882, -2882, -2882, -2882,  -409,
    -557, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2881,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882,   897, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882,   418, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,   -19,   -11,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -1765, -2882, -2882, -2882, -2882, -2882, -2882,  -817, -2882,
   -2882, -2882, -2882, -2882, -2882,    57, -2882, -2882, -2882, -2882,
    -209,  -823,    99,  -378, -2882, -2882, -2882, -2882, -2882,  -444,
    -401, -2882, -2882, -2292, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882,  1872, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882, -2882,
   -2882
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1483
static const yytype_int16 yytable[] =
{
      74,  1899,  1046,  1068,  2275,  1912,   409,  1548,   118,  1360,
    1333,  1336,  1049,   187,  1994,  1723,   345,  1540,  1541,  1542,
     850,  2092,  2456,  1328,  2458,  1100,  2290,  1823,  3041,   120,
   -1249,   715,   429,  1377,   343,  1958,  1959,  1960,   852,    70,
      71,  2349,   971,   370,    70,    71,   120,    70,    71,  2315,
     792,  1748,   403,  3111,  1623,   414,   974,   674,   420,   962,
    1482,  1364,   426,  1319,  1803,   433,    70,    71,  1115,   675,
     437,   439,    70,    71,   449,   261,  1660,   456,   460,  1753,
    1096,   463,  2058,   768,   464,   465,  1159,   726,   473,   174,
    1075,   474,   175,  2049,   475,    70,    71,   259,  2061,   360,
     676,  1629,  3123,    70,    71,  1789,   515,   480,  1232,  2295,
     496,   500,   505,   506,   510,   512,  1664,  1643,  2230,  1667,
     372,    70,    71,   888,   796,  1621,   176,  1368,  2065,    83,
    2747,   516,   618,  2076,   177,  2296,  1378,   123,  2297,   490,
    1702,   476,   120,   306,  1379,  1217,  1749,  2760,  2761,  2762,
    2298,   696,  2764,    60,  2766,  2767,  1061,   125,  2769,  2770,
    2771,  1233,  1053,  2773,  2774,  1076,   525,   491,  2778,  2104,
    2780,  2781,   171,  2783,   125,  2299,  1997,  1057,   120,   585,
      61,   593,   731,   598,   602,  1106,   677,    70,    71,    70,
      71,   967,   559,  2300,   638,  3117,   477,   584,   716,   697,
     277,  2077,   178,  1116,    70,    71,  1754,   316,  1101,  2059,
     307,   683,  1750,   120,   347,   361,  1622,   373,    70,    71,
      70,    71,  1785,  1511,  1812,   304,  2231,    62,  1218,  3199,
    3112,   678,  1073,   374,   308,  1512,  1644,   619,  2301,   478,
    1661,  3202,   120,   417,  1058,   120,   937,  1369,    63,  1329,
    1790,   769,   770,   889,  1483,   445,   128,   265,  1791,   951,
     853,   179,   314,  1054,   793,   129,   130,  1062,   854,   855,
     125,   331,   733,   128,   721,   648,  2078,  3194,    64,    70,
      71,   362,   129,   130,  2262,  2859,   765,  2232,  2862,  2264,
     368,   317,   120,  2866,   180,   309,   181,  2867,  1751,   878,
      65,  1160,  1370,   727,    66,   963,   125,   807,   808,   856,
     679,   732,  1234,    70,    71,  1614,  2882,   717,   120,    67,
     680,   872,   430,   698,   859,   182,   861,   131,  1107,   120,
     364,   375,  1786,   624,  1813,   262,   864,   867,   797,   870,
     874,   125,   876,  3113,  1804,  1320,  2050,  1330,   357,   376,
    1752,  2062,   886,  1371,  1365,   794,  1608,  1063, -1249,   669,
     940,   771,   263,  1397,   481,   896,   898,   133,   972,   128,
     125,   681,  3118,   125,  1824,  3042,  1380,   718,   129,   130,
    1102,  2066,   975,   402,   133,  1366,   943,  1308,  2350,   950,
    1161,   446,   957,   959,  1755,   961,   120,  2060,  1235,   965,
     966,   183,   333,  2053,  2093,   128,   318,   773,   369,  1236,
     980,   982,  2964,  3195,   129,   130,   628,   983,   163,  2105,
     125,   319,   986,   988,   665,   164,   165,    72,   857,   798,
     989,   413,  1185,  1309,   991,   163,   447,   448,  1998,   425,
     128,   722,   164,   165,  2267,  2975,   125,  1237,   968,   129,
     130,  1372,   440,  1001,  1002,  1795,   120,   125,   557,  3196,
    1006,  1007,  1008,  1009,  1010,  1011,  1074,  1013,  2018,   128,
    1015,  1016,   128,  1816,   952,   958,  2022,  2325,   129,   130,
     133,   129,   130,   493,  2302,  3119,   310,   641,   670,  2229,
     552,   377,  1045,  1031,  2626,   320,   553,  1032,  2054,  2390,
    2444,  1596,  1037,  1038,  1039,  1040,  1041,  1042,    68,  1043,
     642,   500,  1047,  1048,   386,  1857,   133,   266,  2259,   128,
    1108,   500,  1050,  1787,   125,  1814,   969,   643,   129,   130,
    3028,   163,  1527,  2652,  1402,  1407,   311,  2263,   164,   165,
      73,  2288,  2265,   554,   267,   128,   800,  1869,   293,   494,
    3036,   133,    84,  1242,   129,   130,   128,   348,  3043,   359,
     723,  3046,  3047,   953,  2055,   129,   130,   163,   349,   294,
    2330,   555,   295,  1597,   164,   165,   778,   123,   786,  1544,
     133,  1083,  1084,   133,   125,  1243,   104,  1097,   604,  1310,
     365,    85,  1782,   625,  2024,  1190,  1191,  2201,   787,  1092,
    2204,  1308,   163,   411,   605,  1598,  1311,  1312,  1219,   164,
     165,   923,   671,  1403,  1408,   422,  1205,   366,    70,    71,
     626,   774,   379,   128,  1206,  1207,   556,   416,   644,   606,
     133,   163,   129,   130,   163,  1118,   685,  1170,   164,   165,
     423,   164,   165,  1150,   105,   672,  1301,  1309,  1192,   607,
    2056,   123,   424,  1338,   106,  1374,   133,   992,  1339,    70,
      71,   107,   928,    70,    71,   435,   296,   133,   441,   608,
      86,   557,   558,   609,  1302,   380,   629,  1208,   924,   398,
    1165,   163,   297,   128,   666,   452,   381,  1783,   164,   165,
     788,  1220,   129,   130,    70,    71,  3137,  2268,  1599,   113,
     779,  1029,  2057,   630,   909,   610,   611,   163,   428,  1313,
    1314,   667,  1404,  1409,   164,   165,  1434,  3148,   163,   382,
     114,    87,    88,   298,  1203,   164,   165,   442,   993,   929,
    1184,   453,  1223,   946,   133,   443,   462,  1340,   173,   185,
    1187,    70,    71,  1239,   780,   781,   260,  1245,  2963,   636,
    1797,  1248,  1440,   108,   312,    70,    71,  1600,   472,  1251,
     801,   483,   350,  1341,  1226,  2079,  1030,   131,   612,    89,
      90,   911,  1429,   484,  1460,   645,  2090,  1424,   115,   613,
     299,  2117,  2118,  1435,   418,   163,   933,  1426,   549,  1065,
     782,   646,   164,   165,   133,  1405,  1410,  1805,   300,  1193,
    1194,   486,   451,  1310,  1250,   123,   109,  3210,  3211,   994,
    3213,   488,  3215,  3216,   399,   637,  3218,    70,    71,  1441,
    1311,  1312,  1792,  1331,  1303,  1784,  1344,   466,  1209,  1210,
    1332,    91,    70,    71,  2119,  1066,  1342,  1602,   457,  1430,
     686,   131,  1793,   110,  1386,   163,   687,  1227,  1445,   614,
     615,   513,   164,   165,   783,  1900,  1388,   507,   947,   925,
    1425,  1389,  1390,  1391,  1392,  1798,   537,  1393,   934,  1395,
    1427,  1396,   500,  1398,  1438,   301,   111,   116,  3246,  1686,
     526,   784,  1882,   550,  1431,  1195,   455,  1687,  1688,  1304,
     123,  3236,  1806,  1065,    70,    71,  1196,  1197,   527,   528,
     529,   530,   531,   532,   533,   534,   535,   536,   383, -1482,
     930,   400,   995,  1966,  1211,  1446,  1305,  1473,   996,   538,
      70,    71,  1901,  1313,  1314,  1212,  1213,  3279,   616,  1616,
    1214,  1799,  1322,   302,  1198,   322,   508,   948,   539,  1066,
    1689,  2139,  2140,  3259,  1361,  2469,  2459,  1308,  1459,   458,
    1463,  1904,   919,   564,  1343,  1464,  1465,  1439,  1466,  1467,
    1469,  1471,  1472,  1215,  1436,    70,    71,  2708,  2709,  2710,
    2711,  2712,  2713,  2714,  2715,  2716,  1485,  1486,   595,   649,
     323,   419,   935,  1490,  1491,  2120,  2121,  1603,   621,   117,
    2148,  2622,   562,  1309,  2141,   131,   467,   468,  2149,  2150,
    1442,   324,   650,   325,  1497,  1498,  1499,  1500,  1501,  1493,
    1503,  1323,  1505,  1507,   622,   766,  1494,  1335,  1905,   651,
    1432,  2631,   278,  1362,   623,   189,  1241,  2517,   659,   432,
    1807,  2019,   805,   806,  1908,   509,  1522,  1523,  1524,   459,
    1526,   500,  1528,   190,  1529,   469,   640,  2173,  1533,  2531,
    2650,  2151,  1604,  2372,    76,  2174,  2175,   810,   811,  2541,
      77,  1914,  2544,   652,  2233,   869,  1532,   279,  1534,  2551,
     280,  2122,   352,   812,  2159,  2160,   661,  2080,  3152,  1605,
     131,  1537,  2123,  2124,  2588,  1918,   662,  2591,   500,  1545,
     281,  1690,  1691,  1875,  1547,  2599,  1447,  3169,  2602,   237,
     436,  1909,   664,  1902,  1876,   691,   470,    78,  2176,   282,
    1324,  1560,   938,   941,   944,  1564,   238,   954,   813,   684,
    2125,   692,  1363,   694,  2081,   814,   283,  2161,  1915,  1607,
    1609,  1612,   284,  1757,   815,    79,   816,  1617,   653,   326,
     714,   817,  2555,  2556,   818,  2142,  2143,  1624,  1922,  1310,
     819,   720,  1919,  2067,   820,   900,   725,  1926,  2072,   990,
     729,   821,  1627,  1930,   763,  1758,  1311,  1312,  1759,   822,
     730,  1679,  2234,  1936,  1944,    70,    71,  1692,   823,   734,
    2717,  1637,  1948,   764,   632,   285,   879,   353,  1693,  1694,
      80,  1242,  2082,  1695,   767,  2557,   776,   824,   790,  1906,
    1675,  1760,  2152,  2153,  1506,   654,   327,  1684,   286,  1676,
     899,  2564,  2565,  1124,  1125,  1923,  1685,    70,    71,  2573,
    2574,   825,   901,  1243,  1927,   880,  1696,    70,    71,  1126,
    1931,  2144,  1761,  2235,   803,  1762,    81,  2184,   804,   826,
    1937,  1945,  2145,  2146,   809,  2185,  2186,  3252,  2068,  1949,
    1713,   851,   827,   828,  3256,   863,   655,   328,  2083,  2177,
    2178,   877,   902,   903,  2566,  1023,  1024,   656,   329,  1313,
    1314,  1788,  2575,   884,  1127,   354,   633,   829,  2162,  2163,
    2147,  1128,  1910,   657,   885,   881,   355,   887,  2154,  2086,
     891,  2699,  1815,   843,   186,  3158,  2027,  2028,  2187,  2155,
    2156,   269,  1822,  2073,  2157,   893,   830,    70,    71,  1916,
    1129,  2074,  3293,   634,  3294,   907,    70,    71,  2069,  1852,
     831,  1853,   832,   927,   287,   932,  1854,  1855,  1856,   844,
    1714,   956,   270,  1920,  1130,   845,  1862,  2158,   833,  1863,
     853,  1865,   964,   834,   977,  2179,  2558,  2559,   854,   855,
     984,   835,   979,  1131,   288,   289,  2180,  2181,  1867,   836,
    1868,  2182,    70,    71,  2164,  2343,   334,   290,  1872,  1873,
    1132,   291,   904,  1763,  2347,  2165,  2166,  1133,  2029,    70,
      71,   837,   985,  1879,  2087,  1134,  2070,  1880,  1881,   856,
    2746,   500,  1883,  1884,  2183,   999,  1924,   838,   839,  1886,
     840,  1887,   700,   905,  1889,  1928,  1890,  1000,  1764,  1003,
     882,  1932,  1004,  2167,  2765,  2567,  2568,   271,  1715,  1716,
    1005,  1938,  1946,  2576,  2577,  1970,  1012,    70,    71,   846,
    1950,  2902,  2560,  1717,   272,   987,  1014,  2918,  1893,  1894,
    1982,   841,  2923,  2561,  2562,    70,    71,  1135,  2038,  2188,
    2189,  1180,  1961,  1017,  2088,    70,    71,  1962,  1611,  1027,
    1028,  1963,  1018,  1964,  1965,  2808,  1976,   387,  1968,  1188,
    1019,  1136,    70,  1468,  2817,  1020,  1137,  1021,  1138,   388,
    1718,  2563,  1022,  2826,  1974,  1025,  1977,   701,  1979,  1980,
    1981,  1983,  1476,  1477,  1985,  1986,   847,  1988,  1989,   497,
    1991,  2569,  1993,   499,   273,  1507,  1139,  1140,   857,  2578,
     389,  1051,  2570,  2571,  1056,  1141,  2950,  1052,  2006,  1060,
    2579,  2580,  2089,    70,    71,  2012,   335,  2025,  2039,  2013,
    2014,  2015,   702,   566,   336,  2190,   337,  1142,  1069,  1121,
     500,  2020,  1122,  1123,  2023,  2045,  2191,  2192,  1479,  1480,
    2572,  2193,  2033,   274,  2034,  1347,   540,  2036,  2581,  2239,
    1375,    70,    71,   865,   275,    70,    71,    70,  1559,  1489,
     848,  1071,   567,  1387,   849,  1860,  1861,   541,   703,  2281,
    2282,   568,  2240,  1078,  2194,  2888,   517,  1080,  1895,  1896,
     735,  3075,  3076,   736,   542,  2241,   390,  1143,    70,    71,
    2228,  1720,  1721,  1081,  2094,   894,  2095,   543,  2242,  2096,
    2097,  1094,  2098,   737,  2099,  1099,  2040,  2041,  1651,  1652,
    1897,  2102,  2243,  2244,  1104,  2103,  1110,  1825,  2940,   544,
    1111,  2042,  1826,   545,  2109,  2944,  1766,    70,    71,  2223,
    1113,   391,   866,  1034,  1035,    93,    70,    71,   546,   738,
    1114,   497,   498,   499,  1119,   739,  1145,  1147,  1827,  1828,
    1146,  1829,  1830,  1148,  3056,  1149,   518,  1163,  1767,  1151,
    1153,  1768,  3052,  1831,  1769,  3055,  1461,  3057,  2043,  1152,
    3069,    70,    71,  2226,   895,  3074,  1166,  1832,  1833,  1155,
    1157,   519,   520,  3070,  3071,  1834,  1172,   547,  1835,  1168,
     521,  1177,  2222,  1178,  1770,  2974,  1183,  2976,   740,  2977,
    1179,  1181,  2978,  3089,  2979,  1182,  1836,    70,    71,  2285,
     392,  2224,  2225,  2227,   522,  1837,  1838,  1186,  1189,  1839,
     393,  1202,    93,  1204,   523,  1771,    70,    71,  1772,  1720,
    1721,  1199,  1200,  2237,  1201,  1228,  1216,  1514,  2253,  1230,
    1231,    70,    71,   394,    70,    71,  2258,  1720,  1721,  1238,
    1240,  1840,   395,  1246,  1247,  1249,  1300,   121,  1307,    94,
    1316,  1318,  1326,  1381,  2284,  2286,    70,    71,  2287,  1720,
    1721,   396,  1327,  1383,    95,  2293,  1382,  2245,  1384,  1399,
    2306,  1401,  1412,  1413,  1414,  2657,  1415,  2312,  2246,  2247,
    2248,  2249,  1841,  1416,  1417,  1418,  1419,  1422,  1420,   123,
    1421,  1423,  2318,    96,  1444,   120,  1451,    97,  2321,  1449,
    1450,  1452,  2323,  1453,  2326,  2327,  1454,  2329,  2331,  2332,
     121,  2335,  1455,  1475,  2338,  2339,  2340,  1456,  2342,  2344,
    2345,  2346,  2348,  2351,  2353,  2354,  1457,   741,  1458,  2356,
    2357,  2358,  2359,  1478,   122,  2702,  2454,  1481,   124,  2365,
    2366,  1487,  1474,  2368,  2369,  2370,  1488,  1842,  1492,  2373,
    2374,    95,   123,  1843,  1495,  3096,  1773,   742,   743,    98,
    1496,  1502,  1510,  2377,  2378,  1504,  2379,  2380,  1509,  1513,
     744,  1844,  1515,  2250,   745,  1516,  1562,  1518,  1520,  1535,
      96,  1530,  1845,  1531,  2455,  1550,  1551,  1552,  1554,  1555,
    1556,  1774,  1557,  1558,  1563,  2723,  1601,  1613,  1619,  1615,
    1628,   124,  1625,    99,  1630,  1631,   126,  1634,  1724,  1635,
    1638,  1639,   100,   101,  1846,  1847,  1640,  1648,  1646,  1647,
    1655,  1649,  1775,   125,  1653,  1654,  1656,  1657,  1658,  1659,
    1665,  1666,  2425,  1668,  1669,  1671,  1673,  1681,  2418,  1848,
    2419,  2420,  1683,  1697,  1698,  2421,    98,  1699,  1700,  1703,
    2423,  2426,  1704,  2428,  2429,  2430,  1705,  2431,  2432,  1706,
    2434,  3251,  2435,  2436,  1707,  2438,  2439,  1708,  2441,   126,
    2443,  1507,  1710,  1709,  1711,  1725,  1747,  1726,  1727,   131,
    1756,  1746,  1765,  2452,   132,  1289,  1777,  1849,  1778,  1776,
      99,  2457,  1780,  1779,  1781,  1796,  2462,  2463,  1800,   100,
     101,  1290,  2465,  1801,  1802,  1808,  1819,  1809,  2482,  1810,
    1291,  2468,   127,  1818,  1820,  1811,  1817,  1821,  1851,  1885,
    2488,  1292,   128,  1859,  2493,  1870,  1871,  1877,  1878,  1888,
    1891,   129,   130,  1892,  2046,  1913,  1934,  1935,  1940,  1973,
    1941,  1942,   131,  1943,  1978,  1952,  1953,   132,  2497,  1954,
    2047,  1955,  1956,  1957,  2048,  1971,  1972,  1293,  1984,  1987,
    2075,  1990,  1992,  1995,  1866,  1996,  2000,  2005,  2007,  2008,
    2009,  2021,  2071,  2026,  2507,  2508,  2035,  -532,  1874,  2037,
    2510,  1294,  2084,  2091,  2052,  2063,  2512,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,  2100,  2064,  2085,  2101,  2107,
    2108,  2886,  2887,  2113,  2134,  2890,  2891,  2127,  2137,  2894,
    2895,  2168,  2170,   133,  2172,  2195,  2196,  1295,  2197,  2198,
    2202,  2203,  2324,  2205,  2206,  2207,  2210,  2260,  2213,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,  2216,  2215,
    2218,  2219,  1296,  2236,   163,  2252,  2257,  2269,  2294,  2948,
    2270,   164,   165,  2271,  2272,  2261,  2273,  2274,  2276,  2266,
    2277,  2617,  2618,  2278,  2620,  2279,   405,  2280,  2283,  2304,
    2328,  1297,  2309,  2320,   406,  2322,  2333,  2336,  2337,  2001,
    2002,   344,  2362,  2341,  2355,  2363,  2364,  2506,  2375,  2376,
    2383,   909,  2381,  2382,  2384,  2385,  2386,  2632,  2633,  2634,
    2635,  2636,  2637,  2638,  2639,  2640,  2387,  2388,  2389,  3184,
    2391,  2392,  2393,  1385,  2394,  2395,  2396,  2399,  1298,  2397,
    1299,  2646,  2398,  2648,  2400,  2401,  2402,  2535,  2403,  2404,
    2405,  2406,  2407,  3060,  2408,  2409,  2410,  2411,  1033,  2412,
    2413,  2414,  2417,  2656,   500,  2415,  2416,  2433,  2437,  2660,
    2440,  2442,  2445,  2446,   910,  2470,  2447,  2449,   911,  2451,
    2663,  2664,  2665,  2666,  2667,  2668,  2669,  2670,  2671,  2672,
    2464,   514,  2675,  2676,  2677,  2678,  2679,  2680,  2681,  2682,
    2471,  2684,  2685,  2686,  2472,  2688,  2689,  2473,  2692,  2474,
    2693,  2694,  2695,  2509,  2683,  2511,  2514,  2515,   912,   913,
    2516,  2518,  3184,   914,   500,  2703,  2519,  2687,  2520,  2521,
    2524,  2726,  2526,  2527,  3040,  2528,  2532,  2533,  2542,  3045,
    2534,  2536,  2537,   746,   747,   748,  2538,  2543,  2935,  2545,
    2546,    70,    71,  2582,  2547,  2548,  2552,  2553,  3061,  2554,
    2583,  2584,  2585,   582,   915,   589,   592,   121,   597,   601,
     749,  2589,  2590,  2593,  2592,  2594,  2718,  2595,  2719,  2596,
    2720,  3084,  2722,   750,   500,  2724,  2600,  2725,  2601,  3062,
    2603,  2605,  2729,  2730,  2606,  2731,  2732,  2608,  2734,   751,
    2736,   689,  2609,  2220,  2611,  2613,  2614,  2752,  2621,  2623,
    2627,  2630,  2641,  2744,  2642,  2745,  2643,  2644,  2645,  2748,
     705,   712,  2750,   916,  2649,  2691,   719,  2696,   917,  2697,
     724,  2700,  2238,   752,  2701,  2704,  2707,  2255,  2256,  2727,
    2728,  2733,  2735,   753,  2737,  2738,  1348,  2739,   407,  2788,
    2741,   408,  2742,  2786,  1349,   918,  2749,  2753,   124,   919,
    2754,  2791,  1350,  2755,  2756,   754,  2289,  2757,  2789,  2790,
    1641,  1642,   920,  2795,   755,  2798,  2799,  2801,  2809,  2308,
    1351,  2803,  2804,  2805,  2810,  3063,  2811,  1352,  2313,  2314,
    2812,  2813,   860,  2814,   756,   862,  2818,  2819,  3267,  2820,
    2319,  2821,  2822,  2823,  2827,  2828,   871,  2829,  2836,  2839,
    2847,  1701,  2850,  2853,  1353,  2854,  2855,  2860,  2865,  2869,
     757,  2885,  3064,  2926,  2858,  1354,   126,  2930,  2946,   892,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,  2952,  2953,
    2954,  2955,   758,  2958,  2960,  2961,  2962,   759,  2965,  2967,
    1355,  2968,  2969, -1267,  2970,  2972,  2981,  2863,  1356,  2983,
    2988,  2995,  3004,  3013,   760,  3019,  3023,   761,  3029,  2870,
    2871,  2872,  2873,  2874,  2875,  2876,  2877,  2878,  2879,  2880,
    3242,  3244,  3037,  3050,   132,  2883,  3086,  3065,  3097,  3101,
     500,   500,  3098,  3100,   500,   500,  3066,  3068,   500,   500,
    2896,  2897,  2898,  2899,  2900,  2901,  3102,  2903,  2904,  2905,
    3103,  1357,  3104,  2919,  2920,  2921,  2922,  3105,  2924,  2925,
    3106,  2927,  2928,  2929,  1358,  2931,  2932,  3107,  2934,  3108,
    3110,  2938,  2939,  3116,  1026,  3122,   998,  3146,  3149,  3155,
    3198,  3159,  1359,  3160,  3067,  3161,  3162,  3163,  1036,  3164,
    3166,  3171,  3181,  3172,  3188,  2947,  3189,  1044,   500,  2949,
    3190,  3191,  3192,  2951,  3193,  3200,  3203,  3214,  2956,  2957,
    3222,  2959,  3225,  3226,  3229,  3237,  3239,  3240,  3247,  2910,
    3250,  3238,  3254,  3261,  3262,  3268,  3276,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,  3280,  3281,  3283,  3287,  3289,
    3234,  3290,  3291,  3292,     0,     0,  1428,  2984,     0,     0,
       0,  1085,  1086,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1090,     0,     0,     0,     0,  1093,
       0,     0,     0,     0,     0,     0,  1728,     0,  1105,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     875,     0,     0,     0,     0,  1729,     0,     0,  1663,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  3031,     0,     0,     0,  3033,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  3034,  3035,     0,     0,
       0,  1730,  3039,   500,     0,     0,     0,  3044,   500,  1731,
       0,     0,     0,  3049,     0,  1732,  3053,  3054,     0,     0,
       0,     0,     0,     0,     0,   978,     0,     0,     0,     0,
       0,  1173,  1174,  1175,     0,  1176,     0,  1733,  3072,  3073,
       0,     0,  3077,     0,  3079,  3080,  3081,     0,  3083,     0,
     500,  3085,     0,     0,     0,  3088,     0,     0,     0,     0,
       0,  1734,     0,     0,     0,     0,     0,     0,  3099,     0,
       0,     0,     0,     0,     0,  2110,  2111,  2112,     0,  1735,
    3109,     0,  2625,  2114,  2115,  2116,     0,     0,     0,     0,
    2126,     0,     0,     0,  2129,  2130,  2131,     0,     0,  2132,
    2133,  3124,  2135,  2136,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1736,     0,     0,
       0,     0,     0,  3058,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2651,     0,     0,  2208,  2209,     0,     0,
    2211,  2212,     0,  3136,  2214,  3078,     0,  2217,  3140,  3082,
    3142,     0,     0,     0,  1346,  3087,  3145,     0,     0,     0,
    2031,     0,  1737,     0,     0,     0,     0,     0,     0,     0,
       0,  3153,     0,     0,     0,   121,     0,     0,  1738,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    3170,  1739,     0,     0,     0,     0,     0,  3176,  1082,     0,
       0,     0,     0,     0,     0,  1087,  3209,     0,  1088,     0,
       0,     0,     0,  1089,     0,     0,     0,  1091,     0,     0,
       0,     0,     0,  1740,     0,     0,  3197,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1741,     0,
    1742,  1743,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   240,     0,     0,     0,     0,  3212,     0,     0,
       0,     0,  3217,     0,     0,  3219,   124,     0,     0,     0,
    3150,  3151,  3223,     0,  3154,     0,  3156,   241,     0,     0,
     242,  1744,     0,  3227,     0,     0,     0,     0,  3230,  3167,
    3168,     0,     0,     0,     0,  3173,  3174,     0,  3175,     0,
       0,     0,  3178,     0,     0,  1171,     0,  3179,  3180,     0,
       0,     0,     0,  3249,  3241,  3243,   600,     0,   243,     0,
       0,     0,     0,     0,     0,   244,     0,     0,     0,     0,
       0,   121,     0,     0,   126,     0,   245,   246,     0,     0,
    3253,     0,     0,   247,  3255,     0,  3270,  3257,     0,  3273,
       0,     0,  1519,     0,     0,     0,     0,     0,  3263,  3264,
    3265,  3266,     0,     0,     0,     0,  1525,     0,  3220,     0,
    3275,  3221,   248,   123,  3278,     0,  3224,    70,    71,     0,
       0,  3282,     0,  3284,     0,     0,     0,     0,  3228,     0,
       0,  3231,   249,   121,     0,  3232,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1536,     0,     0,
     250,   251,   132,     0,  2128,     0,   339,   252,     0,     0,
       0,     0,   124,     0,     0,     0,  2138,     0,     0,     0,
       0,     0,     0,     0,     0,   123,     0,     0,     0,     0,
       0,     0,   253,     0,     0,     0,     0,     0,  2199,  2200,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  3274,     0,   121,     0,  3277,     0,     0,     0,     0,
       0,     0,     0,     0,   124,     0,     0,  1394,     0,   254,
     126,     0,     0,     0,  1400,  3288,     0,     0,     0,     0,
       0,     0,     0,  1633,     0,     0,     0,     0,     0,  3295,
       0,     0,  3296,  3297,     0,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,  2941,     0,   255,     0,     0,     0,     0,
    2513,     0,   126,     0,     0,     0,  2475,     0,     0,   256,
       0,     0,     0,   131,   124,  2522,     0,     0,   132,     0,
       0,     0,     0,     0,     0,  2525,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   257,     0,     0,   340,     0,     0,     0,     0,
       0,  1794,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   131,   121,     0,     0,     0,
     132,     0,   126,     0,     0,     0,     0,     0,     0,     0,
       0,   341,  1517,     0,     0,     0,     0,  2610,     0,     0,
       0,     0,  1521,  2612,     0,     0,     0,  1858,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1864,   123,     0,
       0,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,     0,
       0,  1538,  1539,     0,     0,     0,  1543,     0,     0,  1546,
     132,     0,     0,   342,     0,     0,     0,   124,     0,     0,
       0,  1553,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  3090,   126,     0,     0,  3095,     0,
       0,     0,     0,  1967,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1975,     0,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,     0,  2003,     0,     0,     0,     0,     0,     0,     0,
    2011,     0,     0,     0,     0,     0,     0,     0,   131,     0,
       0,  2017,     0,   132,     0,     0,     0,  1712,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2032,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2044,     0,  2523,     0,     0,  2051,     0,     0,     0,     0,
    2529,  2530,     0,     0,     0,     0,     0,     0,     0,     0,
    2539,  2540,  3165,     0,     0,     0,     0,     0,     0,     0,
    2549,  2550,     0,     0,     0,     0,     0,     0,   591,     0,
       0,     0,     0,     0,     0,  2586,  2587,     0,     0,     0,
    3187,     0,     0,     0,     0,     0,  2597,  2598,     0,     0,
       0,     0,     0,  2604,     0,     0,     0,     0,  2792,     0,
    2793,     0,     0,  2607,     0,     0,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2831,  2832,  2833,  2834,  2835,     0,  2837,  2838,     0,     0,
       0,  2842,  2843,  2844,  2845,  2846,     0,  2848,  2849,     0,
       0,     0,     0,     0,     0,     0,     0,  2221,  2856,     0,
    2857,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2254,     0,     0,     0,
       0,  3260,     0,     0,     0,     0,     0,     0,     0,  1969,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2291,     0,
       0,  2292,     0,     0,     0,     0,  2305,     0,     0,     0,
       0,     0,  2310,  2311,     0,     0,     0,     0,     0,     0,
       0,  2316,     0,     0,     0,  2004,     0,     0,  2317,     0,
       0,  2010,     0,     0,     0,   121,     0,     0,     0,     0,
       0,     0,  2016,     0,     0,     0,     0,     0,     0,   570,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2360,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2371,     0,     0,     0,   571,   572,     0,
       0,     0,     0,   573,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   574,   575,     0,     0,
       0,  2985,     0,     0,     0,     0,   124,     0,     0,     0,
    2990,  2991,  2992,  2993,  2994,     0,  2996,  2997,     0,  2999,
    3000,  3001,  3002,  3003,     0,  3005,  3006,     0,  3008,  3009,
    3010,  3011,  3012,     0,  3014,  3015,     0,  3017,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3020,  3021,     0,
       0,     0,  2794,     0,     0,     0,     0,     0,  3024,     0,
       0,     0,  2796,  2797,     0,     0,     0,  2424,     0,     0,
       0,     0,     0,  2800,   126,     0,     0,     0,     0,     0,
       0,     0,  2802,     0,     0,     0,  2806,  2807,     0,   576,
       0,     0,     0,     0,  2448,  2815,  2816,     0,     0,     0,
       0,     0,     0,     0,  2824,  2825,     0,     0,     0,   577,
    2830,     0,  2461,     0,     0,     0,     0,     0,     0,     0,
    2840,  2841,     0,     0,     0,  2466,     0,  2467,   706,     0,
     121,  2851,     0,  2852,   578,     0,     0,  2476,     0,     0,
    2478,  2479,  2480,  2481,  2483,     0,  2485,     0,     0,     0,
    2486,     0,   132,     0,     0,  2487,  2489,  2490,  2491,  2492,
    2494,     0,     0,  2495,  2496,     0,     0,     0,     0,  2498,
    2499,  2500,  2501,     0,   707,  2502,  2503,     0,     0,     0,
    2307,     0,  2504,  2505,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  3127,     0,     0,   579,     0,
       0,     0,     0,     0,  3129,     0,     0,     0,     0,   580,
       0,   124,     0,  3131,     0,  3132,     0,     0,     0,  3134,
       0,     0,     0,     0,     0,     0,     0,   708,     0,     0,
       0,     0,     0,     0,  2361,     0,     0,     0,     0,     0,
    2367,     0,     0,     0,     0,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,     0,   581,     0,     0,     0,     0,   126,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   709,
       0,     0,     0,     0,     0,     0,     0,  2616,     0,     0,
    2619,     0,     0,  2986,     0,     0,  2987,     0,     0,  2989,
     710,  2624,     0,  3204,     0,  3205,     0,  3206,     0,  2998,
    3207,     0,  3208,  2906,     0,     0,     0,  2628,  3007,     0,
       0,     0,     0,     0,     0,  2907,  2422,  3016,     0,     0,
       0,  2427,     0,     0,  3018,     0,     0,   132,     0,     0,
       0,     0,     0,     0,     0,  3022,     0,     0,     0,  2647,
       0,  3025,     0,  1348,  2908,     0,     0,     0,     0,  2450,
       0,  1349,     0,     0,     0,     0,     0,  2453,     0,  1350,
       0,     0,     0,  2460,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1351,     0,     0,
       0,     0,     0,     0,  1352,     0,     0,  2909,     0,     0,
    2477,     0,     0,     0,     0,     0,     0,  2484,     0,     0,
       0,     0,     0,  2690,   711,     0,     0,     0,     0,     0,
       0,  1353,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1354,     0,     0,     0,  2706,     0,     0,     0,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1355,     0,     0,
       0,     0,     0,     0,     0,  1356,  3125,     0,     0,     0,
       0,     0,     0,  3126,     0,     0,     0,  1252,  1253,  1254,
       0,     0,  3128,     0,     0,     0,     0,     0,     0,     0,
       0,  3130,     0,     0,     0,     0,  2743,  3133,     0,     0,
       0,  3135,     0,     0,     0,     0,     0,     0,     0,     0,
    1255,  1256,  2751,     0,  1257,     0,     0,  1258,  1357,  2758,
       0,     0,     0,     0,     0,  1259,     0,     0,     0,  1260,
       0,  1358,     0,     0,     0,     0,     0,     0,     0,  1261,
    1262,  2776,     0,     0,     0,     0,     0,  1263,  1264,  1359,
    2785,     0,     0,     0,  2787,     0,     0,  2615,  1265,     0,
       0,  2910,     0,  2911,     0,  1266,     0,     0,     0,     0,
       0,     0,     0,  1267,     0,     0,     0,  1268,  1269,     0,
       0,  1270,     0,     0,     0,     0,     0,     0,     0,     0,
    2629,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1271,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2912,     0,     0,     0,  1272,     0,  2653,  2654,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2655,     0,     0,     0,     0,  2658,  2659,     0,     0,
       0,     0,  2661,  2662,  1273,     0,     0,     0,     0,     0,
       0,     0,  2861,     0,     0,  2864,     0,     0,     0,     0,
       0,     0,     0,     0,  2868,     0,     0,     0,     0,     0,
       0,  1274,     0,     0,     0,     0,     0,     0,     0,     0,
    2881,     0,     0,  2884,     0,     0,  2698,     0,     0,     0,
    2889,     0,     0,  2892,  2893,     0,     0,  2705,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1275,     0,  1276,
       0,     0,     0,     0,     0,  1277,  1278,     0,     0,  1565,
    1566,  1567,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1279,  1280,  2942,  2943,     0,     0,     0,     0,
       0,     0,     0,     0,  1281,  1282,     0,     0,     0,     0,
    2721,     0,  1568,  1569,     0,     0,  1570,     0,     0,     0,
       0,     0,     0,  1571,     0,     0,     0,  1572,     0,     0,
       0,  1573,     0,     0,  2740,  1283,     0,  1284,   121,     0,
       0,  1574,  1575,     0,     0,     0,     0,     0,     0,  1576,
    2971,     0,  1285,     0,  1286,     0,     0,     0,     0,     0,
    1577,  1287,  2759,     0,     0,     0,     0,  2763,     0,     0,
       0,   121,     0,  2768,     0,     0,     0,     0,  2772,  1578,
    1579,     0,  2775,  1580,  2777,     0,  2779,     0,     0,  2782,
       0,  2784,     0,     0,     0,  1288,     0,     0,     0,     0,
       0,     0,     0,  1581,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   123,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1582,     0,   124,
       0,   121,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  3027,     0,  1583,     0,     0,     0,
       0,     0,   124,     0,     0,     0,  1584,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   587,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  3048,     0,
       0,     0,     0,     0,     0,     0,     0,   126,     0,  3059,
       0,     0,     0,     0,     0,   121,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1585,
       0,  1586,   124,     0,     0,     0,     0,  1587,  1588,     0,
     126,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1589,     0,  1632,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1590,     0,     0,
       0,     0,  3115,     0,     0,     0,  3121,     0,     0,     0,
       0,     0,     0,     0,     0,   132,  2933,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1591,     0,  1592,
     126,     0,  2945,     0,     0,     0,   124,     0,     0,     0,
       0,     0,  1593,   131,     0,     0,     0,     0,   132,     0,
       0,     0,     0,  1594,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  3138,  3139,     0,  3141,     0,     0,     0,
       0,  3143,  3144,     0,     0,     0,     0,  2966,  3147,     0,
       0,     0,     0,     0,  2973,     0,     0,  1595,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   126,     0,     0,     0,   132,     0,
       0,  2980,     0,  2982,     0,  3177,     0,     0,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,     0,     0,     0,     0,
    3201,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,     0,
       0,     0,   132,     0,  3026,   588,     0,     0,     0,     0,
    3030,     0,     0,     0,  3032,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    3038,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  3248,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3258,  3093,  3094,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  3269,     0,     0,  3272,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,     1,     0,     0,     2,     0,     0,     3,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     4,     0,     0,     0,     0,     0,     5,
       6,     0,     0,     0,     7,     8,     9,     0,     0,     0,
       0,     0,     0,     0,    10,     0,     0,     0,     0,     0,
       0,    11,     0,    12,    13,     0,     0,     0,     0,     0,
       0,     0,     0,    14,    15,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  3157,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    16,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    17,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    18,     0,     0,     0,     0,     0,    19,     0,
       0,     0,    20,     0,     0,     0,    21,    22,     0,     0,
       0,     0,    23,    24,     0,     0,    25,     0,     0,     0,
       0,     0,    26,     0,     0,     0,     0,     0,    27,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    28,
       0,     0,     0,    29,    30,    31,     0,     0,    32,    33,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    34,     0,     0,     0,    35,     0,     0,     0,     0,
       0,     0,     0,  3233,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    36,     0,    37,
      38,     0,     0,     0,     0,     0,     0,  3245,     0,     0,
       0,     0,    39,     0,    40,     0,   192,     0,     0,   193,
       0,    41,   194,     0,     0,    42,     0,     0,     0,    43,
       0,    44,    45,     0,    46,     0,     0,     0,     0,    47,
       0,     0,     0,   195,     0,     0,     0,   196,   197,   198,
       0,     0,     0,     0,  3271,    48,     0,   199,     0,   200,
       0,    49,     0,     0,   201,     0,   202,   203,   204,     0,
       0,     0,     0,     0,   205,  3285,   206,     0,  3286,     0,
      50,     0,    51,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    52,     0,    53,     0,     0,
       0,     0,     0,     0,    54,     0,     0,    55,    56,     0,
       0,   207,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   208,     0,     0,     0,     0,     0,     0,    57,     0,
     209,     0,   210,   211,     0,   212,   213,    58,     0,   214,
       0,  1221,     0,   215,     0,   216,  1222,     0,     0,     0,
       0,   217,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   218,   219,     0,     0,     0,   220,     0,     0,     0,
       0,     0,     0,     0,   221,  1677,     0,     0,   222,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     223,     0,   224,     0,     0,     0,     0,     0,     0,   225,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   226,     0,   227,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   228,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   229,     0,   230,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   231,     0,     0,     0,     0,
       0,     0,     0,   232,     0,     0,     0,     0,     0,   233,
       0,   234,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     235,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,  1678,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162
};

static const yytype_int16 yycheck[] =
{
       3,  1415,   514,   560,  1769,  1419,    56,  1099,    11,   832,
     827,   828,   524,    16,  1508,  1253,    37,  1087,  1088,  1089,
     323,    16,  2013,    16,  2015,     4,  1783,     5,     5,     4,
       0,     5,    34,     5,    37,  1449,  1450,  1451,     4,     3,
       4,     5,     4,    46,     3,     4,     4,     3,     4,  1806,
       5,    27,    55,    34,  1146,    58,     4,    39,    61,    64,
     106,     5,    65,    16,     5,    68,     3,     4,   149,    51,
      73,    74,     3,     4,    77,    66,    16,    80,    81,    28,
       4,    84,    28,     5,    87,    88,    18,     4,    91,    47,
     220,    94,    50,    21,    97,     3,     4,    72,    21,    42,
      82,  1171,  2983,     3,     4,   156,   127,     5,    13,    27,
     113,   114,   115,   116,   117,   118,  1211,   186,   116,  1214,
      26,     3,     4,   168,     5,    16,    84,    16,    21,   328,
    2461,   134,   247,   192,    92,    53,   108,    61,    56,     5,
    1235,   225,     4,     5,   116,    95,   122,  2478,  2479,  2480,
      68,    47,  2483,    72,  2485,  2486,    86,   132,  2489,  2490,
    2491,    66,   113,  2494,  2495,   295,   169,    33,  2499,    20,
    2501,  2502,    35,  2504,   132,    93,    50,   220,     4,   200,
      11,   202,     4,   204,   205,     4,   168,     3,     4,     3,
       4,     4,   195,   111,   215,    34,   280,   200,   172,    95,
      15,   260,   160,   284,     3,     4,   155,    62,   187,   155,
      72,   232,   188,     4,     5,     4,   107,   123,     3,     4,
       3,     4,    38,     4,    38,   266,   224,    58,   178,  3110,
     211,   213,    89,   139,    96,    16,   305,   352,   156,   323,
     180,  3122,     4,     5,   287,     4,    72,   136,    79,   242,
     301,   173,   174,   298,   300,   214,   231,    66,   309,    18,
     226,   219,     5,   214,   219,   240,   241,   197,   234,   235,
     132,   326,   275,   231,     5,   218,   335,   214,   109,     3,
       4,    70,   240,   241,    21,  2616,   289,   285,  2619,    21,
     221,   146,     4,  2624,   252,   157,   254,  2628,   274,   349,
     131,   233,   191,   220,   135,   310,   132,   310,   311,   275,
     292,   133,   217,     3,     4,  1138,  2647,   291,     4,   150,
     302,   342,   324,   219,   327,   283,   329,   251,   147,     4,
      66,   237,   148,    66,   148,   326,   339,   340,   219,   342,
     343,   132,   345,   324,   285,   298,   274,   340,     4,   255,
     326,   274,   355,   242,   298,   310,   238,   287,   328,    21,
      72,   283,   353,   875,   262,   368,   369,   342,   330,   231,
     132,   353,   211,   132,   352,   352,   348,   351,   240,   241,
     359,   274,   330,   339,   342,   329,    72,    69,   352,   392,
     322,   350,   395,   396,   343,   398,     4,   343,   303,   402,
     403,   359,    72,    27,   399,   231,   261,     5,   339,   314,
     413,   414,  2743,   350,   240,   241,    66,   420,   393,   270,
     132,   276,   425,   426,    66,   400,   401,   226,   394,   310,
     433,   339,   735,   115,   437,   393,   395,   396,   312,   339,
     231,   172,   400,   401,    21,  2776,   132,   352,   261,   240,
     241,   340,     4,   456,   457,  1278,     4,   132,   395,   396,
     463,   464,   465,   466,   467,   468,   323,   470,  1538,   231,
     473,   474,   231,  1296,   233,   260,  1546,   260,   240,   241,
     342,   240,   241,     4,   402,   324,   348,    49,   150,  1727,
     214,   397,   513,   496,  2251,   350,   220,   500,   122,  1913,
    1994,    72,   505,   506,   507,   508,   509,   510,   339,   512,
      72,   514,   515,   516,     4,  1332,   342,   326,  1756,   231,
     339,   524,   525,   339,   132,   339,   339,    89,   240,   241,
    2861,   393,  1044,  2290,    43,    43,   398,   274,   400,   401,
     339,  1779,   274,   267,   353,   231,     5,  1364,     5,    70,
    2881,   342,     4,   178,   240,   241,   231,   348,  2889,    96,
     291,  2892,  2893,   322,   188,   240,   241,   393,   359,    26,
     260,   295,    29,   144,   400,   401,     5,    61,   102,  1091,
     342,   584,   585,   342,   132,   210,    33,   608,    48,   271,
     326,    43,    27,   326,     4,    13,    14,  1692,   122,   602,
    1695,    69,   393,   266,    64,   176,   288,   289,    95,   400,
     401,    66,   274,   122,   122,   309,     5,   353,     3,     4,
     353,   219,    55,   231,    13,    14,   350,     0,   190,    89,
     342,   393,   240,   241,   393,   638,    15,   687,   400,   401,
       5,   400,   401,   664,    91,   307,     4,   115,    66,   109,
     274,    61,     4,    38,   101,   330,   342,    32,    43,     3,
       4,   108,    66,     3,     4,   394,   123,   342,   220,   129,
     122,   395,   396,   133,    32,   108,   326,    66,   133,     4,
     683,   393,   139,   231,   326,   155,   119,   122,   400,   401,
     214,   178,   240,   241,     3,     4,  3027,   274,   269,    43,
     129,     5,   326,   353,    66,   165,   166,   393,     5,   391,
     392,   353,   221,   221,   400,   401,    66,  3048,   393,   152,
      64,   173,   174,   180,   774,   400,   401,   279,   103,   133,
     733,   201,   782,    12,   342,   287,     5,   122,    14,    15,
     743,     3,     4,   793,   173,   174,    22,   797,  2739,     5,
     145,   801,    66,   200,    30,     3,     4,   328,     4,   809,
     219,     4,    38,   148,    95,  1588,    70,   251,   228,   221,
     222,   133,    66,    33,   322,   337,  1599,    95,   122,   239,
     237,    13,    14,   133,    60,   393,    36,    95,   131,   155,
     219,   353,   400,   401,   342,   304,   304,    27,   255,   217,
     218,     5,    78,   271,   807,    61,   253,  3138,  3139,   184,
    3141,     5,  3143,  3144,   139,    71,  3147,     3,     4,   133,
     288,   289,   260,   826,   182,   260,   829,     4,   217,   218,
     298,   283,     3,     4,    66,   201,   221,    32,    86,   133,
     219,   251,   280,   290,   847,   393,   225,   178,    66,   309,
     310,   221,   400,   401,   283,    66,   859,    43,   137,   314,
     178,   864,   865,   866,   867,   260,   129,   870,   118,   872,
     178,   874,   875,   876,    95,   332,   323,   221,  3209,     5,
       4,   310,  1394,   226,   178,   303,   226,    13,    14,   247,
      61,  3183,   122,   155,     3,     4,   314,   315,   174,   175,
     176,   177,   178,   179,   180,   181,   182,   183,   341,     0,
     314,   236,   287,     4,   303,   133,   274,   967,   293,     5,
       3,     4,   133,   391,   392,   314,   315,  3258,   388,   238,
     319,   326,    43,   390,   352,     4,   122,   216,    72,   201,
      66,    13,    14,  3235,    43,  2037,  2016,    69,   951,   197,
     953,    66,   314,   193,   339,   958,   959,   178,   961,   962,
     963,   964,   965,   352,   314,     3,     4,  2381,  2382,  2383,
    2384,  2385,  2386,  2387,  2388,  2389,   979,   980,    35,    49,
      49,    64,   232,   986,   987,   217,   218,   182,    72,   333,
       5,  2229,   328,   115,    66,   251,   173,   174,    13,    14,
     314,    70,    72,    72,  1007,  1008,  1009,  1010,  1011,     4,
    1013,   122,  1015,  1016,     5,   291,    11,   139,   133,    89,
     314,  2259,     4,   122,    97,   163,    13,  2122,   326,   138,
     260,  1543,   308,   309,    66,   221,  1039,  1040,  1041,   287,
    1043,  1044,  1045,   181,  1047,   222,    15,     5,  1069,  2144,
    2288,    66,   247,  1870,   214,    13,    14,     4,     5,  2154,
     220,    66,  2157,   133,   116,   341,  1069,    49,  1071,  2164,
      52,   303,    78,    20,    13,    14,    72,   145,  3053,   274,
     251,  1084,   314,   315,  2179,    66,   267,  2182,  1091,  1092,
      72,   217,   218,     5,  1097,  2190,   314,  3072,  2193,    91,
     138,   133,   327,   314,    16,    72,   283,   267,    66,    91,
     221,  1114,   388,   389,   390,  1118,   108,   393,    65,    97,
     352,    80,   221,    33,   192,    72,   108,    66,   133,  1132,
    1133,  1134,   114,    22,    81,   295,    83,  1140,   208,   208,
       5,    88,    13,    14,    91,   217,   218,  1150,    66,   271,
      97,     4,   133,    27,   101,    66,     4,    66,   156,   435,
       5,   108,  1165,    66,     5,    54,   288,   289,    57,   116,
       4,  1221,   224,    66,    66,     3,     4,   303,   125,     4,
    2418,  1184,    66,     4,     4,   167,    59,   193,   314,   315,
     350,   178,   260,   319,     5,    66,     5,   144,     5,   314,
    1219,    90,   217,   218,    32,   275,   275,  1226,   190,  1220,
     106,    13,    14,     4,     5,   133,  1227,     3,     4,    13,
      14,   168,   133,   210,   133,    98,   352,     3,     4,    20,
     133,   303,   121,   285,     4,   124,   396,     5,     5,   186,
     133,   133,   314,   315,     5,    13,    14,  3222,   122,   133,
      90,     5,   199,   200,  3229,     5,   326,   326,   326,   217,
     218,     4,   173,   174,    66,     4,     5,   337,   337,   391,
     392,  1274,    66,     4,    65,   281,    96,   224,   217,   218,
     352,    72,   314,   353,     4,   158,   292,     4,   303,    27,
       5,  2361,  1295,    72,    70,  3060,    24,    25,    66,   314,
     315,    96,  1305,   301,   319,     4,   253,     3,     4,   314,
     101,   309,  3287,   133,  3289,   133,     3,     4,   192,  1322,
     267,  1324,   269,     5,   306,     4,  1329,  1330,  1331,   108,
     170,     4,   127,   314,   125,   114,  1339,   352,   285,  1342,
     226,  1344,     4,   290,     4,   303,   217,   218,   234,   235,
       4,   298,   138,   144,   336,   337,   314,   315,  1361,   306,
    1363,   319,     3,     4,   303,    61,   232,   349,  1371,  1372,
     161,   353,   283,   262,    61,   314,   315,   168,   106,     3,
       4,   328,     5,  1386,   122,   176,   260,  1390,  1391,   275,
    2460,  1394,  1395,  1396,   352,     4,   314,   344,   345,  1402,
     347,  1404,   168,   314,  1407,   314,  1409,   226,   297,     4,
     283,   314,     4,   352,  2484,   217,   218,   212,   258,   259,
       4,   314,   314,   217,   218,  1475,     4,     3,     4,   208,
     314,  2669,   303,   273,   229,    11,     4,  2675,    45,    46,
      64,   388,  2680,   314,   315,     3,     4,   238,    90,   217,
     218,   727,  1455,     4,   192,     3,     4,  1460,    16,     4,
       5,  1464,     4,  1466,  1467,  2560,  1487,    39,  1471,   745,
       4,   262,     3,     4,  2569,     4,   267,     4,   269,    51,
     320,   352,     4,  2578,  1487,     5,  1489,   253,  1491,  1492,
    1493,  1494,     4,     5,  1497,  1498,   275,  1500,  1501,     8,
    1503,   303,  1505,    10,   299,  1508,   297,   298,   394,   303,
      82,     5,   314,   315,   394,   306,    64,   309,  1521,   193,
     314,   315,   260,     3,     4,  1528,   392,  1548,   170,  1532,
    1533,  1534,   298,   154,   400,   303,   402,   328,     4,   642,
    1543,  1544,   645,   646,  1547,  1566,   314,   315,     4,     5,
     352,   319,  1555,   348,  1557,   831,    58,  1560,   352,     4,
     836,     3,     4,    43,   359,     3,     4,     3,     4,    11,
     349,     4,   193,   849,   353,     4,     5,    79,   344,     4,
       5,   202,    27,   202,   352,  2655,    37,   193,   195,   196,
      49,     4,     5,    52,    96,    40,   168,   388,     3,     4,
       5,     6,     7,     4,  1607,    43,  1609,   109,    53,  1612,
    1613,     4,  1615,    72,  1617,   225,   258,   259,  1200,  1201,
     227,  1624,    67,    68,   225,  1628,     5,    22,  2698,   131,
       5,   273,    27,   135,  1637,  2705,    22,     3,     4,     5,
       4,   213,   122,   502,   503,    30,     3,     4,   150,   108,
     225,     8,     9,    10,     4,   114,     4,     4,    53,    54,
     225,    56,    57,     4,  2902,     4,   117,   260,    54,   215,
      72,    57,  2898,    68,    60,  2901,   952,  2903,   320,   215,
    2918,     3,     4,     5,   122,  2923,     5,    82,    83,    72,
      72,   142,   143,  2919,  2920,    90,     5,   199,    93,   261,
     151,     4,  1723,     4,    90,  2775,   225,  2777,   167,  2779,
       4,     4,  2782,  2939,  2784,     4,   111,     3,     4,     5,
     292,  1724,  1725,  1726,   175,   120,   121,     5,     4,   124,
     302,     5,    30,     5,   185,   121,     3,     4,   124,     6,
       7,    95,    95,  1746,    95,     5,    95,  1023,  1751,     4,
       4,     3,     4,   325,     3,     4,     5,     6,     7,     5,
       5,   156,   334,     5,     5,     4,   320,    19,     5,   154,
     108,     4,     4,    16,  1777,  1778,     3,     4,     5,     6,
       7,   353,     5,     4,   169,  1788,    16,   232,     5,     4,
    1793,     4,     4,   106,     5,  2307,     5,  1800,   243,   244,
     245,   246,   197,    95,    95,    95,     4,    95,     5,    61,
       5,     5,  1815,   198,     4,     4,     4,   202,  1821,     5,
       5,     5,  1825,     5,  1827,  1828,     4,  1830,  1831,  1832,
      19,  1834,     4,     4,  1837,  1838,  1839,     5,  1841,  1842,
    1843,  1844,  1845,  1846,  1847,  1848,     5,   306,     5,  1852,
    1853,  1854,  1855,     4,    43,  2367,   154,     4,   110,  1862,
    1863,    11,    70,  1866,  1867,  1868,     5,   262,    11,  1872,
    1873,   169,    61,   268,     4,  2945,   262,   336,   337,   264,
       4,     4,     4,  1886,  1887,     5,  1889,  1890,     5,     4,
     349,   286,     4,   338,   353,     4,    41,     5,     4,     4,
     198,     5,   297,     5,   202,   187,     5,     4,   178,   178,
       4,   297,     5,     4,    41,  2427,   320,   297,   330,   297,
       5,   110,   322,   308,     4,     4,   178,     4,   274,     5,
       5,     5,   317,   318,   329,   330,     5,     5,     4,     4,
     311,     5,   328,   132,     5,     5,   311,     5,     5,     5,
       4,     4,  1973,     5,     5,     5,     5,     5,  1961,   354,
    1963,  1964,     5,     4,     4,  1968,   264,     5,     5,     4,
    1973,  1974,     5,  1976,  1977,  1978,     5,  1980,  1981,     5,
    1983,  3219,  1985,  1986,     5,  1988,  1989,     5,  1991,   178,
    1993,  1994,     5,    13,     5,   274,     5,   274,   116,   251,
     116,   274,     4,  2006,   256,    72,   274,   402,   274,    43,
     308,  2014,     5,   116,   242,    43,  2019,  2020,   280,   317,
     318,    88,  2025,   242,     5,     4,  1302,     5,  2049,     5,
      97,  2034,   221,    60,     4,   242,   242,     4,     4,     4,
    2061,   108,   231,     5,  2065,     5,     5,     5,     5,   122,
     122,   240,   241,     4,   274,     5,     5,     5,     4,    11,
       5,     5,   251,     4,    11,     5,     5,   256,  2071,     4,
     274,     5,     5,     4,   274,     5,     5,   144,     4,     4,
     260,     5,     5,     5,  1360,     5,     5,     4,     4,     4,
       4,     4,   192,     5,  2097,  2098,     4,     0,  1374,     5,
    2103,   168,     4,   238,   274,   274,  2109,   359,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,   225,   274,   285,     4,     4,
       4,  2653,  2654,     4,     4,  2657,  2658,     5,     4,  2661,
    2662,     5,     5,   342,     5,   311,     5,   224,     5,     5,
       4,     4,   260,     5,     4,     4,     4,   274,     5,   358,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,     5,    13,
       5,     5,   269,     5,   393,     5,     5,   356,     5,  2721,
     356,   400,   401,     4,     4,   274,     4,     4,     4,   274,
       4,  2224,  2225,     4,  2227,   356,    15,   356,     4,     4,
     260,   298,     5,     5,    23,     5,     4,   260,   260,  1515,
    1516,    37,     5,   260,   260,     4,     4,   102,     5,     4,
       4,    66,     5,     5,     5,     5,     4,  2260,  2261,  2262,
    2263,  2264,  2265,  2266,  2267,  2268,     5,     5,     4,  3092,
       5,     5,     4,   846,     5,     5,     4,     4,   345,     5,
     347,  2284,     5,  2286,     5,     5,     4,   311,     5,     5,
       4,     4,     4,   403,     5,     5,     4,     4,   501,     5,
       5,     4,     4,  2306,  2307,     5,     5,     5,     4,  2312,
       5,     5,     4,     4,   129,     5,     4,     4,   133,     4,
    2323,  2324,  2325,  2326,  2327,  2328,  2329,  2330,  2331,  2332,
       4,   127,  2335,  2336,  2337,  2338,  2339,  2340,  2341,  2342,
       5,  2344,  2345,  2346,     5,  2348,  2349,     5,  2351,     5,
    2353,  2354,  2355,     4,   352,     5,     5,     5,   173,   174,
       5,     4,  3185,   178,  2367,  2368,     4,   352,     5,     5,
       4,    11,     5,     5,  2886,     5,     4,     4,     4,  2891,
       5,     5,     5,    72,    73,    74,     5,     4,   352,     5,
       5,     3,     4,   311,     5,     5,     4,     4,   403,     5,
       5,     5,     5,   199,   219,   201,   202,    19,   204,   205,
      99,     4,     4,   311,     5,     5,  2419,     5,  2421,     5,
    2423,  2933,  2425,   112,  2427,  2428,     4,  2430,     4,   403,
       5,     4,  2435,  2436,     4,  2438,  2439,     4,  2441,   128,
    2443,   237,     4,  1719,     5,     5,     5,  2468,     5,     5,
       5,     5,     4,  2456,     4,  2458,     5,     4,     4,  2462,
     256,   257,  2465,   278,     5,     5,   262,     4,   283,     4,
     266,     5,  1748,   162,     5,     4,     4,  1753,  1754,     5,
       5,     5,     4,   172,     4,     4,   100,     4,   277,  2510,
       4,   280,     4,     4,   108,   310,     5,     5,   110,   314,
       5,     4,   116,     5,     5,   194,  1782,     5,     5,  2512,
    1193,  1194,   327,     4,   203,     4,     4,     4,     4,  1795,
     134,     5,     5,     5,     4,   403,     5,   141,  1804,  1805,
       5,     5,   328,     5,   223,   331,     4,     4,  3245,     5,
    1816,     5,     5,     5,     4,     4,   342,     5,     4,     4,
       4,  1234,     4,     4,   168,     4,     4,     4,     4,     4,
     249,     4,   403,     5,  2614,   179,   178,     5,     4,   365,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,     5,     5,
       4,     4,   291,     4,     4,     4,     4,   296,     5,     4,
     224,     5,     4,   328,     5,     5,     5,  2620,   232,     4,
       4,     4,     4,     4,   313,     4,     4,   316,     4,  2632,
    2633,  2634,  2635,  2636,  2637,  2638,  2639,  2640,  2641,  2642,
    3197,  3198,     4,     4,   256,  2648,     5,   403,     4,     4,
    2653,  2654,     5,     5,  2657,  2658,   403,   403,  2661,  2662,
    2663,  2664,  2665,  2666,  2667,  2668,     4,  2670,  2671,  2672,
       4,   285,     4,  2676,  2677,  2678,  2679,     4,  2681,  2682,
       4,  2684,  2685,  2686,   298,  2688,  2689,     4,  2691,     4,
       4,  2694,  2695,     5,   490,     4,   441,     5,     4,     4,
    3109,     5,   316,     4,  2913,     5,     5,     5,   504,     4,
       4,     4,  3090,     5,     4,  2718,     5,   513,  2721,  2722,
       5,     4,     4,  2726,     4,     4,     4,     4,  2731,  2732,
       4,  2734,     5,     4,     4,   403,     5,     5,     4,   328,
       4,  3185,     5,     5,     5,     5,     4,   359,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,     5,     5,     5,     4,     4,
    3181,     5,     5,     5,    -1,    -1,   914,  2790,    -1,    -1,
      -1,   587,   588,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   600,    -1,    -1,    -1,    -1,   605,
      -1,    -1,    -1,    -1,    -1,    -1,    43,    -1,   614,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     344,    -1,    -1,    -1,    -1,    72,    -1,    -1,  1210,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2865,    -1,    -1,    -1,  2869,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2879,  2880,    -1,    -1,
      -1,   108,  2885,  2886,    -1,    -1,    -1,  2890,  2891,   116,
      -1,    -1,    -1,  2896,    -1,   122,  2899,  2900,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   409,    -1,    -1,    -1,    -1,
      -1,   707,   708,   709,    -1,   711,    -1,   144,  2921,  2922,
      -1,    -1,  2925,    -1,  2927,  2928,  2929,    -1,  2931,    -1,
    2933,  2934,    -1,    -1,    -1,  2938,    -1,    -1,    -1,    -1,
      -1,   168,    -1,    -1,    -1,    -1,    -1,    -1,  2951,    -1,
      -1,    -1,    -1,    -1,    -1,  1638,  1639,  1640,    -1,   186,
    2963,    -1,  2238,  1646,  1647,  1648,    -1,    -1,    -1,    -1,
    1653,    -1,    -1,    -1,  1657,  1658,  1659,    -1,    -1,  1662,
    1663,  2984,  1665,  1666,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   224,    -1,    -1,
      -1,    -1,    -1,  2904,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2289,    -1,    -1,  1699,  1700,    -1,    -1,
    1703,  1704,    -1,  3026,  1707,  2926,    -1,  1710,  3031,  2930,
    3033,    -1,    -1,    -1,   830,  2936,  3039,    -1,    -1,    -1,
       4,    -1,   269,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3054,    -1,    -1,    -1,    19,    -1,    -1,   285,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    3073,   298,    -1,    -1,    -1,    -1,    -1,  3080,   582,    -1,
      -1,    -1,    -1,    -1,    -1,   589,  3136,    -1,   592,    -1,
      -1,    -1,    -1,   597,    -1,    -1,    -1,   601,    -1,    -1,
      -1,    -1,    -1,   330,    -1,    -1,  3109,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   345,    -1,
     347,   348,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    19,    -1,    -1,    -1,    -1,  3140,    -1,    -1,
      -1,    -1,  3145,    -1,    -1,  3148,   110,    -1,    -1,    -1,
    3051,  3052,  3155,    -1,  3055,    -1,  3057,    44,    -1,    -1,
      47,   388,    -1,  3166,    -1,    -1,    -1,    -1,  3171,  3070,
    3071,    -1,    -1,    -1,    -1,  3076,  3077,    -1,  3079,    -1,
      -1,    -1,  3083,    -1,    -1,   689,    -1,  3088,  3089,    -1,
      -1,    -1,    -1,  3214,  3197,  3198,     4,    -1,    85,    -1,
      -1,    -1,    -1,    -1,    -1,    92,    -1,    -1,    -1,    -1,
      -1,    19,    -1,    -1,   178,    -1,   103,   104,    -1,    -1,
    3223,    -1,    -1,   110,  3227,    -1,  3247,  3230,    -1,  3250,
      -1,    -1,  1028,    -1,    -1,    -1,    -1,    -1,  3241,  3242,
    3243,  3244,    -1,    -1,    -1,    -1,  1042,    -1,  3149,    -1,
    3253,  3152,   139,    61,  3257,    -1,  3157,     3,     4,    -1,
      -1,  3264,    -1,  3266,    -1,    -1,    -1,    -1,  3169,    -1,
      -1,  3172,   159,    19,    -1,  3176,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1083,    -1,    -1,
     177,   178,   256,    -1,  1656,    -1,    42,   184,    -1,    -1,
      -1,    -1,   110,    -1,    -1,    -1,  1668,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,    -1,    -1,
      -1,    -1,   209,    -1,    -1,    -1,    -1,    -1,  1690,  1691,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3252,    -1,    19,    -1,  3256,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   110,    -1,    -1,   871,    -1,   256,
     178,    -1,    -1,    -1,   878,  3276,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1179,    -1,    -1,    -1,    -1,    -1,  3290,
      -1,    -1,  3293,  3294,    -1,   359,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,  2699,    -1,   312,    -1,    -1,    -1,    -1,
    2113,    -1,   178,    -1,    -1,    -1,   102,    -1,    -1,   326,
      -1,    -1,    -1,   251,   110,  2128,    -1,    -1,   256,    -1,
      -1,    -1,    -1,    -1,    -1,  2138,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   359,    -1,    -1,   221,    -1,    -1,    -1,    -1,
      -1,  1277,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   251,    19,    -1,    -1,    -1,
     256,    -1,   178,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   267,  1026,    -1,    -1,    -1,    -1,  2210,    -1,    -1,
      -1,    -1,  1036,  2216,    -1,    -1,    -1,  1333,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1343,    61,    -1,
      -1,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,    -1,
      -1,  1085,  1086,    -1,    -1,    -1,  1090,    -1,    -1,  1093,
     256,    -1,    -1,   339,    -1,    -1,    -1,   110,    -1,    -1,
      -1,  1105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   359,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2940,   178,    -1,    -1,  2944,    -1,
      -1,    -1,    -1,  1469,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1487,    -1,   359,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,    -1,  1518,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1526,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   251,    -1,
      -1,  1537,    -1,   256,    -1,    -1,    -1,  1251,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1554,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1566,    -1,  2134,    -1,    -1,  1571,    -1,    -1,    -1,    -1,
    2142,  2143,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2152,  2153,  3068,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2162,  2163,    -1,    -1,    -1,    -1,    -1,    -1,   321,    -1,
      -1,    -1,    -1,    -1,    -1,  2177,  2178,    -1,    -1,    -1,
    3096,    -1,    -1,    -1,    -1,    -1,  2188,  2189,    -1,    -1,
      -1,    -1,    -1,  2195,    -1,    -1,    -1,    -1,  2521,    -1,
    2523,    -1,    -1,  2205,    -1,    -1,   359,   360,   361,   362,
     363,   364,   365,   366,   367,   368,   369,   370,   371,   372,
     373,   374,   375,   376,   377,   378,   379,   380,   381,   382,
     383,   384,   385,   386,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2583,  2584,  2585,  2586,  2587,    -1,  2589,  2590,    -1,    -1,
      -1,  2594,  2595,  2596,  2597,  2598,    -1,  2600,  2601,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1723,  2611,    -1,
    2613,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1752,    -1,    -1,    -1,
      -1,  3237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1473,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1784,    -1,
      -1,  1787,    -1,    -1,    -1,    -1,  1792,    -1,    -1,    -1,
      -1,    -1,  1798,  1799,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1807,    -1,    -1,    -1,  1519,    -1,    -1,  1814,    -1,
      -1,  1525,    -1,    -1,    -1,    19,    -1,    -1,    -1,    -1,
      -1,    -1,  1536,    -1,    -1,    -1,    -1,    -1,    -1,    33,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1857,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1869,    -1,    -1,    -1,    71,    72,    -1,
      -1,    -1,    -1,    77,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   100,   101,    -1,    -1,
      -1,  2794,    -1,    -1,    -1,    -1,   110,    -1,    -1,    -1,
    2803,  2804,  2805,  2806,  2807,    -1,  2809,  2810,    -1,  2812,
    2813,  2814,  2815,  2816,    -1,  2818,  2819,    -1,  2821,  2822,
    2823,  2824,  2825,    -1,  2827,  2828,    -1,  2830,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2840,  2841,    -1,
      -1,    -1,  2524,    -1,    -1,    -1,    -1,    -1,  2851,    -1,
      -1,    -1,  2534,  2535,    -1,    -1,    -1,  1973,    -1,    -1,
      -1,    -1,    -1,  2545,   178,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2554,    -1,    -1,    -1,  2558,  2559,    -1,   193,
      -1,    -1,    -1,    -1,  2000,  2567,  2568,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2576,  2577,    -1,    -1,    -1,   213,
    2582,    -1,  2018,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2592,  2593,    -1,    -1,    -1,  2031,    -1,  2033,    17,    -1,
      19,  2603,    -1,  2605,   238,    -1,    -1,  2043,    -1,    -1,
    2046,  2047,  2048,  2049,  2050,    -1,  2052,    -1,    -1,    -1,
    2056,    -1,   256,    -1,    -1,  2061,  2062,  2063,  2064,  2065,
    2066,    -1,    -1,  2069,  2070,    -1,    -1,    -1,    -1,  2075,
    2076,  2077,  2078,    -1,    63,  2081,  2082,    -1,    -1,    -1,
    1794,    -1,  2088,  2089,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2998,    -1,    -1,   312,    -1,
      -1,    -1,    -1,    -1,  3007,    -1,    -1,    -1,    -1,   323,
      -1,   110,    -1,  3016,    -1,  3018,    -1,    -1,    -1,  3022,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   126,    -1,    -1,
      -1,    -1,    -1,    -1,  1858,    -1,    -1,    -1,    -1,    -1,
    1864,    -1,    -1,    -1,    -1,   359,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,    -1,   388,    -1,    -1,    -1,    -1,   178,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   198,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2223,    -1,    -1,
    2226,    -1,    -1,  2795,    -1,    -1,  2798,    -1,    -1,  2801,
     219,  2237,    -1,  3126,    -1,  3128,    -1,  3130,    -1,  2811,
    3133,    -1,  3135,    60,    -1,    -1,    -1,  2253,  2820,    -1,
      -1,    -1,    -1,    -1,    -1,    72,  1970,  2829,    -1,    -1,
      -1,  1975,    -1,    -1,  2836,    -1,    -1,   256,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2847,    -1,    -1,    -1,  2285,
      -1,  2853,    -1,   100,   101,    -1,    -1,    -1,    -1,  2003,
      -1,   108,    -1,    -1,    -1,    -1,    -1,  2011,    -1,   116,
      -1,    -1,    -1,  2017,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   134,    -1,    -1,
      -1,    -1,    -1,    -1,   141,    -1,    -1,   144,    -1,    -1,
    2044,    -1,    -1,    -1,    -1,    -1,    -1,  2051,    -1,    -1,
      -1,    -1,    -1,  2349,   333,    -1,    -1,    -1,    -1,    -1,
      -1,   168,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   179,    -1,    -1,    -1,  2372,    -1,    -1,    -1,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   224,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   232,  2988,    -1,    -1,    -1,
      -1,    -1,    -1,  2995,    -1,    -1,    -1,    20,    21,    22,
      -1,    -1,  3004,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3013,    -1,    -1,    -1,    -1,  2452,  3019,    -1,    -1,
      -1,  3023,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      53,    54,  2468,    -1,    57,    -1,    -1,    60,   285,  2475,
      -1,    -1,    -1,    -1,    -1,    68,    -1,    -1,    -1,    72,
      -1,   298,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    82,
      83,  2497,    -1,    -1,    -1,    -1,    -1,    90,    91,   316,
    2506,    -1,    -1,    -1,  2510,    -1,    -1,  2221,   101,    -1,
      -1,   328,    -1,   330,    -1,   108,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    -1,   120,   121,    -1,
      -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2254,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   144,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   388,    -1,    -1,    -1,   168,    -1,  2291,  2292,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2305,    -1,    -1,    -1,    -1,  2310,  2311,    -1,    -1,
      -1,    -1,  2316,  2317,   197,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2618,    -1,    -1,  2621,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2630,    -1,    -1,    -1,    -1,    -1,
      -1,   224,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2646,    -1,    -1,  2649,    -1,    -1,  2360,    -1,    -1,    -1,
    2656,    -1,    -1,  2659,  2660,    -1,    -1,  2371,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   260,    -1,   262,
      -1,    -1,    -1,    -1,    -1,   268,   269,    -1,    -1,    20,
      21,    22,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   285,   286,  2700,  2701,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   297,   298,    -1,    -1,    -1,    -1,
    2424,    -1,    53,    54,    -1,    -1,    57,    -1,    -1,    -1,
      -1,    -1,    -1,    64,    -1,    -1,    -1,    68,    -1,    -1,
      -1,    72,    -1,    -1,  2448,   328,    -1,   330,    19,    -1,
      -1,    82,    83,    -1,    -1,    -1,    -1,    -1,    -1,    90,
    2756,    -1,   345,    -1,   347,    -1,    -1,    -1,    -1,    -1,
     101,   354,  2476,    -1,    -1,    -1,    -1,  2481,    -1,    -1,
      -1,    19,    -1,  2487,    -1,    -1,    -1,    -1,  2492,   120,
     121,    -1,  2496,   124,  2498,    -1,  2500,    -1,    -1,  2503,
      -1,  2505,    -1,    -1,    -1,   388,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   144,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    61,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   168,    -1,   110,
      -1,    19,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2860,    -1,   197,    -1,    -1,    -1,
      -1,    -1,   110,    -1,    -1,    -1,   207,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    64,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2894,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   178,    -1,  2905,
      -1,    -1,    -1,    -1,    -1,    19,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   260,
      -1,   262,   110,    -1,    -1,    -1,    -1,   268,   269,    -1,
     178,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   286,    -1,    61,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   298,    -1,    -1,
      -1,    -1,  2968,    -1,    -1,    -1,  2972,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   256,  2690,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   328,    -1,   330,
     178,    -1,  2706,    -1,    -1,    -1,   110,    -1,    -1,    -1,
      -1,    -1,   343,   251,    -1,    -1,    -1,    -1,   256,    -1,
      -1,    -1,    -1,   354,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  3029,  3030,    -1,  3032,    -1,    -1,    -1,
      -1,  3037,  3038,    -1,    -1,    -1,    -1,  2751,  3044,    -1,
      -1,    -1,    -1,    -1,  2758,    -1,    -1,   388,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   178,    -1,    -1,    -1,   256,    -1,
      -1,  2785,    -1,  2787,    -1,  3081,    -1,    -1,   359,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,    -1,    -1,    -1,    -1,
    3116,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,    -1,
      -1,    -1,   256,    -1,  2858,   333,    -1,    -1,    -1,    -1,
    2864,    -1,    -1,    -1,  2868,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2884,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3214,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3233,  2942,  2943,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3247,    -1,    -1,  3250,   359,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,    44,    -1,    -1,    47,    -1,    -1,    50,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    64,    -1,    -1,    -1,    -1,    -1,    70,
      71,    -1,    -1,    -1,    75,    76,    77,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    92,    -1,    94,    95,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   104,   105,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  3059,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   140,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   153,    -1,    -1,    -1,    -1,    -1,   159,    -1,
      -1,    -1,   163,    -1,    -1,    -1,   167,   168,    -1,    -1,
      -1,    -1,   173,   174,    -1,    -1,   177,    -1,    -1,    -1,
      -1,    -1,   183,    -1,    -1,    -1,    -1,    -1,   189,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   200,
      -1,    -1,    -1,   204,   205,   206,    -1,    -1,   209,   210,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   222,    -1,    -1,    -1,   226,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  3177,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   248,    -1,   250,
     251,    -1,    -1,    -1,    -1,    -1,    -1,  3201,    -1,    -1,
      -1,    -1,   263,    -1,   265,    -1,    44,    -1,    -1,    47,
      -1,   272,    50,    -1,    -1,   276,    -1,    -1,    -1,   280,
      -1,   282,   283,    -1,   285,    -1,    -1,    -1,    -1,   290,
      -1,    -1,    -1,    71,    -1,    -1,    -1,    75,    76,    77,
      -1,    -1,    -1,    -1,  3248,   306,    -1,    85,    -1,    87,
      -1,   312,    -1,    -1,    92,    -1,    94,    95,    96,    -1,
      -1,    -1,    -1,    -1,   102,  3269,   104,    -1,  3272,    -1,
     331,    -1,   333,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   346,    -1,   348,    -1,    -1,
      -1,    -1,    -1,    -1,   355,    -1,    -1,   358,   359,    -1,
      -1,   139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   159,    -1,    -1,    -1,    -1,    -1,    -1,   389,    -1,
     168,    -1,   170,   171,    -1,   173,   174,   398,    -1,   177,
      -1,   178,    -1,   181,    -1,   183,   183,    -1,    -1,    -1,
      -1,   189,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   209,   210,    -1,    -1,    -1,   214,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   222,   183,    -1,    -1,   226,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     248,    -1,   250,    -1,    -1,    -1,    -1,    -1,    -1,   257,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   283,    -1,   285,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   312,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   331,    -1,   333,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   343,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   351,    -1,    -1,    -1,    -1,    -1,   357,
      -1,   359,   359,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     398,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,   387,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386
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
     350,   579,     4,    49,    70,    72,   208,   275,   326,   337,
     600,   326,   616,    72,   232,   392,   400,   402,   601,    42,
     221,   267,   339,   406,   416,   418,   602,     5,   348,   359,
     408,   605,    78,   193,   281,   292,   606,     4,   607,    96,
     579,     4,    70,   614,    66,   326,   353,   615,   221,   339,
     406,   619,    26,   123,   139,   237,   255,   397,   621,    55,
     108,   119,   152,   341,   643,   644,     4,    39,    51,    82,
     168,   213,   292,   302,   325,   334,   353,   435,     4,   139,
     236,   645,   339,   406,   647,    15,    23,   277,   280,   417,
     648,   266,   652,   339,   406,   653,     0,     5,   408,    64,
     406,   443,   309,     5,     4,   339,   406,   444,     5,    34,
     324,   445,   138,   406,   446,   394,   138,   406,   448,   406,
       4,   220,   279,   287,   452,   214,   350,   395,   396,   406,
     451,   408,   155,   201,   450,   226,   406,    86,   197,   287,
     406,   453,     5,   406,   406,   406,     4,   173,   174,   222,
     283,   455,     4,   406,   406,   406,   225,   280,   323,   459,
       5,   262,   460,     4,    33,   461,     5,   462,     5,   466,
       5,    33,   467,     4,    70,   468,   406,     8,     9,    10,
     406,   412,   413,   414,   415,   406,   406,    43,   122,   221,
     406,   470,   406,   221,   416,   418,   406,    37,   117,   142,
     143,   151,   175,   185,   423,   406,     4,   408,   408,   408,
     408,   408,   408,   408,   408,   408,   408,   129,     5,    72,
      58,    79,    96,   109,   131,   135,   150,   199,   479,   131,
     226,   481,   214,   220,   267,   295,   350,   395,   396,   406,
     463,   482,   328,   485,   193,   486,   154,   193,   202,   488,
      33,    71,    72,    77,   100,   101,   193,   213,   238,   312,
     323,   388,   416,   490,   406,   418,   493,    64,   333,   416,
     494,   321,   416,   418,   495,    35,   496,   416,   418,   497,
       4,   416,   418,   498,    48,    64,    89,   109,   129,   133,
     165,   166,   228,   239,   309,   310,   388,   502,   247,   352,
     508,    72,     5,    97,    66,   326,   353,   516,    66,   326,
     353,   515,     4,    96,   133,   500,     5,    71,   418,   499,
      15,    49,    72,    89,   190,   337,   353,   509,   579,    49,
      72,    89,   133,   208,   275,   326,   337,   353,   510,   326,
     514,    72,   267,   512,   327,    66,   326,   353,   513,    21,
     150,   274,   307,   517,    39,    51,    82,   168,   213,   292,
     302,   353,   518,   418,    97,    15,   219,   225,   525,   416,
     528,    72,    80,   531,    33,   532,    47,    95,   219,   533,
     168,   253,   298,   344,   534,   416,    17,    63,   126,   198,
     219,   333,   416,   535,     5,     5,   172,   291,   351,   416,
       4,     5,   172,   291,   416,     4,     4,   220,   538,     5,
       4,     4,   133,   406,     4,    49,    52,    72,   108,   114,
     167,   306,   336,   337,   349,   353,    72,    73,    74,    99,
     112,   128,   162,   172,   194,   203,   223,   249,   291,   296,
     313,   316,   420,     5,     4,   406,   408,     5,     5,   173,
     174,   283,   540,     5,   219,   555,     5,   542,     5,   129,
     173,   174,   219,   283,   310,   543,   102,   122,   214,   559,
       5,   554,     5,   219,   310,   557,     5,   219,   310,   558,
       5,   219,   556,     4,     5,   408,   408,   406,   406,     5,
       4,     5,    20,    65,    72,    81,    83,    88,    91,    97,
     101,   108,   116,   125,   144,   168,   186,   199,   200,   224,
     253,   267,   269,   285,   290,   298,   306,   328,   344,   345,
     347,   388,   563,    72,   108,   114,   208,   275,   349,   353,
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
     298,   306,   328,   388,   573,     4,   225,     4,     4,     4,
     418,   215,   215,    72,   521,    72,   522,    72,   523,    18,
     233,   322,   519,   260,   524,   406,     5,   478,   261,   526,
     417,   423,     5,   416,   416,   416,   416,     4,     4,     4,
     408,     4,     4,   225,   406,   420,     5,   406,   408,     4,
      13,    14,    66,   217,   218,   303,   314,   315,   352,    95,
      95,    95,     5,   417,     5,     5,    13,    14,    66,   217,
     218,   303,   314,   315,   319,   352,    95,    95,   178,    95,
     178,   178,   183,   417,   546,   551,    95,   178,     5,   544,
       4,     4,    13,    66,   217,   303,   314,   352,     5,   417,
       5,    13,   178,   210,   428,   417,     5,     5,   417,     4,
     406,   417,    20,    21,    22,    53,    54,    57,    60,    68,
      72,    82,    83,    90,    91,   101,   108,   116,   120,   121,
     124,   144,   168,   197,   224,   260,   262,   268,   269,   285,
     286,   297,   298,   328,   330,   345,   347,   354,   388,    72,
      88,    97,   108,   144,   168,   224,   269,   298,   345,   347,
     320,     4,    32,   182,   247,   274,   566,     5,    69,   115,
     271,   288,   289,   391,   392,   572,   108,   564,     4,    16,
     298,   570,    43,   122,   221,   571,     4,     5,    16,   242,
     340,   406,   298,   572,   580,   139,   572,   581,    38,    43,
     122,   148,   221,   339,   406,   582,   416,   408,   100,   108,
     116,   134,   141,   168,   179,   224,   232,   285,   298,   316,
     585,    43,   122,   221,     5,   298,   329,   589,    16,   136,
     191,   242,   340,   590,   330,   408,   591,     5,   108,   116,
     348,    16,    16,     4,     5,   419,   406,   408,   406,   406,
     406,   406,   406,   406,   423,   406,   406,   415,   406,     4,
     423,     4,    43,   122,   221,   304,   610,    43,   122,   221,
     304,   611,     4,   106,     5,     5,    95,    95,    95,     4,
       5,     5,    95,     5,    95,   178,    95,   178,   625,    66,
     133,   178,   314,   629,    66,   133,   314,   640,    95,   178,
      66,   133,   314,   627,     4,    66,   133,   314,   626,     5,
       5,     4,     5,     5,     4,     4,     5,     5,     5,   406,
     322,   408,   437,   406,   406,   406,   406,   406,     4,   406,
     646,   406,   406,   417,    70,     4,     4,     5,     4,     4,
       5,     4,   106,   300,   424,   406,   406,    11,     5,    11,
     406,   406,    11,     4,    11,     4,     4,   406,   406,   406,
     406,   406,     4,   406,     5,   406,    32,   406,   457,     5,
       4,     4,    16,     4,   408,     4,     4,   423,     5,   416,
       4,   423,   406,   406,   406,   416,   406,   415,   406,   406,
       5,     5,   406,   418,   406,     4,   416,   406,   423,   423,
     424,   424,   424,   423,   415,   406,   423,   406,   409,   506,
     187,     5,     4,   423,   178,   178,     4,     5,     4,     4,
     406,   501,    41,    41,   406,    20,    21,    22,    53,    54,
      57,    64,    68,    72,    82,    83,    90,   101,   120,   121,
     124,   144,   168,   197,   207,   260,   262,   268,   269,   286,
     298,   328,   330,   343,   354,   388,    72,   144,   176,   269,
     328,   320,    32,   182,   247,   274,   574,   406,   238,   406,
     575,    16,   406,   297,   585,   297,   238,   406,   576,   330,
     577,    16,   107,   409,   406,   322,   520,   406,     5,   424,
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
     406,   406,   415,   406,   406,     4,   406,   406,   122,   406,
     406,   122,     4,    45,    46,   195,   196,   227,   434,   434,
      66,   133,   314,   637,    66,   133,   314,   634,    66,   133,
     314,   631,   434,     5,    66,   133,   314,   628,    66,   133,
     314,   639,    66,   133,   314,   638,    66,   133,   314,   636,
      66,   133,   314,   635,     5,     5,    66,   133,   314,   630,
       4,     5,     5,     4,    66,   133,   314,   633,    66,   133,
     314,   632,     5,     5,     4,     5,     5,     4,   434,   434,
     434,   406,   406,   406,   406,   406,     4,   416,   406,   423,
     417,     5,     5,    11,   406,   416,   418,   406,    11,   406,
     406,   406,    64,   406,     4,   406,   406,     4,   406,   406,
       5,   406,     5,   406,   457,     5,     5,    50,   312,   465,
       5,   408,   408,   416,   423,     4,   406,     4,     4,     4,
     423,   416,   406,   406,   406,   406,   423,   416,   424,   415,
     406,     4,   424,   406,     4,   418,     5,    24,    25,   106,
     425,     4,   416,   406,   406,     4,   406,     5,    90,   170,
     258,   259,   273,   320,   416,   418,   274,   274,   274,    21,
     274,   416,   274,    27,   122,   188,   274,   326,    28,   155,
     343,    21,   274,   274,   274,    21,   274,    27,   122,   192,
     260,   192,   156,   301,   309,   260,   192,   260,   335,   585,
     145,   192,   260,   326,     4,   285,    27,   122,   192,   260,
     585,   238,    16,   399,   406,   406,   406,   406,   406,   406,
     225,     4,   406,   406,    20,   270,   529,     4,     4,   406,
     428,   428,   428,     4,   428,   428,   428,    13,    14,    66,
     217,   218,   303,   314,   315,   352,   428,     5,   427,   428,
     428,   428,   428,   428,     4,   428,   428,     4,   427,    13,
      14,    66,   217,   218,   303,   314,   315,   352,     5,    13,
      14,    66,   217,   218,   303,   314,   315,   319,   352,    13,
      14,    66,   217,   218,   303,   314,   315,   352,     5,   547,
       5,   550,     5,     5,    13,    14,    66,   217,   218,   303,
     314,   315,   319,   352,     5,    13,    14,    66,   217,   218,
     303,   314,   315,   319,   352,   311,     5,     5,     5,   427,
     427,   426,     4,     4,   426,     5,     4,     4,   428,   428,
       4,   428,   428,     5,   428,    13,     5,   428,     5,     5,
     408,   416,   418,     5,   406,   406,     5,   406,     5,   411,
     116,   224,   285,   116,   224,   285,     5,   406,   408,     4,
      27,    40,    53,    67,    68,   232,   243,   244,   245,   246,
     338,   429,     5,   406,   416,   408,   408,     5,     5,   411,
     274,   274,    21,   274,    21,   274,   274,    21,   274,   356,
     356,     4,     4,     4,     4,   565,     4,     4,     4,   356,
     356,     4,     5,     4,   406,     5,   406,     5,   411,   408,
     429,   416,   416,   406,     5,    27,    53,    56,    68,    93,
     111,   156,   402,   430,     4,   416,   406,   423,   408,     5,
     416,   416,   406,   408,   408,   429,   416,   416,   406,   408,
       5,   406,     5,   406,   260,   260,   406,   406,   260,   406,
     260,   406,   406,     4,   568,   406,   260,   260,   406,   406,
     406,   260,   406,    61,   406,   406,   406,    61,   406,     5,
     352,   406,   569,   406,   406,   260,   406,   406,   406,   406,
     416,   423,     5,     4,     4,   406,   406,   423,   406,   406,
     406,   416,   572,   406,   406,     5,     4,   406,   406,   406,
     406,     5,     5,     4,     5,     5,     4,     5,     5,     4,
     434,     5,     5,     4,     5,     5,     4,     5,     5,     4,
       5,     5,     4,     5,     5,     4,     4,     4,     5,     5,
       4,     4,     5,     5,     4,     5,     5,     4,   406,   406,
     406,   406,   423,   406,   416,   418,   406,   423,   406,   406,
     406,   406,   406,     5,   406,   406,   406,     4,   406,   406,
       5,   406,     5,   406,   457,     4,     4,     4,   416,     4,
     423,     4,   406,   423,   154,   202,   421,   406,   421,   424,
     423,   416,   406,   406,     4,   406,   416,   416,   406,   409,
       5,     5,     5,     5,     5,   102,   416,   423,   416,   416,
     416,   416,   418,   416,   423,   416,   416,   416,   418,   416,
     416,   416,   416,   418,   416,   416,   416,   406,   416,   416,
     416,   416,   416,   416,   416,   416,   102,   406,   406,     4,
     406,     5,   406,   428,     5,     5,     5,   426,     4,     4,
       5,     5,   428,   427,     4,   428,     5,     5,     5,   427,
     427,   426,     4,     4,     5,   311,     5,     5,     5,   427,
     427,   426,     4,     4,   426,     5,     5,     5,     5,   427,
     427,   426,     4,     4,     5,    13,    14,    66,   217,   218,
     303,   314,   315,   352,    13,    14,    66,   217,   218,   303,
     314,   315,   352,    13,    14,    66,   217,   218,   303,   314,
     315,   352,   311,     5,     5,     5,   427,   427,   426,     4,
       4,   426,     5,   311,     5,     5,     5,   427,   427,   426,
       4,     4,   426,     5,   427,     4,     4,   427,     4,     4,
     428,     5,   428,     5,     5,   423,   416,   406,   406,   416,
     406,     5,   411,     5,   416,   408,   429,     5,   416,   423,
       5,   411,   406,   406,   406,   406,   406,   406,   406,   406,
     406,     4,     4,     5,     4,     4,   406,   416,   406,     5,
     411,   408,   429,   423,   423,   423,   406,   415,   423,   423,
     406,   423,   423,   406,   406,   406,   406,   406,   406,   406,
     406,   406,   406,   578,   586,   406,   406,   406,   406,   406,
     406,   406,   406,   352,   406,   406,   406,   352,   406,   406,
     416,     5,   406,   406,   406,   406,     4,     4,   423,   424,
       5,     5,   415,   406,     4,   423,   416,     4,   434,   434,
     434,   434,   434,   434,   434,   434,   434,   411,   406,   406,
     406,   423,   406,   415,   406,   406,    11,     5,     5,   406,
     406,   406,   406,     5,   406,     4,   406,     4,     4,     4,
     423,     4,     4,   416,   406,   406,   424,   425,   406,     5,
     406,   416,   418,     5,     5,     5,     5,     5,   416,   423,
     425,   425,   425,   423,   425,   424,   425,   425,   423,   425,
     425,   425,   423,   425,   425,   423,   416,   423,   425,   423,
     425,   425,   423,   425,   423,   416,     4,   416,   418,     5,
     406,     4,   428,   428,   427,     4,   427,   427,     4,     4,
     427,     4,   427,     5,     5,     5,   427,   427,   426,     4,
       4,     5,     5,     5,     5,   427,   427,   426,     4,     4,
       5,     5,     5,     5,   427,   427,   426,     4,     4,     5,
     427,   428,   428,   428,   428,   428,     4,   428,   428,     4,
     427,   427,   428,   428,   428,   428,   428,     4,   428,   428,
       4,   427,   427,     4,     4,     4,   428,   428,   417,   425,
       4,   416,   425,   406,   416,     4,   425,   425,   416,     4,
     406,   406,   406,   406,   406,   406,   406,   406,   406,   406,
     406,   416,   425,   406,   416,     4,   415,   415,   424,   416,
     415,   415,   416,   416,   415,   415,   406,   406,   406,   406,
     406,   406,   411,   406,   406,   406,    60,    72,   101,   144,
     328,   330,   388,   583,   584,   585,   597,   598,   411,   406,
     406,   406,   406,   411,   406,   406,     5,   406,   406,   406,
       5,   406,   406,   423,   406,   352,   410,   411,   406,   406,
     424,   408,   416,   416,   424,   423,     4,   406,   415,   406,
      64,   406,     5,     5,     4,     4,   406,   406,     4,   406,
       4,     4,     4,   421,   425,     5,   423,     4,     5,     4,
       5,   416,     5,   423,   424,   425,   424,   424,   424,   424,
     423,     5,   423,     4,   406,   428,   427,   427,     4,   427,
     428,   428,   428,   428,   428,     4,   428,   428,   427,   428,
     428,   428,   428,   428,     4,   428,   428,   427,   428,   428,
     428,   428,   428,     4,   428,   428,   427,   428,   427,     4,
     428,   428,   427,     4,   428,   427,   423,   416,   425,     4,
     423,   406,   423,   406,   406,   406,   425,     4,   423,   406,
     415,     5,   352,   425,   406,   415,   425,   425,   416,   406,
       4,   431,   431,   406,   406,   431,   411,   431,   586,   416,
     403,   403,   403,   403,   403,   403,   403,   584,   403,   411,
     431,   431,   406,   406,   411,     4,     5,   406,   586,   406,
     406,   406,   586,   406,   415,   406,     5,   586,   406,   431,
     408,   587,   588,   423,   423,   408,   424,     4,     5,   406,
       5,     4,     4,     4,     4,     4,     4,     4,     4,   406,
       4,    34,   211,   324,   473,   416,     5,    34,   211,   324,
     433,   416,     4,   473,   406,   427,   427,   428,   427,   428,
     427,   428,   428,   427,   428,   427,   406,   425,   416,   416,
     406,   416,   406,   416,   416,   406,     5,   416,   425,     4,
     586,   586,   410,   406,   586,     4,   586,   423,   565,     5,
       4,     5,     5,     5,     4,   408,     4,   586,   586,   410,
     406,     4,     5,   586,   586,   586,   406,   416,   586,   586,
     586,   587,   594,   595,   585,   592,   593,   408,     4,     5,
       5,     4,     4,     4,   214,   350,   396,   406,   463,   473,
       4,   416,   473,     4,   428,   428,   428,   428,   428,   417,
     425,   425,   406,   425,     4,   425,   425,   406,   425,   406,
     586,   586,     4,   406,   586,     5,     4,   406,   586,     4,
     406,   586,   586,   423,   594,   596,   597,   403,   593,     5,
       5,   406,   464,   406,   464,   423,   425,     4,   416,   418,
       4,   411,   410,   406,     5,   406,   410,   406,   416,   597,
     408,     5,     5,   406,   406,   406,   406,   433,     5,   416,
     418,   423,   416,   418,   586,   406,     4,   586,   406,   425,
       5,     5,   406,     5,   406,   423,   423,     4,   586,     4,
       5,     5,     5,   410,   410,   586,   586,   586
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
#line 1447 "frame/parser.Y"
    {fr->getMaskColorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 581:
#line 1448 "frame/parser.Y"
    {fr->getMaskMarkCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 582:
#line 1449 "frame/parser.Y"
    {fr->getMaskRangeCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 583:
#line 1450 "frame/parser.Y"
    {fr->getMaskViewCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 584:
#line 1452 "frame/parser.Y"
    {fr->getMaskFileNameCmd((yyvsp[(4) - (4)].integer), (Base::FileNameType)(yyvsp[(3) - (4)].integer));;}
    break;

  case 585:
#line 1455 "frame/parser.Y"
    {(yyval.integer) = 0;;}
    break;

  case 586:
#line 1456 "frame/parser.Y"
    {(yyval.integer) = (yyvsp[(1) - (1)].integer);;}
    break;

  case 587:
#line 1459 "frame/parser.Y"
    {fr->getPanPreserveCmd();;}
    break;

  case 588:
#line 1462 "frame/parser.Y"
    {fr->getRGBChannelCmd();;}
    break;

  case 589:
#line 1463 "frame/parser.Y"
    {fr->getRGBSystemCmd();;}
    break;

  case 590:
#line 1464 "frame/parser.Y"
    {fr->getRGBViewCmd();;}
    break;

  case 591:
#line 1467 "frame/parser.Y"
    {fr->getMultiColorSystemCmd();;}
    break;

  case 592:
#line 1470 "frame/parser.Y"
    {fr->getHLSChannelCmd();;}
    break;

  case 593:
#line 1471 "frame/parser.Y"
    {fr->getHLSSystemCmd();;}
    break;

  case 594:
#line 1472 "frame/parser.Y"
    {fr->getHLSViewCmd();;}
    break;

  case 595:
#line 1475 "frame/parser.Y"
    {fr->getHSVChannelCmd();;}
    break;

  case 596:
#line 1476 "frame/parser.Y"
    {fr->getHSVSystemCmd();;}
    break;

  case 597:
#line 1477 "frame/parser.Y"
    {fr->getHSVViewCmd();;}
    break;

  case 598:
#line 1480 "frame/parser.Y"
    {fr->getSmoothFunctionCmd();;}
    break;

  case 599:
#line 1481 "frame/parser.Y"
    {fr->getSmoothRadiusCmd();;}
    break;

  case 600:
#line 1482 "frame/parser.Y"
    {fr->getSmoothRadiusMinorCmd();;}
    break;

  case 601:
#line 1483 "frame/parser.Y"
    {fr->getSmoothSigmaCmd();;}
    break;

  case 602:
#line 1484 "frame/parser.Y"
    {fr->getSmoothSigmaMinorCmd();;}
    break;

  case 603:
#line 1485 "frame/parser.Y"
    {fr->getSmoothAngleCmd();;}
    break;

  case 608:
#line 1492 "frame/parser.Y"
    {fr->get3dRenderMethodCmd();;}
    break;

  case 609:
#line 1493 "frame/parser.Y"
    {fr->get3dRenderBackgroundCmd();;}
    break;

  case 611:
#line 1495 "frame/parser.Y"
    {fr->get3dScaleCmd();;}
    break;

  case 612:
#line 1498 "frame/parser.Y"
    {fr->get3dShadeCmd();;}
    break;

  case 613:
#line 1499 "frame/parser.Y"
    {fr->get3dShadeAmbientCmd();;}
    break;

  case 614:
#line 1500 "frame/parser.Y"
    {fr->get3dShadeStrengthCmd();;}
    break;

  case 616:
#line 1504 "frame/parser.Y"
    {fr->get3dShadeNormalCmd();;}
    break;

  case 617:
#line 1505 "frame/parser.Y"
    {fr->get3dShadeNormalStrengthCmd();;}
    break;

  case 618:
#line 1508 "frame/parser.Y"
    {fr->get3dBorderCmd();;}
    break;

  case 619:
#line 1509 "frame/parser.Y"
    {fr->get3dBorderColorCmd();;}
    break;

  case 620:
#line 1512 "frame/parser.Y"
    {fr->get3dCompassCmd();;}
    break;

  case 621:
#line 1513 "frame/parser.Y"
    {fr->get3dCompassColorCmd();;}
    break;

  case 622:
#line 1516 "frame/parser.Y"
    {fr->get3dHighliteCmd();;}
    break;

  case 623:
#line 1517 "frame/parser.Y"
    {fr->get3dHighliteColorCmd();;}
    break;

  case 624:
#line 1520 "frame/parser.Y"
    {fr->get3dViewCmd();;}
    break;

  case 625:
#line 1521 "frame/parser.Y"
    {fr->get3dViewPointCmd();;}
    break;

  case 626:
#line 1524 "frame/parser.Y"
    {fr->getWCSCmd();;}
    break;

  case 628:
#line 1526 "frame/parser.Y"
    {fr->getWCSMosaicCmd();;}
    break;

  case 629:
#line 1527 "frame/parser.Y"
    {fr->getWCSNameCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 630:
#line 1530 "frame/parser.Y"
    {fr->getWCSAlignCmd();;}
    break;

  case 631:
#line 1531 "frame/parser.Y"
    {fr->getWCSAlignPointerCmd();;}
    break;

  case 633:
#line 1535 "frame/parser.Y"
    {fr->gridDeleteCmd();;}
    break;

  case 634:
#line 1539 "frame/parser.Y"
    {fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (6)].integer), (Coord::SkyFrame)(yyvsp[(2) - (6)].integer),
	    (Coord::SkyFormat)(yyvsp[(3) - (6)].integer), (Grid2d::GridType)(yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].str), (yyvsp[(6) - (6)].str));;}
    break;

  case 635:
#line 1542 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (Coord::SkyFrame)(yyvsp[(2) - (5)].integer),
		      (Coord::SkyFormat)(yyvsp[(3) - (5)].integer), (Grid2d::GridType)(yyvsp[(4) - (5)].integer), (yyvsp[(5) - (5)].str), "");
	;}
    break;

  case 636:
#line 1549 "frame/parser.Y"
    {(yyval.integer)=Grid2d::ANALYSIS;;}
    break;

  case 637:
#line 1550 "frame/parser.Y"
    {(yyval.integer)=Grid2d::PUBLICATION;;}
    break;

  case 638:
#line 1553 "frame/parser.Y"
    {fr->hasAmplifierCmd();;}
    break;

  case 639:
#line 1554 "frame/parser.Y"
    {fr->hasBgColorCmd();;}
    break;

  case 642:
#line 1557 "frame/parser.Y"
    {fr->hasCropCmd();;}
    break;

  case 643:
#line 1558 "frame/parser.Y"
    {fr->hasDATAMINCmd();;}
    break;

  case 644:
#line 1559 "frame/parser.Y"
    {fr->hasDATASECCmd();;}
    break;

  case 645:
#line 1560 "frame/parser.Y"
    {fr->hasDetectorCmd();;}
    break;

  case 647:
#line 1562 "frame/parser.Y"
    {fr->hasGridCmd();;}
    break;

  case 648:
#line 1563 "frame/parser.Y"
    {fr->hasIISCmd();;}
    break;

  case 649:
#line 1564 "frame/parser.Y"
    {fr->hasIRAFMINCmd();;}
    break;

  case 651:
#line 1566 "frame/parser.Y"
    {fr->hasPhysicalCmd();;}
    break;

  case 652:
#line 1567 "frame/parser.Y"
    {fr->hasImageCmd();;}
    break;

  case 653:
#line 1568 "frame/parser.Y"
    {fr->hasSmoothCmd();;}
    break;

  case 654:
#line 1569 "frame/parser.Y"
    {fr->hasSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 656:
#line 1573 "frame/parser.Y"
    {fr->hasBinColCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 657:
#line 1576 "frame/parser.Y"
    {fr->hasContourCmd();;}
    break;

  case 658:
#line 1577 "frame/parser.Y"
    {fr->hasContourAuxCmd();;}
    break;

  case 659:
#line 1580 "frame/parser.Y"
    {fr->hasFitsCmd();;}
    break;

  case 660:
#line 1581 "frame/parser.Y"
    {fr->hasFitsBinCmd();;}
    break;

  case 661:
#line 1582 "frame/parser.Y"
    {fr->hasFitsCubeCmd();;}
    break;

  case 662:
#line 1583 "frame/parser.Y"
    {fr->hasFitsMosaicCmd();;}
    break;

  case 663:
#line 1586 "frame/parser.Y"
    {fr->hasMarkerHighlitedCmd();;}
    break;

  case 664:
#line 1587 "frame/parser.Y"
    {fr->hasMarkerSelectedCmd();;}
    break;

  case 665:
#line 1588 "frame/parser.Y"
    {fr->hasMarkerPasteCmd();;}
    break;

  case 666:
#line 1589 "frame/parser.Y"
    {fr->hasMarkerUndoCmd();;}
    break;

  case 667:
#line 1592 "frame/parser.Y"
    {fr->hasWCSCmd((Coord::CoordSystem)(yyvsp[(1) - (1)].integer));;}
    break;

  case 668:
#line 1593 "frame/parser.Y"
    {fr->hasWCSCelCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 669:
#line 1594 "frame/parser.Y"
    {fr->hasWCSEquCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 670:
#line 1595 "frame/parser.Y"
    {fr->hasWCSLinearCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 671:
#line 1596 "frame/parser.Y"
    {fr->hasWCSAltCmd();;}
    break;

  case 672:
#line 1597 "frame/parser.Y"
    {fr->hasWCSMosaicCmd();;}
    break;

  case 673:
#line 1598 "frame/parser.Y"
    {fr->hasWCS3DCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 674:
#line 1601 "frame/parser.Y"
    {fr->iisCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 675:
#line 1602 "frame/parser.Y"
    {fr->iisEraseCmd();;}
    break;

  case 676:
#line 1603 "frame/parser.Y"
    {fr->iisMessageCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 679:
#line 1607 "frame/parser.Y"
    {fr->iisSetCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 680:
#line 1608 "frame/parser.Y"
    {fr->iisUpdateCmd();;}
    break;

  case 681:
#line 1611 "frame/parser.Y"
    {fr->iisWCSCmd(Matrix((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real),(yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].real),(yyvsp[(7) - (10)].real)),Vector((yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].real)),(yyvsp[(10) - (10)].integer));;}
    break;

  case 682:
#line 1614 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (1)].str));;}
    break;

  case 683:
#line 1615 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].integer));;}
    break;

  case 684:
#line 1619 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),Coord::CANVAS);;}
    break;

  case 685:
#line 1621 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),(Coord::CoordSystem)(yyvsp[(3) - (3)].integer));;}
    break;

  case 686:
#line 1622 "frame/parser.Y"
    {fr->iisCursorModeCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 694:
#line 1635 "frame/parser.Y"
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

  case 695:
#line 1647 "frame/parser.Y"
    {
	  if (!strcmp((yyvsp[(1) - (3)].str),"hips"))
	    fr->loadHiPSCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));
	  else {
	    fr->error("load: unknown type (array, envi, fits, hips, incr, nrrd, photo)");
	    YYERROR;
	  }
	;}
    break;

  case 698:
#line 1660 "frame/parser.Y"
    {fr->loadArrAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 699:
#line 1662 "frame/parser.Y"
    {fr->loadArrAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 700:
#line 1664 "frame/parser.Y"
    {fr->loadArrChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 701:
#line 1665 "frame/parser.Y"
    {fr->loadArrMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 702:
#line 1667 "frame/parser.Y"
    {fr->loadArrMMapIncrCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 703:
#line 1669 "frame/parser.Y"
    {fr->loadArrShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 704:
#line 1671 "frame/parser.Y"
    {fr->loadArrSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 705:
#line 1673 "frame/parser.Y"
    {fr->loadArrSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 706:
#line 1675 "frame/parser.Y"
    {fr->loadArrVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 710:
#line 1681 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 711:
#line 1682 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 712:
#line 1683 "frame/parser.Y"
    {fr->loadRGBArrayCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 713:
#line 1684 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 714:
#line 1685 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapIncrCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 715:
#line 1687 "frame/parser.Y"
    {fr->loadRGBArrayCubeShareCmd((Base::ShmType)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 716:
#line 1688 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 717:
#line 1689 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 718:
#line 1690 "frame/parser.Y"
    {fr->loadRGBArrayCubeVarCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 719:
#line 1693 "frame/parser.Y"
    {fr->loadENVISMMapCmd((yyvsp[(1) - (3)].str),(yyvsp[(2) - (3)].str));;}
    break;

  case 720:
#line 1697 "frame/parser.Y"
    {fr->loadFitsAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 721:
#line 1699 "frame/parser.Y"
    {fr->loadFitsAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 722:
#line 1701 "frame/parser.Y"
    {fr->loadFitsChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 723:
#line 1703 "frame/parser.Y"
    {fr->loadFitsMMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 724:
#line 1705 "frame/parser.Y"
    {fr->loadFitsSMMapCmd((yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 725:
#line 1707 "frame/parser.Y"
    {fr->loadFitsMMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 726:
#line 1709 "frame/parser.Y"
    {fr->loadFitsShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 727:
#line 1711 "frame/parser.Y"
    {fr->loadFitsSShareCmd((Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str),
	  (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 728:
#line 1714 "frame/parser.Y"
    {fr->loadFitsSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 729:
#line 1716 "frame/parser.Y"
    {fr->loadFitsSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 730:
#line 1718 "frame/parser.Y"
    {fr->loadFitsVarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 740:
#line 1730 "frame/parser.Y"
    {fr->loadSliceAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 741:
#line 1731 "frame/parser.Y"
    {fr->loadSliceAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 742:
#line 1732 "frame/parser.Y"
    {fr->loadSliceChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 743:
#line 1733 "frame/parser.Y"
    {fr->loadSliceMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 744:
#line 1734 "frame/parser.Y"
    {fr->loadSliceSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 745:
#line 1735 "frame/parser.Y"
    {fr->loadSliceMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 746:
#line 1737 "frame/parser.Y"
    {fr->loadSliceShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 747:
#line 1739 "frame/parser.Y"
    {fr->loadSliceSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 748:
#line 1740 "frame/parser.Y"
    {fr->loadSliceSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 749:
#line 1741 "frame/parser.Y"
    {fr->loadSliceSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 750:
#line 1742 "frame/parser.Y"
    {fr->loadSliceVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 751:
#line 1745 "frame/parser.Y"
    {fr->loadExtCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 752:
#line 1746 "frame/parser.Y"
    {fr->loadExtCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 753:
#line 1747 "frame/parser.Y"
    {fr->loadExtCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 754:
#line 1748 "frame/parser.Y"
    {fr->loadExtCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 755:
#line 1749 "frame/parser.Y"
    {fr->loadExtCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 756:
#line 1751 "frame/parser.Y"
    {fr->loadExtCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 757:
#line 1752 "frame/parser.Y"
    {fr->loadExtCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 758:
#line 1753 "frame/parser.Y"
    {fr->loadExtCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 759:
#line 1754 "frame/parser.Y"
    {fr->loadExtCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 765:
#line 1765 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 766:
#line 1768 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 767:
#line 1771 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 768:
#line 1774 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 769:
#line 1777 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 770:
#line 1780 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 771:
#line 1783 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 772:
#line 1786 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 773:
#line 1789 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 774:
#line 1794 "frame/parser.Y"
    {fr->loadMosaicAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 775:
#line 1797 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 776:
#line 1800 "frame/parser.Y"
    {fr->loadMosaicChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 777:
#line 1803 "frame/parser.Y"
    {fr->loadMosaicMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 778:
#line 1806 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 779:
#line 1809 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 780:
#line 1812 "frame/parser.Y"
    {fr->loadMosaicShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 781:
#line 1815 "frame/parser.Y"
    {fr->loadMosaicSShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 782:
#line 1818 "frame/parser.Y"
    {fr->loadMosaicSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 783:
#line 1821 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 784:
#line 1824 "frame/parser.Y"
    {fr->loadMosaicVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 785:
#line 1829 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 786:
#line 1832 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 787:
#line 1835 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 788:
#line 1838 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 789:
#line 1841 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 790:
#line 1844 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 791:
#line 1847 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 792:
#line 1850 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 793:
#line 1853 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 794:
#line 1858 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 795:
#line 1860 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 796:
#line 1862 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2ChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 797:
#line 1864 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 798:
#line 1866 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 799:
#line 1868 "frame/parser.Y"
    {
	  fr->loadMosaicImageWFPC2ShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str),
					   (Base::LayerType)(yyvsp[(6) - (6)].integer));
        ;}
    break;

  case 800:
#line 1873 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 801:
#line 1875 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 802:
#line 1877 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2VarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 803:
#line 1881 "frame/parser.Y"
    {fr->loadMosaicAllocCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 804:
#line 1884 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 805:
#line 1887 "frame/parser.Y"
    {fr->loadMosaicChannelCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 806:
#line 1890 "frame/parser.Y"
    {fr->loadMosaicMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 807:
#line 1893 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(2) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 808:
#line 1896 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 809:
#line 1899 "frame/parser.Y"
    {fr->loadMosaicShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 810:
#line 1902 "frame/parser.Y"
    {fr->loadMosaicSShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (8)].integer),
	    (Base::ShmType)(yyvsp[(4) - (8)].integer), (yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), (yyvsp[(2) - (8)].str), (Base::LayerType)(yyvsp[(8) - (8)].integer));;}
    break;

  case 811:
#line 1905 "frame/parser.Y"
    {fr->loadMosaicSocketCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 812:
#line 1908 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 813:
#line 1911 "frame/parser.Y"
    {fr->loadMosaicVarCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 814:
#line 1915 "frame/parser.Y"
    {fr->loadRGBCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 815:
#line 1916 "frame/parser.Y"
    {fr->loadRGBCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 816:
#line 1917 "frame/parser.Y"
    {fr->loadRGBCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 817:
#line 1918 "frame/parser.Y"
    {fr->loadRGBCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 818:
#line 1919 "frame/parser.Y"
    {fr->loadRGBCubeSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 819:
#line 1920 "frame/parser.Y"
    {fr->loadRGBCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 820:
#line 1922 "frame/parser.Y"
    {fr->loadRGBCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 821:
#line 1924 "frame/parser.Y"
    {fr->loadRGBCubeSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 822:
#line 1925 "frame/parser.Y"
    {fr->loadRGBCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 823:
#line 1926 "frame/parser.Y"
    {fr->loadRGBCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 824:
#line 1927 "frame/parser.Y"
    {fr->loadRGBCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 825:
#line 1930 "frame/parser.Y"
    {fr->loadRGBImageAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 826:
#line 1931 "frame/parser.Y"
    {fr->loadRGBImageAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 827:
#line 1932 "frame/parser.Y"
    {fr->loadRGBImageChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 828:
#line 1933 "frame/parser.Y"
    {fr->loadRGBImageMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 829:
#line 1934 "frame/parser.Y"
    {fr->loadRGBImageMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 830:
#line 1936 "frame/parser.Y"
    {fr->loadRGBImageShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 831:
#line 1937 "frame/parser.Y"
    {fr->loadRGBImageSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 832:
#line 1938 "frame/parser.Y"
    {fr->loadRGBImageSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 833:
#line 1939 "frame/parser.Y"
    {fr->loadRGBImageVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 834:
#line 1943 "frame/parser.Y"
    {fr->loadNRRDAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 835:
#line 1945 "frame/parser.Y"
    {fr->loadNRRDChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 836:
#line 1946 "frame/parser.Y"
    {fr->loadNRRDMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 837:
#line 1948 "frame/parser.Y"
    {fr->loadNRRDShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 838:
#line 1950 "frame/parser.Y"
    {fr->loadNRRDSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 839:
#line 1952 "frame/parser.Y"
    {fr->loadNRRDVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 840:
#line 1959 "frame/parser.Y"
    {fr->loadAsdfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 841:
#line 1963 "frame/parser.Y"
    {fr->loadMosaicAsdfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 842:
#line 1971 "frame/parser.Y"
    {fr->loadXisfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 843:
#line 1974 "frame/parser.Y"
    {fr->loadMosaicXisfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 844:
#line 1978 "frame/parser.Y"
    {fr->loadPhotoCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].str));;}
    break;

  case 845:
#line 1979 "frame/parser.Y"
    {fr->loadSlicePhotoCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 846:
#line 1982 "frame/parser.Y"
    {fr->loadMosaicPhotoCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (4)].integer),
	    (yyvsp[(3) - (4)].str), (yyvsp[(4) - (4)].str));;}
    break;

  case 847:
#line 1989 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(1) - (2)].str), (yyvsp[(1) - (2)].str), (Base::LayerType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 848:
#line 1991 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 849:
#line 1993 "frame/parser.Y"
    {fr->loadSliceTiffCmd((yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str));;}
    break;

  case 850:
#line 1995 "frame/parser.Y"
    {fr->loadMosaicTiffCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 851:
#line 1999 "frame/parser.Y"
    {fr->loadIncrDataCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 852:
#line 2000 "frame/parser.Y"
    {fr->loadIncrMinMaxCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 853:
#line 2001 "frame/parser.Y"
    {fr->loadIncrEndCmd();;}
    break;

  case 854:
#line 2004 "frame/parser.Y"
    {;}
    break;

  case 855:
#line 2007 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 856:
#line 2008 "frame/parser.Y"
    {fr->magnifierGraphicsCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 857:
#line 2009 "frame/parser.Y"
    {fr->magnifierCursorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 858:
#line 2010 "frame/parser.Y"
    {fr->magnifierColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 859:
#line 2011 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 860:
#line 2012 "frame/parser.Y"
    {fr->updateMagnifierCmd(Vector((yyvsp[(2) - (3)].real), (yyvsp[(3) - (3)].real)));;}
    break;

  case 861:
#line 2013 "frame/parser.Y"
    {fr->magnifierZoomCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 862:
#line 2017 "frame/parser.Y"
    {
	  fr->matchCmd((yyvsp[(1) - (12)].str),(yyvsp[(2) - (12)].str),(Coord::CoordSystem)(yyvsp[(3) - (12)].integer),(Coord::SkyFrame)(yyvsp[(4) - (12)].integer),
		       (yyvsp[(5) - (12)].str),(yyvsp[(6) - (12)].str),(Coord::CoordSystem)(yyvsp[(7) - (12)].integer),(Coord::SkyFrame)(yyvsp[(8) - (12)].integer),
		       (yyvsp[(9) - (12)].real),(Coord::CoordSystem)(yyvsp[(10) - (12)].integer),(Coord::DistFormat)(yyvsp[(11) - (12)].integer),
		       (yyvsp[(12) - (12)].str));
	;}
    break;

  case 864:
#line 2025 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 865:
#line 2026 "frame/parser.Y"
    {fr->markerCopyCmd();;}
    break;

  case 866:
#line 2028 "frame/parser.Y"
    {fr->markerCommandCmd((Base::MarkerFormat)(yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 867:
#line 2030 "frame/parser.Y"
    {fr->markerCommandVarCmd((Base::MarkerFormat)(yyvsp[(2) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 868:
#line 2031 "frame/parser.Y"
    {fr->markerCompositeDeleteCmd();;}
    break;

  case 869:
#line 2032 "frame/parser.Y"
    {maperr =0;;}
    break;

  case 871:
#line 2033 "frame/parser.Y"
    {fr->markerCutCmd();;}
    break;

  case 874:
#line 2036 "frame/parser.Y"
    {fr->markerEpsilonCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 875:
#line 2037 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 876:
#line 2039 "frame/parser.Y"
    {fr->markerHighliteAllCmd();;}
    break;

  case 877:
#line 2041 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 878:
#line 2043 "frame/parser.Y"
    {fr->markerHighliteToggleCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 879:
#line 2046 "frame/parser.Y"
    {fr->markerAnalysisCmd((yyvsp[(1) - (4)].integer), (Marker::AnalysisTask)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer));;}
    break;

  case 880:
#line 2048 "frame/parser.Y"
    {fr->regionStatsCallbackCmd((yyvsp[(4) - (4)].str));;}
    break;

  case 881:
#line 2050 "frame/parser.Y"
    {fr->regionStatsCallbackCmd(NULL);;}
    break;

  case 882:
#line 2052 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 883:
#line 2053 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].real));;}
    break;

  case 884:
#line 2055 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (5)].integer),(yyvsp[(3) - (5)].real),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 885:
#line 2058 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (8)].integer), (yyvsp[(4) - (8)].real), (yyvsp[(5) - (8)].real), (yyvsp[(6) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(7) - (8)].integer), (Coord::DistFormat)(yyvsp[(8) - (8)].integer));;}
    break;

  case 886:
#line 2061 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 887:
#line 2065 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real), (yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 888:
#line 2068 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 889:
#line 2071 "frame/parser.Y"
    {fr->markerBoxRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 890:
#line 2074 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 891:
#line 2078 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 892:
#line 2082 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 893:
#line 2087 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 894:
#line 2091 "frame/parser.Y"
    {fr->markerCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 895:
#line 2093 "frame/parser.Y"
    {fr->markerCircleRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real), (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 896:
#line 2094 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 897:
#line 2096 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 898:
#line 2098 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 899:
#line 2100 "frame/parser.Y"
    {fr->markerCompassLabelCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 900:
#line 2102 "frame/parser.Y"
    {fr->markerCompassRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].real),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 901:
#line 2104 "frame/parser.Y"
    {fr->markerCompassSystemCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 902:
#line 2105 "frame/parser.Y"
    {fr->markerCompositeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 903:
#line 2106 "frame/parser.Y"
    {fr->markerCompositeAreaCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 904:
#line 2108 "frame/parser.Y"
    {fr->markerCompositeOperationCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 905:
#line 2110 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real), (yyvsp[(6) - (9)].integer), (yyvsp[(7) - (9)].real), (yyvsp[(8) - (9)].real), (yyvsp[(9) - (9)].integer));;}
    break;

  case 906:
#line 2112 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer), (yyvsp[(7) - (10)].real), (yyvsp[(8) - (10)].real), (yyvsp[(9) - (10)].integer));;}
    break;

  case 907:
#line 2115 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer), (yyvsp[(7) - (11)].real), (yyvsp[(8) - (11)].real), (yyvsp[(9) - (11)].integer),
	    (Coord::CoordSystem)(yyvsp[(10) - (11)].integer), (Coord::SkyFrame)(yyvsp[(11) - (11)].integer));;}
    break;

  case 908:
#line 2119 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str), (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 909:
#line 2123 "frame/parser.Y"
    {fr->markerAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 910:
#line 2125 "frame/parser.Y"
    {fr->markerBoxAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 911:
#line 2127 "frame/parser.Y"
    {fr->markerBpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 912:
#line 2129 "frame/parser.Y"
    {fr->markerBpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 913:
#line 2131 "frame/parser.Y"
    {fr->markerEllipseAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 914:
#line 2133 "frame/parser.Y"
    {fr->markerEpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 915:
#line 2135 "frame/parser.Y"
    {fr->markerEpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 916:
#line 2137 "frame/parser.Y"
    {fr->markerCpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 917:
#line 2139 "frame/parser.Y"
    {fr->markerCpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 918:
#line 2141 "frame/parser.Y"
    {fr->markerPolygonCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 919:
#line 2143 "frame/parser.Y"
    {fr->markerSegmentCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 920:
#line 2145 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 921:
#line 2147 "frame/parser.Y"
    {fr->markerAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 922:
#line 2149 "frame/parser.Y"
    {fr->markerBoxAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 923:
#line 2150 "frame/parser.Y"
    {fr->markerBpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 924:
#line 2152 "frame/parser.Y"
    {fr->markerEllipseAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 925:
#line 2154 "frame/parser.Y"
    {fr->markerDeleteCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].str));;}
    break;

  case 926:
#line 2155 "frame/parser.Y"
    {fr->markerEpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 927:
#line 2156 "frame/parser.Y"
    {fr->markerCpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 928:
#line 2158 "frame/parser.Y"
    {fr->markerPolygonDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 929:
#line 2160 "frame/parser.Y"
    {fr->markerSegmentDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 930:
#line 2161 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 931:
#line 2162 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 932:
#line 2163 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 933:
#line 2165 "frame/parser.Y"
    {fr->markerEditBeginCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 934:
#line 2167 "frame/parser.Y"
    {fr->markerEllipseRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real), (yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 935:
#line 2171 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 936:
#line 2174 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 937:
#line 2177 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 938:
#line 2181 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 939:
#line 2185 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 940:
#line 2190 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 941:
#line 2194 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 942:
#line 2195 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 943:
#line 2196 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 944:
#line 2198 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 945:
#line 2199 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 946:
#line 2201 "frame/parser.Y"
    {fr->markerLineCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 947:
#line 2205 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].integer), Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 948:
#line 2206 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 949:
#line 2207 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 950:
#line 2209 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 951:
#line 2212 "frame/parser.Y"
    {fr->markerPolygonPointCmd((yyvsp[(1) - (7)].integer),(yyvsp[(7) - (7)].str),(Coord::CoordSystem)(yyvsp[(4) - (7)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),(Coord::SkyFormat)(yyvsp[(6) - (7)].integer));;}
    break;

  case 952:
#line 2215 "frame/parser.Y"
    {fr->markerPolygonPointVarCmd((yyvsp[(1) - (8)].integer),(yyvsp[(8) - (8)].str),(Coord::CoordSystem)(yyvsp[(4) - (8)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (8)].integer),(Coord::SkyFormat)(yyvsp[(6) - (8)].integer));;}
    break;

  case 953:
#line 2218 "frame/parser.Y"
    {fr->markerPolygonResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 954:
#line 2221 "frame/parser.Y"
    {fr->markerSegmentResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 955:
#line 2224 "frame/parser.Y"
    {fr->markerPointShapeCmd((yyvsp[(1) - (4)].integer),(Point::PointShape)(yyvsp[(4) - (4)].integer));;}
    break;

  case 956:
#line 2225 "frame/parser.Y"
    {fr->markerPointSizeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 957:
#line 2226 "frame/parser.Y"
    {fr->markerPointGlyphCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 958:
#line 2230 "frame/parser.Y"
    {fr->markerProjectionCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(5) - (9)].vector)), Vector((yyvsp[(6) - (9)].vector)),
	    (Coord::CoordSystem)(yyvsp[(3) - (9)].integer), (Coord::SkyFrame)(yyvsp[(4) - (9)].integer), (yyvsp[(7) - (9)].real),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 959:
#line 2234 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 960:
#line 2236 "frame/parser.Y"
    {fr->markerRotateBeginCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 961:
#line 2237 "frame/parser.Y"
    {fr->markerRulerDistSpecCmd((yyvsp[(1) - (4)].integer), (yyvsp[(4) - (4)].str));;}
    break;

  case 962:
#line 2239 "frame/parser.Y"
    {fr->markerRulerPointCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 963:
#line 2242 "frame/parser.Y"
    {fr->markerRulerSystemCmd((yyvsp[(1) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 964:
#line 2245 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 965:
#line 2246 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 966:
#line 2248 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 967:
#line 2249 "frame/parser.Y"
    {fr->markerTextCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 968:
#line 2250 "frame/parser.Y"
    {fr->markerTextRotateCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 969:
#line 2252 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 970:
#line 2253 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 971:
#line 2255 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 972:
#line 2256 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 973:
#line 2259 "frame/parser.Y"
    {fr->markerVectorCmd((yyvsp[(1) - (10)].integer), Vector((yyvsp[(6) - (10)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (10)].integer), (Coord::SkyFrame)(yyvsp[(5) - (10)].integer),
	    (yyvsp[(9) - (10)].real), (Coord::CoordSystem)(yyvsp[(7) - (10)].integer), (Coord::DistFormat)(yyvsp[(8) - (10)].integer), (yyvsp[(10) - (10)].real));;}
    break;

  case 974:
#line 2262 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 975:
#line 2263 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 976:
#line 2265 "frame/parser.Y"
    {fr->markerKeyCmd();;}
    break;

  case 977:
#line 2266 "frame/parser.Y"
    {fr->markerKeyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 981:
#line 2271 "frame/parser.Y"
    {fr->markerPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 982:
#line 2272 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 983:
#line 2274 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 984:
#line 2276 "frame/parser.Y"
    {fr->markerRotateBeginCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 985:
#line 2278 "frame/parser.Y"
    {fr->markerRotateMotionCmd(Vector((yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real)),(yyvsp[(5) - (5)].integer));;}
    break;

  case 986:
#line 2279 "frame/parser.Y"
    {fr->markerRotateEndCmd();;}
    break;

  case 990:
#line 2285 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 991:
#line 2286 "frame/parser.Y"
    {fr->markerCopyCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 992:
#line 2287 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 993:
#line 2288 "frame/parser.Y"
    {fr->markerCutCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 994:
#line 2289 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 995:
#line 2290 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 996:
#line 2291 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 997:
#line 2292 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].str),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 998:
#line 2293 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 999:
#line 2294 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1000:
#line 2296 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].str),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 1001:
#line 2298 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1002:
#line 2299 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1003:
#line 2300 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1004:
#line 2301 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1005:
#line 2302 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1006:
#line 2304 "frame/parser.Y"
    {fr->markerTagEditCmd((yyvsp[(3) - (4)].str),(yyvsp[(4) - (4)].str));;}
    break;

  case 1007:
#line 2305 "frame/parser.Y"
    {fr->markerTagDeleteCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1008:
#line 2306 "frame/parser.Y"
    {fr->markerTagDeleteAllCmd();;}
    break;

  case 1009:
#line 2307 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1010:
#line 2308 "frame/parser.Y"
    {fr->markerTagUpdateCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1011:
#line 2310 "frame/parser.Y"
    {fr->markerPasteCmd();;}
    break;

  case 1012:
#line 2311 "frame/parser.Y"
    {fr->markerPasteCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1013:
#line 2312 "frame/parser.Y"
    {fr->markerUndoCmd();;}
    break;

  case 1014:
#line 2313 "frame/parser.Y"
    {fr->markerUnhighliteAllCmd();;}
    break;

  case 1015:
#line 2314 "frame/parser.Y"
    {fr->markerUnselectAllCmd();;}
    break;

  case 1016:
#line 2315 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1017:
#line 2316 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1018:
#line 2319 "frame/parser.Y"
    {(yyval.integer) = CallBack::SELECTCB;;}
    break;

  case 1019:
#line 2320 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNSELECTCB;;}
    break;

  case 1020:
#line 2321 "frame/parser.Y"
    {(yyval.integer) = CallBack::HIGHLITECB;;}
    break;

  case 1021:
#line 2322 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNHIGHLITECB;;}
    break;

  case 1022:
#line 2323 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEBEGINCB;;}
    break;

  case 1023:
#line 2324 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVECB;;}
    break;

  case 1024:
#line 2325 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEENDCB;;}
    break;

  case 1025:
#line 2326 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITBEGINCB;;}
    break;

  case 1026:
#line 2327 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITCB;;}
    break;

  case 1027:
#line 2328 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITENDCB;;}
    break;

  case 1028:
#line 2329 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEBEGINCB;;}
    break;

  case 1029:
#line 2330 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATECB;;}
    break;

  case 1030:
#line 2331 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEENDCB;;}
    break;

  case 1031:
#line 2332 "frame/parser.Y"
    {(yyval.integer) = CallBack::DELETECB;;}
    break;

  case 1032:
#line 2333 "frame/parser.Y"
    {(yyval.integer) = CallBack::TEXTCB;;}
    break;

  case 1033:
#line 2334 "frame/parser.Y"
    {(yyval.integer) = CallBack::COLORCB;;}
    break;

  case 1034:
#line 2335 "frame/parser.Y"
    {(yyval.integer) = CallBack::LINEWIDTHCB;;}
    break;

  case 1035:
#line 2336 "frame/parser.Y"
    {(yyval.integer) = CallBack::PROPERTYCB;;}
    break;

  case 1036:
#line 2337 "frame/parser.Y"
    {(yyval.integer) = CallBack::FONTCB;;}
    break;

  case 1037:
#line 2338 "frame/parser.Y"
    {(yyval.integer) = CallBack::KEYCB;;}
    break;

  case 1038:
#line 2339 "frame/parser.Y"
    {(yyval.integer) = CallBack::UPDATECB;;}
    break;

  case 1039:
#line 2342 "frame/parser.Y"
    {fr->markerCentroidCmd();;}
    break;

  case 1040:
#line 2343 "frame/parser.Y"
    {fr->markerCentroidCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1041:
#line 2344 "frame/parser.Y"
    {fr->markerCentroidAutoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1042:
#line 2345 "frame/parser.Y"
    {fr->markerCentroidRadiusCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1043:
#line 2346 "frame/parser.Y"
    {fr->markerCentroidIterationCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1044:
#line 2348 "frame/parser.Y"
    {
	  fr->markerCentroidIterationCmd((yyvsp[(2) - (3)].integer));
	  fr->markerCentroidRadiusCmd((yyvsp[(3) - (3)].real));
	;}
    break;

  case 1045:
#line 2358 "frame/parser.Y"
    {fr->createCircleCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1046:
#line 2366 "frame/parser.Y"
    {fr->createEllipseCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1047:
#line 2375 "frame/parser.Y"
    {fr->createBoxCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1048:
#line 2383 "frame/parser.Y"
    {fr->createPolygonCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
            Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1049:
#line 2389 "frame/parser.Y"
    {fr->createPolygonCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1050:
#line 2394 "frame/parser.Y"
    {fr->createSegmentCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1051:
#line 2400 "frame/parser.Y"
    {fr->createSegmentCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1052:
#line 2407 "frame/parser.Y"
    {fr->createLineCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    0, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1053:
#line 2415 "frame/parser.Y"
    {fr->createVectCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1054:
#line 2423 "frame/parser.Y"
    {fr->createTextCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real), 1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1055:
#line 2428 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1056:
#line 2433 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1057:
#line 2438 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::DIAMOND, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1058:
#line 2443 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CROSS, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1059:
#line 2448 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::EX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1060:
#line 2453 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::ARROW, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1061:
#line 2458 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOXCIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1062:
#line 2463 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::GLYPH, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(5) - (6)].str));;}
    break;

  case 1063:
#line 2468 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (7)].real),(yyvsp[(4) - (7)].real)),Coord::CANVAS),
	    Point::GLYPH, (yyvsp[(5) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(6) - (7)].str));;}
    break;

  case 1064:
#line 2477 "frame/parser.Y"
    {fr->createRulerCmd(fr->mapToRef(Vector((yyvsp[(2) - (11)].real),(yyvsp[(3) - (11)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (11)].real),(yyvsp[(5) - (11)].real)),Coord::CANVAS),
            (Coord::CoordSystem)(yyvsp[(6) - (11)].integer), (Coord::SkyFrame)(yyvsp[(7) - (11)].integer),
            (Coord::CoordSystem)(yyvsp[(8) - (11)].integer), (Coord::DistFormat)(yyvsp[(9) - (11)].integer), (yyvsp[(10) - (11)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1065:
#line 2487 "frame/parser.Y"
    {fr->createCompassCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),
	    "N", "E", 1, 1,
	    (Coord::CoordSystem)(yyvsp[(5) - (7)].integer), (Coord::SkyFrame)(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1066:
#line 2497 "frame/parser.Y"
    {fr->createProjectionCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1067:
#line 2506 "frame/parser.Y"
    {fr->createAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real),(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1068:
#line 2514 "frame/parser.Y"
    {fr->createEllipseAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1069:
#line 2524 "frame/parser.Y"
    {fr->createBoxAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1070:
#line 2534 "frame/parser.Y"
    {fr->createCpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].integer),
	    (yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1071:
#line 2544 "frame/parser.Y"
    {fr->createEpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1072:
#line 2556 "frame/parser.Y"
    {fr->createBpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1073:
#line 2565 "frame/parser.Y"
    {fr->createCompositeCmd(
	    (yyvsp[(2) - (3)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1075:
#line 2573 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 1076:
#line 2575 "frame/parser.Y"
    {
	  if ((yyvsp[(1) - (1)].integer) < 0 || (yyvsp[(1) - (1)].integer) > 1) {
	    fr->error("composite operation must be 0 (union) or 1 (intersection)");
	    YYERROR;
	  }
	  (yyval.integer)=(yyvsp[(1) - (1)].integer);
	;}
    break;

  case 1077:
#line 2584 "frame/parser.Y"
    {fr->createTemplateCmd(fr->mapToRef(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)),Coord::CANVAS), (yyvsp[(1) - (3)].str));;}
    break;

  case 1078:
#line 2586 "frame/parser.Y"
    {fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)),Coord::CANVAS), (yyvsp[(2) - (4)].str));;}
    break;

  case 1079:
#line 2588 "frame/parser.Y"
    {
	    // backward compatibility
	    fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Coord::CANVAS), (yyvsp[(4) - (4)].str));
	  ;}
    break;

  case 1080:
#line 2593 "frame/parser.Y"
    {fr->createTemplateCmd(Vector((yyvsp[(4) - (4)].vector)),(Coord::CoordSystem)(yyvsp[(2) - (4)].integer),(Coord::SkyFrame)(yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 1081:
#line 2596 "frame/parser.Y"
    {fr->markerDeleteAllCmd(0);;}
    break;

  case 1082:
#line 2597 "frame/parser.Y"
    {fr->markerDeleteAllCmd(1);;}
    break;

  case 1083:
#line 2598 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerDeleteAllCmd(0);
        ;}
    break;

  case 1084:
#line 2605 "frame/parser.Y"
    {fr->markerEditBeginCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1085:
#line 2607 "frame/parser.Y"
    {fr->markerEditMotionCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1086:
#line 2608 "frame/parser.Y"
    {fr->markerEditEndCmd();;}
    break;

  case 1087:
#line 2611 "frame/parser.Y"
    {(yyval.integer) = Base::DS9;;}
    break;

  case 1088:
#line 2612 "frame/parser.Y"
    {(yyval.integer) = Base::XML;;}
    break;

  case 1089:
#line 2613 "frame/parser.Y"
    {(yyval.integer) = Base::CIAO;;}
    break;

  case 1090:
#line 2614 "frame/parser.Y"
    {(yyval.integer) = Base::SAOTNG;;}
    break;

  case 1091:
#line 2615 "frame/parser.Y"
    {(yyval.integer) = Base::SAOIMAGE;;}
    break;

  case 1092:
#line 2616 "frame/parser.Y"
    {(yyval.integer) = Base::PROS;;}
    break;

  case 1093:
#line 2617 "frame/parser.Y"
    {(yyval.integer) = Base::RAWXY;;}
    break;

  case 1095:
#line 2621 "frame/parser.Y"
    {fr->getMarkerColorCmd();;}
    break;

  case 1096:
#line 2622 "frame/parser.Y"
    {fr->getMarkerFontCmd();;}
    break;

  case 1097:
#line 2623 "frame/parser.Y"
    {fr->getMarkerEpsilonCmd();;}
    break;

  case 1098:
#line 2624 "frame/parser.Y"
    {fr->getMarkerHandleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1099:
#line 2625 "frame/parser.Y"
    {fr->getMarkerIdCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1100:
#line 2628 "frame/parser.Y"
    {fr->getMarkerAnalysisPandaCmd((yyvsp[(1) - (8)].integer),(yyvsp[(4) - (8)].str),(yyvsp[(5) - (8)].str),(yyvsp[(6) - (8)].str),(Coord::CoordSystem)(yyvsp[(7) - (8)].integer),(yyvsp[(8) - (8)].integer));;}
    break;

  case 1101:
#line 2630 "frame/parser.Y"
    {fr->getMarkerAnalysisHistogramCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(yyvsp[(5) - (6)].str),(yyvsp[(6) - (6)].integer));;}
    break;

  case 1102:
#line 2632 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot2dCmd((yyvsp[(1) - (10)].integer),(yyvsp[(4) - (10)].str),(yyvsp[(5) - (10)].str),(yyvsp[(6) - (10)].str),(yyvsp[(7) - (10)].str),(Coord::CoordSystem)(yyvsp[(8) - (10)].integer), (Coord::SkyFrame)(yyvsp[(9) - (10)].integer), (Marker::AnalysisMethod)(yyvsp[(10) - (10)].integer));;}
    break;

  case 1103:
#line 2634 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot3dCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Marker::AnalysisMethod)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1104:
#line 2636 "frame/parser.Y"
    {fr->getMarkerAnalysisRadialCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(yyvsp[(6) - (7)].str),(Coord::CoordSystem)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1105:
#line 2638 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1106:
#line 2640 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1107:
#line 2642 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataAllCmd((Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1108:
#line 2644 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsFieldsCmd();;}
    break;

  case 1109:
#line 2646 "frame/parser.Y"
    {fr->getMarkerIdAllCmd();;}
    break;

  case 1110:
#line 2647 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1111:
#line 2648 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1112:
#line 2650 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (4)].integer),(Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1113:
#line 2652 "frame/parser.Y"
    {fr->getMarkerAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1114:
#line 2655 "frame/parser.Y"
    {fr->getMarkerBoxAnnulusRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1115:
#line 2657 "frame/parser.Y"
    {fr->getMarkerBoxRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1116:
#line 2658 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1117:
#line 2659 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1118:
#line 2661 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1119:
#line 2663 "frame/parser.Y"
    {fr->getMarkerBpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1120:
#line 2666 "frame/parser.Y"
    {fr->getMarkerCenterCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(3) - (5)].integer), (Coord::SkyFrame)(yyvsp[(4) - (5)].integer),
	    (Coord::SkyFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1121:
#line 2669 "frame/parser.Y"
    {fr->getMarkerCircleRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1122:
#line 2670 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1123:
#line 2671 "frame/parser.Y"
    {fr->getMarkerCompassArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1124:
#line 2672 "frame/parser.Y"
    {fr->getMarkerCompassEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1125:
#line 2673 "frame/parser.Y"
    {fr->getMarkerCompassLabelCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1126:
#line 2675 "frame/parser.Y"
    {fr->getMarkerCompassRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1127:
#line 2676 "frame/parser.Y"
    {fr->getMarkerCompassSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1128:
#line 2677 "frame/parser.Y"
    {fr->getMarkerCompositeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1129:
#line 2678 "frame/parser.Y"
    {fr->getMarkerCompositeAreaCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1130:
#line 2679 "frame/parser.Y"
    {fr->getMarkerCompositeOperationCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1131:
#line 2680 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1132:
#line 2681 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1133:
#line 2683 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1134:
#line 2685 "frame/parser.Y"
    {fr->getMarkerCpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1135:
#line 2687 "frame/parser.Y"
    {fr->getMarkerEllipseRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1136:
#line 2689 "frame/parser.Y"
    {fr->getMarkerEllipseAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1137:
#line 2691 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1138:
#line 2692 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1139:
#line 2694 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1140:
#line 2696 "frame/parser.Y"
    {fr->getMarkerEpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1141:
#line 2698 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1142:
#line 2699 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1143:
#line 2700 "frame/parser.Y"
    {fr->getMarkerLineArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1144:
#line 2701 "frame/parser.Y"
    {fr->getMarkerLineEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1145:
#line 2703 "frame/parser.Y"
    {fr->getMarkerLineLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1146:
#line 2705 "frame/parser.Y"
    {fr->getMarkerLineCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1147:
#line 2708 "frame/parser.Y"
    {fr->getMarkerMapLenFromRefCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1148:
#line 2711 "frame/parser.Y"
    {fr->getMarkerPointShapeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1149:
#line 2712 "frame/parser.Y"
    {fr->getMarkerPointSizeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1150:
#line 2713 "frame/parser.Y"
    {fr->getMarkerPointGlyphCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1151:
#line 2715 "frame/parser.Y"
    {fr->getMarkerPolygonPointCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer),(Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1152:
#line 2718 "frame/parser.Y"
    {fr->getMarkerProjectionPointsCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1153:
#line 2721 "frame/parser.Y"
    {fr->getMarkerProjectionLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1154:
#line 2724 "frame/parser.Y"
    {fr->getMarkerProjectionWidthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1155:
#line 2725 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1156:
#line 2726 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1157:
#line 2727 "frame/parser.Y"
    {fr->getMarkerRulerDistSpecCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1158:
#line 2729 "frame/parser.Y"
    {fr->getMarkerRulerLengthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1159:
#line 2731 "frame/parser.Y"
    {fr->getMarkerRulerPointCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1160:
#line 2733 "frame/parser.Y"
    {fr->getMarkerRulerSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1161:
#line 2734 "frame/parser.Y"
    {fr->getMarkerSelectedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1162:
#line 2736 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1163:
#line 2737 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1164:
#line 2738 "frame/parser.Y"
    {fr->getMarkerTextCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1165:
#line 2739 "frame/parser.Y"
    {fr->getMarkerTextRotateCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1166:
#line 2740 "frame/parser.Y"
    {fr->getMarkerTypeCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1167:
#line 2742 "frame/parser.Y"
    {fr->getMarkerVectorArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1168:
#line 2743 "frame/parser.Y"
    {fr->getMarkerVectorEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1169:
#line 2745 "frame/parser.Y"
    {fr->getMarkerVectorLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1170:
#line 2747 "frame/parser.Y"
    {fr->getMarkerVectorCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1171:
#line 2749 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1172:
#line 2750 "frame/parser.Y"
    {fr->getMarkerDashListCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1174:
#line 2752 "frame/parser.Y"
    {fr->getMarkerHighlitedNumberCmd();;}
    break;

  case 1175:
#line 2753 "frame/parser.Y"
    {fr->getMarkerNumberCmd();;}
    break;

  case 1176:
#line 2755 "frame/parser.Y"
    {fr->getMarkerPolygonSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1177:
#line 2757 "frame/parser.Y"
    {fr->getMarkerSegmentSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1178:
#line 2758 "frame/parser.Y"
    {fr->getMarkerPreserveCmd();;}
    break;

  case 1179:
#line 2759 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1181:
#line 2761 "frame/parser.Y"
    {fr->getMarkerSelectedNumberCmd();;}
    break;

  case 1183:
#line 2765 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1184:
#line 2766 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1185:
#line 2767 "frame/parser.Y"
    {fr->getMarkerIdCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1186:
#line 2768 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1187:
#line 2769 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1188:
#line 2770 "frame/parser.Y"
    {fr->getMarkerTagNumberCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1189:
#line 2772 "frame/parser.Y"
    {fr->getMarkerTagsCmd();;}
    break;

  case 1190:
#line 2773 "frame/parser.Y"
    {fr->getMarkerTagDefaultNameCmd();;}
    break;

  case 1191:
#line 2775 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd();;}
    break;

  case 1192:
#line 2776 "frame/parser.Y"
    {fr->getMarkerDashListCmd();;}
    break;

  case 1193:
#line 2779 "frame/parser.Y"
    {fr->getMarkerCentroidAutoCmd();;}
    break;

  case 1194:
#line 2780 "frame/parser.Y"
    {fr->getMarkerCentroidRadiusCmd();;}
    break;

  case 1195:
#line 2781 "frame/parser.Y"
    {fr->getMarkerCentroidIterationCmd();;}
    break;

  case 1196:
#line 2782 "frame/parser.Y"
    {fr->getMarkerCentroidOptionCmd();;}
    break;

  case 1197:
#line 2785 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd();;}
    break;

  case 1198:
#line 2786 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1199:
#line 2789 "frame/parser.Y"
    {fr->getMarkerSelectedCmd();;}
    break;

  case 1200:
#line 2790 "frame/parser.Y"
    {fr->getMarkerSelectedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1201:
#line 2793 "frame/parser.Y"
    {fr->getMarkerShowCmd();;}
    break;

  case 1202:
#line 2794 "frame/parser.Y"
    {fr->getMarkerShowTextCmd();;}
    break;

  case 1203:
#line 2797 "frame/parser.Y"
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

  case 1204:
#line 2810 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1205:
#line 2811 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1206:
#line 2815 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1207:
#line 2816 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1208:
#line 2820 "frame/parser.Y"
    {fr->markerLayerCmd(Base::CATALOG);;}
    break;

  case 1209:
#line 2821 "frame/parser.Y"
    {fr->markerLayerCmd(Base::FOOTPRINT);;}
    break;

  case 1210:
#line 2826 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(1) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(2) - (7)].integer), (Coord::SkyFrame)(yyvsp[(3) - (7)].integer), (Coord::SkyFormat)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), 0, propQMask, propQValue, taglist);;}
    break;

  case 1211:
#line 2830 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(2) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(3) - (8)].integer), (Coord::SkyFrame)(yyvsp[(4) - (8)].integer), (Coord::SkyFormat)(yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), 1, propQMask, propQValue, taglist);;}
    break;

  case 1212:
#line 2835 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1213:
#line 2837 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].str),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1214:
#line 2840 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1215:
#line 2842 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1216:
#line 2845 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (2)].str), "green");;}
    break;

  case 1217:
#line 2847 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (3)].str), (yyvsp[(3) - (3)].str));;}
    break;

  case 1218:
#line 2850 "frame/parser.Y"
    {fr->markerMoveCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1219:
#line 2851 "frame/parser.Y"
    {fr->markerFrontCmd();;}
    break;

  case 1220:
#line 2852 "frame/parser.Y"
    {fr->markerBackCmd();;}
    break;

  case 1221:
#line 2853 "frame/parser.Y"
    {fr->markerMoveBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1222:
#line 2854 "frame/parser.Y"
    {fr->markerMoveMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1223:
#line 2855 "frame/parser.Y"
    {fr->markerMoveEndCmd();;}
    break;

  case 1224:
#line 2857 "frame/parser.Y"
    {fr->markerMoveToCmd(Vector((yyvsp[(4) - (4)].vector)), (Coord::CoordSystem)(yyvsp[(2) - (4)].integer), (Coord::SkyFrame)(yyvsp[(3) - (4)].integer));;}
    break;

  case 1227:
#line 2864 "frame/parser.Y"
    {setProps(&currentProps,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1228:
#line 2865 "frame/parser.Y"
    {strncpy(currentColor,(yyvsp[(3) - (3)].str),16);;}
    break;

  case 1229:
#line 2866 "frame/parser.Y"
    {currentDash[0]=(yyvsp[(3) - (4)].integer);currentDash[1]=(yyvsp[(4) - (4)].integer);;}
    break;

  case 1230:
#line 2867 "frame/parser.Y"
    {currentWidth = (yyvsp[(3) - (3)].integer);;}
    break;

  case 1231:
#line 2868 "frame/parser.Y"
    {strncpy(currentFont,(yyvsp[(3) - (3)].str),32);;}
    break;

  case 1232:
#line 2869 "frame/parser.Y"
    {strncpy(currentText,(yyvsp[(3) - (3)].str),80);;}
    break;

  case 1235:
#line 2874 "frame/parser.Y"
    {(yyval.integer) = Marker::NONE;;}
    break;

  case 1236:
#line 2875 "frame/parser.Y"
    {(yyval.integer) = Marker::SELECT;;}
    break;

  case 1237:
#line 2876 "frame/parser.Y"
    {(yyval.integer) = Marker::HIGHLITE;;}
    break;

  case 1238:
#line 2877 "frame/parser.Y"
    {(yyval.integer) = Marker::DASH;;}
    break;

  case 1239:
#line 2878 "frame/parser.Y"
    {(yyval.integer) = Marker::FIXED;;}
    break;

  case 1240:
#line 2879 "frame/parser.Y"
    {(yyval.integer) = Marker::EDIT;;}
    break;

  case 1241:
#line 2880 "frame/parser.Y"
    {(yyval.integer) = Marker::MOVE;;}
    break;

  case 1242:
#line 2881 "frame/parser.Y"
    {(yyval.integer) = Marker::ROTATE;;}
    break;

  case 1243:
#line 2882 "frame/parser.Y"
    {(yyval.integer) = Marker::DELETE;;}
    break;

  case 1244:
#line 2883 "frame/parser.Y"
    {(yyval.integer) = Marker::INCLUDE;;}
    break;

  case 1245:
#line 2884 "frame/parser.Y"
    {(yyval.integer) = Marker::SOURCE;;}
    break;

  case 1246:
#line 2885 "frame/parser.Y"
    {(yyval.integer) = Marker::FILL;;}
    break;

  case 1249:
#line 2892 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1250:
#line 2893 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1252:
#line 2897 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(1) - (6)].str), (Base::MarkerFormat)(yyvsp[(2) - (6)].integer), (Coord::CoordSystem)(yyvsp[(3) - (6)].integer), (Coord::SkyFrame)(yyvsp[(4) - (6)].integer), (Coord::SkyFormat)(yyvsp[(5) - (6)].integer), (yyvsp[(6) - (6)].integer), 0);;}
    break;

  case 1253:
#line 2899 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(2) - (7)].str), (Base::MarkerFormat)(yyvsp[(3) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer), (Coord::SkyFormat)(yyvsp[(6) - (7)].integer), (yyvsp[(7) - (7)].integer), 1);;}
    break;

  case 1254:
#line 2900 "frame/parser.Y"
    {fr->markerSaveTemplateCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1255:
#line 2903 "frame/parser.Y"
    {fr->markerSelectAllCmd();;}
    break;

  case 1256:
#line 2904 "frame/parser.Y"
    {fr->markerSelectOnlyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1257:
#line 2905 "frame/parser.Y"
    {fr->markerSelectToggleCmd();;}
    break;

  case 1258:
#line 2906 "frame/parser.Y"
    {fr->markerSelectToggleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1259:
#line 2907 "frame/parser.Y"
    {fr->markerSelectFirstCmd();;}
    break;

  case 1260:
#line 2908 "frame/parser.Y"
    {fr->markerSelectLastCmd();;}
    break;

  case 1261:
#line 2911 "frame/parser.Y"
    {fr->markerShowCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1262:
#line 2912 "frame/parser.Y"
    {fr->markerShowTextCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1265:
#line 2920 "frame/parser.Y"
    {propQMask |= (yyvsp[(1) - (3)].integer); setProps(&propQValue,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1266:
#line 2923 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1267:
#line 2924 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1271:
#line 2931 "frame/parser.Y"
    {taglist.append(new Tag((yyvsp[(3) - (3)].str)));;}
    break;

  case 1272:
#line 2934 "frame/parser.Y"
    {cblist.append(
	new CallBack(fr->getInterp(),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str)));;}
    break;

  case 1273:
#line 2938 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1274:
#line 2939 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1275:
#line 2940 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1276:
#line 2941 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1277:
#line 2942 "frame/parser.Y"
    {fr->layerColorCmd(0,(yyvsp[(2) - (2)].str));;}
    break;

  case 1278:
#line 2943 "frame/parser.Y"
    {fr->layerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1279:
#line 2944 "frame/parser.Y"
    {fr->layerBlendCmd(0,(FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1280:
#line 2945 "frame/parser.Y"
    {fr->layerBlendCmd((yyvsp[(1) - (3)].integer),(FitsMask::MaskBlend)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1281:
#line 2946 "frame/parser.Y"
    {fr->layerTransparencyCmd(0,(yyvsp[(2) - (2)].real));;}
    break;

  case 1282:
#line 2947 "frame/parser.Y"
    {fr->layerTransparencyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 1283:
#line 2948 "frame/parser.Y"
    {fr->layerViewCmd(0,(yyvsp[(2) - (2)].integer));;}
    break;

  case 1284:
#line 2949 "frame/parser.Y"
    {fr->layerViewCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1285:
#line 2951 "frame/parser.Y"
    {fr->layerShowCmd(0);;}
    break;

  case 1286:
#line 2952 "frame/parser.Y"
    {fr->layerShowCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1287:
#line 2953 "frame/parser.Y"
    {fr->layerHideCmd(0);;}
    break;

  case 1288:
#line 2954 "frame/parser.Y"
    {fr->layerHideCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1289:
#line 2955 "frame/parser.Y"
    {fr->layerDeleteCmd(0);;}
    break;

  case 1290:
#line 2956 "frame/parser.Y"
    {fr->layerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1291:
#line 2957 "frame/parser.Y"
    {fr->layerUpCmd(0);;}
    break;

  case 1292:
#line 2958 "frame/parser.Y"
    {fr->layerUpCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1293:
#line 2959 "frame/parser.Y"
    {fr->layerDownCmd(0);;}
    break;

  case 1294:
#line 2960 "frame/parser.Y"
    {fr->layerDownCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1295:
#line 2961 "frame/parser.Y"
    {fr->layerTopCmd(0);;}
    break;

  case 1296:
#line 2962 "frame/parser.Y"
    {fr->layerTopCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1297:
#line 2963 "frame/parser.Y"
    {fr->layerBottomCmd(0);;}
    break;

  case 1298:
#line 2964 "frame/parser.Y"
    {fr->layerBottomCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1299:
#line 2967 "frame/parser.Y"
    {fr->maskClearCmd();;}
    break;

  case 1300:
#line 2968 "frame/parser.Y"
    {fr->maskColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1301:
#line 2969 "frame/parser.Y"
    {fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1302:
#line 2970 "frame/parser.Y"
    {fr->maskRangeCmd((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real));;}
    break;

  case 1303:
#line 2971 "frame/parser.Y"
    {fr->maskSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1304:
#line 2972 "frame/parser.Y"
    {fr->maskTransparencyCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1305:
#line 2973 "frame/parser.Y"
    {fr->maskBlendCmd((FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1306:
#line 2974 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1307:
#line 2979 "frame/parser.Y"
    {fr->maskColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1308:
#line 2980 "frame/parser.Y"
    {fr->maskMarkCmd((yyvsp[(1) - (3)].integer),(FitsMask::MaskType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1309:
#line 2981 "frame/parser.Y"
    {fr->maskRangeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real));;}
    break;

  case 1310:
#line 2982 "frame/parser.Y"
    {fr->maskViewCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1311:
#line 2983 "frame/parser.Y"
    {fr->maskDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1312:
#line 2984 "frame/parser.Y"
    {fr->maskUpCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1313:
#line 2985 "frame/parser.Y"
    {fr->maskDownCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1314:
#line 2988 "frame/parser.Y"
    {fr->orientCmd(Coord::XX);;}
    break;

  case 1315:
#line 2989 "frame/parser.Y"
    {fr->orientCmd(Coord::YY);;}
    break;

  case 1316:
#line 2990 "frame/parser.Y"
    {fr->orientCmd(Coord::XY);;}
    break;

  case 1317:
#line 2991 "frame/parser.Y"
    {fr->orientCmd(Coord::NORMAL);;}
    break;

  case 1318:
#line 2995 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1319:
#line 2996 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1320:
#line 2998 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1321:
#line 3003 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1323:
#line 3005 "frame/parser.Y"
    {fr->panBBoxCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1325:
#line 3007 "frame/parser.Y"
    {fr->panPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1326:
#line 3010 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1327:
#line 3012 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1328:
#line 3017 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1329:
#line 3020 "frame/parser.Y"
    {fr->panBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1330:
#line 3021 "frame/parser.Y"
    {fr->panMotionCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1331:
#line 3022 "frame/parser.Y"
    {fr->panEndCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1332:
#line 3025 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1333:
#line 3027 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->pannerCmd((Coord::CoordSystem)(yyvsp[(2) - (3)].integer),(Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1334:
#line 3031 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 1335:
#line 3032 "frame/parser.Y"
    {fr->updatePannerCmd();;}
    break;

  case 1336:
#line 3036 "frame/parser.Y"
    {fr->psColorSpaceCmd((PSColorSpace)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1337:
#line 3037 "frame/parser.Y"
    {fr->psLevelCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1338:
#line 3038 "frame/parser.Y"
    {fr->psResolutionCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1339:
#line 3039 "frame/parser.Y"
    {
	  // backward compatibility with backup
	;}
    break;

  case 1340:
#line 3045 "frame/parser.Y"
    {fr->precCmd((yyvsp[(1) - (9)].integer),(yyvsp[(2) - (9)].integer),(yyvsp[(3) - (9)].integer),(yyvsp[(4) - (9)].integer),(yyvsp[(5) - (9)].integer),(yyvsp[(6) - (9)].integer),(yyvsp[(7) - (9)].integer),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 1341:
#line 3046 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->precCmd((yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));
	;}
    break;

  case 1342:
#line 3052 "frame/parser.Y"
    {(yyval.integer) = BW;;}
    break;

  case 1343:
#line 3053 "frame/parser.Y"
    {(yyval.integer) = GRAY;;}
    break;

  case 1344:
#line 3054 "frame/parser.Y"
    {(yyval.integer) = RGB;;}
    break;

  case 1345:
#line 3055 "frame/parser.Y"
    {(yyval.integer) = CMYK;;}
    break;

  case 1348:
#line 3063 "frame/parser.Y"
    {fr->regionHighliteBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1349:
#line 3065 "frame/parser.Y"
    {fr->regionHighliteMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1350:
#line 3066 "frame/parser.Y"
    {fr->regionHighliteEndCmd();;}
    break;

  case 1351:
#line 3067 "frame/parser.Y"
    {fr->regionHighliteShiftEndCmd();;}
    break;

  case 1352:
#line 3071 "frame/parser.Y"
    {fr->regionSelectBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1353:
#line 3072 "frame/parser.Y"
    {fr->regionSelectMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1354:
#line 3073 "frame/parser.Y"
    {fr->regionSelectEndCmd();;}
    break;

  case 1355:
#line 3074 "frame/parser.Y"
    {fr->regionSelectShiftEndCmd();;}
    break;

  case 1356:
#line 3077 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::MIP;;}
    break;

  case 1357:
#line 3078 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AIP;;}
    break;

  case 1358:
#line 3079 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::FIP;;}
    break;

  case 1359:
#line 3082 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::NONE;;}
    break;

  case 1360:
#line 3083 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AZIMUTH;;}
    break;

  case 1361:
#line 3084 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::ELEVATION;;}
    break;

  case 1362:
#line 3087 "frame/parser.Y"
    {fr->revealCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1363:
#line 3088 "frame/parser.Y"
    {fr->revealClearCmd();;}
    break;

  case 1364:
#line 3091 "frame/parser.Y"
    {fr->setRGBChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1365:
#line 3092 "frame/parser.Y"
    {fr->setRGBSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1366:
#line 3093 "frame/parser.Y"
    {fr->setRGBViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1367:
#line 3097 "frame/parser.Y"
    {fr->setMultiColorSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1368:
#line 3100 "frame/parser.Y"
    {fr->setHLSChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1369:
#line 3101 "frame/parser.Y"
    {fr->setHLSChannelCmd("hue");;}
    break;

  case 1370:
#line 3102 "frame/parser.Y"
    {fr->setHLSChannelCmd("saturation");;}
    break;

  case 1371:
#line 3103 "frame/parser.Y"
    {fr->setHLSSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1372:
#line 3104 "frame/parser.Y"
    {fr->setHLSViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1373:
#line 3107 "frame/parser.Y"
    {fr->setHSVChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1374:
#line 3108 "frame/parser.Y"
    {fr->setHSVChannelCmd("hue");;}
    break;

  case 1375:
#line 3109 "frame/parser.Y"
    {fr->setHSVChannelCmd("saturation");;}
    break;

  case 1376:
#line 3110 "frame/parser.Y"
    {fr->setHSVChannelCmd("value");;}
    break;

  case 1377:
#line 3111 "frame/parser.Y"
    {fr->setHSVSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1378:
#line 3112 "frame/parser.Y"
    {fr->setHSVViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1379:
#line 3115 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1380:
#line 3116 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (2)].real))));;}
    break;

  case 1382:
#line 3118 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (2)].real))));;}
    break;

  case 1383:
#line 3119 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (3)].real))));;}
    break;

  case 1384:
#line 3122 "frame/parser.Y"
    {fr->rotateBeginCmd();;}
    break;

  case 1385:
#line 3123 "frame/parser.Y"
    {fr->rotateMotionCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1386:
#line 3124 "frame/parser.Y"
    {fr->rotateEndCmd();;}
    break;

  case 1392:
#line 3132 "frame/parser.Y"
    {fr->savePhotoCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1393:
#line 3135 "frame/parser.Y"
    {fr->savePixelMaskFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1394:
#line 3136 "frame/parser.Y"
    {fr->savePixelMaskChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1395:
#line 3137 "frame/parser.Y"
    {fr->savePixelMaskSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1396:
#line 3141 "frame/parser.Y"
    {fr->saveArrayFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1397:
#line 3143 "frame/parser.Y"
    {fr->saveArrayChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1398:
#line 3145 "frame/parser.Y"
    {fr->saveArraySocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1415:
#line 3166 "frame/parser.Y"
    {fr->saveFitsFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1416:
#line 3167 "frame/parser.Y"
    {fr->saveFitsChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1417:
#line 3168 "frame/parser.Y"
    {fr->saveFitsSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1418:
#line 3171 "frame/parser.Y"
    {fr->saveFitsTableFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1419:
#line 3172 "frame/parser.Y"
    {fr->saveFitsTableChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1420:
#line 3173 "frame/parser.Y"
    {fr->saveFitsTableSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1421:
#line 3176 "frame/parser.Y"
    {fr->saveFitsSliceFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1422:
#line 3177 "frame/parser.Y"
    {fr->saveFitsSliceChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1423:
#line 3178 "frame/parser.Y"
    {fr->saveFitsSliceSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1424:
#line 3181 "frame/parser.Y"
    {fr->saveFitsExtCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1425:
#line 3182 "frame/parser.Y"
    {fr->saveFitsExtCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1426:
#line 3183 "frame/parser.Y"
    {fr->saveFitsExtCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1428:
#line 3187 "frame/parser.Y"
    {fr->saveFitsMosaicFileCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1429:
#line 3188 "frame/parser.Y"
    {fr->saveFitsMosaicChannelCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1430:
#line 3189 "frame/parser.Y"
    {fr->saveFitsMosaicSocketCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1431:
#line 3192 "frame/parser.Y"
    {fr->saveFitsMosaicImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1432:
#line 3193 "frame/parser.Y"
    {fr->saveFitsMosaicImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1433:
#line 3194 "frame/parser.Y"
    {fr->saveFitsMosaicImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1434:
#line 3198 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1435:
#line 3200 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1436:
#line 3202 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1437:
#line 3205 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1438:
#line 3206 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1439:
#line 3207 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1440:
#line 3210 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1441:
#line 3211 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1442:
#line 3212 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1443:
#line 3216 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1444:
#line 3218 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1445:
#line 3220 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1446:
#line 3223 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1447:
#line 3224 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1448:
#line 3225 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1449:
#line 3228 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1450:
#line 3229 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1451:
#line 3230 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1452:
#line 3234 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1453:
#line 3236 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1454:
#line 3238 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1455:
#line 3241 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1456:
#line 3242 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1457:
#line 3243 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1458:
#line 3246 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1459:
#line 3247 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1460:
#line 3248 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1461:
#line 3251 "frame/parser.Y"
    {fr->saveFitsResampleFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1462:
#line 3252 "frame/parser.Y"
    {fr->saveFitsResampleChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1463:
#line 3253 "frame/parser.Y"
    {fr->saveFitsResampleSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1464:
#line 3257 "frame/parser.Y"
    {fr->saveNRRDFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1465:
#line 3259 "frame/parser.Y"
    {fr->saveNRRDChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1466:
#line 3261 "frame/parser.Y"
    {fr->saveNRRDSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1467:
#line 3265 "frame/parser.Y"
    {fr->saveENVIFileCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (FitsFile::ArchType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1468:
#line 3269 "frame/parser.Y"
    {fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real));;}
    break;

  case 1469:
#line 3271 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1470:
#line 3275 "frame/parser.Y"
    {fr->smoothDeleteCmd();;}
    break;

  case 1471:
#line 3278 "frame/parser.Y"
    {(yyval.integer) = Context::BOXCAR;;}
    break;

  case 1472:
#line 3279 "frame/parser.Y"
    {(yyval.integer) = Context::TOPHAT;;}
    break;

  case 1473:
#line 3280 "frame/parser.Y"
    {(yyval.integer) = Context::GAUSSIAN;;}
    break;

  case 1474:
#line 3281 "frame/parser.Y"
    {(yyval.integer) = Context::ELLIPTIC;;}
    break;

  case 1475:
#line 3284 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1476:
#line 3286 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(1) - (5)].integer),BBox((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1477:
#line 3288 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1478:
#line 3291 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(2) - (6)].integer),BBox((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 1480:
#line 3293 "frame/parser.Y"
    {fr->updateFitsCenterCmd();;}
    break;

  case 1481:
#line 3295 "frame/parser.Y"
    {fr->updateFitsCenterCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1482:
#line 3298 "frame/parser.Y"
    {fr->sliceCmd(2,(yyvsp[(1) - (1)].integer));;}
    break;

  case 1483:
#line 3299 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1484:
#line 3300 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].real), (Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1485:
#line 3303 "frame/parser.Y"
    {fr->warpCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1486:
#line 3304 "frame/parser.Y"
    {fr->warpToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1487:
#line 3308 "frame/parser.Y"
    {fr->wcsCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1489:
#line 3310 "frame/parser.Y"
    {fr->wcsResetCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1492:
#line 3315 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1493:
#line 3316 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1494:
#line 3317 "frame/parser.Y"
    {fr->wcsAppendTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1495:
#line 3320 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1496:
#line 3321 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1497:
#line 3322 "frame/parser.Y"
    {fr->wcsReplaceTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1498:
#line 3325 "frame/parser.Y"
    {fr->wcsAlignCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1499:
#line 3327 "frame/parser.Y"
    {
	  // used by backup
	  fr->wcsAlignCmd((yyvsp[(1) - (3)].integer), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1500:
#line 3332 "frame/parser.Y"
    {fr->wcsAlign2Cmd((yyvsp[(2) - (4)].integer), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1501:
#line 3333 "frame/parser.Y"
    {fr->wcsAlignPointerClearCmd();;}
    break;

  case 1502:
#line 3336 "frame/parser.Y"
    {
#ifdef __WIN32
	  fr->win32PrintCmd();
#endif
	;}
    break;

  case 1503:
#line 3343 "frame/parser.Y"
    {fr->zoomCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1504:
#line 3345 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1505:
#line 3347 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1506:
#line 3352 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(6) - (6)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 1508:
#line 3356 "frame/parser.Y"
    {fr->zoomToFitCmd(1);;}
    break;

  case 1509:
#line 3357 "frame/parser.Y"
    {fr->zoomToFitCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1510:
#line 3358 "frame/parser.Y"
    {fr->zoomToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1511:
#line 3360 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1512:
#line 3362 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1513:
#line 3367 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)), Vector((yyvsp[(6) - (6)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (6)].integer), (Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;


/* Line 1267 of yacc.c.  */
#line 12608 "frame/parser.C"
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


#line 3371 "frame/parser.Y"


static void setProps(unsigned short* props, unsigned short prop, int value)
{
  if (value)
    *props |= prop;
  else
    *props &= ~prop;
}

