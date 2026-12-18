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
#define YYLAST   6013

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  404
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  251
/* YYNRULES -- Number of rules.  */
#define YYNRULES  1500
/* YYNRULES -- Number of states.  */
#define YYNSTATES  3275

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
    1826,  1828,  1829,  1832,  1835,  1836,  1838,  1841,  1843,  1850,
    1856,  1858,  1860,  1862,  1865,  1868,  1871,  1873,  1875,  1877,
    1879,  1882,  1884,  1886,  1888,  1891,  1893,  1895,  1897,  1900,
    1903,  1906,  1907,  1909,  1910,  1912,  1914,  1916,  1918,  1920,
    1922,  1924,  1926,  1929,  1932,  1935,  1937,  1939,  1942,  1946,
    1948,  1951,  1954,  1959,  1965,  1967,  1978,  1980,  1983,  1987,
    1991,  1994,  1997,  2000,  2003,  2006,  2009,  2012,  2015,  2018,
    2022,  2025,  2028,  2033,  2038,  2043,  2047,  2051,  2057,  2062,
    2067,  2072,  2076,  2080,  2084,  2088,  2092,  2096,  2099,  2102,
    2107,  2111,  2115,  2119,  2123,  2128,  2133,  2138,  2143,  2149,
    2154,  2161,  2169,  2174,  2179,  2185,  2188,  2192,  2196,  2200,
    2204,  2208,  2212,  2216,  2219,  2223,  2227,  2231,  2235,  2240,
    2244,  2250,  2257,  2261,  2265,  2270,  2274,  2278,  2282,  2286,
    2290,  2296,  2300,  2304,  2309,  2313,  2316,  2319,  2321,  2325,
    2330,  2335,  2340,  2345,  2350,  2357,  2362,  2367,  2373,  2378,
    2383,  2388,  2393,  2399,  2404,  2411,  2419,  2424,  2429,  2435,
    2441,  2447,  2453,  2459,  2465,  2473,  2479,  2485,  2492,  2497,
    2502,  2507,  2512,  2517,  2524,  2529,  2534,  2540,  2546,  2552,
    2558,  2564,  2571,  2577,  2585,  2594,  2600,  2606,  2613,  2617,
    2621,  2625,  2629,  2634,  2638,  2644,  2651,  2655,  2659,  2664,
    2668,  2672,  2676,  2680,  2684,  2690,  2694,  2698,  2703,  2708,
    2713,  2717,  2723,  2728,  2733,  2738,  2745,  2750,  2757,  2760,
    2764,  2769,  2772,  2777,  2783,  2790,  2797,  2804,  2806,  2808,
    2810,  2813,  2816,  2819,  2823,  2827,  2830,  2843,  2846,  2849,
    2851,  2855,  2860,  2863,  2864,  2868,  2870,  2873,  2876,  2879,
    2882,  2885,  2890,  2895,  2900,  2905,  2909,  2913,  2918,  2924,
    2933,  2940,  2950,  2957,  2965,  2976,  2988,  3001,  3011,  3017,
    3024,  3028,  3034,  3040,  3046,  3053,  3059,  3064,  3069,  3074,
    3084,  3095,  3107,  3117,  3124,  3131,  3138,  3145,  3152,  3159,
    3166,  3173,  3180,  3188,  3196,  3199,  3204,  3209,  3214,  3219,
    3225,  3230,  3235,  3241,  3247,  3251,  3256,  3261,  3266,  3274,
    3284,  3291,  3302,  3314,  3327,  3337,  3341,  3344,  3348,  3354,
    3360,  3368,  3373,  3377,  3381,  3388,  3396,  3405,  3413,  3421,
    3426,  3431,  3436,  3446,  3451,  3455,  3460,  3468,  3476,  3479,
    3483,  3487,  3491,  3496,  3499,  3502,  3507,  3512,  3523,  3527,
    3532,  3534,  3538,  3541,  3544,  3547,  3550,  3554,  3560,  3565,
    3571,  3574,  3577,  3580,  3583,  3587,  3590,  3593,  3596,  3600,
    3603,  3607,  3612,  3616,  3620,  3627,  3632,  3635,  3639,  3642,
    3645,  3650,  3654,  3658,  3661,  3665,  3667,  3670,  3672,  3675,
    3678,  3681,  3685,  3687,  3689,  3691,  3693,  3696,  3698,  3701,
    3704,  3706,  3709,  3712,  3714,  3717,  3719,  3721,  3723,  3725,
    3727,  3729,  3731,  3733,  3734,  3736,  3739,  3742,  3745,  3749,
    3755,  3763,  3771,  3778,  3784,  3790,  3797,  3804,  3811,  3817,
    3824,  3831,  3838,  3845,  3852,  3859,  3866,  3873,  3881,  3893,
    3901,  3909,  3917,  3927,  3937,  3948,  3961,  3974,  3978,  3981,
    3982,  3984,  3988,  3993,  3998,  4003,  4004,  4006,  4008,  4013,
    4018,  4020,  4022,  4024,  4026,  4028,  4030,  4032,  4034,  4037,
    4039,  4041,  4043,  4047,  4051,  4060,  4067,  4078,  4086,  4094,
    4100,  4107,  4114,  4118,  4121,  4124,  4128,  4133,  4139,  4145,
    4151,  4155,  4160,  4166,  4172,  4178,  4184,  4187,  4191,  4195,
    4199,  4205,  4209,  4213,  4217,  4221,  4225,  4230,  4236,  4242,
    4248,  4254,  4258,  4263,  4269,  4275,  4278,  4281,  4285,  4289,
    4295,  4302,  4309,  4313,  4317,  4321,  4328,  4335,  4341,  4347,
    4350,  4354,  4358,  4364,  4371,  4375,  4378,  4381,  4385,  4388,
    4392,  4395,  4399,  4403,  4409,  4416,  4419,  4422,  4425,  4428,
    4430,  4435,  4440,  4442,  4445,  4448,  4451,  4454,  4457,  4460,
    4463,  4467,  4470,  4474,  4477,  4481,  4483,  4485,  4487,  4489,
    4491,  4493,  4494,  4497,  4498,  4501,  4502,  4504,  4505,  4506,
    4508,  4510,  4512,  4514,  4516,  4524,  4533,  4536,  4543,  4546,
    4553,  4556,  4560,  4563,  4565,  4567,  4571,  4575,  4577,  4582,
    4585,  4587,  4591,  4595,  4600,  4604,  4608,  4612,  4614,  4616,
    4618,  4620,  4622,  4624,  4626,  4628,  4630,  4632,  4634,  4636,
    4638,  4640,  4642,  4645,  4646,  4647,  4650,  4657,  4665,  4668,
    4670,  4674,  4676,  4680,  4682,  4684,  4686,  4689,  4692,  4694,
    4698,  4699,  4700,  4703,  4706,  4708,  4712,  4718,  4719,  4721,
    4723,  4726,  4729,  4733,  4736,  4740,  4743,  4747,  4750,  4754,
    4756,  4759,  4761,  4764,  4766,  4769,  4771,  4774,  4776,  4779,
    4781,  4784,  4786,  4789,  4791,  4794,  4797,  4801,  4804,  4807,
    4810,  4813,  4815,  4817,  4819,  4821,  4826,  4829,  4833,  4837,
    4840,  4844,  4847,  4850,  4853,  4857,  4861,  4865,  4868,  4872,
    4874,  4878,  4882,  4884,  4887,  4890,  4893,  4896,  4906,  4913,
    4915,  4917,  4919,  4921,  4924,  4927,  4931,  4935,  4937,  4940,
    4944,  4948,  4950,  4953,  4955,  4957,  4959,  4961,  4963,  4965,
    4967,  4969,  4972,  4975,  4980,  4983,  4986,  4989,  4992,  4995,
    5000,  5003,  5006,  5009,  5012,  5015,  5020,  5022,  5025,  5028,
    5031,  5035,  5037,  5039,  5041,  5044,  5047,  5050,  5053,  5056,
    5059,  5062,  5065,  5068,  5072,  5076,  5080,  5084,  5088,  5092,
    5094,  5097,  5100,  5103,  5107,  5110,  5114,  5118,  5122,  5126,
    5130,  5134,  5137,  5140,  5143,  5146,  5149,  5152,  5155,  5158,
    5161,  5164,  5167,  5170,  5173,  5176,  5180,  5184,  5188,  5191,
    5194,  5197,  5201,  5205,  5209,  5212,  5215,  5218,  5221,  5224,
    5227,  5231,  5235,  5239,  5242,  5245,  5248,  5251,  5254,  5257,
    5261,  5265,  5269,  5272,  5275,  5278,  5281,  5284,  5287,  5290,
    5293,  5296,  5300,  5304,  5308,  5313,  5320,  5323,  5325,  5327,
    5329,  5331,  5333,  5334,  5340,  5342,  5349,  5353,  5356,  5361,
    5363,  5366,  5369,  5372,  5376,  5380,  5383,  5386,  5389,  5392,
    5395,  5398,  5402,  5405,  5408,  5412,  5414,  5418,  5423,  5426,
    5428,  5431,  5437,  5444,  5451,  5454,  5456,  5459,  5462,  5468,
    5475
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
     526,    -1,   225,   417,    -1,    -1,   261,    -1,    91,   528,
      -1,   108,    -1,   416,   423,   424,   529,     5,     5,    -1,
     416,   423,   424,   529,     5,    -1,    20,    -1,   270,    -1,
      19,    -1,    44,    72,    -1,    47,   531,    -1,    85,   532,
      -1,    92,    -1,   103,    -1,   104,    -1,   110,    -1,   139,
     533,    -1,   159,    -1,   177,    -1,   184,    -1,   209,   534,
      -1,   256,    -1,   178,    -1,   312,    -1,   326,   416,    -1,
     359,   535,    -1,    80,     5,    -1,    -1,    33,    -1,    -1,
      47,    -1,    95,    -1,   219,    -1,   168,    -1,   298,    -1,
     253,    -1,   344,    -1,   416,    -1,    63,   416,    -1,   126,
     416,    -1,   198,   416,    -1,    17,    -1,   219,    -1,   333,
     416,    -1,   229,     4,     4,    -1,   127,    -1,   212,     5,
      -1,    96,   538,    -1,   299,   133,   225,   537,    -1,   299,
       4,     4,     4,     4,    -1,   348,    -1,   359,   406,   406,
     406,   406,   406,   406,   406,   406,     4,    -1,     5,    -1,
       5,     4,    -1,     4,     4,    61,    -1,     4,     4,   416,
      -1,   220,   408,    -1,    26,   540,    -1,    29,   555,    -1,
     123,   542,    -1,   139,   543,    -1,   180,   559,    -1,   237,
     554,    -1,   255,   557,    -1,     5,     5,    -1,     5,     5,
       4,    -1,   332,   558,    -1,   390,   556,    -1,     5,    13,
       5,   428,    -1,     5,    14,     5,   428,    -1,     5,    66,
       5,   428,    -1,     5,   217,   428,    -1,     5,   218,   428,
      -1,     5,   303,   426,     4,   428,    -1,     5,   314,     4,
     428,    -1,     5,   315,     4,   428,    -1,     5,   352,     5,
     428,    -1,   283,    95,   541,    -1,   174,    95,   541,    -1,
     173,    95,   541,    -1,     5,    13,     5,    -1,     5,    14,
       5,    -1,     5,    66,     5,    -1,     5,   217,    -1,     5,
     218,    -1,     5,   303,   426,     4,    -1,     5,   314,     4,
      -1,     5,   315,     4,    -1,     5,   352,     5,    -1,     5,
       5,   311,    -1,     5,    13,     5,   428,    -1,     5,    14,
       5,   428,    -1,     5,    66,     5,   428,    -1,     5,   217,
     427,   428,    -1,     5,     5,   311,   427,   428,    -1,     5,
     218,   427,   428,    -1,     5,   303,   426,     4,   427,   428,
      -1,     5,   319,   426,     4,     4,   427,   428,    -1,     5,
     314,     4,   428,    -1,     5,   315,     4,   428,    -1,     5,
     352,     5,   427,   428,    -1,   310,   544,    -1,   129,    95,
     545,    -1,   283,   178,   553,    -1,   283,    95,   552,    -1,
     174,   178,   553,    -1,   174,    95,   552,    -1,   173,   178,
     553,    -1,   173,    95,   552,    -1,   219,   546,    -1,     5,
      13,     5,    -1,     5,    14,     5,    -1,     5,    66,     5,
      -1,     5,   217,   427,    -1,     5,     5,   311,   427,    -1,
       5,   218,   427,    -1,     5,   303,   426,     4,   427,    -1,
       5,   319,   426,     4,     4,   427,    -1,     5,   314,     4,
      -1,     5,   315,     4,    -1,     5,   352,     5,   427,    -1,
       5,    13,     5,    -1,     5,    14,     5,    -1,     5,    66,
       5,    -1,     5,   217,   427,    -1,     5,   218,   427,    -1,
       5,   303,   426,     4,   427,    -1,     5,   314,     4,    -1,
       5,   315,     4,    -1,     5,   352,     5,   427,    -1,   178,
     183,   547,    -1,   183,   548,    -1,   178,   549,    -1,   551,
      -1,   178,   387,   550,    -1,     5,    13,     5,   428,    -1,
       5,    14,     5,   428,    -1,     5,    66,     5,   428,    -1,
       5,   217,   427,   428,    -1,     5,   218,   427,   428,    -1,
       5,   303,   426,     4,   427,   428,    -1,     5,   314,     4,
     428,    -1,     5,   315,     4,   428,    -1,     5,   352,     5,
     427,   428,    -1,     5,    13,     5,   428,    -1,     5,    14,
       5,   428,    -1,     5,    66,     5,   428,    -1,     5,   217,
     427,   428,    -1,     5,     5,   311,   427,   428,    -1,     5,
     218,   427,   428,    -1,     5,   303,   426,     4,   427,   428,
      -1,     5,   319,   426,     4,     4,   427,   428,    -1,     5,
     314,     4,   428,    -1,     5,   315,     4,   428,    -1,     5,
     352,     5,   427,   428,    -1,   417,     5,    13,     5,   428,
      -1,   417,     5,    14,     5,   428,    -1,   417,     5,    66,
       5,   428,    -1,   417,     5,   217,   427,   428,    -1,   417,
       5,   218,   427,   428,    -1,   417,     5,   303,   426,     4,
     427,   428,    -1,   417,     5,   314,     4,   428,    -1,   417,
       5,   315,     4,   428,    -1,   417,     5,   352,     5,   427,
     428,    -1,     5,    13,     5,   428,    -1,     5,    14,     5,
     428,    -1,     5,    66,     5,   428,    -1,     5,   217,   427,
     428,    -1,     5,   218,   427,   428,    -1,     5,   303,   426,
       4,   427,   428,    -1,     5,   314,     4,   428,    -1,     5,
     315,     4,   428,    -1,     5,   352,     5,   427,   428,    -1,
     417,     5,    13,     5,   428,    -1,   417,     5,    14,     5,
     428,    -1,   417,     5,    66,     5,   428,    -1,   417,     5,
     217,   427,   428,    -1,   417,     5,     5,   311,   427,   428,
      -1,   417,     5,   218,   427,   428,    -1,   417,     5,   303,
     426,     4,   427,   428,    -1,   417,     5,   319,   426,     4,
       4,   427,   428,    -1,   417,     5,   314,     4,   428,    -1,
     417,     5,   315,     4,   428,    -1,   417,     5,   352,     5,
     427,   428,    -1,     5,    13,     5,    -1,     5,    14,     5,
      -1,     5,    66,     5,    -1,     5,   217,   427,    -1,     5,
       5,   311,   427,    -1,     5,   218,   427,    -1,     5,   303,
     426,     4,   427,    -1,     5,   319,   426,     4,     4,   427,
      -1,     5,   314,     4,    -1,     5,   315,     4,    -1,     5,
     352,     5,   427,    -1,     5,    13,     5,    -1,     5,    14,
       5,    -1,     5,    66,     5,    -1,     5,   217,   427,    -1,
       5,   218,   427,    -1,     5,   303,   426,     4,   427,    -1,
       5,   314,     4,    -1,     5,   315,     4,    -1,     5,   352,
       5,   427,    -1,     5,    13,     5,   428,    -1,     5,    66,
       5,   428,    -1,     5,   217,   428,    -1,     5,   303,   426,
       4,   428,    -1,     5,   314,     4,   428,    -1,     5,   352,
       5,   428,    -1,     5,     5,     5,   428,    -1,   219,   417,
       5,     5,     5,   428,    -1,     5,     5,     5,   428,    -1,
     219,   417,     5,     5,     5,   428,    -1,     5,     5,    -1,
     310,     5,     5,    -1,   219,   417,     5,     5,    -1,     5,
     428,    -1,     5,    13,     5,   428,    -1,   310,     5,    13,
       5,   428,    -1,   219,   417,     5,    13,     5,   428,    -1,
     102,     4,     4,     4,     4,     4,    -1,   214,     4,     4,
       4,     4,     4,    -1,   122,    -1,   266,    -1,   408,    -1,
     157,   408,    -1,    96,   408,    -1,    72,     5,    -1,     5,
       4,     4,    -1,   348,   406,   406,    -1,   398,   406,    -1,
       5,     5,   417,   423,     5,     5,   417,   423,   406,   417,
     425,     5,    -1,    65,   566,    -1,    72,     5,    -1,    88,
      -1,    81,   572,     5,    -1,    81,   572,   352,     5,    -1,
      83,   108,    -1,    -1,    91,   564,   567,    -1,    97,    -1,
     108,   570,    -1,   116,   571,    -1,   125,     4,    -1,   144,
       5,    -1,   168,    16,    -1,   168,   242,   406,   406,    -1,
     168,   340,   406,   406,    -1,     4,    20,   432,   408,    -1,
      20,   320,    60,     5,    -1,    20,   320,    60,    -1,     4,
      21,   411,    -1,     4,    21,   411,   418,    -1,     4,    21,
     411,   416,   423,    -1,     4,    22,   274,   406,   406,     4,
     416,   425,    -1,     4,    22,   274,     5,   416,   425,    -1,
       4,    54,   274,   406,   406,   406,     4,   416,   425,    -1,
       4,    54,   274,     5,   416,   425,    -1,     4,    53,   274,
     406,   406,   416,   425,    -1,     4,    57,   116,   411,   411,
       4,   406,   406,   406,     4,    -1,     4,    57,   116,   411,
     411,     4,   406,   406,   406,     4,   418,    -1,     4,    57,
     116,   411,   411,     4,   406,   406,   406,     4,   416,   423,
      -1,     4,    57,   116,     5,     5,   416,   423,   416,   425,
      -1,     4,    60,   565,     5,     5,    -1,     4,    68,   274,
     406,   416,   425,    -1,     4,    72,     5,    -1,     4,    82,
      27,   408,   408,    -1,     4,    82,   122,   429,   429,    -1,
       4,    82,   188,     5,     5,    -1,     4,    82,   274,   406,
     416,   425,    -1,     4,    82,   326,   416,   423,    -1,     4,
      83,   155,   408,    -1,     4,    83,    28,   408,    -1,     4,
      83,   343,     5,    -1,     4,    90,   116,   411,   411,     4,
     406,   406,     4,    -1,     4,    90,   116,   411,   411,     4,
     406,   406,     4,   418,    -1,     4,    90,   116,   411,   411,
       4,   406,   406,     4,   416,   423,    -1,     4,    90,   116,
       5,     5,   416,   423,   416,   425,    -1,     4,    91,    22,
     274,   406,   406,    -1,     4,    91,    54,   274,   406,   406,
      -1,     4,    91,    57,    21,   406,   406,    -1,     4,    91,
      57,   274,   406,   406,    -1,     4,    91,   121,   274,   406,
     406,    -1,     4,    91,   124,    21,   406,   406,    -1,     4,
      91,   124,   274,   406,   406,    -1,     4,    91,    90,    21,
     406,   406,    -1,     4,    91,    90,   274,   406,   406,    -1,
       4,    91,   262,   356,     4,   406,   406,    -1,     4,    91,
     297,   356,     4,   406,   406,    -1,     4,   108,    -1,     4,
     108,    22,     4,    -1,     4,   108,    54,     4,    -1,     4,
     108,    57,     4,    -1,     4,   108,   121,     4,    -1,     4,
     108,    60,   565,     5,    -1,     4,   108,   124,     4,    -1,
       4,   108,    90,     4,    -1,     4,   108,   262,   356,     4,
      -1,     4,   108,   297,   356,     4,    -1,     4,   108,   328,
      -1,     4,   108,   328,     5,    -1,     4,   108,   328,     4,
      -1,     4,   116,    43,     4,    -1,     4,   120,   274,   406,
     406,   416,   425,    -1,     4,   121,   274,   406,   406,   406,
       4,   416,   425,    -1,     4,   121,   274,     5,   416,   425,
      -1,     4,   124,   116,   411,   411,     4,   406,   406,   406,
       4,    -1,     4,   124,   116,   411,   411,     4,   406,   406,
     406,     4,   418,    -1,     4,   124,   116,   411,   411,     4,
     406,   406,   406,     4,   416,   423,    -1,     4,   124,   116,
       5,     5,   416,   423,   416,   425,    -1,     4,   144,     5,
      -1,     4,   168,    -1,     4,   168,   242,    -1,     4,   197,
      27,   408,   408,    -1,     4,   197,   122,   429,   429,    -1,
       4,   197,   260,   416,   423,   415,   415,    -1,     4,   224,
     406,   406,    -1,     4,   224,   148,    -1,     4,   224,    38,
      -1,     4,   224,   339,   416,   423,   415,    -1,     4,   262,
     260,   416,   423,   424,     5,    -1,     4,   262,   260,   416,
     423,   424,   352,     5,    -1,     4,   262,   280,   406,   406,
     416,   425,    -1,     4,   297,   280,   406,   406,   416,   425,
      -1,     4,   260,   301,   430,    -1,     4,   260,   309,     4,
      -1,     4,   260,   156,     5,    -1,     4,   268,   416,   423,
     415,   415,   406,   416,   425,    -1,     4,   269,   585,   408,
      -1,     4,   285,    43,    -1,     4,   286,   145,     5,    -1,
       4,   286,   260,   416,   423,   415,   415,    -1,     4,   286,
     326,   416,   423,   416,   425,    -1,     4,   298,    -1,     4,
     298,   242,    -1,     4,   328,     5,    -1,     4,   330,     5,
      -1,     4,   330,   285,   408,    -1,     4,   345,    -1,     4,
     347,    -1,     4,   354,    27,   408,    -1,     4,   354,   122,
     429,    -1,     4,   354,   260,   416,   423,   415,   416,   425,
     406,   411,    -1,     4,   388,     4,    -1,     4,   101,     4,
       4,    -1,   186,    -1,   186,   406,   406,    -1,   199,   580,
      -1,   200,   581,    -1,   224,   582,    -1,   267,   408,    -1,
     269,   585,   408,    -1,   269,   585,   408,   406,   406,    -1,
     285,    43,   406,   406,    -1,   285,   221,   406,   406,     4,
      -1,   285,   122,    -1,   290,   589,    -1,   298,   590,    -1,
     306,   591,    -1,     5,    72,     5,    -1,     5,    88,    -1,
       5,   108,    -1,     5,    97,    -1,     5,   144,     5,    -1,
       5,   168,    -1,     5,   168,   242,    -1,     5,   224,   406,
     406,    -1,     5,   224,   148,    -1,     5,   224,    38,    -1,
       5,   224,   339,   416,   423,   415,    -1,     5,   269,   585,
     408,    -1,     5,   298,    -1,     5,   298,   242,    -1,     5,
     345,    -1,     5,   347,    -1,   328,   116,     5,     5,    -1,
     328,   108,     5,    -1,   328,   108,    16,    -1,   328,     5,
      -1,   328,   348,     5,    -1,   253,    -1,   253,   416,    -1,
     344,    -1,   345,    16,    -1,   347,    16,    -1,   388,     4,
      -1,   101,     4,     4,    -1,   298,    -1,   347,    -1,   168,
      -1,   345,    -1,    43,   224,    -1,   224,    -1,   122,   224,
      -1,    43,   116,    -1,   116,    -1,   122,   116,    -1,    43,
     285,    -1,   285,    -1,   122,   285,    -1,   108,    -1,   330,
      -1,    72,    -1,   388,    -1,   269,    -1,   144,    -1,   186,
      -1,   348,    -1,    -1,     4,    -1,    32,   408,    -1,   274,
     406,    -1,   182,     4,    -1,   247,     4,   406,    -1,    68,
     406,   406,   406,   586,    -1,   120,   406,   406,   406,   406,
     410,   586,    -1,    53,   406,   406,   406,   406,   410,   586,
      -1,   262,   406,   406,   406,   406,   586,    -1,   262,    61,
     352,     5,   586,    -1,   297,    61,   352,     5,   586,    -1,
     297,   406,   406,   406,   406,   586,    -1,   197,   406,   406,
     406,   406,   586,    -1,   354,   406,   406,   406,   406,   586,
      -1,   330,   406,   406,   410,   586,    -1,    68,   260,   406,
     406,   431,   586,    -1,    53,   260,   406,   406,   431,   586,
      -1,   111,   260,   406,   406,   431,   586,    -1,    93,   260,
     406,   406,   431,   586,    -1,   402,   260,   406,   406,   431,
     586,    -1,    27,   260,   406,   406,   431,   586,    -1,    56,
     260,   406,   406,   431,   586,    -1,   156,   260,   406,   406,
       5,   586,    -1,   156,   260,   406,   406,     4,     5,   586,
      -1,   286,   406,   406,   406,   406,   416,   423,   416,   425,
       5,   586,    -1,    82,   406,   406,   406,   416,   423,   586,
      -1,   268,   406,   406,   406,   406,   406,   586,    -1,    22,
     406,   406,   406,   406,     4,   586,    -1,   121,   406,   406,
     406,   406,   406,     4,   410,   586,    -1,    54,   406,   406,
     406,   406,   406,     4,   410,   586,    -1,    90,   406,   406,
     411,   411,     4,   406,   406,     4,   586,    -1,   124,   406,
     406,   411,   411,     4,   406,   406,   406,     4,   410,   586,
      -1,    57,   406,   406,   411,   411,     4,   406,   406,   406,
       4,   410,   586,    -1,    83,   568,   586,    -1,   329,   569,
      -1,    -1,     4,    -1,     5,   406,   406,    -1,   352,     5,
     406,   406,    -1,   406,   406,   352,     5,    -1,     5,   416,
     423,   415,    -1,    -1,   298,    -1,    16,    -1,    43,   406,
     406,     4,    -1,   221,   406,   406,     4,    -1,   122,    -1,
     115,    -1,   391,    -1,    69,    -1,   289,    -1,   288,    -1,
     271,    -1,   392,    -1,    65,   574,    -1,    72,    -1,   144,
      -1,   125,    -1,   161,   406,   406,    -1,   176,   406,   406,
      -1,     4,    20,    90,     5,     5,     5,   416,     4,    -1,
       4,    20,   170,     5,     5,     4,    -1,     4,    20,   258,
       5,     5,     5,     5,   416,   423,   433,    -1,     4,    20,
     259,     5,     5,   416,   433,    -1,     4,    20,   273,     5,
       5,     5,   416,    -1,     4,    20,   320,   416,   423,    -1,
       4,    20,   320,   102,   416,   423,    -1,    20,   320,    16,
     102,   416,   423,    -1,    20,   320,   399,    -1,   176,    16,
      -1,     4,    21,    -1,     4,    21,   418,    -1,     4,    21,
     416,   423,    -1,     4,    22,   274,   416,   425,    -1,     4,
      54,   274,   416,   425,    -1,     4,    53,   274,   416,   425,
      -1,     4,    57,    21,    -1,     4,    57,    21,   418,    -1,
       4,    57,    21,   416,   423,    -1,     4,    57,   274,   416,
     425,    -1,     4,    64,   416,   423,   424,    -1,     4,    68,
     274,   416,   425,    -1,     4,    72,    -1,     4,    82,    27,
      -1,     4,    82,   122,    -1,     4,    82,   188,    -1,     4,
      82,   274,   416,   425,    -1,     4,    82,   326,    -1,     4,
      83,   155,    -1,     4,    83,    28,    -1,     4,    83,   343,
      -1,     4,    90,    21,    -1,     4,    90,    21,   418,    -1,
       4,    90,    21,   416,   423,    -1,     4,    90,   274,   416,
     425,    -1,     4,   120,   274,   416,   425,    -1,     4,   121,
     274,   416,   425,    -1,     4,   124,    21,    -1,     4,   124,
      21,   418,    -1,     4,   124,    21,   416,   423,    -1,     4,
     124,   274,   416,   425,    -1,     4,   144,    -1,     4,   168,
      -1,     4,   197,    27,    -1,     4,   197,   122,    -1,     4,
     197,   192,   416,   425,    -1,     4,   197,   260,   416,   423,
     424,    -1,     4,   207,   192,   406,   416,   425,    -1,     4,
     260,   301,    -1,     4,   260,   309,    -1,     4,   260,   156,
      -1,     4,   262,   260,   416,   423,   424,    -1,     4,   268,
     260,   416,   423,   424,    -1,     4,   268,   192,   416,   425,
      -1,     4,   268,   335,   416,   425,    -1,     4,   269,    -1,
       4,   269,   585,    -1,     4,   286,   145,    -1,     4,   286,
     192,   416,   425,    -1,     4,   286,   260,   416,   423,   424,
      -1,     4,   286,   326,    -1,     4,   298,    -1,     4,   328,
      -1,     4,   328,     4,    -1,     4,   330,    -1,     4,   330,
     285,    -1,     4,   343,    -1,     4,   354,    27,    -1,     4,
     354,   122,    -1,     4,   354,   192,   416,   425,    -1,     4,
     354,   260,   416,   423,   424,    -1,     4,   388,    -1,     4,
     101,    -1,   168,   575,    -1,   168,   238,    -1,   238,    -1,
     262,   297,   406,   406,    -1,   297,   297,   406,   406,    -1,
     267,    -1,   269,   585,    -1,   298,   576,    -1,   298,   238,
      -1,   306,   577,    -1,     5,    72,    -1,     5,   144,    -1,
       5,   176,    -1,     5,   269,   585,    -1,     5,   328,    -1,
       5,   328,   238,    -1,   328,    16,    -1,   328,   107,   225,
      -1,   388,    -1,   101,    -1,    32,    -1,   274,    -1,   182,
      -1,   247,    -1,    -1,   406,   406,    -1,    -1,   406,   406,
      -1,    -1,   330,    -1,    -1,    -1,   261,    -1,   276,    -1,
     350,    -1,    62,    -1,   146,    -1,   572,   416,   423,   424,
     408,   587,   594,    -1,   298,   572,   416,   423,   424,   408,
     587,   594,    -1,   572,     5,    -1,   572,     5,     4,     5,
     416,   423,    -1,   572,     4,    -1,   572,     4,     4,     5,
     416,   423,    -1,   139,     5,    -1,   139,     5,     5,    -1,
     406,   406,    -1,   148,    -1,    38,    -1,    43,   406,   406,
      -1,   221,   406,   406,    -1,   122,    -1,   339,   416,   423,
     415,    -1,   583,   584,    -1,   584,    -1,   585,   403,   408,
      -1,    72,   403,     5,    -1,   101,   403,     4,     4,    -1,
     388,   403,     4,    -1,   144,   403,     5,    -1,   330,   403,
       5,    -1,   597,    -1,   598,    -1,   232,    -1,   298,    -1,
     168,    -1,   100,    -1,   141,    -1,   116,    -1,   224,    -1,
     285,    -1,   108,    -1,   179,    -1,   316,    -1,   134,    -1,
     578,    -1,   578,   583,    -1,    -1,    -1,   588,   592,    -1,
       5,   572,   416,   423,   424,   408,    -1,   298,     5,   572,
     416,   423,   424,   408,    -1,   329,     5,    -1,    16,    -1,
     242,   406,   406,    -1,   340,    -1,   340,   406,   406,    -1,
     136,    -1,   191,    -1,   408,    -1,   330,   408,    -1,   592,
     593,    -1,   593,    -1,   585,   403,   408,    -1,    -1,    -1,
     595,   596,    -1,   596,   597,    -1,   597,    -1,   328,   403,
       5,    -1,    60,   403,   565,     5,     5,    -1,    -1,    91,
      -1,     4,    -1,   190,     4,    -1,    72,     5,    -1,     4,
      72,     5,    -1,    49,   420,    -1,     4,    49,   420,    -1,
     337,   406,    -1,     4,   337,   406,    -1,   353,   408,    -1,
       4,   353,   408,    -1,   306,    -1,     4,   306,    -1,   167,
      -1,     4,   167,    -1,   108,    -1,     4,   108,    -1,   349,
      -1,     4,   349,    -1,   114,    -1,     4,   114,    -1,   336,
      -1,     4,   336,    -1,    52,    -1,     4,    52,    -1,    70,
      -1,    72,     5,    -1,   208,   419,    -1,   275,   406,   406,
      -1,   326,   416,    -1,   337,   406,    -1,    49,   420,    -1,
     208,     4,    -1,   402,    -1,   400,    -1,   392,    -1,   232,
      -1,   406,   406,   406,   406,    -1,   406,   406,    -1,   418,
     406,   406,    -1,   416,   423,   415,    -1,   339,   603,    -1,
      42,   406,   406,    -1,   221,   604,    -1,   267,   408,    -1,
     406,   406,    -1,   418,   406,   406,    -1,   416,   423,   415,
      -1,    43,   406,   406,    -1,   406,   406,    -1,   122,   406,
     406,    -1,   408,    -1,   359,   417,   423,    -1,     5,     4,
       4,    -1,   348,    -1,    78,   608,    -1,   193,     4,    -1,
     281,     4,    -1,   292,   406,    -1,     4,     4,     4,     4,
       4,     4,     4,     4,     4,    -1,     4,     4,     4,     4,
       4,     4,    -1,    59,    -1,   158,    -1,   283,    -1,    98,
      -1,   168,   610,    -1,   298,   611,    -1,    43,   406,   406,
      -1,   221,   406,   406,    -1,   122,    -1,   304,   122,    -1,
      43,   406,   406,    -1,   221,   406,   406,    -1,   122,    -1,
     304,   122,    -1,   216,    -1,    12,    -1,   137,    -1,   232,
      -1,    36,    -1,   118,    -1,     4,    -1,    70,    -1,    66,
       5,    -1,   326,   416,    -1,   353,     4,     4,     4,    -1,
     326,   416,    -1,    66,     5,    -1,    66,   172,    -1,    66,
     291,    -1,   326,   416,    -1,   353,     4,     4,     4,    -1,
      66,     5,    -1,    66,   172,    -1,    66,   291,    -1,    66,
     351,    -1,   326,   416,    -1,   353,     4,     4,     4,    -1,
     406,    -1,   406,   106,    -1,   221,   620,    -1,   339,   406,
      -1,   339,   406,   106,    -1,    43,    -1,   406,    -1,   122,
      -1,    26,   623,    -1,   139,   624,    -1,   397,   622,    -1,
     237,   641,    -1,   123,   642,    -1,   255,     5,    -1,   133,
       5,    -1,    66,     5,    -1,   314,     4,    -1,   133,     5,
     434,    -1,    66,     5,   434,    -1,   314,     4,   434,    -1,
     283,    95,   631,    -1,   174,    95,   634,    -1,   173,    95,
     637,    -1,   625,    -1,   178,   625,    -1,   327,   626,    -1,
     310,   627,    -1,   129,    95,   628,    -1,   219,   629,    -1,
     283,   178,   632,    -1,   283,    95,   633,    -1,   174,   178,
     635,    -1,   174,    95,   636,    -1,   173,   178,   638,    -1,
     173,    95,   639,    -1,   278,   640,    -1,   133,     5,    -1,
      66,     5,    -1,   314,     4,    -1,   133,     5,    -1,    66,
       5,    -1,   314,     4,    -1,   133,     5,    -1,    66,     5,
      -1,   314,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     314,     4,    -1,   178,   630,    -1,   133,     5,     4,    -1,
      66,     5,     4,    -1,   314,     4,     4,    -1,   133,     5,
      -1,    66,     5,    -1,   314,     4,    -1,   133,     5,   434,
      -1,    66,     5,   434,    -1,   314,     4,   434,    -1,   133,
       5,    -1,    66,     5,    -1,   314,     4,    -1,   133,     5,
      -1,    66,     5,    -1,   314,     4,    -1,   133,     5,   434,
      -1,    66,     5,   434,    -1,   314,     4,   434,    -1,   133,
       5,    -1,    66,     5,    -1,   314,     4,    -1,   133,     5,
      -1,    66,     5,    -1,   314,     4,    -1,   133,     5,   434,
      -1,    66,     5,   434,    -1,   314,     4,   434,    -1,   133,
       5,    -1,    66,     5,    -1,   314,     4,    -1,   133,     5,
      -1,    66,     5,    -1,   314,     4,    -1,   133,     5,    -1,
      66,     5,    -1,   314,     4,    -1,   133,     5,   434,    -1,
      66,     5,   434,    -1,   314,     4,   434,    -1,   133,     5,
       5,   434,    -1,   644,     4,     4,   406,   406,   411,    -1,
     644,     4,    -1,   108,    -1,    55,    -1,   341,    -1,   152,
      -1,   119,    -1,    -1,     4,   406,   406,   406,   406,    -1,
     236,    -1,   236,     4,   406,   406,   406,   406,    -1,   139,
     310,   646,    -1,   139,    64,    -1,   139,    64,   406,   406,
      -1,     4,    -1,     4,     4,    -1,   406,   416,    -1,   406,
     406,    -1,   339,   406,   406,    -1,   417,   423,   424,    -1,
      15,   651,    -1,   280,     4,    -1,   277,   650,    -1,    23,
     649,    -1,     4,     4,    -1,     4,     5,    -1,   330,     4,
       5,    -1,     4,     4,    -1,     4,     5,    -1,   330,     4,
       5,    -1,     4,    -1,     4,   417,   423,    -1,   339,     4,
     417,   423,    -1,   261,    70,    -1,   266,    -1,   406,   406,
      -1,   406,   406,    11,   406,   406,    -1,   406,   406,    11,
     418,   406,   406,    -1,   406,   406,    11,   416,   423,   415,
      -1,   339,   654,    -1,   138,    -1,   138,   406,    -1,   406,
     406,    -1,   406,   406,    11,   406,   406,    -1,   406,   406,
      11,   418,   406,   406,    -1,   406,   406,    11,   416,   423,
     415,    -1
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
    1514,  1517,  1518,  1519,  1522,  1523,  1526,  1527,  1530,  1533,
    1541,  1542,  1545,  1546,  1547,  1548,  1549,  1550,  1551,  1552,
    1553,  1554,  1555,  1556,  1557,  1558,  1559,  1560,  1561,  1562,
    1565,  1568,  1569,  1572,  1573,  1574,  1575,  1578,  1579,  1580,
    1581,  1584,  1585,  1586,  1587,  1588,  1589,  1590,  1593,  1594,
    1595,  1596,  1597,  1598,  1600,  1601,  1606,  1607,  1610,  1612,
    1614,  1617,  1618,  1619,  1620,  1621,  1622,  1623,  1626,  1638,
    1647,  1648,  1651,  1653,  1655,  1657,  1658,  1660,  1662,  1664,
    1666,  1668,  1669,  1670,  1673,  1674,  1675,  1676,  1677,  1678,
    1680,  1681,  1682,  1685,  1688,  1690,  1692,  1694,  1696,  1698,
    1700,  1702,  1705,  1707,  1709,  1711,  1712,  1713,  1714,  1715,
    1716,  1717,  1718,  1719,  1722,  1723,  1724,  1725,  1726,  1727,
    1728,  1730,  1732,  1733,  1734,  1737,  1738,  1739,  1740,  1741,
    1742,  1744,  1745,  1746,  1749,  1750,  1751,  1752,  1753,  1756,
    1759,  1762,  1765,  1768,  1771,  1774,  1777,  1780,  1785,  1788,
    1791,  1794,  1797,  1800,  1803,  1806,  1809,  1812,  1815,  1820,
    1823,  1826,  1829,  1832,  1835,  1838,  1841,  1844,  1849,  1851,
    1853,  1855,  1857,  1859,  1864,  1866,  1868,  1872,  1875,  1878,
    1881,  1884,  1887,  1890,  1893,  1896,  1899,  1902,  1907,  1908,
    1909,  1910,  1911,  1912,  1913,  1915,  1917,  1918,  1919,  1922,
    1923,  1924,  1925,  1926,  1927,  1929,  1930,  1931,  1934,  1936,
    1938,  1939,  1941,  1943,  1950,  1954,  1962,  1965,  1970,  1971,
    1973,  1981,  1982,  1984,  1986,  1991,  1992,  1993,  1996,  1999,
    2000,  2001,  2002,  2003,  2004,  2005,  2008,  2016,  2017,  2018,
    2019,  2021,  2023,  2024,  2024,  2025,  2026,  2027,  2028,  2029,
    2031,  2032,  2034,  2037,  2039,  2041,  2044,  2045,  2046,  2049,
    2052,  2055,  2059,  2062,  2065,  2068,  2072,  2077,  2082,  2084,
    2086,  2087,  2089,  2091,  2093,  2095,  2097,  2098,  2099,  2101,
    2103,  2105,  2109,  2114,  2116,  2118,  2120,  2122,  2124,  2126,
    2128,  2130,  2132,  2134,  2137,  2138,  2140,  2142,  2143,  2145,
    2147,  2148,  2149,  2151,  2153,  2154,  2155,  2157,  2158,  2161,
    2165,  2168,  2171,  2175,  2180,  2186,  2187,  2188,  2190,  2191,
    2192,  2196,  2198,  2199,  2200,  2203,  2206,  2209,  2212,  2215,
    2217,  2218,  2220,  2225,  2228,  2229,  2230,  2233,  2237,  2238,
    2240,  2241,  2242,  2244,  2245,  2247,  2248,  2249,  2254,  2255,
    2257,  2258,  2260,  2261,  2262,  2263,  2264,  2265,  2267,  2269,
    2271,  2272,  2273,  2275,  2277,  2278,  2279,  2280,  2281,  2282,
    2283,  2284,  2285,  2286,  2287,  2289,  2291,  2292,  2293,  2294,
    2296,  2297,  2298,  2299,  2300,  2302,  2303,  2304,  2305,  2306,
    2307,  2308,  2311,  2312,  2313,  2314,  2315,  2316,  2317,  2318,
    2319,  2320,  2321,  2322,  2323,  2324,  2325,  2326,  2327,  2328,
    2329,  2330,  2331,  2334,  2335,  2336,  2337,  2338,  2339,  2347,
    2354,  2363,  2372,  2379,  2384,  2389,  2396,  2404,  2412,  2419,
    2424,  2429,  2434,  2439,  2444,  2449,  2454,  2459,  2465,  2475,
    2485,  2495,  2502,  2512,  2522,  2531,  2543,  2556,  2562,  2565,
    2566,  2575,  2577,  2579,  2584,  2588,  2589,  2590,  2596,  2598,
    2600,  2603,  2604,  2605,  2606,  2607,  2608,  2609,  2612,  2613,
    2614,  2615,  2616,  2617,  2619,  2621,  2623,  2625,  2627,  2629,
    2631,  2633,  2635,  2638,  2639,  2640,  2641,  2643,  2646,  2648,
    2650,  2651,  2652,  2654,  2657,  2660,  2662,  2663,  2664,  2665,
    2666,  2668,  2669,  2670,  2671,  2672,  2673,  2674,  2676,  2678,
    2680,  2683,  2684,  2685,  2687,  2690,  2691,  2692,  2693,  2694,
    2696,  2699,  2703,  2704,  2705,  2706,  2709,  2712,  2715,  2717,
    2718,  2719,  2720,  2722,  2725,  2726,  2728,  2729,  2730,  2731,
    2732,  2734,  2735,  2736,  2738,  2741,  2742,  2743,  2744,  2745,
    2746,  2748,  2750,  2751,  2752,  2753,  2755,  2757,  2758,  2759,
    2760,  2761,  2762,  2764,  2765,  2767,  2768,  2771,  2772,  2773,
    2774,  2777,  2778,  2781,  2782,  2785,  2786,  2789,  2802,  2803,
    2807,  2808,  2812,  2813,  2816,  2820,  2826,  2828,  2831,  2833,
    2836,  2838,  2842,  2843,  2844,  2845,  2846,  2847,  2848,  2852,
    2853,  2856,  2857,  2858,  2859,  2860,  2861,  2862,  2863,  2866,
    2867,  2868,  2869,  2870,  2871,  2872,  2873,  2874,  2875,  2876,
    2877,  2880,  2881,  2884,  2885,  2885,  2888,  2890,  2892,  2895,
    2896,  2897,  2898,  2899,  2900,  2903,  2904,  2907,  2908,  2911,
    2915,  2916,  2916,  2919,  2920,  2923,  2926,  2930,  2931,  2932,
    2933,  2934,  2935,  2936,  2937,  2938,  2939,  2940,  2941,  2943,
    2944,  2945,  2946,  2947,  2948,  2949,  2950,  2951,  2952,  2953,
    2954,  2955,  2956,  2959,  2960,  2961,  2962,  2963,  2964,  2965,
    2966,  2972,  2973,  2974,  2975,  2978,  2980,  2981,  2986,  2988,
    2989,  2990,  2991,  2994,  2995,  3000,  3004,  3005,  3006,  3009,
    3010,  3015,  3016,  3019,  3021,  3022,  3023,  3028,  3030,  3036,
    3037,  3038,  3039,  3042,  3043,  3046,  3048,  3050,  3051,  3054,
    3056,  3057,  3058,  3061,  3062,  3063,  3066,  3067,  3068,  3071,
    3072,  3075,  3076,  3077,  3080,  3084,  3085,  3086,  3087,  3088,
    3091,  3092,  3093,  3094,  3095,  3096,  3099,  3100,  3101,  3102,
    3103,  3106,  3107,  3108,  3111,  3112,  3113,  3114,  3115,  3116,
    3119,  3120,  3121,  3124,  3126,  3128,  3130,  3131,  3132,  3135,
    3136,  3137,  3138,  3139,  3140,  3141,  3142,  3143,  3144,  3145,
    3146,  3147,  3150,  3151,  3152,  3155,  3156,  3157,  3160,  3161,
    3162,  3165,  3166,  3167,  3170,  3171,  3172,  3173,  3176,  3177,
    3178,  3181,  3183,  3185,  3189,  3190,  3191,  3194,  3195,  3196,
    3199,  3201,  3203,  3207,  3208,  3209,  3212,  3213,  3214,  3217,
    3219,  3221,  3225,  3226,  3227,  3230,  3231,  3232,  3235,  3236,
    3237,  3240,  3242,  3244,  3248,  3252,  3254,  3259,  3262,  3263,
    3264,  3265,  3268,  3269,  3272,  3274,  3276,  3277,  3278,  3282,
    3283,  3284,  3287,  3288,  3291,  3293,  3294,  3295,  3296,  3299,
    3300,  3301,  3304,  3305,  3306,  3309,  3310,  3315,  3317,  3320,
    3327,  3328,  3330,  3335,  3337,  3340,  3341,  3342,  3343,  3345,
    3350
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
     524,   525,   525,   525,   526,   526,   527,   527,   528,   528,
     529,   529,   530,   530,   530,   530,   530,   530,   530,   530,
     530,   530,   530,   530,   530,   530,   530,   530,   530,   530,
     531,   532,   532,   533,   533,   533,   533,   534,   534,   534,
     534,   535,   535,   535,   535,   535,   535,   535,   536,   536,
     536,   536,   536,   536,   536,   536,   537,   537,   538,   538,
     538,   539,   539,   539,   539,   539,   539,   539,   539,   539,
     539,   539,   540,   540,   540,   540,   540,   540,   540,   540,
     540,   540,   540,   540,   541,   541,   541,   541,   541,   541,
     541,   541,   541,   542,   543,   543,   543,   543,   543,   543,
     543,   543,   543,   543,   543,   543,   543,   543,   543,   543,
     543,   543,   543,   543,   544,   544,   544,   544,   544,   544,
     544,   544,   544,   544,   544,   545,   545,   545,   545,   545,
     545,   545,   545,   545,   546,   546,   546,   546,   546,   547,
     547,   547,   547,   547,   547,   547,   547,   547,   548,   548,
     548,   548,   548,   548,   548,   548,   548,   548,   548,   549,
     549,   549,   549,   549,   549,   549,   549,   549,   550,   550,
     550,   550,   550,   550,   550,   550,   550,   551,   551,   551,
     551,   551,   551,   551,   551,   551,   551,   551,   552,   552,
     552,   552,   552,   552,   552,   552,   552,   552,   552,   553,
     553,   553,   553,   553,   553,   553,   553,   553,   554,   554,
     554,   554,   554,   554,   555,   555,   556,   556,   557,   557,
     557,   558,   558,   558,   558,   559,   559,   559,   560,   561,
     561,   561,   561,   561,   561,   561,   562,   563,   563,   563,
     563,   563,   563,   564,   563,   563,   563,   563,   563,   563,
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
     563,   563,   565,   565,   565,   565,   565,   565,   565,   565,
     565,   565,   565,   565,   565,   565,   565,   565,   565,   565,
     565,   565,   565,   566,   566,   566,   566,   566,   566,   567,
     567,   567,   567,   567,   567,   567,   567,   567,   567,   567,
     567,   567,   567,   567,   567,   567,   567,   567,   567,   567,
     567,   567,   567,   567,   567,   567,   567,   567,   567,   568,
     568,   569,   569,   569,   569,   570,   570,   570,   571,   571,
     571,   572,   572,   572,   572,   572,   572,   572,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   573,   573,   573,
     573,   573,   573,   573,   573,   573,   573,   574,   574,   574,
     574,   575,   575,   576,   576,   577,   577,   578,   579,   579,
     579,   579,   579,   579,   580,   580,   581,   581,   581,   581,
     581,   581,   582,   582,   582,   582,   582,   582,   582,   583,
     583,   584,   584,   584,   584,   584,   584,   584,   584,   585,
     585,   585,   585,   585,   585,   585,   585,   585,   585,   585,
     585,   586,   586,   587,   588,   587,   589,   589,   589,   590,
     590,   590,   590,   590,   590,   591,   591,   592,   592,   593,
     594,   595,   594,   596,   596,   597,   598,   599,   599,   599,
     599,   599,   599,   599,   599,   599,   599,   599,   599,   599,
     599,   599,   599,   599,   599,   599,   599,   599,   599,   599,
     599,   599,   599,   600,   600,   600,   600,   600,   600,   600,
     600,   601,   601,   601,   601,   602,   602,   602,   602,   602,
     602,   602,   602,   603,   603,   603,   604,   604,   604,   605,
     605,   605,   605,   606,   606,   606,   606,   607,   607,   608,
     608,   608,   608,   609,   609,   610,   610,   610,   610,   611,
     611,   611,   611,   612,   612,   612,   613,   613,   613,   614,
     614,   615,   615,   615,   616,   617,   617,   617,   617,   617,
     618,   618,   618,   618,   618,   618,   619,   619,   619,   619,
     619,   620,   620,   620,   621,   621,   621,   621,   621,   621,
     622,   622,   622,   623,   623,   623,   623,   623,   623,   624,
     624,   624,   624,   624,   624,   624,   624,   624,   624,   624,
     624,   624,   625,   625,   625,   626,   626,   626,   627,   627,
     627,   628,   628,   628,   629,   629,   629,   629,   630,   630,
     630,   631,   631,   631,   632,   632,   632,   633,   633,   633,
     634,   634,   634,   635,   635,   635,   636,   636,   636,   637,
     637,   637,   638,   638,   638,   639,   639,   639,   640,   640,
     640,   641,   641,   641,   642,   643,   643,   643,   644,   644,
     644,   644,   645,   645,   645,   645,   645,   645,   645,   646,
     646,   646,   647,   647,   648,   648,   648,   648,   648,   649,
     649,   649,   650,   650,   650,   651,   651,   651,   651,   652,
     653,   653,   653,   653,   653,   654,   654,   654,   654,   654,
     654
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
       1,     0,     2,     2,     0,     1,     2,     1,     6,     5,
       1,     1,     1,     2,     2,     2,     1,     1,     1,     1,
       2,     1,     1,     1,     2,     1,     1,     1,     2,     2,
       2,     0,     1,     0,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     2,     1,     1,     2,     3,     1,
       2,     2,     4,     5,     1,    10,     1,     2,     3,     3,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     3,
       2,     2,     4,     4,     4,     3,     3,     5,     4,     4,
       4,     3,     3,     3,     3,     3,     3,     2,     2,     4,
       3,     3,     3,     3,     4,     4,     4,     4,     5,     4,
       6,     7,     4,     4,     5,     2,     3,     3,     3,     3,
       3,     3,     3,     2,     3,     3,     3,     3,     4,     3,
       5,     6,     3,     3,     4,     3,     3,     3,     3,     3,
       5,     3,     3,     4,     3,     2,     2,     1,     3,     4,
       4,     4,     4,     4,     6,     4,     4,     5,     4,     4,
       4,     4,     5,     4,     6,     7,     4,     4,     5,     5,
       5,     5,     5,     5,     7,     5,     5,     6,     4,     4,
       4,     4,     4,     6,     4,     4,     5,     5,     5,     5,
       5,     6,     5,     7,     8,     5,     5,     6,     3,     3,
       3,     3,     4,     3,     5,     6,     3,     3,     4,     3,
       3,     3,     3,     3,     5,     3,     3,     4,     4,     4,
       3,     5,     4,     4,     4,     6,     4,     6,     2,     3,
       4,     2,     4,     5,     6,     6,     6,     1,     1,     1,
       2,     2,     2,     3,     3,     2,    12,     2,     2,     1,
       3,     4,     2,     0,     3,     1,     2,     2,     2,     2,
       2,     4,     4,     4,     4,     3,     3,     4,     5,     8,
       6,     9,     6,     7,    10,    11,    12,     9,     5,     6,
       3,     5,     5,     5,     6,     5,     4,     4,     4,     9,
      10,    11,     9,     6,     6,     6,     6,     6,     6,     6,
       6,     6,     7,     7,     2,     4,     4,     4,     4,     5,
       4,     4,     5,     5,     3,     4,     4,     4,     7,     9,
       6,    10,    11,    12,     9,     3,     2,     3,     5,     5,
       7,     4,     3,     3,     6,     7,     8,     7,     7,     4,
       4,     4,     9,     4,     3,     4,     7,     7,     2,     3,
       3,     3,     4,     2,     2,     4,     4,    10,     3,     4,
       1,     3,     2,     2,     2,     2,     3,     5,     4,     5,
       2,     2,     2,     2,     3,     2,     2,     2,     3,     2,
       3,     4,     3,     3,     6,     4,     2,     3,     2,     2,
       4,     3,     3,     2,     3,     1,     2,     1,     2,     2,
       2,     3,     1,     1,     1,     1,     2,     1,     2,     2,
       1,     2,     2,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     0,     1,     2,     2,     2,     3,     5,
       7,     7,     6,     5,     5,     6,     6,     6,     5,     6,
       6,     6,     6,     6,     6,     6,     6,     7,    11,     7,
       7,     7,     9,     9,    10,    12,    12,     3,     2,     0,
       1,     3,     4,     4,     4,     0,     1,     1,     4,     4,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     1,
       1,     1,     3,     3,     8,     6,    10,     7,     7,     5,
       6,     6,     3,     2,     2,     3,     4,     5,     5,     5,
       3,     4,     5,     5,     5,     5,     2,     3,     3,     3,
       5,     3,     3,     3,     3,     3,     4,     5,     5,     5,
       5,     3,     4,     5,     5,     2,     2,     3,     3,     5,
       6,     6,     3,     3,     3,     6,     6,     5,     5,     2,
       3,     3,     5,     6,     3,     2,     2,     3,     2,     3,
       2,     3,     3,     5,     6,     2,     2,     2,     2,     1,
       4,     4,     1,     2,     2,     2,     2,     2,     2,     2,
       3,     2,     3,     2,     3,     1,     1,     1,     1,     1,
       1,     0,     2,     0,     2,     0,     1,     0,     0,     1,
       1,     1,     1,     1,     7,     8,     2,     6,     2,     6,
       2,     3,     2,     1,     1,     3,     3,     1,     4,     2,
       1,     3,     3,     4,     3,     3,     3,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     0,     0,     2,     6,     7,     2,     1,
       3,     1,     3,     1,     1,     1,     2,     2,     1,     3,
       0,     0,     2,     2,     1,     3,     5,     0,     1,     1,
       2,     2,     3,     2,     3,     2,     3,     2,     3,     1,
       2,     1,     2,     1,     2,     1,     2,     1,     2,     1,
       2,     1,     2,     1,     2,     2,     3,     2,     2,     2,
       2,     1,     1,     1,     1,     4,     2,     3,     3,     2,
       3,     2,     2,     2,     3,     3,     3,     2,     3,     1,
       3,     3,     1,     2,     2,     2,     2,     9,     6,     1,
       1,     1,     1,     2,     2,     3,     3,     1,     2,     3,
       3,     1,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     2,     4,     2,     2,     2,     2,     2,     4,
       2,     2,     2,     2,     2,     4,     1,     2,     2,     2,
       3,     1,     1,     1,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     3,     3,     3,     3,     3,     3,     1,
       2,     2,     2,     3,     2,     3,     3,     3,     3,     3,
       3,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     3,     3,     3,     2,     2,
       2,     3,     3,     3,     2,     2,     2,     2,     2,     2,
       3,     3,     3,     2,     2,     2,     2,     2,     2,     3,
       3,     3,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     3,     3,     3,     4,     6,     2,     1,     1,     1,
       1,     1,     0,     5,     1,     6,     3,     2,     4,     1,
       2,     2,     2,     3,     3,     2,     2,     2,     2,     2,
       2,     3,     2,     2,     3,     1,     3,     4,     2,     1,
       2,     5,     6,     6,     2,     1,     2,     2,     5,     6,
       6
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,     0,     7,     8,     0,     0,     0,     0,
       0,   374,     0,     0,     0,     0,     0,     0,   403,     0,
       0,    23,     0,     0,     0,     0,     0,  1267,     0,     0,
       0,     0,  1198,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1198,    45,     0,     0,     0,     0,    51,     0,
       0,     0,    55,  1462,    57,     0,     0,     0,     0,     0,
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
       0,     0,     0,     0,     0,     0,     0,     0,  1198,     0,
     429,     0,     0,   435,     0,     0,     0,   439,     0,   441,
       0,   443,     0,     0,   621,   447,    20,     0,   627,    21,
     632,     0,     0,   651,   636,   637,   638,   639,   653,   641,
     642,   646,   643,     0,   645,   647,     0,     0,    22,     0,
      24,     0,     0,     0,    26,     0,     0,     0,    27,     0,
     669,     0,     0,     0,   674,     0,    28,     0,  1269,   142,
    1291,     0,  1268,  1283,  1287,  1281,     0,  1279,  1289,     0,
    1285,     0,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,   848,    31,     0,     0,     0,     0,
       0,     0,   849,    32,     0,    33,  1202,  1203,  1199,  1200,
    1201,     0,   142,  1293,     0,   136,     0,     0,     0,    35,
       0,    37,     0,  1304,  1303,  1302,  1301,    39,     0,     0,
       0,     0,     0,   173,     0,    40,     0,  1322,     0,  1319,
      41,     0,     0,     0,     0,    44,     0,    43,    42,     0,
    1349,  1350,    47,     0,     0,     0,    48,     0,     0,  1366,
      49,     0,     0,     0,     0,     0,     0,    50,  1458,  1457,
    1461,  1460,  1459,    52,     0,    53,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    54,     0,     0,  1464,
      56,     0,     0,    58,     0,     0,     0,     0,   173,    59,
    1489,    60,     0,     0,    61,     1,     4,     5,   268,     0,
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
       0,     0,   624,     0,   446,   173,   626,   633,     0,   634,
     652,   635,   654,   655,   656,   640,   657,   659,   658,   660,
     644,   648,   665,     0,     0,     0,   666,     0,   661,   649,
      25,  1360,  1361,  1362,  1363,  1364,     0,  1355,  1356,  1357,
    1358,     0,     0,     0,   671,   670,     0,     0,     0,     0,
      29,   142,  1292,     0,  1284,  1288,  1282,  1280,  1290,     0,
    1286,     0,   157,   150,   149,   147,   153,   154,   151,   155,
     148,   158,   144,   146,   156,   145,   152,   143,  1273,  1271,
    1270,  1275,  1277,   688,     0,     0,     0,     0,   681,     0,
       0,   682,     0,   683,     0,     0,     0,     0,     0,     0,
       0,   684,     0,   847,     0,   685,     0,   686,     0,     0,
       0,   687,   194,     0,     0,   690,     0,     0,   691,     0,
     852,   851,   850,     0,   855,     0,     0,     0,     0,  1033,
       0,     0,     0,   859,   863,   865,     0,  1075,     0,     0,
       0,     0,   970,     0,     0,     0,  1005,     0,     0,     0,
       0,     0,     0,     0,  1007,     0,     0,     0,    34,  1299,
    1294,  1300,   139,   140,   138,   141,   137,  1295,     0,  1297,
    1298,  1354,    38,     0,     0,     0,     0,  1311,  1312,     0,
     173,     0,  1309,  1306,     0,     0,     0,   173,  1329,  1332,
    1330,  1331,  1323,  1324,  1325,  1326,     0,     0,     0,    46,
    1351,  1352,     0,  1371,  1373,  1372,  1368,  1369,  1367,     0,
       0,     0,     0,     0,     0,  1374,     0,  1378,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1375,  1389,     0,     0,     0,  1377,  1379,     0,     0,     0,
    1376,  1456,  1347,  1348,  1346,   241,     0,   252,   237,     0,
     254,   238,     0,   256,   239,  1344,  1345,  1343,   240,   243,
       0,     0,     0,   246,   242,   244,   245,     0,     0,   236,
       0,  1467,     0,     0,     0,  1472,  1485,     0,     0,  1475,
       0,     0,  1478,     0,     0,  1477,  1476,   181,  1495,     0,
    1494,  1490,   269,   265,     0,   274,     0,   271,     0,   288,
     291,   168,   171,   172,   170,   169,   306,   307,   308,   296,
     295,   311,   313,   312,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   341,     0,     0,
     333,   352,     0,     0,     0,   173,     0,     0,     0,   371,
     378,   100,    97,    98,    99,   173,   380,   379,     0,     0,
       0,     0,     0,     0,     0,   393,     0,   389,   387,   386,
     401,   455,     0,     0,   458,   464,   474,   475,   470,   471,
     476,   478,   477,   472,   360,   361,   467,   466,   482,   481,
       0,   486,   491,     0,   507,   508,   492,   510,   499,   497,
     502,   490,     0,     0,   173,   173,   181,   181,   181,   173,
       0,     0,   173,   555,   537,   548,     0,   539,    84,   550,
       0,     0,   541,   543,   173,   560,     0,     0,   546,     0,
       0,   423,     0,   531,    88,    87,   525,     0,   581,   570,
     569,   571,   572,     0,     0,     0,     0,  1089,  1186,  1091,
    1090,     0,  1191,     0,  1169,     0,  1172,     0,     0,  1193,
    1195,     0,  1185,   430,     0,   595,   597,   614,   600,   616,
     601,   618,   602,   608,   611,   609,   605,   620,   599,     0,
       0,   445,   625,   622,   623,   181,   650,   662,   663,   664,
     667,     0,     0,     0,   680,   668,     0,     0,     0,  1274,
    1272,  1276,  1278,   689,     0,     0,     0,   194,   194,   188,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   191,   191,   188,     0,     0,   188,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   733,   757,
       0,     0,     0,   725,     0,     0,     0,     0,   194,   188,
       0,     0,   838,     0,     0,     0,   195,   196,   841,     0,
       0,     0,     0,   853,   854,   173,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     914,     0,     0,     0,     0,     0,   936,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   958,     0,     0,   963,
     964,     0,     0,     0,   985,   987,   986,     0,   989,     0,
       0,   996,   998,   999,     0,  1034,     0,     0,     0,     0,
     857,   858,  1083,  1081,  1086,  1085,  1084,  1082,  1087,     0,
     862,     0,     0,  1077,  1076,   866,     0,  1080,     0,   867,
     868,   869,   870,     0,     0,     0,     0,     0,   972,     0,
       0,   973,  1214,     0,  1217,  1213,     0,     0,     0,   974,
    1006,   975,  1232,  1237,  1234,  1240,  1233,  1231,  1238,  1235,
    1229,  1236,  1230,  1239,     0,     0,   980,     0,     0,     0,
       0,   981,  1249,  1253,  1254,     0,  1251,   982,     0,  1255,
     983,  1003,     0,     0,     0,  1008,  1009,  1010,  1296,  1310,
       0,     0,  1317,  1313,     0,     0,     0,  1308,  1307,  1321,
    1320,     0,     0,  1337,     0,     0,  1333,     0,  1341,     0,
       0,  1334,     0,  1370,   230,   230,     0,     0,     0,   230,
       0,  1403,     0,  1402,     0,     0,     0,     0,  1390,     0,
       0,     0,     0,  1394,     0,     0,     0,  1401,     0,     0,
       0,     0,     0,  1392,  1404,     0,     0,     0,  1391,   230,
     230,   230,  1381,  1380,  1382,     0,   253,   255,   257,   247,
       0,   250,   249,   248,     0,   258,     0,     0,    63,     0,
    1466,     0,  1473,   173,  1488,     0,  1479,  1480,     0,  1482,
    1483,     0,   182,   183,  1474,  1496,  1497,     0,   261,     0,
     275,     0,     0,     0,     0,   310,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   331,   330,     0,   340,
     342,     0,     0,     0,     0,     0,     0,   367,     0,   173,
       0,     0,     0,     0,     0,   173,     0,   392,     0,   391,
     462,   461,     0,     0,     0,   504,   173,     0,   181,   515,
     513,   517,   521,     0,     0,     0,   181,     0,   556,   540,
       0,   551,   553,   184,     0,     0,   422,     0,     0,    63,
       0,   530,    86,    85,     0,     0,  1104,     0,     0,     0,
       0,     0,     0,  1116,     0,     0,     0,  1166,     0,     0,
       0,  1135,  1136,     0,     0,     0,     0,     0,  1149,     0,
    1155,  1156,  1158,  1160,     0,  1165,  1177,  1178,  1179,     0,
    1181,     0,  1187,  1189,  1190,  1188,  1088,     0,  1168,     0,
    1167,  1103,     0,     0,  1173,     0,  1175,     0,  1174,  1196,
    1176,  1183,     0,     0,   612,   610,   444,     0,     0,  1365,
    1359,   678,   679,     0,   676,   672,     0,   194,   194,   194,
     695,   696,   190,   189,     0,   194,   194,   194,     0,   703,
     702,   701,   194,     0,   713,   191,   194,   194,   194,   192,
     193,   194,   194,     0,   194,   194,     0,   191,     0,   726,
       0,   732,     0,   731,   730,   729,     0,     0,     0,   756,
       0,   755,     0,   728,   727,     0,     0,     0,     0,   191,
     191,   188,     0,     0,   188,     0,     0,     0,   194,   194,
     830,     0,   194,   194,     0,   839,   194,     0,     0,   194,
       0,     0,   220,   221,   222,   223,   224,   225,     0,    92,
      93,    91,   876,     0,     0,     0,     0,     0,  1027,  1025,
    1020,     0,  1030,  1014,  1031,  1017,  1029,  1023,  1012,  1026,
    1015,  1013,  1032,  1028,     0,     0,   890,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   924,     0,     0,     0,     0,   935,
     937,     0,     0,     0,   943,   942,     0,     0,     0,   209,
       0,     0,     0,   173,     0,   954,     0,     0,     0,     0,
     959,   960,   961,     0,     0,     0,     0,   968,   984,   988,
     990,   993,   992,     0,     0,     0,   997,   875,  1035,  1037,
       0,  1036,   860,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1069,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   864,
    1011,     0,     0,     0,     0,   971,     0,   173,  1210,  1208,
    1206,     0,     0,   173,  1212,   976,     0,     0,     0,     0,
    1248,     0,     0,  1256,  1001,  1002,     0,  1004,  1316,  1318,
    1315,  1314,  1305,     0,     0,     0,  1338,     0,     0,  1342,
    1353,   232,   233,   234,   235,   231,  1384,  1383,     0,     0,
       0,  1388,     0,     0,     0,  1387,     0,     0,     0,  1386,
    1385,   230,     0,     0,     0,  1393,     0,     0,     0,  1400,
       0,     0,     0,  1399,     0,     0,     0,  1398,     0,     0,
       0,  1397,     0,     0,     0,     0,     0,  1414,     0,  1449,
    1448,  1450,     0,     0,     0,  1396,     0,     0,     0,  1395,
    1409,  1408,  1410,  1406,  1405,  1407,  1452,  1451,  1453,     0,
     251,     0,     0,  1468,  1470,  1471,     0,  1486,   173,  1481,
    1484,     0,     0,   173,     0,     0,     0,   272,     0,     0,
       0,     0,   314,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   363,   362,     0,     0,   354,
     365,   173,   368,   372,     0,   383,   385,   384,   382,   173,
     390,     0,     0,     0,   181,   173,     0,     0,     0,     0,
     535,   549,   558,     0,   552,   186,   187,   185,   545,     0,
     561,     0,     0,   528,   533,    84,     0,     0,     0,     0,
       0,     0,   173,  1105,     0,     0,     0,  1110,     0,   173,
       0,  1117,  1118,  1119,     0,  1121,  1123,  1122,  1124,  1125,
       0,     0,     0,  1131,     0,  1137,  1138,     0,     0,     0,
    1144,  1142,  1143,     0,     0,     0,     0,  1150,  1151,     0,
       0,  1154,  1157,  1159,  1161,  1162,     0,     0,  1180,  1182,
       0,  1102,  1092,  1192,  1093,     0,     0,  1194,  1184,     0,
       0,   630,   631,     0,   673,   677,     0,   692,   693,   694,
     194,   698,   699,   700,     0,     0,     0,   707,   708,   188,
       0,     0,     0,   834,     0,   194,   714,   715,   716,   717,
     719,   191,   722,   723,     0,   194,     0,     0,     0,   191,
     191,   188,     0,     0,     0,     0,     0,     0,     0,   191,
     191,   188,     0,     0,   188,     0,     0,     0,     0,   191,
     191,   188,     0,     0,     0,     0,   754,     0,   758,     0,
       0,     0,     0,     0,   191,   191,   188,     0,     0,   188,
       0,     0,     0,     0,     0,   191,   191,   188,     0,     0,
     188,     0,   191,   734,   735,   736,   737,   739,     0,   742,
     743,     0,   191,     0,     0,   828,   829,   194,   832,   833,
     840,   842,     0,   194,   836,     0,     0,   873,   173,   877,
       0,     0,     0,     0,     0,     0,     0,  1019,  1016,  1022,
    1021,  1018,  1024,     0,     0,     0,   197,   199,   208,   204,
     201,   202,   198,   200,   205,   203,   207,   206,     0,     0,
       0,   173,   897,   896,   898,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   969,   915,
     916,   917,     0,   921,   918,   920,     0,     0,   926,   925,
     927,     0,     0,     0,     0,     0,     0,     0,   173,   173,
     941,   951,   215,   211,   216,   210,   213,   212,   217,   214,
     949,   950,   173,     0,     0,   953,   955,   173,   173,     0,
     962,   965,   966,   173,   173,   991,   995,   874,  1038,   861,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1070,  1197,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1068,
       0,     0,     0,     0,     0,   871,   872,   173,   181,  1211,
       0,     0,  1215,  1216,     0,     0,   978,     0,   173,     0,
    1250,  1252,  1000,     0,  1335,  1336,  1339,  1340,   230,   230,
     230,   230,   230,   230,   230,   230,   230,  1454,  1412,  1411,
    1413,  1446,  1445,  1447,  1443,  1442,  1444,  1437,  1436,  1438,
    1434,  1433,  1435,  1416,  1415,  1419,  1418,  1420,  1417,  1428,
    1427,  1429,  1425,  1424,  1426,     0,     0,  1463,     0,  1487,
       0,   173,     0,  1491,     0,     0,   276,     0,   273,     0,
       0,     0,     0,     0,   322,     0,     0,     0,     0,     0,
       0,   329,     0,     0,     0,   173,     0,   369,     0,     0,
     375,   167,   160,     0,   483,     0,   511,   181,   184,     0,
       0,   524,     0,   562,   563,     0,   527,     0,     0,     0,
       0,     0,     0,   173,  1106,   184,   184,   184,   173,  1111,
     184,   181,   184,   184,   173,  1126,   184,   184,   184,   173,
    1132,   184,   184,   173,     0,   173,   184,   173,   184,   184,
     173,   184,   173,     0,  1170,  1171,     0,     0,   629,     0,
     697,   704,   705,   706,     0,   710,   711,   712,   194,   718,
     194,   191,   724,   745,   746,   747,   748,   749,     0,   751,
     752,   191,   191,   808,   809,   810,   811,   813,     0,   816,
     817,     0,   191,   819,   820,   821,   822,   823,     0,   825,
     826,   191,     0,     0,     0,   191,   191,   188,     0,     0,
       0,     0,     0,     0,   191,   191,   188,     0,     0,     0,
       0,     0,     0,   191,   191,   188,     0,     0,     0,   191,
     194,   194,   194,   194,   194,     0,   194,   194,     0,   191,
     191,   194,   194,   194,   194,   194,     0,   194,   194,     0,
     191,   738,   191,     0,   744,     0,     0,   831,   194,   843,
     194,     0,   878,   184,     0,     0,   184,     0,     0,     0,
     888,   184,   891,   892,   893,   184,   895,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     919,   922,   923,     0,   184,     0,     0,     0,   938,   939,
       0,     0,   181,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1241,  1067,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   173,     0,     0,
      89,     0,     0,  1078,  1079,   181,     0,     0,     0,  1218,
     977,   979,   181,   173,  1328,  1440,  1439,  1441,  1431,  1430,
    1432,  1422,  1421,  1423,  1455,     0,  1465,  1498,     0,     0,
    1493,  1492,   277,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   318,     0,     0,     0,     0,   355,   366,   373,
     184,   484,   489,   512,   514,     0,   522,   557,   173,     0,
       0,     0,     0,     0,     0,   173,  1099,  1107,  1109,  1108,
    1112,  1113,  1114,  1115,  1120,  1127,  1128,  1129,  1130,  1133,
    1134,  1139,   181,   184,   181,  1147,   181,  1148,  1152,   181,
    1163,   181,   173,     0,   173,     0,   628,     0,   709,   835,
     720,   194,   191,   753,   812,   191,     0,   818,   191,   827,
     194,   194,   194,   194,   194,     0,   194,   194,   191,   194,
     194,   194,   194,   194,     0,   194,   194,   191,   194,   194,
     194,   194,   194,     0,   194,   194,   191,   194,   768,   769,
     770,   771,   773,   191,   776,   777,     0,   194,   194,   797,
     798,   799,   800,   802,   191,   805,   806,     0,   194,   740,
     191,   845,   846,   844,   837,   173,   880,     0,   184,   882,
       0,   173,     0,   889,   894,   173,     0,   903,   904,   905,
     906,   910,   911,   907,   908,   909,     0,     0,   184,   930,
       0,   173,     0,     0,   944,     0,   184,     0,     0,   184,
     184,     0,   994,     0,   218,   218,     0,     0,   218,     0,
     218,  1197,     0,     0,     0,     0,     0,     0,     0,     0,
    1242,  1220,     0,  1227,  1228,     0,   218,   218,     0,     0,
       0,     0,     0,  1197,     0,     0,     0,  1197,     0,  1071,
       0,     0,     0,  1197,    90,     0,   218,     0,  1244,   173,
     173,     0,   181,     0,   259,  1500,  1499,     0,     0,   281,
       0,     0,     0,     0,     0,   326,     0,     0,     0,     0,
       0,   376,   523,     0,   395,     0,  1095,     0,   226,     0,
    1100,  1140,  1141,  1145,  1146,  1153,  1164,  1101,   437,     0,
     395,     0,   721,   750,   814,   191,   824,   759,   760,   761,
     762,   763,   191,   765,   766,   194,   788,   789,   790,   791,
     792,   191,   794,   795,   194,   779,   780,   781,   782,   783,
     191,   785,   786,   194,   772,   194,   191,   778,   801,   194,
     191,   807,   741,     0,   184,   883,     0,     0,     0,     0,
       0,   912,   913,   928,     0,     0,     0,   940,   945,     0,
     947,     0,   956,   957,   948,   184,     0,   219,  1197,  1197,
      89,     0,  1197,     0,  1197,  1039,   173,     0,     0,     0,
       0,     0,     0,     0,  1219,     0,     0,  1197,  1197,    89,
       0,     0,     0,  1197,  1197,  1043,  1197,     0,     0,  1044,
    1197,  1074,  1072,  1073,  1048,  1197,  1197,  1244,  1260,     0,
    1209,  1207,  1246,     0,     0,     0,     0,   283,   316,   317,
       0,     0,     0,   315,   343,   344,     0,   395,   396,   398,
     397,   448,     0,     0,   227,   229,   228,  1097,  1098,   395,
     450,     0,   815,   194,   767,   194,   796,   194,   787,   774,
     194,   803,   194,     0,   879,   184,   184,     0,   184,     0,
     184,   184,     0,   946,   184,     0,  1197,  1054,  1050,  1197,
       0,  1055,     0,  1049,  1197,     0,  1222,     0,  1225,  1265,
    1226,  1224,  1221,     0,  1052,  1051,  1197,     0,     0,  1197,
    1056,  1046,  1042,  1197,   173,  1045,  1047,  1053,  1260,  1204,
       0,     0,  1245,  1258,  1247,  1327,     0,     0,   324,   325,
     323,   356,   359,   357,     0,     0,   449,  1094,   173,   451,
     675,   764,   793,   784,   775,   804,   184,   881,   887,     0,
     902,   899,   929,   934,     0,   952,     0,  1061,  1041,    89,
       0,  1059,     0,  1223,     0,  1040,    89,     0,  1057,  1060,
       0,  1205,  1262,  1264,     0,  1257,     0,     0,     0,     0,
       0,     0,   226,     0,   884,   173,   900,   931,   967,  1197,
       0,  1266,     0,  1197,     0,   184,  1263,  1259,   282,     0,
       0,     0,     0,     0,  1096,   856,   173,   885,   901,   173,
     932,  1063,     0,  1197,  1062,     0,     0,   284,   348,     0,
     347,     0,   886,   933,    89,  1064,    89,  1197,   346,   345,
    1197,  1197,  1058,  1066,  1065
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    59,  1701,   184,   166,  1106,  2913,  2914,   500,   501,
     502,   503,   167,   168,   169,   847,   758,   102,   986,   523,
    1464,  2008,  1624,  1641,  1228,  2228,  2280,  3028,  1698,  3097,
    1876,   396,   944,  1442,   928,   931,   934,   949,    69,   420,
     426,   430,   433,    75,   437,    82,   453,   449,   443,   460,
      92,   470,   103,  1488,   112,   478,   481,   484,   486,   559,
    1056,  1977,   488,   491,   494,   119,   510,   170,   172,  3091,
     188,   191,   236,  1101,  1151,   547,  1044,   550,   560,  1048,
    1053,   562,   564,  1059,   568,  1061,   582,  1066,  1068,   585,
     589,   593,   595,   598,   602,   638,   634,  1541,   616,  1087,
    1092,  1084,  1529,  1098,   619,   646,   655,  1109,   660,   665,
     657,   630,   626,   670,   679,  1146,  1605,  1138,  1140,  1142,
    1148,   684,  1153,   239,   686,  2083,   258,   689,   691,   695,
     700,   709,   276,  1615,   724,   303,   768,  1629,   773,   781,
    1213,  1649,  1208,  2146,  1661,  1659,  2148,  1209,  1651,  1653,
     787,   771,   798,   791,   795,   785,   305,   313,   315,   838,
    1301,  1724,  1290,  1829,  2311,  2329,  1305,  1309,  1299,  1133,
    1586,  1590,  1598,  1600,  2650,   321,  1318,  1321,  1329,  2890,
    2891,  2892,  2651,  3068,  3069,  1351,  1357,  1360,  3162,  3163,
    3159,  3160,  3212,  2893,  2894,   292,   329,   337,   345,   862,
     857,   350,   355,   357,   872,   879,  1386,  1391,   938,   925,
     362,   366,   331,   268,   264,   370,   886,   377,   920,   895,
     910,   911,  1428,  1423,  1895,  1413,  1917,  1889,  1929,  1925,
    1885,  1911,  1907,  1881,  1903,  1899,  1417,   915,   897,   383,
     384,   400,  1450,   403,   409,   962,   965,   959,   411,   414,
     970
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -2993
static const yytype_int16 yypact[] =
{
    5475,    60,   179,    95, -2993, -2993,  1279,  -208,  1050,  1037,
     596,   609,  2887,   113,   172,   135,  1129,   -12,  5615,  1016,
     648, -2993,   199,    98,   234,  1092,   146,   907,   100,   -44,
      75,   225,   139,  1038,   -50,   502,   891,  3352,    42,  1114,
     589,   483,   139, -2993,   140,   235,    97,   423, -2993,   513,
     603,  1673, -2993,   328, -2993,    33,  3671,   364,    46,   669,
     155,  1399,   362,   736,   710,   105,   778,    22,  1150, -2993,
   -2993, -2993,   452,  1177,   834, -2993,   318,   131,   172,   -10,
     659,   914, -2993,   902,   834, -2993, -2993,   834,   834,    41,
     789,   834, -2993, -2993,   834, -2993, -2993,   834, -2993, -2993,
   -2993, -2993, -2993, -2993,   922,    49,   908,   890,   970,  1004,
     712,   598, -2993,   834,  1562,   834,   834,   548,   834, -2993,
   -2993, -2993,   791, -2993, -2993, -2993, -2993,  5034, -2993, -2993,
   -2993, -2993, -2993, -2993,   834, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993,  1479, -2993,   834,
   -2993,  1031, -2993, -2993,   172,   172,   172,   172,   172,   172,
     172,   172,   172,   172, -2993, -2993, -2993, -2993, -2993,   909,
    1015, -2993,   988,  1576,   399,   258,   735,   905,  1215,  4146,
     655,  3634,  5001,  1095,  5034,  3772, -2993,  1185,   -58,  1084,
    1158,  1070,   237,   278,   788,   720,  1179,  1085,   139,  1294,
   -2993,   878,  1135, -2993,   948,   911,   354, -2993,   119, -2993,
     722, -2993,    -4,  1137,   783, -2993, -2993,  5132, -2993, -2993,
   -2993,  1176,  1193,  1251, -2993, -2993, -2993, -2993,   590, -2993,
   -2993, -2993, -2993,  1032, -2993, -2993,  5132,  4594, -2993,  1282,
   -2993,    56,  5132,  1291, -2993,   323,  5132,  1293, -2993,   262,
   -2993,  1311,  1315,   132, -2993,   834, -2993,  1318,  1679,  2261,
   -2993,  1323, -2993, -2993, -2993, -2993,  1332, -2993, -2993,   834,
   -2993,   172, -2993,  1343,   538,   274,  1351,   694,    76,  1365,
      58,    59,   351, -2993, -2993, -2993,  1359,  1369,   172,   172,
     834,   834, -2993, -2993,  1375, -2993, -2993, -2993, -2993, -2993,
   -2993,  3287,  2261, -2993,  1377,    17,   834,  5132,   834, -2993,
    5132, -2993,  1383, -2993, -2993, -2993, -2993, -2993,   834,   120,
     172,  3387,   834,  1479,   834, -2993,  1389, -2993,  5616, -2993,
   -2993,  1243,  1392,  1394,   834, -2993,  1403, -2993, -2993,   -93,
   -2993, -2993, -2993,  1404,  5132,  1407, -2993,   153,   834,  1308,
   -2993,   702,  1288,  1901,   549,  1424,   591, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993,  1435, -2993,   759,   217,   309,   443,
      80,   834,    86,  1441,   834,   196, -2993,   834,     2,  1443,
   -2993,   834,   834, -2993,    23,    31,    40,  1448,  1479, -2993,
   -2993, -2993,  1358,   834, -2993, -2993, -2993, -2993, -2993,   834,
   -2993,  1457,  1471, -2993,   834,  1456, -2993, -2993, -2993, -2993,
   -2993, -2993,   834, -2993,   172, -2993,   834, -2993, -2993,   610,
     610, -2993,  1475, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993,  1257,   834,   834,  1482,  1488,  1493,
   -2993, -2993,   834,   834,   834,   834,   834,   834,  1502,   834,
   -2993,  1504,   834,   834, -2993,  1529,  1531,  1536, -2993,  1539,
   -2993, -2993,  1541,  1545, -2993,   701, -2993,  1553, -2993,  5132,
    1400, -2993,   628, -2993, -2993,   834, -2993, -2993, -2993,   834,
    1559,  1543,  1543,  5132,   834,   834,   834,   834,   834,   834,
   -2993,   834,  5034,  1562,   834,   834, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993,  1562,   834, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993,  1578, -2993, -2993,  1276,
     429, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,  1197,
   -2993,   363, -2993, -2993, -2993,  1402, -2993,   898,    -6,    -6,
   -2993, -2993, -2993,  1593, -2993, -2993,  1595, -2993, -2993,   115,
    -118, -2993,  1405, -2993, -2993, -2993, -2993,  1418, -2993,  1611,
   -2993,  1479, -2993,   834,   834, -2993,  5132,  5132,  1479, -2993,
   -2993,  1479, -2993, -2993, -2993, -2993,  1479, -2993, -2993,  5132,
    1479,   834, -2993, -2993,  5132, -2993,  1619,   618,  1421,    19,
   -2993, -2993,  1423,  5132,    20, -2993, -2993, -2993, -2993, -2993,
   -2993,  1647,  1652, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993,  1661, -2993,  1445, -2993,   -82, -2993,   834, -2993, -2993,
    1664,  1664, -2993, -2993,  1664,  1664, -2993,  1156, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993,    -4, -2993, -2993, -2993, -2993, -2993, -2993,  1463,  1468,
   -2993, -2993,  1614,  1616,  1618, -2993, -2993,    35,  1433, -2993,
     834,  1689,  1438,  5616, -2993,  1479, -2993, -2993,  1703, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993,  5132,  5132,  5132, -2993,  5132, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993,  1706, -2993, -2993, -2993,
   -2993,  1711,  1712,   172, -2993, -2993,  1714,  1716,  1496,   834,
   -2993,  2261, -2993,  1718, -2993, -2993, -2993, -2993, -2993,   834,
   -2993,   172, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993,  1721,   503,  1634,  1635,  1655, -2993,  1747,
    5616, -2993,  1754, -2993,   765,  1665,    -8,    48,  4522,    77,
    1758, -2993,  1763, -2993,  1764, -2993,   268, -2993,  1766,  5616,
    1767, -2993,   965,  5616,  1769, -2993,  1772,  5616, -2993,  1774,
   -2993, -2993, -2993,   834, -2993,  5616,  4928,  1945,  1459,   696,
    1776,   576,  1676, -2993, -2993, -2993,  1781,    32,   719,  1782,
    1783,    91,   834,   488,  1058,   581,  5132,   172,  2573,   943,
     116,    57,   293,    34, -2993,  1773,  1778,  1786, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,   834, -2993,
   -2993, -2993, -2993,   834,   834,   834,   834, -2993, -2993,   834,
    1479,   834, -2993,   834,  1562,   834,  1788,  1479, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993,  1791,   445,   568, -2993,
   -2993, -2993,  1792, -2993, -2993, -2993, -2993,  1693, -2993,  1795,
    1797,  1710,  1717,  1730,  1805, -2993,  1806, -2993,  1811,  1738,
    1821,   494,   627,   622,   575,   709,   651,   758,  1828,   782,
   -2993, -2993,  1829,  1830,  1832, -2993, -2993,  1840,  1842,  1833,
   -2993,  1847, -2993, -2993, -2993, -2993,  1849, -2993, -2993,  1850,
   -2993, -2993,  1851, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
     834,   415,   834, -2993, -2993, -2993, -2993,   834,   834, -2993,
     834,   834,  1432,   834,   834, -2993,  5616,  1787,  1848, -2993,
    1518,  1854, -2993,  1524,  1855, -2993, -2993,   460,   834,   834,
   -2993,  1852, -2993, -2993,  1861,  1548,   834,  1856,   752, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993,  1864,  1866,   834,   834,   834,   834,
     834,  1869,   834,  1871,   834,  1274,  1872,  1870,   855,  1874,
   -2993, -2993,   172,  1875,  1878,  1479,  1879,  5132,  1883, -2993,
   -2993, -2993, -2993, -2993, -2993,  1479, -2993, -2993,   834,   834,
     834,  5132,   834,  1562,   834, -2993,   834, -2993, -2993, -2993,
   -2993, -2993,  1885,  1886, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,   655, -2993,
     834, -2993, -2993,  1884, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993,  5132,   834,  1479,  1479,   460,   460,   460,  1479,
    1562,   834,  1479, -2993, -2993, -2993,   834, -2993,   -82,  1696,
    1887,  1889, -2993, -2993,  1479, -2993,  1682,  1719, -2993,  1891,
    1893, -2993,  1895,  1577,  1860,  1863, -2993,   834, -2993, -2993,
   -2993, -2993, -2993,  5002,   505,  1582,  1145, -2993, -2993, -2993,
   -2993,   834,   672,  1511, -2993,  1608, -2993,  2573,  1609,   715,
    1579,   157, -2993, -2993,   834, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993,  1585, -2993, -2993, -2993, -2993,   834,
    1903, -2993, -2993, -2993, -2993,   460, -2993, -2993, -2993, -2993,
   -2993,  1908,  1909,  5063, -2993, -2993,  1910,  1911,   834, -2993,
   -2993, -2993, -2993, -2993,  1912,  1914,  1915,   938,   938,   -45,
    1918,  1919,  1920,  1921,  1921,  1921,  1923,  1924,  1604,  1620,
    1927,  1928,  1929,   521,   521,   -45,  1931,  1933,   -45,  1935,
    1936,  1937,  1939,  1937,  1939,  3733,  1940,  1942, -2993, -2993,
    1937,  1939,   868, -2993,  1946,  1950,  1954,  1957,   938,   -45,
    1967,  1968, -2993,  1969,  1971,  1973, -2993, -2993, -2993,  1974,
    1959,  1975,  1977, -2993, -2993,  1479,  1169,  1572,  1650,  1709,
    1713,  1868,   920,  1722,  1983,    24,     0,  1876,  1168,  1986,
    1649,  1948,  1723,  1725,  1877,  1996,  1760,   567,    38,   989,
    -122,  5132,  2573,  1960,   -52,  1724,  1768,  2000,    55, -2993,
   -2993,   574,  2004,  2006, -2993, -2993, -2993,  2007,  1771,    65,
    2573,  1777, -2993, -2993,  1961, -2993,   172,  2010,  2016,   834,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,    15,
   -2993,  2713,  2019, -2993, -2993, -2993,   834, -2993,   834, -2993,
   -2993, -2993, -2993,   834,   834,   834,   576,  5132, -2993,  2020,
    1583, -2993, -2993,   834, -2993, -2993,   834,  5132,   834, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993,   172,   834, -2993,   834,   576,  2022,
    2024, -2993, -2993, -2993, -2993,   834,   834, -2993,   172, -2993,
   -2993, -2993,   785,  2026,  2032, -2993, -2993, -2993, -2993, -2993,
     834,   834, -2993, -2993,  1562,   834,   834, -2993, -2993, -2993,
   -2993,  2034,   834, -2993,   834,  1902, -2993,   834, -2993,   834,
    1917, -2993,  2036, -2993,  1410,  1410,   808,   821,   822,  1410,
    2038, -2993,   848, -2993,   872,   940,   956,   966, -2993,  2039,
    2040,   995,  2037, -2993,  2042,  2043,  2045, -2993,  1026,  1035,
    2046,  2047,  2050, -2993, -2993,  2051,  2052,  2055, -2993,  1410,
    1410,  1410, -2993, -2993, -2993,   834, -2993, -2993, -2993, -2993,
     834, -2993, -2993, -2993,   834, -2993,   834,   834,  1121,  5132,
   -2993,   834, -2993,  1479, -2993,  5616, -2993, -2993,  2060, -2993,
   -2993,  2061, -2993, -2993, -2993, -2993,  2044,  3387, -2993,   834,
    2056,   834,   834,   834,  1454, -2993,  2064,   834,   834,  2066,
     834,   834,  2071,   834,  2075,   834, -2993, -2993,  1274, -2993,
   -2993,  2076,  2077,   138,  2079,   172,   172, -2993,  5132,  1479,
    2067,   834,  2081,  2082,  2084,  1479,  5132, -2993,   834, -2993,
   -2993, -2993,   834,   834,   834, -2993,  1479,  5132,   460, -2993,
   -2993, -2993, -2993,  1562,   834,  2086,   460,   834,   942, -2993,
    2087, -2993, -2993,   103,  4188,   834, -2993,   834,  2091,  2099,
     834, -2993, -2993, -2993,  2095,  1446,  5034,  1831,  1835,  1837,
      68,  5132,  1838, -2993,   473,    10,    74, -2993,  1843,  1844,
     210, -2993, -2993,   889,  1858,  1076,  1862,   404,  2573,   -73,
   -2993,  2098,  1818, -2993,  1139, -2993, -2993, -2993, -2993,  2573,
    1881,     6, -2993, -2993, -2993, -2993, -2993,   834, -2993,   834,
   -2993, -2993,   834,   834, -2993,   834, -2993,   834, -2993, -2993,
   -2993, -2993,  1882,   834, -2993, -2993, -2993,   834,    39, -2993,
   -2993, -2993, -2993,  2100,  2110, -2993,   834,   938,   938,   938,
   -2993, -2993, -2993, -2993,  2119,   938,   938,   938,   800, -2993,
   -2993, -2993,   938,  2123, -2993,   521,   938,   938,   938, -2993,
   -2993,   938,   938,  2120,   938,   938,  2125,   521,   826, -2993,
     895, -2993,  1216, -2993, -2993, -2993,  2127,  2128,  2131, -2993,
    1198, -2993,  1321, -2993, -2993,  1826,  2161,  2162,  2163,   521,
     521,   -45,  2166,  2167,   -45,  2168,  2170,  2171,   938,   938,
   -2993,  2172,   938,   938,  2173, -2993,   938,  2159,  2175,   938,
    2176,  2177, -2993, -2993, -2993, -2993, -2993, -2993,   172, -2993,
   -2993, -2993,  5034,  1552,   834,  1640,  1731,   946, -2993, -2993,
   -2993,   955, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993,  2178,   834, -2993,   172,   744,  2180,
     834,  5132,   172,   172,  2182,  1737,  1916,  1922,   249,   284,
    1930,   453,  1836,  1841,  2184,  2187,  2189,  2198,   920,  2199,
    2201,  2202,  1853,  1857,  1597,  2203,   834,  1753,  1742, -2993,
   -2993,   172,   744,  5132, -2993, -2993,  5132,   834,  2205,    69,
    2204,  5132,   834,  1479,   172, -2993,  2207,  5132,  5132,   834,
   -2993, -2993, -2993,   172,   172,   744,  5132, -2993, -2993, -2993,
   -2993, -2993, -2993,  5132,   834,   172, -2993,  2211, -2993, -2993,
     834, -2993, -2993,  2212,   834,  1958,   623,   834,  1962,   834,
     635,   834,  2215,   834,  1964,  1965,   834,   834,   834,  1966,
     834,  1192,   834,   834,  1238,    28,   834,   834,  1970, -2993,
   -2993,   834,   834,   834,   834, -2993,  5132,  1479,  2216,  2223,
    2225,   834,   834,  1479, -2993,   834,   834,   834,  5132,   576,
   -2993,   834,   834, -2993, -2993, -2993,  2226, -2993, -2993, -2993,
   -2993, -2993, -2993,  2228,   834,   834, -2993,   834,   834, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,  2242,  2243,
    2229, -2993,  2244,  2245,  2247, -2993,  2248,  2249,  2251, -2993,
   -2993,  1410,  2252,  2254,  2257, -2993,  2258,  2259,  2262, -2993,
    2260,  2263,  2265, -2993,  2266,  2267,  2269, -2993,  2270,  2271,
    2273, -2993,  2274,  2275,  2277,  2278,  2280, -2993,  2281, -2993,
   -2993, -2993,  2282,  2283,  2285, -2993,  2286,  2288,  2290, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,   834,
   -2993,   834,   834, -2993, -2993, -2993,   834, -2993,  1479, -2993,
   -2993,  3387,   834,  1479,   834,   834,   834, -2993,   834,   834,
    2291,   834, -2993,   834,   834,  2303,   834,   834,  2312,   834,
    2316,   834,  1274,  2304,  2320, -2993, -2993,  2322,  5132, -2993,
    2326,  1479, -2993,  2327,   834, -2993, -2993, -2993, -2993,  1479,
   -2993,  1563,   834,  1563,   460,  1479,  5132,   834,   834,  2328,
   -2993, -2993, -2993,   834, -2993, -2993, -2993, -2993, -2993,  5132,
   -2993,  5132,   834, -2993, -2993,   -82,  2331,  2333,  2334,  2335,
    2338,  5091,  1479, -2993,  5132,  5132,  5132,  5034,  5132,  1479,
    5132, -2993, -2993, -2993,  5132, -2993, -2993, -2993, -2993,  5034,
    5132,  5132,  5132,  5034,  5132, -2993, -2993,  5132,  5132,   834,
   -2993, -2993, -2993,  5132,  5132,  5132,  5132, -2993, -2993,  5132,
    5132, -2993, -2993, -2993, -2993, -2993,  5132,  5132, -2993, -2993,
    2118, -2993, -2993, -2993, -2993,   834,   834, -2993, -2993,  2340,
     834, -2993, -2993,  2341, -2993, -2993,   834, -2993, -2993, -2993,
     938, -2993, -2993, -2993,  2342,  2344,  2345, -2993, -2993,   -45,
    2347,  2348,  2349, -2993,  2350,   938, -2993, -2993, -2993, -2993,
   -2993,   521, -2993, -2993,  2352,   938,  2353,  2356,  2358,   521,
     521,   -45,  2361,  2362,  2363,  1941,  2364,  2367,  2369,   521,
     521,   -45,  2371,  2372,   -45,  2373,  2374,  2375,  2376,   521,
     521,   -45,  2378,  2379,  2380,  1324, -2993,  1344, -2993,  1346,
    1951,  2381,  2382,  2383,   521,   521,   -45,  2386,  2387,   -45,
    2389,  1956,  2391,  2393,  2395,   521,   521,   -45,  2388,  2399,
     -45,  2400,   521, -2993, -2993, -2993, -2993, -2993,  2403, -2993,
   -2993,  2404,   521,  2407,  2410, -2993, -2993,   938, -2993, -2993,
   -2993, -2993,  2411,   938, -2993,  2413,  2414, -2993,  1479, -2993,
    5132,   834,   834,  5132,   834,  2415,  1572, -2993, -2993, -2993,
   -2993, -2993, -2993,  2416,  5132,   172, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,   744,  2417,
    5132,  1479, -2993, -2993, -2993,  2420,  1572,   834,   834,   834,
     834,   834,   834,   834,   834,   834,  2422,  2423, -2993, -2993,
   -2993, -2993,  2424, -2993, -2993, -2993,  2427,  2430, -2993, -2993,
   -2993,   834,  5132,   834,  2432,  1572,   172,   744,  1479,  1479,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993,  1479,   834,  1562, -2993, -2993,  1479,  1479,   834,
   -2993, -2993, -2993,  1479,  1479, -2993, -2993, -2993, -2993, -2993,
     834,   834,   834,   834,   834,   834,   834,   834,   834,   834,
   -2993, -2993,   834,   834,   834,   834,   834,   834,   834,   834,
    1825,   834,   834,   834,  1904,   834,  1779,  2433,   834, -2993,
     834,   834,   834,  2431,  2436, -2993, -2993,  1479,   460, -2993,
    2437,  2438, -2993, -2993,  1562,   834, -2993,  2440,  1479,  5132,
   -2993, -2993, -2993,  2443, -2993, -2993, -2993, -2993,  1410,  1410,
    1410,  1410,  1410,  1410,  1410,  1410,  1410, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993,  1572,   834, -2993,   834, -2993,
     834,  1479,   834, -2993,  1562,   834, -2993,   834, -2993,  2284,
    2444,  2445,   834,   834, -2993,   834,   834,  2446,   834,  2448,
     834, -2993,  2449,  2450,  2452,  1479,  2453, -2993,  2455,  5132,
   -2993, -2993, -2993,   834, -2993,   834, -2993,   460,   103,   834,
    2456, -2993,   834, -2993, -2993,  5034, -2993,  2457,  2460,  2462,
    2463,  2464,  5132,  1479, -2993,   103,   103,   103,  1479, -2993,
     103,   460,   103,   103,  1479, -2993,   103,   103,   103,  1479,
   -2993,   103,   103,  1479,  5132,  1479,   103,  1479,   103,   103,
    1479,   103,  1479,  5132, -2993, -2993,  2466,  5034,  2468,   834,
   -2993, -2993, -2993, -2993,  2467, -2993, -2993, -2993,   938, -2993,
     938,   521, -2993, -2993, -2993, -2993, -2993, -2993,  2470, -2993,
   -2993,   521,   521, -2993, -2993, -2993, -2993, -2993,  2471, -2993,
   -2993,  2472,   521, -2993, -2993, -2993, -2993, -2993,  2474, -2993,
   -2993,   521,  2475,  2476,  2480,   521,   521,   -45,  2483,  2484,
    2485,  2486,  2487,  2488,   521,   521,   -45,  2490,  2491,  2492,
    2493,  2494,  2495,   521,   521,   -45,  2497,  2498,  2499,   521,
     938,   938,   938,   938,   938,  2501,   938,   938,  2502,   521,
     521,   938,   938,   938,   938,   938,  2503,   938,   938,  2504,
     521, -2993,   521,  2505, -2993,  2508,  2509, -2993,   938, -2993,
     938,  5616, -2993,   103,  2510,  5132,   103,   834,  5132,  2511,
   -2993,   103, -2993, -2993, -2993,   103, -2993,  5132,  2512,   834,
     834,   834,   834,   834,   834,   834,   834,   834,   834,   834,
   -2993, -2993, -2993,  5132,   103,   834,  5132,  2513, -2993, -2993,
    1562,  1562,   460,  5132,  1562,  1562,  5132,  5132,  1562,  1562,
     834,   834,   834,   834,   834,   834,  1572,   834,   834,   834,
    3217, -2993,  1572,   834,   834,   834,   834,  1572,   834,   834,
    2514,   834,   834,   834,  2515,   834,   834,  1479,   834,  1993,
    1572,   834,   834, -2993, -2993,   460,   172,  5132,  5132, -2993,
   -2993, -2993,   460,  1479,  2517, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993,   834, -2993, -2993,  1562,   834,
   -2993, -2993, -2993,  1484,  2518,  2521,  2523,  2524,   834,   834,
    2525,   834, -2993,  2526,  2527,  2528,  1563, -2993, -2993, -2993,
     103, -2993, -2993, -2993, -2993,  2532, -2993, -2993,  1479,  2534,
    2535,  2537,  2538,  5132,  2539,  1479, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993,   460,   103,   460, -2993,   460, -2993, -2993,   460,
   -2993,   460,  1479,  2542,  1479,  2544, -2993,   834, -2993, -2993,
   -2993,   938,   521, -2993, -2993,   521,  2545, -2993,   521, -2993,
     938,   938,   938,   938,   938,  2546,   938,   938,   521,   938,
     938,   938,   938,   938,  2547,   938,   938,   521,   938,   938,
     938,   938,   938,  2549,   938,   938,   521,   938, -2993, -2993,
   -2993, -2993, -2993,   521, -2993, -2993,  2550,   938,   938, -2993,
   -2993, -2993, -2993, -2993,   521, -2993, -2993,  2551,   938, -2993,
     521, -2993, -2993, -2993, -2993,  1479, -2993,  5132,   103, -2993,
    2552,  1479,   834, -2993, -2993,  1479,   834, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993,   834,   834,   103, -2993,
    2554,  1479,   834,  1562, -2993,    21,   103,   834,  1562,   103,
     103,  5132, -2993,   834,  2555,  2555,   834,   834,  2555,  1572,
    2555, -2993,  5132,  1867,  1981,  2025,  2057,  2093,  2115,  2136,
    3217, -2993,  2139, -2993, -2993,  1572,  2555,  2555,   834,   834,
    1572,  1613,   834, -2993,   834,   834,   834, -2993,   834, -2993,
    1562,   834,  2556, -2993, -2993,   834,  2555,   172,    30,  1479,
    1479,   172,   460,  2561, -2993, -2993, -2993,  2562,   834, -2993,
    2564,  2566,  2567,  2569,  2571, -2993,  2572,  2575,  2576,  2577,
     834, -2993, -2993,  2578,   141,  5132, -2993,  2581,   195,  5132,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,  2579,
     141,   834, -2993, -2993, -2993,   521, -2993, -2993, -2993, -2993,
   -2993, -2993,   521, -2993, -2993,   938, -2993, -2993, -2993, -2993,
   -2993,   521, -2993, -2993,   938, -2993, -2993, -2993, -2993, -2993,
     521, -2993, -2993,   938, -2993,   938,   521, -2993, -2993,   938,
     521, -2993, -2993,   834,   103, -2993,  5132,  5132,   834,  5132,
     834, -2993, -2993, -2993,  5132,  5132,   834, -2993, -2993,  2582,
   -2993,  5132, -2993, -2993, -2993,   103,  2584, -2993, -2993, -2993,
    1572,   834, -2993,  2586, -2993, -2993,  1479,   920,  2588,  2587,
    2590,  2591,  2592,  2594, -2993,   172,  2595, -2993, -2993,  1572,
     834,  2596,  2597, -2993, -2993, -2993, -2993,   834,  5132, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993,    30,  2029,  2573,
   -2993, -2993, -2993,   172,  2599,  2600,  2614, -2993, -2993, -2993,
    2616,  2617,  2619, -2993, -2993, -2993,   149,   141, -2993, -2993,
   -2993, -2993,  2620,  5132, -2993, -2993, -2993, -2993, -2993,   141,
   -2993,  2621, -2993,   938, -2993,   938, -2993,   938, -2993, -2993,
     938, -2993,   938,  5616, -2993,   103,   103,   834,   103,  2622,
     103,   103,   834, -2993,   103,   834, -2993, -2993, -2993, -2993,
    2625, -2993,   834, -2993, -2993,  2628, -2993,  2626, -2993, -2993,
   -2993, -2993, -2993,   834, -2993, -2993, -2993,  2630,   834, -2993,
   -2993, -2993, -2993, -2993,  1479, -2993, -2993, -2993,  2029, -2993,
    2113,  2157,  2573, -2993, -2993, -2993,  2638,  2642, -2993, -2993,
   -2993, -2993, -2993, -2993,   954,   954, -2993, -2993,  1479, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993,   103, -2993, -2993,  2644,
   -2993,  5034, -2993, -2993,  2645, -2993,  1572, -2993, -2993,  1572,
     834, -2993,  2649, -2993,   834, -2993,  1572,   834, -2993, -2993,
    5132, -2993,  2113, -2993,   172, -2993,  2652,  2656,   834,   834,
     834,   834,   195,  2659,  5034,  1479, -2993,  5034, -2993, -2993,
     834, -2993,  2662, -2993,   834,   103, -2993, -2993, -2993,  2665,
    2666,   834,  2667,   834, -2993, -2993,  1479, -2993, -2993,  1479,
   -2993, -2993,  2663, -2993, -2993,  2670,  2671, -2993, -2993,  2672,
   -2993,  2673, -2993, -2993,  1572, -2993,  1572, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -2993, -2993,    -3, -2993,   750, -1063, -1652, -1226,  1979, -2993,
    1124,  -504,  1859,   -55,   -21, -2993,  -304, -1981,  1913,  1510,
   -1072, -2222, -1065,  -903,  1834, -1745, -2993, -1183, -2993,  -948,
   -1313, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -1459, -2993, -2993, -2993, -2993, -2993,  -719,
    -557, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2863,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993,   859, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993,   478, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,  -241,   -53,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -1741, -2993, -2993, -2993, -2993, -2993, -2993,  -809, -2993,
   -2993, -2993, -2993, -2993, -2993,   512, -2993, -2993, -2993, -2993,
    -401,  -825,  -335,  -564, -2993, -2993, -2993, -2993, -2993,  -640,
    -483, -2993, -2993, -2992, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993,  1698, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993, -2993,
   -2993
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1470
static const yytype_int16 yytable[] =
{
      74,   408,  1057,  1344,  1520,  1521,  1522,  2252,   118,  1035,
    2433,  1702,  2435,   187,  1317,  1320,   344,  2267,   839,  1038,
    1802,   841,  2070,  1089,  1095,  1528,  3018,   956,  1732,  1972,
   -1243,    70,    71,  2326,   342,   960,    70,    71,  2036,  1361,
    2292,    70,    71,   369,   963,   465,   120,   346,  1303,    70,
      71,  1727,   402,  1143,   479,   413,   428,   123,   419,  2081,
    1782,   711,   425,   788,   792,   432,   951,  1104,    70,    71,
     436,   438,  2058,  1352,   448,   877,  1764,   455,   459,   120,
     306,   462,  1877,  1608,   463,   464,  1890,  1201,   472,  2027,
     120,   473,   935,  1776,   474,  2039,  2272,  3100,    70,    71,
      70,    71,  1064,  1791,   940,   293,   514,  1312,    70,    71,
     495,   499,   504,   505,   509,   511,  1936,  1937,  1938,  2059,
      83,  1348,  2273,    70,    71,  2274,   294,  2005,  2006,   295,
    1643,   515,    60,  1646,    70,    71,   727,  2275,  1771,   120,
     666,  1622,  1362,  1203,   360,   451,  1728,   307,   171,  1054,
    1363,   189,    70,    71,  1681,  1733,    70,    71,  1772,   120,
     416,   277,  2276,   854,   261,  2037,   524,  1096,  3213,   190,
    1202,   308,  1210,  1601,   125,  3088,   120,  1065,   782,   584,
    2277,   592,   174,   597,   601,   175,  1765,  2060,  1975,   617,
      61,   452,   558,  1353,   637,  1055,   883,   583,   783,    70,
      71,   316,  1105,   120,  1062,   878,  1090,   125,  1777,  2007,
     361,   680,  1729,  1792,   466,   467,  2724,   936,   125,   176,
    3236,   120,   304,   296,  3176,  2278,  1204,   177,   712,  3094,
     314,  2043,   309,  2737,  2738,  2739,  3179,    62,  2741,   297,
    2743,  2744,   855,   842,  2746,  2747,  2748,   131,  1354,  2750,
    2751,   843,   844,  2061,  2755,  1211,  2757,  2758,    63,  2760,
    1623,    70,    71,   468,  1602,   728,   722,   125,  1144,   667,
    2239,   259,   729,   128,  1778,   884,   330,   789,   793,   769,
     298,  1216,   129,   130,   957,   317,   761,   125,    64,   926,
     784,  1642,   845,   867,   618,   178,   937,   120,  1730,  1355,
     265,   363,  1594,   623,   125,  2241,   128,   803,   804,  2082,
      65,   480,   952,   120,    66,   129,   130,   128,   367,   941,
     861,    72,   439,   848,   469,   850,   129,   130,   717,    67,
    1304,   125,   397,  1313,  1217,   853,   856,   299,   859,   863,
    1783,   865,  2028,  1734,   627,   444,   429,   713,  2040,   125,
    1731,   875,  3089,  2038,   179,   300,   796,  1145, -1243,  1097,
    1377,   961,   958,  3171,   885,   887,   128,  1803,   790,   794,
     964,  2836,   401,  3019,  2839,   129,   130,  1766,  1091,  2843,
    2327,   929,  1364,  2844,   133,   412,   128,   180,   939,   181,
     347,   946,   948,   668,   950,   129,   130,  1356,   954,   955,
     318,   348,  2859,   128,  1793,  2071,  3095,   714,   942,   969,
     971,   846,   129,   130,  1349,   319,   972,   133,   182,   120,
     662,   975,   977,   310,   262,   125,   669,  1169,   133,   978,
     128,  1314,   301,   980,    73,   163,   368,  1774,  1063,   129,
     130,   125,   164,   165,   424,  1350,  1996,   120,   128,   371,
    1976,   263,   990,   991,  2000,  1795,   947,   129,   130,   995,
     996,   997,   998,   999,  1000,  3090,  1002,   398,   163,  1004,
    1005,  2279,   551,   311,  2244,   164,   165,   133,   552,   163,
    2206,   445,   723,  2603,  2044,  1218,   164,   165,  1382,   320,
     302,  1034,  1020,   770,   183,   718,  1021,   133,  2941,  3172,
    2031,  1026,  1027,  1028,  1029,  1030,  1031,  1836,  1032,  2236,
     499,  1036,  1037,  2421,   133,   932,  1174,  1175,    68,  3096,
     499,  1039,  2629,  2240,   128,   553,   446,   447,   163,  1507,
     548,  2952,  2265,   129,   130,   164,   165,  1639,   440,  1848,
     128,   133,  1042,   764,   556,  3173,   372,   125,   163,   129,
     130,    70,    71,   554,   359,   164,   165,  1292,  2242,   133,
     266,   364,   373,   624,   399,   163,  1462,  1383,   378,  1176,
     797,  1219,   164,   165,   332,   125,  1524,  1576,  2367,   358,
    1072,  1073,  1220,  1046,    70,    71,  1086,   267,   365,  1404,
     625,   506,   163,   356,  1761,  2032,  2054,   441,  1081,   164,
     165,  1784,   492,  1293,   628,   442,  2178,   385,   555,  2181,
     163,  1387,    70,    71,   719,   912,  3005,   164,   165,  1322,
    1221,   379,  1085,  1358,  1323,   549,    70,    71,  1154,   104,
     410,   629,   380,  1018,  1107,   133,  3013,   692,    70,    71,
    1134,  1409,   981,  1043,  3020,  1292,   128,  3023,  3024,  1577,
    1047,   133,   113,   556,   557,   129,   130,   917,    70,    71,
     374,  2033,    70,    71,  2055,   381,  1384,   240,   493,   415,
     507,   421,  1405,   114,   128,    70,    71,  1149,   375,   123,
     663,  1578,   913,   129,   130,   693,   163,   105,   898,  1762,
    1388,  1293,   241,   164,   165,   242,  1785,   106,  1019,   774,
    1285,  1640,   163,  1324,   107,  1012,  1013,   664,  1410,   164,
     165,   765,   766,   982,   423,  1187,   123,   489,    70,    71,
    1177,  1178,  1406,  1207,   918,   635,  1168,  2245,  1286,  1325,
     647,   115,  2105,   243,  1223,  2940,  1171,  1440,  1229,  2056,
     244,   422,  1232,  2057,  2115,   490,  1418,  2034,  2216,  1385,
    1235,   245,   246,  1411,  2068,   900,  1473,   133,   247,  1294,
    1463,   671,  1306,  1474,   173,   185,  2176,  2177,   889,   508,
    1189,  2217,   260,   672,  1579,  1414,  1295,  1296,  1190,  1191,
     312,   123,  3114,   427,  2218,   133,  1316,   248,   349,  1389,
    1854,   636,   631,   471,   983,   922,   108,  2219,   682,  2035,
    1234,  1855,  1326,  3125,   673,  1407,  1179,   249,   163,   694,
     417,  2220,  2221,  2094,  2095,   164,   165,  1180,  1181,  1315,
     376,   767,  1328,   775,  1420,   250,   251,  1763,   450,  1419,
     116,  1192,   252,  1580,  1786,   890,   163,    70,    71,  2116,
    2117,  1307,  1415,   164,   165,  1368,   434,  1294,  1425,   109,
    1369,  1370,  1371,  1372,   382,  1182,  1373,   253,  1375,  1491,
    1376,   499,  1378,   914,  1295,  1296,  2096,   776,   777,   131,
    1860,  1492,  1390,  1665,  1878,   891,   892,   923,  1287,  1297,
    1298,  1666,  1667,  2302,   632,   454,   110,  1882,  1886,  1412,
     674,  1421,  2118,  3187,  3188,  2307,  3190,   984,  3192,  3193,
    2125,  1453,  3195,   985,   254,   919,   131,   461,  2126,  2127,
    1588,   278,   482,   778,  1892,  1426,  2045,    70,    71,   111,
    1327,   633,  2436,   483,   526,   527,   528,   529,   530,   531,
     532,   533,   534,   535,  1668,   675,   908,  1439,  1896,  1443,
    1308,  1879,   117,  1288,  1444,  1445,  2002,  1446,  1447,  1449,
    1451,  1452,  2446,  1596,  1883,  1887,   279,    70,    71,   280,
     255,  2128,  1654,  1707,  3223,  1465,  1466,  1297,  1298,  1663,
    1289,   131,  1470,  1471,   256,   485,  2222,   779,  1225,   281,
    2599,  1893,  1193,  1194,  1050,   893,  1345,  2223,  2224,  2225,
    2226,   924,  1708,  1477,  1478,  1479,  1480,  1481,   282,  1483,
     456,  1485,  1487,   123,   780,  1897,  1900,   257,   683,   487,
    2608,  2046,   512,  3256,   676,   283,   894,  2097,  2098,  1997,
     537,   284,  1904,  1416,   677,  1502,  1503,  1504,  1709,  1506,
     499,  1508,  1908,  1509,  2494,   525,  1710,  1513,   536,  2627,
    2349,   762,  1711,  2119,  2120,  2685,  2686,  2687,  2688,  2689,
    2690,  2691,  2692,  2693,    84,  1512,  2508,  1514,   801,   802,
     538,  1914,  2207,   561,  1712,  1346,  2518,    93,  1195,  2521,
    1517,  2210,  1422,  1901,   285,   678,  2528,   499,  1525,  1196,
    1197,  2047,  2227,  1527,  1198,  1669,  1670,   322,  1713,  1905,
     858,  2565,  1922,    85,  2568,  1051,  1427,   286,   563,  1909,
    1540,  1926,  2576,  2099,  1544,  2579,  1714,   237,   323,  1054,
     324,   457,  2129,  2130,  2100,  2101,  1226,  1199,  1587,  1589,
    1592, -1469,  1880,   333,   238,  1944,  1597,  1292,  1915,  2121,
     594,  1603,    70,    71,   640,  1884,  1888,   927,   930,   933,
    2122,  2123,   943,  1226,  1715,  1768,  1606,   475,  1227,  2048,
    1658,  1655,  2102,    70,    71,  1055,   620,   641,  1664,  1923,
    1113,  1114,  1894,   621,  1347,  1616,  2064,   622,  1927,  2694,
    2208,  1671,    86,  1293,   642,  1227,  1115,  1582,  2124,  2211,
      70,    71,  1672,  1673,   979,  1052,  1898,  1674,   269,  1716,
    1736,    94,   351,   131,   639,    70,    71,  1319,  2131,   186,
     696,   458,   476,  2150,   656,  1717,    95,   658,  2500,  2132,
    2133,  2151,  2152,   287,  2134,   659,  2506,  2507,  1718,   270,
    1675,  1116,  1737,    87,    88,  1738,  2516,  2517,  1117,  2136,
    2137,  2209,  2050,   603,   681,    96,  2526,  2527,   661,    97,
    2212,    70,    71,   288,   289,   477,   325,  2135,   687,   604,
    1719,  2563,  2564,  2320,  1902,  1767,   290,  1118,  1739,  1692,
     291,  2065,  2574,  2575,  2153,  1720,  2676,  1721,  1722,  2581,
    1906,    89,    90,   688,   605,   643,  1794,    70,    71,  2584,
    1910,  1119,  2138,   334,   690,   697,  1801,   710,   431,  1740,
    1769,   335,  1741,   336,   606,   716,  3135,   721,  1770,  2324,
    1120,    98,   868,  1831,   271,  1832,  1486,   352,  1723,  1916,
    1833,  1834,  1835,   326,   607,   435,   725,  1121,   608,   726,
    1841,   272,   730,  1842,  1122,  1844,  2161,  1583,   759,  1294,
     698,  2066,  1123,    91,  2162,  2163,   760,  2532,  2533,  1693,
    1924,   869,  1846,   648,  1847,    99,  1295,  1296,   763,  1928,
     609,   610,  1851,  1852,   100,   101,   772,  2541,  2542,  2550,
    2551,    70,    71,   799,   327,  2723,   649,  1858,  1859,   565,
     786,   499,  1861,  1862,   800,   328,   699,  2051,  3129,  1864,
     805,  1865,   840,   650,  1867,  2052,  1868,  2164,   852,  2742,
    2534,   273,  1584,   866,  1124,   353,   873,  3146,   874,  2067,
    1948,   870,    70,    71,  1016,  1017,   354,   876,   566,   880,
    2543,   882,  2552,   611,   888,  2154,  2155,   567,  1125,  1585,
    2879,   896,   644,  1126,   612,  1127,  2895,  1694,  1695,   916,
    1742,  2900,  1939,  2139,  2140,    70,  1448,  1940,   645,   921,
     274,  1941,  1696,  1942,  1943,   945,  1954,   953,  1946,  1297,
    1298,   275,   966,  1128,  1129,  1871,  1872,    70,    71,    70,
      71,   973,  1130,   418,  1952,  1743,  1955,   976,  1957,  1958,
    1959,  1961,  2785,  1164,  1963,  1964,   974,  1966,  1967,   988,
    1969,  2794,  1971,   989,  1131,  1487,   992,    70,    71,  1697,
    2803,  1172,   993,    76,   613,   614,   968,   994,  1984,    77,
    1110,  2156,   651,  1111,  1112,  1990,  1001,  2003,  1003,  1991,
    1992,  1993,  2157,  2158,    70,    71,   516,  2159,  1960,  2141,
     499,  1998,  1456,  1457,  2001,  2023,   871,  1591,  1459,  1460,
    2142,  2143,  2011,  1006,  2012,  1007,  2016,  2014,  2165,  2166,
    1008,  2535,  2536,  1009,  1132,  1010,    78,  3229,  2927,  1011,
    2160,    70,    71,   498,  3233,    70,    71,  2200,  1014,  1469,
    2865,  2544,  2545,  2553,  2554,    70,    71,   496,  2144,   652,
     496,   497,   498,   615,    79,    70,    71,  1331,  1699,  1700,
      70,  1539,  1359,  1040,  2072,  1041,  2073,  1839,  1840,  2074,
    2075,  1045,  2076,    93,  2077,  1049,   517,  1058,  2771,  1060,
    2079,  2258,  2259,  2917,  2080,  1873,  1874,  1067,  2773,  2774,
    2921,  1069,  3270,  2086,  3271,  1070,  2017,  3052,  3053,  2777,
     653,   518,   519,  1083,  2167,  1023,  1024,  2537,  2779,    80,
     520,   654,  2783,  2784,   539,  2168,  2169,  1875,  2538,  2539,
    2170,  2792,  2793,    70,    71,  2203,  1088,  2546,  1093,  2555,
    2801,  2802,  1099,  3033,   521,   540,  2807,  1100,  2547,  2548,
    2556,  2557,  1630,  1631,   522,  1102,  2817,  2818,  1108,  3046,
    1103,  1745,   541,  2171,  3051,    81,  2540,  2828,  1135,  2829,
    2951,  2199,  2953,  1136,  2954,   542,  1137,  2955,  1139,  2956,
    1141,  1441,  3029,  1147,  1150,  3032,  2549,  3034,  2558,  1152,
    2201,  2202,  2204,  1746,  2018,  2019,  1747,   543,  1156,  1748,
    1161,   544,   386,  3047,  3048,  1162,  1163,  2431,  1165,  2020,
    1166,  1167,  2214,  1170,   387,  1173,   545,  2230,   731,  1183,
    1184,   732,    95,  3066,    70,    71,  2205,  1699,  1700,  1749,
      70,    71,  2235,  1699,  1700,    70,    71,  2264,  1699,  1700,
    1185,   733,  1186,  2261,  2263,   388,    70,    71,  2262,  1188,
    1200,    96,  1494,  1212,  2270,  2432,  2021,  1214,  1215,  2283,
    1750,  1222,  1224,  1751,  1230,   546,  2289,  1231,  1233,  1284,
    2634,  1291,    70,    71,  1300,  1302,  1310,   734,  1311,  1365,
    1367,  2295,  1379,   735,  1366,  1381,  1392,  2298,   121,  1393,
    1394,  2300,  1395,  2303,  2304,  1396,  2306,  2308,  2309,  1399,
    2312,  1400,  1397,  2315,  2316,  2317,  1401,  2319,  2321,  2322,
    2323,  2325,  2328,  2330,  2331,  1398,  1403,    98,  2333,  2334,
    2335,  2336,  1424,  1402,  1429,  1430,  1431,  1434,  2342,  2343,
    2679,   389,  2345,  2346,  2347,  1432,   736,  1433,  2350,  2351,
    3073,  1435,  1455,   864,  1436,  1437,  1438,  1454,  1458,  1461,
    1534,  2354,  2355,  1467,  2356,  2357,  1468,  1472,  1475,  2963,
    1476,    99,  2964,  1482,  1490,  2966,  1484,  1489,  1493,  1495,
     100,   101,  1496,  1530,  1498,  2975,   390,  1500,  1515,   124,
    1510,  1511,  1531,  1532,  2984,  1536,   343,  1535,  1537,  1538,
    2700,  1542,  1581,  2993,  1543,  1593,  1595,  1604,  1607,  1599,
    2995,  1752,  1609,  1610,  1613,  1634,  1614,  1617,   967,  1618,
    1619,  2999,  1625,  1626,  1703,  1627,  1628,  3002,  1632,  1633,
    2402,  1635,  1636,  1637,  1638,  1644,  2395,  1645,  2396,  2397,
    1647,  1648,  1650,  2398,  1652,  1660,  1753,  1662,  2400,  2403,
    1676,  2405,  2406,  2407,  1677,  2408,  2409,   126,  2411,  1678,
    2412,  2413,  1679,  2415,  2416,   391,  2418,   898,  2420,  1487,
    3228,  1682,  1688,  1683,  1684,   392,  1685,  1754,  1686,  1687,
    1689,  2429,  1690,  1704,  1706,   737,   513,  1705,  1726,  2434,
    1744,  1755,  1735,  1758,  2439,  2440,  1725,  1756,   393,  1757,
    2442,  1759,  1760,  1775,  1779,  1781,  2459,   394,  1787,  2445,
    1780,  1788,  1789,  1790,  1799,   738,   739,  1273,  2465,  1796,
    1800,  1797,  2470,  1830,  1866,  1838,   395,  1849,   740,  1850,
     899,  1856,   741,  1274,   900,   132,  1798,  1857,  1863,  1869,
    1870,  1918,  1275,  1891,  1912,  1913,  2474,  1919,  1920,  1921,
    2049,  1930,  1931,  1276,  1932,  1951,  1933,  1934,   581,  1935,
     588,   591,  3102,   596,   600,  1949,  1950,  1956,  1962,  3103,
    1965,  1983,  2484,  2485,   901,   902,  1968,  2487,  3105,   903,
    1970,  1973,  1974,  2489,  1978,  1985,  1986,  3107,  1987,  1277,
    1999,  1071,  2004,  3110,  1845,  2013,   685,  3112,  1076,  -532,
    2015,  1077,  2062,  2063,  2084,  2024,  1078,  2078,  1853,  2025,
    1080,  2026,  2030,  1278,  2085,   701,   708,  2041,  2042,  2069,
     904,   715,  2053,  2090,  2111,   720,  2863,  2864,  2104,  2114,
    2867,  2868,  2145,  2147,  2871,  2872,  2149,  2172,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,  2173,  2174,  2175,  1279,
    2179,  2180,  2192,  2182,  2183,  2184,  2187,  2660,  2190,   905,
    2193,  2195,  2196,  2213,   906,  2229,   849,  2234,  2248,   851,
    2237,  2249,  2246,  2250,  2925,  1155,  2238,  2247,  2594,  2595,
     860,  2597,  2251,  2253,  2243,  2254,  2255,  2260,  2281,  2256,
    2271,   907,  2286,  2257,  1280,   908,  2297,  2299,  2301,  2310,
    2483,  2339,  2305,   881,  2313,  2314,  2318,  2340,   909,  2341,
    2332,  2352,  2353,  2360,  2609,  2610,  2611,  2612,  2613,  2614,
    2615,  2616,  2617,  1281,  3161,  1979,  1980,  2358,  2359,  2361,
    2362,  2363,  2512,  2364,  2365,  2366,  2664,  2368,  2623,  2369,
    2625,  2370,  2559,  2371,  2372,  2374,  2373,  2570,  2375,  2376,
    3037,  2377,  2378,  2379,  3244,  2380,  2381,  2382,  2383,  2384,
    2633,   499,  2385,  2386,  2387,  2388,  2637,  2389,  2390,  2391,
    1282,  2392,  1283,  2393,  2394,  2703,  2410,  2640,  2641,  2642,
    2643,  2644,  2645,  2646,  2647,  2648,  2649,  2414,  2422,  2652,
    2653,  2654,  2655,  2656,  2657,  2658,  2659,  2417,  2661,  2662,
    2663,  2419,  2665,  2666,  2423,  2669,  2424,  2670,  2671,  2672,
    2426,  2428,  2441,   742,   743,   744,  2447,  3161,  2448,  2449,
    2450,   499,  2680,  2451,  2486,  2912,  2488,  2491,  1015,  2492,
    2493,  2495,  2496,   987,  2497,  2498,  2501, -1261,  2503,  3017,
     745,  2504,  1025,  2505,  3022,  2509,  2510,  3175,  2511,  2513,
    1374,  1033,  2514,   746,  2515,  2519,  2520,  1380,  2522,  2523,
    2524,  2525,  2529,  2530,  3038,  2531,  2560,  2561,  2562,   747,
    2566,  2567,  2577,  2695,  2569,  2696,  2571,  2697,  2572,  2699,
    2573,   499,  2701,  2578,  2702,  2580,  3061,  2582,  2583,  2706,
    2707,  2585,  2708,  2709,  2586,  2711,  2588,  2713,  2590,  2591,
    2598,  2600,  2604,   748,  2729,  2607,  2618,  2619,  3039,  2620,
    2721,  2621,  2722,   749,  2622,  2673,  2725,  2626,  2668,  2727,
    2674,  2887,  2677,  2678,  2681,  1074,  1075,  2684,  2197,  2704,
    2705,  2710,  2712,  2714,  2715,   750,  2716,  2718,  1079,  2719,
    3040,  2726,  2730,  1082,   751,  2731,  2765,  2732,  2733,  2734,
    2763,  2768,  1094,  2766,  2772,  2775,  2776,  2215,  2778,  1022,
    2780,  2781,  2232,  2233,   752,  2782,  2767,  2786,  2787,  3044,
    2788,  2789,  2790,  2791,  2795,  2796,  3041,  2797,  2798,  2799,
    2800,  2804,  2805,  3158,  2806,  2813,  2816,  2824,  2827,  2830,
     753,  2266,  2831,  2832,  2837,  2842,  2846,  2862,  3042,  2903,
    2907,  2923,  3215,  2929,  2285,  1497,  2930,  2931,  2932,  2935,
    2937,  2938,  2939,  2290,  2291,  1501,  2835,  2942,  2944,  3043,
    2945,  2946,  3045,  2947,  2949,  2296,  3035,  2958,  2960,  2965,
    2972,  2981,   754,  2990,  2996,  3000,  3006,   755,  3014,  3027,
    3214,  3063,  1157,  1158,  1159,  3074,  1160,  3075,  3055,  3077,
    3078,  3079,  3059,  3080,   756,  3081,  3082,   757,  3064,  3083,
    3084,  3085,  3087,  3099,  1518,  1519,  3093,  3123,  3126,  1523,
    3132,  3137,  1526,  3136,  2840,  3138,  3139,  3140,  3141,  3143,
    3148,  1408,  3149,  3165,  1533,  3166,  2847,  2848,  2849,  2850,
    2851,  2852,  2853,  2854,  2855,  2856,  2857,  3219,  3221,  3167,
    3168,  3169,  2860,  3170,  3177,  3180,  3191,   499,   499,  3199,
    3203,   499,   499,  3202,  3206,   499,   499,  2873,  2874,  2875,
    2876,  2877,  2878,  3216,  2880,  2881,  2882,  3217,  3224,  3227,
    2896,  2897,  2898,  2899,  3231,  2901,  2902,  3238,  2904,  2905,
    2906,  3239,  2908,  2909,  3245,  2911,  3253,  3264,  2915,  2916,
    3257,  3258,  3260,  1332,  3266,  3211,  3267,  3268,  3269,     0,
       0,  1333,     0,     0,     0,  1330,     0,     0,     0,  1334,
       0,     0,  2924,  3127,  3128,   499,  2926,  3131,     0,  3133,
    2928,     0,     0,     0,     0,  2933,  2934,  1335,  2936,     0,
       0,     0,  3144,  3145,  1336,     0,     0,     0,  3150,  3151,
       0,  3152,     0,     0,     0,  3155,     0,     0,     0,     0,
    3156,  3157,     0,     0,     0,  1804,     0,     0,     0,     0,
    1805,  1337,     0,     0,     0,  1691,     0,     0,     0,     0,
       0,     0,  1338,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2961,     0,  1806,  1807,     0,  1808,
    1809,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1810,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  3197,     0,     0,  3198,  1811,  1812,  1339,     0,  3201,
       0,     0,     0,  1813,     0,  1340,  1814,     0,     0,     0,
       0,  3205,     0,     0,  3208,     0,     0,     0,  3209,     0,
       0,     0,     0,     0,  1815,     0,     0,     0,     0,     0,
       0,     0,     0,  1816,  1817,     0,     0,  1818,     0,  3008,
       0,     0,     0,  3010,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  3011,  3012,     0,     0,     0,  1341,  3016,
     499,     0,     0,     0,  3021,   499,     0,     0,     0,  1819,
    3026,  1342,     0,  3030,  3031,     0,  1499,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1343,
    1505,   120,     0,     0,  3251,  3049,  3050,     0,  3254,  3054,
       0,  3056,  3057,  3058,     0,  3060,   121,   499,  3062,     0,
    1820,     0,  3065,     0,     0,     0,     0,     0,  3265,     0,
       0,     0,     0,     0,     0,  3076,     0,     0,     0,     0,
     122,  1516,  3272,     0,     0,  3273,  3274,  3086,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   123,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  3101,     0,
       0,     0,     0,  1947,     0,  2602,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1821,     0,     0,     0,     0,
       0,  1822,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   124,     0,  1823,
    3113,     0,     0,     0,     0,  3117,     0,  3119,     0,  1982,
    1824,  1620,  1621,  3122,     0,  1988,  2628,     0,     0,   125,
       0,     0,  1612,     0,     0,     0,  1994,     0,  3130,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1825,  1826,     0,     0,     0,  3147,     0,     0,
       0,     0,  1680,     0,  3153,     0,     0,     0,  3186,     0,
       0,     0,     0,     0,     0,   126,     0,  1827,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  3174,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   127,     0,
       0,     0,     0,     0,  3189,  1828,     0,     0,   128,  3194,
    1773,     0,  3196,     0,     0,     0,     0,   129,   130,  3200,
       0,     0,     0,     0,     0,     0,     0,     0,   131,     0,
    3204,     0,     0,   132,     0,  3207,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    3226,  3218,  3220,     0,     0,     0,  1837,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1843,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3230,     0,     0,
       0,  3232,     0,  3247,  3234,     0,  3250,     0,     0,     0,
       0,     0,     0,     0,     0,  3240,  3241,  3242,  3243,     0,
       0,     0,     0,     0,     0,     0,     0,  3252,     0,   133,
       0,  3255,     0,     0,     0,     0,     0,     0,  3259,     0,
    3261,     0,     0,     0,     0,   134,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,     0,     0,     0,  2883,     0,     0,
     163,     0,     0,  2284,     0,     0,     0,   164,   165,  2884,
       0,   806,   807,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   808,  1945,     0,
       0,     0,     0,     0,     0,     0,     0,  1332,  2885,     0,
       0,     0,     0,     0,     0,  1333,  1953,     0,     0,     0,
       0,     0,     0,  1334,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2338,     0,     0,
       0,  1335,   809,  2344,     0,    70,    71,  1981,  1336,   810,
       0,  2886,     0,     0,     0,  1989,     0,     0,   811,     0,
     812,   121,     0,     0,     0,   813,  1995,     0,   814,     0,
       0,     0,     0,     0,   815,  1337,     0,     0,   816,     0,
      70,    71,     0,  2010,   338,   817,  1338,     0,     0,     0,
       0,     0,     0,   818,     0,  2022,   121,     0,     0,     0,
    2029,     0,   819,   123,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2918,     0,     0,     0,
       0,   820,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1339,     0,     0,     0,     0,     0,     0,   123,  1340,
       0,  2087,  2088,  2089,     0,   821,     0,     0,  2399,  2091,
    2092,  2093,   124,  2404,     0,     0,  2103,     0,     0,     0,
    2106,  2107,  2108,   822,     0,  2109,  2110,     0,  2112,  2113,
       0,     0,     0,     0,     0,     0,   823,   824,     0,     0,
       0,  2427,     0,     0,     0,     0,     0,   124,     0,  2430,
       0,     0,  1341,     0,     0,  2437,     0,     0,     0,     0,
       0,   825,  2185,  2186,     0,  1342,  2188,  2189,     0,     0,
    2191,     0,     0,  2194,     0,     0,     0,     0,     0,     0,
     126,     0,  2454,  1343,     0,     0,     0,     0,     0,  2461,
     826,     0,     0,     0,     0,  2887,     0,  2888,     0,     0,
       0,     0,     0,     0,   827,     0,   828,     0,     0,     0,
       0,  2198,     0,     0,     0,   126,     0,     0,     0,     0,
       0,     0,   829,   339,     0,     0,     0,   830,     0,     0,
       0,     0,     0,     0,     0,   831,     0,     0,     0,     0,
    2231,     0,     0,   832,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   131,     0,  2889,     0,     0,   132,     0,
       0,     0,     0,     0,     0,   833,     0,     0,     0,   340,
       0,     0,  2268,     0,     0,  2269,     0,     0,     0,     0,
    2282,   834,   835,     0,   836,     0,  2287,  2288,   131,     0,
       0,     0,     0,   132,     0,  2293,     0,     0,     0,     0,
       0,     0,  2294,   121,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3067,     0,     0,
       0,  3072,     0,     0,     0,   837,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   404,     0,     0,     0,
       0,   341,     0,     0,   405,  2337,     0,     0,   586,     0,
       0,     0,     0,     0,     0,     0,     0,  2348,  2592,     0,
       0,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,     0,
       0,  2606,     0,     0,   124,     0,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,     0,     0,   599,     0,  2630,  2631,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   121,  2632,     0,     0,  3142,     0,  2635,  2636,     0,
       0,     0,     0,  2638,  2639,     0,     0,     0,     0,     0,
    2401,     0,   126,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  3164,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   123,     0,     0,     0,  2425,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2675,     0,     0,
       0,     0,     0,     0,     0,  2438,     0,     0,  2682,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2443,     0,
    2444,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2453,     0,   124,  2455,  2456,  2457,  2458,  2460,     0,  2462,
     132,     0,     0,  2463,     0,     0,     0,     0,  2464,  2466,
    2467,  2468,  2469,  2471,     0,     0,  2472,  2473,     0,     0,
       0,  2698,  2475,  2476,  2477,  2478,  1656,     0,  2479,  2480,
       0,     0,     0,     0,  2490,  2481,  2482,     0,     0,     0,
       0,     0,     0,     0,     0,  2717,     0,     0,     0,  2499,
       0,     0,     0,     0,     0,     0,     0,     0,   406,  2502,
     126,   407,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2736,  3237,     0,     0,   587,  2740,     0,
       0,     0,     0,     0,  2745,     0,     0,     0,     0,  2749,
       0,     0,     0,  2752,     0,  2754,     0,  2756,     0,     0,
    2759,     0,  2761,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,  2587,     0,   131,     0,     0,     0,  2589,   132,     0,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,     0,  2593,
       0,     0,  2596,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2601,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2605,
       0,     0,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
    1657,  2624,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,     0,
       0,     0,     0,     0,     0,   121,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2910,     0,   569,
       0,     0,     0,     0,     0,  2667,     0,     0,     0,     0,
       0,     0,  2009,  2922,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   121,  2683,     0,
       0,     0,     0,     0,     0,     0,     0,   570,   571,     0,
       0,     0,     0,   572,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2943,     0,
       0,     0,     0,     0,     0,  2950,   573,   574,     0,     0,
       0,     0,     0,     0,     0,     0,   124,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2957,     0,  2959,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2720,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   124,     0,
       0,     0,     0,     0,  2728,     0,     0,     0,     0,     0,
       0,  2735,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   126,     0,     0,     0,     0,     0,
       0,     0,  2769,  2753,  2770,     0,     0,     0,     0,   575,
       0,     0,  2762,     0,     0,  3003,  2764,     0,     0,     0,
       0,  3007,     0,     0,     0,  3009,     0,     0,     0,   576,
       0,     0,     0,     0,     0,     0,   126,     0,     0,     0,
       0,  3015,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   577,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2808,  2809,  2810,  2811,  2812,     0,
    2814,  2815,   132,     0,     0,  2819,  2820,  2821,  2822,  2823,
       0,  2825,  2826,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2833,     0,  2834,     0,     0,     0,     0,  3070,
    3071,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   132,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2838,     0,     0,  2841,   578,     0,
       0,     0,     0,     0,     0,     0,  2845,     0,     0,   579,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2858,     0,     0,  2861,     0,     0,     0,     0,
       0,     0,  2866,     0,     0,  2869,  2870,     0,     0,     0,
       0,     0,     0,     0,     0,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,     0,   580,     0,  2919,  2920,     0,     0,
       0,     0,     0,     0,     0,     0,  3134,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2948,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2962,     0,     0,     0,     0,
       0,   702,     0,   121,  2967,  2968,  2969,  2970,  2971,     0,
    2973,  2974,     0,  2976,  2977,  2978,  2979,  2980,     0,  2982,
    2983,     0,  2985,  2986,  2987,  2988,  2989,     0,  2991,  2992,
       0,  2994,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2997,  2998,     0,     0,     0,     0,   703,     0,     0,
       0,     0,  3001,     0,  3210,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  3222,     0,
       0,     0,     0,     0,     0,     0,  3004,     0,     0,     0,
    1205,     0,     0,     0,   124,  1206,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     704,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    3025,     0,     0,     0,     0,  3248,     0,     0,     0,     0,
       0,  3036,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  3262,     0,     0,  3263,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   126,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   705,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  3092,     0,     0,     0,  3098,  3104,
       0,     0,     0,   706,     0,     0,     0,     0,  3106,     0,
       0,     0,     0,     0,     0,     0,     0,  3108,     0,  3109,
       0,     0,     0,  3111,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     132,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  3115,  3116,     0,  3118,     0,
       0,     0,     0,  3120,  3121,     0,     0,     0,     0,     0,
    3124,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,     0,
       0,     0,     0,     0,     0,     0,     0,  3154,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   707,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3181,     0,  3182,
       0,  3183,     0,     0,  3184,     0,  3185,     0,  1236,  1237,
    1238,     0,  3178,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,  1239,  1240,     0,     0,  1241,     0,     0,  1242,     0,
       0,     0,     0,     0,     0,     0,  1243,     0,     0,     0,
    1244,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1245,  1246,     0,     0,     0,     0,     0,     0,  1247,  1248,
     121,     0,  1545,  1546,  1547,     0,     0,     0,     0,  1249,
       0,     0,     0,     0,     0,     0,  1250,     0,     0,     0,
       0,     0,     0,     0,  1251,     0,     0,     0,  1252,  1253,
    3225,     0,  1254,   121,     0,  1548,  1549,     0,     0,  1550,
       0,     0,   123,     0,     0,     0,  1551,     0,     0,  3235,
    1552,     0,  1255,     0,  1553,     0,     0,     0,     0,     0,
       0,     0,   121,  3246,  1554,  1555,  3249,     0,     0,     0,
       0,     0,  1556,     0,     0,   123,  1256,     0,     0,     0,
       0,     0,     0,  1557,     0,     0,     0,     0,     0,     0,
     121,   124,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1558,  1559,  1611,  1257,  1560,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   124,     0,  1561,     0,     0,     0,
       0,   121,  1258,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1562,     0,     0,   124,     0,     0,     0,     0,     0,   126,
       0,     0,     0,     0,     0,     0,     0,     0,  1259,     0,
    1260,     0,     0,  2452,     0,     0,  1261,  1262,     0,  1563,
       0,   124,     0,     0,     0,     0,     0,     0,     0,  1564,
       0,     0,   126,  1263,  1264,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1265,  1266,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   126,   124,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   131,     0,     0,     0,  1267,   132,  1268,     0,
       0,     0,  1565,     0,  1566,     0,     0,     0,     0,   126,
    1567,  1568,     0,  1269,     0,  1270,     0,     0,     0,     0,
       0,     0,  1271,     0,     0,   131,     0,     0,  1569,     0,
     132,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1570,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     126,     0,     0,     0,     0,     0,  1272,     0,     0,   132,
       0,     0,   590,     0,     0,     0,     0,     0,     0,     0,
    1571,     0,  1572,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1573,     0,   132,     0,     0,
       0,     0,     0,     0,     0,     0,  1574,     0,     0,     0,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   132,     0,
    1575,     0,     0,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,     0,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,     1,
       0,     0,     2,     0,     0,     3,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     4,
       0,     0,     0,     0,     0,     5,     6,     0,     0,     0,
       7,     8,     9,     0,     0,     0,     0,     0,     0,     0,
      10,     0,     0,     0,     0,     0,     0,    11,     0,    12,
      13,     0,     0,     0,     0,     0,     0,     0,     0,    14,
      15,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    16,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    17,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    18,     0,
       0,     0,     0,     0,    19,     0,     0,     0,    20,     0,
       0,     0,    21,    22,     0,     0,     0,     0,    23,    24,
       0,     0,    25,     0,     0,     0,     0,     0,    26,   192,
       0,     0,   193,     0,    27,   194,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    28,     0,     0,     0,    29,
      30,    31,     0,     0,    32,    33,   195,     0,     0,     0,
     196,   197,   198,     0,     0,     0,     0,    34,     0,     0,
     199,    35,   200,     0,     0,     0,     0,   201,     0,   202,
     203,   204,     0,     0,     0,     0,     0,   205,     0,   206,
       0,     0,     0,    36,     0,    37,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    39,     0,
      40,     0,     0,     0,     0,     0,     0,    41,     0,     0,
       0,    42,     0,     0,   207,    43,     0,    44,    45,     0,
      46,     0,     0,     0,     0,    47,     0,     0,     0,     0,
       0,     0,     0,     0,   208,     0,     0,     0,     0,     0,
       0,    48,     0,   209,     0,   210,   211,    49,   212,   213,
       0,     0,   214,     0,     0,     0,   215,     0,   216,     0,
       0,     0,     0,     0,   217,     0,    50,     0,    51,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    52,     0,    53,   218,   219,     0,     0,     0,   220,
      54,     0,     0,    55,    56,     0,     0,   221,     0,     0,
       0,   222,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   223,    57,   224,     0,     0,     0,     0,
       0,     0,   225,    58,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   226,     0,
     227,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   228,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   229,     0,   230,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   231,     0,
       0,     0,     0,     0,     0,     0,   232,     0,     0,     0,
       0,     0,   233,     0,   234,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   235
};

static const yytype_int16 yycheck[] =
{
       3,    56,   559,   828,  1076,  1077,  1078,  1748,    11,   513,
    1991,  1237,  1993,    16,   823,   824,    37,  1762,   322,   523,
       5,     4,    16,     4,     4,  1088,     5,     4,    28,  1488,
       0,     3,     4,     5,    37,     4,     3,     4,    28,     5,
    1785,     3,     4,    46,     4,     4,     4,     5,    16,     3,
       4,    27,    55,    18,     5,    58,    34,    61,    61,    20,
       5,     5,    65,     5,     5,    68,    64,   149,     3,     4,
      73,    74,   145,    16,    77,   168,    38,    80,    81,     4,
       5,    84,  1395,  1155,    87,    88,  1399,    95,    91,    21,
       4,    94,    12,   145,    97,    21,    27,  2960,     3,     4,
       3,     4,   220,    38,    18,     5,   127,    16,     3,     4,
     113,   114,   115,   116,   117,   118,  1429,  1430,  1431,   192,
     328,     5,    53,     3,     4,    56,    26,    24,    25,    29,
    1195,   134,    72,  1198,     3,     4,     4,    68,   260,     4,
      21,   186,   108,    95,     4,   155,   122,    72,    35,   155,
     116,   163,     3,     4,  1219,   155,     3,     4,   280,     4,
       5,    15,    93,    43,    66,   155,   169,   147,  3160,   181,
     178,    96,    95,    16,   132,    34,     4,   295,   102,   200,
     111,   202,    47,   204,   205,    50,   148,   260,    50,   247,
      11,   201,   195,   136,   215,   201,    43,   200,   122,     3,
       4,    62,   284,     4,    89,   298,   187,   132,   260,   106,
      70,   232,   188,   148,   173,   174,  2438,   137,   132,    84,
    3212,     4,   266,   123,  3087,   156,   178,    92,   172,    34,
       5,    21,   157,  2455,  2456,  2457,  3099,    58,  2460,   139,
    2462,  2463,   122,   226,  2466,  2467,  2468,   251,   191,  2471,
    2472,   234,   235,   326,  2476,   178,  2478,  2479,    79,  2481,
     305,     3,     4,   222,   107,   133,     4,   132,   233,   150,
      21,    72,   275,   231,   326,   122,   326,   219,   219,     5,
     180,    13,   240,   241,   261,   146,   289,   132,   109,    72,
     214,  1194,   275,   348,   352,   160,   216,     4,   274,   242,
      66,    66,  1127,    66,   132,    21,   231,   310,   311,   270,
     131,   262,   310,     4,   135,   240,   241,   231,   221,   233,
     341,   226,     4,   326,   283,   328,   240,   241,     5,   150,
     298,   132,     4,   242,    66,   338,   339,   237,   341,   342,
     285,   344,   274,   343,    66,   214,   324,   291,   274,   132,
     326,   354,   211,   343,   219,   255,     5,   322,   328,   339,
     864,   330,   339,   214,   367,   368,   231,   352,   310,   310,
     330,  2593,   339,   352,  2596,   240,   241,   339,   359,  2601,
     352,    72,   348,  2605,   342,   339,   231,   252,   391,   254,
     348,   394,   395,   274,   397,   240,   241,   340,   401,   402,
     261,   359,  2624,   231,   339,   399,   211,   351,   322,   412,
     413,   394,   240,   241,   298,   276,   419,   342,   283,     4,
      66,   424,   425,   348,   326,   132,   307,   731,   342,   432,
     231,   340,   332,   436,   339,   393,   339,  1262,   323,   240,
     241,   132,   400,   401,   339,   329,  1518,     4,   231,    26,
     312,   353,   455,   456,  1526,  1280,   260,   240,   241,   462,
     463,   464,   465,   466,   467,   324,   469,   139,   393,   472,
     473,   402,   214,   398,    21,   400,   401,   342,   220,   393,
    1706,   350,   220,  2228,   274,   217,   400,   401,    43,   350,
     390,   512,   495,   219,   359,   172,   499,   342,  2720,   350,
      27,   504,   505,   506,   507,   508,   509,  1316,   511,  1735,
     513,   514,   515,  1972,   342,    72,    13,    14,   339,   324,
     523,   524,  2267,   274,   231,   267,   395,   396,   393,  1033,
     131,  2753,  1758,   240,   241,   400,   401,    16,   220,  1348,
     231,   342,   113,     5,   395,   396,   123,   132,   393,   240,
     241,     3,     4,   295,    42,   400,   401,    69,   274,   342,
     326,   326,   139,   326,   236,   393,   106,   122,    55,    66,
     219,   303,   400,   401,    72,   132,  1080,    72,  1891,    96,
     583,   584,   314,   220,     3,     4,   607,   353,   353,    95,
     353,    43,   393,     4,    27,   122,   192,   279,   601,   400,
     401,    27,     4,   115,   326,   287,  1671,     4,   350,  1674,
     393,    43,     3,     4,   291,    66,  2838,   400,   401,    38,
     352,   108,     4,   330,    43,   226,     3,     4,   683,    33,
     266,   353,   119,     5,   637,   342,  2858,    47,     3,     4,
     661,    66,    32,   214,  2866,    69,   231,  2869,  2870,   144,
     287,   342,    43,   395,   396,   240,   241,    66,     3,     4,
     237,   188,     3,     4,   260,   152,   221,    19,    70,     0,
     122,   309,   178,    64,   231,     3,     4,   680,   255,    61,
     326,   176,   133,   240,   241,    95,   393,    91,    66,   122,
     122,   115,    44,   400,   401,    47,   122,   101,    70,     5,
       4,   180,   393,   122,   108,     4,     5,   353,   133,   400,
     401,   173,   174,   103,     4,   770,    61,     5,     3,     4,
     217,   218,    95,   778,   133,     5,   729,   274,    32,   148,
     218,   122,  1635,    85,   789,  2716,   739,   322,   793,   335,
      92,     5,   797,  1568,  1647,    33,    95,   274,     4,   304,
     805,   103,   104,   178,  1579,   133,     4,   342,   110,   271,
     300,    39,    43,    11,    14,    15,  1669,  1670,    66,   221,
       5,    27,    22,    51,   269,    66,   288,   289,    13,    14,
      30,    61,  3004,     5,    40,   342,   298,   139,    38,   221,
       5,    71,     4,     4,   184,    36,   200,    53,    15,   326,
     803,    16,   221,  3025,    82,   178,   303,   159,   393,   219,
      60,    67,    68,    13,    14,   400,   401,   314,   315,   822,
     397,   283,   825,   129,    66,   177,   178,   260,    78,   178,
     221,    66,   184,   328,   260,   133,   393,     3,     4,    13,
      14,   122,   133,   400,   401,   848,   394,   271,    66,   253,
     853,   854,   855,   856,   341,   352,   859,   209,   861,     4,
     863,   864,   865,   314,   288,   289,    66,   173,   174,   251,
    1374,    16,   304,     5,    66,   173,   174,   118,   182,   391,
     392,    13,    14,   260,    96,   226,   290,    66,    66,   314,
     168,   133,    66,  3115,  3116,   260,  3118,   287,  3120,  3121,
       5,   956,  3124,   293,   256,   314,   251,     5,    13,    14,
     238,     4,     4,   219,    66,   133,    27,     3,     4,   323,
     339,   133,  1994,    33,   174,   175,   176,   177,   178,   179,
     180,   181,   182,   183,    66,   213,   314,   940,    66,   942,
     221,   133,   333,   247,   947,   948,     4,   950,   951,   952,
     953,   954,  2015,   238,   133,   133,    49,     3,     4,    52,
     312,    66,  1203,    43,  3186,   968,   969,   391,   392,  1210,
     274,   251,   975,   976,   326,     5,   232,   283,    13,    72,
    2206,   133,   217,   218,    86,   283,    43,   243,   244,   245,
     246,   232,    72,   996,   997,   998,   999,  1000,    91,  1002,
      86,  1004,  1005,    61,   310,   133,    66,   359,   225,     5,
    2236,   122,   221,  3235,   292,   108,   314,   217,   218,  1523,
       5,   114,    66,   314,   302,  1028,  1029,  1030,   108,  1032,
    1033,  1034,    66,  1036,  2099,     4,   116,  1058,   129,  2265,
    1849,   291,   122,   217,   218,  2358,  2359,  2360,  2361,  2362,
    2363,  2364,  2365,  2366,     4,  1058,  2121,  1060,   308,   309,
      72,    66,   116,   328,   144,   122,  2131,    30,   303,  2134,
    1073,   116,   314,   133,   167,   353,  2141,  1080,  1081,   314,
     315,   192,   338,  1086,   319,   217,   218,    49,   168,   133,
     340,  2156,    66,    43,  2159,   197,   314,   190,   193,   133,
    1103,    66,  2167,   303,  1107,  2170,   186,    91,    70,   155,
      72,   197,   217,   218,   314,   315,   178,   352,  1121,  1122,
    1123,     0,   314,   232,   108,     4,  1129,    69,   133,   303,
      35,  1134,     3,     4,    49,   314,   314,   387,   388,   389,
     314,   315,   392,   178,   224,   156,  1149,   225,   210,   260,
    1205,  1204,   352,     3,     4,   201,    72,    72,  1211,   133,
       4,     5,   314,     5,   221,  1168,    27,    97,   133,  2395,
     224,   303,   122,   115,    89,   210,    20,    32,   352,   224,
       3,     4,   314,   315,   434,   287,   314,   319,    96,   269,
      22,   154,    78,   251,    15,     3,     4,   139,   303,    70,
     168,   287,   280,     5,   326,   285,   169,    72,  2111,   314,
     315,    13,    14,   306,   319,   267,  2119,  2120,   298,   127,
     352,    65,    54,   173,   174,    57,  2129,  2130,    72,    13,
      14,   285,   156,    48,    97,   198,  2139,  2140,   327,   202,
     285,     3,     4,   336,   337,   323,   208,   352,    72,    64,
     330,  2154,  2155,    61,   314,  1258,   349,   101,    90,    90,
     353,   122,  2165,  2166,    66,   345,  2338,   347,   348,  2172,
     314,   221,   222,    80,    89,   190,  1279,     3,     4,  2182,
     314,   125,    66,   392,    33,   253,  1289,     5,   138,   121,
     301,   400,   124,   402,   109,     4,  3037,     4,   309,    61,
     144,   264,    59,  1306,   212,  1308,    32,   193,   388,   314,
    1313,  1314,  1315,   275,   129,   138,     5,   161,   133,     4,
    1323,   229,     4,  1326,   168,  1328,     5,   182,     5,   271,
     298,   192,   176,   283,    13,    14,     4,    13,    14,   170,
     314,    98,  1345,    49,  1347,   308,   288,   289,     5,   314,
     165,   166,  1355,  1356,   317,   318,     5,    13,    14,    13,
      14,     3,     4,     4,   326,  2437,    72,  1370,  1371,   154,
       5,  1374,  1375,  1376,     5,   337,   344,   301,  3030,  1382,
       5,  1384,     5,    89,  1387,   309,  1389,    66,     5,  2461,
      66,   299,   247,     4,   238,   281,     4,  3049,     4,   260,
    1455,   158,     3,     4,     4,     5,   292,     4,   193,     5,
      66,     4,    66,   228,   106,   217,   218,   202,   262,   274,
    2646,   133,   337,   267,   239,   269,  2652,   258,   259,     5,
     262,  2657,  1435,   217,   218,     3,     4,  1440,   353,     4,
     348,  1444,   273,  1446,  1447,     4,  1467,     4,  1451,   391,
     392,   359,     4,   297,   298,    45,    46,     3,     4,     3,
       4,     4,   306,    64,  1467,   297,  1469,    11,  1471,  1472,
    1473,  1474,  2537,   723,  1477,  1478,     5,  1480,  1481,     4,
    1483,  2546,  1485,   226,   328,  1488,     4,     3,     4,   320,
    2555,   741,     4,   214,   309,   310,   138,     4,  1501,   220,
     641,   303,   208,   644,   645,  1508,     4,  1528,     4,  1512,
    1513,  1514,   314,   315,     3,     4,    37,   319,    64,   303,
    1523,  1524,     4,     5,  1527,  1546,   283,    16,     4,     5,
     314,   315,  1535,     4,  1537,     4,    90,  1540,   217,   218,
       4,   217,   218,     4,   388,     4,   267,  3199,    64,     4,
     352,     3,     4,    10,  3206,     3,     4,     5,     5,    11,
    2632,   217,   218,   217,   218,     3,     4,     8,   352,   275,
       8,     9,    10,   388,   295,     3,     4,   827,     6,     7,
       3,     4,   832,     5,  1587,   309,  1589,     4,     5,  1592,
    1593,   394,  1595,    30,  1597,   193,   117,     4,  2501,     4,
    1603,     4,     5,  2675,  1607,   195,   196,   202,  2511,  2512,
    2682,   193,  3264,  1616,  3266,     4,   170,     4,     5,  2522,
     326,   142,   143,     4,   303,   501,   502,   303,  2531,   350,
     151,   337,  2535,  2536,    58,   314,   315,   227,   314,   315,
     319,  2544,  2545,     3,     4,     5,   225,   303,   225,   303,
    2553,  2554,     5,  2879,   175,    79,  2559,     5,   314,   315,
     314,   315,  1184,  1185,   185,     4,  2569,  2570,     4,  2895,
     225,    22,    96,   352,  2900,   396,   352,  2580,   215,  2582,
    2752,  1702,  2754,   215,  2756,   109,    72,  2759,    72,  2761,
      72,   941,  2875,   260,     5,  2878,   352,  2880,   352,   261,
    1703,  1704,  1705,    54,   258,   259,    57,   131,     5,    60,
       4,   135,    39,  2896,  2897,     4,     4,   154,     4,   273,
       4,   225,  1725,     5,    51,     4,   150,  1730,    49,    95,
      95,    52,   169,  2916,     3,     4,     5,     6,     7,    90,
       3,     4,     5,     6,     7,     3,     4,     5,     6,     7,
      95,    72,     5,  1756,  1757,    82,     3,     4,     5,     5,
      95,   198,  1012,     5,  1767,   202,   320,     4,     4,  1772,
     121,     5,     5,   124,     5,   199,  1779,     5,     4,   320,
    2284,     5,     3,     4,   108,     4,     4,   108,     5,    16,
       4,  1794,     4,   114,    16,     4,     4,  1800,    19,   106,
       5,  1804,     5,  1806,  1807,    95,  1809,  1810,  1811,     4,
    1813,     5,    95,  1816,  1817,  1818,     5,  1820,  1821,  1822,
    1823,  1824,  1825,  1826,  1827,    95,     5,   264,  1831,  1832,
    1833,  1834,     4,    95,     5,     5,     4,     4,  1841,  1842,
    2344,   168,  1845,  1846,  1847,     5,   167,     5,  1851,  1852,
    2922,     4,     4,   343,     5,     5,     5,    70,     4,     4,
     178,  1864,  1865,    11,  1867,  1868,     5,    11,     4,  2772,
       4,   308,  2775,     4,     4,  2778,     5,     5,     4,     4,
     317,   318,     4,   187,     5,  2788,   213,     4,     4,   110,
       5,     5,     5,     4,  2797,     4,    37,   178,     5,     4,
    2404,    41,   320,  2806,    41,   297,   297,   322,     5,   330,
    2813,   262,     4,     4,     4,   311,     5,     5,   408,     5,
       5,  2824,     4,     4,   274,     5,     5,  2830,     5,     5,
    1951,   311,     5,     5,     5,     4,  1939,     4,  1941,  1942,
       5,     5,     5,  1946,     5,     5,   297,     5,  1951,  1952,
       4,  1954,  1955,  1956,     4,  1958,  1959,   178,  1961,     5,
    1963,  1964,     5,  1966,  1967,   292,  1969,    66,  1971,  1972,
    3196,     4,    13,     5,     5,   302,     5,   328,     5,     5,
       5,  1984,     5,   274,   116,   306,   127,   274,     5,  1992,
       4,    43,   116,   116,  1997,  1998,   274,   274,   325,   274,
    2003,     5,   242,    43,   280,     5,  2027,   334,     4,  2012,
     242,     5,     5,   242,     4,   336,   337,    72,  2039,   242,
       4,    60,  2043,     4,   122,     5,   353,     5,   349,     5,
     129,     5,   353,    88,   133,   256,  1286,     5,     4,   122,
       4,     4,    97,     5,     5,     5,  2049,     5,     5,     4,
     192,     5,     5,   108,     4,    11,     5,     5,   199,     4,
     201,   202,  2965,   204,   205,     5,     5,    11,     4,  2972,
       4,     4,  2075,  2076,   173,   174,     5,  2080,  2981,   178,
       5,     5,     5,  2086,     5,     4,     4,  2990,     4,   144,
       4,   581,     5,  2996,  1344,     4,   237,  3000,   588,     0,
       5,   591,     4,   285,     4,   274,   596,   225,  1358,   274,
     600,   274,   274,   168,     4,   256,   257,   274,   274,   238,
     219,   262,   260,     4,     4,   266,  2630,  2631,     5,     4,
    2634,  2635,     5,     5,  2638,  2639,     5,   311,   359,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,     5,     5,     5,   224,
       4,     4,    13,     5,     4,     4,     4,   352,     5,   278,
       5,     5,     5,     5,   283,     5,   327,     5,     4,   330,
     274,     4,   356,     4,  2698,   685,   274,   356,  2201,  2202,
     341,  2204,     4,     4,   274,     4,     4,     4,     4,   356,
       5,   310,     5,   356,   269,   314,     5,     5,   260,     4,
     102,     5,   260,   364,   260,   260,   260,     4,   327,     4,
     260,     5,     4,     4,  2237,  2238,  2239,  2240,  2241,  2242,
    2243,  2244,  2245,   298,  3069,  1495,  1496,     5,     5,     5,
       5,     4,   311,     5,     5,     4,   352,     5,  2261,     5,
    2263,     4,   311,     5,     5,     5,     4,   311,     5,     4,
     403,     5,     5,     4,  3222,     5,     5,     4,     4,     4,
    2283,  2284,     5,     5,     4,     4,  2289,     5,     5,     4,
     345,     5,   347,     5,     4,    11,     5,  2300,  2301,  2302,
    2303,  2304,  2305,  2306,  2307,  2308,  2309,     4,     4,  2312,
    2313,  2314,  2315,  2316,  2317,  2318,  2319,     5,  2321,  2322,
    2323,     5,  2325,  2326,     4,  2328,     4,  2330,  2331,  2332,
       4,     4,     4,    72,    73,    74,     5,  3162,     5,     5,
       5,  2344,  2345,     5,     4,   352,     5,     5,   489,     5,
       5,     4,     4,   440,     5,     5,     4,   328,     5,  2863,
      99,     5,   503,     5,  2868,     4,     4,  3086,     5,     5,
     860,   512,     5,   112,     5,     4,     4,   867,     5,     5,
       5,     5,     4,     4,   403,     5,     5,     5,     5,   128,
       4,     4,     4,  2396,     5,  2398,     5,  2400,     5,  2402,
       5,  2404,  2405,     4,  2407,     5,  2910,     4,     4,  2412,
    2413,     4,  2415,  2416,     4,  2418,     5,  2420,     5,     5,
       5,     5,     5,   162,  2445,     5,     4,     4,   403,     5,
    2433,     4,  2435,   172,     4,     4,  2439,     5,     5,  2442,
       4,   328,     5,     5,     4,   586,   587,     4,  1698,     5,
       5,     5,     4,     4,     4,   194,     4,     4,   599,     4,
     403,     5,     5,   604,   203,     5,  2487,     5,     5,     5,
       4,     4,   613,     5,     4,     4,     4,  1727,     4,   500,
       5,     5,  1732,  1733,   223,     5,  2489,     4,     4,  2890,
       5,     5,     5,     5,     4,     4,   403,     5,     5,     5,
       5,     4,     4,  3067,     5,     4,     4,     4,     4,     4,
     249,  1761,     4,     4,     4,     4,     4,     4,   403,     5,
       5,     4,  3162,     5,  1774,  1015,     5,     4,     4,     4,
       4,     4,     4,  1783,  1784,  1025,  2591,     5,     4,   403,
       5,     4,   403,     5,     5,  1795,  2881,     5,     4,     4,
       4,     4,   291,     4,     4,     4,     4,   296,     4,     4,
     403,     5,   703,   704,   705,     4,   707,     5,  2903,     5,
       4,     4,  2907,     4,   313,     4,     4,   316,  2913,     4,
       4,     4,     4,     4,  1074,  1075,     5,     5,     4,  1079,
       4,     4,  1082,     5,  2597,     5,     5,     5,     4,     4,
       4,   903,     5,     4,  1094,     5,  2609,  2610,  2611,  2612,
    2613,  2614,  2615,  2616,  2617,  2618,  2619,  3174,  3175,     5,
       4,     4,  2625,     4,     4,     4,     4,  2630,  2631,     4,
       4,  2634,  2635,     5,     4,  2638,  2639,  2640,  2641,  2642,
    2643,  2644,  2645,     5,  2647,  2648,  2649,     5,     4,     4,
    2653,  2654,  2655,  2656,     5,  2658,  2659,     5,  2661,  2662,
    2663,     5,  2665,  2666,     5,  2668,     4,     4,  2671,  2672,
       5,     5,     5,   100,     4,  3158,     5,     5,     5,    -1,
      -1,   108,    -1,    -1,    -1,   826,    -1,    -1,    -1,   116,
      -1,    -1,  2695,  3028,  3029,  2698,  2699,  3032,    -1,  3034,
    2703,    -1,    -1,    -1,    -1,  2708,  2709,   134,  2711,    -1,
      -1,    -1,  3047,  3048,   141,    -1,    -1,    -1,  3053,  3054,
      -1,  3056,    -1,    -1,    -1,  3060,    -1,    -1,    -1,    -1,
    3065,  3066,    -1,    -1,    -1,    22,    -1,    -1,    -1,    -1,
      27,   168,    -1,    -1,    -1,  1235,    -1,    -1,    -1,    -1,
      -1,    -1,   179,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2767,    -1,    53,    54,    -1,    56,
      57,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3126,    -1,    -1,  3129,    82,    83,   224,    -1,  3134,
      -1,    -1,    -1,    90,    -1,   232,    93,    -1,    -1,    -1,
      -1,  3146,    -1,    -1,  3149,    -1,    -1,    -1,  3153,    -1,
      -1,    -1,    -1,    -1,   111,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   120,   121,    -1,    -1,   124,    -1,  2842,
      -1,    -1,    -1,  2846,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2856,  2857,    -1,    -1,    -1,   285,  2862,
    2863,    -1,    -1,    -1,  2867,  2868,    -1,    -1,    -1,   156,
    2873,   298,    -1,  2876,  2877,    -1,  1017,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   316,
    1031,     4,    -1,    -1,  3229,  2898,  2899,    -1,  3233,  2902,
      -1,  2904,  2905,  2906,    -1,  2908,    19,  2910,  2911,    -1,
     197,    -1,  2915,    -1,    -1,    -1,    -1,    -1,  3253,    -1,
      -1,    -1,    -1,    -1,    -1,  2928,    -1,    -1,    -1,    -1,
      43,  1072,  3267,    -1,    -1,  3270,  3271,  2940,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    61,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2961,    -1,
      -1,    -1,    -1,  1453,    -1,  2215,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,
      -1,   268,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,    -1,   286,
    3003,    -1,    -1,    -1,    -1,  3008,    -1,  3010,    -1,  1499,
     297,  1177,  1178,  3016,    -1,  1505,  2266,    -1,    -1,   132,
      -1,    -1,  1163,    -1,    -1,    -1,  1516,    -1,  3031,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   329,   330,    -1,    -1,    -1,  3050,    -1,    -1,
      -1,    -1,  1218,    -1,  3057,    -1,    -1,    -1,  3113,    -1,
      -1,    -1,    -1,    -1,    -1,   178,    -1,   354,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  3086,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   221,    -1,
      -1,    -1,    -1,    -1,  3117,   402,    -1,    -1,   231,  3122,
    1261,    -1,  3125,    -1,    -1,    -1,    -1,   240,   241,  3132,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   251,    -1,
    3143,    -1,    -1,   256,    -1,  3148,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    3191,  3174,  3175,    -1,    -1,    -1,  1317,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1327,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3200,    -1,    -1,
      -1,  3204,    -1,  3224,  3207,    -1,  3227,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  3218,  3219,  3220,  3221,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3230,    -1,   342,
      -1,  3234,    -1,    -1,    -1,    -1,    -1,    -1,  3241,    -1,
    3243,    -1,    -1,    -1,    -1,   358,   359,   360,   361,   362,
     363,   364,   365,   366,   367,   368,   369,   370,   371,   372,
     373,   374,   375,   376,   377,   378,   379,   380,   381,   382,
     383,   384,   385,   386,    -1,    -1,    -1,    60,    -1,    -1,
     393,    -1,    -1,  1773,    -1,    -1,    -1,   400,   401,    72,
      -1,     4,     5,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    20,  1449,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   100,   101,    -1,
      -1,    -1,    -1,    -1,    -1,   108,  1467,    -1,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1837,    -1,    -1,
      -1,   134,    65,  1843,    -1,     3,     4,  1498,   141,    72,
      -1,   144,    -1,    -1,    -1,  1506,    -1,    -1,    81,    -1,
      83,    19,    -1,    -1,    -1,    88,  1517,    -1,    91,    -1,
      -1,    -1,    -1,    -1,    97,   168,    -1,    -1,   101,    -1,
       3,     4,    -1,  1534,    42,   108,   179,    -1,    -1,    -1,
      -1,    -1,    -1,   116,    -1,  1546,    19,    -1,    -1,    -1,
    1551,    -1,   125,    61,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2676,    -1,    -1,    -1,
      -1,   144,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   224,    -1,    -1,    -1,    -1,    -1,    -1,    61,   232,
      -1,  1617,  1618,  1619,    -1,   168,    -1,    -1,  1948,  1625,
    1626,  1627,   110,  1953,    -1,    -1,  1632,    -1,    -1,    -1,
    1636,  1637,  1638,   186,    -1,  1641,  1642,    -1,  1644,  1645,
      -1,    -1,    -1,    -1,    -1,    -1,   199,   200,    -1,    -1,
      -1,  1981,    -1,    -1,    -1,    -1,    -1,   110,    -1,  1989,
      -1,    -1,   285,    -1,    -1,  1995,    -1,    -1,    -1,    -1,
      -1,   224,  1678,  1679,    -1,   298,  1682,  1683,    -1,    -1,
    1686,    -1,    -1,  1689,    -1,    -1,    -1,    -1,    -1,    -1,
     178,    -1,  2022,   316,    -1,    -1,    -1,    -1,    -1,  2029,
     253,    -1,    -1,    -1,    -1,   328,    -1,   330,    -1,    -1,
      -1,    -1,    -1,    -1,   267,    -1,   269,    -1,    -1,    -1,
      -1,  1702,    -1,    -1,    -1,   178,    -1,    -1,    -1,    -1,
      -1,    -1,   285,   221,    -1,    -1,    -1,   290,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   298,    -1,    -1,    -1,    -1,
    1731,    -1,    -1,   306,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   251,    -1,   388,    -1,    -1,   256,    -1,
      -1,    -1,    -1,    -1,    -1,   328,    -1,    -1,    -1,   267,
      -1,    -1,  1763,    -1,    -1,  1766,    -1,    -1,    -1,    -1,
    1771,   344,   345,    -1,   347,    -1,  1777,  1778,   251,    -1,
      -1,    -1,    -1,   256,    -1,  1786,    -1,    -1,    -1,    -1,
      -1,    -1,  1793,    19,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2917,    -1,    -1,
      -1,  2921,    -1,    -1,    -1,   388,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    15,    -1,    -1,    -1,
      -1,   339,    -1,    -1,    23,  1836,    -1,    -1,    64,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1848,  2198,    -1,
      -1,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,    -1,
      -1,  2231,    -1,    -1,   110,    -1,   359,   360,   361,   362,
     363,   364,   365,   366,   367,   368,   369,   370,   371,   372,
     373,   374,   375,   376,   377,   378,   379,   380,   381,   382,
     383,   384,   385,   386,    -1,    -1,     4,    -1,  2268,  2269,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    19,  2282,    -1,    -1,  3045,    -1,  2287,  2288,    -1,
      -1,    -1,    -1,  2293,  2294,    -1,    -1,    -1,    -1,    -1,
    1951,    -1,   178,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  3073,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    61,    -1,    -1,    -1,  1978,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2337,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1996,    -1,    -1,  2348,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2009,    -1,
    2011,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2021,    -1,   110,  2024,  2025,  2026,  2027,  2028,    -1,  2030,
     256,    -1,    -1,  2034,    -1,    -1,    -1,    -1,  2039,  2040,
    2041,  2042,  2043,  2044,    -1,    -1,  2047,  2048,    -1,    -1,
      -1,  2401,  2053,  2054,  2055,  2056,   183,    -1,  2059,  2060,
      -1,    -1,    -1,    -1,  2090,  2066,  2067,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2425,    -1,    -1,    -1,  2105,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,  2115,
     178,   280,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2453,  3214,    -1,    -1,   333,  2458,    -1,
      -1,    -1,    -1,    -1,  2464,    -1,    -1,    -1,    -1,  2469,
      -1,    -1,    -1,  2473,    -1,  2475,    -1,  2477,    -1,    -1,
    2480,    -1,  2482,   359,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,  2187,    -1,   251,    -1,    -1,    -1,  2193,   256,    -1,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,    -1,  2200,
      -1,    -1,  2203,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2214,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2230,
      -1,    -1,   359,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
     387,  2262,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,    -1,
      -1,    -1,    -1,    -1,    -1,    19,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2667,    -1,    33,
      -1,    -1,    -1,    -1,    -1,  2326,    -1,    -1,    -1,    -1,
      -1,    -1,     4,  2683,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    19,  2349,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    71,    72,    -1,
      -1,    -1,    -1,    77,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2728,    -1,
      -1,    -1,    -1,    -1,    -1,  2735,   100,   101,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   110,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2762,    -1,  2764,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2429,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,    -1,
      -1,    -1,    -1,    -1,  2445,    -1,    -1,    -1,    -1,    -1,
      -1,  2452,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   178,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2498,  2474,  2500,    -1,    -1,    -1,    -1,   193,
      -1,    -1,  2483,    -1,    -1,  2835,  2487,    -1,    -1,    -1,
      -1,  2841,    -1,    -1,    -1,  2845,    -1,    -1,    -1,   213,
      -1,    -1,    -1,    -1,    -1,    -1,   178,    -1,    -1,    -1,
      -1,  2861,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2560,  2561,  2562,  2563,  2564,    -1,
    2566,  2567,   256,    -1,    -1,  2571,  2572,  2573,  2574,  2575,
      -1,  2577,  2578,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2588,    -1,  2590,    -1,    -1,    -1,    -1,  2919,
    2920,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   256,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2595,    -1,    -1,  2598,   312,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2607,    -1,    -1,   323,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2623,    -1,    -1,  2626,    -1,    -1,    -1,    -1,
      -1,    -1,  2633,    -1,    -1,  2636,  2637,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   359,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,    -1,   388,    -1,  2677,  2678,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  3036,   359,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2733,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2771,    -1,    -1,    -1,    -1,
      -1,    17,    -1,    19,  2780,  2781,  2782,  2783,  2784,    -1,
    2786,  2787,    -1,  2789,  2790,  2791,  2792,  2793,    -1,  2795,
    2796,    -1,  2798,  2799,  2800,  2801,  2802,    -1,  2804,  2805,
      -1,  2807,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2817,  2818,    -1,    -1,    -1,    -1,    63,    -1,    -1,
      -1,    -1,  2828,    -1,  3154,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3178,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2837,    -1,    -1,    -1,
     178,    -1,    -1,    -1,   110,   183,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     126,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2871,    -1,    -1,    -1,    -1,  3225,    -1,    -1,    -1,    -1,
      -1,  2882,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  3246,    -1,    -1,  3249,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   178,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   198,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2945,    -1,    -1,    -1,  2949,  2975,
      -1,    -1,    -1,   219,    -1,    -1,    -1,    -1,  2984,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2993,    -1,  2995,
      -1,    -1,    -1,  2999,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     256,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  3006,  3007,    -1,  3009,    -1,
      -1,    -1,    -1,  3014,  3015,    -1,    -1,    -1,    -1,    -1,
    3021,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3058,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   333,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3103,    -1,  3105,
      -1,  3107,    -1,    -1,  3110,    -1,  3112,    -1,    20,    21,
      22,    -1,  3093,   359,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,    53,    54,    -1,    -1,    57,    -1,    -1,    60,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    68,    -1,    -1,    -1,
      72,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      82,    83,    -1,    -1,    -1,    -1,    -1,    -1,    90,    91,
      19,    -1,    20,    21,    22,    -1,    -1,    -1,    -1,   101,
      -1,    -1,    -1,    -1,    -1,    -1,   108,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,   121,
    3191,    -1,   124,    19,    -1,    53,    54,    -1,    -1,    57,
      -1,    -1,    61,    -1,    -1,    -1,    64,    -1,    -1,  3210,
      68,    -1,   144,    -1,    72,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    19,  3224,    82,    83,  3227,    -1,    -1,    -1,
      -1,    -1,    90,    -1,    -1,    61,   168,    -1,    -1,    -1,
      -1,    -1,    -1,   101,    -1,    -1,    -1,    -1,    -1,    -1,
      19,   110,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   120,   121,    61,   197,   124,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   110,    -1,   144,    -1,    -1,    -1,
      -1,    19,   224,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     168,    -1,    -1,   110,    -1,    -1,    -1,    -1,    -1,   178,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   260,    -1,
     262,    -1,    -1,   102,    -1,    -1,   268,   269,    -1,   197,
      -1,   110,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   207,
      -1,    -1,   178,   285,   286,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   297,   298,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   178,   110,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   251,    -1,    -1,    -1,   328,   256,   330,    -1,
      -1,    -1,   260,    -1,   262,    -1,    -1,    -1,    -1,   178,
     268,   269,    -1,   345,    -1,   347,    -1,    -1,    -1,    -1,
      -1,    -1,   354,    -1,    -1,   251,    -1,    -1,   286,    -1,
     256,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     298,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     178,    -1,    -1,    -1,    -1,    -1,   388,    -1,    -1,   256,
      -1,    -1,   321,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     328,    -1,   330,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   343,    -1,   256,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   354,    -1,    -1,    -1,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,   256,    -1,
     388,    -1,    -1,   359,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,    -1,   359,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,    44,
      -1,    -1,    47,    -1,    -1,    50,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    64,
      -1,    -1,    -1,    -1,    -1,    70,    71,    -1,    -1,    -1,
      75,    76,    77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    -1,    -1,    -1,    -1,    -1,    92,    -1,    94,
      95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   104,
     105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   130,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   153,    -1,
      -1,    -1,    -1,    -1,   159,    -1,    -1,    -1,   163,    -1,
      -1,    -1,   167,   168,    -1,    -1,    -1,    -1,   173,   174,
      -1,    -1,   177,    -1,    -1,    -1,    -1,    -1,   183,    44,
      -1,    -1,    47,    -1,   189,    50,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   200,    -1,    -1,    -1,   204,
     205,   206,    -1,    -1,   209,   210,    71,    -1,    -1,    -1,
      75,    76,    77,    -1,    -1,    -1,    -1,   222,    -1,    -1,
      85,   226,    87,    -1,    -1,    -1,    -1,    92,    -1,    94,
      95,    96,    -1,    -1,    -1,    -1,    -1,   102,    -1,   104,
      -1,    -1,    -1,   248,    -1,   250,   251,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   263,    -1,
     265,    -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,    -1,
      -1,   276,    -1,    -1,   139,   280,    -1,   282,   283,    -1,
     285,    -1,    -1,    -1,    -1,   290,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   159,    -1,    -1,    -1,    -1,    -1,
      -1,   306,    -1,   168,    -1,   170,   171,   312,   173,   174,
      -1,    -1,   177,    -1,    -1,    -1,   181,    -1,   183,    -1,
      -1,    -1,    -1,    -1,   189,    -1,   331,    -1,   333,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   346,    -1,   348,   209,   210,    -1,    -1,    -1,   214,
     355,    -1,    -1,   358,   359,    -1,    -1,   222,    -1,    -1,
      -1,   226,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   248,   389,   250,    -1,    -1,    -1,    -1,
      -1,    -1,   257,   398,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   283,    -1,
     285,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   312,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   331,    -1,   333,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   343,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   351,    -1,    -1,    -1,
      -1,    -1,   357,    -1,   359,   359,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   398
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
     418,    97,    15,   225,   525,   416,   528,    72,    80,   531,
      33,   532,    47,    95,   219,   533,   168,   253,   298,   344,
     534,   416,    17,    63,   126,   198,   219,   333,   416,   535,
       5,     5,   172,   291,   351,   416,     4,     5,   172,   291,
     416,     4,     4,   220,   538,     5,     4,     4,   133,   406,
       4,    49,    52,    72,   108,   114,   167,   306,   336,   337,
     349,   353,    72,    73,    74,    99,   112,   128,   162,   172,
     194,   203,   223,   249,   291,   296,   313,   316,   420,     5,
       4,   406,   408,     5,     5,   173,   174,   283,   540,     5,
     219,   555,     5,   542,     5,   129,   173,   174,   219,   283,
     310,   543,   102,   122,   214,   559,     5,   554,     5,   219,
     310,   557,     5,   219,   310,   558,     5,   219,   556,     4,
       5,   408,   408,   406,   406,     5,     4,     5,    20,    65,
      72,    81,    83,    88,    91,    97,   101,   108,   116,   125,
     144,   168,   186,   199,   200,   224,   253,   267,   269,   285,
     290,   298,   306,   328,   344,   345,   347,   388,   563,   420,
       5,     4,   226,   234,   235,   275,   394,   419,   406,   416,
     406,   416,     5,   406,    43,   122,   406,   604,   408,   406,
     416,   418,   603,   406,   423,   406,     4,   417,    59,    98,
     158,   283,   608,     4,     4,   406,     4,   168,   298,   609,
       5,   416,     4,    43,   122,   406,   620,   406,   106,    66,
     133,   173,   174,   283,   314,   623,   133,   642,    66,   129,
     133,   173,   174,   178,   219,   278,   283,   310,   314,   327,
     624,   625,    66,   133,   314,   641,     5,    66,   133,   314,
     622,     4,    36,   118,   232,   613,    72,   408,   438,    72,
     408,   439,    72,   408,   440,    12,   137,   216,   612,   406,
      18,   233,   322,   408,   436,     4,   406,   260,   406,   441,
     406,    64,   310,     4,   406,   406,     4,   261,   339,   651,
       4,   330,   649,     4,   330,   650,     4,   423,   138,   406,
     654,   406,   406,     4,     5,   406,    11,   406,   406,   408,
     406,    32,   103,   184,   287,   293,   422,   422,     4,   226,
     406,   406,     4,     4,     4,   406,   406,   406,   406,   406,
     406,     4,   406,     4,   406,   406,     4,     4,     4,     4,
       4,     4,     4,     5,     5,   416,     4,     5,     5,    70,
     406,   406,   412,   414,   414,   416,   406,   406,   406,   406,
     406,   406,   406,   416,   418,   415,   406,   406,   415,   406,
       5,   309,   113,   214,   480,   394,   220,   287,   483,   193,
      86,   197,   287,   484,   155,   201,   464,   464,     4,   487,
       4,   489,    89,   323,   220,   295,   491,   202,   492,   193,
       4,   423,   406,   406,   416,   416,   423,   423,   423,   416,
     423,   406,   416,     4,   505,     4,   418,   503,   225,     4,
     187,   359,   504,   225,   416,     4,   147,   339,   507,     5,
       5,   477,     4,   225,   149,   284,   409,   406,     4,   511,
     511,   511,   511,     4,     5,    20,    65,    72,   101,   125,
     144,   161,   168,   176,   238,   262,   267,   269,   297,   298,
     306,   328,   388,   573,   418,   215,   215,    72,   521,    72,
     522,    72,   523,    18,   233,   322,   519,   260,   524,   406,
       5,   478,   261,   526,   417,   423,     5,   416,   416,   416,
     416,     4,     4,     4,   408,     4,     4,   225,   406,   420,
       5,   406,   408,     4,    13,    14,    66,   217,   218,   303,
     314,   315,   352,    95,    95,    95,     5,   417,     5,     5,
      13,    14,    66,   217,   218,   303,   314,   315,   319,   352,
      95,    95,   178,    95,   178,   178,   183,   417,   546,   551,
      95,   178,     5,   544,     4,     4,    13,    66,   217,   303,
     314,   352,     5,   417,     5,    13,   178,   210,   428,   417,
       5,     5,   417,     4,   406,   417,    20,    21,    22,    53,
      54,    57,    60,    68,    72,    82,    83,    90,    91,   101,
     108,   116,   120,   121,   124,   144,   168,   197,   224,   260,
     262,   268,   269,   285,   286,   297,   298,   328,   330,   345,
     347,   354,   388,    72,    88,    97,   108,   144,   168,   224,
     269,   298,   345,   347,   320,     4,    32,   182,   247,   274,
     566,     5,    69,   115,   271,   288,   289,   391,   392,   572,
     108,   564,     4,    16,   298,   570,    43,   122,   221,   571,
       4,     5,    16,   242,   340,   406,   298,   572,   580,   139,
     572,   581,    38,    43,   122,   148,   221,   339,   406,   582,
     416,   408,   100,   108,   116,   134,   141,   168,   179,   224,
     232,   285,   298,   316,   585,    43,   122,   221,     5,   298,
     329,   589,    16,   136,   191,   242,   340,   590,   330,   408,
     591,     5,   108,   116,   348,    16,    16,     4,   406,   406,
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
     577,    16,   107,   406,   322,   520,   406,     5,   424,     4,
       4,    61,   416,     4,     5,   537,   406,     5,     5,     5,
     428,   428,   186,   305,   426,     4,     4,     5,     5,   541,
     541,   541,     5,     5,   311,   311,     5,     5,     5,    16,
     180,   427,   427,   426,     4,     4,   426,     5,     5,   545,
       5,   552,     5,   553,   552,   553,   183,   387,   417,   549,
       5,   548,     5,   552,   553,     5,    13,    14,    66,   217,
     218,   303,   314,   315,   319,   352,     4,     4,     5,     5,
     428,   426,     4,     5,     5,     5,     5,     5,    13,     5,
       5,   423,    90,   170,   258,   259,   273,   320,   432,     6,
       7,   406,   411,   274,   274,   274,   116,    43,    72,   108,
     116,   122,   144,   168,   186,   224,   269,   285,   298,   330,
     345,   347,   348,   388,   565,   274,     5,    27,   122,   188,
     274,   326,    28,   155,   343,   116,    22,    54,    57,    90,
     121,   124,   262,   297,     4,    22,    54,    57,    60,    90,
     121,   124,   262,   297,   328,    43,   274,   274,   116,     5,
     242,    27,   122,   260,    38,   148,   339,   406,   156,   301,
     309,   260,   280,   416,   585,    43,   145,   260,   326,   280,
     242,     5,     5,   285,    27,   122,   260,     4,     5,     5,
     242,    38,   148,   339,   406,   585,   242,    60,   408,     4,
       4,   406,     5,   352,    22,    27,    53,    54,    56,    57,
      68,    82,    83,    90,    93,   111,   120,   121,   124,   156,
     197,   262,   268,   286,   297,   329,   330,   354,   402,   567,
       4,   406,   406,   406,   406,   406,   572,   416,     5,     4,
       5,   406,   406,   416,   406,   408,   406,   406,   572,     5,
       5,   406,   406,   408,     5,    16,     5,     5,   406,   406,
     415,   406,   406,     4,   406,   406,   122,   406,   406,   122,
       4,    45,    46,   195,   196,   227,   434,   434,    66,   133,
     314,   637,    66,   133,   314,   634,    66,   133,   314,   631,
     434,     5,    66,   133,   314,   628,    66,   133,   314,   639,
      66,   133,   314,   638,    66,   133,   314,   636,    66,   133,
     314,   635,     5,     5,    66,   133,   314,   630,     4,     5,
       5,     4,    66,   133,   314,   633,    66,   133,   314,   632,
       5,     5,     4,     5,     5,     4,   434,   434,   434,   406,
     406,   406,   406,   406,     4,   416,   406,   423,   417,     5,
       5,    11,   406,   416,   418,   406,    11,   406,   406,   406,
      64,   406,     4,   406,   406,     4,   406,   406,     5,   406,
       5,   406,   457,     5,     5,    50,   312,   465,     5,   408,
     408,   416,   423,     4,   406,     4,     4,     4,   423,   416,
     406,   406,   406,   406,   423,   416,   424,   415,   406,     4,
     424,   406,     4,   418,     5,    24,    25,   106,   425,     4,
     416,   406,   406,     4,   406,     5,    90,   170,   258,   259,
     273,   320,   416,   418,   274,   274,   274,    21,   274,   416,
     274,    27,   122,   188,   274,   326,    28,   155,   343,    21,
     274,   274,   274,    21,   274,    27,   122,   192,   260,   192,
     156,   301,   309,   260,   192,   260,   335,   585,   145,   192,
     260,   326,     4,   285,    27,   122,   192,   260,   585,   238,
      16,   399,   406,   406,   406,   406,   406,   406,   225,   406,
     406,    20,   270,   529,     4,     4,   406,   428,   428,   428,
       4,   428,   428,   428,    13,    14,    66,   217,   218,   303,
     314,   315,   352,   428,     5,   427,   428,   428,   428,   428,
     428,     4,   428,   428,     4,   427,    13,    14,    66,   217,
     218,   303,   314,   315,   352,     5,    13,    14,    66,   217,
     218,   303,   314,   315,   319,   352,    13,    14,    66,   217,
     218,   303,   314,   315,   352,     5,   547,     5,   550,     5,
       5,    13,    14,    66,   217,   218,   303,   314,   315,   319,
     352,     5,    13,    14,    66,   217,   218,   303,   314,   315,
     319,   352,   311,     5,     5,     5,   427,   427,   426,     4,
       4,   426,     5,     4,     4,   428,   428,     4,   428,   428,
       5,   428,    13,     5,   428,     5,     5,   408,   416,   418,
       5,   406,   406,     5,   406,     5,   411,   116,   224,   285,
     116,   224,   285,     5,   406,   408,     4,    27,    40,    53,
      67,    68,   232,   243,   244,   245,   246,   338,   429,     5,
     406,   416,   408,   408,     5,     5,   411,   274,   274,    21,
     274,    21,   274,   274,    21,   274,   356,   356,     4,     4,
       4,     4,   565,     4,     4,     4,   356,   356,     4,     5,
       4,   406,     5,   406,     5,   411,   408,   429,   416,   416,
     406,     5,    27,    53,    56,    68,    93,   111,   156,   402,
     430,     4,   416,   406,   423,   408,     5,   416,   416,   406,
     408,   408,   429,   416,   416,   406,   408,     5,   406,     5,
     406,   260,   260,   406,   406,   260,   406,   260,   406,   406,
       4,   568,   406,   260,   260,   406,   406,   406,   260,   406,
      61,   406,   406,   406,    61,   406,     5,   352,   406,   569,
     406,   406,   260,   406,   406,   406,   406,   416,   423,     5,
       4,     4,   406,   406,   423,   406,   406,   406,   416,   572,
     406,   406,     5,     4,   406,   406,   406,   406,     5,     5,
       4,     5,     5,     4,     5,     5,     4,   434,     5,     5,
       4,     5,     5,     4,     5,     5,     4,     5,     5,     4,
       5,     5,     4,     4,     4,     5,     5,     4,     4,     5,
       5,     4,     5,     5,     4,   406,   406,   406,   406,   423,
     406,   416,   418,   406,   423,   406,   406,   406,   406,   406,
       5,   406,   406,   406,     4,   406,   406,     5,   406,     5,
     406,   457,     4,     4,     4,   416,     4,   423,     4,   406,
     423,   154,   202,   421,   406,   421,   424,   423,   416,   406,
     406,     4,   406,   416,   416,   406,   409,     5,     5,     5,
       5,     5,   102,   416,   423,   416,   416,   416,   416,   418,
     416,   423,   416,   416,   416,   418,   416,   416,   416,   416,
     418,   416,   416,   416,   406,   416,   416,   416,   416,   416,
     416,   416,   416,   102,   406,   406,     4,   406,     5,   406,
     428,     5,     5,     5,   426,     4,     4,     5,     5,   428,
     427,     4,   428,     5,     5,     5,   427,   427,   426,     4,
       4,     5,   311,     5,     5,     5,   427,   427,   426,     4,
       4,   426,     5,     5,     5,     5,   427,   427,   426,     4,
       4,     5,    13,    14,    66,   217,   218,   303,   314,   315,
     352,    13,    14,    66,   217,   218,   303,   314,   315,   352,
      13,    14,    66,   217,   218,   303,   314,   315,   352,   311,
       5,     5,     5,   427,   427,   426,     4,     4,   426,     5,
     311,     5,     5,     5,   427,   427,   426,     4,     4,   426,
       5,   427,     4,     4,   427,     4,     4,   428,     5,   428,
       5,     5,   423,   416,   406,   406,   416,   406,     5,   411,
       5,   416,   408,   429,     5,   416,   423,     5,   411,   406,
     406,   406,   406,   406,   406,   406,   406,   406,     4,     4,
       5,     4,     4,   406,   416,   406,     5,   411,   408,   429,
     423,   423,   423,   406,   415,   423,   423,   406,   423,   423,
     406,   406,   406,   406,   406,   406,   406,   406,   406,   406,
     578,   586,   406,   406,   406,   406,   406,   406,   406,   406,
     352,   406,   406,   406,   352,   406,   406,   416,     5,   406,
     406,   406,   406,     4,     4,   423,   424,     5,     5,   415,
     406,     4,   423,   416,     4,   434,   434,   434,   434,   434,
     434,   434,   434,   434,   411,   406,   406,   406,   423,   406,
     415,   406,   406,    11,     5,     5,   406,   406,   406,   406,
       5,   406,     4,   406,     4,     4,     4,   423,     4,     4,
     416,   406,   406,   424,   425,   406,     5,   406,   416,   418,
       5,     5,     5,     5,     5,   416,   423,   425,   425,   425,
     423,   425,   424,   425,   425,   423,   425,   425,   425,   423,
     425,   425,   423,   416,   423,   425,   423,   425,   425,   423,
     425,   423,   416,     4,   416,   418,     5,   406,     4,   428,
     428,   427,     4,   427,   427,     4,     4,   427,     4,   427,
       5,     5,     5,   427,   427,   426,     4,     4,     5,     5,
       5,     5,   427,   427,   426,     4,     4,     5,     5,     5,
       5,   427,   427,   426,     4,     4,     5,   427,   428,   428,
     428,   428,   428,     4,   428,   428,     4,   427,   427,   428,
     428,   428,   428,   428,     4,   428,   428,     4,   427,   427,
       4,     4,     4,   428,   428,   417,   425,     4,   416,   425,
     406,   416,     4,   425,   425,   416,     4,   406,   406,   406,
     406,   406,   406,   406,   406,   406,   406,   406,   416,   425,
     406,   416,     4,   415,   415,   424,   416,   415,   415,   416,
     416,   415,   415,   406,   406,   406,   406,   406,   406,   411,
     406,   406,   406,    60,    72,   101,   144,   328,   330,   388,
     583,   584,   585,   597,   598,   411,   406,   406,   406,   406,
     411,   406,   406,     5,   406,   406,   406,     5,   406,   406,
     423,   406,   352,   410,   411,   406,   406,   424,   408,   416,
     416,   424,   423,     4,   406,   415,   406,    64,   406,     5,
       5,     4,     4,   406,   406,     4,   406,     4,     4,     4,
     421,   425,     5,   423,     4,     5,     4,     5,   416,     5,
     423,   424,   425,   424,   424,   424,   424,   423,     5,   423,
       4,   406,   428,   427,   427,     4,   427,   428,   428,   428,
     428,   428,     4,   428,   428,   427,   428,   428,   428,   428,
     428,     4,   428,   428,   427,   428,   428,   428,   428,   428,
       4,   428,   428,   427,   428,   427,     4,   428,   428,   427,
       4,   428,   427,   423,   416,   425,     4,   423,   406,   423,
     406,   406,   406,   425,     4,   423,   406,   415,     5,   352,
     425,   406,   415,   425,   425,   416,   406,     4,   431,   431,
     406,   406,   431,   411,   431,   586,   416,   403,   403,   403,
     403,   403,   403,   403,   584,   403,   411,   431,   431,   406,
     406,   411,     4,     5,   406,   586,   406,   406,   406,   586,
     406,   415,   406,     5,   586,   406,   431,   408,   587,   588,
     423,   423,   408,   424,     4,     5,   406,     5,     4,     4,
       4,     4,     4,     4,     4,     4,   406,     4,    34,   211,
     324,   473,   416,     5,    34,   211,   324,   433,   416,     4,
     473,   406,   427,   427,   428,   427,   428,   427,   428,   428,
     427,   428,   427,   406,   425,   416,   416,   406,   416,   406,
     416,   416,   406,     5,   416,   425,     4,   586,   586,   410,
     406,   586,     4,   586,   423,   565,     5,     4,     5,     5,
       5,     4,   408,     4,   586,   586,   410,   406,     4,     5,
     586,   586,   586,   406,   416,   586,   586,   586,   587,   594,
     595,   585,   592,   593,   408,     4,     5,     5,     4,     4,
       4,   214,   350,   396,   406,   463,   473,     4,   416,   473,
       4,   428,   428,   428,   428,   428,   417,   425,   425,   406,
     425,     4,   425,   425,   406,   425,   406,   586,   586,     4,
     406,   586,     5,     4,   406,   586,     4,   406,   586,   586,
     423,   594,   596,   597,   403,   593,     5,     5,   406,   464,
     406,   464,   423,   425,     4,   416,   418,     4,   411,   410,
     406,     5,   406,   410,   406,   416,   597,   408,     5,     5,
     406,   406,   406,   406,   433,     5,   416,   418,   423,   416,
     418,   586,   406,     4,   586,   406,   425,     5,     5,   406,
       5,   406,   423,   423,     4,   586,     4,     5,     5,     5,
     410,   410,   586,   586,   586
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
    {fr->getWCSNameCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 624:
#line 1522 "frame/parser.Y"
    {fr->getWCSAlignCmd();;}
    break;

  case 625:
#line 1523 "frame/parser.Y"
    {fr->getWCSAlignPointerCmd();;}
    break;

  case 627:
#line 1527 "frame/parser.Y"
    {fr->gridDeleteCmd();;}
    break;

  case 628:
#line 1531 "frame/parser.Y"
    {fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (6)].integer), (Coord::SkyFrame)(yyvsp[(2) - (6)].integer),
	    (Coord::SkyFormat)(yyvsp[(3) - (6)].integer), (Grid2d::GridType)(yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].str), (yyvsp[(6) - (6)].str));;}
    break;

  case 629:
