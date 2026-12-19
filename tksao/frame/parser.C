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
#define YYLAST   5738

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  404
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  251
/* YYNRULES -- Number of rules.  */
#define YYNRULES  1510
/* YYNRULES -- Number of states.  */
#define YYNSTATES  3295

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
    4845,  4849,  4851,  4853,  4855,  4857,  4862,  4865,  4869,  4873,
    4876,  4880,  4883,  4886,  4889,  4893,  4897,  4901,  4904,  4908,
    4910,  4914,  4918,  4920,  4923,  4926,  4929,  4932,  4942,  4949,
    4951,  4953,  4955,  4957,  4960,  4963,  4967,  4971,  4973,  4976,
    4980,  4984,  4986,  4989,  4991,  4993,  4995,  4997,  4999,  5001,
    5003,  5005,  5008,  5011,  5016,  5019,  5022,  5025,  5028,  5031,
    5036,  5039,  5042,  5045,  5048,  5051,  5056,  5058,  5061,  5064,
    5067,  5071,  5073,  5075,  5077,  5080,  5083,  5086,  5089,  5092,
    5095,  5098,  5101,  5104,  5108,  5112,  5116,  5120,  5124,  5128,
    5130,  5133,  5136,  5139,  5143,  5146,  5150,  5154,  5158,  5162,
    5166,  5170,  5173,  5176,  5179,  5182,  5185,  5188,  5191,  5194,
    5197,  5200,  5203,  5206,  5209,  5212,  5216,  5220,  5224,  5227,
    5230,  5233,  5237,  5241,  5245,  5248,  5251,  5254,  5257,  5260,
    5263,  5267,  5271,  5275,  5278,  5281,  5284,  5287,  5290,  5293,
    5297,  5301,  5305,  5308,  5311,  5314,  5317,  5320,  5323,  5326,
    5329,  5332,  5336,  5340,  5344,  5349,  5356,  5359,  5361,  5363,
    5365,  5367,  5369,  5370,  5376,  5378,  5385,  5389,  5392,  5397,
    5399,  5402,  5405,  5408,  5412,  5416,  5419,  5422,  5425,  5428,
    5431,  5434,  5438,  5441,  5444,  5448,  5450,  5454,  5459,  5462,
    5464,  5467,  5473,  5480,  5487,  5490,  5492,  5495,  5498,  5504,
    5511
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
       4,   275,   406,   406,    -1,     4,   353,   408,    -1,   402,
      -1,   400,    -1,   392,    -1,   232,    -1,   406,   406,   406,
     406,    -1,   406,   406,    -1,   418,   406,   406,    -1,   416,
     423,   415,    -1,   339,   603,    -1,    42,   406,   406,    -1,
     221,   604,    -1,   267,   408,    -1,   406,   406,    -1,   418,
     406,   406,    -1,   416,   423,   415,    -1,    43,   406,   406,
      -1,   406,   406,    -1,   122,   406,   406,    -1,   408,    -1,
     359,   417,   423,    -1,     5,     4,     4,    -1,   348,    -1,
      78,   608,    -1,   193,     4,    -1,   281,     4,    -1,   292,
     406,    -1,     4,     4,     4,     4,     4,     4,     4,     4,
       4,    -1,     4,     4,     4,     4,     4,     4,    -1,    59,
      -1,   158,    -1,   283,    -1,    98,    -1,   168,   610,    -1,
     298,   611,    -1,    43,   406,   406,    -1,   221,   406,   406,
      -1,   122,    -1,   304,   122,    -1,    43,   406,   406,    -1,
     221,   406,   406,    -1,   122,    -1,   304,   122,    -1,   216,
      -1,    12,    -1,   137,    -1,   232,    -1,    36,    -1,   118,
      -1,     4,    -1,    70,    -1,    66,     5,    -1,   326,   416,
      -1,   353,     4,     4,     4,    -1,   326,   416,    -1,    66,
       5,    -1,    66,   172,    -1,    66,   291,    -1,   326,   416,
      -1,   353,     4,     4,     4,    -1,    66,     5,    -1,    66,
     172,    -1,    66,   291,    -1,    66,   351,    -1,   326,   416,
      -1,   353,     4,     4,     4,    -1,   406,    -1,   406,   106,
      -1,   221,   620,    -1,   339,   406,    -1,   339,   406,   106,
      -1,    43,    -1,   406,    -1,   122,    -1,    26,   623,    -1,
     139,   624,    -1,   397,   622,    -1,   237,   641,    -1,   123,
     642,    -1,   255,     5,    -1,   133,     5,    -1,    66,     5,
      -1,   314,     4,    -1,   133,     5,   434,    -1,    66,     5,
     434,    -1,   314,     4,   434,    -1,   283,    95,   631,    -1,
     174,    95,   634,    -1,   173,    95,   637,    -1,   625,    -1,
     178,   625,    -1,   327,   626,    -1,   310,   627,    -1,   129,
      95,   628,    -1,   219,   629,    -1,   283,   178,   632,    -1,
     283,    95,   633,    -1,   174,   178,   635,    -1,   174,    95,
     636,    -1,   173,   178,   638,    -1,   173,    95,   639,    -1,
     278,   640,    -1,   133,     5,    -1,    66,     5,    -1,   314,
       4,    -1,   133,     5,    -1,    66,     5,    -1,   314,     4,
      -1,   133,     5,    -1,    66,     5,    -1,   314,     4,    -1,
     133,     5,    -1,    66,     5,    -1,   314,     4,    -1,   178,
     630,    -1,   133,     5,     4,    -1,    66,     5,     4,    -1,
     314,     4,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     314,     4,    -1,   133,     5,   434,    -1,    66,     5,   434,
      -1,   314,     4,   434,    -1,   133,     5,    -1,    66,     5,
      -1,   314,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     314,     4,    -1,   133,     5,   434,    -1,    66,     5,   434,
      -1,   314,     4,   434,    -1,   133,     5,    -1,    66,     5,
      -1,   314,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     314,     4,    -1,   133,     5,   434,    -1,    66,     5,   434,
      -1,   314,     4,   434,    -1,   133,     5,    -1,    66,     5,
      -1,   314,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     314,     4,    -1,   133,     5,    -1,    66,     5,    -1,   314,
       4,    -1,   133,     5,   434,    -1,    66,     5,   434,    -1,
     314,     4,   434,    -1,   133,     5,     5,   434,    -1,   644,
       4,     4,   406,   406,   411,    -1,   644,     4,    -1,   108,
      -1,    55,    -1,   341,    -1,   152,    -1,   119,    -1,    -1,
       4,   406,   406,   406,   406,    -1,   236,    -1,   236,     4,
     406,   406,   406,   406,    -1,   139,   310,   646,    -1,   139,
      64,    -1,   139,    64,   406,   406,    -1,     4,    -1,     4,
       4,    -1,   406,   416,    -1,   406,   406,    -1,   339,   406,
     406,    -1,   417,   423,   424,    -1,    15,   651,    -1,   280,
       4,    -1,   277,   650,    -1,    23,   649,    -1,     4,     4,
      -1,     4,     5,    -1,   330,     4,     5,    -1,     4,     4,
      -1,     4,     5,    -1,   330,     4,     5,    -1,     4,    -1,
       4,   417,   423,    -1,   339,     4,   417,   423,    -1,   261,
      70,    -1,   266,    -1,   406,   406,    -1,   406,   406,    11,
     406,   406,    -1,   406,   406,    11,   418,   406,   406,    -1,
     406,   406,    11,   416,   423,   415,    -1,   339,   654,    -1,
     138,    -1,   138,   406,    -1,   406,   406,    -1,   406,   406,
      11,   406,   406,    -1,   406,   406,    11,   418,   406,   406,
      -1,   406,   406,    11,   416,   423,   415,    -1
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
    2982,  2985,  2986,  2987,  2988,  2991,  2993,  2994,  2999,  3001,
    3002,  3003,  3004,  3007,  3008,  3013,  3017,  3018,  3019,  3022,
    3023,  3028,  3029,  3032,  3034,  3035,  3036,  3041,  3043,  3049,
    3050,  3051,  3052,  3055,  3056,  3059,  3061,  3063,  3064,  3067,
    3069,  3070,  3071,  3074,  3075,  3076,  3079,  3080,  3081,  3084,
    3085,  3088,  3089,  3090,  3093,  3097,  3098,  3099,  3100,  3101,
    3104,  3105,  3106,  3107,  3108,  3109,  3112,  3113,  3114,  3115,
    3116,  3119,  3120,  3121,  3124,  3125,  3126,  3127,  3128,  3129,
    3132,  3133,  3134,  3137,  3139,  3141,  3143,  3144,  3145,  3148,
    3149,  3150,  3151,  3152,  3153,  3154,  3155,  3156,  3157,  3158,
    3159,  3160,  3163,  3164,  3165,  3168,  3169,  3170,  3173,  3174,
    3175,  3178,  3179,  3180,  3183,  3184,  3185,  3186,  3189,  3190,
    3191,  3194,  3196,  3198,  3202,  3203,  3204,  3207,  3208,  3209,
    3212,  3214,  3216,  3220,  3221,  3222,  3225,  3226,  3227,  3230,
    3232,  3234,  3238,  3239,  3240,  3243,  3244,  3245,  3248,  3249,
    3250,  3253,  3255,  3257,  3261,  3265,  3267,  3272,  3275,  3276,
    3277,  3278,  3281,  3282,  3285,  3287,  3289,  3290,  3291,  3295,
    3296,  3297,  3300,  3301,  3304,  3306,  3307,  3308,  3309,  3312,
    3313,  3314,  3317,  3318,  3319,  3322,  3323,  3328,  3330,  3333,
    3340,  3341,  3343,  3348,  3350,  3353,  3354,  3355,  3356,  3358,
    3363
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
       3,     1,     1,     1,     1,     4,     2,     3,     3,     2,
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
       0,    23,     0,     0,     0,     0,     0,  1273,     0,     0,
       0,     0,  1204,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1204,    45,     0,     0,     0,     0,    51,     0,
       0,     0,    55,  1472,    57,     0,     0,     0,     0,     0,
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
      35,     0,    37,     0,  1314,  1313,  1312,  1311,    39,     0,
       0,     0,     0,     0,   173,     0,    40,     0,  1332,     0,
    1329,    41,     0,     0,     0,     0,    44,     0,    43,    42,
       0,  1359,  1360,    47,     0,     0,     0,    48,     0,     0,
    1376,    49,     0,     0,     0,     0,     0,     0,    50,  1468,
    1467,  1471,  1470,  1469,    52,     0,    53,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    54,     0,     0,
    1474,    56,     0,     0,    58,     0,     0,     0,     0,   173,
      59,  1499,    60,     0,     0,    61,     1,     4,     5,   268,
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
     672,     0,   667,   655,    25,  1370,  1371,  1372,  1373,  1374,
       0,  1365,  1366,  1367,  1368,     0,     0,     0,   677,   676,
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
       0,     0,    34,     0,   136,     0,     0,  1305,  1300,  1306,
     139,   140,   138,   141,   137,  1301,     0,  1303,  1304,  1364,
      38,     0,     0,     0,     0,  1321,  1322,     0,   173,     0,
    1319,  1316,     0,     0,     0,   173,  1339,  1342,  1340,  1341,
    1333,  1334,  1335,  1336,     0,     0,     0,    46,  1361,  1362,
       0,  1381,  1383,  1382,  1378,  1379,  1377,     0,     0,     0,
       0,     0,     0,  1384,     0,  1388,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1385,  1399,
       0,     0,     0,  1387,  1389,     0,     0,     0,  1386,  1466,
    1357,  1358,  1356,   241,     0,   252,   237,     0,   254,   238,
       0,   256,   239,  1354,  1355,  1353,   240,   243,     0,     0,
       0,   246,   242,   244,   245,     0,     0,   236,     0,  1477,
       0,     0,     0,  1482,  1495,     0,     0,  1485,     0,     0,
    1488,     0,     0,  1487,  1486,   181,  1505,     0,  1504,  1500,
     269,   265,     0,   274,     0,   271,     0,   288,   291,   168,
     171,   172,   170,   169,   306,   307,   308,   296,   295,   311,
     313,   312,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   341,     0,     0,   333,   352,
       0,     0,     0,   173,     0,     0,     0,   371,   378,   100,
      97,    98,    99,   173,   380,   379,     0,     0,     0,     0,
       0,     0,     0,   393,     0,   389,   387,   386,   401,   455,
       0,     0,   458,   464,   474,   475,   470,   471,   476,   478,
     477,   472,   360,   361,   467,   466,   482,   481,     0,   486,
     491,     0,   507,   508,   492,   510,   499,   497,   502,   490,
       0,     0,   173,   173,   181,   181,   181,   173,     0,     0,
     173,   555,   537,   548,     0,   539,    84,   550,     0,     0,
     541,   543,   173,   560,     0,     0,   546,     0,     0,   423,
       0,   531,    88,    87,   525,     0,   586,   570,   569,   571,
     572,     0,     0,     0,     0,  1095,  1192,  1097,  1096,     0,
    1197,     0,  1175,     0,  1178,     0,     0,  1199,  1201,     0,
    1191,   430,   580,    84,   581,   582,   583,     0,   600,   602,
     619,   605,   621,   606,   623,   607,   613,   616,   614,   610,
     625,   604,     0,     0,   445,   631,   627,   629,   181,   656,
     668,   669,   670,   673,     0,     0,     0,   686,   674,     0,
       0,     0,  1280,  1278,  1282,  1284,   695,     0,     0,     0,
     194,   194,   188,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   191,   191,   188,     0,
       0,   188,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   739,   763,     0,     0,     0,   731,     0,     0,     0,
       0,   194,   188,     0,     0,   844,     0,     0,     0,   195,
     196,   847,     0,     0,     0,     0,   859,   860,   173,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   920,     0,     0,     0,     0,     0,   942,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   964,
       0,     0,   969,   970,     0,     0,     0,   991,   993,   992,
       0,   995,     0,     0,  1002,  1004,  1005,     0,  1040,     0,
       0,     0,     0,   863,   864,  1089,  1087,  1092,  1091,  1090,
    1088,  1093,     0,   868,     0,     0,  1083,  1082,   872,     0,
    1086,     0,   873,   874,   875,   876,     0,     0,     0,     0,
       0,   978,     0,     0,   979,  1220,     0,  1223,  1219,     0,
       0,     0,   980,  1012,   981,  1238,  1243,  1240,  1246,  1239,
    1237,  1244,  1241,  1235,  1242,  1236,  1245,     0,     0,   986,
       0,     0,     0,     0,   987,  1255,  1259,  1260,     0,  1257,
     988,     0,  1261,   989,  1009,     0,     0,     0,  1014,  1015,
    1016,  1307,  1308,     0,  1310,  1302,  1320,     0,     0,  1327,
    1323,     0,     0,     0,  1318,  1317,  1331,  1330,     0,     0,
    1347,     0,     0,  1343,     0,  1351,     0,     0,  1344,     0,
    1380,   230,   230,     0,     0,     0,   230,     0,  1413,     0,
    1412,     0,     0,     0,     0,  1400,     0,     0,     0,     0,
    1404,     0,     0,     0,  1411,     0,     0,     0,     0,     0,
    1402,  1414,     0,     0,     0,  1401,   230,   230,   230,  1391,
    1390,  1392,     0,   253,   255,   257,   247,     0,   250,   249,
     248,     0,   258,     0,     0,    63,     0,  1476,     0,  1483,
     173,  1498,     0,  1489,  1490,     0,  1492,  1493,     0,   182,
     183,  1484,  1506,  1507,     0,   261,     0,   275,     0,     0,
       0,     0,   310,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   331,   330,     0,   340,   342,     0,     0,
       0,     0,     0,     0,   367,     0,   173,     0,     0,     0,
       0,     0,   173,     0,   392,     0,   391,   462,   461,     0,
       0,     0,   504,   173,     0,   181,   515,   513,   517,   521,
       0,     0,     0,   181,     0,   556,   540,     0,   551,   553,
     184,     0,     0,   422,     0,     0,    63,     0,   530,    86,
      85,     0,     0,  1110,     0,     0,     0,     0,     0,     0,
    1122,     0,     0,     0,  1172,     0,     0,     0,  1141,  1142,
       0,     0,     0,     0,     0,  1155,     0,  1161,  1162,  1164,
    1166,     0,  1171,  1183,  1184,  1185,     0,  1187,     0,  1193,
    1195,  1196,  1194,  1094,     0,  1174,     0,  1173,  1109,     0,
       0,  1179,     0,  1181,     0,  1180,  1202,  1182,  1189,     0,
       0,     0,   617,   615,   444,     0,     0,  1375,  1369,   684,
     685,     0,   682,   678,     0,   194,   194,   194,   701,   702,
     190,   189,     0,   194,   194,   194,     0,   709,   708,   707,
     194,     0,   719,   191,   194,   194,   194,   192,   193,   194,
     194,     0,   194,   194,     0,   191,     0,   732,     0,   738,
       0,   737,   736,   735,     0,     0,     0,   762,     0,   761,
       0,   734,   733,     0,     0,     0,     0,   191,   191,   188,
       0,     0,   188,     0,     0,     0,   194,   194,   836,     0,
     194,   194,     0,   845,   194,     0,     0,   194,     0,     0,
     220,   221,   222,   223,   224,   225,     0,    92,    93,    91,
     882,     0,     0,     0,     0,     0,  1033,  1031,  1026,     0,
    1036,  1020,  1037,  1023,  1035,  1029,  1018,  1032,  1021,  1019,
    1038,  1034,     0,     0,   896,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   930,     0,     0,     0,     0,   941,   943,     0,
       0,     0,   949,   948,     0,     0,     0,   209,     0,     0,
       0,   173,     0,   960,     0,     0,     0,     0,   965,   966,
     967,     0,     0,     0,     0,   974,   990,   994,   996,   999,
     998,     0,     0,     0,  1003,   881,  1041,  1043,     0,  1042,
     866,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1075,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   870,  1017,     0,
       0,     0,     0,   977,     0,   173,  1216,  1214,  1212,     0,
       0,   173,  1218,   982,     0,     0,     0,     0,  1254,     0,
       0,  1262,  1007,  1008,     0,  1010,  1309,  1326,  1328,  1325,
    1324,  1315,     0,     0,     0,  1348,     0,     0,  1352,  1363,
     232,   233,   234,   235,   231,  1394,  1393,     0,     0,     0,
    1398,     0,     0,     0,  1397,     0,     0,     0,  1396,  1395,
     230,     0,     0,     0,  1403,     0,     0,     0,  1410,     0,
       0,     0,  1409,     0,     0,     0,  1408,     0,     0,     0,
    1407,     0,     0,     0,     0,     0,  1424,     0,  1459,  1458,
    1460,     0,     0,     0,  1406,     0,     0,     0,  1405,  1419,
    1418,  1420,  1416,  1415,  1417,  1462,  1461,  1463,     0,   251,
       0,     0,  1478,  1480,  1481,     0,  1496,   173,  1491,  1494,
       0,     0,   173,     0,     0,     0,   272,     0,     0,     0,
       0,   314,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   363,   362,     0,     0,   354,   365,
     173,   368,   372,     0,   383,   385,   384,   382,   173,   390,
       0,     0,     0,   181,   173,     0,     0,     0,     0,   535,
     549,   558,     0,   552,   186,   187,   185,   545,     0,   561,
       0,     0,   528,   533,    84,     0,     0,     0,     0,     0,
       0,   173,  1111,     0,     0,     0,  1116,     0,   173,     0,
    1123,  1124,  1125,     0,  1127,  1129,  1128,  1130,  1131,     0,
       0,     0,  1137,     0,  1143,  1144,     0,     0,     0,  1150,
    1148,  1149,     0,     0,     0,     0,  1156,  1157,     0,     0,
    1160,  1163,  1165,  1167,  1168,     0,     0,  1186,  1188,     0,
    1108,  1098,  1198,  1099,     0,     0,  1200,  1190,   584,     0,
       0,   636,   637,     0,   679,   683,     0,   698,   699,   700,
     194,   704,   705,   706,     0,     0,     0,   713,   714,   188,
       0,     0,     0,   840,     0,   194,   720,   721,   722,   723,
     725,   191,   728,   729,     0,   194,     0,     0,     0,   191,
     191,   188,     0,     0,     0,     0,     0,     0,     0,   191,
     191,   188,     0,     0,   188,     0,     0,     0,     0,   191,
     191,   188,     0,     0,     0,     0,   760,     0,   764,     0,
       0,     0,     0,     0,   191,   191,   188,     0,     0,   188,
       0,     0,     0,     0,     0,   191,   191,   188,     0,     0,
     188,     0,   191,   740,   741,   742,   743,   745,     0,   748,
     749,     0,   191,     0,     0,   834,   835,   194,   838,   839,
     846,   848,     0,   194,   842,     0,     0,   879,   173,   883,
       0,     0,     0,     0,     0,     0,     0,  1025,  1022,  1028,
    1027,  1024,  1030,     0,     0,     0,   197,   199,   208,   204,
     201,   202,   198,   200,   205,   203,   207,   206,     0,     0,
       0,   173,   903,   902,   904,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   975,   921,
     922,   923,     0,   927,   924,   926,     0,     0,   932,   931,
     933,     0,     0,     0,     0,     0,     0,     0,   173,   173,
     947,   957,   215,   211,   216,   210,   213,   212,   217,   214,
     955,   956,   173,     0,     0,   959,   961,   173,   173,     0,
     968,   971,   972,   173,   173,   997,  1001,   880,  1044,   867,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1076,  1203,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1074,
       0,     0,     0,     0,     0,   877,   878,   173,   181,  1217,
       0,     0,  1221,  1222,     0,     0,   984,     0,   173,     0,
    1256,  1258,  1006,     0,  1345,  1346,  1349,  1350,   230,   230,
     230,   230,   230,   230,   230,   230,   230,  1464,  1422,  1421,
    1423,  1456,  1455,  1457,  1453,  1452,  1454,  1447,  1446,  1448,
    1444,  1443,  1445,  1426,  1425,  1429,  1428,  1430,  1427,  1438,
    1437,  1439,  1435,  1434,  1436,     0,     0,  1473,     0,  1497,
       0,   173,     0,  1501,     0,     0,   276,     0,   273,     0,
       0,     0,     0,     0,   322,     0,     0,     0,     0,     0,
       0,   329,     0,     0,     0,   173,     0,   369,     0,     0,
     375,   167,   160,     0,   483,     0,   511,   181,   184,     0,
       0,   524,     0,   562,   563,     0,   527,     0,     0,     0,
       0,     0,     0,   173,  1112,   184,   184,   184,   173,  1117,
     184,   181,   184,   184,   173,  1132,   184,   184,   184,   173,
    1138,   184,   184,   173,     0,   173,   184,   173,   184,   184,
     173,   184,   173,     0,  1176,  1177,     0,     0,   635,     0,
     703,   710,   711,   712,     0,   716,   717,   718,   194,   724,
     194,   191,   730,   751,   752,   753,   754,   755,     0,   757,
     758,   191,   191,   814,   815,   816,   817,   819,     0,   822,
     823,     0,   191,   825,   826,   827,   828,   829,     0,   831,
     832,   191,     0,     0,     0,   191,   191,   188,     0,     0,
       0,     0,     0,     0,   191,   191,   188,     0,     0,     0,
       0,     0,     0,   191,   191,   188,     0,     0,     0,   191,
     194,   194,   194,   194,   194,     0,   194,   194,     0,   191,
     191,   194,   194,   194,   194,   194,     0,   194,   194,     0,
     191,   744,   191,     0,   750,     0,     0,   837,   194,   849,
     194,     0,   884,   184,     0,     0,   184,     0,     0,     0,
     894,   184,   897,   898,   899,   184,   901,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     925,   928,   929,     0,   184,     0,     0,     0,   944,   945,
       0,     0,   181,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1247,  1073,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   173,     0,     0,
      89,     0,     0,  1084,  1085,   181,     0,     0,     0,  1224,
     983,   985,   181,   173,  1338,  1450,  1449,  1451,  1441,  1440,
    1442,  1432,  1431,  1433,  1465,     0,  1475,  1508,     0,     0,
    1503,  1502,   277,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   318,     0,     0,     0,     0,   355,   366,   373,
     184,   484,   489,   512,   514,     0,   522,   557,   173,     0,
       0,     0,     0,     0,     0,   173,  1105,  1113,  1115,  1114,
    1118,  1119,  1120,  1121,  1126,  1133,  1134,  1135,  1136,  1139,
    1140,  1145,   181,   184,   181,  1153,   181,  1154,  1158,   181,
    1169,   181,   173,     0,   173,     0,   634,     0,   715,   841,
     726,   194,   191,   759,   818,   191,     0,   824,   191,   833,
     194,   194,   194,   194,   194,     0,   194,   194,   191,   194,
     194,   194,   194,   194,     0,   194,   194,   191,   194,   194,
     194,   194,   194,     0,   194,   194,   191,   194,   774,   775,
     776,   777,   779,   191,   782,   783,     0,   194,   194,   803,
     804,   805,   806,   808,   191,   811,   812,     0,   194,   746,
     191,   851,   852,   850,   843,   173,   886,     0,   184,   888,
       0,   173,     0,   895,   900,   173,     0,   909,   910,   911,
     912,   916,   917,   913,   914,   915,     0,     0,   184,   936,
       0,   173,     0,     0,   950,     0,   184,     0,     0,   184,
     184,     0,  1000,     0,   218,   218,     0,     0,   218,     0,
     218,  1203,     0,     0,     0,     0,     0,     0,     0,     0,
    1248,  1226,     0,  1233,  1234,     0,   218,   218,     0,     0,
       0,     0,     0,  1203,     0,     0,     0,  1203,     0,  1077,
       0,     0,     0,  1203,    90,     0,   218,     0,  1250,   173,
     173,     0,   181,     0,   259,  1510,  1509,     0,     0,   281,
       0,     0,     0,     0,     0,   326,     0,     0,     0,     0,
       0,   376,   523,     0,   395,     0,  1101,     0,   226,     0,
    1106,  1146,  1147,  1151,  1152,  1159,  1170,  1107,   437,     0,
     395,     0,   727,   756,   820,   191,   830,   765,   766,   767,
     768,   769,   191,   771,   772,   194,   794,   795,   796,   797,
     798,   191,   800,   801,   194,   785,   786,   787,   788,   789,
     191,   791,   792,   194,   778,   194,   191,   784,   807,   194,
     191,   813,   747,     0,   184,   889,     0,     0,     0,     0,
       0,   918,   919,   934,     0,     0,     0,   946,   951,     0,
     953,     0,   962,   963,   954,   184,     0,   219,  1203,  1203,
      89,     0,  1203,     0,  1203,  1045,   173,     0,     0,     0,
       0,     0,     0,     0,  1225,     0,     0,  1203,  1203,    89,
       0,     0,     0,  1203,  1203,  1049,  1203,     0,     0,  1050,
    1203,  1080,  1078,  1079,  1054,  1203,  1203,  1250,  1266,     0,
    1215,  1213,  1252,     0,     0,     0,     0,   283,   316,   317,
       0,     0,     0,   315,   343,   344,     0,   395,   396,   398,
     397,   448,     0,     0,   227,   229,   228,  1103,  1104,   395,
     450,     0,   821,   194,   773,   194,   802,   194,   793,   780,
     194,   809,   194,     0,   885,   184,   184,     0,   184,     0,
     184,   184,     0,   952,   184,     0,  1203,  1060,  1056,  1203,
       0,  1061,     0,  1055,  1203,     0,  1228,     0,  1231,  1271,
    1232,  1230,  1227,     0,  1058,  1057,  1203,     0,     0,  1203,
    1062,  1052,  1048,  1203,   173,  1051,  1053,  1059,  1266,  1210,
       0,     0,  1251,  1264,  1253,  1337,     0,     0,   324,   325,
     323,   356,   359,   357,     0,     0,   449,  1100,   173,   451,
     681,   770,   799,   790,   781,   810,   184,   887,   893,     0,
     908,   905,   935,   940,     0,   958,     0,  1067,  1047,    89,
       0,  1065,     0,  1229,     0,  1046,    89,     0,  1063,  1066,
       0,  1211,  1268,  1270,     0,  1263,     0,     0,     0,     0,
       0,     0,   226,     0,   890,   173,   906,   937,   973,  1203,
       0,  1272,     0,  1203,     0,   184,  1269,  1265,   282,     0,
       0,     0,     0,     0,  1102,   862,   173,   891,   907,   173,
     938,  1069,     0,  1203,  1068,     0,     0,   284,   348,     0,
     347,     0,   892,   939,    89,  1070,    89,  1203,   346,   345,
    1203,  1203,  1064,  1072,  1071
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    59,  1719,   184,   166,  1114,  2933,  2934,   501,   502,
     503,   504,   167,   168,   169,   855,   762,   102,   994,   524,
    1481,  2027,  1642,  1659,  1241,  2248,  2300,  3048,  1716,  3117,
    1895,   397,   952,  1459,   936,   939,   942,   957,    69,   421,
     427,   431,   434,    75,   438,    82,   454,   450,   444,   461,
      92,   471,   103,  1505,   112,   479,   482,   485,   487,   560,
    1064,  1996,   489,   492,   495,   119,   511,   170,   172,  3111,
     188,   191,   236,  1109,  1164,   548,  1052,   551,   561,  1056,
    1061,   563,   565,  1067,   569,  1069,   583,  1074,  1076,   586,
     590,   594,   596,   599,   603,   639,   635,  1558,   617,  1095,
    1100,  1092,  1546,  1106,   620,   647,   658,  1117,   663,   668,
     660,   631,   627,   673,   682,  1159,  1623,  1151,  1153,  1155,
    1161,   688,  1166,   239,   690,  2103,   258,   693,   695,   699,
     704,   713,   276,  1633,   728,   303,   772,  1647,   777,   785,
    1226,  1667,  1221,  2166,  1679,  1677,  2168,  1222,  1669,  1671,
     791,   775,   802,   795,   799,   789,   305,   313,   315,   842,
    1314,  1742,  1303,  1847,  2331,  2349,  1318,  1322,  1312,  1141,
    1603,  1607,  1615,  1617,  2670,   321,  1331,  1334,  1342,  2910,
    2911,  2912,  2671,  3088,  3089,  1364,  1370,  1373,  3182,  3183,
    3179,  3180,  3232,  2913,  2914,   292,   330,   338,   346,   870,
     865,   351,   356,   358,   880,   887,  1403,  1408,   946,   933,
     363,   367,   332,   268,   264,   371,   894,   378,   928,   903,
     918,   919,  1445,  1440,  1914,  1430,  1936,  1908,  1948,  1944,
    1904,  1930,  1926,  1900,  1922,  1918,  1434,   923,   905,   384,
     385,   401,  1467,   404,   410,   970,   973,   967,   412,   415,
     978
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -3026
static const yytype_int16 yypact[] =
{
    5172,    54,   547,    41, -3026, -3026,  1401,  -143,  1251,   646,
     787,   148,   858,   183,   432,   197,   199,   466,  5312,   961,
    2038, -3026,   184,    94,   175,  1517,   227,   588,  1067,    25,
     142,   619,   531,   537,   318,   567,   873,  3684,    42,   779,
     683,   554,   531, -3026,   159,   210,    28,    22, -3026,   132,
     724,  1465, -3026,   648, -3026,    92,  4210,   398,   101,   840,
     166,  1210,   578,   921,  1015,   105,   956,    53,   154, -3026,
   -3026, -3026,   698,   762,   868, -3026,   485,    79,   432,   516,
     975,   617, -3026,  1019,   868, -3026, -3026,   868,   868,   615,
    1098,   868, -3026, -3026,   868, -3026, -3026,   868, -3026, -3026,
   -3026, -3026, -3026, -3026,   544,    71,  1121,  1100,  1135,  1144,
     598,   841, -3026,   868,  1584,   868,   868,    98,   868, -3026,
   -3026, -3026,   941, -3026, -3026, -3026, -3026,  4591, -3026, -3026,
   -3026, -3026, -3026, -3026,   868, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,  1626, -3026,   868,
   -3026,  1166, -3026, -3026,   432,   432,   432,   432,   432,   432,
     432,   432,   432,   432, -3026, -3026, -3026, -3026, -3026,  1050,
    1181, -3026,  1132,  1792,   497,   174,   926,  1056,  1126,  4170,
     689,  3931,  1196,  1229,  4591,  2430, -3026,   747,   656,  1195,
    1264,  1182,   235,   236,  1112,   738,  1285,   269,   531,  1580,
   -3026,   979,  1241, -3026,  1072,   990,   248, -3026,   178, -3026,
     900, -3026,    61,  1246,   660, -3026, -3026,  4829, -3026, -3026,
   -3026,  1275,  1270,  1319, -3026, -3026, -3026, -3026,   103, -3026,
   -3026, -3026, -3026,  -105, -3026, -3026,  4829,  4265, -3026,  1349,
   -3026,    36,  4829,  1354, -3026,    52,  4829,  1366, -3026,   115,
   -3026,  1367,  1383,   596, -3026,   868, -3026,  1396,  1304,  2299,
   -3026,  1397, -3026, -3026, -3026, -3026,  1406, -3026, -3026,   868,
   -3026,   432, -3026,  1422,    62,   125,  1425,   902,  1036,  1436,
      49,    81,   229, -3026, -3026, -3026,  1441,  1443,   432,   432,
     868,   868, -3026, -3026,  1446, -3026, -3026, -3026, -3026, -3026,
   -3026,  2861,   258,  2299, -3026,  1448,    45,   868,  4829,   868,
   -3026,  4829, -3026,  1454, -3026, -3026, -3026, -3026, -3026,   868,
    1328,   432,  3763,   868,  1626,   868, -3026,  1458, -3026,  5352,
   -3026, -3026,  1047,  1460,  1478,   868, -3026,  1480, -3026, -3026,
     446, -3026, -3026, -3026,  1485,  4829,  1489, -3026,  1463,   868,
    1390, -3026,   987,  1370,  1869,   182,  1518,   561, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026,  1521, -3026,    20,   215,   313,
     405,   937,   868,   172,  1525,   868,    86, -3026,   868,    15,
    1529, -3026,   868,   868, -3026,    14,    31,    38,  1532,  1626,
   -3026, -3026, -3026,   917,   868, -3026, -3026, -3026, -3026, -3026,
     868, -3026,  1535,  1540, -3026,   868,  1364, -3026, -3026, -3026,
   -3026, -3026, -3026,   868, -3026,   432, -3026,   868, -3026, -3026,
     548,   548, -3026,  1536, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026,  1320,   868,   868,  1544,  1546,
    1548, -3026, -3026,   868,   868,   868,   868,   868,   868,  1579,
     868, -3026,  1586,   868,   868, -3026,  1601,  1604,  1610, -3026,
    1619, -3026, -3026,  1620,  1628, -3026,   223, -3026,  1625, -3026,
    4829,  1017, -3026,   167, -3026, -3026,   868, -3026, -3026, -3026,
     868,  1583,  1624,  1624,  4829,   868,   868,   868,   868,   868,
     868, -3026,   868,  4591,  1584,   868,   868, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026,  1584,   868, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,  1637, -3026, -3026,
    1334,   594, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
    1266, -3026,   413, -3026, -3026, -3026,  1452, -3026,   630,   968,
     968, -3026, -3026, -3026,  1658, -3026, -3026,  1660, -3026, -3026,
     287,   860, -3026,  1464, -3026, -3026, -3026, -3026,  1477, -3026,
    1663, -3026,  1626, -3026,   868,   868, -3026,  4829,  4829,  1626,
   -3026, -3026,  1626, -3026, -3026, -3026, -3026,  1626, -3026, -3026,
    4829,  1626,   868, -3026, -3026,  4829, -3026,  1667,   592,  1449,
      13, -3026, -3026,  1450,  4829,    35, -3026, -3026, -3026, -3026,
   -3026, -3026,  1671,  1674, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026,  1669, -3026,  1455, -3026,   566, -3026,   868, -3026,
   -3026,  1680,  1680, -3026, -3026,  1680,  1680, -3026,  1023, -3026,
    1681, -3026,  1461,  1683,  1686, -3026, -3026,  1687, -3026, -3026,
   -3026, -3026, -3026, -3026,    61, -3026, -3026, -3026, -3026, -3026,
   -3026,  1479,  1483, -3026, -3026,  1635,  1638,  1640, -3026, -3026,
      57,  1467, -3026,   868,  1704,  1471, -3026,  5352, -3026,  1626,
   -3026, -3026,  1720, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,  4829,  4829,  4829,
   -3026,  4829, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
    1730, -3026, -3026, -3026, -3026,  1733,  1734,   432, -3026, -3026,
    1735,  1738,  1519,   868, -3026,  2299, -3026,  1742, -3026, -3026,
   -3026, -3026, -3026,   868, -3026,   432, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,  1744,   697,  1654,
    1657,  1664, -3026,  1748,  5352, -3026,  1750, -3026,   957,  1666,
      80,   128,  3232,   546,  1753, -3026,  1759, -3026,  1760, -3026,
     265, -3026,  1761,  5352,  1765, -3026,   993,  5352,  1769, -3026,
    1770,  5352, -3026,  1772, -3026, -3026, -3026,   868, -3026,  5352,
    4720,  1951,  1445,   591,  1773,   460,  1672, -3026, -3026, -3026,
    1775,    34,   491,  1779,  1781,    11,   868,   410,   463,   212,
    4829,   432,  2304,   540,   129,   494,   428,    48, -3026,  1768,
    1776,  1787, -3026,  1788,  1111,   868,   432, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026,   868, -3026, -3026, -3026,
   -3026,   868,   868,   868,   868, -3026, -3026,   868,  1626,   868,
   -3026,   868,  1584,   868,  1791,  1626, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026,  1794,    82,   569, -3026, -3026, -3026,
    1796, -3026, -3026, -3026, -3026,  1690, -3026,  1797,  1799,  1710,
    1711,  1713,  1808, -3026,  1809, -3026,  1812,  1725,  1818,   559,
     625,   568,   505,   576,   889,   608,  1823,   624, -3026, -3026,
    1824,  1825,  1830, -3026, -3026,  1838,  1839,  1848, -3026,  1849,
   -3026, -3026, -3026, -3026,  1853, -3026, -3026,  1854, -3026, -3026,
    1858, -3026, -3026, -3026, -3026, -3026, -3026, -3026,   868,   417,
     868, -3026, -3026, -3026, -3026,   868,   868, -3026,   868,   868,
    1148,   868,   868, -3026,  5352,  1784,  1860, -3026,  1168,  1864,
   -3026,  1282,  1865, -3026, -3026,   366,   868,   868, -3026,  1861,
   -3026, -3026,  1868,  1510,   868,  1863,   782, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026,  1871,  1873,   868,   868,   868,   868,   868,  1874,
     868,  1877,   868,  1391,  1880,  1875,   780,  1882, -3026, -3026,
     432,  1883,  1892,  1626,  1893,  4829,  1895, -3026, -3026, -3026,
   -3026, -3026, -3026,  1626, -3026, -3026,   868,   868,   868,  4829,
     868,  1584,   868, -3026,   868, -3026, -3026, -3026, -3026, -3026,
    1897,  1898, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026,   689, -3026,   868, -3026,
   -3026,  1904, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
    4829,   868,  1626,  1626,   366,   366,   366,  1626,  1584,   868,
    1626, -3026, -3026, -3026,   868, -3026,   566,  1722,  1910,  1912,
   -3026, -3026,  1626, -3026,  1719,  1746, -3026,  1921,  1926, -3026,
    1922,  1299,  1900,  1902, -3026,   868, -3026, -3026, -3026, -3026,
   -3026,  4733,   577,  1630,   935, -3026, -3026, -3026, -3026,   868,
     685,  1403, -3026,  1647, -3026,  2304,  1648,   722,  1616,   119,
   -3026, -3026, -3026,   566, -3026, -3026, -3026,   868, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,  1629, -3026, -3026,
   -3026, -3026,   868,  1947, -3026, -3026, -3026, -3026,   366, -3026,
   -3026, -3026, -3026, -3026,  1955,  1957,  4764, -3026, -3026,  1959,
    1964,   868, -3026, -3026, -3026, -3026, -3026,  1968,  1971,  1976,
      -5,    -5,   -42,  1960,  1980,  1981,  1985,  1985,  1985,  1988,
    1990,  1685,  1688,  1996,  1998,  1999,   504,   504,   -42,  2001,
    2003,   -42,  2004,  2007,  2010,  2011,  2010,  2011,  5313,  2012,
    2013, -3026, -3026,  2010,  2011,  1045, -3026,  2016,  2017,  2019,
    2022,    -5,   -42,  2018,  2026, -3026,  2027,  2028,  2030, -3026,
   -3026, -3026,  2031,  2025,  2035,  2039, -3026, -3026,  1626,  1430,
    1652,  1771,  1777,  1780,  1934,  3111,  1782,  2050,    37,    12,
    1942,   994,  2056,  1386,  2020,  1790,  1793,  1945,  2057,  1826,
     138,    65,   -13,  -111,  4829,  2304,  2023,   -65,  1798,  1828,
    2068,   191, -3026, -3026,   770,  2072,  2074, -3026, -3026, -3026,
    2075,  1835,    69,  2304,  1842, -3026, -3026,  2021, -3026,   432,
    2082,  2083,   868, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026,    19, -3026,  2997,  2085, -3026, -3026, -3026,   868,
   -3026,   868, -3026, -3026, -3026, -3026,   868,   868,   868,   460,
    4829, -3026,  2089,  1377, -3026, -3026,   868, -3026, -3026,   868,
    4829,   868, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,   432,   868, -3026,
     868,   460,  2091,  2094, -3026, -3026, -3026, -3026,   868,   868,
   -3026,   432, -3026, -3026, -3026,   217,  2095,  2096, -3026, -3026,
   -3026, -3026, -3026,   868, -3026, -3026, -3026,   868,   868, -3026,
   -3026,  1584,   868,   868, -3026, -3026, -3026, -3026,  2100,   868,
   -3026,   868,  1983, -3026,   868, -3026,   868,  1984, -3026,  2104,
   -3026,  1316,  1316,   629,   750,   756,  1316,  2106, -3026,   773,
   -3026,   833,   836,   850,   852, -3026,  2107,  2108,   880,  2105,
   -3026,  2109,  2110,  2112, -3026,   882,   884,  2113,  2115,  2117,
   -3026, -3026,  2120,  2123,  2118, -3026,  1316,  1316,  1316, -3026,
   -3026, -3026,   868, -3026, -3026, -3026, -3026,   868, -3026, -3026,
   -3026,   868, -3026,   868,   868,  1193,  4829, -3026,   868, -3026,
    1626, -3026,  5352, -3026, -3026,  2126, -3026, -3026,  2129, -3026,
   -3026, -3026, -3026,  2124,  3763, -3026,   868,  2127,   868,   868,
     868,  1278, -3026,  2133,   868,   868,  2135,   868,   868,  2138,
     868,  2139,   868, -3026, -3026,  1391, -3026, -3026,  2140,  2141,
      50,  2144,   432,   432, -3026,  4829,  1626,  2136,   868,  2146,
    2147,  2150,  1626,  4829, -3026,   868, -3026, -3026, -3026,   868,
     868,   868, -3026,  1626,  4829,   366, -3026, -3026, -3026, -3026,
    1584,   868,  2151,   366,   868,   657, -3026,  2153, -3026, -3026,
    1001,  3262,   868, -3026,   868,  2155,  2162,   868, -3026, -3026,
   -3026,  2158,  1442,  4591,  1843,  1894,  1899,    76,  4829,  1906,
   -3026,   430,   140,   224, -3026,  1907,  1908,   244, -3026, -3026,
     822,  1974,   886,  1909,   -30,  2304,  1103, -3026,  2168,  1889,
   -3026,  1054, -3026, -3026, -3026, -3026,  2304,  1938,     3, -3026,
   -3026, -3026, -3026, -3026,   868, -3026,   868, -3026, -3026,   868,
     868, -3026,   868, -3026,   868, -3026, -3026, -3026, -3026,  1953,
    2180,   868, -3026, -3026, -3026,   868,    78, -3026, -3026, -3026,
   -3026,  2181,  2182, -3026,   868,    -5,    -5,    -5, -3026, -3026,
   -3026, -3026,  2183,    -5,    -5,    -5,   963, -3026, -3026, -3026,
      -5,  2184, -3026,   504,    -5,    -5,    -5, -3026, -3026,    -5,
      -5,  2187,    -5,    -5,  2188,   504,  1090, -3026,  1117, -3026,
    1123, -3026, -3026, -3026,  2189,  2190,  2194, -3026,  1283, -3026,
    1378, -3026, -3026,  1891,  2195,  2198,  2199,   504,   504,   -42,
    2201,  2202,   -42,  2203,  2205,  2206,    -5,    -5, -3026,  2207,
      -5,    -5,  2208, -3026,    -5,  2175,  2209,    -5,  2212,  2218,
   -3026, -3026, -3026, -3026, -3026, -3026,   432, -3026, -3026, -3026,
    4591,  1474,   868,  1633,  1886,   509, -3026, -3026, -3026,   606,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026,  2220,   868, -3026,   432,  1668,  2221,   868,  4829,
     432,   432,  2222,  1915,  1919,  1954,   276,   302,  1956,   317,
    1851,  1876,  2225,  2227,  2229,  2230,  3111,  2232,  2233,  2234,
    1884,  1885,  1409,  2235,   868,  1646,  1933, -3026, -3026,   432,
    1668,  4829, -3026, -3026,  4829,   868,  2237,   153,  2239,  4829,
     868,  1626,   432, -3026,  2240,  4829,  4829,   868, -3026, -3026,
   -3026,   432,   432,  1668,  4829, -3026, -3026, -3026, -3026, -3026,
   -3026,  4829,   868,   432, -3026,  2241, -3026, -3026,   868, -3026,
   -3026,  2243,   868,  1991,    89,   868,  1992,   868,   228,   868,
    2246,   868,  1993,  2008,   868,   868,   868,  2009,   868,  1308,
     868,   868,  1374,    18,   868,   868,  2014, -3026, -3026,   868,
     868,   868,   868, -3026,  4829,  1626,  2258,  2263,  2266,   868,
     868,  1626, -3026,   868,   868,   868,  4829,   460, -3026,   868,
     868, -3026, -3026, -3026,  2267, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026,  2269,   868,   868, -3026,   868,   868, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,  2270,  2271,  2273,
   -3026,  2274,  2276,  2278, -3026,  2279,  2280,  2282, -3026, -3026,
    1316,  2283,  2284,  2286, -3026,  2287,  2288,  2291, -3026,  2292,
    2294,  2298, -3026,  2300,  2302,  2305, -3026,  2303,  2306,  2308,
   -3026,  2309,  2310,  2311,  2322,  2324, -3026,  2333, -3026, -3026,
   -3026,  2336,  2339,  2342, -3026,  2346,  2347,  2349, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,   868, -3026,
     868,   868, -3026, -3026, -3026,   868, -3026,  1626, -3026, -3026,
    3763,   868,  1626,   868,   868,   868, -3026,   868,   868,  2350,
     868, -3026,   868,   868,  2352,   868,   868,  2353,   868,  2354,
     868,  1391,  2359,  2361, -3026, -3026,  2362,  4829, -3026,  2363,
    1626, -3026,  2364,   868, -3026, -3026, -3026, -3026,  1626, -3026,
    1587,   868,  1587,   366,  1626,  4829,   868,   868,  2366, -3026,
   -3026, -3026,   868, -3026, -3026, -3026, -3026, -3026,  4829, -3026,
    4829,   868, -3026, -3026,   566,  2370,  2372,  2373,  2374,  2375,
    4800,  1626, -3026,  4829,  4829,  4829,  4591,  4829,  1626,  4829,
   -3026, -3026, -3026,  4829, -3026, -3026, -3026, -3026,  4591,  4829,
    4829,  4829,  4591,  4829, -3026, -3026,  4829,  4829,   868, -3026,
   -3026, -3026,  4829,  4829,  4829,  4829, -3026, -3026,  4829,  4829,
   -3026, -3026, -3026, -3026, -3026,  4829,  4829, -3026, -3026,  2142,
   -3026, -3026, -3026, -3026,   868,   868, -3026, -3026, -3026,  2378,
     868, -3026, -3026,  2379, -3026, -3026,   868, -3026, -3026, -3026,
      -5, -3026, -3026, -3026,  2380,  2381,  2382, -3026, -3026,   -42,
    2384,  2386,  2387, -3026,  2388,    -5, -3026, -3026, -3026, -3026,
   -3026,   504, -3026, -3026,  2391,    -5,  2394,  2398,  2400,   504,
     504,   -42,  2392,  2402,  2403,  1972,  2404,  2405,  2409,   504,
     504,   -42,  2414,  2419,   -42,  2420,  2421,  2423,  2426,   504,
     504,   -42,  2435,  2436,  2437,  1313, -3026,  1402, -3026,  1408,
    2043,  2438,  2441,  2442,   504,   504,   -42,  2444,  2447,   -42,
    2448,  2080,  2449,  2450,  2455,   504,   504,   -42,  2458,  2459,
     -42,  2460,   504, -3026, -3026, -3026, -3026, -3026,  2462, -3026,
   -3026,  2463,   504,  2464,  2469, -3026, -3026,    -5, -3026, -3026,
   -3026, -3026,  2471,    -5, -3026,  2472,  2473, -3026,  1626, -3026,
    4829,   868,   868,  4829,   868,  2474,  1652, -3026, -3026, -3026,
   -3026, -3026, -3026,  2475,  4829,   432, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,  1668,  2476,
    4829,  1626, -3026, -3026, -3026,  2477,  1652,   868,   868,   868,
     868,   868,   868,   868,   868,   868,  2470,  2481, -3026, -3026,
   -3026, -3026,  2482, -3026, -3026, -3026,  2484,  2485, -3026, -3026,
   -3026,   868,  4829,   868,  2487,  1652,   432,  1668,  1626,  1626,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026,  1626,   868,  1584, -3026, -3026,  1626,  1626,   868,
   -3026, -3026, -3026,  1626,  1626, -3026, -3026, -3026, -3026, -3026,
     868,   868,   868,   868,   868,   868,   868,   868,   868,   868,
   -3026, -3026,   868,   868,   868,   868,   868,   868,   868,   868,
    1935,   868,   868,   868,  1939,   868,  2397,  2489,   868, -3026,
     868,   868,   868,  2486,  2491, -3026, -3026,  1626,   366, -3026,
    2492,  2494, -3026, -3026,  1584,   868, -3026,  2496,  1626,  4829,
   -3026, -3026, -3026,  2497, -3026, -3026, -3026, -3026,  1316,  1316,
    1316,  1316,  1316,  1316,  1316,  1316,  1316, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026,  1652,   868, -3026,   868, -3026,
     868,  1626,   868, -3026,  1584,   868, -3026,   868, -3026,  2260,
    2500,  2503,   868,   868, -3026,   868,   868,  2504,   868,  2506,
     868, -3026,  2507,  2508,  2509,  1626,  2510, -3026,  2511,  4829,
   -3026, -3026, -3026,   868, -3026,   868, -3026,   366,  1001,   868,
    2512, -3026,   868, -3026, -3026,  4591, -3026,  2513,  2514,  2515,
    2516,  2518,  4829,  1626, -3026,  1001,  1001,  1001,  1626, -3026,
    1001,   366,  1001,  1001,  1626, -3026,  1001,  1001,  1001,  1626,
   -3026,  1001,  1001,  1626,  4829,  1626,  1001,  1626,  1001,  1001,
    1626,  1001,  1626,  4829, -3026, -3026,  2521,  4591,  2522,   868,
   -3026, -3026, -3026, -3026,  2525, -3026, -3026, -3026,    -5, -3026,
      -5,   504, -3026, -3026, -3026, -3026, -3026, -3026,  2526, -3026,
   -3026,   504,   504, -3026, -3026, -3026, -3026, -3026,  2527, -3026,
   -3026,  2529,   504, -3026, -3026, -3026, -3026, -3026,  2531, -3026,
   -3026,   504,  2532,  2533,  2534,   504,   504,   -42,  2537,  2538,
    2539,  2541,  2542,  2544,   504,   504,   -42,  2546,  2547,  2548,
    2552,  2553,  2554,   504,   504,   -42,  2556,  2557,  2558,   504,
      -5,    -5,    -5,    -5,    -5,  2560,    -5,    -5,  2561,   504,
     504,    -5,    -5,    -5,    -5,    -5,  2563,    -5,    -5,  2564,
     504, -3026,   504,  2565, -3026,  2566,  2567, -3026,    -5, -3026,
      -5,  5352, -3026,  1001,  2568,  4829,  1001,   868,  4829,  2569,
   -3026,  1001, -3026, -3026, -3026,  1001, -3026,  4829,  2570,   868,
     868,   868,   868,   868,   868,   868,   868,   868,   868,   868,
   -3026, -3026, -3026,  4829,  1001,   868,  4829,  2572, -3026, -3026,
    1584,  1584,   366,  4829,  1584,  1584,  4829,  4829,  1584,  1584,
     868,   868,   868,   868,   868,   868,  1652,   868,   868,   868,
    3162, -3026,  1652,   868,   868,   868,   868,  1652,   868,   868,
    2575,   868,   868,   868,  2577,   868,   868,  1626,   868,  1952,
    1652,   868,   868, -3026, -3026,   366,   432,  4829,  4829, -3026,
   -3026, -3026,   366,  1626,  2581, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026,   868, -3026, -3026,  1584,   868,
   -3026, -3026, -3026,  1280,  2582,  2587,  2589,  2590,   868,   868,
    2592,   868, -3026,  2593,  2594,  2595,  1587, -3026, -3026, -3026,
    1001, -3026, -3026, -3026, -3026,  2596, -3026, -3026,  1626,  2600,
    2601,  2603,  2604,  4829,  2605,  1626, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026,   366,  1001,   366, -3026,   366, -3026, -3026,   366,
   -3026,   366,  1626,  2606,  1626,  2609, -3026,   868, -3026, -3026,
   -3026,    -5,   504, -3026, -3026,   504,  2612, -3026,   504, -3026,
      -5,    -5,    -5,    -5,    -5,  2613,    -5,    -5,   504,    -5,
      -5,    -5,    -5,    -5,  2614,    -5,    -5,   504,    -5,    -5,
      -5,    -5,    -5,  2615,    -5,    -5,   504,    -5, -3026, -3026,
   -3026, -3026, -3026,   504, -3026, -3026,  2617,    -5,    -5, -3026,
   -3026, -3026, -3026, -3026,   504, -3026, -3026,  2618,    -5, -3026,
     504, -3026, -3026, -3026, -3026,  1626, -3026,  4829,  1001, -3026,
    2619,  1626,   868, -3026, -3026,  1626,   868, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026,   868,   868,  1001, -3026,
    2620,  1626,   868,  1584, -3026,    23,  1001,   868,  1584,  1001,
    1001,  4829, -3026,   868,  2621,  2621,   868,   868,  2621,  1652,
    2621, -3026,  4829,  2061,  2093,  2149,  2159,  2197,  2236,  2238,
    3162, -3026,  2242, -3026, -3026,  1652,  2621,  2621,   868,   868,
    1652,  1451,   868, -3026,   868,   868,   868, -3026,   868, -3026,
    1584,   868,  2635, -3026, -3026,   868,  2621,   432,    26,  1626,
    1626,   432,   366,  2639, -3026, -3026, -3026,  2641,   868, -3026,
    2644,  2640,  2646,  2650,  2659, -3026,  2663,  2664,  2665,  2670,
     868, -3026, -3026,  2673,    32,  4829, -3026,  2679,   102,  4829,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,  2683,
      32,   868, -3026, -3026, -3026,   504, -3026, -3026, -3026, -3026,
   -3026, -3026,   504, -3026, -3026,    -5, -3026, -3026, -3026, -3026,
   -3026,   504, -3026, -3026,    -5, -3026, -3026, -3026, -3026, -3026,
     504, -3026, -3026,    -5, -3026,    -5,   504, -3026, -3026,    -5,
     504, -3026, -3026,   868,  1001, -3026,  4829,  4829,   868,  4829,
     868, -3026, -3026, -3026,  4829,  4829,   868, -3026, -3026,  2685,
   -3026,  4829, -3026, -3026, -3026,  1001,  2687, -3026, -3026, -3026,
    1652,   868, -3026,  2688, -3026, -3026,  1626,  3111,  2689,  2691,
    2692,  2693,  2694,  2697, -3026,   432,  2698, -3026, -3026,  1652,
     868,  2699,  2700, -3026, -3026, -3026, -3026,   868,  4829, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,    26,  1975,  2304,
   -3026, -3026, -3026,   432,  2702,  2703,  2704, -3026, -3026, -3026,
    2706,  2707,  2709, -3026, -3026, -3026,   150,    32, -3026, -3026,
   -3026, -3026,  2710,  4829, -3026, -3026, -3026, -3026, -3026,    32,
   -3026,  2713, -3026,    -5, -3026,    -5, -3026,    -5, -3026, -3026,
      -5, -3026,    -5,  5352, -3026,  1001,  1001,   868,  1001,  2714,
    1001,  1001,   868, -3026,  1001,   868, -3026, -3026, -3026, -3026,
    2715, -3026,   868, -3026, -3026,  2716, -3026,  2718, -3026, -3026,
   -3026, -3026, -3026,   868, -3026, -3026, -3026,  2719,   868, -3026,
   -3026, -3026, -3026, -3026,  1626, -3026, -3026, -3026,  1975, -3026,
    1982,  2290,  2304, -3026, -3026, -3026,  2722,  2724, -3026, -3026,
   -3026, -3026, -3026, -3026,  1097,  1097, -3026, -3026,  1626, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026,  1001, -3026, -3026,  2720,
   -3026,  4591, -3026, -3026,  2726, -3026,  1652, -3026, -3026,  1652,
     868, -3026,  2727, -3026,   868, -3026,  1652,   868, -3026, -3026,
    4829, -3026,  1982, -3026,   432, -3026,  2728,  2729,   868,   868,
     868,   868,   102,  2730,  4591,  1626, -3026,  4591, -3026, -3026,
     868, -3026,  2732, -3026,   868,  1001, -3026, -3026, -3026,  2733,
    2734,   868,  2735,   868, -3026, -3026,  1626, -3026, -3026,  1626,
   -3026, -3026,  2737, -3026, -3026,  2738,  2739, -3026, -3026,  2740,
   -3026,  2741, -3026, -3026,  1652, -3026,  1652, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -3026, -3026,    -3, -3026,   753, -1092, -1580, -1238,  1814, -3026,
    1006,  -494,  1870,   -55,   -21,  1558,  -317, -2001,  1966,  1501,
   -1048, -2359, -1022,  1174,  1867, -1770, -3026,  -906, -3026,  -801,
   -1387, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -1500, -3026, -3026, -3026, -3026, -3026,  -590,
    -557, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -2087,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,   565, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026,   321, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,  -150,  -134,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -1764, -3026, -3026, -3026, -3026, -3026, -3026,  -813, -3026,
   -3026, -3026, -3026, -3026, -3026,   562, -3026, -3026, -3026, -3026,
    -384,  -825, -1120,  -544, -3026, -3026, -3026, -3026, -3026,  -596,
    -573, -3026, -3026, -3025, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026,  1785, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026, -3026,
   -3026
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1480
static const yytype_int16 yytable[] =
{
      74,   409,  2272,  1065,  1545,  1991,   847,  1357,   118,  2453,
    2287,  2455,  1720,   187,  1330,  1333,   345,  1097,   964,  2089,
    1043,    70,    71,  2346,  1820,  1896, -1249,  1325,  3038,  1909,
    1046,    70,    71,  2312,   343,   968,  1537,  1538,  1539,  1103,
    1750,   715,   971,   370,    70,    71,   120,   347,   372,   849,
    1316,  1620,   403,  1374,   792,   414,   930,   721,   420,  1955,
    1956,  1957,   426,   700,  1745,   433,  3108,   768,    70,    71,
     437,   439,    70,    71,   449,  1156,   480,   456,   460,   959,
    1794,   463,    70,    71,   464,   465,   796,   429,   473,    70,
      71,   474,    70,    71,   475,    70,    71,  2046,  2101,  2744,
    1994,    70,    71,  1782,    70,    71,   515,  1809,    70,    71,
     496,   500,   505,   506,   510,   512,  2757,  2758,  2759,   726,
    1626,  2761,   123,  2763,  2764,  1399,    60,  2766,  2767,  2768,
     773,   516,  2770,  2771,  1361,  1618,  3114,  2775,   931,  2777,
    2778,   507,  2780,  1786,  1640,   373,   120,   306,   701,  1789,
     696,    70,    71,    70,    71,  3233,  1375,    70,    71,  1746,
     261,   374,  2073,   361,  1376,  1779,   525,  1751,  2055,  1790,
     120,   417,  1026,  1239,   125,  1214,   120,    70,    71,   585,
    2292,   593,  1104,   598,   602,    83,  1661,   379,   120,  1664,
     948,   113,   559,   702,   638,  1795,  1800,   584,   697,   669,
    1098,   120,    70,    71,  1400,  1240,  2293,  3256,   716,  2294,
    1699,   683,   114,  1783,   307,    70,    71,  1810,   171,   120,
     508,  2295,  1872,  1216,   722,  1747,  1619,  1020,  1021,   362,
    2074,    70,    71,  1873,   800,   769,   770,  1027,   308,   703,
     380,   265,   277,  3109,   174,  2058,  2296,   175,   920,   368,
    1335,   381,   932,  1326,  2856,  1336,   259,  2859,  1215,   375,
    1780,  1796,  2863,  1641,  2297,  2062,  2864,    72,   793,   186,
     115,   850,   733,   128,   125,   965,   364,   376,  1229,   851,
     852,   176,   129,   130,   382,  2879,   765,   934,  1787,   177,
    1157,   304,   432,   445,   875,  2056,  1788,  2259,   125,   309,
     797,   624,   628,  1401,   125,  2075,  1217,   807,   808,  2298,
    1611,  1748,   131,  3115,   665,   921,   125,   120,   641,   509,
     853,   869,   698,  2261,   856,   960,   858,   717,   670,   125,
     843,  1230,  1317,   481,  1337,   727,   861,   864,  2264,   867,
     871,   642,   873,   723,   774,   771,   955,   125,  2102,  2322,
    2047,  1327,   883,   966, -1249,  1752,  3110,   178,   643,   794,
    1338,   969,  1995,  1749,  3191,   893,   895,   369,   972,   116,
    2347,  1821,  1099,   128,  1105,  3039,  1070,   430,  1394,  1158,
      73,  2961,   129,   130,   133,   937,  1402,   718,   552,   947,
     348,   798,   954,   956,   553,   958,  1377,   128,  1781,   962,
     963,   349,  2090,   128,  1784,   949,   129,   130,  1811,   120,
     977,   979,   129,   130,  2972,   128,   179,   980,  1182,   377,
     262,   120,   983,   985,   129,   130,  3116,  1362,   128,   446,
     986,   402,   120,  1339,   988,   163,   120,   129,   130,   854,
     413,   554,   164,   165,   425,   125,   128,   263,   801,   180,
    1792,   181,   671,   998,   999,   129,   130,  2050,  1363,   644,
    1003,  1004,  1005,  1006,  1007,  1008,   844,  1010,  1813,   555,
    1012,  1013,  1479,   383,   447,   448,  1801,   940,  2623,  1305,
     182,   117,  1231,  2057,   133,   672,  2226,  2015,  2327,   440,
     310,  2441,  1042,  1028,   950,  2019,   922,  1029,  2059,  3025,
    3192,   266,  1034,  1035,  1036,  1037,  1038,  1039,   133,  1040,
    1365,   500,  1044,  1045,   133,  2256,  1854,  2649,  2063,  3033,
    1657,   500,  1047,  2387,   556,  1306,   133,  3040,   267,  1305,
    3043,  3044,  1305,   845,  1319,   163,   365,   125,  2285,   133,
     311,   322,   164,   165,   128,   557,  3193,  1524,  1866,   125,
    2260,  1340,  2051,   129,   130,  2299,   183,   133,    61,   163,
     125,   625,   629,   366,   125,   163,   164,   165,  1232,   557,
     558,  1426,   164,   165,   666,  1306,  2262,   163,  1306,  1233,
     989,  1080,  1081,  1358,   164,   165,   323,  1094,   626,   630,
     163,  2265,   278,   316,  1541,  1298,  1093,   164,   165,  1089,
     731,   667,  1332,   490,   360,    62,   645,   324,   163,   325,
    1071,   846,  1404,  1320,   885,   164,   165,  1234,  2052,   466,
      70,    71,   646,  1299,   314,  2227,    63,   925,   549,   189,
    1366,   491,  1167,  1054,   906,  1115,   128,   279,  1427,   333,
     280,  1223,  1431,  1147,   331,   129,   130,   190,   128,  1593,
     359,   990,   398,   123,  1421,   133,    64,   129,   130,   128,
     281,  2021,  1359,   128,   411,  3134,  1480,  2198,   129,   130,
    2201,   452,   129,   130,  1437,   685,    93,   317,    65,   282,
    1162,  1307,    66,  1428,  1658,  1367,  3145,   357,    70,    71,
    1442,  1405,    70,    71,   926,  1897,   283,    67,  1308,  1309,
    1055,   908,   284,   457,  2053,   441,   163,  1050,  1329,  1432,
    1187,  1188,  1321,   164,   165,  1112,  1058,   453,   123,  1200,
    1423,  1594,  2230,   550,  1224,    70,    71,  1220,   386,   732,
    1181,  1307,   991,  2228,  1307,  2960,  1368,  1422,  1236,  1457,
    1184,  1438,  1242,   636,   886,   326,  1245,   133,  1308,  1309,
     123,  1308,  1309,  1595,  1248,   285,  2054,  1443,  1371,   133,
    2076,  1360,  1898,  1189,   442,    70,    71,   173,   185,   476,
     133,  2087,   443,  1300,   133,   260,  3207,  3208,   286,  3210,
     648,  3212,  3213,   312,  1508,  3215,  1490,   399,   467,   468,
    1406,   350,   318,  1491,  2229,   604,  1509,  1802,   163,   123,
      94,  1310,  1311,  1424,  1247,   164,   165,   319,  1051,   637,
     163,   605,   327,   418,   458,    95,  1901,   164,   165,  1429,
     104,   163,  1905,  1328,   477,   163,  1341,  1059,   164,   165,
    2231,   451,   164,   165,  1369,   992,   606,   469,  1301,  1911,
     416,   993,  1383,   131,    96,   493,  1596,  3243,    97,  2064,
    1113,  1310,  1311,  1385,  1310,  1311,   607,   352,  1386,  1387,
    1388,  1389,   120,   328,  1390,  1302,  1392,   478,  1393,   500,
    1395,    70,    71,  1407,   329,   927,   608,   121,   105,   686,
     609,   320,   916,  1902,   400,   687,    68,   422,   106,  1906,
    1433,  2232,  1803,  3120,   287,   107,  3276,  1879,   470,  1915,
     436,   122,  1919,   618,   459,  1597,  1912,   778,   131,  1470,
      98,   494,   610,   611,  1190,  1191,  1923,  1060,  1927,   123,
      70,    71,  1439,  1605,   288,   289,   423,   527,   528,   529,
     530,   531,   532,   533,   534,   535,   536,   290,  1444,   674,
     131,   291,  2466,  1899,  2065,  1456,  1933,  1460,  1941,   943,
    1945,   675,  1461,  1462,    99,  1463,  1464,  1466,  1468,  1469,
    1613,   428,  1202,   100,   101,  2456,  1916,  1599,   124,  1920,
    1203,  1204,   353,  1482,  1483,   612,  2114,  2115,    70,    71,
    1487,  1488,   676,  1924,  1435,  1928,   613,   108,  2619,   131,
     125,  2705,  2706,  2707,  2708,  2709,  2710,  2711,  2712,  2713,
    1192,  1494,  1495,  1496,  1497,  1498,  1238,  1500,   619,  1502,
    1504,  1193,  1194,  1934,  2066,  1942,  1754,  1946,  2628,   424,
    3196,  1024,  1025,  1205,   462,  2024,  2025,  1121,  1122,  2116,
    1804,   779,  3199,  1519,  1520,  1521,   126,  1523,   500,  1525,
     109,  1526,  2069,  1123,   766,  1530,  2016,  2647,  1755,  1195,
    1683,  1756,   237,   897,  2369,   976,   614,   615,  1684,  1685,
     354,   805,   806,  1529,  1903,  1531,  1672,  1436,   677,   238,
    1907,   355,   293,  1681,   944,   780,   781,   110,  1534,   127,
    1072,  2083,  2067,  1673,  1757,   500,  1542,  1913,  1124,   128,
    1682,  1544,   435,   294,   866,  1125,   295,  2514,   129,   130,
      70,    71,   472,  2136,  2137,   334,   876,  2026,  1557,   131,
     111,  1686,  1561,   678,   132,  1758,   632,  1600,  1759,  2528,
     898,   782,  2145,  1062,  1126,   483,  1604,  1606,  1609,  2538,
    2146,  2147,  2541,   484,  1614,   616,  2156,  2157,   786,  2548,
     486,   935,   938,   941,  1621,   877,   951,  1917,  1127,   488,
    1921,    70,  1465,   945,  2585,  1073,  2138,  2588,   787,  1624,
     899,   900,   513,  1676,  1925,  2596,  1929,  1128,  2599,  1063,
     526,  1239,  1473,  1474,  1206,  1207,  2084,  2714,  1634,   537,
    2117,  2118,  1601,  2148,  1129,   783,   538,  2070,   987,  2158,
     296,  1130,   679, -1479,  1935,  2071,  1943,  1963,  1947,  1131,
     133,   455,   680,  1240,   539,   878,   297,  1118,   633,  1602,
    1119,  1120,   784,    70,    71,   121,   134,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   634,  2085,   298,  2077,   564,
     788,   163,  1062,   681,   562,    84,  1760,   123,   164,   165,
    1208,  1132,  1687,  1688,   595,   335,  2119,   621,  1785,   622,
     901,  1209,  1210,   336,   419,   337,  1211,  2120,  2121,   623,
     566,    70,    71,    70,    71,  1133,  1476,  1477,  2170,  1812,
    1134,  1761,  1135,  3155,    85,  2078,  2171,  2172,  1063,  1819,
     640,   902,    70,  1556,   299,   659,   124,  2139,  2140,  1212,
    2696,    70,    71,   661,  2086,  2122,  1849,   664,  1850,   567,
    1136,  1137,   300,  1851,  1852,  1853,  2552,  2553,   568,  1138,
     879,    70,    71,  1859,  2149,  2150,  1860,   850,  1862,   662,
    2159,  2160,  1979,   684,  2947,   851,   852,   691,  1689,  2173,
     692,  1139,   694,   735,   714,  1864,   736,  1865,   720,  1690,
    1691,  1890,  1891,  2079,  1692,  1869,  1870,    70,    71,  2340,
     725,   862,   729,    86,   126,   984,   737,    70,    71,  2554,
    1876,  1857,  1858,  2181,  1877,  1878,   853,   730,   500,  1880,
    1881,  2182,  2183,  2141,    70,    71,  1883,  1693,  1884,   301,
     734,  1886,   763,  1887,  2142,  2143,    70,    71,  1763,  2743,
     764,  1140,   738,  2278,  2279,  2561,  2562,  1967,   739,  1608,
    2151,  2570,  2571,  1503,    87,    88,  2161,   767,  2899,  2080,
     776,  2152,  2153,  2762,  2915,  2344,  2154,  2162,  2163,  2920,
    1764,   790,  2144,  1765,  2184,   803,  1766,   131,   804,  1958,
     863,   809,   132,   848,  1959,  3072,  3073,   302,  1960,   860,
    1961,  1962,   874,  1973,   881,  1965,    70,    71,  2563,  2155,
    3149,   740,    89,    90,  2572,  2164,  1767,    70,    71,  2220,
    1177,  1971,   882,  1974,   884,  1976,  1977,  1978,  1980,  3166,
     888,  1982,  1983,   890,  1985,  1986,   896,  1988,  1185,  1990,
    2174,  2175,  1504,   904,   387,   854,   891,  1768,  1031,  1032,
    1769,  1892,  1893,    70,    71,  2003,   388,   591,  1648,  1649,
    1710,  1486,  2009,   924,  2022,   929,  2010,  2011,  2012,   953,
    2555,  2556,  2035,   961,    91,  2805,   974,   500,  2017,   981,
     996,  2020,  2042,  1894,  2814,   982,   997,   389,  1000,  2030,
    1001,  2031,  1002,  2823,  2033,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,  1009,  1344,   892,  2176,    70,    71,  1372,
    1011,   497,   497,   498,   499,  2185,  2186,  2177,  2178,  1384,
    1711,  2091,  2179,  2092,  2885,  1014,  2093,  2094,  1015,  2095,
     741,  2096,  2036,   269,  1016,    76,  2557,    93,  2099,  2564,
    2565,    77,  2100,  1017,  1018,  2573,  2574,  2558,  2559,   649,
    1022,  2106,  1019,   390,   499,  2180,    70,    71,  2223,  3249,
     742,   743,  1048,  1049,   270,  1057,  3253,  2937,  1770,    70,
      71,  2282,   650,   744,  2941,    70,    71,   745,  1717,  1718,
    1053,  3053,  1066,   517,  1068,  2560,  1075,  1078,    78,   651,
    1077,  1091,  2236,  1110,  1096,  1101,  1107,  3066,   391,  1108,
    1111,  2187,  3071,  1771,  1116,  1142,  1143,  1144,  1712,  1713,
    1145,  1146,  2188,  2189,  1148,  2237,    79,  2190,  1149,  2219,
    2037,  2038,  1458,  1714,  3290,  2566,  3291,  1150,  2238,  1163,
    1152,  2575,  1154,   652,  1772,  2039,  2567,  2568,  2221,  2222,
    2224,  2239,  2576,  2577,  2971,  1169,  2973,  1160,  2974,   271,
    2191,  2975,  1165,  2976,  1174,  2240,  2241,  1175,  1176,  1178,
    2234,  2451,  1179,   518,  1180,  2250,   272,  1183,  1186,  1196,
    1715,    80,  1197,  1199,  2569,  1201,    95,   392,  1225,  1198,
    2578,  1213,  2040,  1227,  1228,  1297,  1235,   393,   519,   520,
    1237,  2281,  2283,  1511,  1243,  1244,  1246,   521,  1304,  1315,
    1313,  3055,  2290,  1323,  1378,    96,  1324,  2303,   653,  2452,
     394,  1380,  1379,  1381,  2309,  1396,  1410,    81,  1398,   395,
    1409,   522,  1411,  3075,  1412,  1413,  1414,  3079,  1415,  2315,
    2654,   523,  1416,  3084,  1417,  2318,   273,  1418,   396,  2320,
    1419,  2323,  2324,  1420,  2326,  2328,  2329,  1441,  2332,  1446,
    1447,  2335,  2336,  2337,  1448,  2339,  2341,  2342,  2343,  2345,
    2348,  2350,  2351,  1449,  1450,   872,  2353,  2354,  2355,  2356,
     540,    98,  1451,  1452,  1471,   654,  2362,  2363,  1453,  1454,
    2365,  2366,  2367,  1455,  1472,   274,  2370,  2371,  1475,  1478,
    2699,   541,  1484,  1485,  1489,  1492,   275,  1493,  1499,  1507,
    2374,  2375,  1501,  2376,  2377,  1506,  1510,  1512,   542,    70,
      71,  2225,  1717,  1718,  3093,    99,  1513,  1551,  1515,  1517,
    2242,   543,  1527,  1528,   100,   101,   655,   344,  1532,  1547,
     975,  2243,  2244,  2245,  2246,  1548,  1549,   656,    70,    71,
    2255,  1717,  1718,   544,  1552,  1553,  1555,   545,  3147,  3148,
    2720,  1554,  3151,   657,  3153,   906,    70,    71,  2284,  1717,
    1718,  1559,   546,  1560,  1610,  1612,  1616,  3164,  3165,  2422,
    1598,  1622,  1625,  3170,  3171,  2415,  3172,  2416,  2417,  1627,
    3175,  1628,  2418,  1631,  1643,  3176,  3177,  2420,  2423,  1632,
    2425,  2426,  2427,  1635,  2428,  2429,  1636,  2431,  3248,  2432,
    2433,  1637,  2435,  2436,  1644,  2438,  1645,  2440,  1504,  3049,
    1646,   547,  3052,  1650,  3054,  1651,  1652,   514,   907,  1653,
    2449,  1654,   908,  1655,  1656,  1662,  2247,  1663,  2454,  1665,
    3067,  3068,  1666,  2459,  2460,  1668,  1670,  1678,  1680,  2462,
    1694,  1695,  1700,  1286,  1696,  2479,  3217,  1697,  2465,  3218,
    3086,  1701,  1702,  1703,  3221,  1704,  1705,  2485,  1706,  1287,
    1707,  2490,   909,   910,  1708,  1721,  3225,   911,  1288,  3228,
    1724,  1722,  1816,  3229,  1723,  1744,  1743,   240,  1753,  1289,
    1762,  1776,  1777,  1773,  1774,  2494,  1793,  1775,  1778,   582,
    1798,   589,   592,  1799,   597,   601,  1805,  1808,  1797,  1806,
    1807,  1815,   241,  1079,  1814,   242,  1817,  1818,   912,  1848,
    1084,  2504,  2505,  1085,  1856,  1290,  1867,  2507,  1086,  1868,
    1874,  1875,  1088,  2509,  1882,  1885,  1888,   689,  1889,  1937,
    1863,  1910,  1931,  1932,  1938,  1939,  1940,  2043,  1949,  1291,
    1950,  1951,  1954,   243,  1871,  1952,   705,   712,  1953,  3271,
     244,  1968,   719,  3274,  1969,  1970,   724,  1981,  1975,  1984,
    2002,   245,   246,  1987,  1989,  1992,  1993,   913,   247,  1997,
    2004,  2005,   914,  3285,  2006,  2018,  2883,  2884,  2023,  2032,
    2887,  2888,  -532,  2034,  2891,  2892,  2068,  3292,  2044,  2072,
    3293,  3294,  2081,  2045,  2082,  1292,  2088,   248,  2097,   915,
    2049,  2060,  2061,   916,  2098,  2104,  2105,  2110,  2212,  2124,
    1168,  2131,  2134,  2257,  2165,  2167,   917,   249,   857,  2169,
    2193,   859,  2192,  2194,  2195,  2199,  2200,  2266,  2202,  2203,
    2204,  2207,   868,  2210,  2213,   250,   251,  2215,  2614,  2615,
    1293,  2617,   252,  2216,  2945,  2233,  2249,  2254,  2258,  2268,
    2263,  2269,  2267,  2270,  2271,   889,  2273,  2274,  2275,  2280,
    2276,  2277,  2291,  2301,  2503,  2306,  2317,   253,  2319,  1294,
    2330,  2321,  2325,  2333,  2629,  2630,  2631,  2632,  2633,  2634,
    2635,  2636,  2637,  2359,  3181,  1998,  1999,  2360,  2334,  2338,
    2361,  2723,  2372,  2373,  2352,  2378,  2379,  2380,  2643,  2381,
    2645,  2382,  2383,  2532,  2384,  2385,  2386,  2680,  2388,  2389,
    2390,  2684,  2391,  2392,   254,  2393,  1295,  2394,  1296,  2395,
    2653,   500,  2396, -1267,  2932,  2397,  2657,  2398,  2400,  2399,
    2907,  2401,  2402,  2403,  2404,  1030,  2405,  2660,  2661,  2662,
    2663,  2664,  2665,  2666,  2667,  2668,  2669,  2406,  2407,  2672,
    2673,  2674,  2675,  2676,  2677,  2678,  2679,  2408,  2681,  2682,
    2683,  2409,  2685,  2686,  2410,  2689,  2411,  2690,  2691,  2692,
     255,  2412,  2413,  2414,  2579,  2430,  2434,  3181,  2437,  2439,
    1023,   500,  2700,  2442,   256,  2443,  2444,  2446,  2448,  1391,
    2461,   746,   747,   748,  1033,  2467,  1397,  2468,  2469,  2470,
    2471,  1660,  2506,  1041,  2508,  2511,  2512,  2513,  2515,  3037,
    2516,  2590,  2517,  2518,  3042,  2521,  2529,   257,   749,  2523,
      70,    71,  1382,  2524,  1345,  2525,  2530,   995,  2531,  2533,
    2534,   750,  1346,  2715,  2535,  2716,   121,  2717,  2539,  2719,
    1347,   500,  2721,  2540,  2722,  2542,  2543,   751,  2544,  2726,
    2727,  2545,  2728,  2729,   600,  2731,  3081,  2733,  1348,  2549,
    2550,  3264,  2551,  2580,  2749,  1349,  2581,  2582,  2586,   121,
    2741,  2587,  2742,  2589,  2591,  2592,  2745,  1082,  1083,  2747,
    2593,   752,  2597,  2598,  3057,  2600,  2602,  2603,  2605,  2217,
    1087,   753,  1350,  2606,  2638,  1090,  2608,  2610,  2611,  2618,
    2620,  2624,  2627,  1351,  1102,  2639,  2785,  2640,  2641,  2642,
    2693,   123,  2646,   754,  2688,  2694,  3058,  2697,  2235,  2698,
    2701,  2704,   755,  2252,  2253,  2724,  2787,   124,  2725,  2730,
    2732,  2734,  2735,  2736,  2738,  2739,  3195,  2746,  2750,  2751,
    2752,  2753,   756,  2754,  1514,  2783,  3064,  2786,  1352,  2788,
    2792,  2795,  2286,  2796,  1518,  2798,  1353,  2800,  2801,  2802,
     124,  2806,  2807,  3178,  2808,  2305,  2809,  2810,   757,  2811,
    2815,  2816,  3059,  2817,  2310,  2311,  2855,  2818,  2819,  2820,
    2824,  2825,  3060,  2826,  2833,  2836,  2316,  2844,  2847,  2850,
    2851,  2852,  2857,  2862,  2866,   126,  2882,  1170,  1171,  1172,
    2923,  1173,  2927,  1535,  1536,  2943,  3235,  2949,  1540,  1354,
     758,  1543,  2950,  2951,  2952,   759,  2955,  2957,  2958,  2959,
    3061,  2962,  1355,  1550,  2964,  3231,  2965,  2966,   126,  2967,
    2969,  2978,   760,  2980,  2860,   761,  2985,  2992,  3001,  3010,
    1356,  3016,  3020,  3026,  3034,  3047,  2867,  2868,  2869,  2870,
    2871,  2872,  2873,  2874,  2875,  2876,  2877,  3239,  3241,  3062,
    3083,  3063,  2880,  3094,  3098,  3065,  3095,   500,   500,  3097,
    3099,   500,   500,   132,  3100,   500,   500,  2893,  2894,  2895,
    2896,  2897,  2898,  3101,  2900,  2901,  2902,  3102,  3103,  3104,
    2916,  2917,  2918,  2919,  3105,  2921,  2922,  3107,  2924,  2925,
    2926,   131,  2928,  2929,  3113,  2931,   132,  3119,  2935,  2936,
    3143,  3146,  3152,  3234,  3156,  3157,  1425,  3158,  3159,  3160,
    1343,  3161,  3163,  3168,     0,  3169,  3185,     0,  3186,  3187,
    3188,  3189,  2944,  3190,  3197,   500,  2946,  3200,  3211,  3219,
    2948,  3222,  3223,  3226,  3244,  2953,  2954,  3236,  2956,  3237,
    3247,     0,  3251,  3258,  3259,  3265,  3273,     0,  3277,  3278,
    3280,  3284,  3286,     0,  3287,  3288,  3289,     0,     0,  1709,
       0,     0,     0,     0,     0,     0,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,  2981,     0,     0,     0,     0,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2135,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  3028,
       0,  2196,  2197,  3030,     0,   810,   811,     0,     0,     0,
       0,     0,     0,  3031,  3032,     0,     0,     0,     0,  3036,
     500,   812,     0,     0,  3041,   500,     0,     0,     0,     0,
    3046,     0,     0,  3050,  3051,  1516,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1522,
       0,     0,     0,     0,     0,  3069,  3070,     0,     0,  3074,
       0,  3076,  3077,  3078,     0,  3080,   813,   500,  3082,     0,
       0,     0,  3085,   814,     0,     0,     0,     0,     0,     0,
       0,     0,   815,     0,   816,  3096,     0,     0,     0,   817,
    1533,     0,   818,     0,     0,     0,     0,  3106,   819,     0,
       0,     0,   820,     0,     0,     0,     0,     0,     0,   821,
       0,  1966,     0,     0,     0,     0,     0,   822,  3121,     0,
       0,     0,     0,     0,     0,     0,   823,     0,  2622,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   824,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2001,     0,  1822,
    3133,     0,     0,  2007,  1823,  3137,     0,  3139,     0,   825,
       0,     0,     0,  3142,  2013,     0,     0,     0,     0,  2648,
       0,     0,     0,     0,     0,     0,  1630,   826,  3150,     0,
    1824,  1825,     0,  1826,  1827,     0,     0,  1638,  1639,     0,
     827,   828,     0,     0,     0,  1828,     0,  3167,     0,     0,
       0,     0,     0,     0,  3173,     0,     0,     0,  3206,  1829,
    1830,     0,     0,     0,     0,   829,     0,  1831,     0,     0,
    1832,     0,     0,     0,     0,     0,     0,     0,  1698,     0,
       0,     0,     0,  3194,     0,     0,     0,     0,  1833,     0,
       0,     0,     0,     0,   830,     0,     0,  1834,  1835,     0,
       0,  1836,     0,     0,     0,     0,     0,     0,   831,     0,
     832,     0,     0,     0,  3209,     0,     0,     0,     0,  3214,
       0,     0,  3216,     0,  1791,     0,   833,     0,     0,  3220,
       0,   834,     0,  1837,  1725,     0,     0,     0,     0,   835,
    3224,     0,     0,     0,     0,  3227,     0,   836,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1726,     0,     0,     0,     0,     0,   837,
    3246,  3238,  3240,     0,  1838,     0,     0,     0,     0,     0,
    1855,     0,     0,     0,     0,   838,   839,     0,   840,     0,
    1861,     0,     0,     0,     0,     0,     0,  3250,     0,  1727,
       0,  3252,  2903,  3267,  3254,     0,  3270,  1728,     0,     0,
       0,     0,     0,  1729,  2904,  3260,  3261,  3262,  3263,     0,
       0,     0,     0,     0,     0,     0,     0,  3272,     0,   841,
       0,  3275,     0,     0,     0,  1730,     0,     0,  3279,  1839,
    3281,     0,  1345,  2905,     0,  1840,  2028,     0,     0,     0,
    1346,     0,     0,     0,     0,     0,     0,     0,  1347,  1731,
       0,   121,     0,  1841,     0,     0,     0,     0,     0,     0,
       0,     0,  2304,     0,  1842,     0,  1348,  1732,     0,     0,
       0,     0,     0,  1349,     0,  2520,  2906,     0,     0,     0,
       0,     0,     0,  2526,  2527,     0,     0,     0,     0,     0,
       0,     0,     0,  2536,  2537,     0,  1843,  1844,     0,     0,
    1350,     0,     0,  2546,  2547,  1733,  1964,     0,     0,     0,
       0,  1351,     0,     0,     0,     0,     0,     0,  2583,  2584,
       0,  1845,     0,     0,  1972,     0,  2358,     0,     0,  2594,
    2595,     0,  2364,     0,     0,     0,  2601,     0,     0,     0,
       0,     0,   124,     0,     0,     0,  2604,     0,     0,     0,
    1734,     0,     0,     0,     0,  2000,  1352,     0,     0,     0,
       0,     0,     0,  2008,  1353,     0,  1735,     0,     0,  1846,
       0,     0,     0,     0,  2014,     0,     0,     0,     0,  1736,
    1218,     0,     0,     0,     0,  1219,     0,     0,     0,     0,
       0,  2029,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2041,     0,     0,     0,     0,  2048,     0,
     126,  1737,     0,     0,     0,     0,     0,  1354,     0,  2938,
       0,     0,     0,     0,     0,     0,  1738,     0,  1739,  1740,
    1355,     0,     0,     0,     0,     0,     0,     0,  2419,     0,
       0,     0,     0,  2424,     0,     0,     0,     0,  1356,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2907,     0,  2908,     0,     0,     0,     0,     0,     0,  1741,
       0,  2447,  2107,  2108,  2109,     0,     0,     0,     0,  2450,
    2111,  2112,  2113,     0,     0,  2457,     0,  2123,   132,     0,
       0,  2126,  2127,  2128,     0,     0,  2129,  2130,     0,  2132,
    2133,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2474,     0,     0,     0,     0,     0,     0,  2481,
    2909,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2205,  2206,     0,     0,  2208,  2209,     0,
       0,  2211,     0,     0,  2214,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2218,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,  2251,
       0,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,     0,
       0,  2288,     0,     0,  2289,     0,     0,     0,     0,  2302,
       0,     0,     0,     0,     0,  2307,  2308,     0,     0,     0,
       0,     0,     0,     0,  2313,     0,     0,     0,     0,     0,
       0,  2314,     0,     0,     0,     0,     0,    70,    71,     0,
    3087,     0,     0,     0,  3092,  2791,     0,     0,     0,     0,
       0,     0,     0,   121,     0,  2793,  2794,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2797,     0,     0,  2612,
       0,     0,     0,     0,  2357,  2799,   339,     0,     0,  2803,
    2804,     0,     0,     0,     0,     0,  2368,     0,  2812,  2813,
       0,     0,     0,     0,     0,   123,     0,  2821,  2822,     0,
       0,     0,  2626,  2827,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2837,  2838,     0,    70,    71,     0,     0,
       0,     0,     0,     0,  2848,     0,  2849,     0,     0,     0,
       0,     0,   121,     0,     0,     0,     0,     0,     0,  2650,
    2651,     0,     0,     0,   124,     0,     0,     0,     0,     0,
       0,     0,     0,  2652,     0,     0,     0,     0,  2655,  2656,
       0,     0,     0,     0,  2658,  2659,     0,     0,  3162,     0,
       0,     0,     0,     0,   123,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2421,     0,     0,     0,     0,     0,  3184,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2695,     0,
       0,     0,   126,     0,     0,     0,     0,  2445,     0,  2702,
       0,     0,     0,   124,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2458,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2463,     0,
    2464,     0,     0,     0,     0,   340,     0,     0,     0,     0,
    2473,     0,     0,  2475,  2476,  2477,  2478,  2480,     0,  2482,
       0,     0,  2718,  2483,     0,     0,     0,     0,  2484,  2486,
    2487,  2488,  2489,  2491,     0,   131,  2492,  2493,     0,     0,
     132,   126,  2495,  2496,  2497,  2498,  2737,     0,  2499,  2500,
     121,   341,     0,     0,     0,  2501,  2502,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2983,     0,     0,  2984,
       0,     0,  2986,     0,  2756,     0,     0,  2510,     0,  2760,
       0,     0,  2995,     0,     0,  2765,     0,  3257,     0,     0,
    2769,  3004,  2519,     0,  2772,   587,  2774,     0,  2776,     0,
    3013,  2779,  2522,  2781,     0,     0,     0,  3015,     0,     0,
       0,     0,     0,     0,   131,     0,     0,     0,  3019,   132,
       0,     0,     0,   342,  3022,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   124,     0,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,     0,     0,     0,  2607,     0,     0,     0,     0,     0,
    2609,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2613,     0,     0,  2616,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2621,     0,     0,     0,     0,   126,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2625,     0,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
       0,     0,  2644,     0,     0,     0,     0,     0,     0,  3122,
       0,     0,     0,     0,     0,     0,  3123,     0,     0,     0,
       0,     0,     0,     0,     0,  3125,     0,     0,     0,     0,
       0,     0,     0,     0,  3127,     0,     0,   132,  2930,   121,
    3130,     0,     0,     0,  3132,     0,     0,     0,     0,     0,
       0,     0,     0,   570,  2942,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2687,     0,     0,     0,
       0,     0,     0,     0,     0,   405,     0,     0,     0,     0,
       0,     0,     0,   406,     0,     0,     0,     0,     0,  2703,
       0,   571,   572,     0,     0,     0,     0,   573,     0,  2963,
       0,     0,     0,     0,     0,     0,  2970,     0,     0,     0,
       0,     0,     0,     0,   588,     0,     0,     0,     0,     0,
     574,   575,     0,     0,     0,     0,     0,     0,     0,     0,
     124,     0,   706,  2977,   121,  2979,     0,     0,     0,     0,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,     0,  2740,
       0,     0,     0,     0,     0,     0,     0,     0,   707,     0,
       0,     0,     0,     0,     0,  2748,     0,     0,     0,     0,
       0,     0,  2755,     0,     0,     0,     0,     0,   126,     0,
       0,     0,     0,     0,     0,     0,  3023,     0,     0,     0,
       0,     0,  3027,   576,  2773,     0,  3029,     0,     0,     0,
       0,     0,     0,  2782,     0,   124,     0,  2784,     0,     0,
       0,     0,  3035,   577,     0,  2789,     0,  2790,     0,     0,
       0,   708,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   578,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   132,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    3090,  3091,     0,   126,     0,     0,     0,  2828,  2829,  2830,
    2831,  2832,     0,  2834,  2835,     0,     0,     0,  2839,  2840,
    2841,  2842,  2843,   709,  2845,  2846,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2853,     0,  2854,     0,     0,
       0,     0,   579,     0,   710,  2858,     0,   407,  2861,     0,
     408,     0,     0,   580,     0,     0,     0,  2865,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2878,     0,     0,  2881,     0,     0,     0,
       0,   132,     0,  2886,     0,     0,  2889,  2890,     0,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,  3154,   581,     0,
       0,     0,     0,     0,     0,     0,     0,  2939,  2940,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,     0,   711,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     121,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2968,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   123,     0,     0,     0,     0,     0,  2982,     0,
       0,     0,     0,     0,     0,     0,     0,  2987,  2988,  2989,
    2990,  2991,     0,  2993,  2994,  3230,  2996,  2997,  2998,  2999,
    3000,     0,  3002,  3003,     0,  3005,  3006,  3007,  3008,  3009,
       0,  3011,  3012,     0,  3014,     0,     0,     0,     0,  3242,
       0,   124,     0,     0,  3017,  3018,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  3021,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3024,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1249,  1250,  1251,     0,     0,     0,  3268,     0,     0,     0,
       0,     0,     0,  1562,  1563,  1564,     0,     0,     0,     0,
       0,  3045,     0,     0,     0,     0,     0,  3282,     0,   126,
    3283,     0,  3056,  1252,  1253,     0,     0,  1254,     0,     0,
    1255,     0,     0,   121,     0,     0,  1565,  1566,  1256,     0,
    1567,     0,  1257,     0,     0,     0,     0,  1568,     0,     0,
       0,  1569,  1258,  1259,     0,  1570,     0,     0,     0,     0,
    1260,  1261,     0,     0,     0,  1571,  1572,     0,     0,   121,
       0,  1262,     0,  1573,     0,  1629,     0,     0,  1263,     0,
       0,     0,     0,     0,  1574,  3112,  1264,     0,     0,  3118,
    1265,  1266,   131,     0,  1267,     0,     0,   132,   121,     0,
       0,     0,     0,  1575,  1576,     0,     0,  1577,     0,     0,
       0,     0,  3124,     0,  1268,     0,     0,     0,     0,     0,
       0,  3126,     0,     0,   124,     0,     0,  1578,     0,     0,
    3128,     0,  3129,     0,     0,     0,  3131,     0,  1269,     0,
       0,     0,     0,     0,     0,     0,  3135,  3136,     0,  3138,
       0,  1579,  2472,     0,  3140,  3141,     0,     0,     0,     0,
     124,  3144,     0,     0,     0,     0,     0,  1270,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1580,     0,     0,     0,     0,     0,     0,     0,     0,   124,
    1581,     0,   126,     0,  1271,     0,     0,     0,  3174,     0,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   126,     0,
    1272,     0,  1273,  3198,     0,     0,     0,     0,  1274,  1275,
    3201,     0,  3202,  1582,  3203,  1583,     0,  3204,     0,  3205,
       0,  1584,  1585,     0,     0,  1276,  1277,   126,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1278,  1279,  1586,
     132,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1587,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1280,     0,
    1281,     0,     0,     0,     0,     0,   132,     0,     0,     0,
       0,  1588,     0,  1589,     0,  1282,     0,  1283,     0,     0,
       0,     0,     0,     0,  1284,     0,  1590,     0,     0,     0,
       0,  3245,     0,     0,     0,   132,     0,  1591,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    3255,     0,     0,     0,     0,     0,     0,     0,  1285,     0,
       0,     0,     0,     0,  3266,     0,     0,  3269,     0,     0,
       0,  1592,     0,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,     0,     0,     0,     0,     0,     0,     0,     0,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,     0,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,     1,     0,     0,     2,
       0,     0,     3,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     4,     0,     0,     0,
       0,     0,     5,     6,     0,     0,     0,     7,     8,     9,
       0,     0,     0,     0,     0,     0,     0,    10,     0,     0,
       0,     0,     0,     0,    11,     0,    12,    13,     0,     0,
       0,     0,     0,     0,     0,     0,    14,    15,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    16,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    17,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    18,     0,     0,     0,     0,
       0,    19,     0,     0,     0,    20,     0,     0,     0,    21,
      22,     0,     0,     0,     0,    23,    24,     0,     0,    25,
       0,     0,     0,     0,     0,    26,   192,     0,     0,   193,
       0,    27,   194,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    28,     0,     0,     0,    29,    30,    31,     0,
       0,    32,    33,   195,     0,     0,     0,   196,   197,   198,
       0,     0,     0,     0,    34,     0,     0,   199,    35,   200,
       0,     0,     0,     0,   201,     0,   202,   203,   204,     0,
       0,     0,     0,     0,   205,     0,   206,     0,     0,     0,
      36,     0,    37,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    39,     0,    40,     0,     0,
       0,     0,     0,     0,    41,     0,     0,     0,    42,     0,
       0,   207,    43,     0,    44,    45,     0,    46,     0,     0,
       0,     0,    47,     0,     0,     0,     0,     0,     0,     0,
       0,   208,     0,     0,     0,     0,     0,     0,    48,     0,
     209,     0,   210,   211,    49,   212,   213,     0,     0,   214,
       0,     0,     0,   215,     0,   216,  1674,     0,     0,     0,
       0,   217,     0,    50,     0,    51,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    52,     0,
      53,   218,   219,     0,     0,     0,   220,    54,     0,     0,
      55,    56,     0,     0,   221,     0,     0,     0,   222,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     223,    57,   224,     0,     0,     0,     0,     0,     0,   225,
      58,     0,     0,     0,     0,     0,     0,     0,     0,     0,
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
    1675,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     235,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162
};

static const yytype_int16 yycheck[] =
{
       3,    56,  1766,   560,  1096,  1505,   323,   832,    11,  2010,
    1780,  2012,  1250,    16,   827,   828,    37,     4,     4,    16,
     514,     3,     4,     5,     5,  1412,     0,    16,     5,  1416,
     524,     3,     4,  1803,    37,     4,  1084,  1085,  1086,     4,
      28,     5,     4,    46,     3,     4,     4,     5,    26,     4,
      16,  1143,    55,     5,     5,    58,    36,     5,    61,  1446,
    1447,  1448,    65,   168,    27,    68,    34,     5,     3,     4,
      73,    74,     3,     4,    77,    18,     5,    80,    81,    64,
     145,    84,     3,     4,    87,    88,     5,    34,    91,     3,
       4,    94,     3,     4,    97,     3,     4,    21,    20,  2458,
      50,     3,     4,    38,     3,     4,   127,    38,     3,     4,
     113,   114,   115,   116,   117,   118,  2475,  2476,  2477,     4,
    1168,  2480,    61,  2482,  2483,    43,    72,  2486,  2487,  2488,
       5,   134,  2491,  2492,     5,    16,    34,  2496,   118,  2498,
    2499,    43,  2501,   156,   186,   123,     4,     5,   253,   260,
      47,     3,     4,     3,     4,  3180,   108,     3,     4,   122,
      66,   139,   192,     4,   116,    27,   169,   155,    28,   280,
       4,     5,     5,   178,   132,    95,     4,     3,     4,   200,
      27,   202,   147,   204,   205,   328,  1208,    55,     4,  1211,
      18,    43,   195,   298,   215,   260,     5,   200,    95,    21,
     187,     4,     3,     4,   122,   210,    53,  3232,   172,    56,
    1232,   232,    64,   148,    72,     3,     4,   148,    35,     4,
     122,    68,     5,    95,   172,   188,   107,     4,     5,    70,
     260,     3,     4,    16,     5,   173,   174,    70,    96,   344,
     108,    66,    15,   211,    47,    21,    93,    50,    66,   221,
      38,   119,   232,   242,  2613,    43,    72,  2616,   178,   237,
     122,   326,  2621,   305,   111,    21,  2625,   226,   219,    70,
     122,   226,   275,   231,   132,   261,    66,   255,    13,   234,
     235,    84,   240,   241,   152,  2644,   289,    72,   301,    92,
     233,   266,   138,   214,   349,   155,   309,    21,   132,   157,
     219,    66,    66,   221,   132,   335,   178,   310,   311,   156,
    1135,   274,   251,   211,    66,   133,   132,     4,    49,   221,
     275,   342,   219,    21,   327,   310,   329,   291,   150,   132,
      72,    66,   298,   262,   122,   220,   339,   340,    21,   342,
     343,    72,   345,   291,   219,   283,   260,   132,   270,   260,
     274,   340,   355,   339,   328,   343,   324,   160,    89,   310,
     148,   330,   312,   326,   214,   368,   369,   339,   330,   221,
     352,   352,   359,   231,   339,   352,    89,   324,   872,   322,
     339,  2740,   240,   241,   342,    72,   304,   351,   214,   392,
     348,   310,   395,   396,   220,   398,   348,   231,   260,   402,
     403,   359,   399,   231,   339,   233,   240,   241,   339,     4,
     413,   414,   240,   241,  2773,   231,   219,   420,   735,   397,
     326,     4,   425,   426,   240,   241,   324,   298,   231,   350,
     433,   339,     4,   221,   437,   393,     4,   240,   241,   394,
     339,   267,   400,   401,   339,   132,   231,   353,   219,   252,
    1275,   254,   274,   456,   457,   240,   241,    27,   329,   190,
     463,   464,   465,   466,   467,   468,   208,   470,  1293,   295,
     473,   474,   106,   341,   395,   396,   285,    72,  2248,    69,
     283,   333,   217,   343,   342,   307,  1724,  1535,   260,     4,
     348,  1991,   513,   496,   322,  1543,   314,   500,   274,  2858,
     350,   326,   505,   506,   507,   508,   509,   510,   342,   512,
      16,   514,   515,   516,   342,  1753,  1329,  2287,   274,  2878,
      16,   524,   525,  1910,   350,   115,   342,  2886,   353,    69,
    2889,  2890,    69,   275,    43,   393,   326,   132,  1776,   342,
     398,     4,   400,   401,   231,   395,   396,  1041,  1361,   132,
     274,   339,   122,   240,   241,   402,   359,   342,    11,   393,
     132,   326,   326,   353,   132,   393,   400,   401,   303,   395,
     396,    66,   400,   401,   326,   115,   274,   393,   115,   314,
      32,   584,   585,    43,   400,   401,    49,   608,   353,   353,
     393,   274,     4,    62,  1088,     4,     4,   400,   401,   602,
       4,   353,   139,     5,    42,    58,   337,    70,   393,    72,
     323,   353,    43,   122,   168,   400,   401,   352,   188,     4,
       3,     4,   353,    32,     5,   116,    79,    66,   131,   163,
     136,    33,   687,   220,    66,   638,   231,    49,   133,    72,
      52,    95,    66,   664,   326,   240,   241,   181,   231,    72,
      96,   103,     4,    61,    95,   342,   109,   240,   241,   231,
      72,     4,   122,   231,   266,  3024,   300,  1689,   240,   241,
    1692,   155,   240,   241,    66,    15,    30,   146,   131,    91,
     683,   271,   135,   178,   180,   191,  3045,     4,     3,     4,
      66,   122,     3,     4,   133,    66,   108,   150,   288,   289,
     287,   133,   114,    86,   274,   220,   393,   113,   298,   133,
      13,    14,   221,   400,   401,   149,    86,   201,    61,   774,
      95,   144,   116,   226,   178,     3,     4,   782,     4,   133,
     733,   271,   184,   224,   271,  2736,   242,   178,   793,   322,
     743,   133,   797,     5,   298,   208,   801,   342,   288,   289,
      61,   288,   289,   176,   809,   167,   326,   133,   330,   342,
    1585,   221,   133,    66,   279,     3,     4,    14,    15,   225,
     342,  1596,   287,   182,   342,    22,  3135,  3136,   190,  3138,
     218,  3140,  3141,    30,     4,  3144,     4,   139,   173,   174,
     221,    38,   261,    11,   285,    48,    16,    27,   393,    61,
     154,   391,   392,   178,   807,   400,   401,   276,   214,    71,
     393,    64,   275,    60,   197,   169,    66,   400,   401,   314,
      33,   393,    66,   826,   280,   393,   829,   197,   400,   401,
     224,    78,   400,   401,   340,   287,    89,   222,   247,    66,
       0,   293,   845,   251,   198,     4,   269,  3206,   202,    27,
     284,   391,   392,   856,   391,   392,   109,    78,   861,   862,
     863,   864,     4,   326,   867,   274,   869,   323,   871,   872,
     873,     3,     4,   304,   337,   314,   129,    19,    91,   219,
     133,   350,   314,   133,   236,   225,   339,   309,   101,   133,
     314,   285,   122,  2980,   306,   108,  3255,  1391,   283,    66,
     138,    43,    66,   247,   287,   328,   133,     5,   251,   964,
     264,    70,   165,   166,   217,   218,    66,   287,    66,    61,
       3,     4,   314,   238,   336,   337,     5,   174,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   349,   314,    39,
     251,   353,  2034,   314,   122,   948,    66,   950,    66,    12,
      66,    51,   955,   956,   308,   958,   959,   960,   961,   962,
     238,     5,     5,   317,   318,  2013,   133,    32,   110,   133,
      13,    14,   193,   976,   977,   228,    13,    14,     3,     4,
     983,   984,    82,   133,    95,   133,   239,   200,  2226,   251,
     132,  2378,  2379,  2380,  2381,  2382,  2383,  2384,  2385,  2386,
     303,  1004,  1005,  1006,  1007,  1008,    13,  1010,   352,  1012,
    1013,   314,   315,   133,   192,   133,    22,   133,  2256,     4,
    3107,     4,     5,    66,     5,    24,    25,     4,     5,    66,
     260,   129,  3119,  1036,  1037,  1038,   178,  1040,  1041,  1042,
     253,  1044,   156,    20,   291,  1066,  1540,  2285,    54,   352,
       5,    57,    91,    66,  1867,   138,   309,   310,    13,    14,
     281,   308,   309,  1066,   314,  1068,  1216,   178,   168,   108,
     314,   292,     5,  1223,   137,   173,   174,   290,  1081,   221,
     220,    27,   260,  1217,    90,  1088,  1089,   314,    65,   231,
    1224,  1094,   394,    26,   341,    72,    29,  2119,   240,   241,
       3,     4,     4,    13,    14,   232,    59,   106,  1111,   251,
     323,    66,  1115,   213,   256,   121,     4,   182,   124,  2141,
     133,   219,     5,   155,   101,     4,  1129,  1130,  1131,  2151,
      13,    14,  2154,    33,  1137,   388,    13,    14,   102,  2161,
       5,   388,   389,   390,  1147,    98,   393,   314,   125,     5,
     314,     3,     4,   216,  2176,   295,    66,  2179,   122,  1162,
     173,   174,   221,  1218,   314,  2187,   314,   144,  2190,   201,
       4,   178,     4,     5,   217,   218,   122,  2415,  1181,   129,
     217,   218,   247,    66,   161,   283,     5,   301,   435,    66,
     123,   168,   292,     0,   314,   309,   314,     4,   314,   176,
     342,   226,   302,   210,    72,   158,   139,   642,    96,   274,
     645,   646,   310,     3,     4,    19,   358,   359,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,   133,   192,   180,   145,   193,
     214,   393,   155,   353,   328,     4,   262,    61,   400,   401,
     303,   238,   217,   218,    35,   392,   303,    72,  1271,     5,
     283,   314,   315,   400,    64,   402,   319,   314,   315,    97,
     154,     3,     4,     3,     4,   262,     4,     5,     5,  1292,
     267,   297,   269,  3057,    43,   192,    13,    14,   201,  1302,
      15,   314,     3,     4,   237,   326,   110,   217,   218,   352,
    2358,     3,     4,    72,   260,   352,  1319,   327,  1321,   193,
     297,   298,   255,  1326,  1327,  1328,    13,    14,   202,   306,
     283,     3,     4,  1336,   217,   218,  1339,   226,  1341,   267,
     217,   218,    64,    97,    64,   234,   235,    72,   303,    66,
      80,   328,    33,    49,     5,  1358,    52,  1360,     4,   314,
     315,    45,    46,   260,   319,  1368,  1369,     3,     4,    61,
       4,    43,     5,   122,   178,    11,    72,     3,     4,    66,
    1383,     4,     5,     5,  1387,  1388,   275,     4,  1391,  1392,
    1393,    13,    14,   303,     3,     4,  1399,   352,  1401,   332,
       4,  1404,     5,  1406,   314,   315,     3,     4,    22,  2457,
       4,   388,   108,     4,     5,    13,    14,  1472,   114,    16,
     303,    13,    14,    32,   173,   174,   303,     5,  2666,   326,
       5,   314,   315,  2481,  2672,    61,   319,   314,   315,  2677,
      54,     5,   352,    57,    66,     4,    60,   251,     5,  1452,
     122,     5,   256,     5,  1457,     4,     5,   390,  1461,     5,
    1463,  1464,     4,  1484,     4,  1468,     3,     4,    66,   352,
    3050,   167,   221,   222,    66,   352,    90,     3,     4,     5,
     727,  1484,     4,  1486,     4,  1488,  1489,  1490,  1491,  3069,
       5,  1494,  1495,     4,  1497,  1498,   106,  1500,   745,  1502,
     217,   218,  1505,   133,    39,   394,    43,   121,   502,   503,
     124,   195,   196,     3,     4,  1518,    51,   321,  1197,  1198,
      90,    11,  1525,     5,  1545,     4,  1529,  1530,  1531,     4,
     217,   218,    90,     4,   283,  2557,     4,  1540,  1541,     4,
       4,  1544,  1563,   227,  2566,     5,   226,    82,     4,  1552,
       4,  1554,     4,  2575,  1557,   359,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,     4,   831,   122,   303,     3,     4,   836,
       4,     8,     8,     9,    10,   217,   218,   314,   315,   846,
     170,  1604,   319,  1606,  2652,     4,  1609,  1610,     4,  1612,
     306,  1614,   170,    96,     4,   214,   303,    30,  1621,   217,
     218,   220,  1625,     4,     4,   217,   218,   314,   315,    49,
       5,  1634,     4,   168,    10,   352,     3,     4,     5,  3219,
     336,   337,     5,   309,   127,   193,  3226,  2695,   262,     3,
       4,     5,    72,   349,  2702,     3,     4,   353,     6,     7,
     394,  2899,     4,    37,     4,   352,   202,     4,   267,    89,
     193,     4,     4,     4,   225,   225,     5,  2915,   213,     5,
     225,   303,  2920,   297,     4,     4,   225,     4,   258,   259,
       4,     4,   314,   315,   215,    27,   295,   319,   215,  1720,
     258,   259,   949,   273,  3284,   303,  3286,    72,    40,     5,
      72,   303,    72,   133,   328,   273,   314,   315,  1721,  1722,
    1723,    53,   314,   315,  2772,     5,  2774,   260,  2776,   212,
     352,  2779,   261,  2781,     4,    67,    68,     4,     4,     4,
    1743,   154,     4,   117,   225,  1748,   229,     5,     4,    95,
     320,   350,    95,     5,   352,     5,   169,   292,     5,    95,
     352,    95,   320,     4,     4,   320,     5,   302,   142,   143,
       5,  1774,  1775,  1020,     5,     5,     4,   151,     5,     4,
     108,  2901,  1785,     4,    16,   198,     5,  1790,   208,   202,
     325,     4,    16,     5,  1797,     4,   106,   396,     4,   334,
       4,   175,     5,  2923,     5,    95,    95,  2927,    95,  1812,
    2304,   185,     4,  2933,     5,  1818,   299,     5,   353,  1822,
      95,  1824,  1825,     5,  1827,  1828,  1829,     4,  1831,     5,
       5,  1834,  1835,  1836,     4,  1838,  1839,  1840,  1841,  1842,
    1843,  1844,  1845,     5,     5,   344,  1849,  1850,  1851,  1852,
      58,   264,     4,     4,    70,   275,  1859,  1860,     5,     5,
    1863,  1864,  1865,     5,     4,   348,  1869,  1870,     4,     4,
    2364,    79,    11,     5,    11,     4,   359,     4,     4,     4,
    1883,  1884,     5,  1886,  1887,     5,     4,     4,    96,     3,
       4,     5,     6,     7,  2942,   308,     4,   178,     5,     4,
     232,   109,     5,     5,   317,   318,   326,    37,     4,   187,
     409,   243,   244,   245,   246,     5,     4,   337,     3,     4,
       5,     6,     7,   131,   178,     4,     4,   135,  3048,  3049,
    2424,     5,  3052,   353,  3054,    66,     3,     4,     5,     6,
       7,    41,   150,    41,   297,   297,   330,  3067,  3068,  1970,
     320,   322,     5,  3073,  3074,  1958,  3076,  1960,  1961,     4,
    3080,     4,  1965,     4,     4,  3085,  3086,  1970,  1971,     5,
    1973,  1974,  1975,     5,  1977,  1978,     5,  1980,  3216,  1982,
    1983,     5,  1985,  1986,     4,  1988,     5,  1990,  1991,  2895,
       5,   199,  2898,     5,  2900,     5,   311,   127,   129,   311,
    2003,     5,   133,     5,     5,     4,   338,     4,  2011,     5,
    2916,  2917,     5,  2016,  2017,     5,     5,     5,     5,  2022,
       4,     4,     4,    72,     5,  2046,  3146,     5,  2031,  3149,
    2936,     5,     5,     5,  3154,     5,     5,  2058,    13,    88,
       5,  2062,   173,   174,     5,   274,  3166,   178,    97,  3169,
     116,   274,  1299,  3173,   274,     5,   274,    19,   116,   108,
       4,   116,     5,    43,   274,  2068,    43,   274,   242,   199,
     242,   201,   202,     5,   204,   205,     4,   242,   280,     5,
       5,    60,    44,   582,   242,    47,     4,     4,   219,     4,
     589,  2094,  2095,   592,     5,   144,     5,  2100,   597,     5,
       5,     5,   601,  2106,     4,   122,   122,   237,     4,     4,
    1357,     5,     5,     5,     5,     5,     4,   274,     5,   168,
       5,     4,     4,    85,  1371,     5,   256,   257,     5,  3249,
      92,     5,   262,  3253,     5,    11,   266,     4,    11,     4,
       4,   103,   104,     5,     5,     5,     5,   278,   110,     5,
       4,     4,   283,  3273,     4,     4,  2650,  2651,     5,     4,
    2654,  2655,     0,     5,  2658,  2659,   192,  3287,   274,   260,
    3290,  3291,     4,   274,   285,   224,   238,   139,   225,   310,
     274,   274,   274,   314,     4,     4,     4,     4,    13,     5,
     689,     4,     4,   274,     5,     5,   327,   159,   328,     5,
       5,   331,   311,     5,     5,     4,     4,   356,     5,     4,
       4,     4,   342,     5,     5,   177,   178,     5,  2221,  2222,
     269,  2224,   184,     5,  2718,     5,     5,     5,   274,     4,
     274,     4,   356,     4,     4,   365,     4,     4,     4,     4,
     356,   356,     5,     4,   102,     5,     5,   209,     5,   298,
       4,   260,   260,   260,  2257,  2258,  2259,  2260,  2261,  2262,
    2263,  2264,  2265,     5,  3089,  1512,  1513,     4,   260,   260,
       4,    11,     5,     4,   260,     5,     5,     4,  2281,     5,
    2283,     5,     4,   311,     5,     5,     4,   352,     5,     5,
       4,   352,     5,     5,   256,     4,   345,     5,   347,     5,
    2303,  2304,     4,   328,   352,     5,  2309,     5,     5,     4,
     328,     5,     4,     4,     4,   501,     5,  2320,  2321,  2322,
    2323,  2324,  2325,  2326,  2327,  2328,  2329,     5,     4,  2332,
    2333,  2334,  2335,  2336,  2337,  2338,  2339,     4,  2341,  2342,
    2343,     5,  2345,  2346,     5,  2348,     4,  2350,  2351,  2352,
     312,     5,     5,     4,   311,     5,     4,  3182,     5,     5,
     490,  2364,  2365,     4,   326,     4,     4,     4,     4,   868,
       4,    72,    73,    74,   504,     5,   875,     5,     5,     5,
       5,  1207,     4,   513,     5,     5,     5,     5,     4,  2883,
       4,   311,     5,     5,  2888,     4,     4,   359,    99,     5,
       3,     4,   844,     5,   100,     5,     4,   441,     5,     5,
       5,   112,   108,  2416,     5,  2418,    19,  2420,     4,  2422,
     116,  2424,  2425,     4,  2427,     5,     5,   128,     5,  2432,
    2433,     5,  2435,  2436,     4,  2438,  2930,  2440,   134,     4,
       4,  3242,     5,     5,  2465,   141,     5,     5,     4,    19,
    2453,     4,  2455,     5,     5,     5,  2459,   587,   588,  2462,
       5,   162,     4,     4,   403,     5,     4,     4,     4,  1716,
     600,   172,   168,     4,     4,   605,     5,     5,     5,     5,
       5,     5,     5,   179,   614,     4,  2507,     5,     4,     4,
       4,    61,     5,   194,     5,     4,   403,     5,  1745,     5,
       4,     4,   203,  1750,  1751,     5,  2509,   110,     5,     5,
       4,     4,     4,     4,     4,     4,  3106,     5,     5,     5,
       5,     5,   223,     5,  1023,     4,  2910,     5,   224,     4,
       4,     4,  1779,     4,  1033,     4,   232,     5,     5,     5,
     110,     4,     4,  3087,     5,  1792,     5,     5,   249,     5,
       4,     4,   403,     5,  1801,  1802,  2611,     5,     5,     5,
       4,     4,   403,     5,     4,     4,  1813,     4,     4,     4,
       4,     4,     4,     4,     4,   178,     4,   707,   708,   709,
       5,   711,     5,  1082,  1083,     4,  3182,     5,  1087,   285,
     291,  1090,     5,     4,     4,   296,     4,     4,     4,     4,
     403,     5,   298,  1102,     4,  3178,     5,     4,   178,     5,
       5,     5,   313,     4,  2617,   316,     4,     4,     4,     4,
     316,     4,     4,     4,     4,     4,  2629,  2630,  2631,  2632,
    2633,  2634,  2635,  2636,  2637,  2638,  2639,  3194,  3195,   403,
       5,   403,  2645,     4,     4,   403,     5,  2650,  2651,     5,
       4,  2654,  2655,   256,     4,  2658,  2659,  2660,  2661,  2662,
    2663,  2664,  2665,     4,  2667,  2668,  2669,     4,     4,     4,
    2673,  2674,  2675,  2676,     4,  2678,  2679,     4,  2681,  2682,
    2683,   251,  2685,  2686,     5,  2688,   256,     4,  2691,  2692,
       5,     4,     4,   403,     5,     4,   911,     5,     5,     5,
     830,     4,     4,     4,    -1,     5,     4,    -1,     5,     5,
       4,     4,  2715,     4,     4,  2718,  2719,     4,     4,     4,
    2723,     5,     4,     4,     4,  2728,  2729,     5,  2731,     5,
       4,    -1,     5,     5,     5,     5,     4,    -1,     5,     5,
       5,     4,     4,    -1,     5,     5,     5,    -1,    -1,  1248,
      -1,    -1,    -1,    -1,    -1,    -1,   359,   360,   361,   362,
     363,   364,   365,   366,   367,   368,   369,   370,   371,   372,
     373,   374,   375,   376,   377,   378,   379,   380,   381,   382,
     383,   384,   385,   386,  2787,    -1,    -1,    -1,    -1,   359,
     360,   361,   362,   363,   364,   365,   366,   367,   368,   369,
     370,   371,   372,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1653,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1665,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2862,
      -1,  1687,  1688,  2866,    -1,     4,     5,    -1,    -1,    -1,
      -1,    -1,    -1,  2876,  2877,    -1,    -1,    -1,    -1,  2882,
    2883,    20,    -1,    -1,  2887,  2888,    -1,    -1,    -1,    -1,
    2893,    -1,    -1,  2896,  2897,  1025,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1039,
      -1,    -1,    -1,    -1,    -1,  2918,  2919,    -1,    -1,  2922,
      -1,  2924,  2925,  2926,    -1,  2928,    65,  2930,  2931,    -1,
      -1,    -1,  2935,    72,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    81,    -1,    83,  2948,    -1,    -1,    -1,    88,
    1080,    -1,    91,    -1,    -1,    -1,    -1,  2960,    97,    -1,
      -1,    -1,   101,    -1,    -1,    -1,    -1,    -1,    -1,   108,
      -1,  1470,    -1,    -1,    -1,    -1,    -1,   116,  2981,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   125,    -1,  2235,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   144,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1516,    -1,    22,
    3023,    -1,    -1,  1522,    27,  3028,    -1,  3030,    -1,   168,
      -1,    -1,    -1,  3036,  1533,    -1,    -1,    -1,    -1,  2286,
      -1,    -1,    -1,    -1,    -1,    -1,  1176,   186,  3051,    -1,
      53,    54,    -1,    56,    57,    -1,    -1,  1190,  1191,    -1,
     199,   200,    -1,    -1,    -1,    68,    -1,  3070,    -1,    -1,
      -1,    -1,    -1,    -1,  3077,    -1,    -1,    -1,  3133,    82,
      83,    -1,    -1,    -1,    -1,   224,    -1,    90,    -1,    -1,
      93,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1231,    -1,
      -1,    -1,    -1,  3106,    -1,    -1,    -1,    -1,   111,    -1,
      -1,    -1,    -1,    -1,   253,    -1,    -1,   120,   121,    -1,
      -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,   267,    -1,
     269,    -1,    -1,    -1,  3137,    -1,    -1,    -1,    -1,  3142,
      -1,    -1,  3145,    -1,  1274,    -1,   285,    -1,    -1,  3152,
      -1,   290,    -1,   156,    43,    -1,    -1,    -1,    -1,   298,
    3163,    -1,    -1,    -1,    -1,  3168,    -1,   306,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    -1,    -1,    -1,    -1,    -1,   328,
    3211,  3194,  3195,    -1,   197,    -1,    -1,    -1,    -1,    -1,
    1330,    -1,    -1,    -1,    -1,   344,   345,    -1,   347,    -1,
    1340,    -1,    -1,    -1,    -1,    -1,    -1,  3220,    -1,   108,
      -1,  3224,    60,  3244,  3227,    -1,  3247,   116,    -1,    -1,
      -1,    -1,    -1,   122,    72,  3238,  3239,  3240,  3241,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3250,    -1,   388,
      -1,  3254,    -1,    -1,    -1,   144,    -1,    -1,  3261,   262,
    3263,    -1,   100,   101,    -1,   268,     4,    -1,    -1,    -1,
     108,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,   168,
      -1,    19,    -1,   286,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1791,    -1,   297,    -1,   134,   186,    -1,    -1,
      -1,    -1,    -1,   141,    -1,  2131,   144,    -1,    -1,    -1,
      -1,    -1,    -1,  2139,  2140,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2149,  2150,    -1,   329,   330,    -1,    -1,
     168,    -1,    -1,  2159,  2160,   224,  1466,    -1,    -1,    -1,
      -1,   179,    -1,    -1,    -1,    -1,    -1,    -1,  2174,  2175,
      -1,   354,    -1,    -1,  1484,    -1,  1855,    -1,    -1,  2185,
    2186,    -1,  1861,    -1,    -1,    -1,  2192,    -1,    -1,    -1,
      -1,    -1,   110,    -1,    -1,    -1,  2202,    -1,    -1,    -1,
     269,    -1,    -1,    -1,    -1,  1515,   224,    -1,    -1,    -1,
      -1,    -1,    -1,  1523,   232,    -1,   285,    -1,    -1,   402,
      -1,    -1,    -1,    -1,  1534,    -1,    -1,    -1,    -1,   298,
     178,    -1,    -1,    -1,    -1,   183,    -1,    -1,    -1,    -1,
      -1,  1551,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1563,    -1,    -1,    -1,    -1,  1568,    -1,
     178,   330,    -1,    -1,    -1,    -1,    -1,   285,    -1,  2696,
      -1,    -1,    -1,    -1,    -1,    -1,   345,    -1,   347,   348,
     298,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1967,    -1,
      -1,    -1,    -1,  1972,    -1,    -1,    -1,    -1,   316,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     328,    -1,   330,    -1,    -1,    -1,    -1,    -1,    -1,   388,
      -1,  2000,  1635,  1636,  1637,    -1,    -1,    -1,    -1,  2008,
    1643,  1644,  1645,    -1,    -1,  2014,    -1,  1650,   256,    -1,
      -1,  1654,  1655,  1656,    -1,    -1,  1659,  1660,    -1,  1662,
    1663,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2041,    -1,    -1,    -1,    -1,    -1,    -1,  2048,
     388,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1696,  1697,    -1,    -1,  1700,  1701,    -1,
      -1,  1704,    -1,    -1,  1707,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1720,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,  1749,
      -1,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,    -1,
      -1,  1781,    -1,    -1,  1784,    -1,    -1,    -1,    -1,  1789,
      -1,    -1,    -1,    -1,    -1,  1795,  1796,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1804,    -1,    -1,    -1,    -1,    -1,
      -1,  1811,    -1,    -1,    -1,    -1,    -1,     3,     4,    -1,
    2937,    -1,    -1,    -1,  2941,  2521,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    19,    -1,  2531,  2532,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2542,    -1,    -1,  2218,
      -1,    -1,    -1,    -1,  1854,  2551,    42,    -1,    -1,  2555,
    2556,    -1,    -1,    -1,    -1,    -1,  1866,    -1,  2564,  2565,
      -1,    -1,    -1,    -1,    -1,    61,    -1,  2573,  2574,    -1,
      -1,    -1,  2251,  2579,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2589,  2590,    -1,     3,     4,    -1,    -1,
      -1,    -1,    -1,    -1,  2600,    -1,  2602,    -1,    -1,    -1,
      -1,    -1,    19,    -1,    -1,    -1,    -1,    -1,    -1,  2288,
    2289,    -1,    -1,    -1,   110,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2302,    -1,    -1,    -1,    -1,  2307,  2308,
      -1,    -1,    -1,    -1,  2313,  2314,    -1,    -1,  3065,    -1,
      -1,    -1,    -1,    -1,    61,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1970,    -1,    -1,    -1,    -1,    -1,  3093,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2357,    -1,
      -1,    -1,   178,    -1,    -1,    -1,    -1,  1997,    -1,  2368,
      -1,    -1,    -1,   110,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2015,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2028,    -1,
    2030,    -1,    -1,    -1,    -1,   221,    -1,    -1,    -1,    -1,
    2040,    -1,    -1,  2043,  2044,  2045,  2046,  2047,    -1,  2049,
      -1,    -1,  2421,  2053,    -1,    -1,    -1,    -1,  2058,  2059,
    2060,  2061,  2062,  2063,    -1,   251,  2066,  2067,    -1,    -1,
     256,   178,  2072,  2073,  2074,  2075,  2445,    -1,  2078,  2079,
      19,   267,    -1,    -1,    -1,  2085,  2086,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2792,    -1,    -1,  2795,
      -1,    -1,  2798,    -1,  2473,    -1,    -1,  2110,    -1,  2478,
      -1,    -1,  2808,    -1,    -1,  2484,    -1,  3234,    -1,    -1,
    2489,  2817,  2125,    -1,  2493,    64,  2495,    -1,  2497,    -1,
    2826,  2500,  2135,  2502,    -1,    -1,    -1,  2833,    -1,    -1,
      -1,    -1,    -1,    -1,   251,    -1,    -1,    -1,  2844,   256,
      -1,    -1,    -1,   339,  2850,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   110,    -1,   359,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,    -1,    -1,    -1,  2207,    -1,    -1,    -1,    -1,    -1,
    2213,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2220,    -1,    -1,  2223,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2234,    -1,    -1,    -1,    -1,   178,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2250,    -1,   359,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
      -1,    -1,  2282,    -1,    -1,    -1,    -1,    -1,    -1,  2985,
      -1,    -1,    -1,    -1,    -1,    -1,  2992,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  3001,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  3010,    -1,    -1,   256,  2687,    19,
    3016,    -1,    -1,    -1,  3020,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    33,  2703,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2346,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    15,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    23,    -1,    -1,    -1,    -1,    -1,  2369,
      -1,    71,    72,    -1,    -1,    -1,    -1,    77,    -1,  2748,
      -1,    -1,    -1,    -1,    -1,    -1,  2755,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   333,    -1,    -1,    -1,    -1,    -1,
     100,   101,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     110,    -1,    17,  2782,    19,  2784,    -1,    -1,    -1,    -1,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,    -1,  2449,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    63,    -1,
      -1,    -1,    -1,    -1,    -1,  2465,    -1,    -1,    -1,    -1,
      -1,    -1,  2472,    -1,    -1,    -1,    -1,    -1,   178,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2855,    -1,    -1,    -1,
      -1,    -1,  2861,   193,  2494,    -1,  2865,    -1,    -1,    -1,
      -1,    -1,    -1,  2503,    -1,   110,    -1,  2507,    -1,    -1,
      -1,    -1,  2881,   213,    -1,  2518,    -1,  2520,    -1,    -1,
      -1,   126,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   238,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   256,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2939,  2940,    -1,   178,    -1,    -1,    -1,  2580,  2581,  2582,
    2583,  2584,    -1,  2586,  2587,    -1,    -1,    -1,  2591,  2592,
    2593,  2594,  2595,   198,  2597,  2598,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2608,    -1,  2610,    -1,    -1,
      -1,    -1,   312,    -1,   219,  2615,    -1,   277,  2618,    -1,
     280,    -1,    -1,   323,    -1,    -1,    -1,  2627,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2643,    -1,    -1,  2646,    -1,    -1,    -1,
      -1,   256,    -1,  2653,    -1,    -1,  2656,  2657,    -1,   359,
     360,   361,   362,   363,   364,   365,   366,   367,   368,   369,
     370,   371,   372,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,  3056,   388,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2697,  2698,   359,
     360,   361,   362,   363,   364,   365,   366,   367,   368,   369,
     370,   371,   372,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,    -1,   333,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      19,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2753,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,    61,    -1,    -1,    -1,    -1,    -1,  2791,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2800,  2801,  2802,
    2803,  2804,    -1,  2806,  2807,  3174,  2809,  2810,  2811,  2812,
    2813,    -1,  2815,  2816,    -1,  2818,  2819,  2820,  2821,  2822,
      -1,  2824,  2825,    -1,  2827,    -1,    -1,    -1,    -1,  3198,
      -1,   110,    -1,    -1,  2837,  2838,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2848,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2857,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      20,    21,    22,    -1,    -1,    -1,  3245,    -1,    -1,    -1,
      -1,    -1,    -1,    20,    21,    22,    -1,    -1,    -1,    -1,
      -1,  2891,    -1,    -1,    -1,    -1,    -1,  3266,    -1,   178,
    3269,    -1,  2902,    53,    54,    -1,    -1,    57,    -1,    -1,
      60,    -1,    -1,    19,    -1,    -1,    53,    54,    68,    -1,
      57,    -1,    72,    -1,    -1,    -1,    -1,    64,    -1,    -1,
      -1,    68,    82,    83,    -1,    72,    -1,    -1,    -1,    -1,
      90,    91,    -1,    -1,    -1,    82,    83,    -1,    -1,    19,
      -1,   101,    -1,    90,    -1,    61,    -1,    -1,   108,    -1,
      -1,    -1,    -1,    -1,   101,  2965,   116,    -1,    -1,  2969,
     120,   121,   251,    -1,   124,    -1,    -1,   256,    19,    -1,
      -1,    -1,    -1,   120,   121,    -1,    -1,   124,    -1,    -1,
      -1,    -1,  2995,    -1,   144,    -1,    -1,    -1,    -1,    -1,
      -1,  3004,    -1,    -1,   110,    -1,    -1,   144,    -1,    -1,
    3013,    -1,  3015,    -1,    -1,    -1,  3019,    -1,   168,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  3026,  3027,    -1,  3029,
      -1,   168,   102,    -1,  3034,  3035,    -1,    -1,    -1,    -1,
     110,  3041,    -1,    -1,    -1,    -1,    -1,   197,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     197,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,
     207,    -1,   178,    -1,   224,    -1,    -1,    -1,  3078,    -1,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,   178,    -1,
     260,    -1,   262,  3113,    -1,    -1,    -1,    -1,   268,   269,
    3123,    -1,  3125,   260,  3127,   262,    -1,  3130,    -1,  3132,
      -1,   268,   269,    -1,    -1,   285,   286,   178,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   297,   298,   286,
     256,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   298,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   328,    -1,
     330,    -1,    -1,    -1,    -1,    -1,   256,    -1,    -1,    -1,
      -1,   328,    -1,   330,    -1,   345,    -1,   347,    -1,    -1,
      -1,    -1,    -1,    -1,   354,    -1,   343,    -1,    -1,    -1,
      -1,  3211,    -1,    -1,    -1,   256,    -1,   354,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    3230,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   388,    -1,
      -1,    -1,    -1,    -1,  3244,    -1,    -1,  3247,    -1,    -1,
      -1,   388,    -1,   359,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   359,
     360,   361,   362,   363,   364,   365,   366,   367,   368,   369,
     370,   371,   372,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,    -1,   359,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,    44,    -1,    -1,    47,
      -1,    -1,    50,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    64,    -1,    -1,    -1,
      -1,    -1,    70,    71,    -1,    -1,    -1,    75,    76,    77,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    -1,
      -1,    -1,    -1,    -1,    92,    -1,    94,    95,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   104,   105,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   153,    -1,    -1,    -1,    -1,
      -1,   159,    -1,    -1,    -1,   163,    -1,    -1,    -1,   167,
     168,    -1,    -1,    -1,    -1,   173,   174,    -1,    -1,   177,
      -1,    -1,    -1,    -1,    -1,   183,    44,    -1,    -1,    47,
      -1,   189,    50,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   200,    -1,    -1,    -1,   204,   205,   206,    -1,
      -1,   209,   210,    71,    -1,    -1,    -1,    75,    76,    77,
      -1,    -1,    -1,    -1,   222,    -1,    -1,    85,   226,    87,
      -1,    -1,    -1,    -1,    92,    -1,    94,    95,    96,    -1,
      -1,    -1,    -1,    -1,   102,    -1,   104,    -1,    -1,    -1,
     248,    -1,   250,   251,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   263,    -1,   265,    -1,    -1,
      -1,    -1,    -1,    -1,   272,    -1,    -1,    -1,   276,    -1,
      -1,   139,   280,    -1,   282,   283,    -1,   285,    -1,    -1,
      -1,    -1,   290,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   159,    -1,    -1,    -1,    -1,    -1,    -1,   306,    -1,
     168,    -1,   170,   171,   312,   173,   174,    -1,    -1,   177,
      -1,    -1,    -1,   181,    -1,   183,   183,    -1,    -1,    -1,
      -1,   189,    -1,   331,    -1,   333,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   346,    -1,
     348,   209,   210,    -1,    -1,    -1,   214,   355,    -1,    -1,
     358,   359,    -1,    -1,   222,    -1,    -1,    -1,   226,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     248,   389,   250,    -1,    -1,    -1,    -1,    -1,    -1,   257,
     398,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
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
     387,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     398,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386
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
     347,   388,   563,    72,   208,   275,   353,   420,     5,     4,
     226,   234,   235,   275,   394,   419,   406,   416,   406,   416,
       5,   406,    43,   122,   406,   604,   408,   406,   416,   418,
     603,   406,   423,   406,     4,   417,    59,    98,   158,   283,
     608,     4,     4,   406,     4,   168,   298,   609,     5,   416,
       4,    43,   122,   406,   620,   406,   106,    66,   133,   173,
     174,   283,   314,   623,   133,   642,    66,   129,   133,   173,
     174,   178,   219,   278,   283,   310,   314,   327,   624,   625,
      66,   133,   314,   641,     5,    66,   133,   314,   622,     4,
      36,   118,   232,   613,    72,   408,   438,    72,   408,   439,
      72,   408,   440,    12,   137,   216,   612,   406,    18,   233,
     322,   408,   436,     4,   406,   260,   406,   441,   406,    64,
     310,     4,   406,   406,     4,   261,   339,   651,     4,   330,
     649,     4,   330,   650,     4,   423,   138,   406,   654,   406,
     406,     4,     5,   406,    11,   406,   406,   408,   406,    32,
     103,   184,   287,   293,   422,   422,     4,   226,   406,   406,
       4,     4,     4,   406,   406,   406,   406,   406,   406,     4,
     406,     4,   406,   406,     4,     4,     4,     4,     4,     4,
       4,     5,     5,   416,     4,     5,     5,    70,   406,   406,
     412,   414,   414,   416,   406,   406,   406,   406,   406,   406,
     406,   416,   418,   415,   406,   406,   415,   406,     5,   309,
     113,   214,   480,   394,   220,   287,   483,   193,    86,   197,
     287,   484,   155,   201,   464,   464,     4,   487,     4,   489,
      89,   323,   220,   295,   491,   202,   492,   193,     4,   423,
     406,   406,   416,   416,   423,   423,   423,   416,   423,   406,
     416,     4,   505,     4,   418,   503,   225,     4,   187,   359,
     504,   225,   416,     4,   147,   339,   507,     5,     5,   477,
       4,   225,   149,   284,   409,   406,     4,   511,   511,   511,
     511,     4,     5,    20,    65,    72,   101,   125,   144,   161,
     168,   176,   238,   262,   267,   269,   297,   298,   306,   328,
     388,   573,     4,   225,     4,     4,     4,   418,   215,   215,
      72,   521,    72,   522,    72,   523,    18,   233,   322,   519,
     260,   524,   406,     5,   478,   261,   526,   417,   423,     5,
     416,   416,   416,   416,     4,     4,     4,   408,     4,     4,
     225,   406,   420,     5,   406,   408,     4,    13,    14,    66,
     217,   218,   303,   314,   315,   352,    95,    95,    95,     5,
     417,     5,     5,    13,    14,    66,   217,   218,   303,   314,
     315,   319,   352,    95,    95,   178,    95,   178,   178,   183,
     417,   546,   551,    95,   178,     5,   544,     4,     4,    13,
      66,   217,   303,   314,   352,     5,   417,     5,    13,   178,
     210,   428,   417,     5,     5,   417,     4,   406,   417,    20,
      21,    22,    53,    54,    57,    60,    68,    72,    82,    83,
      90,    91,   101,   108,   116,   120,   121,   124,   144,   168,
     197,   224,   260,   262,   268,   269,   285,   286,   297,   298,
     328,   330,   345,   347,   354,   388,    72,    88,    97,   108,
     144,   168,   224,   269,   298,   345,   347,   320,     4,    32,
     182,   247,   274,   566,     5,    69,   115,   271,   288,   289,
     391,   392,   572,   108,   564,     4,    16,   298,   570,    43,
     122,   221,   571,     4,     5,    16,   242,   340,   406,   298,
     572,   580,   139,   572,   581,    38,    43,   122,   148,   221,
     339,   406,   582,   416,   408,   100,   108,   116,   134,   141,
     168,   179,   224,   232,   285,   298,   316,   585,    43,   122,
     221,     5,   298,   329,   589,    16,   136,   191,   242,   340,
     590,   330,   408,   591,     5,   108,   116,   348,    16,    16,
       4,     5,   419,   406,   408,   406,   406,   406,   406,   406,
     406,   423,   406,   406,   415,   406,     4,   423,     4,    43,
     122,   221,   304,   610,    43,   122,   221,   304,   611,     4,
     106,     5,     5,    95,    95,    95,     4,     5,     5,    95,
       5,    95,   178,    95,   178,   625,    66,   133,   178,   314,
     629,    66,   133,   314,   640,    95,   178,    66,   133,   314,
     627,     4,    66,   133,   314,   626,     5,     5,     4,     5,
       5,     4,     4,     5,     5,     5,   406,   322,   408,   437,
     406,   406,   406,   406,   406,     4,   406,   646,   406,   406,
     417,    70,     4,     4,     5,     4,     4,     5,     4,   106,
     300,   424,   406,   406,    11,     5,    11,   406,   406,    11,
       4,    11,     4,     4,   406,   406,   406,   406,   406,     4,
     406,     5,   406,    32,   406,   457,     5,     4,     4,    16,
       4,   408,     4,     4,   423,     5,   416,     4,   423,   406,
     406,   406,   416,   406,   415,   406,   406,     5,     5,   406,
     418,   406,     4,   416,   406,   423,   423,   424,   424,   424,
     423,   415,   406,   423,   406,   409,   506,   187,     5,     4,
     423,   178,   178,     4,     5,     4,     4,   406,   501,    41,
      41,   406,    20,    21,    22,    53,    54,    57,    64,    68,
      72,    82,    83,    90,   101,   120,   121,   124,   144,   168,
     197,   207,   260,   262,   268,   269,   286,   298,   328,   330,
     343,   354,   388,    72,   144,   176,   269,   328,   320,    32,
     182,   247,   274,   574,   406,   238,   406,   575,    16,   406,
     297,   585,   297,   238,   406,   576,   330,   577,    16,   107,
     409,   406,   322,   520,   406,     5,   424,     4,     4,    61,
     416,     4,     5,   537,   406,     5,     5,     5,   428,   428,
     186,   305,   426,     4,     4,     5,     5,   541,   541,   541,
       5,     5,   311,   311,     5,     5,     5,    16,   180,   427,
     427,   426,     4,     4,   426,     5,     5,   545,     5,   552,
       5,   553,   552,   553,   183,   387,   417,   549,     5,   548,
       5,   552,   553,     5,    13,    14,    66,   217,   218,   303,
     314,   315,   319,   352,     4,     4,     5,     5,   428,   426,
       4,     5,     5,     5,     5,     5,    13,     5,     5,   423,
      90,   170,   258,   259,   273,   320,   432,     6,     7,   406,
     411,   274,   274,   274,   116,    43,    72,   108,   116,   122,
     144,   168,   186,   224,   269,   285,   298,   330,   345,   347,
     348,   388,   565,   274,     5,    27,   122,   188,   274,   326,
      28,   155,   343,   116,    22,    54,    57,    90,   121,   124,
     262,   297,     4,    22,    54,    57,    60,    90,   121,   124,
     262,   297,   328,    43,   274,   274,   116,     5,   242,    27,
     122,   260,    38,   148,   339,   406,   156,   301,   309,   260,
     280,   416,   585,    43,   145,   260,   326,   280,   242,     5,
       5,   285,    27,   122,   260,     4,     5,     5,   242,    38,
     148,   339,   406,   585,   242,    60,   408,     4,     4,   406,
       5,   352,    22,    27,    53,    54,    56,    57,    68,    82,
      83,    90,    93,   111,   120,   121,   124,   156,   197,   262,
     268,   286,   297,   329,   330,   354,   402,   567,     4,   406,
     406,   406,   406,   406,   572,   416,     5,     4,     5,   406,
     406,   416,   406,   408,   406,   406,   572,     5,     5,   406,
     406,   408,     5,    16,     5,     5,   406,   406,   406,   415,
     406,   406,     4,   406,   406,   122,   406,   406,   122,     4,
      45,    46,   195,   196,   227,   434,   434,    66,   133,   314,
     637,    66,   133,   314,   634,    66,   133,   314,   631,   434,
       5,    66,   133,   314,   628,    66,   133,   314,   639,    66,
     133,   314,   638,    66,   133,   314,   636,    66,   133,   314,
     635,     5,     5,    66,   133,   314,   630,     4,     5,     5,
       4,    66,   133,   314,   633,    66,   133,   314,   632,     5,
       5,     4,     5,     5,     4,   434,   434,   434,   406,   406,
     406,   406,   406,     4,   416,   406,   423,   417,     5,     5,
      11,   406,   416,   418,   406,    11,   406,   406,   406,    64,
     406,     4,   406,   406,     4,   406,   406,     5,   406,     5,
     406,   457,     5,     5,    50,   312,   465,     5,   408,   408,
     416,   423,     4,   406,     4,     4,     4,   423,   416,   406,
     406,   406,   406,   423,   416,   424,   415,   406,     4,   424,
     406,     4,   418,     5,    24,    25,   106,   425,     4,   416,
     406,   406,     4,   406,     5,    90,   170,   258,   259,   273,
     320,   416,   418,   274,   274,   274,    21,   274,   416,   274,
      27,   122,   188,   274,   326,    28,   155,   343,    21,   274,
     274,   274,    21,   274,    27,   122,   192,   260,   192,   156,
     301,   309,   260,   192,   260,   335,   585,   145,   192,   260,
     326,     4,   285,    27,   122,   192,   260,   585,   238,    16,
     399,   406,   406,   406,   406,   406,   406,   225,     4,   406,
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
#line 2985 "frame/parser.Y"
    {fr->orientCmd(Coord::XX);;}
    break;

  case 1312:
#line 2986 "frame/parser.Y"
    {fr->orientCmd(Coord::YY);;}
    break;

  case 1313:
#line 2987 "frame/parser.Y"
    {fr->orientCmd(Coord::XY);;}
    break;

  case 1314:
#line 2988 "frame/parser.Y"
    {fr->orientCmd(Coord::NORMAL);;}
    break;

  case 1315:
#line 2992 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1316:
#line 2993 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1317:
#line 2995 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1318:
#line 3000 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1320:
#line 3002 "frame/parser.Y"
    {fr->panBBoxCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1322:
#line 3004 "frame/parser.Y"
    {fr->panPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1323:
#line 3007 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1324:
#line 3009 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1325:
#line 3014 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1326:
#line 3017 "frame/parser.Y"
    {fr->panBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1327:
#line 3018 "frame/parser.Y"
    {fr->panMotionCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1328:
#line 3019 "frame/parser.Y"
    {fr->panEndCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1329:
#line 3022 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1330:
#line 3024 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->pannerCmd((Coord::CoordSystem)(yyvsp[(2) - (3)].integer),(Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1331:
#line 3028 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 1332:
#line 3029 "frame/parser.Y"
    {fr->updatePannerCmd();;}
    break;

  case 1333:
#line 3033 "frame/parser.Y"
    {fr->psColorSpaceCmd((PSColorSpace)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1334:
#line 3034 "frame/parser.Y"
    {fr->psLevelCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1335:
#line 3035 "frame/parser.Y"
    {fr->psResolutionCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1336:
#line 3036 "frame/parser.Y"
    {
	  // backward compatibility with backup
	;}
    break;

  case 1337:
#line 3042 "frame/parser.Y"
    {fr->precCmd((yyvsp[(1) - (9)].integer),(yyvsp[(2) - (9)].integer),(yyvsp[(3) - (9)].integer),(yyvsp[(4) - (9)].integer),(yyvsp[(5) - (9)].integer),(yyvsp[(6) - (9)].integer),(yyvsp[(7) - (9)].integer),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 1338:
#line 3043 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->precCmd((yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));
	;}
    break;

  case 1339:
#line 3049 "frame/parser.Y"
    {(yyval.integer) = BW;;}
    break;

  case 1340:
#line 3050 "frame/parser.Y"
    {(yyval.integer) = GRAY;;}
    break;

  case 1341:
#line 3051 "frame/parser.Y"
    {(yyval.integer) = RGB;;}
    break;

  case 1342:
#line 3052 "frame/parser.Y"
    {(yyval.integer) = CMYK;;}
    break;

  case 1345:
#line 3060 "frame/parser.Y"
    {fr->regionHighliteBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1346:
#line 3062 "frame/parser.Y"
    {fr->regionHighliteMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1347:
#line 3063 "frame/parser.Y"
    {fr->regionHighliteEndCmd();;}
    break;

  case 1348:
#line 3064 "frame/parser.Y"
    {fr->regionHighliteShiftEndCmd();;}
    break;

  case 1349:
#line 3068 "frame/parser.Y"
    {fr->regionSelectBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1350:
#line 3069 "frame/parser.Y"
    {fr->regionSelectMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1351:
#line 3070 "frame/parser.Y"
    {fr->regionSelectEndCmd();;}
    break;

  case 1352:
#line 3071 "frame/parser.Y"
    {fr->regionSelectShiftEndCmd();;}
    break;

  case 1353:
#line 3074 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::MIP;;}
    break;

  case 1354:
#line 3075 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AIP;;}
    break;

  case 1355:
#line 3076 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::FIP;;}
    break;

  case 1356:
#line 3079 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::NONE;;}
    break;

  case 1357:
#line 3080 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AZIMUTH;;}
    break;

  case 1358:
#line 3081 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::ELEVATION;;}
    break;

  case 1359:
#line 3084 "frame/parser.Y"
    {fr->revealCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1360:
#line 3085 "frame/parser.Y"
    {fr->revealClearCmd();;}
    break;

  case 1361:
#line 3088 "frame/parser.Y"
    {fr->setRGBChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1362:
#line 3089 "frame/parser.Y"
    {fr->setRGBSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1363:
#line 3090 "frame/parser.Y"
    {fr->setRGBViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1364:
#line 3094 "frame/parser.Y"
    {fr->setMultiColorSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1365:
#line 3097 "frame/parser.Y"
    {fr->setHLSChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1366:
#line 3098 "frame/parser.Y"
    {fr->setHLSChannelCmd("hue");;}
    break;

  case 1367:
#line 3099 "frame/parser.Y"
    {fr->setHLSChannelCmd("saturation");;}
    break;

  case 1368:
#line 3100 "frame/parser.Y"
    {fr->setHLSSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1369:
#line 3101 "frame/parser.Y"
    {fr->setHLSViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1370:
#line 3104 "frame/parser.Y"
    {fr->setHSVChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1371:
#line 3105 "frame/parser.Y"
    {fr->setHSVChannelCmd("hue");;}
    break;

  case 1372:
#line 3106 "frame/parser.Y"
    {fr->setHSVChannelCmd("saturation");;}
    break;

  case 1373:
#line 3107 "frame/parser.Y"
    {fr->setHSVChannelCmd("value");;}
    break;

  case 1374:
#line 3108 "frame/parser.Y"
    {fr->setHSVSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1375:
#line 3109 "frame/parser.Y"
    {fr->setHSVViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1376:
#line 3112 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1377:
#line 3113 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (2)].real))));;}
    break;

  case 1379:
#line 3115 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (2)].real))));;}
    break;

  case 1380:
#line 3116 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (3)].real))));;}
    break;

  case 1381:
#line 3119 "frame/parser.Y"
    {fr->rotateBeginCmd();;}
    break;

  case 1382:
#line 3120 "frame/parser.Y"
    {fr->rotateMotionCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1383:
#line 3121 "frame/parser.Y"
    {fr->rotateEndCmd();;}
    break;

  case 1389:
#line 3129 "frame/parser.Y"
    {fr->savePhotoCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1390:
#line 3132 "frame/parser.Y"
    {fr->savePixelMaskFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1391:
#line 3133 "frame/parser.Y"
    {fr->savePixelMaskChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1392:
#line 3134 "frame/parser.Y"
    {fr->savePixelMaskSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1393:
#line 3138 "frame/parser.Y"
    {fr->saveArrayFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1394:
#line 3140 "frame/parser.Y"
    {fr->saveArrayChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1395:
#line 3142 "frame/parser.Y"
    {fr->saveArraySocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1412:
#line 3163 "frame/parser.Y"
    {fr->saveFitsFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1413:
#line 3164 "frame/parser.Y"
    {fr->saveFitsChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1414:
#line 3165 "frame/parser.Y"
    {fr->saveFitsSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1415:
#line 3168 "frame/parser.Y"
    {fr->saveFitsTableFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1416:
#line 3169 "frame/parser.Y"
    {fr->saveFitsTableChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1417:
#line 3170 "frame/parser.Y"
    {fr->saveFitsTableSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1418:
#line 3173 "frame/parser.Y"
    {fr->saveFitsSliceFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1419:
#line 3174 "frame/parser.Y"
    {fr->saveFitsSliceChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1420:
#line 3175 "frame/parser.Y"
    {fr->saveFitsSliceSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1421:
#line 3178 "frame/parser.Y"
    {fr->saveFitsExtCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1422:
#line 3179 "frame/parser.Y"
    {fr->saveFitsExtCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1423:
#line 3180 "frame/parser.Y"
    {fr->saveFitsExtCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1425:
#line 3184 "frame/parser.Y"
    {fr->saveFitsMosaicFileCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1426:
#line 3185 "frame/parser.Y"
    {fr->saveFitsMosaicChannelCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1427:
#line 3186 "frame/parser.Y"
    {fr->saveFitsMosaicSocketCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1428:
#line 3189 "frame/parser.Y"
    {fr->saveFitsMosaicImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1429:
#line 3190 "frame/parser.Y"
    {fr->saveFitsMosaicImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1430:
#line 3191 "frame/parser.Y"
    {fr->saveFitsMosaicImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1431:
#line 3195 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1432:
#line 3197 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1433:
#line 3199 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1434:
#line 3202 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1435:
#line 3203 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1436:
#line 3204 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1437:
#line 3207 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1438:
#line 3208 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1439:
#line 3209 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1440:
#line 3213 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1441:
#line 3215 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1442:
#line 3217 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1443:
#line 3220 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1444:
#line 3221 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1445:
#line 3222 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1446:
#line 3225 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1447:
#line 3226 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1448:
#line 3227 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1449:
#line 3231 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1450:
#line 3233 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1451:
#line 3235 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1452:
#line 3238 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1453:
#line 3239 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1454:
#line 3240 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1455:
#line 3243 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1456:
#line 3244 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1457:
#line 3245 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1458:
#line 3248 "frame/parser.Y"
    {fr->saveFitsResampleFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1459:
#line 3249 "frame/parser.Y"
    {fr->saveFitsResampleChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1460:
#line 3250 "frame/parser.Y"
    {fr->saveFitsResampleSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1461:
#line 3254 "frame/parser.Y"
    {fr->saveNRRDFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1462:
#line 3256 "frame/parser.Y"
    {fr->saveNRRDChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1463:
#line 3258 "frame/parser.Y"
    {fr->saveNRRDSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1464:
#line 3262 "frame/parser.Y"
    {fr->saveENVIFileCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (FitsFile::ArchType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1465:
#line 3266 "frame/parser.Y"
    {fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real));;}
    break;

  case 1466:
#line 3268 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1467:
#line 3272 "frame/parser.Y"
    {fr->smoothDeleteCmd();;}
    break;

  case 1468:
#line 3275 "frame/parser.Y"
    {(yyval.integer) = Context::BOXCAR;;}
    break;

  case 1469:
#line 3276 "frame/parser.Y"
    {(yyval.integer) = Context::TOPHAT;;}
    break;

  case 1470:
#line 3277 "frame/parser.Y"
    {(yyval.integer) = Context::GAUSSIAN;;}
    break;

  case 1471:
#line 3278 "frame/parser.Y"
    {(yyval.integer) = Context::ELLIPTIC;;}
    break;

  case 1472:
#line 3281 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1473:
#line 3283 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(1) - (5)].integer),BBox((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1474:
#line 3285 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1475:
#line 3288 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(2) - (6)].integer),BBox((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 1477:
#line 3290 "frame/parser.Y"
    {fr->updateFitsCenterCmd();;}
    break;

  case 1478:
#line 3292 "frame/parser.Y"
    {fr->updateFitsCenterCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1479:
#line 3295 "frame/parser.Y"
    {fr->sliceCmd(2,(yyvsp[(1) - (1)].integer));;}
    break;

  case 1480:
#line 3296 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1481:
#line 3297 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].real), (Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1482:
#line 3300 "frame/parser.Y"
    {fr->warpCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1483:
#line 3301 "frame/parser.Y"
    {fr->warpToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1484:
#line 3305 "frame/parser.Y"
    {fr->wcsCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1486:
#line 3307 "frame/parser.Y"
    {fr->wcsResetCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1489:
#line 3312 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1490:
#line 3313 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1491:
#line 3314 "frame/parser.Y"
    {fr->wcsAppendTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1492:
#line 3317 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1493:
#line 3318 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1494:
#line 3319 "frame/parser.Y"
    {fr->wcsReplaceTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1495:
#line 3322 "frame/parser.Y"
    {fr->wcsAlignCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1496:
#line 3324 "frame/parser.Y"
    {
	  // used by backup
	  fr->wcsAlignCmd((yyvsp[(1) - (3)].integer), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1497:
#line 3329 "frame/parser.Y"
    {fr->wcsAlign2Cmd((yyvsp[(2) - (4)].integer), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1498:
#line 3330 "frame/parser.Y"
    {fr->wcsAlignPointerClearCmd();;}
    break;

  case 1499:
#line 3333 "frame/parser.Y"
    {
#ifdef __WIN32
	  fr->win32PrintCmd();
#endif
	;}
    break;

  case 1500:
#line 3340 "frame/parser.Y"
    {fr->zoomCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1501:
#line 3342 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1502:
#line 3344 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1503:
#line 3349 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(6) - (6)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 1505:
#line 3353 "frame/parser.Y"
    {fr->zoomToFitCmd(1);;}
    break;

  case 1506:
#line 3354 "frame/parser.Y"
    {fr->zoomToFitCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1507:
#line 3355 "frame/parser.Y"
    {fr->zoomToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1508:
#line 3357 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1509:
#line 3359 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1510:
#line 3364 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)), Vector((yyvsp[(6) - (6)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (6)].integer), (Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;


/* Line 1267 of yacc.c.  */
#line 12516 "frame/parser.C"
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


#line 3368 "frame/parser.Y"


static void setProps(unsigned short* props, unsigned short prop, int value)
{
  if (value)
    *props |= prop;
  else
    *props &= ~prop;
}