#line 1534 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (Coord::SkyFrame)(yyvsp[(2) - (5)].integer),
		      (Coord::SkyFormat)(yyvsp[(3) - (5)].integer), (Grid2d::GridType)(yyvsp[(4) - (5)].integer), (yyvsp[(5) - (5)].str), "");
	;}
    break;

  case 630:
#line 1541 "frame/parser.Y"
    {(yyval.integer)=Grid2d::ANALYSIS;;}
    break;

  case 631:
#line 1542 "frame/parser.Y"
    {(yyval.integer)=Grid2d::PUBLICATION;;}
    break;

  case 632:
#line 1545 "frame/parser.Y"
    {fr->hasAmplifierCmd();;}
    break;

  case 633:
#line 1546 "frame/parser.Y"
    {fr->hasBgColorCmd();;}
    break;

  case 636:
#line 1549 "frame/parser.Y"
    {fr->hasCropCmd();;}
    break;

  case 637:
#line 1550 "frame/parser.Y"
    {fr->hasDATAMINCmd();;}
    break;

  case 638:
#line 1551 "frame/parser.Y"
    {fr->hasDATASECCmd();;}
    break;

  case 639:
#line 1552 "frame/parser.Y"
    {fr->hasDetectorCmd();;}
    break;

  case 641:
#line 1554 "frame/parser.Y"
    {fr->hasGridCmd();;}
    break;

  case 642:
#line 1555 "frame/parser.Y"
    {fr->hasIISCmd();;}
    break;

  case 643:
#line 1556 "frame/parser.Y"
    {fr->hasIRAFMINCmd();;}
    break;

  case 645:
#line 1558 "frame/parser.Y"
    {fr->hasPhysicalCmd();;}
    break;

  case 646:
#line 1559 "frame/parser.Y"
    {fr->hasImageCmd();;}
    break;

  case 647:
#line 1560 "frame/parser.Y"
    {fr->hasSmoothCmd();;}
    break;

  case 648:
#line 1561 "frame/parser.Y"
    {fr->hasSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 650:
#line 1565 "frame/parser.Y"
    {fr->hasBinColCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 651:
#line 1568 "frame/parser.Y"
    {fr->hasContourCmd();;}
    break;

  case 652:
#line 1569 "frame/parser.Y"
    {fr->hasContourAuxCmd();;}
    break;

  case 653:
#line 1572 "frame/parser.Y"
    {fr->hasFitsCmd();;}
    break;

  case 654:
#line 1573 "frame/parser.Y"
    {fr->hasFitsBinCmd();;}
    break;

  case 655:
#line 1574 "frame/parser.Y"
    {fr->hasFitsCubeCmd();;}
    break;

  case 656:
#line 1575 "frame/parser.Y"
    {fr->hasFitsMosaicCmd();;}
    break;

  case 657:
#line 1578 "frame/parser.Y"
    {fr->hasMarkerHighlitedCmd();;}
    break;

  case 658:
#line 1579 "frame/parser.Y"
    {fr->hasMarkerSelectedCmd();;}
    break;

  case 659:
#line 1580 "frame/parser.Y"
    {fr->hasMarkerPasteCmd();;}
    break;

  case 660:
#line 1581 "frame/parser.Y"
    {fr->hasMarkerUndoCmd();;}
    break;

  case 661:
#line 1584 "frame/parser.Y"
    {fr->hasWCSCmd((Coord::CoordSystem)(yyvsp[(1) - (1)].integer));;}
    break;

  case 662:
#line 1585 "frame/parser.Y"
    {fr->hasWCSCelCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 663:
#line 1586 "frame/parser.Y"
    {fr->hasWCSEquCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 664:
#line 1587 "frame/parser.Y"
    {fr->hasWCSLinearCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 665:
#line 1588 "frame/parser.Y"
    {fr->hasWCSAltCmd();;}
    break;

  case 666:
#line 1589 "frame/parser.Y"
    {fr->hasWCSMosaicCmd();;}
    break;

  case 667:
#line 1590 "frame/parser.Y"
    {fr->hasWCS3DCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 668:
#line 1593 "frame/parser.Y"
    {fr->iisCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 669:
#line 1594 "frame/parser.Y"
    {fr->iisEraseCmd();;}
    break;

  case 670:
#line 1595 "frame/parser.Y"
    {fr->iisMessageCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 673:
#line 1599 "frame/parser.Y"
    {fr->iisSetCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 674:
#line 1600 "frame/parser.Y"
    {fr->iisUpdateCmd();;}
    break;

  case 675:
#line 1603 "frame/parser.Y"
    {fr->iisWCSCmd(Matrix((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real),(yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].real),(yyvsp[(7) - (10)].real)),Vector((yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].real)),(yyvsp[(10) - (10)].integer));;}
    break;

  case 676:
#line 1606 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (1)].str));;}
    break;

  case 677:
#line 1607 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].integer));;}
    break;

  case 678:
#line 1611 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),Coord::CANVAS);;}
    break;

  case 679:
#line 1613 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),(Coord::CoordSystem)(yyvsp[(3) - (3)].integer));;}
    break;

  case 680:
#line 1614 "frame/parser.Y"
    {fr->iisCursorModeCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 688:
#line 1627 "frame/parser.Y"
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

  case 689:
#line 1639 "frame/parser.Y"
    {
	  if (!strcmp((yyvsp[(1) - (3)].str),"hips"))
	    fr->loadHiPSCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));
	  else {
	    fr->error("load: unknown type (array, envi, fits, hips, incr, nrrd, photo)");
	    YYERROR;
	  }
	;}
    break;

  case 692:
#line 1652 "frame/parser.Y"
    {fr->loadArrAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 693:
#line 1654 "frame/parser.Y"
    {fr->loadArrAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 694:
#line 1656 "frame/parser.Y"
    {fr->loadArrChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 695:
#line 1657 "frame/parser.Y"
    {fr->loadArrMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 696:
#line 1659 "frame/parser.Y"
    {fr->loadArrMMapIncrCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 697:
#line 1661 "frame/parser.Y"
    {fr->loadArrShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 698:
#line 1663 "frame/parser.Y"
    {fr->loadArrSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 699:
#line 1665 "frame/parser.Y"
    {fr->loadArrSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 700:
#line 1667 "frame/parser.Y"
    {fr->loadArrVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 704:
#line 1673 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 705:
#line 1674 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 706:
#line 1675 "frame/parser.Y"
    {fr->loadRGBArrayCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 707:
#line 1676 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 708:
#line 1677 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapIncrCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 709:
#line 1679 "frame/parser.Y"
    {fr->loadRGBArrayCubeShareCmd((Base::ShmType)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 710:
#line 1680 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 711:
#line 1681 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 712:
#line 1682 "frame/parser.Y"
    {fr->loadRGBArrayCubeVarCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 713:
#line 1685 "frame/parser.Y"
    {fr->loadENVISMMapCmd((yyvsp[(1) - (3)].str),(yyvsp[(2) - (3)].str));;}
    break;

  case 714:
#line 1689 "frame/parser.Y"
    {fr->loadFitsAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 715:
#line 1691 "frame/parser.Y"
    {fr->loadFitsAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 716:
#line 1693 "frame/parser.Y"
    {fr->loadFitsChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 717:
#line 1695 "frame/parser.Y"
    {fr->loadFitsMMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 718:
#line 1697 "frame/parser.Y"
    {fr->loadFitsSMMapCmd((yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 719:
#line 1699 "frame/parser.Y"
    {fr->loadFitsMMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 720:
#line 1701 "frame/parser.Y"
    {fr->loadFitsShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 721:
#line 1703 "frame/parser.Y"
    {fr->loadFitsSShareCmd((Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str),
	  (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 722:
#line 1706 "frame/parser.Y"
    {fr->loadFitsSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 723:
#line 1708 "frame/parser.Y"
    {fr->loadFitsSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 724:
#line 1710 "frame/parser.Y"
    {fr->loadFitsVarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 734:
#line 1722 "frame/parser.Y"
    {fr->loadSliceAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 735:
#line 1723 "frame/parser.Y"
    {fr->loadSliceAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 736:
#line 1724 "frame/parser.Y"
    {fr->loadSliceChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 737:
#line 1725 "frame/parser.Y"
    {fr->loadSliceMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 738:
#line 1726 "frame/parser.Y"
    {fr->loadSliceSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 739:
#line 1727 "frame/parser.Y"
    {fr->loadSliceMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 740:
#line 1729 "frame/parser.Y"
    {fr->loadSliceShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 741:
#line 1731 "frame/parser.Y"
    {fr->loadSliceSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 742:
#line 1732 "frame/parser.Y"
    {fr->loadSliceSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 743:
#line 1733 "frame/parser.Y"
    {fr->loadSliceSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 744:
#line 1734 "frame/parser.Y"
    {fr->loadSliceVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 745:
#line 1737 "frame/parser.Y"
    {fr->loadExtCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 746:
#line 1738 "frame/parser.Y"
    {fr->loadExtCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 747:
#line 1739 "frame/parser.Y"
    {fr->loadExtCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 748:
#line 1740 "frame/parser.Y"
    {fr->loadExtCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 749:
#line 1741 "frame/parser.Y"
    {fr->loadExtCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 750:
#line 1743 "frame/parser.Y"
    {fr->loadExtCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 751:
#line 1744 "frame/parser.Y"
    {fr->loadExtCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 752:
#line 1745 "frame/parser.Y"
    {fr->loadExtCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 753:
#line 1746 "frame/parser.Y"
    {fr->loadExtCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 759:
#line 1757 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 760:
#line 1760 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 761:
#line 1763 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 762:
#line 1766 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 763:
#line 1769 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 764:
#line 1772 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 765:
#line 1775 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 766:
#line 1778 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 767:
#line 1781 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 768:
#line 1786 "frame/parser.Y"
    {fr->loadMosaicAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 769:
#line 1789 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 770:
#line 1792 "frame/parser.Y"
    {fr->loadMosaicChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 771:
#line 1795 "frame/parser.Y"
    {fr->loadMosaicMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 772:
#line 1798 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 773:
#line 1801 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 774:
#line 1804 "frame/parser.Y"
    {fr->loadMosaicShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 775:
#line 1807 "frame/parser.Y"
    {fr->loadMosaicSShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 776:
#line 1810 "frame/parser.Y"
    {fr->loadMosaicSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 777:
#line 1813 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 778:
#line 1816 "frame/parser.Y"
    {fr->loadMosaicVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 779:
#line 1821 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 780:
#line 1824 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 781:
#line 1827 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 782:
#line 1830 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 783:
#line 1833 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 784:
#line 1836 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 785:
#line 1839 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 786:
#line 1842 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 787:
#line 1845 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 788:
#line 1850 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 789:
#line 1852 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 790:
#line 1854 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2ChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 791:
#line 1856 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 792:
#line 1858 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 793:
#line 1860 "frame/parser.Y"
    {
	  fr->loadMosaicImageWFPC2ShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str),
					   (Base::LayerType)(yyvsp[(6) - (6)].integer));
        ;}
    break;

  case 794:
#line 1865 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 795:
#line 1867 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 796:
#line 1869 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2VarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 797:
#line 1873 "frame/parser.Y"
    {fr->loadMosaicAllocCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 798:
#line 1876 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 799:
#line 1879 "frame/parser.Y"
    {fr->loadMosaicChannelCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 800:
#line 1882 "frame/parser.Y"
    {fr->loadMosaicMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 801:
#line 1885 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(2) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 802:
#line 1888 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 803:
#line 1891 "frame/parser.Y"
    {fr->loadMosaicShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 804:
#line 1894 "frame/parser.Y"
    {fr->loadMosaicSShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (8)].integer),
	    (Base::ShmType)(yyvsp[(4) - (8)].integer), (yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), (yyvsp[(2) - (8)].str), (Base::LayerType)(yyvsp[(8) - (8)].integer));;}
    break;

  case 805:
#line 1897 "frame/parser.Y"
    {fr->loadMosaicSocketCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 806:
#line 1900 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 807:
#line 1903 "frame/parser.Y"
    {fr->loadMosaicVarCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 808:
#line 1907 "frame/parser.Y"
    {fr->loadRGBCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 809:
#line 1908 "frame/parser.Y"
    {fr->loadRGBCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 810:
#line 1909 "frame/parser.Y"
    {fr->loadRGBCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 811:
#line 1910 "frame/parser.Y"
    {fr->loadRGBCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 812:
#line 1911 "frame/parser.Y"
    {fr->loadRGBCubeSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 813:
#line 1912 "frame/parser.Y"
    {fr->loadRGBCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 814:
#line 1914 "frame/parser.Y"
    {fr->loadRGBCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 815:
#line 1916 "frame/parser.Y"
    {fr->loadRGBCubeSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 816:
#line 1917 "frame/parser.Y"
    {fr->loadRGBCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 817:
#line 1918 "frame/parser.Y"
    {fr->loadRGBCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 818:
#line 1919 "frame/parser.Y"
    {fr->loadRGBCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 819:
#line 1922 "frame/parser.Y"
    {fr->loadRGBImageAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 820:
#line 1923 "frame/parser.Y"
    {fr->loadRGBImageAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 821:
#line 1924 "frame/parser.Y"
    {fr->loadRGBImageChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 822:
#line 1925 "frame/parser.Y"
    {fr->loadRGBImageMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 823:
#line 1926 "frame/parser.Y"
    {fr->loadRGBImageMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 824:
#line 1928 "frame/parser.Y"
    {fr->loadRGBImageShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 825:
#line 1929 "frame/parser.Y"
    {fr->loadRGBImageSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 826:
#line 1930 "frame/parser.Y"
    {fr->loadRGBImageSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 827:
#line 1931 "frame/parser.Y"
    {fr->loadRGBImageVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 828:
#line 1935 "frame/parser.Y"
    {fr->loadNRRDAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 829:
#line 1937 "frame/parser.Y"
    {fr->loadNRRDChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 830:
#line 1938 "frame/parser.Y"
    {fr->loadNRRDMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 831:
#line 1940 "frame/parser.Y"
    {fr->loadNRRDShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 832:
#line 1942 "frame/parser.Y"
    {fr->loadNRRDSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 833:
#line 1944 "frame/parser.Y"
    {fr->loadNRRDVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 834:
#line 1951 "frame/parser.Y"
    {fr->loadAsdfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 835:
#line 1955 "frame/parser.Y"
    {fr->loadMosaicAsdfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 836:
#line 1963 "frame/parser.Y"
    {fr->loadXisfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 837:
#line 1966 "frame/parser.Y"
    {fr->loadMosaicXisfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 838:
#line 1970 "frame/parser.Y"
    {fr->loadPhotoCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].str));;}
    break;

  case 839:
#line 1971 "frame/parser.Y"
    {fr->loadSlicePhotoCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 840:
#line 1974 "frame/parser.Y"
    {fr->loadMosaicPhotoCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (4)].integer),
	    (yyvsp[(3) - (4)].str), (yyvsp[(4) - (4)].str));;}
    break;

  case 841:
#line 1981 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(1) - (2)].str), (yyvsp[(1) - (2)].str), (Base::LayerType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 842:
#line 1983 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 843:
#line 1985 "frame/parser.Y"
    {fr->loadSliceTiffCmd((yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str));;}
    break;

  case 844:
#line 1987 "frame/parser.Y"
    {fr->loadMosaicTiffCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 845:
#line 1991 "frame/parser.Y"
    {fr->loadIncrDataCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 846:
#line 1992 "frame/parser.Y"
    {fr->loadIncrMinMaxCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 847:
#line 1993 "frame/parser.Y"
    {fr->loadIncrEndCmd();;}
    break;

  case 848:
#line 1996 "frame/parser.Y"
    {;}
    break;

  case 849:
#line 1999 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 850:
#line 2000 "frame/parser.Y"
    {fr->magnifierGraphicsCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 851:
#line 2001 "frame/parser.Y"
    {fr->magnifierCursorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 852:
#line 2002 "frame/parser.Y"
    {fr->magnifierColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 853:
#line 2003 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 854:
#line 2004 "frame/parser.Y"
    {fr->updateMagnifierCmd(Vector((yyvsp[(2) - (3)].real), (yyvsp[(3) - (3)].real)));;}
    break;

  case 855:
#line 2005 "frame/parser.Y"
    {fr->magnifierZoomCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 856:
#line 2009 "frame/parser.Y"
    {
	  fr->matchCmd((yyvsp[(1) - (12)].str),(yyvsp[(2) - (12)].str),(Coord::CoordSystem)(yyvsp[(3) - (12)].integer),(Coord::SkyFrame)(yyvsp[(4) - (12)].integer),
		       (yyvsp[(5) - (12)].str),(yyvsp[(6) - (12)].str),(Coord::CoordSystem)(yyvsp[(7) - (12)].integer),(Coord::SkyFrame)(yyvsp[(8) - (12)].integer),
		       (yyvsp[(9) - (12)].real),(Coord::CoordSystem)(yyvsp[(10) - (12)].integer),(Coord::DistFormat)(yyvsp[(11) - (12)].integer),
		       (yyvsp[(12) - (12)].str));
	;}
    break;

  case 858:
#line 2017 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 859:
#line 2018 "frame/parser.Y"
    {fr->markerCopyCmd();;}
    break;

  case 860:
#line 2020 "frame/parser.Y"
    {fr->markerCommandCmd((Base::MarkerFormat)(yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 861:
#line 2022 "frame/parser.Y"
    {fr->markerCommandVarCmd((Base::MarkerFormat)(yyvsp[(2) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 862:
#line 2023 "frame/parser.Y"
    {fr->markerCompositeDeleteCmd();;}
    break;

  case 863:
#line 2024 "frame/parser.Y"
    {maperr =0;;}
    break;

  case 865:
#line 2025 "frame/parser.Y"
    {fr->markerCutCmd();;}
    break;

  case 868:
#line 2028 "frame/parser.Y"
    {fr->markerEpsilonCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 869:
#line 2029 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 870:
#line 2031 "frame/parser.Y"
    {fr->markerHighliteAllCmd();;}
    break;

  case 871:
#line 2033 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 872:
#line 2035 "frame/parser.Y"
    {fr->markerHighliteToggleCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 873:
#line 2038 "frame/parser.Y"
    {fr->markerAnalysisCmd((yyvsp[(1) - (4)].integer), (Marker::AnalysisTask)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer));;}
    break;

  case 874:
#line 2040 "frame/parser.Y"
    {fr->regionStatsCallbackCmd((yyvsp[(4) - (4)].str));;}
    break;

  case 875:
#line 2042 "frame/parser.Y"
    {fr->regionStatsCallbackCmd(NULL);;}
    break;

  case 876:
#line 2044 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 877:
#line 2045 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].real));;}
    break;

  case 878:
#line 2047 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (5)].integer),(yyvsp[(3) - (5)].real),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 879:
#line 2050 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (8)].integer), (yyvsp[(4) - (8)].real), (yyvsp[(5) - (8)].real), (yyvsp[(6) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(7) - (8)].integer), (Coord::DistFormat)(yyvsp[(8) - (8)].integer));;}
    break;

  case 880:
#line 2053 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 881:
#line 2057 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real), (yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 882:
#line 2060 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 883:
#line 2063 "frame/parser.Y"
    {fr->markerBoxRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 884:
#line 2066 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 885:
#line 2070 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 886:
#line 2074 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 887:
#line 2079 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 888:
#line 2083 "frame/parser.Y"
    {fr->markerCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 889:
#line 2085 "frame/parser.Y"
    {fr->markerCircleRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real), (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 890:
#line 2086 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 891:
#line 2088 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 892:
#line 2090 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 893:
#line 2092 "frame/parser.Y"
    {fr->markerCompassLabelCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 894:
#line 2094 "frame/parser.Y"
    {fr->markerCompassRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].real),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 895:
#line 2096 "frame/parser.Y"
    {fr->markerCompassSystemCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 896:
#line 2097 "frame/parser.Y"
    {fr->markerCompositeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 897:
#line 2098 "frame/parser.Y"
    {fr->markerCompositeAreaCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 898:
#line 2100 "frame/parser.Y"
    {fr->markerCompositeOperationCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 899:
#line 2102 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real), (yyvsp[(6) - (9)].integer), (yyvsp[(7) - (9)].real), (yyvsp[(8) - (9)].real), (yyvsp[(9) - (9)].integer));;}
    break;

  case 900:
#line 2104 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer), (yyvsp[(7) - (10)].real), (yyvsp[(8) - (10)].real), (yyvsp[(9) - (10)].integer));;}
    break;

  case 901:
#line 2107 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer), (yyvsp[(7) - (11)].real), (yyvsp[(8) - (11)].real), (yyvsp[(9) - (11)].integer),
	    (Coord::CoordSystem)(yyvsp[(10) - (11)].integer), (Coord::SkyFrame)(yyvsp[(11) - (11)].integer));;}
    break;

  case 902:
#line 2111 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str), (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 903:
#line 2115 "frame/parser.Y"
    {fr->markerAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 904:
#line 2117 "frame/parser.Y"
    {fr->markerBoxAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 905:
#line 2119 "frame/parser.Y"
    {fr->markerBpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 906:
#line 2121 "frame/parser.Y"
    {fr->markerBpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 907:
#line 2123 "frame/parser.Y"
    {fr->markerEllipseAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 908:
#line 2125 "frame/parser.Y"
    {fr->markerEpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 909:
#line 2127 "frame/parser.Y"
    {fr->markerEpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 910:
#line 2129 "frame/parser.Y"
    {fr->markerCpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 911:
#line 2131 "frame/parser.Y"
    {fr->markerCpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 912:
#line 2133 "frame/parser.Y"
    {fr->markerPolygonCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 913:
#line 2135 "frame/parser.Y"
    {fr->markerSegmentCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 914:
#line 2137 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 915:
#line 2139 "frame/parser.Y"
    {fr->markerAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 916:
#line 2141 "frame/parser.Y"
    {fr->markerBoxAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 917:
#line 2142 "frame/parser.Y"
    {fr->markerBpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 918:
#line 2144 "frame/parser.Y"
    {fr->markerEllipseAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 919:
#line 2146 "frame/parser.Y"
    {fr->markerDeleteCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].str));;}
    break;

  case 920:
#line 2147 "frame/parser.Y"
    {fr->markerEpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 921:
#line 2148 "frame/parser.Y"
    {fr->markerCpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 922:
#line 2150 "frame/parser.Y"
    {fr->markerPolygonDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 923:
#line 2152 "frame/parser.Y"
    {fr->markerSegmentDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 924:
#line 2153 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 925:
#line 2154 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 926:
#line 2155 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 927:
#line 2157 "frame/parser.Y"
    {fr->markerEditBeginCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 928:
#line 2159 "frame/parser.Y"
    {fr->markerEllipseRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real), (yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 929:
#line 2163 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 930:
#line 2166 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 931:
#line 2169 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 932:
#line 2173 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 933:
#line 2177 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 934:
#line 2182 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 935:
#line 2186 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 936:
#line 2187 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 937:
#line 2188 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 938:
#line 2190 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 939:
#line 2191 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 940:
#line 2193 "frame/parser.Y"
    {fr->markerLineCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 941:
#line 2197 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].integer), Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 942:
#line 2198 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 943:
#line 2199 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 944:
#line 2201 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 945:
#line 2204 "frame/parser.Y"
    {fr->markerPolygonPointCmd((yyvsp[(1) - (7)].integer),(yyvsp[(7) - (7)].str),(Coord::CoordSystem)(yyvsp[(4) - (7)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),(Coord::SkyFormat)(yyvsp[(6) - (7)].integer));;}
    break;

  case 946:
#line 2207 "frame/parser.Y"
    {fr->markerPolygonPointVarCmd((yyvsp[(1) - (8)].integer),(yyvsp[(8) - (8)].str),(Coord::CoordSystem)(yyvsp[(4) - (8)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (8)].integer),(Coord::SkyFormat)(yyvsp[(6) - (8)].integer));;}
    break;

  case 947:
#line 2210 "frame/parser.Y"
    {fr->markerPolygonResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 948:
#line 2213 "frame/parser.Y"
    {fr->markerSegmentResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 949:
#line 2216 "frame/parser.Y"
    {fr->markerPointShapeCmd((yyvsp[(1) - (4)].integer),(Point::PointShape)(yyvsp[(4) - (4)].integer));;}
    break;

  case 950:
#line 2217 "frame/parser.Y"
    {fr->markerPointSizeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 951:
#line 2218 "frame/parser.Y"
    {fr->markerPointGlyphCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 952:
#line 2222 "frame/parser.Y"
    {fr->markerProjectionCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(5) - (9)].vector)), Vector((yyvsp[(6) - (9)].vector)),
	    (Coord::CoordSystem)(yyvsp[(3) - (9)].integer), (Coord::SkyFrame)(yyvsp[(4) - (9)].integer), (yyvsp[(7) - (9)].real),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 953:
#line 2226 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 954:
#line 2228 "frame/parser.Y"
    {fr->markerRotateBeginCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 955:
#line 2229 "frame/parser.Y"
    {fr->markerRulerDistSpecCmd((yyvsp[(1) - (4)].integer), (yyvsp[(4) - (4)].str));;}
    break;

  case 956:
#line 2231 "frame/parser.Y"
    {fr->markerRulerPointCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 957:
#line 2234 "frame/parser.Y"
    {fr->markerRulerSystemCmd((yyvsp[(1) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 958:
#line 2237 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 959:
#line 2238 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 960:
#line 2240 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 961:
#line 2241 "frame/parser.Y"
    {fr->markerTextCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 962:
#line 2242 "frame/parser.Y"
    {fr->markerTextRotateCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 963:
#line 2244 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 964:
#line 2245 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 965:
#line 2247 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 966:
#line 2248 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 967:
#line 2251 "frame/parser.Y"
    {fr->markerVectorCmd((yyvsp[(1) - (10)].integer), Vector((yyvsp[(6) - (10)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (10)].integer), (Coord::SkyFrame)(yyvsp[(5) - (10)].integer),
	    (yyvsp[(9) - (10)].real), (Coord::CoordSystem)(yyvsp[(7) - (10)].integer), (Coord::DistFormat)(yyvsp[(8) - (10)].integer), (yyvsp[(10) - (10)].real));;}
    break;

  case 968:
#line 2254 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 969:
#line 2255 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 970:
#line 2257 "frame/parser.Y"
    {fr->markerKeyCmd();;}
    break;

  case 971:
#line 2258 "frame/parser.Y"
    {fr->markerKeyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 975:
#line 2263 "frame/parser.Y"
    {fr->markerPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 976:
#line 2264 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 977:
#line 2266 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 978:
#line 2268 "frame/parser.Y"
    {fr->markerRotateBeginCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 979:
#line 2270 "frame/parser.Y"
    {fr->markerRotateMotionCmd(Vector((yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real)),(yyvsp[(5) - (5)].integer));;}
    break;

  case 980:
#line 2271 "frame/parser.Y"
    {fr->markerRotateEndCmd();;}
    break;

  case 984:
#line 2277 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 985:
#line 2278 "frame/parser.Y"
    {fr->markerCopyCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 986:
#line 2279 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 987:
#line 2280 "frame/parser.Y"
    {fr->markerCutCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 988:
#line 2281 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 989:
#line 2282 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 990:
#line 2283 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 991:
#line 2284 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].str),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 992:
#line 2285 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 993:
#line 2286 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 994:
#line 2288 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].str),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 995:
#line 2290 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 996:
#line 2291 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 997:
#line 2292 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 998:
#line 2293 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 999:
#line 2294 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1000:
#line 2296 "frame/parser.Y"
    {fr->markerTagEditCmd((yyvsp[(3) - (4)].str),(yyvsp[(4) - (4)].str));;}
    break;

  case 1001:
#line 2297 "frame/parser.Y"
    {fr->markerTagDeleteCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1002:
#line 2298 "frame/parser.Y"
    {fr->markerTagDeleteAllCmd();;}
    break;

  case 1003:
#line 2299 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1004:
#line 2300 "frame/parser.Y"
    {fr->markerTagUpdateCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1005:
#line 2302 "frame/parser.Y"
    {fr->markerPasteCmd();;}
    break;

  case 1006:
#line 2303 "frame/parser.Y"
    {fr->markerPasteCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1007:
#line 2304 "frame/parser.Y"
    {fr->markerUndoCmd();;}
    break;

  case 1008:
#line 2305 "frame/parser.Y"
    {fr->markerUnhighliteAllCmd();;}
    break;

  case 1009:
#line 2306 "frame/parser.Y"
    {fr->markerUnselectAllCmd();;}
    break;

  case 1010:
#line 2307 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1011:
#line 2308 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1012:
#line 2311 "frame/parser.Y"
    {(yyval.integer) = CallBack::SELECTCB;;}
    break;

  case 1013:
#line 2312 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNSELECTCB;;}
    break;

  case 1014:
#line 2313 "frame/parser.Y"
    {(yyval.integer) = CallBack::HIGHLITECB;;}
    break;

  case 1015:
#line 2314 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNHIGHLITECB;;}
    break;

  case 1016:
#line 2315 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEBEGINCB;;}
    break;

  case 1017:
#line 2316 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVECB;;}
    break;

  case 1018:
#line 2317 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEENDCB;;}
    break;

  case 1019:
#line 2318 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITBEGINCB;;}
    break;

  case 1020:
#line 2319 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITCB;;}
    break;

  case 1021:
#line 2320 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITENDCB;;}
    break;

  case 1022:
#line 2321 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEBEGINCB;;}
    break;

  case 1023:
#line 2322 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATECB;;}
    break;

  case 1024:
#line 2323 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEENDCB;;}
    break;

  case 1025:
#line 2324 "frame/parser.Y"
    {(yyval.integer) = CallBack::DELETECB;;}
    break;

  case 1026:
#line 2325 "frame/parser.Y"
    {(yyval.integer) = CallBack::TEXTCB;;}
    break;

  case 1027:
#line 2326 "frame/parser.Y"
    {(yyval.integer) = CallBack::COLORCB;;}
    break;

  case 1028:
#line 2327 "frame/parser.Y"
    {(yyval.integer) = CallBack::LINEWIDTHCB;;}
    break;

  case 1029:
#line 2328 "frame/parser.Y"
    {(yyval.integer) = CallBack::PROPERTYCB;;}
    break;

  case 1030:
#line 2329 "frame/parser.Y"
    {(yyval.integer) = CallBack::FONTCB;;}
    break;

  case 1031:
#line 2330 "frame/parser.Y"
    {(yyval.integer) = CallBack::KEYCB;;}
    break;

  case 1032:
#line 2331 "frame/parser.Y"
    {(yyval.integer) = CallBack::UPDATECB;;}
    break;

  case 1033:
#line 2334 "frame/parser.Y"
    {fr->markerCentroidCmd();;}
    break;

  case 1034:
#line 2335 "frame/parser.Y"
    {fr->markerCentroidCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1035:
#line 2336 "frame/parser.Y"
    {fr->markerCentroidAutoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1036:
#line 2337 "frame/parser.Y"
    {fr->markerCentroidRadiusCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1037:
#line 2338 "frame/parser.Y"
    {fr->markerCentroidIterationCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1038:
#line 2340 "frame/parser.Y"
    {
	  fr->markerCentroidIterationCmd((yyvsp[(2) - (3)].integer));
	  fr->markerCentroidRadiusCmd((yyvsp[(3) - (3)].real));
	;}
    break;

  case 1039:
#line 2350 "frame/parser.Y"
    {fr->createCircleCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1040:
#line 2358 "frame/parser.Y"
    {fr->createEllipseCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1041:
#line 2367 "frame/parser.Y"
    {fr->createBoxCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1042:
#line 2375 "frame/parser.Y"
    {fr->createPolygonCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
            Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1043:
#line 2381 "frame/parser.Y"
    {fr->createPolygonCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1044:
#line 2386 "frame/parser.Y"
    {fr->createSegmentCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1045:
#line 2392 "frame/parser.Y"
    {fr->createSegmentCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1046:
#line 2399 "frame/parser.Y"
    {fr->createLineCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    0, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1047:
#line 2407 "frame/parser.Y"
    {fr->createVectCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1048:
#line 2415 "frame/parser.Y"
    {fr->createTextCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real), 1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1049:
#line 2420 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1050:
#line 2425 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1051:
#line 2430 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::DIAMOND, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1052:
#line 2435 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CROSS, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1053:
#line 2440 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::EX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1054:
#line 2445 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::ARROW, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1055:
#line 2450 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOXCIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1056:
#line 2455 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::GLYPH, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(5) - (6)].str));;}
    break;

  case 1057:
#line 2460 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (7)].real),(yyvsp[(4) - (7)].real)),Coord::CANVAS),
	    Point::GLYPH, (yyvsp[(5) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(6) - (7)].str));;}
    break;

  case 1058:
#line 2469 "frame/parser.Y"
    {fr->createRulerCmd(fr->mapToRef(Vector((yyvsp[(2) - (11)].real),(yyvsp[(3) - (11)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (11)].real),(yyvsp[(5) - (11)].real)),Coord::CANVAS),
            (Coord::CoordSystem)(yyvsp[(6) - (11)].integer), (Coord::SkyFrame)(yyvsp[(7) - (11)].integer),
            (Coord::CoordSystem)(yyvsp[(8) - (11)].integer), (Coord::DistFormat)(yyvsp[(9) - (11)].integer), (yyvsp[(10) - (11)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1059:
#line 2479 "frame/parser.Y"
    {fr->createCompassCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),
	    "N", "E", 1, 1,
	    (Coord::CoordSystem)(yyvsp[(5) - (7)].integer), (Coord::SkyFrame)(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1060:
#line 2489 "frame/parser.Y"
    {fr->createProjectionCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1061:
#line 2498 "frame/parser.Y"
    {fr->createAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real),(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1062:
#line 2506 "frame/parser.Y"
    {fr->createEllipseAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1063:
#line 2516 "frame/parser.Y"
    {fr->createBoxAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1064:
#line 2526 "frame/parser.Y"
    {fr->createCpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].integer),
	    (yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1065:
#line 2536 "frame/parser.Y"
    {fr->createEpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1066:
#line 2548 "frame/parser.Y"
    {fr->createBpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1067:
#line 2557 "frame/parser.Y"
    {fr->createCompositeCmd(
	    (yyvsp[(2) - (3)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1069:
#line 2565 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 1070:
#line 2567 "frame/parser.Y"
    {
	  if ((yyvsp[(1) - (1)].integer) < 0 || (yyvsp[(1) - (1)].integer) > 1) {
	    fr->error("composite operation must be 0 (union) or 1 (intersection)");
	    YYERROR;
	  }
	  (yyval.integer)=(yyvsp[(1) - (1)].integer);
	;}
    break;

  case 1071:
#line 2576 "frame/parser.Y"
    {fr->createTemplateCmd(fr->mapToRef(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)),Coord::CANVAS), (yyvsp[(1) - (3)].str));;}
    break;

  case 1072:
#line 2578 "frame/parser.Y"
    {fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)),Coord::CANVAS), (yyvsp[(2) - (4)].str));;}
    break;

  case 1073:
#line 2580 "frame/parser.Y"
    {
	    // backward compatibility
	    fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Coord::CANVAS), (yyvsp[(4) - (4)].str));
	  ;}
    break;

  case 1074:
#line 2585 "frame/parser.Y"
    {fr->createTemplateCmd(Vector((yyvsp[(4) - (4)].vector)),(Coord::CoordSystem)(yyvsp[(2) - (4)].integer),(Coord::SkyFrame)(yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 1075:
#line 2588 "frame/parser.Y"
    {fr->markerDeleteAllCmd(0);;}
    break;

  case 1076:
#line 2589 "frame/parser.Y"
    {fr->markerDeleteAllCmd(1);;}
    break;

  case 1077:
#line 2590 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerDeleteAllCmd(0);
        ;}
    break;

  case 1078:
#line 2597 "frame/parser.Y"
    {fr->markerEditBeginCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1079:
#line 2599 "frame/parser.Y"
    {fr->markerEditMotionCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1080:
#line 2600 "frame/parser.Y"
    {fr->markerEditEndCmd();;}
    break;

  case 1081:
#line 2603 "frame/parser.Y"
    {(yyval.integer) = Base::DS9;;}
    break;

  case 1082:
#line 2604 "frame/parser.Y"
    {(yyval.integer) = Base::XML;;}
    break;

  case 1083:
#line 2605 "frame/parser.Y"
    {(yyval.integer) = Base::CIAO;;}
    break;

  case 1084:
#line 2606 "frame/parser.Y"
    {(yyval.integer) = Base::SAOTNG;;}
    break;

  case 1085:
#line 2607 "frame/parser.Y"
    {(yyval.integer) = Base::SAOIMAGE;;}
    break;

  case 1086:
#line 2608 "frame/parser.Y"
    {(yyval.integer) = Base::PROS;;}
    break;

  case 1087:
#line 2609 "frame/parser.Y"
    {(yyval.integer) = Base::RAWXY;;}
    break;

  case 1089:
#line 2613 "frame/parser.Y"
    {fr->getMarkerColorCmd();;}
    break;

  case 1090:
#line 2614 "frame/parser.Y"
    {fr->getMarkerFontCmd();;}
    break;

  case 1091:
#line 2615 "frame/parser.Y"
    {fr->getMarkerEpsilonCmd();;}
    break;

  case 1092:
#line 2616 "frame/parser.Y"
    {fr->getMarkerHandleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1093:
#line 2617 "frame/parser.Y"
    {fr->getMarkerIdCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1094:
#line 2620 "frame/parser.Y"
    {fr->getMarkerAnalysisPandaCmd((yyvsp[(1) - (8)].integer),(yyvsp[(4) - (8)].str),(yyvsp[(5) - (8)].str),(yyvsp[(6) - (8)].str),(Coord::CoordSystem)(yyvsp[(7) - (8)].integer),(yyvsp[(8) - (8)].integer));;}
    break;

  case 1095:
#line 2622 "frame/parser.Y"
    {fr->getMarkerAnalysisHistogramCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(yyvsp[(5) - (6)].str),(yyvsp[(6) - (6)].integer));;}
    break;

  case 1096:
#line 2624 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot2dCmd((yyvsp[(1) - (10)].integer),(yyvsp[(4) - (10)].str),(yyvsp[(5) - (10)].str),(yyvsp[(6) - (10)].str),(yyvsp[(7) - (10)].str),(Coord::CoordSystem)(yyvsp[(8) - (10)].integer), (Coord::SkyFrame)(yyvsp[(9) - (10)].integer), (Marker::AnalysisMethod)(yyvsp[(10) - (10)].integer));;}
    break;

  case 1097:
#line 2626 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot3dCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Marker::AnalysisMethod)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1098:
#line 2628 "frame/parser.Y"
    {fr->getMarkerAnalysisRadialCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(yyvsp[(6) - (7)].str),(Coord::CoordSystem)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1099:
#line 2630 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1100:
#line 2632 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1101:
#line 2634 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataAllCmd((Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1102:
#line 2636 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsFieldsCmd();;}
    break;

  case 1103:
#line 2638 "frame/parser.Y"
    {fr->getMarkerIdAllCmd();;}
    break;

  case 1104:
#line 2639 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1105:
#line 2640 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1106:
#line 2642 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (4)].integer),(Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1107:
#line 2644 "frame/parser.Y"
    {fr->getMarkerAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1108:
#line 2647 "frame/parser.Y"
    {fr->getMarkerBoxAnnulusRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1109:
#line 2649 "frame/parser.Y"
    {fr->getMarkerBoxRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1110:
#line 2650 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1111:
#line 2651 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1112:
#line 2653 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1113:
#line 2655 "frame/parser.Y"
    {fr->getMarkerBpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1114:
#line 2658 "frame/parser.Y"
    {fr->getMarkerCenterCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(3) - (5)].integer), (Coord::SkyFrame)(yyvsp[(4) - (5)].integer),
	    (Coord::SkyFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1115:
#line 2661 "frame/parser.Y"
    {fr->getMarkerCircleRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1116:
#line 2662 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1117:
#line 2663 "frame/parser.Y"
    {fr->getMarkerCompassArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1118:
#line 2664 "frame/parser.Y"
    {fr->getMarkerCompassEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1119:
#line 2665 "frame/parser.Y"
    {fr->getMarkerCompassLabelCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1120:
#line 2667 "frame/parser.Y"
    {fr->getMarkerCompassRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1121:
#line 2668 "frame/parser.Y"
    {fr->getMarkerCompassSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1122:
#line 2669 "frame/parser.Y"
    {fr->getMarkerCompositeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1123:
#line 2670 "frame/parser.Y"
    {fr->getMarkerCompositeAreaCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1124:
#line 2671 "frame/parser.Y"
    {fr->getMarkerCompositeOperationCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1125:
#line 2672 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1126:
#line 2673 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1127:
#line 2675 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1128:
#line 2677 "frame/parser.Y"
    {fr->getMarkerCpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1129:
#line 2679 "frame/parser.Y"
    {fr->getMarkerEllipseRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1130:
#line 2681 "frame/parser.Y"
    {fr->getMarkerEllipseAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1131:
#line 2683 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1132:
#line 2684 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1133:
#line 2686 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1134:
#line 2688 "frame/parser.Y"
    {fr->getMarkerEpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1135:
#line 2690 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1136:
#line 2691 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1137:
#line 2692 "frame/parser.Y"
    {fr->getMarkerLineArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1138:
#line 2693 "frame/parser.Y"
    {fr->getMarkerLineEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1139:
#line 2695 "frame/parser.Y"
    {fr->getMarkerLineLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1140:
#line 2697 "frame/parser.Y"
    {fr->getMarkerLineCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1141:
#line 2700 "frame/parser.Y"
    {fr->getMarkerMapLenFromRefCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1142:
#line 2703 "frame/parser.Y"
    {fr->getMarkerPointShapeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1143:
#line 2704 "frame/parser.Y"
    {fr->getMarkerPointSizeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1144:
#line 2705 "frame/parser.Y"
    {fr->getMarkerPointGlyphCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1145:
#line 2707 "frame/parser.Y"
    {fr->getMarkerPolygonPointCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer),(Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1146:
#line 2710 "frame/parser.Y"
    {fr->getMarkerProjectionPointsCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1147:
#line 2713 "frame/parser.Y"
    {fr->getMarkerProjectionLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1148:
#line 2716 "frame/parser.Y"
    {fr->getMarkerProjectionWidthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1149:
#line 2717 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1150:
#line 2718 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1151:
#line 2719 "frame/parser.Y"
    {fr->getMarkerRulerDistSpecCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1152:
#line 2721 "frame/parser.Y"
    {fr->getMarkerRulerLengthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1153:
#line 2723 "frame/parser.Y"
    {fr->getMarkerRulerPointCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1154:
#line 2725 "frame/parser.Y"
    {fr->getMarkerRulerSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1155:
#line 2726 "frame/parser.Y"
    {fr->getMarkerSelectedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1156:
#line 2728 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1157:
#line 2729 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1158:
#line 2730 "frame/parser.Y"
    {fr->getMarkerTextCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1159:
#line 2731 "frame/parser.Y"
    {fr->getMarkerTextRotateCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1160:
#line 2732 "frame/parser.Y"
    {fr->getMarkerTypeCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1161:
#line 2734 "frame/parser.Y"
    {fr->getMarkerVectorArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1162:
#line 2735 "frame/parser.Y"
    {fr->getMarkerVectorEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1163:
#line 2737 "frame/parser.Y"
    {fr->getMarkerVectorLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1164:
#line 2739 "frame/parser.Y"
    {fr->getMarkerVectorCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1165:
#line 2741 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1166:
#line 2742 "frame/parser.Y"
    {fr->getMarkerDashListCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1168:
#line 2744 "frame/parser.Y"
    {fr->getMarkerHighlitedNumberCmd();;}
    break;

  case 1169:
#line 2745 "frame/parser.Y"
    {fr->getMarkerNumberCmd();;}
    break;

  case 1170:
#line 2747 "frame/parser.Y"
    {fr->getMarkerPolygonSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1171:
#line 2749 "frame/parser.Y"
    {fr->getMarkerSegmentSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1172:
#line 2750 "frame/parser.Y"
    {fr->getMarkerPreserveCmd();;}
    break;

  case 1173:
#line 2751 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1175:
#line 2753 "frame/parser.Y"
    {fr->getMarkerSelectedNumberCmd();;}
    break;

  case 1177:
#line 2757 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1178:
#line 2758 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1179:
#line 2759 "frame/parser.Y"
    {fr->getMarkerIdCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1180:
#line 2760 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1181:
#line 2761 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1182:
#line 2762 "frame/parser.Y"
    {fr->getMarkerTagNumberCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1183:
#line 2764 "frame/parser.Y"
    {fr->getMarkerTagsCmd();;}
    break;

  case 1184:
#line 2765 "frame/parser.Y"
    {fr->getMarkerTagDefaultNameCmd();;}
    break;

  case 1185:
#line 2767 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd();;}
    break;

  case 1186:
#line 2768 "frame/parser.Y"
    {fr->getMarkerDashListCmd();;}
    break;

  case 1187:
#line 2771 "frame/parser.Y"
    {fr->getMarkerCentroidAutoCmd();;}
    break;

  case 1188:
#line 2772 "frame/parser.Y"
    {fr->getMarkerCentroidRadiusCmd();;}
    break;

  case 1189:
#line 2773 "frame/parser.Y"
    {fr->getMarkerCentroidIterationCmd();;}
    break;

  case 1190:
#line 2774 "frame/parser.Y"
    {fr->getMarkerCentroidOptionCmd();;}
    break;

  case 1191:
#line 2777 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd();;}
    break;

  case 1192:
#line 2778 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1193:
#line 2781 "frame/parser.Y"
    {fr->getMarkerSelectedCmd();;}
    break;

  case 1194:
#line 2782 "frame/parser.Y"
    {fr->getMarkerSelectedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1195:
#line 2785 "frame/parser.Y"
    {fr->getMarkerShowCmd();;}
    break;

  case 1196:
#line 2786 "frame/parser.Y"
    {fr->getMarkerShowTextCmd();;}
    break;

  case 1197:
#line 2789 "frame/parser.Y"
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

  case 1198:
#line 2802 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1199:
#line 2803 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1200:
#line 2807 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1201:
#line 2808 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1202:
#line 2812 "frame/parser.Y"
    {fr->markerLayerCmd(Base::CATALOG);;}
    break;

  case 1203:
#line 2813 "frame/parser.Y"
    {fr->markerLayerCmd(Base::FOOTPRINT);;}
    break;

  case 1204:
#line 2818 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(1) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(2) - (7)].integer), (Coord::SkyFrame)(yyvsp[(3) - (7)].integer), (Coord::SkyFormat)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), 0, propQMask, propQValue, taglist);;}
    break;

  case 1205:
#line 2822 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(2) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(3) - (8)].integer), (Coord::SkyFrame)(yyvsp[(4) - (8)].integer), (Coord::SkyFormat)(yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), 1, propQMask, propQValue, taglist);;}
    break;

  case 1206:
#line 2827 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1207:
#line 2829 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].str),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1208:
#line 2832 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1209:
#line 2834 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1210:
#line 2837 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (2)].str), "green");;}
    break;

  case 1211:
#line 2839 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (3)].str), (yyvsp[(3) - (3)].str));;}
    break;

  case 1212:
#line 2842 "frame/parser.Y"
    {fr->markerMoveCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1213:
#line 2843 "frame/parser.Y"
    {fr->markerFrontCmd();;}
    break;

  case 1214:
#line 2844 "frame/parser.Y"
    {fr->markerBackCmd();;}
    break;

  case 1215:
#line 2845 "frame/parser.Y"
    {fr->markerMoveBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1216:
#line 2846 "frame/parser.Y"
    {fr->markerMoveMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1217:
#line 2847 "frame/parser.Y"
    {fr->markerMoveEndCmd();;}
    break;

  case 1218:
#line 2849 "frame/parser.Y"
    {fr->markerMoveToCmd(Vector((yyvsp[(4) - (4)].vector)), (Coord::CoordSystem)(yyvsp[(2) - (4)].integer), (Coord::SkyFrame)(yyvsp[(3) - (4)].integer));;}
    break;

  case 1221:
#line 2856 "frame/parser.Y"
    {setProps(&currentProps,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1222:
#line 2857 "frame/parser.Y"
    {strncpy(currentColor,(yyvsp[(3) - (3)].str),16);;}
    break;

  case 1223:
#line 2858 "frame/parser.Y"
    {currentDash[0]=(yyvsp[(3) - (4)].integer);currentDash[1]=(yyvsp[(4) - (4)].integer);;}
    break;

  case 1224:
#line 2859 "frame/parser.Y"
    {currentWidth = (yyvsp[(3) - (3)].integer);;}
    break;

  case 1225:
#line 2860 "frame/parser.Y"
    {strncpy(currentFont,(yyvsp[(3) - (3)].str),32);;}
    break;

  case 1226:
#line 2861 "frame/parser.Y"
    {strncpy(currentText,(yyvsp[(3) - (3)].str),80);;}
    break;

  case 1229:
#line 2866 "frame/parser.Y"
    {(yyval.integer) = Marker::NONE;;}
    break;

  case 1230:
#line 2867 "frame/parser.Y"
    {(yyval.integer) = Marker::SELECT;;}
    break;

  case 1231:
#line 2868 "frame/parser.Y"
    {(yyval.integer) = Marker::HIGHLITE;;}
    break;

  case 1232:
#line 2869 "frame/parser.Y"
    {(yyval.integer) = Marker::DASH;;}
    break;

  case 1233:
#line 2870 "frame/parser.Y"
    {(yyval.integer) = Marker::FIXED;;}
    break;

  case 1234:
#line 2871 "frame/parser.Y"
    {(yyval.integer) = Marker::EDIT;;}
    break;

  case 1235:
#line 2872 "frame/parser.Y"
    {(yyval.integer) = Marker::MOVE;;}
    break;

  case 1236:
#line 2873 "frame/parser.Y"
    {(yyval.integer) = Marker::ROTATE;;}
    break;

  case 1237:
#line 2874 "frame/parser.Y"
    {(yyval.integer) = Marker::DELETE;;}
    break;

  case 1238:
#line 2875 "frame/parser.Y"
    {(yyval.integer) = Marker::INCLUDE;;}
    break;

  case 1239:
#line 2876 "frame/parser.Y"
    {(yyval.integer) = Marker::SOURCE;;}
    break;

  case 1240:
#line 2877 "frame/parser.Y"
    {(yyval.integer) = Marker::FILL;;}
    break;

  case 1243:
#line 2884 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1244:
#line 2885 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1246:
#line 2889 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(1) - (6)].str), (Base::MarkerFormat)(yyvsp[(2) - (6)].integer), (Coord::CoordSystem)(yyvsp[(3) - (6)].integer), (Coord::SkyFrame)(yyvsp[(4) - (6)].integer), (Coord::SkyFormat)(yyvsp[(5) - (6)].integer), (yyvsp[(6) - (6)].integer), 0);;}
    break;

  case 1247:
#line 2891 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(2) - (7)].str), (Base::MarkerFormat)(yyvsp[(3) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer), (Coord::SkyFormat)(yyvsp[(6) - (7)].integer), (yyvsp[(7) - (7)].integer), 1);;}
    break;

  case 1248:
#line 2892 "frame/parser.Y"
    {fr->markerSaveTemplateCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1249:
#line 2895 "frame/parser.Y"
    {fr->markerSelectAllCmd();;}
    break;

  case 1250:
#line 2896 "frame/parser.Y"
    {fr->markerSelectOnlyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1251:
#line 2897 "frame/parser.Y"
    {fr->markerSelectToggleCmd();;}
    break;

  case 1252:
#line 2898 "frame/parser.Y"
    {fr->markerSelectToggleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1253:
#line 2899 "frame/parser.Y"
    {fr->markerSelectFirstCmd();;}
    break;

  case 1254:
#line 2900 "frame/parser.Y"
    {fr->markerSelectLastCmd();;}
    break;

  case 1255:
#line 2903 "frame/parser.Y"
    {fr->markerShowCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1256:
#line 2904 "frame/parser.Y"
    {fr->markerShowTextCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1259:
#line 2912 "frame/parser.Y"
    {propQMask |= (yyvsp[(1) - (3)].integer); setProps(&propQValue,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1260:
#line 2915 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1261:
#line 2916 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1265:
#line 2923 "frame/parser.Y"
    {taglist.append(new Tag((yyvsp[(3) - (3)].str)));;}
    break;

  case 1266:
#line 2926 "frame/parser.Y"
    {cblist.append(
	new CallBack(fr->getInterp(),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str)));;}
    break;

  case 1267:
#line 2930 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1268:
#line 2931 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1269:
#line 2932 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1270:
#line 2933 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1271:
#line 2934 "frame/parser.Y"
    {fr->layerColorCmd(0,(yyvsp[(2) - (2)].str));;}
    break;

  case 1272:
#line 2935 "frame/parser.Y"
    {fr->layerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1273:
#line 2936 "frame/parser.Y"
    {fr->layerBlendCmd(0,(FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1274:
#line 2937 "frame/parser.Y"
    {fr->layerBlendCmd((yyvsp[(1) - (3)].integer),(FitsMask::MaskBlend)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1275:
#line 2938 "frame/parser.Y"
    {fr->layerTransparencyCmd(0,(yyvsp[(2) - (2)].real));;}
    break;

  case 1276:
#line 2939 "frame/parser.Y"
    {fr->layerTransparencyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 1277:
#line 2940 "frame/parser.Y"
    {fr->layerViewCmd(0,(yyvsp[(2) - (2)].integer));;}
    break;

  case 1278:
#line 2941 "frame/parser.Y"
    {fr->layerViewCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1279:
#line 2943 "frame/parser.Y"
    {fr->layerShowCmd(0);;}
    break;

  case 1280:
#line 2944 "frame/parser.Y"
    {fr->layerShowCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1281:
#line 2945 "frame/parser.Y"
    {fr->layerHideCmd(0);;}
    break;

  case 1282:
#line 2946 "frame/parser.Y"
    {fr->layerHideCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1283:
#line 2947 "frame/parser.Y"
    {fr->layerDeleteCmd(0);;}
    break;

  case 1284:
#line 2948 "frame/parser.Y"
    {fr->layerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1285:
#line 2949 "frame/parser.Y"
    {fr->layerUpCmd(0);;}
    break;

  case 1286:
#line 2950 "frame/parser.Y"
    {fr->layerUpCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1287:
#line 2951 "frame/parser.Y"
    {fr->layerDownCmd(0);;}
    break;

  case 1288:
#line 2952 "frame/parser.Y"
    {fr->layerDownCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1289:
#line 2953 "frame/parser.Y"
    {fr->layerTopCmd(0);;}
    break;

  case 1290:
#line 2954 "frame/parser.Y"
    {fr->layerTopCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1291:
#line 2955 "frame/parser.Y"
    {fr->layerBottomCmd(0);;}
    break;

  case 1292:
#line 2956 "frame/parser.Y"
    {fr->layerBottomCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1293:
#line 2959 "frame/parser.Y"
    {fr->maskClearCmd();;}
    break;

  case 1294:
#line 2960 "frame/parser.Y"
    {fr->maskColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1295:
#line 2961 "frame/parser.Y"
    {fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1296:
#line 2962 "frame/parser.Y"
    {fr->maskRangeCmd((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real));;}
    break;

  case 1297:
#line 2963 "frame/parser.Y"
    {fr->maskSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1298:
#line 2964 "frame/parser.Y"
    {fr->maskTransparencyCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1299:
#line 2965 "frame/parser.Y"
    {fr->maskBlendCmd((FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1300:
#line 2966 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1301:
#line 2972 "frame/parser.Y"
    {fr->orientCmd(Coord::XX);;}
    break;

  case 1302:
#line 2973 "frame/parser.Y"
    {fr->orientCmd(Coord::YY);;}
    break;

  case 1303:
#line 2974 "frame/parser.Y"
    {fr->orientCmd(Coord::XY);;}
    break;

  case 1304:
#line 2975 "frame/parser.Y"
    {fr->orientCmd(Coord::NORMAL);;}
    break;

  case 1305:
#line 2979 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1306:
#line 2980 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1307:
#line 2982 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1308:
#line 2987 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1310:
#line 2989 "frame/parser.Y"
    {fr->panBBoxCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1312:
#line 2991 "frame/parser.Y"
    {fr->panPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1313:
#line 2994 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1314:
#line 2996 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1315:
#line 3001 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1316:
#line 3004 "frame/parser.Y"
    {fr->panBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1317:
#line 3005 "frame/parser.Y"
    {fr->panMotionCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1318:
#line 3006 "frame/parser.Y"
    {fr->panEndCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1319:
#line 3009 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1320:
#line 3011 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->pannerCmd((Coord::CoordSystem)(yyvsp[(2) - (3)].integer),(Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1321:
#line 3015 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 1322:
#line 3016 "frame/parser.Y"
    {fr->updatePannerCmd();;}
    break;

  case 1323:
#line 3020 "frame/parser.Y"
    {fr->psColorSpaceCmd((PSColorSpace)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1324:
#line 3021 "frame/parser.Y"
    {fr->psLevelCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1325:
#line 3022 "frame/parser.Y"
    {fr->psResolutionCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1326:
#line 3023 "frame/parser.Y"
    {
	  // backward compatibility with backup
	;}
    break;

  case 1327:
#line 3029 "frame/parser.Y"
    {fr->precCmd((yyvsp[(1) - (9)].integer),(yyvsp[(2) - (9)].integer),(yyvsp[(3) - (9)].integer),(yyvsp[(4) - (9)].integer),(yyvsp[(5) - (9)].integer),(yyvsp[(6) - (9)].integer),(yyvsp[(7) - (9)].integer),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 1328:
#line 3030 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->precCmd((yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));
	;}
    break;

  case 1329:
#line 3036 "frame/parser.Y"
    {(yyval.integer) = BW;;}
    break;

  case 1330:
#line 3037 "frame/parser.Y"
    {(yyval.integer) = GRAY;;}
    break;

  case 1331:
#line 3038 "frame/parser.Y"
    {(yyval.integer) = RGB;;}
    break;

  case 1332:
#line 3039 "frame/parser.Y"
    {(yyval.integer) = CMYK;;}
    break;

  case 1335:
#line 3047 "frame/parser.Y"
    {fr->regionHighliteBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1336:
#line 3049 "frame/parser.Y"
    {fr->regionHighliteMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1337:
#line 3050 "frame/parser.Y"
    {fr->regionHighliteEndCmd();;}
    break;

  case 1338:
#line 3051 "frame/parser.Y"
    {fr->regionHighliteShiftEndCmd();;}
    break;

  case 1339:
#line 3055 "frame/parser.Y"
    {fr->regionSelectBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1340:
#line 3056 "frame/parser.Y"
    {fr->regionSelectMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1341:
#line 3057 "frame/parser.Y"
    {fr->regionSelectEndCmd();;}
    break;

  case 1342:
#line 3058 "frame/parser.Y"
    {fr->regionSelectShiftEndCmd();;}
    break;

  case 1343:
#line 3061 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::MIP;;}
    break;

  case 1344:
#line 3062 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AIP;;}
    break;

  case 1345:
#line 3063 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::FIP;;}
    break;

  case 1346:
#line 3066 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::NONE;;}
    break;

  case 1347:
#line 3067 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AZIMUTH;;}
    break;

  case 1348:
#line 3068 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::ELEVATION;;}
    break;

  case 1349:
#line 3071 "frame/parser.Y"
    {fr->revealCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1350:
#line 3072 "frame/parser.Y"
    {fr->revealClearCmd();;}
    break;

  case 1351:
#line 3075 "frame/parser.Y"
    {fr->setRGBChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1352:
#line 3076 "frame/parser.Y"
    {fr->setRGBSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1353:
#line 3077 "frame/parser.Y"
    {fr->setRGBViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1354:
#line 3081 "frame/parser.Y"
    {fr->setMultiColorSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1355:
#line 3084 "frame/parser.Y"
    {fr->setHLSChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1356:
#line 3085 "frame/parser.Y"
    {fr->setHLSChannelCmd("hue");;}
    break;

  case 1357:
#line 3086 "frame/parser.Y"
    {fr->setHLSChannelCmd("saturation");;}
    break;

  case 1358:
#line 3087 "frame/parser.Y"
    {fr->setHLSSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1359:
#line 3088 "frame/parser.Y"
    {fr->setHLSViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1360:
#line 3091 "frame/parser.Y"
    {fr->setHSVChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1361:
#line 3092 "frame/parser.Y"
    {fr->setHSVChannelCmd("hue");;}
    break;

  case 1362:
#line 3093 "frame/parser.Y"
    {fr->setHSVChannelCmd("saturation");;}
    break;

  case 1363:
#line 3094 "frame/parser.Y"
    {fr->setHSVChannelCmd("value");;}
    break;

  case 1364:
#line 3095 "frame/parser.Y"
    {fr->setHSVSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1365:
#line 3096 "frame/parser.Y"
    {fr->setHSVViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1366:
#line 3099 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1367:
#line 3100 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (2)].real))));;}
    break;

  case 1369:
#line 3102 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (2)].real))));;}
    break;

  case 1370:
#line 3103 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (3)].real))));;}
    break;

  case 1371:
#line 3106 "frame/parser.Y"
    {fr->rotateBeginCmd();;}
    break;

  case 1372:
#line 3107 "frame/parser.Y"
    {fr->rotateMotionCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1373:
#line 3108 "frame/parser.Y"
    {fr->rotateEndCmd();;}
    break;

  case 1379:
#line 3116 "frame/parser.Y"
    {fr->savePhotoCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1380:
#line 3119 "frame/parser.Y"
    {fr->savePixelMaskFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1381:
#line 3120 "frame/parser.Y"
    {fr->savePixelMaskChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1382:
#line 3121 "frame/parser.Y"
    {fr->savePixelMaskSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1383:
#line 3125 "frame/parser.Y"
    {fr->saveArrayFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1384:
#line 3127 "frame/parser.Y"
    {fr->saveArrayChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1385:
#line 3129 "frame/parser.Y"
    {fr->saveArraySocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1402:
#line 3150 "frame/parser.Y"
    {fr->saveFitsFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1403:
#line 3151 "frame/parser.Y"
    {fr->saveFitsChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1404:
#line 3152 "frame/parser.Y"
    {fr->saveFitsSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1405:
#line 3155 "frame/parser.Y"
    {fr->saveFitsTableFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1406:
#line 3156 "frame/parser.Y"
    {fr->saveFitsTableChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1407:
#line 3157 "frame/parser.Y"
    {fr->saveFitsTableSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1408:
#line 3160 "frame/parser.Y"
    {fr->saveFitsSliceFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1409:
#line 3161 "frame/parser.Y"
    {fr->saveFitsSliceChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1410:
#line 3162 "frame/parser.Y"
    {fr->saveFitsSliceSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1411:
#line 3165 "frame/parser.Y"
    {fr->saveFitsExtCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1412:
#line 3166 "frame/parser.Y"
    {fr->saveFitsExtCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1413:
#line 3167 "frame/parser.Y"
    {fr->saveFitsExtCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1415:
#line 3171 "frame/parser.Y"
    {fr->saveFitsMosaicFileCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1416:
#line 3172 "frame/parser.Y"
    {fr->saveFitsMosaicChannelCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1417:
#line 3173 "frame/parser.Y"
    {fr->saveFitsMosaicSocketCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1418:
#line 3176 "frame/parser.Y"
    {fr->saveFitsMosaicImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1419:
#line 3177 "frame/parser.Y"
    {fr->saveFitsMosaicImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1420:
#line 3178 "frame/parser.Y"
    {fr->saveFitsMosaicImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1421:
#line 3182 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1422:
#line 3184 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1423:
#line 3186 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1424:
#line 3189 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1425:
#line 3190 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1426:
#line 3191 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1427:
#line 3194 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1428:
#line 3195 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1429:
#line 3196 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1430:
#line 3200 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1431:
#line 3202 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1432:
#line 3204 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1433:
#line 3207 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1434:
#line 3208 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1435:
#line 3209 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1436:
#line 3212 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1437:
#line 3213 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1438:
#line 3214 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1439:
#line 3218 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1440:
#line 3220 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1441:
#line 3222 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1442:
#line 3225 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1443:
#line 3226 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1444:
#line 3227 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1445:
#line 3230 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1446:
#line 3231 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1447:
#line 3232 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1448:
#line 3235 "frame/parser.Y"
    {fr->saveFitsResampleFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1449:
#line 3236 "frame/parser.Y"
    {fr->saveFitsResampleChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1450:
#line 3237 "frame/parser.Y"
    {fr->saveFitsResampleSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1451:
#line 3241 "frame/parser.Y"
    {fr->saveNRRDFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1452:
#line 3243 "frame/parser.Y"
    {fr->saveNRRDChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1453:
#line 3245 "frame/parser.Y"
    {fr->saveNRRDSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1454:
#line 3249 "frame/parser.Y"
    {fr->saveENVIFileCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (FitsFile::ArchType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1455:
#line 3253 "frame/parser.Y"
    {fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real));;}
    break;

  case 1456:
#line 3255 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1457:
#line 3259 "frame/parser.Y"
    {fr->smoothDeleteCmd();;}
    break;

  case 1458:
#line 3262 "frame/parser.Y"
    {(yyval.integer) = Context::BOXCAR;;}
    break;

  case 1459:
#line 3263 "frame/parser.Y"
    {(yyval.integer) = Context::TOPHAT;;}
    break;

  case 1460:
#line 3264 "frame/parser.Y"
    {(yyval.integer) = Context::GAUSSIAN;;}
    break;

  case 1461:
#line 3265 "frame/parser.Y"
    {(yyval.integer) = Context::ELLIPTIC;;}
    break;

  case 1462:
#line 3268 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1463:
#line 3270 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(1) - (5)].integer),BBox((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1464:
#line 3272 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1465:
#line 3275 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(2) - (6)].integer),BBox((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 1467:
#line 3277 "frame/parser.Y"
    {fr->updateFitsCenterCmd();;}
    break;

  case 1468:
#line 3279 "frame/parser.Y"
    {fr->updateFitsCenterCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1469:
#line 3282 "frame/parser.Y"
    {fr->sliceCmd(2,(yyvsp[(1) - (1)].integer));;}
    break;

  case 1470:
#line 3283 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1471:
#line 3284 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].real), (Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1472:
#line 3287 "frame/parser.Y"
    {fr->warpCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1473:
#line 3288 "frame/parser.Y"
    {fr->warpToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1474:
#line 3292 "frame/parser.Y"
    {fr->wcsCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1476:
#line 3294 "frame/parser.Y"
    {fr->wcsResetCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1479:
#line 3299 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1480:
#line 3300 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1481:
#line 3301 "frame/parser.Y"
    {fr->wcsAppendTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1482:
#line 3304 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1483:
#line 3305 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1484:
#line 3306 "frame/parser.Y"
    {fr->wcsReplaceTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1485:
#line 3309 "frame/parser.Y"
    {fr->wcsAlignCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1486:
#line 3311 "frame/parser.Y"
    {
	  // used by backup
	  fr->wcsAlignCmd((yyvsp[(1) - (3)].integer), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1487:
#line 3316 "frame/parser.Y"
    {fr->wcsAlign2Cmd((yyvsp[(2) - (4)].integer), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1488:
#line 3317 "frame/parser.Y"
    {fr->wcsAlignPointerClearCmd();;}
    break;

  case 1489:
#line 3320 "frame/parser.Y"
    {
#ifdef __WIN32
	  fr->win32PrintCmd();
#endif
	;}
    break;

  case 1490:
#line 3327 "frame/parser.Y"
    {fr->zoomCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1491:
#line 3329 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1492:
#line 3331 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1493:
#line 3336 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(6) - (6)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 1495:
#line 3340 "frame/parser.Y"
    {fr->zoomToFitCmd(1);;}
    break;

  case 1496:
#line 3341 "frame/parser.Y"
    {fr->zoomToFitCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1497:
#line 3342 "frame/parser.Y"
    {fr->zoomToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1498:
#line 3344 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1499:
#line 3346 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1500:
#line 3351 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)), Vector((yyvsp[(6) - (6)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (6)].integer), (Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;


/* Line 1267 of yacc.c.  */
#line 12509 "frame/parser.C"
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


#line 3355 "frame/parser.Y"


static void setProps(unsigned short* props, unsigned short prop, int value)
{
  if (value)
    *props |= prop;
  else
    *props &= ~prop;
}

