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
     LOGICALAND_ = 457,
     LOG_ = 458,
     LUMINOSITY_ = 459,
     MACOSX_ = 460,
     MAGNIFIER_ = 461,
     MATCH_ = 462,
     MAP_ = 463,
     MARK_ = 464,
     MARKER_ = 465,
     MASK_ = 466,
     MEDIAN_ = 467,
     MESSAGE_ = 468,
     METHOD_ = 469,
     MINMAX_ = 470,
     MINOR_ = 471,
     MIP_ = 472,
     MMAP_ = 473,
     MMAPINCR_ = 474,
     MOSAIC_ = 475,
     MODE_ = 476,
     MOTION_ = 477,
     MULTICOLOR_ = 478,
     MULTIPLY_ = 479,
     MOVE_ = 480,
     NAME_ = 481,
     NAN_ = 482,
     NATIVE_ = 483,
     NAXES_ = 484,
     NEW_ = 485,
     NEXT_ = 486,
     NO_ = 487,
     NONE_ = 488,
     NORMAL_ = 489,
     NONNAN_ = 490,
     NONZERO_ = 491,
     NOW_ = 492,
     NRRD_ = 493,
     NUMBER_ = 494,
     OBJECT_ = 495,
     OFF_ = 496,
     ON_ = 497,
     ONLY_ = 498,
     OPENARROW_ = 499,
     OPENBOX_ = 500,
     OPENCIRCLE_ = 501,
     OPENTRIANGLE_ = 502,
     OPTION_ = 503,
     ORIENT_ = 504,
     OVERLAY_ = 505,
     PAN_ = 506,
     PANNER_ = 507,
     PARSER_ = 508,
     PASTE_ = 509,
     PERF_ = 510,
     PHOTO_ = 511,
     PHYSICAL_ = 512,
     PIXEL_ = 513,
     PLOT2D_ = 514,
     PLOT3D_ = 515,
     POINT_ = 516,
     POINTER_ = 517,
     POLYGON_ = 518,
     POSTSCRIPT_ = 519,
     POW_ = 520,
     PRECISION_ = 521,
     PRINT_ = 522,
     PRESERVE_ = 523,
     PROJECTION_ = 524,
     PROPERTY_ = 525,
     PUBLICATION_ = 526,
     PROS_ = 527,
     QUERY_ = 528,
     RADIAL_ = 529,
     RADIUS_ = 530,
     RANGE_ = 531,
     REGION_ = 532,
     REPLACE_ = 533,
     RESAMPLE_ = 534,
     RESCAN_ = 535,
     RESET_ = 536,
     RESOLUTION_ = 537,
     REVEAL_ = 538,
     RGB_ = 539,
     ROOT_ = 540,
     ROTATE_ = 541,
     RULER_ = 542,
     SAMPLE_ = 543,
     SAOIMAGE_ = 544,
     SAOTNG_ = 545,
     SAVE_ = 546,
     SATURATION_ = 547,
     SCALE_ = 548,
     SCAN_ = 549,
     SCIENTIFIC_ = 550,
     SCOPE_ = 551,
     SCREEN_ = 552,
     SEGMENT_ = 553,
     SELECT_ = 554,
     SET_ = 555,
     SEXAGESIMAL_ = 556,
     SHAPE_ = 557,
     SHADE_ = 558,
     SHARED_ = 559,
     SHIFT_ = 560,
     SHMID_ = 561,
     SHOW_ = 562,
     SIGMA_ = 563,
     SINH_ = 564,
     SIZE_ = 565,
     SLICE_ = 566,
     SMMAP_ = 567,
     SMOOTH_ = 568,
     SOFTLIGHT_ = 569,
     SOCKET_ = 570,
     SOCKETGZ_ = 571,
     SOURCE_ = 572,
     SQRT_ = 573,
     SQUARED_ = 574,
     SSHARED_ = 575,
     STATS_ = 576,
     STATUS_ = 577,
     STRENGTH_ = 578,
     STYLE_ = 579,
     SUM_ = 580,
     SYNC_ = 581,
     SYSTEM_ = 582,
     TABLE_ = 583,
     TAG_ = 584,
     TEMPLATE_ = 585,
     TEXT_ = 586,
     THREADS_ = 587,
     TIFF_ = 588,
     THREED_ = 589,
     THRESHOLD_ = 590,
     THICK_ = 591,
     TOP_ = 592,
     TRANSPARENCY_ = 593,
     TRIANGLE_ = 594,
     TO_ = 595,
     TOGGLE_ = 596,
     TOPHAT_ = 597,
     TRUE_ = 598,
     TYPE_ = 599,
     UNDO_ = 600,
     UNHIGHLITE_ = 601,
     UNLOAD_ = 602,
     UNSELECT_ = 603,
     UPDATE_ = 604,
     UP_ = 605,
     USER_ = 606,
     VALUE_ = 607,
     VAR_ = 608,
     VIEW_ = 609,
     VECTOR_ = 610,
     VERSION_ = 611,
     VERTEX_ = 612,
     VERTICAL_ = 613,
     WARP_ = 614,
     WCS_ = 615,
     WCSA_ = 616,
     WCSB_ = 617,
     WCSC_ = 618,
     WCSD_ = 619,
     WCSE_ = 620,
     WCSF_ = 621,
     WCSG_ = 622,
     WCSH_ = 623,
     WCSI_ = 624,
     WCSJ_ = 625,
     WCSK_ = 626,
     WCSL_ = 627,
     WCSM_ = 628,
     WCSN_ = 629,
     WCSO_ = 630,
     WCSP_ = 631,
     WCSQ_ = 632,
     WCSR_ = 633,
     WCSS_ = 634,
     WCST_ = 635,
     WCSU_ = 636,
     WCSV_ = 637,
     WCSW_ = 638,
     WCSX_ = 639,
     WCSY_ = 640,
     WCSZ_ = 641,
     WCS0_ = 642,
     WFPC2_ = 643,
     WIDTH_ = 644,
     WIN32_ = 645,
     XISF_ = 646,
     XML_ = 647,
     XY_ = 648,
     YES_ = 649,
     ZERO_ = 650,
     ZMAX_ = 651,
     ZSCALE_ = 652,
     PIXMASK_ = 653,
     ZOOM_ = 654,
     FIELDS_ = 655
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
#define LOGICALAND_ 457
#define LOG_ 458
#define LUMINOSITY_ 459
#define MACOSX_ 460
#define MAGNIFIER_ 461
#define MATCH_ 462
#define MAP_ 463
#define MARK_ 464
#define MARKER_ 465
#define MASK_ 466
#define MEDIAN_ 467
#define MESSAGE_ 468
#define METHOD_ 469
#define MINMAX_ 470
#define MINOR_ 471
#define MIP_ 472
#define MMAP_ 473
#define MMAPINCR_ 474
#define MOSAIC_ 475
#define MODE_ 476
#define MOTION_ 477
#define MULTICOLOR_ 478
#define MULTIPLY_ 479
#define MOVE_ 480
#define NAME_ 481
#define NAN_ 482
#define NATIVE_ 483
#define NAXES_ 484
#define NEW_ 485
#define NEXT_ 486
#define NO_ 487
#define NONE_ 488
#define NORMAL_ 489
#define NONNAN_ 490
#define NONZERO_ 491
#define NOW_ 492
#define NRRD_ 493
#define NUMBER_ 494
#define OBJECT_ 495
#define OFF_ 496
#define ON_ 497
#define ONLY_ 498
#define OPENARROW_ 499
#define OPENBOX_ 500
#define OPENCIRCLE_ 501
#define OPENTRIANGLE_ 502
#define OPTION_ 503
#define ORIENT_ 504
#define OVERLAY_ 505
#define PAN_ 506
#define PANNER_ 507
#define PARSER_ 508
#define PASTE_ 509
#define PERF_ 510
#define PHOTO_ 511
#define PHYSICAL_ 512
#define PIXEL_ 513
#define PLOT2D_ 514
#define PLOT3D_ 515
#define POINT_ 516
#define POINTER_ 517
#define POLYGON_ 518
#define POSTSCRIPT_ 519
#define POW_ 520
#define PRECISION_ 521
#define PRINT_ 522
#define PRESERVE_ 523
#define PROJECTION_ 524
#define PROPERTY_ 525
#define PUBLICATION_ 526
#define PROS_ 527
#define QUERY_ 528
#define RADIAL_ 529
#define RADIUS_ 530
#define RANGE_ 531
#define REGION_ 532
#define REPLACE_ 533
#define RESAMPLE_ 534
#define RESCAN_ 535
#define RESET_ 536
#define RESOLUTION_ 537
#define REVEAL_ 538
#define RGB_ 539
#define ROOT_ 540
#define ROTATE_ 541
#define RULER_ 542
#define SAMPLE_ 543
#define SAOIMAGE_ 544
#define SAOTNG_ 545
#define SAVE_ 546
#define SATURATION_ 547
#define SCALE_ 548
#define SCAN_ 549
#define SCIENTIFIC_ 550
#define SCOPE_ 551
#define SCREEN_ 552
#define SEGMENT_ 553
#define SELECT_ 554
#define SET_ 555
#define SEXAGESIMAL_ 556
#define SHAPE_ 557
#define SHADE_ 558
#define SHARED_ 559
#define SHIFT_ 560
#define SHMID_ 561
#define SHOW_ 562
#define SIGMA_ 563
#define SINH_ 564
#define SIZE_ 565
#define SLICE_ 566
#define SMMAP_ 567
#define SMOOTH_ 568
#define SOFTLIGHT_ 569
#define SOCKET_ 570
#define SOCKETGZ_ 571
#define SOURCE_ 572
#define SQRT_ 573
#define SQUARED_ 574
#define SSHARED_ 575
#define STATS_ 576
#define STATUS_ 577
#define STRENGTH_ 578
#define STYLE_ 579
#define SUM_ 580
#define SYNC_ 581
#define SYSTEM_ 582
#define TABLE_ 583
#define TAG_ 584
#define TEMPLATE_ 585
#define TEXT_ 586
#define THREADS_ 587
#define TIFF_ 588
#define THREED_ 589
#define THRESHOLD_ 590
#define THICK_ 591
#define TOP_ 592
#define TRANSPARENCY_ 593
#define TRIANGLE_ 594
#define TO_ 595
#define TOGGLE_ 596
#define TOPHAT_ 597
#define TRUE_ 598
#define TYPE_ 599
#define UNDO_ 600
#define UNHIGHLITE_ 601
#define UNLOAD_ 602
#define UNSELECT_ 603
#define UPDATE_ 604
#define UP_ 605
#define USER_ 606
#define VALUE_ 607
#define VAR_ 608
#define VIEW_ 609
#define VECTOR_ 610
#define VERSION_ 611
#define VERTEX_ 612
#define VERTICAL_ 613
#define WARP_ 614
#define WCS_ 615
#define WCSA_ 616
#define WCSB_ 617
#define WCSC_ 618
#define WCSD_ 619
#define WCSE_ 620
#define WCSF_ 621
#define WCSG_ 622
#define WCSH_ 623
#define WCSI_ 624
#define WCSJ_ 625
#define WCSK_ 626
#define WCSL_ 627
#define WCSM_ 628
#define WCSN_ 629
#define WCSO_ 630
#define WCSP_ 631
#define WCSQ_ 632
#define WCSR_ 633
#define WCSS_ 634
#define WCST_ 635
#define WCSU_ 636
#define WCSV_ 637
#define WCSW_ 638
#define WCSX_ 639
#define WCSY_ 640
#define WCSZ_ 641
#define WCS0_ 642
#define WFPC2_ 643
#define WIDTH_ 644
#define WIN32_ 645
#define XISF_ 646
#define XML_ 647
#define XY_ 648
#define YES_ 649
#define ZERO_ 650
#define ZMAX_ 651
#define ZSCALE_ 652
#define PIXMASK_ 653
#define ZOOM_ 654
#define FIELDS_ 655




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
#line 957 "frame/parser.C"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 970 "frame/parser.C"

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
#define YYLAST   6192

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  405
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  251
/* YYNRULES -- Number of rules.  */
#define YYNRULES  1517
/* YYNRULES -- Number of states.  */
#define YYNSTATES  3303

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   655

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
       2,   404,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   402,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   403,   401,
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
     395,   396,   397,   398,   399,   400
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
     353,   355,   357,   359,   360,   362,   364,   366,   368,   370,
     372,   374,   376,   378,   380,   382,   384,   386,   388,   390,
     392,   394,   396,   398,   400,   402,   404,   406,   408,   410,
     412,   414,   416,   418,   420,   421,   423,   425,   427,   429,
     431,   433,   435,   436,   438,   440,   441,   443,   445,   447,
     448,   450,   452,   453,   455,   457,   458,   460,   462,   464,
     466,   468,   470,   472,   474,   476,   478,   480,   482,   484,
     486,   487,   489,   491,   493,   495,   497,   499,   501,   503,
     504,   506,   508,   510,   512,   514,   516,   518,   519,   521,
     523,   525,   526,   528,   530,   532,   534,   536,   539,   542,
     545,   548,   551,   554,   557,   560,   563,   566,   568,   571,
     574,   577,   579,   582,   584,   587,   589,   592,   594,   597,
     600,   607,   610,   615,   618,   621,   624,   628,   631,   634,
     636,   639,   641,   644,   649,   655,   658,   662,   668,   675,
     677,   679,   681,   689,   701,   710,   723,   725,   728,   731,
     735,   737,   739,   742,   745,   748,   751,   755,   759,   762,
     765,   767,   769,   771,   773,   775,   777,   779,   782,   785,
     788,   790,   794,   797,   800,   803,   809,   819,   829,   839,
     847,   849,   852,   854,   860,   870,   880,   890,   898,   900,
     903,   910,   912,   914,   917,   921,   924,   927,   930,   933,
     936,   939,   943,   946,   950,   959,   968,   982,   996,  1009,
    1022,  1024,  1025,  1027,  1030,  1032,  1037,  1044,  1046,  1048,
    1050,  1052,  1054,  1056,  1058,  1060,  1062,  1067,  1074,  1078,
    1083,  1089,  1091,  1094,  1099,  1106,  1107,  1114,  1123,  1126,
    1130,  1134,  1138,  1139,  1144,  1149,  1154,  1159,  1163,  1167,
    1169,  1173,  1179,  1184,  1189,  1193,  1196,  1197,  1199,  1201,
    1203,  1205,  1207,  1211,  1214,  1215,  1218,  1221,  1224,  1227,
    1230,  1233,  1236,  1239,  1242,  1245,  1248,  1251,  1254,  1257,
    1259,  1262,  1265,  1268,  1273,  1277,  1280,  1283,  1286,  1289,
    1292,  1294,  1298,  1301,  1304,  1307,  1310,  1312,  1315,  1324,
    1327,  1329,  1332,  1334,  1337,  1339,  1344,  1348,  1351,  1353,
    1361,  1370,  1378,  1387,  1389,  1391,  1393,  1396,  1398,  1400,
    1403,  1405,  1406,  1409,  1412,  1414,  1417,  1418,  1421,  1424,
    1426,  1428,  1431,  1434,  1437,  1439,  1441,  1443,  1445,  1447,
    1449,  1450,  1452,  1455,  1457,  1462,  1468,  1469,  1472,  1474,
    1476,  1482,  1485,  1488,  1491,  1493,  1495,  1497,  1499,  1502,
    1504,  1507,  1509,  1511,  1514,  1516,  1520,  1522,  1523,  1525,
    1527,  1528,  1530,  1536,  1543,  1547,  1554,  1558,  1560,  1564,
    1566,  1568,  1570,  1574,  1581,  1589,  1595,  1598,  1600,  1606,
    1611,  1613,  1617,  1618,  1620,  1623,  1625,  1630,  1632,  1635,
    1637,  1640,  1644,  1647,  1649,  1652,  1654,  1659,  1662,  1664,
    1666,  1670,  1672,  1675,  1679,  1682,  1684,  1685,  1687,  1689,
    1694,  1697,  1698,  1700,  1704,  1709,  1714,  1715,  1717,  1719,
    1721,  1723,  1726,  1729,  1732,  1735,  1737,  1739,  1741,  1743,
    1745,  1747,  1749,  1752,  1755,  1758,  1761,  1766,  1767,  1769,
    1771,  1773,  1775,  1777,  1779,  1781,  1783,  1785,  1787,  1789,
    1791,  1793,  1795,  1798,  1800,  1803,  1805,  1808,  1811,  1814,
    1817,  1819,  1821,  1824,  1826,  1827,  1829,  1831,  1834,  1835,
    1837,  1838,  1840,  1841,  1843,  1844,  1846,  1847,  1849,  1850,
    1853,  1855,  1858,  1859,  1861,  1864,  1866,  1873,  1879,  1881,
    1883,  1885,  1888,  1891,  1894,  1896,  1898,  1900,  1902,  1905,
    1907,  1909,  1911,  1914,  1916,  1918,  1920,  1923,  1926,  1929,
    1930,  1932,  1933,  1935,  1937,  1939,  1941,  1943,  1945,  1947,
    1949,  1952,  1955,  1958,  1960,  1962,  1965,  1969,  1971,  1974,
    1977,  1982,  1988,  1990,  2001,  2003,  2006,  2010,  2014,  2017,
    2020,  2023,  2026,  2029,  2032,  2035,  2038,  2041,  2045,  2048,
    2051,  2056,  2061,  2066,  2070,  2074,  2080,  2085,  2090,  2095,
    2099,  2103,  2107,  2111,  2115,  2119,  2122,  2125,  2130,  2134,
    2138,  2142,  2146,  2151,  2156,  2161,  2166,  2172,  2177,  2184,
    2192,  2197,  2202,  2208,  2211,  2215,  2219,  2223,  2227,  2231,
    2235,  2239,  2242,  2246,  2250,  2254,  2258,  2263,  2267,  2273,
    2280,  2284,  2288,  2293,  2297,  2301,  2305,  2309,  2313,  2319,
    2323,  2327,  2332,  2336,  2339,  2342,  2344,  2348,  2353,  2358,
    2363,  2368,  2373,  2380,  2385,  2390,  2396,  2401,  2406,  2411,
    2416,  2422,  2427,  2434,  2442,  2447,  2452,  2458,  2464,  2470,
    2476,  2482,  2488,  2496,  2502,  2508,  2515,  2520,  2525,  2530,
    2535,  2540,  2547,  2552,  2557,  2563,  2569,  2575,  2581,  2587,
    2594,  2600,  2608,  2617,  2623,  2629,  2636,  2640,  2644,  2648,
    2652,  2657,  2661,  2667,  2674,  2678,  2682,  2687,  2691,  2695,
    2699,  2703,  2707,  2713,  2717,  2721,  2726,  2731,  2736,  2740,
    2746,  2751,  2756,  2761,  2768,  2773,  2780,  2783,  2787,  2792,
    2795,  2800,  2806,  2813,  2820,  2827,  2829,  2831,  2833,  2836,
    2839,  2842,  2846,  2850,  2853,  2866,  2869,  2872,  2874,  2878,
    2883,  2886,  2887,  2891,  2893,  2896,  2899,  2902,  2905,  2908,
    2913,  2918,  2923,  2928,  2932,  2936,  2941,  2947,  2956,  2963,
    2973,  2980,  2988,  2999,  3011,  3024,  3034,  3040,  3047,  3051,
    3057,  3063,  3069,  3076,  3082,  3087,  3092,  3097,  3107,  3118,
    3130,  3140,  3147,  3154,  3161,  3168,  3175,  3182,  3189,  3196,
    3203,  3211,  3219,  3222,  3227,  3232,  3237,  3242,  3248,  3253,
    3258,  3264,  3270,  3274,  3279,  3284,  3289,  3297,  3307,  3314,
    3325,  3337,  3350,  3360,  3364,  3367,  3371,  3377,  3383,  3391,
    3396,  3400,  3404,  3411,  3419,  3428,  3436,  3444,  3449,  3454,
    3459,  3469,  3474,  3478,  3483,  3491,  3499,  3502,  3506,  3510,
    3514,  3519,  3522,  3525,  3530,  3535,  3546,  3550,  3555,  3557,
    3561,  3564,  3567,  3570,  3573,  3577,  3583,  3588,  3594,  3597,
    3600,  3603,  3606,  3610,  3613,  3616,  3619,  3623,  3626,  3630,
    3635,  3639,  3643,  3650,  3655,  3658,  3662,  3665,  3668,  3673,
    3677,  3681,  3684,  3688,  3690,  3693,  3695,  3698,  3701,  3704,
    3708,  3710,  3712,  3714,  3716,  3719,  3721,  3724,  3727,  3729,
    3732,  3735,  3737,  3740,  3742,  3744,  3746,  3748,  3750,  3752,
    3754,  3756,  3757,  3759,  3762,  3765,  3768,  3772,  3778,  3786,
    3794,  3801,  3807,  3813,  3820,  3827,  3834,  3840,  3847,  3854,
    3861,  3868,  3875,  3882,  3889,  3896,  3904,  3916,  3924,  3932,
    3940,  3950,  3960,  3971,  3984,  3997,  4001,  4004,  4005,  4007,
    4011,  4016,  4021,  4026,  4027,  4029,  4031,  4036,  4041,  4043,
    4045,  4047,  4049,  4051,  4053,  4055,  4057,  4060,  4062,  4064,
    4066,  4070,  4074,  4083,  4090,  4101,  4109,  4117,  4123,  4130,
    4137,  4141,  4144,  4147,  4151,  4156,  4162,  4168,  4174,  4178,
    4183,  4189,  4195,  4201,  4207,  4210,  4214,  4218,  4222,  4228,
    4232,  4236,  4240,  4244,  4248,  4253,  4259,  4265,  4271,  4277,
    4281,  4286,  4292,  4298,  4301,  4304,  4308,  4312,  4318,  4325,
    4332,  4336,  4340,  4344,  4351,  4358,  4364,  4370,  4373,  4377,
    4381,  4387,  4394,  4398,  4401,  4404,  4408,  4411,  4415,  4418,
    4422,  4426,  4432,  4439,  4442,  4445,  4448,  4451,  4453,  4458,
    4463,  4465,  4468,  4471,  4474,  4477,  4480,  4483,  4486,  4490,
    4493,  4497,  4500,  4504,  4506,  4508,  4510,  4512,  4514,  4516,
    4517,  4520,  4521,  4524,  4525,  4527,  4528,  4529,  4531,  4533,
    4535,  4537,  4539,  4547,  4556,  4559,  4566,  4569,  4576,  4579,
    4583,  4586,  4588,  4590,  4594,  4598,  4600,  4605,  4608,  4610,
    4614,  4618,  4623,  4627,  4631,  4635,  4637,  4639,  4641,  4643,
    4645,  4647,  4649,  4651,  4653,  4655,  4657,  4659,  4661,  4663,
    4665,  4668,  4669,  4670,  4673,  4680,  4688,  4691,  4693,  4697,
    4699,  4703,  4705,  4707,  4709,  4712,  4715,  4717,  4721,  4722,
    4723,  4726,  4729,  4731,  4735,  4741,  4742,  4744,  4746,  4749,
    4752,  4756,  4759,  4763,  4766,  4770,  4773,  4777,  4779,  4782,
    4784,  4787,  4789,  4792,  4794,  4797,  4799,  4802,  4804,  4807,
    4809,  4812,  4814,  4817,  4820,  4824,  4828,  4831,  4834,  4837,
    4840,  4844,  4848,  4853,  4858,  4862,  4865,  4868,  4871,  4873,
    4875,  4877,  4879,  4884,  4887,  4891,  4895,  4898,  4902,  4905,
    4908,  4911,  4915,  4919,  4923,  4926,  4930,  4932,  4936,  4940,
    4942,  4945,  4948,  4951,  4954,  4964,  4971,  4973,  4975,  4977,
    4979,  4982,  4985,  4989,  4993,  4995,  4998,  5002,  5006,  5008,
    5011,  5013,  5015,  5017,  5019,  5021,  5023,  5025,  5027,  5030,
    5033,  5038,  5041,  5044,  5047,  5050,  5053,  5058,  5061,  5064,
    5067,  5070,  5073,  5078,  5080,  5083,  5086,  5089,  5093,  5095,
    5097,  5099,  5102,  5105,  5108,  5111,  5114,  5117,  5120,  5123,
    5126,  5130,  5134,  5138,  5142,  5146,  5150,  5152,  5155,  5158,
    5161,  5165,  5168,  5172,  5176,  5180,  5184,  5188,  5192,  5195,
    5198,  5201,  5204,  5207,  5210,  5213,  5216,  5219,  5222,  5225,
    5228,  5231,  5234,  5238,  5242,  5246,  5249,  5252,  5255,  5259,
    5263,  5267,  5270,  5273,  5276,  5279,  5282,  5285,  5289,  5293,
    5297,  5300,  5303,  5306,  5309,  5312,  5315,  5319,  5323,  5327,
    5330,  5333,  5336,  5339,  5342,  5345,  5348,  5351,  5354,  5358,
    5362,  5366,  5371,  5378,  5381,  5383,  5385,  5387,  5389,  5391,
    5392,  5398,  5400,  5407,  5411,  5414,  5419,  5421,  5424,  5427,
    5430,  5434,  5438,  5441,  5444,  5447,  5450,  5453,  5456,  5460,
    5463,  5466,  5470,  5472,  5476,  5481,  5484,  5486,  5489,  5495,
    5502,  5509,  5512,  5514,  5517,  5520,  5526,  5533
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
     406,     0,    -1,   105,   408,    -1,    47,   443,    -1,    44,
      72,     5,    -1,    44,    72,   409,    -1,    50,   448,    -1,
      64,    -1,    70,    -1,    71,   450,    -1,    75,   329,     5,
      -1,    76,   455,    -1,    77,   457,    -1,    85,   459,    -1,
      92,   470,    -1,    94,   472,    -1,    95,   473,    -1,   104,
     409,    -1,   130,   475,    -1,   140,   476,    -1,   153,   477,
      -1,   159,   528,    -1,   163,   531,    -1,   167,    -1,   168,
     409,    -1,   168,    72,     5,    -1,   173,   619,    -1,   174,
     618,    -1,   177,   537,    -1,   183,    15,     4,    -1,   200,
     540,    -1,   205,   561,    -1,   206,   562,    -1,   207,   563,
      -1,   210,   580,   564,    -1,   211,   601,    -1,   189,   600,
      -1,   223,   617,    -1,   227,    72,     5,    -1,   249,   602,
      -1,   251,   603,    -1,   252,   606,    -1,   273,    96,    -1,
     266,   608,    -1,   264,   607,    -1,   281,    -1,   277,   580,
     610,    -1,   283,   615,    -1,   284,   616,    -1,   286,   620,
      -1,   291,   622,    -1,   307,    -1,   313,   644,    -1,   332,
       4,    -1,   334,   436,    -1,   347,    -1,   349,   646,    -1,
     356,    -1,   359,   648,    -1,   360,   649,    -1,   390,   653,
      -1,   399,   654,    -1,     3,    -1,     4,    -1,   409,    -1,
     220,   409,    -1,   253,   409,    -1,   255,   409,    -1,   360,
     409,    -1,    47,   409,    -1,    50,   409,    -1,    84,   409,
      -1,    92,   409,    -1,   160,   409,    -1,   284,   409,    -1,
       4,    -1,   394,    -1,   401,    -1,   242,    -1,   343,    -1,
     232,    -1,   402,    -1,   241,    -1,   132,    -1,    -1,   285,
      41,    -1,   149,    41,    -1,   285,    -1,   149,    -1,    -1,
     412,    -1,   407,    -1,     6,    -1,     7,    -1,     8,    -1,
       9,    -1,    10,    -1,   413,   413,    -1,   414,   415,    -1,
     415,   415,    -1,   407,   407,    -1,   178,    -1,   257,    -1,
     110,    -1,    19,    -1,   418,    -1,   360,    -1,   361,    -1,
     362,    -1,   363,    -1,   364,    -1,   365,    -1,   366,    -1,
     367,    -1,   368,    -1,   369,    -1,   370,    -1,   371,    -1,
     372,    -1,   373,    -1,   374,    -1,   375,    -1,   376,    -1,
     377,    -1,   378,    -1,   379,    -1,   380,    -1,   381,    -1,
     382,    -1,   383,    -1,   384,    -1,   385,    -1,   386,    -1,
     387,    -1,    61,    -1,   252,    -1,    -1,   395,    -1,   236,
      -1,   227,    -1,   235,    -1,   276,    -1,   202,    -1,    -1,
     317,    -1,   224,    -1,   297,    -1,   250,    -1,    99,    -1,
     194,    -1,    74,    -1,    73,    -1,   162,    -1,   314,    -1,
     112,    -1,   128,    -1,   172,    -1,   292,    -1,    72,    -1,
     204,    -1,   198,    -1,   203,    -1,   265,    -1,   318,    -1,
     319,    -1,    30,    -1,   309,    -1,   169,    -1,   154,    -1,
      32,    -1,   294,    -1,   288,    -1,   103,    -1,   184,    -1,
      -1,   142,    -1,    37,    -1,   143,    -1,   185,    -1,   175,
      -1,   151,    -1,   117,    -1,    -1,   106,    -1,   301,    -1,
      -1,   106,    -1,    24,    -1,    25,    -1,    -1,   306,    -1,
     186,    -1,    -1,    16,    -1,   180,    -1,    -1,   178,    -1,
     211,    -1,     4,    -1,   233,    -1,    27,    -1,   244,    -1,
      67,    -1,    68,    -1,   246,    -1,    53,    -1,   245,    -1,
     339,    -1,   247,    -1,    40,    -1,    -1,    68,    -1,    53,
      -1,   111,    -1,    93,    -1,   403,    -1,    27,    -1,    56,
      -1,   156,    -1,    -1,     4,    -1,    90,    -1,   170,    -1,
     259,    -1,   260,    -1,   274,    -1,   321,    -1,    -1,    34,
      -1,   325,    -1,   212,    -1,    -1,   228,    -1,    45,    -1,
      46,    -1,   195,    -1,   196,    -1,   354,   442,    -1,    51,
     439,    -1,    82,   440,    -1,   168,   441,    -1,   214,   613,
      -1,    39,   614,    -1,   303,   437,    -1,   293,   407,    -1,
     326,     4,    -1,   335,   407,    -1,   409,    -1,    18,   407,
      -1,   323,   407,    -1,   234,   438,    -1,   409,    -1,   323,
     407,    -1,   409,    -1,    72,     5,    -1,   409,    -1,    72,
       5,    -1,   409,    -1,    72,     5,    -1,   407,   407,    -1,
     261,   407,   407,   407,   407,   407,    -1,    11,   444,    -1,
      79,     5,     5,     5,    -1,   109,     4,    -1,   131,   445,
      -1,   150,   446,    -1,    58,   310,     4,    -1,   340,   447,
      -1,   135,     5,    -1,    64,    -1,   407,   407,    -1,   407,
      -1,   407,   407,    -1,   407,    11,   407,   407,    -1,   407,
     407,    11,   407,   407,    -1,   340,   407,    -1,   340,   407,
     407,    -1,   340,   407,    11,   407,   407,    -1,   340,   407,
     407,    11,   407,   407,    -1,    34,    -1,   325,    -1,   138,
      -1,   407,   407,    11,    64,     5,     5,     5,    -1,   407,
     407,     4,   407,   407,    11,    64,     5,     5,     5,     5,
      -1,   407,   407,    11,   407,   407,     5,     5,     5,    -1,
     407,   407,     4,   407,   407,    11,   407,   407,     5,     5,
       5,     5,    -1,   407,    -1,   407,   407,    -1,   340,   449,
      -1,   227,   395,   409,    -1,   138,    -1,   407,    -1,   407,
     407,    -1,   296,   451,    -1,   221,   452,    -1,   215,   453,
      -1,   351,   407,   407,    -1,   351,   227,   227,    -1,   397,
     454,    -1,   268,   409,    -1,   155,    -1,   201,    -1,   407,
      -1,   215,    -1,   397,    -1,   396,    -1,   351,    -1,     4,
     423,    -1,   221,   423,    -1,   288,     4,    -1,   280,    -1,
     407,     4,     4,    -1,    86,   407,    -1,   288,     4,    -1,
     197,     4,    -1,     4,   407,   407,     4,     4,    -1,   284,
     407,   407,   407,   407,   407,   407,     4,     4,    -1,   173,
     407,   407,   407,   407,   407,   407,     4,     4,    -1,   174,
     407,   407,   407,   407,   407,   407,     4,     4,    -1,   223,
       4,     4,     5,     5,     5,     4,    -1,    43,    -1,   222,
     456,    -1,   122,    -1,     4,   407,   407,     4,     4,    -1,
     284,   407,   407,   407,   407,   407,   407,     4,     4,    -1,
     173,   407,   407,   407,   407,   407,   407,     4,     4,    -1,
     174,   407,   407,   407,   407,   407,   407,     4,     4,    -1,
     223,     4,     4,     5,     5,     5,     4,    -1,   422,    -1,
     203,   407,    -1,   154,   407,   407,   458,   458,   458,    -1,
     407,    -1,    32,    -1,    91,   461,    -1,   101,     4,     4,
      -1,   108,   462,    -1,   200,   463,    -1,   254,   467,    -1,
     291,   468,    -1,   324,   469,    -1,    33,   460,    -1,   226,
       4,     5,    -1,   281,     4,    -1,   281,     4,     4,    -1,
     324,     4,     4,     5,     4,     4,     4,     4,    -1,   324,
       4,    16,     5,     4,     4,     4,     4,    -1,     5,     4,
       4,   466,     4,     4,   422,   407,   464,   465,   407,   407,
       5,    -1,     5,     4,     4,   466,     4,     4,   422,   407,
     407,   465,   407,   407,     5,    -1,     5,     4,     4,   466,
       4,     4,   422,   407,   464,   407,   407,     5,    -1,     5,
       4,     4,   466,     4,     4,   422,   407,   407,   407,   407,
       5,    -1,   263,    -1,    -1,    33,    -1,    33,     4,    -1,
       5,    -1,     5,     5,     4,   409,    -1,     5,     4,   409,
       5,   417,   424,    -1,   215,    -1,   397,    -1,   396,    -1,
     351,    -1,   155,    -1,   201,    -1,   313,    -1,    50,    -1,
       5,    -1,     5,     5,     4,   409,    -1,     5,     5,     4,
     409,     4,     4,    -1,     5,   417,   424,    -1,    33,     5,
     417,   424,    -1,    33,     4,     5,   417,   424,    -1,    70,
      -1,     4,    70,    -1,     4,     5,     4,     4,    -1,     4,
       5,     4,     4,     4,     4,    -1,    -1,   407,   407,   407,
     407,   417,   424,    -1,    64,   416,   417,   424,   407,   407,
     417,   426,    -1,   334,   471,    -1,    43,   407,   407,    -1,
     222,   407,   407,    -1,   122,   407,   407,    -1,    -1,   407,
     407,   417,   424,    -1,    43,   407,   407,     4,    -1,   222,
     407,   407,     4,    -1,   122,   407,   407,     4,    -1,   419,
     407,   407,    -1,   417,   424,   416,    -1,   409,    -1,   359,
     407,   407,    -1,    43,   222,   419,   407,   407,    -1,   222,
     419,   407,   407,    -1,    43,   222,   417,   416,    -1,   222,
     417,   416,    -1,    35,     4,    -1,    -1,    34,    -1,   325,
      -1,   212,    -1,   407,    -1,    70,    -1,   163,   129,     5,
      -1,   181,     5,    -1,    -1,    44,    72,    -1,    47,   480,
      -1,    50,   482,    -1,    71,   483,    -1,    76,   487,    -1,
      75,   486,    -1,    77,   489,    -1,    85,   491,    -1,    87,
     494,    -1,    92,   495,    -1,    94,   496,    -1,    96,   498,
      -1,    95,   497,    -1,   102,   499,    -1,   104,    -1,   139,
     503,    -1,   159,   509,    -1,   168,    72,    -1,   170,     5,
       5,     4,    -1,   171,    97,   478,    -1,   173,   517,    -1,
     174,   516,    -1,   177,   501,    -1,   181,   500,    -1,   183,
      15,    -1,   215,    -1,   210,   580,   574,    -1,   211,   511,
      -1,   189,   510,    -1,   223,   515,    -1,   227,    72,    -1,
     249,    -1,   251,   513,    -1,   258,   328,   419,   407,   407,
       4,     4,     5,    -1,   284,   514,    -1,   286,    -1,   313,
     518,    -1,   332,    -1,   334,   519,    -1,   344,    -1,   352,
     419,   407,   407,    -1,   358,    97,   479,    -1,   360,   526,
      -1,   399,    -1,     5,     5,   407,   407,   419,     4,   474,
      -1,     5,     5,   407,   407,   417,   424,     4,   474,    -1,
       5,     5,   407,   407,   419,     4,   474,    -1,     5,     5,
     407,   407,   417,   424,     4,   474,    -1,   109,    -1,   131,
      -1,   150,    -1,    58,   310,    -1,    96,    -1,   135,    -1,
      79,   481,    -1,   199,    -1,    -1,   215,     5,    -1,   113,
       5,    -1,   131,    -1,   227,   395,    -1,    -1,   464,   465,
      -1,   407,   465,    -1,   296,    -1,   221,    -1,   215,   484,
      -1,   351,   193,    -1,   397,   485,    -1,   268,    -1,   221,
      -1,   288,    -1,    86,    -1,   288,    -1,   197,    -1,    -1,
     329,    -1,   193,   488,    -1,     4,    -1,     4,   419,   407,
     407,    -1,     4,   407,   407,   422,   407,    -1,    -1,   193,
     490,    -1,   203,    -1,   154,    -1,     4,   407,   407,   422,
     407,    -1,   417,   424,    -1,    33,    89,    -1,    71,   492,
      -1,    72,    -1,   100,    -1,   101,    -1,   193,    -1,   239,
     193,    -1,   214,    -1,    77,   493,    -1,   313,    -1,   324,
      -1,   324,     4,    -1,    33,    -1,    33,   324,     4,    -1,
     389,    -1,    -1,   221,    -1,   296,    -1,    -1,   203,    -1,
     407,   407,   417,   424,   425,    -1,   419,   407,   407,   417,
     424,   425,    -1,   417,   424,   425,    -1,    64,   417,   424,
     425,   417,   426,    -1,   334,   417,   424,    -1,   419,    -1,
     417,   424,   425,    -1,   322,    -1,    35,    -1,   419,    -1,
     417,   424,   425,    -1,   417,   424,   416,   407,   407,     5,
      -1,     4,   417,   424,   416,   407,   407,     5,    -1,   419,
     407,   407,     4,     4,    -1,     5,   410,    -1,    71,    -1,
     419,   407,   407,     5,   410,    -1,     4,     4,     4,     4,
      -1,    96,    -1,   133,   226,   502,    -1,    -1,     4,    -1,
     407,   407,    -1,   229,    -1,    64,   417,   424,   425,    -1,
      89,    -1,   109,   506,    -1,    48,    -1,   129,   504,    -1,
     133,   226,   507,    -1,   165,   505,    -1,   166,    -1,   240,
     226,    -1,   310,    -1,   310,   417,   424,   426,    -1,   311,
     508,    -1,   389,    -1,     4,    -1,   419,   407,   407,    -1,
       4,    -1,   187,     5,    -1,     4,   187,     5,    -1,   360,
       4,    -1,   279,    -1,    -1,     4,    -1,   410,    -1,   410,
     419,   407,   407,    -1,   410,     4,    -1,    -1,     4,    -1,
     147,   178,   417,    -1,   147,   178,     4,   417,    -1,   340,
     178,   407,   417,    -1,    -1,   248,    -1,   353,    -1,    89,
      -1,   190,    -1,    72,   512,    -1,    49,   512,    -1,   338,
     512,    -1,   354,   512,    -1,    72,    -1,   209,    -1,   276,
      -1,   327,    -1,   338,    -1,    89,    -1,    49,    -1,    72,
       4,    -1,   209,     4,    -1,   276,     4,    -1,   354,     4,
      -1,   133,   226,   410,     4,    -1,    -1,     4,    -1,   268,
      -1,    66,    -1,   327,    -1,   354,    -1,   327,    -1,    66,
      -1,   327,    -1,   354,    -1,    66,    -1,   327,    -1,   354,
      -1,   150,    -1,   275,    -1,   275,   216,    -1,   308,    -1,
     308,   216,    -1,    21,    -1,   354,   525,    -1,    51,   522,
      -1,    82,   523,    -1,   168,   524,    -1,   214,    -1,    39,
      -1,   303,   520,    -1,   293,    -1,    -1,    18,    -1,   323,
      -1,   234,   521,    -1,    -1,   323,    -1,    -1,    72,    -1,
      -1,    72,    -1,    -1,    72,    -1,    -1,   261,    -1,    -1,
      15,   527,    -1,   220,    -1,   226,   418,    -1,    -1,   262,
      -1,    91,   529,    -1,   108,    -1,   417,   424,   425,   530,
       5,     5,    -1,   417,   424,   425,   530,     5,    -1,    20,
      -1,   271,    -1,    19,    -1,    44,    72,    -1,    47,   532,
      -1,    85,   533,    -1,    92,    -1,   103,    -1,   104,    -1,
     110,    -1,   139,   534,    -1,   159,    -1,   177,    -1,   184,
      -1,   210,   535,    -1,   257,    -1,   178,    -1,   313,    -1,
     327,   417,    -1,   360,   536,    -1,    80,     5,    -1,    -1,
      33,    -1,    -1,    47,    -1,    95,    -1,   220,    -1,   168,
      -1,   299,    -1,   254,    -1,   345,    -1,   417,    -1,    63,
     417,    -1,   126,   417,    -1,   198,   417,    -1,    17,    -1,
     220,    -1,   334,   417,    -1,   230,     4,     4,    -1,   127,
      -1,   213,     5,    -1,    96,   539,    -1,   300,   133,   226,
     538,    -1,   300,     4,     4,     4,     4,    -1,   349,    -1,
     360,   407,   407,   407,   407,   407,   407,   407,   407,     4,
      -1,     5,    -1,     5,     4,    -1,     4,     4,    61,    -1,
       4,     4,   417,    -1,   221,   409,    -1,    26,   541,    -1,
      29,   556,    -1,   123,   543,    -1,   139,   544,    -1,   180,
     560,    -1,   238,   555,    -1,   256,   558,    -1,     5,     5,
      -1,     5,     5,     4,    -1,   333,   559,    -1,   391,   557,
      -1,     5,    13,     5,   429,    -1,     5,    14,     5,   429,
      -1,     5,    66,     5,   429,    -1,     5,   218,   429,    -1,
       5,   219,   429,    -1,     5,   304,   427,     4,   429,    -1,
       5,   315,     4,   429,    -1,     5,   316,     4,   429,    -1,
       5,   353,     5,   429,    -1,   284,    95,   542,    -1,   174,
      95,   542,    -1,   173,    95,   542,    -1,     5,    13,     5,
      -1,     5,    14,     5,    -1,     5,    66,     5,    -1,     5,
     218,    -1,     5,   219,    -1,     5,   304,   427,     4,    -1,
       5,   315,     4,    -1,     5,   316,     4,    -1,     5,   353,
       5,    -1,     5,     5,   312,    -1,     5,    13,     5,   429,
      -1,     5,    14,     5,   429,    -1,     5,    66,     5,   429,
      -1,     5,   218,   428,   429,    -1,     5,     5,   312,   428,
     429,    -1,     5,   219,   428,   429,    -1,     5,   304,   427,
       4,   428,   429,    -1,     5,   320,   427,     4,     4,   428,
     429,    -1,     5,   315,     4,   429,    -1,     5,   316,     4,
     429,    -1,     5,   353,     5,   428,   429,    -1,   311,   545,
      -1,   129,    95,   546,    -1,   284,   178,   554,    -1,   284,
      95,   553,    -1,   174,   178,   554,    -1,   174,    95,   553,
      -1,   173,   178,   554,    -1,   173,    95,   553,    -1,   220,
     547,    -1,     5,    13,     5,    -1,     5,    14,     5,    -1,
       5,    66,     5,    -1,     5,   218,   428,    -1,     5,     5,
     312,   428,    -1,     5,   219,   428,    -1,     5,   304,   427,
       4,   428,    -1,     5,   320,   427,     4,     4,   428,    -1,
       5,   315,     4,    -1,     5,   316,     4,    -1,     5,   353,
       5,   428,    -1,     5,    13,     5,    -1,     5,    14,     5,
      -1,     5,    66,     5,    -1,     5,   218,   428,    -1,     5,
     219,   428,    -1,     5,   304,   427,     4,   428,    -1,     5,
     315,     4,    -1,     5,   316,     4,    -1,     5,   353,     5,
     428,    -1,   178,   183,   548,    -1,   183,   549,    -1,   178,
     550,    -1,   552,    -1,   178,   388,   551,    -1,     5,    13,
       5,   429,    -1,     5,    14,     5,   429,    -1,     5,    66,
       5,   429,    -1,     5,   218,   428,   429,    -1,     5,   219,
     428,   429,    -1,     5,   304,   427,     4,   428,   429,    -1,
       5,   315,     4,   429,    -1,     5,   316,     4,   429,    -1,
       5,   353,     5,   428,   429,    -1,     5,    13,     5,   429,
      -1,     5,    14,     5,   429,    -1,     5,    66,     5,   429,
      -1,     5,   218,   428,   429,    -1,     5,     5,   312,   428,
     429,    -1,     5,   219,   428,   429,    -1,     5,   304,   427,
       4,   428,   429,    -1,     5,   320,   427,     4,     4,   428,
     429,    -1,     5,   315,     4,   429,    -1,     5,   316,     4,
     429,    -1,     5,   353,     5,   428,   429,    -1,   418,     5,
      13,     5,   429,    -1,   418,     5,    14,     5,   429,    -1,
     418,     5,    66,     5,   429,    -1,   418,     5,   218,   428,
     429,    -1,   418,     5,   219,   428,   429,    -1,   418,     5,
     304,   427,     4,   428,   429,    -1,   418,     5,   315,     4,
     429,    -1,   418,     5,   316,     4,   429,    -1,   418,     5,
     353,     5,   428,   429,    -1,     5,    13,     5,   429,    -1,
       5,    14,     5,   429,    -1,     5,    66,     5,   429,    -1,
       5,   218,   428,   429,    -1,     5,   219,   428,   429,    -1,
       5,   304,   427,     4,   428,   429,    -1,     5,   315,     4,
     429,    -1,     5,   316,     4,   429,    -1,     5,   353,     5,
     428,   429,    -1,   418,     5,    13,     5,   429,    -1,   418,
       5,    14,     5,   429,    -1,   418,     5,    66,     5,   429,
      -1,   418,     5,   218,   428,   429,    -1,   418,     5,     5,
     312,   428,   429,    -1,   418,     5,   219,   428,   429,    -1,
     418,     5,   304,   427,     4,   428,   429,    -1,   418,     5,
     320,   427,     4,     4,   428,   429,    -1,   418,     5,   315,
       4,   429,    -1,   418,     5,   316,     4,   429,    -1,   418,
       5,   353,     5,   428,   429,    -1,     5,    13,     5,    -1,
       5,    14,     5,    -1,     5,    66,     5,    -1,     5,   218,
     428,    -1,     5,     5,   312,   428,    -1,     5,   219,   428,
      -1,     5,   304,   427,     4,   428,    -1,     5,   320,   427,
       4,     4,   428,    -1,     5,   315,     4,    -1,     5,   316,
       4,    -1,     5,   353,     5,   428,    -1,     5,    13,     5,
      -1,     5,    14,     5,    -1,     5,    66,     5,    -1,     5,
     218,   428,    -1,     5,   219,   428,    -1,     5,   304,   427,
       4,   428,    -1,     5,   315,     4,    -1,     5,   316,     4,
      -1,     5,   353,     5,   428,    -1,     5,    13,     5,   429,
      -1,     5,    66,     5,   429,    -1,     5,   218,   429,    -1,
       5,   304,   427,     4,   429,    -1,     5,   315,     4,   429,
      -1,     5,   353,     5,   429,    -1,     5,     5,     5,   429,
      -1,   220,   418,     5,     5,     5,   429,    -1,     5,     5,
       5,   429,    -1,   220,   418,     5,     5,     5,   429,    -1,
       5,     5,    -1,   311,     5,     5,    -1,   220,   418,     5,
       5,    -1,     5,   429,    -1,     5,    13,     5,   429,    -1,
     311,     5,    13,     5,   429,    -1,   220,   418,     5,    13,
       5,   429,    -1,   102,     4,     4,     4,     4,     4,    -1,
     215,     4,     4,     4,     4,     4,    -1,   122,    -1,   267,
      -1,   409,    -1,   157,   409,    -1,    96,   409,    -1,    72,
       5,    -1,     5,     4,     4,    -1,   349,   407,   407,    -1,
     399,   407,    -1,     5,     5,   418,   424,     5,     5,   418,
     424,   407,   418,   426,     5,    -1,    65,   567,    -1,    72,
       5,    -1,    88,    -1,    81,   573,     5,    -1,    81,   573,
     353,     5,    -1,    83,   108,    -1,    -1,    91,   565,   568,
      -1,    97,    -1,   108,   571,    -1,   116,   572,    -1,   125,
       4,    -1,   144,     5,    -1,   168,    16,    -1,   168,   243,
     407,   407,    -1,   168,   341,   407,   407,    -1,     4,    20,
     433,   409,    -1,    20,   321,    60,     5,    -1,    20,   321,
      60,    -1,     4,    21,   412,    -1,     4,    21,   412,   419,
      -1,     4,    21,   412,   417,   424,    -1,     4,    22,   275,
     407,   407,     4,   417,   426,    -1,     4,    22,   275,     5,
     417,   426,    -1,     4,    54,   275,   407,   407,   407,     4,
     417,   426,    -1,     4,    54,   275,     5,   417,   426,    -1,
       4,    53,   275,   407,   407,   417,   426,    -1,     4,    57,
     116,   412,   412,     4,   407,   407,   407,     4,    -1,     4,
      57,   116,   412,   412,     4,   407,   407,   407,     4,   419,
      -1,     4,    57,   116,   412,   412,     4,   407,   407,   407,
       4,   417,   424,    -1,     4,    57,   116,     5,     5,   417,
     424,   417,   426,    -1,     4,    60,   566,     5,     5,    -1,
       4,    68,   275,   407,   417,   426,    -1,     4,    72,     5,
      -1,     4,    82,    27,   409,   409,    -1,     4,    82,   122,
     430,   430,    -1,     4,    82,   188,     5,     5,    -1,     4,
      82,   275,   407,   417,   426,    -1,     4,    82,   327,   417,
     424,    -1,     4,    83,   155,   409,    -1,     4,    83,    28,
     409,    -1,     4,    83,   344,     5,    -1,     4,    90,   116,
     412,   412,     4,   407,   407,     4,    -1,     4,    90,   116,
     412,   412,     4,   407,   407,     4,   419,    -1,     4,    90,
     116,   412,   412,     4,   407,   407,     4,   417,   424,    -1,
       4,    90,   116,     5,     5,   417,   424,   417,   426,    -1,
       4,    91,    22,   275,   407,   407,    -1,     4,    91,    54,
     275,   407,   407,    -1,     4,    91,    57,    21,   407,   407,
      -1,     4,    91,    57,   275,   407,   407,    -1,     4,    91,
     121,   275,   407,   407,    -1,     4,    91,   124,    21,   407,
     407,    -1,     4,    91,   124,   275,   407,   407,    -1,     4,
      91,    90,    21,   407,   407,    -1,     4,    91,    90,   275,
     407,   407,    -1,     4,    91,   263,   357,     4,   407,   407,
      -1,     4,    91,   298,   357,     4,   407,   407,    -1,     4,
     108,    -1,     4,   108,    22,     4,    -1,     4,   108,    54,
       4,    -1,     4,   108,    57,     4,    -1,     4,   108,   121,
       4,    -1,     4,   108,    60,   566,     5,    -1,     4,   108,
     124,     4,    -1,     4,   108,    90,     4,    -1,     4,   108,
     263,   357,     4,    -1,     4,   108,   298,   357,     4,    -1,
       4,   108,   329,    -1,     4,   108,   329,     5,    -1,     4,
     108,   329,     4,    -1,     4,   116,    43,     4,    -1,     4,
     120,   275,   407,   407,   417,   426,    -1,     4,   121,   275,
     407,   407,   407,     4,   417,   426,    -1,     4,   121,   275,
       5,   417,   426,    -1,     4,   124,   116,   412,   412,     4,
     407,   407,   407,     4,    -1,     4,   124,   116,   412,   412,
       4,   407,   407,   407,     4,   419,    -1,     4,   124,   116,
     412,   412,     4,   407,   407,   407,     4,   417,   424,    -1,
       4,   124,   116,     5,     5,   417,   424,   417,   426,    -1,
       4,   144,     5,    -1,     4,   168,    -1,     4,   168,   243,
      -1,     4,   197,    27,   409,   409,    -1,     4,   197,   122,
     430,   430,    -1,     4,   197,   261,   417,   424,   416,   416,
      -1,     4,   225,   407,   407,    -1,     4,   225,   148,    -1,
       4,   225,    38,    -1,     4,   225,   340,   417,   424,   416,
      -1,     4,   263,   261,   417,   424,   425,     5,    -1,     4,
     263,   261,   417,   424,   425,   353,     5,    -1,     4,   263,
     281,   407,   407,   417,   426,    -1,     4,   298,   281,   407,
     407,   417,   426,    -1,     4,   261,   302,   431,    -1,     4,
     261,   310,     4,    -1,     4,   261,   156,     5,    -1,     4,
     269,   417,   424,   416,   416,   407,   417,   426,    -1,     4,
     270,   586,   409,    -1,     4,   286,    43,    -1,     4,   287,
     145,     5,    -1,     4,   287,   261,   417,   424,   416,   416,
      -1,     4,   287,   327,   417,   424,   417,   426,    -1,     4,
     299,    -1,     4,   299,   243,    -1,     4,   329,     5,    -1,
       4,   331,     5,    -1,     4,   331,   286,   409,    -1,     4,
     346,    -1,     4,   348,    -1,     4,   355,    27,   409,    -1,
       4,   355,   122,   430,    -1,     4,   355,   261,   417,   424,
     416,   417,   426,   407,   412,    -1,     4,   389,     4,    -1,
       4,   101,     4,     4,    -1,   186,    -1,   186,   407,   407,
      -1,   199,   581,    -1,   200,   582,    -1,   225,   583,    -1,
     268,   409,    -1,   270,   586,   409,    -1,   270,   586,   409,
     407,   407,    -1,   286,    43,   407,   407,    -1,   286,   222,
     407,   407,     4,    -1,   286,   122,    -1,   291,   590,    -1,
     299,   591,    -1,   307,   592,    -1,     5,    72,     5,    -1,
       5,    88,    -1,     5,   108,    -1,     5,    97,    -1,     5,
     144,     5,    -1,     5,   168,    -1,     5,   168,   243,    -1,
       5,   225,   407,   407,    -1,     5,   225,   148,    -1,     5,
     225,    38,    -1,     5,   225,   340,   417,   424,   416,    -1,
       5,   270,   586,   409,    -1,     5,   299,    -1,     5,   299,
     243,    -1,     5,   346,    -1,     5,   348,    -1,   329,   116,
       5,     5,    -1,   329,   108,     5,    -1,   329,   108,    16,
      -1,   329,     5,    -1,   329,   349,     5,    -1,   254,    -1,
     254,   417,    -1,   345,    -1,   346,    16,    -1,   348,    16,
      -1,   389,     4,    -1,   101,     4,     4,    -1,   299,    -1,
     348,    -1,   168,    -1,   346,    -1,    43,   225,    -1,   225,
      -1,   122,   225,    -1,    43,   116,    -1,   116,    -1,   122,
     116,    -1,    43,   286,    -1,   286,    -1,   122,   286,    -1,
     108,    -1,   331,    -1,    72,    -1,   389,    -1,   270,    -1,
     144,    -1,   186,    -1,   349,    -1,    -1,     4,    -1,    32,
     409,    -1,   275,   407,    -1,   182,     4,    -1,   248,     4,
     407,    -1,    68,   407,   407,   407,   587,    -1,   120,   407,
     407,   407,   407,   411,   587,    -1,    53,   407,   407,   407,
     407,   411,   587,    -1,   263,   407,   407,   407,   407,   587,
      -1,   263,    61,   353,     5,   587,    -1,   298,    61,   353,
       5,   587,    -1,   298,   407,   407,   407,   407,   587,    -1,
     197,   407,   407,   407,   407,   587,    -1,   355,   407,   407,
     407,   407,   587,    -1,   331,   407,   407,   411,   587,    -1,
      68,   261,   407,   407,   432,   587,    -1,    53,   261,   407,
     407,   432,   587,    -1,   111,   261,   407,   407,   432,   587,
      -1,    93,   261,   407,   407,   432,   587,    -1,   403,   261,
     407,   407,   432,   587,    -1,    27,   261,   407,   407,   432,
     587,    -1,    56,   261,   407,   407,   432,   587,    -1,   156,
     261,   407,   407,     5,   587,    -1,   156,   261,   407,   407,
       4,     5,   587,    -1,   287,   407,   407,   407,   407,   417,
     424,   417,   426,     5,   587,    -1,    82,   407,   407,   407,
     417,   424,   587,    -1,   269,   407,   407,   407,   407,   407,
     587,    -1,    22,   407,   407,   407,   407,     4,   587,    -1,
     121,   407,   407,   407,   407,   407,     4,   411,   587,    -1,
      54,   407,   407,   407,   407,   407,     4,   411,   587,    -1,
      90,   407,   407,   412,   412,     4,   407,   407,     4,   587,
      -1,   124,   407,   407,   412,   412,     4,   407,   407,   407,
       4,   411,   587,    -1,    57,   407,   407,   412,   412,     4,
     407,   407,   407,     4,   411,   587,    -1,    83,   569,   587,
      -1,   330,   570,    -1,    -1,     4,    -1,     5,   407,   407,
      -1,   353,     5,   407,   407,    -1,   407,   407,   353,     5,
      -1,     5,   417,   424,   416,    -1,    -1,   299,    -1,    16,
      -1,    43,   407,   407,     4,    -1,   222,   407,   407,     4,
      -1,   122,    -1,   115,    -1,   392,    -1,    69,    -1,   290,
      -1,   289,    -1,   272,    -1,   393,    -1,    65,   575,    -1,
      72,    -1,   144,    -1,   125,    -1,   161,   407,   407,    -1,
     176,   407,   407,    -1,     4,    20,    90,     5,     5,     5,
     417,     4,    -1,     4,    20,   170,     5,     5,     4,    -1,
       4,    20,   259,     5,     5,     5,     5,   417,   424,   434,
      -1,     4,    20,   260,     5,     5,   417,   434,    -1,     4,
      20,   274,     5,     5,     5,   417,    -1,     4,    20,   321,
     417,   424,    -1,     4,    20,   321,   102,   417,   424,    -1,
      20,   321,    16,   102,   417,   424,    -1,    20,   321,   400,
      -1,   176,    16,    -1,     4,    21,    -1,     4,    21,   419,
      -1,     4,    21,   417,   424,    -1,     4,    22,   275,   417,
     426,    -1,     4,    54,   275,   417,   426,    -1,     4,    53,
     275,   417,   426,    -1,     4,    57,    21,    -1,     4,    57,
      21,   419,    -1,     4,    57,    21,   417,   424,    -1,     4,
      57,   275,   417,   426,    -1,     4,    64,   417,   424,   425,
      -1,     4,    68,   275,   417,   426,    -1,     4,    72,    -1,
       4,    82,    27,    -1,     4,    82,   122,    -1,     4,    82,
     188,    -1,     4,    82,   275,   417,   426,    -1,     4,    82,
     327,    -1,     4,    83,   155,    -1,     4,    83,    28,    -1,
       4,    83,   344,    -1,     4,    90,    21,    -1,     4,    90,
      21,   419,    -1,     4,    90,    21,   417,   424,    -1,     4,
      90,   275,   417,   426,    -1,     4,   120,   275,   417,   426,
      -1,     4,   121,   275,   417,   426,    -1,     4,   124,    21,
      -1,     4,   124,    21,   419,    -1,     4,   124,    21,   417,
     424,    -1,     4,   124,   275,   417,   426,    -1,     4,   144,
      -1,     4,   168,    -1,     4,   197,    27,    -1,     4,   197,
     122,    -1,     4,   197,   192,   417,   426,    -1,     4,   197,
     261,   417,   424,   425,    -1,     4,   208,   192,   407,   417,
     426,    -1,     4,   261,   302,    -1,     4,   261,   310,    -1,
       4,   261,   156,    -1,     4,   263,   261,   417,   424,   425,
      -1,     4,   269,   261,   417,   424,   425,    -1,     4,   269,
     192,   417,   426,    -1,     4,   269,   336,   417,   426,    -1,
       4,   270,    -1,     4,   270,   586,    -1,     4,   287,   145,
      -1,     4,   287,   192,   417,   426,    -1,     4,   287,   261,
     417,   424,   425,    -1,     4,   287,   327,    -1,     4,   299,
      -1,     4,   329,    -1,     4,   329,     4,    -1,     4,   331,
      -1,     4,   331,   286,    -1,     4,   344,    -1,     4,   355,
      27,    -1,     4,   355,   122,    -1,     4,   355,   192,   417,
     426,    -1,     4,   355,   261,   417,   424,   425,    -1,     4,
     389,    -1,     4,   101,    -1,   168,   576,    -1,   168,   239,
      -1,   239,    -1,   263,   298,   407,   407,    -1,   298,   298,
     407,   407,    -1,   268,    -1,   270,   586,    -1,   299,   577,
      -1,   299,   239,    -1,   307,   578,    -1,     5,    72,    -1,
       5,   144,    -1,     5,   176,    -1,     5,   270,   586,    -1,
       5,   329,    -1,     5,   329,   239,    -1,   329,    16,    -1,
     329,   107,   226,    -1,   389,    -1,   101,    -1,    32,    -1,
     275,    -1,   182,    -1,   248,    -1,    -1,   407,   407,    -1,
      -1,   407,   407,    -1,    -1,   331,    -1,    -1,    -1,   262,
      -1,   277,    -1,   351,    -1,    62,    -1,   146,    -1,   573,
     417,   424,   425,   409,   588,   595,    -1,   299,   573,   417,
     424,   425,   409,   588,   595,    -1,   573,     5,    -1,   573,
       5,     4,     5,   417,   424,    -1,   573,     4,    -1,   573,
       4,     4,     5,   417,   424,    -1,   139,     5,    -1,   139,
       5,     5,    -1,   407,   407,    -1,   148,    -1,    38,    -1,
      43,   407,   407,    -1,   222,   407,   407,    -1,   122,    -1,
     340,   417,   424,   416,    -1,   584,   585,    -1,   585,    -1,
     586,   404,   409,    -1,    72,   404,     5,    -1,   101,   404,
       4,     4,    -1,   389,   404,     4,    -1,   144,   404,     5,
      -1,   331,   404,     5,    -1,   598,    -1,   599,    -1,   233,
      -1,   299,    -1,   168,    -1,   100,    -1,   141,    -1,   116,
      -1,   225,    -1,   286,    -1,   108,    -1,   179,    -1,   317,
      -1,   134,    -1,   579,    -1,   579,   584,    -1,    -1,    -1,
     589,   593,    -1,     5,   573,   417,   424,   425,   409,    -1,
     299,     5,   573,   417,   424,   425,   409,    -1,   330,     5,
      -1,    16,    -1,   243,   407,   407,    -1,   341,    -1,   341,
     407,   407,    -1,   136,    -1,   191,    -1,   409,    -1,   331,
     409,    -1,   593,   594,    -1,   594,    -1,   586,   404,   409,
      -1,    -1,    -1,   596,   597,    -1,   597,   598,    -1,   598,
      -1,   329,   404,     5,    -1,    60,   404,   566,     5,     5,
      -1,    -1,    91,    -1,     4,    -1,   190,     4,    -1,    72,
       5,    -1,     4,    72,     5,    -1,    49,   421,    -1,     4,
      49,   421,    -1,   338,   407,    -1,     4,   338,   407,    -1,
     354,   409,    -1,     4,   354,   409,    -1,   307,    -1,     4,
     307,    -1,   167,    -1,     4,   167,    -1,   108,    -1,     4,
     108,    -1,   350,    -1,     4,   350,    -1,   114,    -1,     4,
     114,    -1,   337,    -1,     4,   337,    -1,    52,    -1,     4,
      52,    -1,    70,    -1,    72,     5,    -1,   209,   420,    -1,
     209,   202,   407,    -1,   276,   407,   407,    -1,   327,   417,
      -1,   338,   407,    -1,    49,   421,    -1,   209,     4,    -1,
       4,    72,     5,    -1,     4,   209,   420,    -1,     4,   209,
     202,   407,    -1,     4,   276,   407,   407,    -1,     4,   354,
     409,    -1,     4,   108,    -1,     4,   350,    -1,     4,   114,
      -1,   403,    -1,   401,    -1,   393,    -1,   233,    -1,   407,
     407,   407,   407,    -1,   407,   407,    -1,   419,   407,   407,
      -1,   417,   424,   416,    -1,   340,   604,    -1,    42,   407,
     407,    -1,   222,   605,    -1,   268,   409,    -1,   407,   407,
      -1,   419,   407,   407,    -1,   417,   424,   416,    -1,    43,
     407,   407,    -1,   407,   407,    -1,   122,   407,   407,    -1,
     409,    -1,   360,   418,   424,    -1,     5,     4,     4,    -1,
     349,    -1,    78,   609,    -1,   193,     4,    -1,   282,     4,
      -1,   293,   407,    -1,     4,     4,     4,     4,     4,     4,
       4,     4,     4,    -1,     4,     4,     4,     4,     4,     4,
      -1,    59,    -1,   158,    -1,   284,    -1,    98,    -1,   168,
     611,    -1,   299,   612,    -1,    43,   407,   407,    -1,   222,
     407,   407,    -1,   122,    -1,   305,   122,    -1,    43,   407,
     407,    -1,   222,   407,   407,    -1,   122,    -1,   305,   122,
      -1,   217,    -1,    12,    -1,   137,    -1,   233,    -1,    36,
      -1,   118,    -1,     4,    -1,    70,    -1,    66,     5,    -1,
     327,   417,    -1,   354,     4,     4,     4,    -1,   327,   417,
      -1,    66,     5,    -1,    66,   172,    -1,    66,   292,    -1,
     327,   417,    -1,   354,     4,     4,     4,    -1,    66,     5,
      -1,    66,   172,    -1,    66,   292,    -1,    66,   352,    -1,
     327,   417,    -1,   354,     4,     4,     4,    -1,   407,    -1,
     407,   106,    -1,   222,   621,    -1,   340,   407,    -1,   340,
     407,   106,    -1,    43,    -1,   407,    -1,   122,    -1,    26,
     624,    -1,   139,   625,    -1,   398,   623,    -1,   238,   642,
      -1,   123,   643,    -1,   256,     5,    -1,   133,     5,    -1,
      66,     5,    -1,   315,     4,    -1,   133,     5,   435,    -1,
      66,     5,   435,    -1,   315,     4,   435,    -1,   284,    95,
     632,    -1,   174,    95,   635,    -1,   173,    95,   638,    -1,
     626,    -1,   178,   626,    -1,   328,   627,    -1,   311,   628,
      -1,   129,    95,   629,    -1,   220,   630,    -1,   284,   178,
     633,    -1,   284,    95,   634,    -1,   174,   178,   636,    -1,
     174,    95,   637,    -1,   173,   178,   639,    -1,   173,    95,
     640,    -1,   279,   641,    -1,   133,     5,    -1,    66,     5,
      -1,   315,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     315,     4,    -1,   133,     5,    -1,    66,     5,    -1,   315,
       4,    -1,   133,     5,    -1,    66,     5,    -1,   315,     4,
      -1,   178,   631,    -1,   133,     5,     4,    -1,    66,     5,
       4,    -1,   315,     4,     4,    -1,   133,     5,    -1,    66,
       5,    -1,   315,     4,    -1,   133,     5,   435,    -1,    66,
       5,   435,    -1,   315,     4,   435,    -1,   133,     5,    -1,
      66,     5,    -1,   315,     4,    -1,   133,     5,    -1,    66,
       5,    -1,   315,     4,    -1,   133,     5,   435,    -1,    66,
       5,   435,    -1,   315,     4,   435,    -1,   133,     5,    -1,
      66,     5,    -1,   315,     4,    -1,   133,     5,    -1,    66,
       5,    -1,   315,     4,    -1,   133,     5,   435,    -1,    66,
       5,   435,    -1,   315,     4,   435,    -1,   133,     5,    -1,
      66,     5,    -1,   315,     4,    -1,   133,     5,    -1,    66,
       5,    -1,   315,     4,    -1,   133,     5,    -1,    66,     5,
      -1,   315,     4,    -1,   133,     5,   435,    -1,    66,     5,
     435,    -1,   315,     4,   435,    -1,   133,     5,     5,   435,
      -1,   645,     4,     4,   407,   407,   412,    -1,   645,     4,
      -1,   108,    -1,    55,    -1,   342,    -1,   152,    -1,   119,
      -1,    -1,     4,   407,   407,   407,   407,    -1,   237,    -1,
     237,     4,   407,   407,   407,   407,    -1,   139,   311,   647,
      -1,   139,    64,    -1,   139,    64,   407,   407,    -1,     4,
      -1,     4,     4,    -1,   407,   417,    -1,   407,   407,    -1,
     340,   407,   407,    -1,   418,   424,   425,    -1,    15,   652,
      -1,   281,     4,    -1,   278,   651,    -1,    23,   650,    -1,
       4,     4,    -1,     4,     5,    -1,   331,     4,     5,    -1,
       4,     4,    -1,     4,     5,    -1,   331,     4,     5,    -1,
       4,    -1,     4,   418,   424,    -1,   340,     4,   418,   424,
      -1,   262,    70,    -1,   267,    -1,   407,   407,    -1,   407,
     407,    11,   407,   407,    -1,   407,   407,    11,   419,   407,
     407,    -1,   407,   407,    11,   417,   424,   416,    -1,   340,
     655,    -1,   138,    -1,   138,   407,    -1,   407,   407,    -1,
     407,   407,    11,   407,   407,    -1,   407,   407,    11,   419,
     407,   407,    -1,   407,   407,    11,   417,   424,   416,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   513,   513,   514,   515,   516,   517,   518,   519,   520,
     521,   522,   523,   524,   525,   526,   527,   528,   529,   530,
     531,   532,   533,   534,   535,   536,   537,   538,   539,   540,
     541,   542,   543,   544,   545,   546,   547,   548,   549,   550,
     551,   552,   553,   554,   555,   556,   557,   558,   559,   560,
     561,   562,   563,   564,   565,   566,   567,   568,   569,   570,
     571,   572,   575,   576,   579,   580,   581,   582,   583,   584,
     585,   586,   587,   588,   589,   592,   594,   595,   596,   597,
     599,   600,   601,   602,   605,   606,   607,   608,   609,   612,
     613,   616,   617,   618,   621,   624,   627,   630,   642,   649,
     656,   664,   665,   666,   667,   668,   671,   672,   673,   674,
     675,   676,   677,   678,   679,   680,   681,   682,   683,   684,
     685,   686,   687,   688,   689,   690,   691,   692,   693,   694,
     695,   696,   697,   698,   701,   702,   705,   706,   707,   708,
     709,   710,   711,   714,   715,   716,   717,   718,   719,   720,
     721,   722,   723,   724,   725,   726,   727,   728,   729,   730,
     733,   734,   735,   736,   737,   738,   739,   740,   741,   744,
     745,   746,   747,   748,   751,   752,   753,   754,   755,   756,
     757,   758,   761,   762,   763,   766,   767,   768,   769,   772,
     773,   774,   777,   778,   779,   782,   783,   784,   788,   789,
     790,   791,   792,   793,   794,   795,   796,   797,   798,   799,
     802,   803,   804,   805,   806,   807,   808,   809,   810,   813,
     814,   817,   818,   819,   820,   821,   822,   825,   826,   827,
     828,   831,   832,   833,   834,   835,   836,   839,   840,   841,
     842,   843,   844,   845,   846,   847,   848,   852,   853,   854,
     855,   858,   859,   862,   863,   866,   867,   870,   871,   874,
     875,   879,   880,   881,   882,   883,   884,   885,   886,   889,
     890,   893,   894,   895,   897,   899,   900,   901,   903,   907,
     908,   911,   912,   914,   917,   919,   925,   926,   927,   928,
     931,   932,   933,   936,   937,   938,   939,   940,   941,   942,
     948,   949,   952,   953,   954,   955,   956,   959,   960,   961,
     962,   965,   966,   971,   976,   983,   985,   987,   989,   991,
     993,   994,   995,   998,  1000,  1002,  1004,  1006,  1009,  1010,
    1011,  1015,  1016,  1019,  1020,  1021,  1022,  1023,  1024,  1025,
    1026,  1029,  1030,  1031,  1032,  1034,  1038,  1041,  1044,  1050,
    1056,  1059,  1060,  1061,  1064,  1065,  1066,  1073,  1074,  1075,
    1076,  1079,  1080,  1083,  1084,  1087,  1088,  1089,  1093,  1095,
    1097,  1101,  1102,  1103,  1104,  1107,  1108,  1111,  1113,  1114,
    1115,  1116,  1119,  1120,  1122,  1123,  1124,  1127,  1129,  1131,
    1132,  1134,  1136,  1138,  1140,  1144,  1147,  1148,  1149,  1150,
    1153,  1154,  1157,  1158,  1161,  1162,  1163,  1164,  1165,  1166,
    1167,  1168,  1169,  1170,  1171,  1172,  1173,  1174,  1175,  1176,
    1177,  1178,  1179,  1180,  1181,  1182,  1183,  1184,  1185,  1186,
    1187,  1188,  1189,  1190,  1191,  1192,  1193,  1194,  1195,  1197,
    1198,  1199,  1200,  1201,  1202,  1203,  1205,  1206,  1207,  1210,
    1212,  1216,  1218,  1222,  1223,  1224,  1225,  1226,  1227,  1228,
    1229,  1232,  1233,  1234,  1237,  1238,  1241,  1242,  1244,  1246,
    1247,  1248,  1249,  1250,  1251,  1258,  1259,  1262,  1263,  1264,
    1267,  1268,  1271,  1274,  1275,  1277,  1281,  1282,  1283,  1284,
    1287,  1291,  1293,  1294,  1295,  1296,  1297,  1298,  1299,  1300,
    1301,  1302,  1303,  1304,  1305,  1306,  1307,  1310,  1311,  1312,
    1315,  1316,  1319,  1321,  1329,  1331,  1333,  1337,  1338,  1340,
    1343,  1346,  1347,  1351,  1353,  1356,  1361,  1362,  1363,  1367,
    1368,  1369,  1372,  1373,  1374,  1377,  1378,  1380,  1381,  1382,
    1383,  1384,  1385,  1386,  1387,  1388,  1389,  1391,  1392,  1395,
    1396,  1399,  1400,  1401,  1402,  1403,  1406,  1407,  1410,  1412,
    1415,  1419,  1420,  1421,  1423,  1425,  1429,  1430,  1431,  1434,
    1435,  1436,  1437,  1438,  1439,  1442,  1443,  1444,  1445,  1446,
    1447,  1448,  1450,  1451,  1452,  1453,  1454,  1458,  1459,  1462,
    1465,  1466,  1467,  1470,  1473,  1474,  1475,  1478,  1479,  1480,
    1483,  1484,  1485,  1486,  1487,  1488,  1491,  1492,  1493,  1494,
    1495,  1496,  1497,  1498,  1501,  1502,  1503,  1504,  1507,  1508,
    1511,  1512,  1515,  1516,  1519,  1520,  1523,  1524,  1527,  1528,
    1529,  1530,  1533,  1534,  1537,  1538,  1541,  1544,  1552,  1553,
    1556,  1557,  1558,  1559,  1560,  1561,  1562,  1563,  1564,  1565,
    1566,  1567,  1568,  1569,  1570,  1571,  1572,  1573,  1576,  1579,
    1580,  1583,  1584,  1585,  1586,  1589,  1590,  1591,  1592,  1595,
    1596,  1597,  1598,  1599,  1600,  1601,  1604,  1605,  1606,  1607,
    1608,  1609,  1611,  1612,  1617,  1618,  1621,  1623,  1625,  1628,
    1629,  1630,  1631,  1632,  1633,  1634,  1637,  1649,  1658,  1659,
    1662,  1664,  1666,  1668,  1669,  1671,  1673,  1675,  1677,  1679,
    1680,  1681,  1684,  1685,  1686,  1687,  1688,  1689,  1691,  1692,
    1693,  1696,  1699,  1701,  1703,  1705,  1707,  1709,  1711,  1713,
    1716,  1718,  1720,  1722,  1723,  1724,  1725,  1726,  1727,  1728,
    1729,  1730,  1733,  1734,  1735,  1736,  1737,  1738,  1739,  1741,
    1743,  1744,  1745,  1748,  1749,  1750,  1751,  1752,  1753,  1755,
    1756,  1757,  1760,  1761,  1762,  1763,  1764,  1767,  1770,  1773,
    1776,  1779,  1782,  1785,  1788,  1791,  1796,  1799,  1802,  1805,
    1808,  1811,  1814,  1817,  1820,  1823,  1826,  1831,  1834,  1837,
    1840,  1843,  1846,  1849,  1852,  1855,  1860,  1862,  1864,  1866,
    1868,  1870,  1875,  1877,  1879,  1883,  1886,  1889,  1892,  1895,
    1898,  1901,  1904,  1907,  1910,  1913,  1918,  1919,  1920,  1921,
    1922,  1923,  1924,  1926,  1928,  1929,  1930,  1933,  1934,  1935,
    1936,  1937,  1938,  1940,  1941,  1942,  1945,  1947,  1949,  1950,
    1952,  1954,  1961,  1965,  1973,  1976,  1981,  1982,  1984,  1992,
    1993,  1995,  1997,  2002,  2003,  2004,  2007,  2010,  2011,  2012,
    2013,  2014,  2015,  2016,  2019,  2027,  2028,  2029,  2030,  2032,
    2034,  2035,  2035,  2036,  2037,  2038,  2039,  2040,  2042,  2043,
    2045,  2048,  2050,  2052,  2055,  2056,  2057,  2060,  2063,  2066,
    2070,  2073,  2076,  2079,  2083,  2088,  2093,  2095,  2097,  2098,
    2100,  2102,  2104,  2106,  2108,  2109,  2110,  2112,  2114,  2116,
    2120,  2125,  2127,  2129,  2131,  2133,  2135,  2137,  2139,  2141,
    2143,  2145,  2148,  2149,  2151,  2153,  2154,  2156,  2158,  2159,
    2160,  2162,  2164,  2165,  2166,  2168,  2169,  2172,  2176,  2179,
    2182,  2186,  2191,  2197,  2198,  2199,  2201,  2202,  2203,  2207,
    2209,  2210,  2211,  2214,  2217,  2220,  2223,  2226,  2228,  2229,
    2231,  2236,  2239,  2240,  2241,  2244,  2248,  2249,  2251,  2252,
    2253,  2255,  2256,  2258,  2259,  2260,  2265,  2266,  2268,  2269,
    2271,  2272,  2273,  2274,  2275,  2276,  2278,  2280,  2282,  2283,
    2284,  2286,  2288,  2289,  2290,  2291,  2292,  2293,  2294,  2295,
    2296,  2297,  2298,  2300,  2302,  2303,  2304,  2305,  2307,  2308,
    2309,  2310,  2311,  2313,  2314,  2315,  2316,  2317,  2318,  2319,
    2322,  2323,  2324,  2325,  2326,  2327,  2328,  2329,  2330,  2331,
    2332,  2333,  2334,  2335,  2336,  2337,  2338,  2339,  2340,  2341,
    2342,  2345,  2346,  2347,  2348,  2349,  2350,  2358,  2365,  2374,
    2383,  2390,  2395,  2400,  2407,  2415,  2423,  2430,  2435,  2440,
    2445,  2450,  2455,  2460,  2465,  2470,  2476,  2486,  2496,  2506,
    2513,  2523,  2533,  2542,  2554,  2567,  2573,  2576,  2577,  2586,
    2588,  2590,  2595,  2599,  2600,  2601,  2607,  2609,  2611,  2614,
    2615,  2616,  2617,  2618,  2619,  2620,  2623,  2624,  2625,  2626,
    2627,  2628,  2630,  2632,  2634,  2636,  2638,  2640,  2642,  2644,
    2646,  2649,  2650,  2651,  2652,  2654,  2657,  2659,  2661,  2662,
    2663,  2665,  2668,  2671,  2673,  2674,  2675,  2676,  2677,  2679,
    2680,  2681,  2682,  2683,  2684,  2685,  2687,  2689,  2691,  2694,
    2695,  2696,  2698,  2701,  2702,  2703,  2704,  2705,  2707,  2710,
    2714,  2715,  2716,  2717,  2720,  2723,  2726,  2728,  2729,  2730,
    2731,  2733,  2736,  2737,  2739,  2740,  2741,  2742,  2743,  2745,
    2746,  2747,  2749,  2752,  2753,  2754,  2755,  2756,  2757,  2759,
    2761,  2762,  2763,  2764,  2766,  2768,  2769,  2770,  2771,  2772,
    2773,  2775,  2776,  2778,  2779,  2782,  2783,  2784,  2785,  2788,
    2789,  2792,  2793,  2796,  2797,  2800,  2813,  2814,  2818,  2819,
    2823,  2824,  2827,  2831,  2837,  2839,  2842,  2844,  2847,  2849,
    2853,  2854,  2855,  2856,  2857,  2858,  2859,  2863,  2864,  2867,
    2868,  2869,  2870,  2871,  2872,  2873,  2874,  2877,  2878,  2879,
    2880,  2881,  2882,  2883,  2884,  2885,  2886,  2887,  2888,  2891,
    2892,  2895,  2896,  2896,  2899,  2901,  2903,  2906,  2907,  2908,
    2909,  2910,  2911,  2914,  2915,  2918,  2919,  2922,  2926,  2927,
    2927,  2930,  2931,  2934,  2937,  2941,  2942,  2943,  2944,  2945,
    2946,  2947,  2948,  2949,  2950,  2951,  2952,  2954,  2955,  2956,
    2957,  2958,  2959,  2960,  2961,  2962,  2963,  2964,  2965,  2966,
    2967,  2970,  2971,  2972,  2973,  2975,  2976,  2977,  2978,  2979,
    2984,  2985,  2986,  2988,  2989,  2990,  2991,  2992,  2995,  2996,
    2997,  2998,  3001,  3003,  3004,  3009,  3011,  3012,  3013,  3014,
    3017,  3018,  3023,  3027,  3028,  3029,  3032,  3033,  3038,  3039,
    3042,  3044,  3045,  3046,  3051,  3053,  3059,  3060,  3061,  3062,
    3065,  3066,  3069,  3071,  3073,  3074,  3077,  3079,  3080,  3081,
    3084,  3085,  3086,  3089,  3090,  3091,  3094,  3095,  3098,  3099,
    3100,  3103,  3107,  3108,  3109,  3110,  3111,  3114,  3115,  3116,
    3117,  3118,  3119,  3122,  3123,  3124,  3125,  3126,  3129,  3130,
    3131,  3134,  3135,  3136,  3137,  3138,  3139,  3142,  3143,  3144,
    3147,  3149,  3151,  3153,  3154,  3155,  3158,  3159,  3160,  3161,
    3162,  3163,  3164,  3165,  3166,  3167,  3168,  3169,  3170,  3173,
    3174,  3175,  3178,  3179,  3180,  3183,  3184,  3185,  3188,  3189,
    3190,  3193,  3194,  3195,  3196,  3199,  3200,  3201,  3204,  3206,
    3208,  3212,  3213,  3214,  3217,  3218,  3219,  3222,  3224,  3226,
    3230,  3231,  3232,  3235,  3236,  3237,  3240,  3242,  3244,  3248,
    3249,  3250,  3253,  3254,  3255,  3258,  3259,  3260,  3263,  3265,
    3267,  3271,  3275,  3277,  3282,  3285,  3286,  3287,  3288,  3291,
    3292,  3295,  3297,  3299,  3300,  3301,  3305,  3306,  3307,  3310,
    3311,  3314,  3316,  3317,  3318,  3319,  3322,  3323,  3324,  3327,
    3328,  3329,  3332,  3333,  3338,  3340,  3343,  3350,  3351,  3353,
    3358,  3360,  3363,  3364,  3365,  3366,  3368,  3373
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
  "LOCAL_", "LOGICALAND_", "LOG_", "LUMINOSITY_", "MACOSX_", "MAGNIFIER_",
  "MATCH_", "MAP_", "MARK_", "MARKER_", "MASK_", "MEDIAN_", "MESSAGE_",
  "METHOD_", "MINMAX_", "MINOR_", "MIP_", "MMAP_", "MMAPINCR_", "MOSAIC_",
  "MODE_", "MOTION_", "MULTICOLOR_", "MULTIPLY_", "MOVE_", "NAME_", "NAN_",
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
     655,    89,    78,    88,    61
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint16 yyr1[] =
{
       0,   405,   406,   406,   406,   406,   406,   406,   406,   406,
     406,   406,   406,   406,   406,   406,   406,   406,   406,   406,
     406,   406,   406,   406,   406,   406,   406,   406,   406,   406,
     406,   406,   406,   406,   406,   406,   406,   406,   406,   406,
     406,   406,   406,   406,   406,   406,   406,   406,   406,   406,
     406,   406,   406,   406,   406,   406,   406,   406,   406,   406,
     406,   406,   407,   407,   408,   408,   408,   408,   408,   408,
     408,   408,   408,   408,   408,   409,   409,   409,   409,   409,
     409,   409,   409,   409,   410,   410,   410,   410,   410,   411,
     411,   412,   412,   412,   413,   414,   415,   416,   416,   416,
     416,   417,   417,   417,   417,   417,   418,   418,   418,   418,
     418,   418,   418,   418,   418,   418,   418,   418,   418,   418,
     418,   418,   418,   418,   418,   418,   418,   418,   418,   418,
     418,   418,   418,   418,   419,   419,   420,   420,   420,   420,
     420,   420,   420,   421,   421,   421,   421,   421,   421,   421,
     421,   421,   421,   421,   421,   421,   421,   421,   421,   421,
     422,   422,   422,   422,   422,   422,   422,   422,   422,   423,
     423,   423,   423,   423,   424,   424,   424,   424,   424,   424,
     424,   424,   425,   425,   425,   426,   426,   426,   426,   427,
     427,   427,   428,   428,   428,   429,   429,   429,   430,   430,
     430,   430,   430,   430,   430,   430,   430,   430,   430,   430,
     431,   431,   431,   431,   431,   431,   431,   431,   431,   432,
     432,   433,   433,   433,   433,   433,   433,   434,   434,   434,
     434,   435,   435,   435,   435,   435,   435,   436,   436,   436,
     436,   436,   436,   436,   436,   436,   436,   437,   437,   437,
     437,   438,   438,   439,   439,   440,   440,   441,   441,   442,
     442,   443,   443,   443,   443,   443,   443,   443,   443,   444,
     444,   445,   445,   445,   445,   445,   445,   445,   445,   446,
     446,   447,   447,   447,   447,   447,   448,   448,   448,   448,
     449,   449,   449,   450,   450,   450,   450,   450,   450,   450,
     451,   451,   452,   452,   452,   452,   452,   453,   453,   453,
     453,   454,   454,   454,   454,   455,   455,   455,   455,   455,
     455,   455,   455,   456,   456,   456,   456,   456,   457,   457,
     457,   458,   458,   459,   459,   459,   459,   459,   459,   459,
     459,   460,   460,   460,   460,   460,   461,   461,   461,   461,
     461,   462,   462,   462,   463,   463,   463,   464,   464,   464,
     464,   465,   465,   466,   466,   467,   467,   467,   468,   468,
     468,   469,   469,   469,   469,   470,   470,   470,   470,   470,
     470,   470,   471,   471,   471,   471,   471,   472,   472,   472,
     472,   472,   472,   472,   472,   473,   474,   474,   474,   474,
     475,   475,   476,   476,   477,   477,   477,   477,   477,   477,
     477,   477,   477,   477,   477,   477,   477,   477,   477,   477,
     477,   477,   477,   477,   477,   477,   477,   477,   477,   477,
     477,   477,   477,   477,   477,   477,   477,   477,   477,   477,
     477,   477,   477,   477,   477,   477,   477,   477,   477,   478,
     478,   479,   479,   480,   480,   480,   480,   480,   480,   480,
     480,   481,   481,   481,   482,   482,   483,   483,   483,   483,
     483,   483,   483,   483,   483,   484,   484,   485,   485,   485,
     486,   486,   487,   488,   488,   488,   489,   489,   489,   489,
     490,   491,   491,   491,   491,   491,   491,   491,   491,   491,
     491,   491,   491,   491,   491,   491,   491,   492,   492,   492,
     493,   493,   494,   494,   495,   495,   495,   496,   496,   496,
     497,   498,   498,   499,   499,   499,   500,   500,   500,   501,
     501,   501,   502,   502,   502,   503,   503,   503,   503,   503,
     503,   503,   503,   503,   503,   503,   503,   503,   503,   504,
     504,   505,   505,   505,   505,   505,   506,   506,   507,   507,
     507,   508,   508,   508,   508,   508,   509,   509,   509,   510,
     510,   510,   510,   510,   510,   511,   511,   511,   511,   511,
     511,   511,   511,   511,   511,   511,   511,   512,   512,   513,
     514,   514,   514,   515,   516,   516,   516,   517,   517,   517,
     518,   518,   518,   518,   518,   518,   519,   519,   519,   519,
     519,   519,   519,   519,   520,   520,   520,   520,   521,   521,
     522,   522,   523,   523,   524,   524,   525,   525,   526,   526,
     526,   526,   527,   527,   528,   528,   529,   529,   530,   530,
     531,   531,   531,   531,   531,   531,   531,   531,   531,   531,
     531,   531,   531,   531,   531,   531,   531,   531,   532,   533,
     533,   534,   534,   534,   534,   535,   535,   535,   535,   536,
     536,   536,   536,   536,   536,   536,   537,   537,   537,   537,
     537,   537,   537,   537,   538,   538,   539,   539,   539,   540,
     540,   540,   540,   540,   540,   540,   540,   540,   540,   540,
     541,   541,   541,   541,   541,   541,   541,   541,   541,   541,
     541,   541,   542,   542,   542,   542,   542,   542,   542,   542,
     542,   543,   544,   544,   544,   544,   544,   544,   544,   544,
     544,   544,   544,   544,   544,   544,   544,   544,   544,   544,
     544,   544,   545,   545,   545,   545,   545,   545,   545,   545,
     545,   545,   545,   546,   546,   546,   546,   546,   546,   546,
     546,   546,   547,   547,   547,   547,   547,   548,   548,   548,
     548,   548,   548,   548,   548,   548,   549,   549,   549,   549,
     549,   549,   549,   549,   549,   549,   549,   550,   550,   550,
     550,   550,   550,   550,   550,   550,   551,   551,   551,   551,
     551,   551,   551,   551,   551,   552,   552,   552,   552,   552,
     552,   552,   552,   552,   552,   552,   553,   553,   553,   553,
     553,   553,   553,   553,   553,   553,   553,   554,   554,   554,
     554,   554,   554,   554,   554,   554,   555,   555,   555,   555,
     555,   555,   556,   556,   557,   557,   558,   558,   558,   559,
     559,   559,   559,   560,   560,   560,   561,   562,   562,   562,
     562,   562,   562,   562,   563,   564,   564,   564,   564,   564,
     564,   565,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     564,   564,   564,   564,   564,   564,   564,   564,   564,   564,
     566,   566,   566,   566,   566,   566,   566,   566,   566,   566,
     566,   566,   566,   566,   566,   566,   566,   566,   566,   566,
     566,   567,   567,   567,   567,   567,   567,   568,   568,   568,
     568,   568,   568,   568,   568,   568,   568,   568,   568,   568,
     568,   568,   568,   568,   568,   568,   568,   568,   568,   568,
     568,   568,   568,   568,   568,   568,   568,   569,   569,   570,
     570,   570,   570,   571,   571,   571,   572,   572,   572,   573,
     573,   573,   573,   573,   573,   573,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   575,   575,   575,   575,   576,
     576,   577,   577,   578,   578,   579,   580,   580,   580,   580,
     580,   580,   581,   581,   582,   582,   582,   582,   582,   582,
     583,   583,   583,   583,   583,   583,   583,   584,   584,   585,
     585,   585,   585,   585,   585,   585,   585,   586,   586,   586,
     586,   586,   586,   586,   586,   586,   586,   586,   586,   587,
     587,   588,   589,   588,   590,   590,   590,   591,   591,   591,
     591,   591,   591,   592,   592,   593,   593,   594,   595,   596,
     595,   597,   597,   598,   599,   600,   600,   600,   600,   600,
     600,   600,   600,   600,   600,   600,   600,   600,   600,   600,
     600,   600,   600,   600,   600,   600,   600,   600,   600,   600,
     600,   601,   601,   601,   601,   601,   601,   601,   601,   601,
     601,   601,   601,   601,   601,   601,   601,   601,   602,   602,
     602,   602,   603,   603,   603,   603,   603,   603,   603,   603,
     604,   604,   604,   605,   605,   605,   606,   606,   606,   606,
     607,   607,   607,   607,   608,   608,   609,   609,   609,   609,
     610,   610,   611,   611,   611,   611,   612,   612,   612,   612,
     613,   613,   613,   614,   614,   614,   615,   615,   616,   616,
     616,   617,   618,   618,   618,   618,   618,   619,   619,   619,
     619,   619,   619,   620,   620,   620,   620,   620,   621,   621,
     621,   622,   622,   622,   622,   622,   622,   623,   623,   623,
     624,   624,   624,   624,   624,   624,   625,   625,   625,   625,
     625,   625,   625,   625,   625,   625,   625,   625,   625,   626,
     626,   626,   627,   627,   627,   628,   628,   628,   629,   629,
     629,   630,   630,   630,   630,   631,   631,   631,   632,   632,
     632,   633,   633,   633,   634,   634,   634,   635,   635,   635,
     636,   636,   636,   637,   637,   637,   638,   638,   638,   639,
     639,   639,   640,   640,   640,   641,   641,   641,   642,   642,
     642,   643,   644,   644,   644,   645,   645,   645,   645,   646,
     646,   646,   646,   646,   646,   646,   647,   647,   647,   648,
     648,   649,   649,   649,   649,   649,   650,   650,   650,   651,
     651,   651,   652,   652,   652,   652,   653,   654,   654,   654,
     654,   654,   655,   655,   655,   655,   655,   655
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
       1,     1,     1,     0,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     0,     1,     1,     1,     1,     1,
       1,     1,     0,     1,     1,     0,     1,     1,     1,     0,
       1,     1,     0,     1,     1,     0,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       0,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       1,     1,     1,     1,     1,     1,     1,     0,     1,     1,
       1,     0,     1,     1,     1,     1,     1,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     1,     2,     2,
       2,     1,     2,     1,     2,     1,     2,     1,     2,     2,
       6,     2,     4,     2,     2,     2,     3,     2,     2,     1,
       2,     1,     2,     4,     5,     2,     3,     5,     6,     1,
       1,     1,     7,    11,     8,    12,     1,     2,     2,     3,
       1,     1,     2,     2,     2,     2,     3,     3,     2,     2,
       1,     1,     1,     1,     1,     1,     1,     2,     2,     2,
       1,     3,     2,     2,     2,     5,     9,     9,     9,     7,
       1,     2,     1,     5,     9,     9,     9,     7,     1,     2,
       6,     1,     1,     2,     3,     2,     2,     2,     2,     2,
       2,     3,     2,     3,     8,     8,    13,    13,    12,    12,
       1,     0,     1,     2,     1,     4,     6,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     4,     6,     3,     4,
       5,     1,     2,     4,     6,     0,     6,     8,     2,     3,
       3,     3,     0,     4,     4,     4,     4,     3,     3,     1,
       3,     5,     4,     4,     3,     2,     0,     1,     1,     1,
       1,     1,     3,     2,     0,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     1,
       2,     2,     2,     4,     3,     2,     2,     2,     2,     2,
       1,     3,     2,     2,     2,     2,     1,     2,     8,     2,
       1,     2,     1,     2,     1,     4,     3,     2,     1,     7,
       8,     7,     8,     1,     1,     1,     2,     1,     1,     2,
       1,     0,     2,     2,     1,     2,     0,     2,     2,     1,
       1,     2,     2,     2,     1,     1,     1,     1,     1,     1,
       0,     1,     2,     1,     4,     5,     0,     2,     1,     1,
       5,     2,     2,     2,     1,     1,     1,     1,     2,     1,
       2,     1,     1,     2,     1,     3,     1,     0,     1,     1,
       0,     1,     5,     6,     3,     6,     3,     1,     3,     1,
       1,     1,     3,     6,     7,     5,     2,     1,     5,     4,
       1,     3,     0,     1,     2,     1,     4,     1,     2,     1,
       2,     3,     2,     1,     2,     1,     4,     2,     1,     1,
       3,     1,     2,     3,     2,     1,     0,     1,     1,     4,
       2,     0,     1,     3,     4,     4,     0,     1,     1,     1,
       1,     2,     2,     2,     2,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     2,     2,     4,     0,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     1,     2,     1,     2,     2,     2,     2,
       1,     1,     2,     1,     0,     1,     1,     2,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     0,     2,
       1,     2,     0,     1,     2,     1,     6,     5,     1,     1,
       1,     2,     2,     2,     1,     1,     1,     1,     2,     1,
       1,     1,     2,     1,     1,     1,     2,     2,     2,     0,
       1,     0,     1,     1,     1,     1,     1,     1,     1,     1,
       2,     2,     2,     1,     1,     2,     3,     1,     2,     2,
       4,     5,     1,    10,     1,     2,     3,     3,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     3,     2,     2,
       4,     4,     4,     3,     3,     5,     4,     4,     4,     3,
       3,     3,     3,     3,     3,     2,     2,     4,     3,     3,
       3,     3,     4,     4,     4,     4,     5,     4,     6,     7,
       4,     4,     5,     2,     3,     3,     3,     3,     3,     3,
       3,     2,     3,     3,     3,     3,     4,     3,     5,     6,
       3,     3,     4,     3,     3,     3,     3,     3,     5,     3,
       3,     4,     3,     2,     2,     1,     3,     4,     4,     4,
       4,     4,     6,     4,     4,     5,     4,     4,     4,     4,
       5,     4,     6,     7,     4,     4,     5,     5,     5,     5,
       5,     5,     7,     5,     5,     6,     4,     4,     4,     4,
       4,     6,     4,     4,     5,     5,     5,     5,     5,     6,
       5,     7,     8,     5,     5,     6,     3,     3,     3,     3,
       4,     3,     5,     6,     3,     3,     4,     3,     3,     3,
       3,     3,     5,     3,     3,     4,     4,     4,     3,     5,
       4,     4,     4,     6,     4,     6,     2,     3,     4,     2,
       4,     5,     6,     6,     6,     1,     1,     1,     2,     2,
       2,     3,     3,     2,    12,     2,     2,     1,     3,     4,
       2,     0,     3,     1,     2,     2,     2,     2,     2,     4,
       4,     4,     4,     3,     3,     4,     5,     8,     6,     9,
       6,     7,    10,    11,    12,     9,     5,     6,     3,     5,
       5,     5,     6,     5,     4,     4,     4,     9,    10,    11,
       9,     6,     6,     6,     6,     6,     6,     6,     6,     6,
       7,     7,     2,     4,     4,     4,     4,     5,     4,     4,
       5,     5,     3,     4,     4,     4,     7,     9,     6,    10,
      11,    12,     9,     3,     2,     3,     5,     5,     7,     4,
       3,     3,     6,     7,     8,     7,     7,     4,     4,     4,
       9,     4,     3,     4,     7,     7,     2,     3,     3,     3,
       4,     2,     2,     4,     4,    10,     3,     4,     1,     3,
       2,     2,     2,     2,     3,     5,     4,     5,     2,     2,
       2,     2,     3,     2,     2,     2,     3,     2,     3,     4,
       3,     3,     6,     4,     2,     3,     2,     2,     4,     3,
       3,     2,     3,     1,     2,     1,     2,     2,     2,     3,
       1,     1,     1,     1,     2,     1,     2,     2,     1,     2,
       2,     1,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     0,     1,     2,     2,     2,     3,     5,     7,     7,
       6,     5,     5,     6,     6,     6,     5,     6,     6,     6,
       6,     6,     6,     6,     6,     7,    11,     7,     7,     7,
       9,     9,    10,    12,    12,     3,     2,     0,     1,     3,
       4,     4,     4,     0,     1,     1,     4,     4,     1,     1,
       1,     1,     1,     1,     1,     1,     2,     1,     1,     1,
       3,     3,     8,     6,    10,     7,     7,     5,     6,     6,
       3,     2,     2,     3,     4,     5,     5,     5,     3,     4,
       5,     5,     5,     5,     2,     3,     3,     3,     5,     3,
       3,     3,     3,     3,     4,     5,     5,     5,     5,     3,
       4,     5,     5,     2,     2,     3,     3,     5,     6,     6,
       3,     3,     3,     6,     6,     5,     5,     2,     3,     3,
       5,     6,     3,     2,     2,     3,     2,     3,     2,     3,
       3,     5,     6,     2,     2,     2,     2,     1,     4,     4,
       1,     2,     2,     2,     2,     2,     2,     2,     3,     2,
       3,     2,     3,     1,     1,     1,     1,     1,     1,     0,
       2,     0,     2,     0,     1,     0,     0,     1,     1,     1,
       1,     1,     7,     8,     2,     6,     2,     6,     2,     3,
       2,     1,     1,     3,     3,     1,     4,     2,     1,     3,
       3,     4,     3,     3,     3,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       2,     0,     0,     2,     6,     7,     2,     1,     3,     1,
       3,     1,     1,     1,     2,     2,     1,     3,     0,     0,
       2,     2,     1,     3,     5,     0,     1,     1,     2,     2,
       3,     2,     3,     2,     3,     2,     3,     1,     2,     1,
       2,     1,     2,     1,     2,     1,     2,     1,     2,     1,
       2,     1,     2,     2,     3,     3,     2,     2,     2,     2,
       3,     3,     4,     4,     3,     2,     2,     2,     1,     1,
       1,     1,     4,     2,     3,     3,     2,     3,     2,     2,
       2,     3,     3,     3,     2,     3,     1,     3,     3,     1,
       2,     2,     2,     2,     9,     6,     1,     1,     1,     1,
       2,     2,     3,     3,     1,     2,     3,     3,     1,     2,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       4,     2,     2,     2,     2,     2,     4,     2,     2,     2,
       2,     2,     4,     1,     2,     2,     2,     3,     1,     1,
       1,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       3,     3,     3,     3,     3,     3,     1,     2,     2,     2,
       3,     2,     3,     3,     3,     3,     3,     3,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     3,     3,     3,     2,     2,     2,     3,     3,
       3,     2,     2,     2,     2,     2,     2,     3,     3,     3,
       2,     2,     2,     2,     2,     2,     3,     3,     3,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     3,     3,
       3,     4,     6,     2,     1,     1,     1,     1,     1,     0,
       5,     1,     6,     3,     2,     4,     1,     2,     2,     2,
       3,     3,     2,     2,     2,     2,     2,     2,     3,     2,
       2,     3,     1,     3,     4,     2,     1,     2,     5,     6,
       6,     2,     1,     2,     2,     5,     6,     6
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,     0,     7,     8,     0,     0,     0,     0,
       0,   375,     0,     0,     0,     0,     0,     0,   404,     0,
       0,    23,     0,     0,     0,     0,     0,  1275,     0,     0,
       0,     0,  1206,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1206,    45,     0,     0,     0,     0,    51,     0,
       0,     0,    55,  1479,    57,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     3,
      62,    63,     0,     0,   286,     6,     0,     0,     0,     0,
       0,     0,     9,     0,     0,   320,   322,     0,     0,     0,
       0,     0,    11,   165,   168,   167,   160,   161,   162,   166,
     163,   164,   328,    12,     0,     0,     0,   351,     0,     0,
       0,     0,    13,     0,     0,     0,     0,   382,     0,    14,
      75,   104,     0,   134,   103,    83,   101,     0,    80,    82,
      78,   135,   102,    79,     0,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   129,   130,
     131,   132,   133,    76,    77,    81,   389,   174,   105,     0,
      15,     0,    16,    17,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     2,    64,   401,   400,    18,     0,
       0,    19,     0,     0,     0,   466,   480,     0,   486,     0,
       0,     0,     0,     0,     0,     0,   419,     0,   566,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1206,     0,
     430,     0,     0,   436,     0,     0,     0,   440,     0,   442,
       0,   444,     0,     0,   628,   448,    20,     0,   635,    21,
     640,     0,     0,   659,   644,   645,   646,   647,   661,   649,
     650,   654,   651,     0,   653,   655,     0,     0,    22,     0,
      24,     0,     0,     0,    26,     0,     0,     0,    27,     0,
     677,     0,     0,     0,   682,     0,    28,     0,  1277,   143,
    1299,     0,  1276,  1291,  1295,  1289,     0,  1287,  1297,     0,
    1293,     0,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,   856,    31,     0,     0,     0,     0,
       0,     0,   857,    32,     0,    33,  1210,  1211,  1207,  1208,
    1209,     0,     0,   143,  1301,     0,   136,     0,     0,     0,
      35,     0,    37,     0,  1321,  1320,  1319,  1318,    39,     0,
       0,     0,     0,     0,   174,     0,    40,     0,  1339,     0,
    1336,    41,     0,     0,     0,     0,    44,     0,    43,    42,
       0,  1366,  1367,    47,     0,     0,     0,    48,     0,     0,
    1383,    49,     0,     0,     0,     0,     0,     0,    50,  1475,
    1474,  1478,  1477,  1476,    52,     0,    53,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    54,     0,     0,
    1481,    56,     0,     0,    58,     0,     0,     0,     0,   174,
      59,  1506,    60,     0,     0,    61,     1,     4,     5,   269,
       0,   261,     0,     0,   263,     0,   271,   264,   268,   279,
     280,   265,   281,     0,   267,     0,   290,   291,   288,   287,
       0,     0,   310,     0,   295,   303,   306,   305,   304,   302,
     294,   299,   300,   301,   293,     0,     0,     0,     0,     0,
       0,   298,    10,     0,     0,     0,     0,     0,     0,     0,
       0,   321,     0,     0,     0,   329,     0,     0,     0,   340,
       0,   350,   333,     0,   352,   335,   354,   336,   365,   337,
       0,     0,   338,     0,   371,   339,     0,    94,    95,    96,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   378,     0,     0,     0,     0,     0,   176,   181,   175,
     177,   180,   179,   178,     0,     0,   395,    69,    70,    71,
      72,    73,    65,    66,    67,    74,    68,     0,   403,   405,
       0,   461,   457,   453,   454,   458,   455,   460,   406,   464,
       0,   407,   357,   470,   474,   469,   360,   359,   358,     0,
       0,   408,   481,   410,     0,   409,   489,     0,   488,   411,
     504,   507,   494,   510,   495,   496,   497,   499,     0,   501,
     502,   506,   174,   412,     0,     0,   413,     0,     0,   174,
     414,   519,   174,   517,   415,   520,   417,   174,   521,   416,
       0,   174,     0,   418,   539,     0,   537,   556,     0,     0,
       0,   543,   535,     0,   545,   561,   548,   420,   567,   568,
     421,   422,     0,     0,   597,   598,   599,   425,   594,   595,
     596,   426,     0,   530,     0,   427,    84,   527,     0,   428,
     429,   587,   587,   569,   570,   587,   587,   433,     0,   581,
     575,   580,     0,   576,   577,   578,   579,     0,   432,   593,
     434,   435,   589,   437,     0,   590,   591,   592,   439,   605,
     600,   601,   603,   441,   611,   620,   622,   624,   610,   613,
     614,   626,   443,     0,     0,   632,   630,     0,   447,   174,
     634,   641,     0,   642,   660,   643,   662,   663,   664,   648,
     665,   667,   666,   668,   652,   656,   673,     0,     0,     0,
     674,     0,   669,   657,    25,  1377,  1378,  1379,  1380,  1381,
       0,  1372,  1373,  1374,  1375,     0,     0,     0,   679,   678,
       0,     0,     0,     0,    29,   143,  1300,     0,  1292,  1296,
    1290,  1288,  1298,     0,  1294,     0,   158,   151,   150,   148,
     154,   155,   152,   156,   149,   159,   145,   147,   157,   146,
     153,   144,  1281,  1279,  1278,  1283,  1285,   696,     0,     0,
       0,     0,   689,     0,     0,   690,     0,   691,     0,     0,
       0,     0,     0,     0,     0,   692,     0,   855,     0,   693,
       0,   694,     0,     0,     0,   695,   195,     0,     0,   698,
       0,     0,   699,     0,   860,   859,   858,     0,   863,     0,
       0,     0,     0,  1041,     0,     0,     0,   867,   871,   873,
       0,  1083,     0,     0,     0,     0,   978,     0,     0,     0,
    1013,     0,     0,     0,     0,     0,     0,     0,  1015,     0,
       0,     0,    34,     0,  1315,  1317,   136,     0,  1316,     0,
    1308,  1302,  1309,   142,   139,   140,   138,   141,   137,  1303,
       0,  1306,  1307,  1371,    38,     0,     0,     0,     0,  1328,
    1329,     0,   174,     0,  1326,  1323,     0,     0,     0,   174,
    1346,  1349,  1347,  1348,  1340,  1341,  1342,  1343,     0,     0,
       0,    46,  1368,  1369,     0,  1388,  1390,  1389,  1385,  1386,
    1384,     0,     0,     0,     0,     0,     0,  1391,     0,  1395,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1392,  1406,     0,     0,     0,  1394,  1396,     0,
       0,     0,  1393,  1473,  1364,  1365,  1363,   242,     0,   253,
     238,     0,   255,   239,     0,   257,   240,  1361,  1362,  1360,
     241,   244,     0,     0,     0,   247,   243,   245,   246,     0,
       0,   237,     0,  1484,     0,     0,     0,  1489,  1502,     0,
       0,  1492,     0,     0,  1495,     0,     0,  1494,  1493,   182,
    1512,     0,  1511,  1507,   270,   266,     0,   275,     0,   272,
       0,   289,   292,   169,   172,   173,   171,   170,   307,   308,
     309,   297,   296,   312,   314,   313,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   342,
       0,     0,   334,   353,     0,     0,     0,   174,     0,     0,
       0,   372,   379,   100,    97,    98,    99,   174,   381,   380,
       0,     0,     0,     0,     0,     0,     0,   394,     0,   390,
     388,   387,   402,   456,     0,     0,   459,   465,   475,   476,
     471,   472,   477,   479,   478,   473,   361,   362,   468,   467,
     483,   482,     0,   487,   492,     0,   508,   509,   493,   511,
     500,   498,   503,   491,     0,     0,   174,   174,   182,   182,
     182,   174,     0,     0,   174,   557,   538,   549,     0,   540,
      84,   551,     0,   555,     0,   542,   544,   174,   562,     0,
       0,   547,     0,     0,   424,     0,   532,    88,    87,   526,
       0,   588,   572,   571,   573,   574,     0,     0,     0,     0,
    1097,  1194,  1099,  1098,     0,  1199,     0,  1177,     0,  1180,
       0,     0,  1201,  1203,     0,  1193,   431,   582,    84,   583,
     584,   585,     0,   602,   604,   621,   607,   623,   608,   625,
     609,   615,   618,   616,   612,   627,   606,     0,     0,   446,
     633,   629,   631,   182,   658,   670,   671,   672,   675,     0,
       0,     0,   688,   676,     0,     0,     0,  1282,  1280,  1284,
    1286,   697,     0,     0,     0,   195,   195,   189,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   192,   192,   189,     0,     0,   189,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   741,   765,     0,     0,
       0,   733,     0,     0,     0,     0,   195,   189,     0,     0,
     846,     0,     0,     0,   196,   197,   849,     0,     0,     0,
       0,   861,   862,   174,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   922,     0,
       0,     0,     0,     0,   944,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   966,     0,     0,   971,   972,     0,
       0,     0,   993,   995,   994,     0,   997,     0,     0,  1004,
    1006,  1007,     0,  1042,     0,     0,     0,     0,   865,   866,
    1091,  1089,  1094,  1093,  1092,  1090,  1095,     0,   870,     0,
       0,  1085,  1084,   874,     0,  1088,     0,   875,   876,   877,
     878,     0,     0,     0,     0,     0,   980,     0,     0,   981,
    1222,     0,  1225,  1221,     0,     0,     0,   982,  1014,   983,
    1240,  1245,  1242,  1248,  1241,  1239,  1246,  1243,  1237,  1244,
    1238,  1247,     0,     0,   988,     0,     0,     0,     0,   989,
    1257,  1261,  1262,     0,  1259,   990,     0,  1263,   991,  1011,
       0,     0,     0,  1016,  1017,  1018,  1310,   142,  1311,     0,
    1314,  1304,  1305,  1327,     0,     0,  1334,  1330,     0,     0,
       0,  1325,  1324,  1338,  1337,     0,     0,  1354,     0,     0,
    1350,     0,  1358,     0,     0,  1351,     0,  1387,   231,   231,
       0,     0,     0,   231,     0,  1420,     0,  1419,     0,     0,
       0,     0,  1407,     0,     0,     0,     0,  1411,     0,     0,
       0,  1418,     0,     0,     0,     0,     0,  1409,  1421,     0,
       0,     0,  1408,   231,   231,   231,  1398,  1397,  1399,     0,
     254,   256,   258,   248,     0,   251,   250,   249,     0,   259,
       0,     0,    63,     0,  1483,     0,  1490,   174,  1505,     0,
    1496,  1497,     0,  1499,  1500,     0,   183,   184,  1491,  1513,
    1514,     0,   262,     0,   276,     0,     0,     0,     0,   311,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     332,   331,     0,   341,   343,     0,     0,     0,     0,     0,
       0,   368,     0,   174,     0,     0,     0,     0,     0,   174,
       0,   393,     0,   392,   463,   462,     0,     0,     0,   505,
     174,     0,   182,   516,   514,   518,   522,     0,     0,     0,
     182,     0,   558,   541,     0,   552,   554,   185,     0,     0,
     423,     0,     0,    63,     0,   531,    86,    85,     0,     0,
    1112,     0,     0,     0,     0,     0,     0,  1124,     0,     0,
       0,  1174,     0,     0,     0,  1143,  1144,     0,     0,     0,
       0,     0,  1157,     0,  1163,  1164,  1166,  1168,     0,  1173,
    1185,  1186,  1187,     0,  1189,     0,  1195,  1197,  1198,  1196,
    1096,     0,  1176,     0,  1175,  1111,     0,     0,  1181,     0,
    1183,     0,  1182,  1204,  1184,  1191,     0,     0,     0,   619,
     617,   445,     0,     0,  1382,  1376,   686,   687,     0,   684,
     680,     0,   195,   195,   195,   703,   704,   191,   190,     0,
     195,   195,   195,     0,   711,   710,   709,   195,     0,   721,
     192,   195,   195,   195,   193,   194,   195,   195,     0,   195,
     195,     0,   192,     0,   734,     0,   740,     0,   739,   738,
     737,     0,     0,     0,   764,     0,   763,     0,   736,   735,
       0,     0,     0,     0,   192,   192,   189,     0,     0,   189,
       0,     0,     0,   195,   195,   838,     0,   195,   195,     0,
     847,   195,     0,     0,   195,     0,     0,   221,   222,   223,
     224,   225,   226,     0,    92,    93,    91,   884,     0,     0,
       0,     0,     0,  1035,  1033,  1028,     0,  1038,  1022,  1039,
    1025,  1037,  1031,  1020,  1034,  1023,  1021,  1040,  1036,     0,
       0,   898,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   932,
       0,     0,     0,     0,   943,   945,     0,     0,     0,   951,
     950,     0,     0,     0,   210,     0,     0,     0,   174,     0,
     962,     0,     0,     0,     0,   967,   968,   969,     0,     0,
       0,     0,   976,   992,   996,   998,  1001,  1000,     0,     0,
       0,  1005,   883,  1043,  1045,     0,  1044,   868,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1077,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   872,  1019,     0,     0,     0,     0,
     979,     0,   174,  1218,  1216,  1214,     0,     0,   174,  1220,
     984,     0,     0,     0,     0,  1256,     0,     0,  1264,  1009,
    1010,     0,  1012,  1312,  1313,  1333,  1335,  1332,  1331,  1322,
       0,     0,     0,  1355,     0,     0,  1359,  1370,   233,   234,
     235,   236,   232,  1401,  1400,     0,     0,     0,  1405,     0,
       0,     0,  1404,     0,     0,     0,  1403,  1402,   231,     0,
       0,     0,  1410,     0,     0,     0,  1417,     0,     0,     0,
    1416,     0,     0,     0,  1415,     0,     0,     0,  1414,     0,
       0,     0,     0,     0,  1431,     0,  1466,  1465,  1467,     0,
       0,     0,  1413,     0,     0,     0,  1412,  1426,  1425,  1427,
    1423,  1422,  1424,  1469,  1468,  1470,     0,   252,     0,     0,
    1485,  1487,  1488,     0,  1503,   174,  1498,  1501,     0,     0,
     174,     0,     0,     0,   273,     0,     0,     0,     0,   315,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   364,   363,     0,     0,   355,   366,   174,   369,
     373,     0,   384,   386,   385,   383,   174,   391,     0,     0,
       0,   182,   174,     0,     0,     0,     0,   536,   550,   560,
       0,   553,   187,   188,   186,   546,     0,   563,     0,     0,
     529,   534,    84,     0,     0,     0,     0,     0,     0,   174,
    1113,     0,     0,     0,  1118,     0,   174,     0,  1125,  1126,
    1127,     0,  1129,  1131,  1130,  1132,  1133,     0,     0,     0,
    1139,     0,  1145,  1146,     0,     0,     0,  1152,  1150,  1151,
       0,     0,     0,     0,  1158,  1159,     0,     0,  1162,  1165,
    1167,  1169,  1170,     0,     0,  1188,  1190,     0,  1110,  1100,
    1200,  1101,     0,     0,  1202,  1192,   586,     0,     0,   638,
     639,     0,   681,   685,     0,   700,   701,   702,   195,   706,
     707,   708,     0,     0,     0,   715,   716,   189,     0,     0,
       0,   842,     0,   195,   722,   723,   724,   725,   727,   192,
     730,   731,     0,   195,     0,     0,     0,   192,   192,   189,
       0,     0,     0,     0,     0,     0,     0,   192,   192,   189,
       0,     0,   189,     0,     0,     0,     0,   192,   192,   189,
       0,     0,     0,     0,   762,     0,   766,     0,     0,     0,
       0,     0,   192,   192,   189,     0,     0,   189,     0,     0,
       0,     0,     0,   192,   192,   189,     0,     0,   189,     0,
     192,   742,   743,   744,   745,   747,     0,   750,   751,     0,
     192,     0,     0,   836,   837,   195,   840,   841,   848,   850,
       0,   195,   844,     0,     0,   881,   174,   885,     0,     0,
       0,     0,     0,     0,     0,  1027,  1024,  1030,  1029,  1026,
    1032,     0,     0,     0,   198,   200,   209,   205,   202,   203,
     199,   201,   206,   204,   208,   207,     0,     0,     0,   174,
     905,   904,   906,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   977,   923,   924,   925,
       0,   929,   926,   928,     0,     0,   934,   933,   935,     0,
       0,     0,     0,     0,     0,     0,   174,   174,   949,   959,
     216,   212,   217,   211,   214,   213,   218,   215,   957,   958,
     174,     0,     0,   961,   963,   174,   174,     0,   970,   973,
     974,   174,   174,   999,  1003,   882,  1046,   869,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1078,  1205,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1076,     0,     0,
       0,     0,     0,   879,   880,   174,   182,  1219,     0,     0,
    1223,  1224,     0,     0,   986,     0,   174,     0,  1258,  1260,
    1008,     0,  1352,  1353,  1356,  1357,   231,   231,   231,   231,
     231,   231,   231,   231,   231,  1471,  1429,  1428,  1430,  1463,
    1462,  1464,  1460,  1459,  1461,  1454,  1453,  1455,  1451,  1450,
    1452,  1433,  1432,  1436,  1435,  1437,  1434,  1445,  1444,  1446,
    1442,  1441,  1443,     0,     0,  1480,     0,  1504,     0,   174,
       0,  1508,     0,     0,   277,     0,   274,     0,     0,     0,
       0,     0,   323,     0,     0,     0,     0,     0,     0,   330,
       0,     0,     0,   174,     0,   370,     0,     0,   376,   168,
     161,     0,   484,     0,   512,   182,   185,     0,     0,   525,
       0,   564,   565,     0,   528,     0,     0,     0,     0,     0,
       0,   174,  1114,   185,   185,   185,   174,  1119,   185,   182,
     185,   185,   174,  1134,   185,   185,   185,   174,  1140,   185,
     185,   174,     0,   174,   185,   174,   185,   185,   174,   185,
     174,     0,  1178,  1179,     0,     0,   637,     0,   705,   712,
     713,   714,     0,   718,   719,   720,   195,   726,   195,   192,
     732,   753,   754,   755,   756,   757,     0,   759,   760,   192,
     192,   816,   817,   818,   819,   821,     0,   824,   825,     0,
     192,   827,   828,   829,   830,   831,     0,   833,   834,   192,
       0,     0,     0,   192,   192,   189,     0,     0,     0,     0,
       0,     0,   192,   192,   189,     0,     0,     0,     0,     0,
       0,   192,   192,   189,     0,     0,     0,   192,   195,   195,
     195,   195,   195,     0,   195,   195,     0,   192,   192,   195,
     195,   195,   195,   195,     0,   195,   195,     0,   192,   746,
     192,     0,   752,     0,     0,   839,   195,   851,   195,     0,
     886,   185,     0,     0,   185,     0,     0,     0,   896,   185,
     899,   900,   901,   185,   903,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   927,   930,
     931,     0,   185,     0,     0,     0,   946,   947,     0,     0,
     182,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1249,  1075,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   174,     0,     0,    89,     0,
       0,  1086,  1087,   182,     0,     0,     0,  1226,   985,   987,
     182,   174,  1345,  1457,  1456,  1458,  1448,  1447,  1449,  1439,
    1438,  1440,  1472,     0,  1482,  1515,     0,     0,  1510,  1509,
     278,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     319,     0,     0,     0,     0,   356,   367,   374,   185,   485,
     490,   513,   515,     0,   523,   559,   174,     0,     0,     0,
       0,     0,     0,   174,  1107,  1115,  1117,  1116,  1120,  1121,
    1122,  1123,  1128,  1135,  1136,  1137,  1138,  1141,  1142,  1147,
     182,   185,   182,  1155,   182,  1156,  1160,   182,  1171,   182,
     174,     0,   174,     0,   636,     0,   717,   843,   728,   195,
     192,   761,   820,   192,     0,   826,   192,   835,   195,   195,
     195,   195,   195,     0,   195,   195,   192,   195,   195,   195,
     195,   195,     0,   195,   195,   192,   195,   195,   195,   195,
     195,     0,   195,   195,   192,   195,   776,   777,   778,   779,
     781,   192,   784,   785,     0,   195,   195,   805,   806,   807,
     808,   810,   192,   813,   814,     0,   195,   748,   192,   853,
     854,   852,   845,   174,   888,     0,   185,   890,     0,   174,
       0,   897,   902,   174,     0,   911,   912,   913,   914,   918,
     919,   915,   916,   917,     0,     0,   185,   938,     0,   174,
       0,     0,   952,     0,   185,     0,     0,   185,   185,     0,
    1002,     0,   219,   219,     0,     0,   219,     0,   219,  1205,
       0,     0,     0,     0,     0,     0,     0,     0,  1250,  1228,
       0,  1235,  1236,     0,   219,   219,     0,     0,     0,     0,
       0,  1205,     0,     0,     0,  1205,     0,  1079,     0,     0,
       0,  1205,    90,     0,   219,     0,  1252,   174,   174,     0,
     182,     0,   260,  1517,  1516,     0,     0,   282,     0,     0,
       0,     0,     0,   327,     0,     0,     0,     0,     0,   377,
     524,     0,   396,     0,  1103,     0,   227,     0,  1108,  1148,
    1149,  1153,  1154,  1161,  1172,  1109,   438,     0,   396,     0,
     729,   758,   822,   192,   832,   767,   768,   769,   770,   771,
     192,   773,   774,   195,   796,   797,   798,   799,   800,   192,
     802,   803,   195,   787,   788,   789,   790,   791,   192,   793,
     794,   195,   780,   195,   192,   786,   809,   195,   192,   815,
     749,     0,   185,   891,     0,     0,     0,     0,     0,   920,
     921,   936,     0,     0,     0,   948,   953,     0,   955,     0,
     964,   965,   956,   185,     0,   220,  1205,  1205,    89,     0,
    1205,     0,  1205,  1047,   174,     0,     0,     0,     0,     0,
       0,     0,  1227,     0,     0,  1205,  1205,    89,     0,     0,
       0,  1205,  1205,  1051,  1205,     0,     0,  1052,  1205,  1082,
    1080,  1081,  1056,  1205,  1205,  1252,  1268,     0,  1217,  1215,
    1254,     0,     0,     0,     0,   284,   317,   318,     0,     0,
       0,   316,   344,   345,     0,   396,   397,   399,   398,   449,
       0,     0,   228,   230,   229,  1105,  1106,   396,   451,     0,
     823,   195,   775,   195,   804,   195,   795,   782,   195,   811,
     195,     0,   887,   185,   185,     0,   185,     0,   185,   185,
       0,   954,   185,     0,  1205,  1062,  1058,  1205,     0,  1063,
       0,  1057,  1205,     0,  1230,     0,  1233,  1273,  1234,  1232,
    1229,     0,  1060,  1059,  1205,     0,     0,  1205,  1064,  1054,
    1050,  1205,   174,  1053,  1055,  1061,  1268,  1212,     0,     0,
    1253,  1266,  1255,  1344,     0,     0,   325,   326,   324,   357,
     360,   358,     0,     0,   450,  1102,   174,   452,   683,   772,
     801,   792,   783,   812,   185,   889,   895,     0,   910,   907,
     937,   942,     0,   960,     0,  1069,  1049,    89,     0,  1067,
       0,  1231,     0,  1048,    89,     0,  1065,  1068,     0,  1213,
    1270,  1272,     0,  1265,     0,     0,     0,     0,     0,     0,
     227,     0,   892,   174,   908,   939,   975,  1205,     0,  1274,
       0,  1205,     0,   185,  1271,  1267,   283,     0,     0,     0,
       0,     0,  1104,   864,   174,   893,   909,   174,   940,  1071,
       0,  1205,  1070,     0,     0,   285,   349,     0,   348,     0,
     894,   941,    89,  1072,    89,  1205,   347,   346,  1205,  1205,
    1066,  1074,  1073
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    59,  1726,   184,   166,  1119,  2941,  2942,   501,   502,
     503,   504,   167,   168,   169,   859,   762,   102,   998,   524,
    1488,  2035,  1649,  1666,  1246,  2256,  2308,  3056,  1723,  3125,
    1903,   397,   956,  1466,   940,   943,   946,   961,    69,   421,
     427,   431,   434,    75,   438,    82,   454,   450,   444,   461,
      92,   471,   103,  1512,   112,   479,   482,   485,   487,   560,
    1068,  2004,   489,   492,   495,   119,   511,   170,   172,  3119,
     188,   191,   236,  1114,  1169,   548,  1056,   551,   561,  1060,
    1065,   563,   565,  1071,   569,  1073,   583,  1078,  1080,   586,
     590,   594,   596,   599,   603,   639,   635,  1565,   617,  1099,
    1105,  1096,  1553,  1111,   620,   647,   658,  1122,   663,   668,
     660,   631,   627,   673,   682,  1164,  1630,  1156,  1158,  1160,
    1166,   688,  1171,   239,   690,  2111,   258,   693,   695,   699,
     704,   713,   276,  1640,   728,   303,   772,  1654,   777,   785,
    1231,  1674,  1226,  2174,  1686,  1684,  2176,  1227,  1676,  1678,
     791,   775,   802,   795,   799,   789,   305,   313,   315,   842,
    1319,  1749,  1308,  1854,  2339,  2357,  1323,  1327,  1317,  1146,
    1610,  1614,  1622,  1624,  2678,   321,  1336,  1339,  1347,  2918,
    2919,  2920,  2679,  3096,  3097,  1369,  1375,  1378,  3190,  3191,
    3187,  3188,  3240,  2921,  2922,   292,   330,   338,   346,   874,
     869,   351,   356,   358,   884,   891,  1410,  1415,   950,   937,
     363,   367,   332,   268,   264,   371,   898,   378,   932,   907,
     922,   923,  1452,  1447,  1922,  1437,  1944,  1916,  1956,  1952,
    1912,  1938,  1934,  1908,  1930,  1926,  1441,   927,   909,   384,
     385,   401,  1474,   404,   410,   974,   977,   971,   412,   415,
     982
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -3059
static const yytype_int16 yypact[] =
{
    5569,   119,   802,    37, -3059, -3059,   961,  -160,  1192,   521,
    1125,   619,   523,   198,    38,    43,  1205,   -24,  5793,    56,
    3886, -3059,    11,   -22,    97,   520,   263,   665,   545,   159,
     237,   505,   565,    17,   225,   486,   764,  1535,    14,   999,
     638,   548,   565, -3059,   132,   238,   134,     6, -3059,   679,
     674,  1329, -3059,   558, -3059,    50,  3996,   415,    57,   700,
      41,  1330,   394,   752,   844,    98,   856,   131,   122, -3059,
   -3059, -3059,   551,   203,   831, -3059,   464,    32,    38,    -2,
      72,   849, -3059,   943,   831, -3059, -3059,   831,   831,    64,
     967,   831, -3059, -3059,   831, -3059, -3059,   831, -3059, -3059,
   -3059, -3059, -3059, -3059,  -105,    54,   988,   971,  1005,  1025,
     167,   148, -3059,   831,  1648,   831,   831,  1438,   831, -3059,
   -3059, -3059,   834, -3059, -3059, -3059, -3059,  4802, -3059, -3059,
   -3059, -3059, -3059, -3059,   831, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059,  1484, -3059,   831,
   -3059,  1068, -3059, -3059,    38,    38,    38,    38,    38,    38,
      38,    38,    38,    38, -3059, -3059, -3059, -3059, -3059,   947,
    1111, -3059,  1055,  1615,    13,   212,   816,   958,  1325,  4232,
     668,  4856,  4768,  1119,  4802,  3199, -3059,  1121,  -145,  1091,
    1172,  1089,   248,   250,  1060,   615,  1183,    60,   565,  1248,
   -3059,   876,  1139, -3059,   955,   904,   302, -3059,   208, -3059,
    1244, -3059,   507,  1123,   712, -3059, -3059,  5225, -3059, -3059,
   -3059,  1176,  1165,  1237, -3059, -3059, -3059, -3059,  1157, -3059,
   -3059, -3059, -3059,   534, -3059, -3059,  5225,  4368, -3059,  1280,
   -3059,    33,  5225,  1285, -3059,    59,  5225,  1295, -3059,    76,
   -3059,  1296,  1304,   115, -3059,   831, -3059,  1306,  1704,  2800,
   -3059,  1311, -3059, -3059, -3059, -3059,  1347, -3059, -3059,   831,
   -3059,    38, -3059,  1354,    62,   556,  1359,    51,   976,  1362,
      34,    91,   588, -3059, -3059, -3059,  1350,  1367,    38,    38,
     831,   831, -3059, -3059,  1369, -3059, -3059, -3059, -3059, -3059,
   -3059,  2983,  1316,  2800, -3059,  1373,   318,   831,  5225,   831,
   -3059,  5225, -3059,  1382, -3059, -3059, -3059, -3059, -3059,   831,
    1440,    38,  3026,   831,  1484,   831, -3059,  1400, -3059,  4993,
   -3059, -3059,   760,  1421,  1434,   831, -3059,  1444, -3059, -3059,
      -7, -3059, -3059, -3059,  1457,  5225,  1467, -3059,  1560,   831,
    1380, -3059,  1447,  1340,  2008,   179,  1470,   513, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059,  1485, -3059,   618,    88,   129,
     217,   583,   831,   383,  1492,   831,    45, -3059,   831,   267,
    1496, -3059,   831,   831, -3059,   158,    29,    47,  1501,  1484,
   -3059, -3059, -3059,   691,   831, -3059, -3059, -3059, -3059, -3059,
     831, -3059,  1508,  1511, -3059,   831,  1563, -3059, -3059, -3059,
   -3059, -3059, -3059,   831, -3059,    38, -3059,   831, -3059, -3059,
     774,   774, -3059,  1516, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059,  1299,   831,   831,  1526,  1528,
    1532, -3059, -3059,   831,   831,   831,   831,   831,   831,  1542,
     831, -3059,  1549,   831,   831, -3059,  1551,  1555,  1561, -3059,
    1567, -3059, -3059,  1584,  1591, -3059,  1196, -3059,  1518, -3059,
    5225,  1397, -3059,  1173, -3059, -3059,   831, -3059, -3059, -3059,
     831,  1589,  1601,  1601,  5225,   831,   831,   831,   831,   831,
     831, -3059,   831,  4802,  1648,   831,   831, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059,  1648,   831, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059,  1618, -3059, -3059,
    1318,    15, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
    1211, -3059,   827, -3059, -3059, -3059,  1443, -3059,   853,   606,
     606, -3059, -3059, -3059,  1635, -3059, -3059,  1637, -3059, -3059,
      82,   355, -3059,  1451, -3059, -3059, -3059, -3059,  1472, -3059,
    1659, -3059,  1484, -3059,   831,   831, -3059,  5225,  5225,  1484,
   -3059, -3059,  1484, -3059, -3059, -3059, -3059,  1484, -3059, -3059,
    5225,  1484,   831, -3059, -3059,  5225, -3059,  1667,   597,  1464,
      22, -3059, -3059,  1466,  5225,   112, -3059, -3059, -3059, -3059,
   -3059, -3059,  1690,  1699, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059,  1703, -3059,  1483, -3059,    -9, -3059,   831, -3059,
   -3059,  1708,  1708, -3059, -3059,  1708,  1708, -3059,  1130, -3059,
    1711, -3059,  1491,  1718,  1726, -3059, -3059,  1729, -3059, -3059,
   -3059, -3059, -3059, -3059,   507, -3059, -3059, -3059, -3059, -3059,
   -3059,  1547,  1548, -3059, -3059,  1672,  1679,  1686, -3059, -3059,
      68,  1510, -3059,   831,  1767,  1512, -3059,  4993, -3059,  1484,
   -3059, -3059,  1770, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059,  5225,  5225,  5225,
   -3059,  5225, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
    1773, -3059, -3059, -3059, -3059,  1776,  1777,    38, -3059, -3059,
    1779,  1780,  1559,   831, -3059,  2800, -3059,  1781, -3059, -3059,
   -3059, -3059, -3059,   831, -3059,    38, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059,  1784,   281,  1695,
    1696,  1700, -3059,  1788,  4993, -3059,  1791, -3059,   627,  1702,
     614,   644,  4886,   658,  1793, -3059,  1795, -3059,  1796, -3059,
     268, -3059,  1797,  4993,  1801, -3059,   951,  4993,  1803, -3059,
    1804,  4993, -3059,  1806, -3059, -3059, -3059,   831, -3059,  4993,
    4737,  1876,  1490,  1108,  1808,   871,  1697, -3059, -3059, -3059,
    1811,   188,   879,  1815,  1816,   107,   831,   925,   522,   649,
    5225,    38,  1935,  1022,   151,   469,   314,    26, -3059,  1807,
    1809,  1820, -3059,  1822, -3059, -3059,  1315,   831, -3059,    38,
   -3059, -3059, -3059,   831, -3059, -3059, -3059, -3059, -3059, -3059,
     831, -3059, -3059, -3059, -3059,   831,   831,   831,   831, -3059,
   -3059,   831,  1484,   831, -3059,   831,  1648,   831,  1826,  1484,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,  1830,   957,
     983, -3059, -3059, -3059,  1837, -3059, -3059, -3059, -3059,  1714,
   -3059,  1845,  1847,  1762,  1764,  1765,  1854, -3059,  1856, -3059,
    1857,  1771,  1860,  1009,  1012,   532,   481,   541,  1041,   598,
    1866,   630, -3059, -3059,  1867,  1871,  1875, -3059, -3059,  1877,
    1878,  1881, -3059,  1882, -3059, -3059, -3059, -3059,  1885, -3059,
   -3059,  1889, -3059, -3059,  1918, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059,   831,   287,   831, -3059, -3059, -3059, -3059,   831,
     831, -3059,   831,   831,  1450,   831,   831, -3059,  4993,  1810,
    1883, -3059,  1564,  1920, -3059,  1663,  1922, -3059, -3059,   -34,
     831,   831, -3059,  1870, -3059, -3059,  1923,  1596,   831,  1919,
     206, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059,  1925,  1927,   831,   831,
     831,   831,   831,  1928,   831,  1929,   831,  1448,  1930,  1936,
     799,  1937, -3059, -3059,    38,  1939,  1940,  1484,  1942,  5225,
    1941, -3059, -3059, -3059, -3059, -3059, -3059,  1484, -3059, -3059,
     831,   831,   831,  5225,   831,  1648,   831, -3059,   831, -3059,
   -3059, -3059, -3059, -3059,  1944,  1945, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
     668, -3059,   831, -3059, -3059,  1947, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059,  5225,   831,  1484,  1484,   -34,   -34,
     -34,  1484,  1648,   831,  1484, -3059, -3059, -3059,   831, -3059,
      -9,  1746,  1949, -3059,  1948, -3059, -3059,  1484, -3059,  1778,
    1782, -3059,  1951,  1953, -3059,  1955,  1681,  1921,  1926, -3059,
     831, -3059, -3059, -3059, -3059, -3059,  4128,   605,  1640,   898,
   -3059, -3059, -3059, -3059,   831,   262,  1403, -3059,  1670, -3059,
    1935,  1673,   566,  1638,   596, -3059, -3059, -3059,    -9, -3059,
   -3059, -3059,   831, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059,  1649, -3059, -3059, -3059, -3059,   831,  1969, -3059,
   -3059, -3059, -3059,   -34, -3059, -3059, -3059, -3059, -3059,  1973,
    1982,  4934, -3059, -3059,  1988,  1989,   831, -3059, -3059, -3059,
   -3059, -3059,  1992,  1993,  1995,   379,   379,   -78,  1999,  2002,
    2004,  2009,  2009,  2009,  2010,  2012,  1706,  1707,  2018,  2019,
    2020,   108,   108,   -78,  2003,  2022,   -78,  2023,  2024,  2025,
    2027,  2025,  2027,  5139,  2029,  2033, -3059, -3059,  2025,  2027,
     755, -3059,  2035,  2036,  2041,  2042,   379,   -78,  2044,  2045,
   -3059,  2047,  2048,  2050, -3059, -3059, -3059,  2054,  2051,  2055,
    2056, -3059, -3059,  1484,  1161,  1732,  1790,  1792,  1802,  1952,
    1241,  1805,  2058,   491,    -1,  1954,  1519,  2067,  1683,  2032,
    1812,  1813,  1956,  2073,  1836,   680,   155,   408,   -83,  5225,
    1935,  2039,   907,  1814,  1840,  2079,    52, -3059, -3059,   894,
    2081,  2085, -3059, -3059, -3059,  2086,  1843,   219,  1935,  1849,
   -3059, -3059,  2034, -3059,    38,  2089,  2092,   831, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059,     0, -3059,  3663,
    2093, -3059, -3059, -3059,   831, -3059,   831, -3059, -3059, -3059,
   -3059,   831,   831,   831,   871,  5225, -3059,  2097,  1682, -3059,
   -3059,   831, -3059, -3059,   831,  5225,   831, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059,    38,   831, -3059,   831,   871,  2099,  2101, -3059,
   -3059, -3059, -3059,   831,   831, -3059,    38, -3059, -3059, -3059,
     809,  2102,  2103, -3059, -3059, -3059, -3059,   831, -3059,   831,
   -3059, -3059, -3059, -3059,   831,   831, -3059, -3059,  1648,   831,
     831, -3059, -3059, -3059, -3059,  2094,   831, -3059,   831,  1987,
   -3059,   831, -3059,   831,  1990, -3059,  2109, -3059,  1533,  1533,
     639,   666,   676,  1533,  2112, -3059,   857, -3059,   884,   902,
     921,   922, -3059,  2113,  2114,   927,  2116, -3059,  2117,  2118,
    2120, -3059,   954,   981,  2121,  2122,  2125, -3059, -3059,  2127,
    2128,  2126, -3059,  1533,  1533,  1533, -3059, -3059, -3059,   831,
   -3059, -3059, -3059, -3059,   831, -3059, -3059, -3059,   831, -3059,
     831,   831,   118,  5225, -3059,   831, -3059,  1484, -3059,  4993,
   -3059, -3059,  2129, -3059, -3059,  2130, -3059, -3059, -3059, -3059,
    2110,  3026, -3059,   831,  2132,   831,   831,   831,  1349, -3059,
    2134,   831,   831,  2135,   831,   831,  2131,   831,  2140,   831,
   -3059, -3059,  1448, -3059, -3059,  2142,  2143,   -13,  2144,    38,
      38, -3059,  5225,  1484,  2136,   831,  2147,  2148,  2149,  1484,
    5225, -3059,   831, -3059, -3059, -3059,   831,   831,   831, -3059,
    1484,  5225,   -34, -3059, -3059, -3059, -3059,  1648,   831,  2150,
     -34,   831,   602, -3059,  2151, -3059, -3059,   813,  1832,   831,
   -3059,   831,  2154,  2155,   831, -3059, -3059, -3059,  2156,  1387,
    4802,  1850,  1884,  1887,    48,  5225,  1888, -3059,   601,    35,
     191, -3059,  1894,  1895,   213, -3059, -3059,   790,  1972,   514,
    1910,   892,  1935,   891, -3059,  2168,  1890, -3059,  1084, -3059,
   -3059, -3059, -3059,  1935,  1934,     9, -3059, -3059, -3059, -3059,
   -3059,   831, -3059,   831, -3059, -3059,   831,   831, -3059,   831,
   -3059,   831, -3059, -3059, -3059, -3059,  1957,  2170,   831, -3059,
   -3059, -3059,   831,   457, -3059, -3059, -3059, -3059,  2173,  2175,
   -3059,   831,   379,   379,   379, -3059, -3059, -3059, -3059,  2176,
     379,   379,   379,   708, -3059, -3059, -3059,   379,  2179, -3059,
     108,   379,   379,   379, -3059, -3059,   379,   379,  2181,   379,
     379,  2183,   108,   952, -3059,   777, -3059,   956, -3059, -3059,
   -3059,  2184,  2185,  2186, -3059,   962, -3059,  1020, -3059, -3059,
    1908,  2218,  2220,  2225,   108,   108,   -78,  2227,  2228,   -78,
    2230,  2229,  2232,   379,   379, -3059,  2233,   379,   379,  2236,
   -3059,   379,  2237,  2240,   379,  2241,  2244, -3059, -3059, -3059,
   -3059, -3059, -3059,    38, -3059, -3059, -3059,  4802,  1580,   831,
    1645,  1671,   -37, -3059, -3059, -3059,   -12, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,  2246,
     831, -3059,    38,  1692,  2248,   831,  5225,    38,    38,  2249,
    1694,  1913,  1963,   269,   292,  1967,   298,  1898,  1899,  2253,
    2254,  2255,  2256,  1241,  2257,  2267,  2269,  1917,  1924,  1698,
    2271,   831,  1676,  1763, -3059, -3059,    38,  1692,  5225, -3059,
   -3059,  5225,   831,  2272,   121,  2274,  5225,   831,  1484,    38,
   -3059,  2275,  5225,  5225,   831, -3059, -3059, -3059,    38,    38,
    1692,  5225, -3059, -3059, -3059, -3059, -3059, -3059,  5225,   831,
      38, -3059,  2277, -3059, -3059,   831, -3059, -3059,  2278,   831,
    2015,   164,   831,  2028,   831,   265,   831,  2280,   831,  2030,
    2037,   831,   831,   831,  2038,   831,  1386,   831,   831,  1430,
      94,   831,   831,  2040, -3059, -3059,   831,   831,   831,   831,
   -3059,  5225,  1484,  2288,  2281,  2290,   831,   831,  1484, -3059,
     831,   831,   831,  5225,   871, -3059,   831,   831, -3059, -3059,
   -3059,  2291, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
    2293,   831,   831, -3059,   831,   831, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059,  2295,  2297,  2299, -3059,  2300,
    2301,  2306, -3059,  2307,  2310,  2312, -3059, -3059,  1533,  2313,
    2315,  2317, -3059,  2319,  2330,  2318, -3059,  2340,  2344,  2348,
   -3059,  2349,  2353,  2355, -3059,  2356,  2357,  2359, -3059,  2360,
    2362,  2363,  2366,  2368, -3059,  2369, -3059, -3059, -3059,  2370,
    2371,  2373, -3059,  2374,  2375,  2377, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059,   831, -3059,   831,   831,
   -3059, -3059, -3059,   831, -3059,  1484, -3059, -3059,  3026,   831,
    1484,   831,   831,   831, -3059,   831,   831,  2378,   831, -3059,
     831,   831,  2380,   831,   831,  2381,   831,  2384,   831,  1448,
    2386,  2387, -3059, -3059,  2388,  5225, -3059,  2391,  1484, -3059,
    2392,   831, -3059, -3059, -3059, -3059,  1484, -3059,   829,   831,
     829,   -34,  1484,  5225,   831,   831,  2393, -3059, -3059, -3059,
     831, -3059, -3059, -3059, -3059, -3059,  5225, -3059,  5225,   831,
   -3059, -3059,    -9,  2394,  2397,  2398,  2399,  2401,  5174,  1484,
   -3059,  5225,  5225,  5225,  4802,  5225,  1484,  5225, -3059, -3059,
   -3059,  5225, -3059, -3059, -3059, -3059,  4802,  5225,  5225,  5225,
    4802,  5225, -3059, -3059,  5225,  5225,   831, -3059, -3059, -3059,
    5225,  5225,  5225,  5225, -3059, -3059,  5225,  5225, -3059, -3059,
   -3059, -3059, -3059,  5225,  5225, -3059, -3059,  2177, -3059, -3059,
   -3059, -3059,   831,   831, -3059, -3059, -3059,  2403,   831, -3059,
   -3059,  2405, -3059, -3059,   831, -3059, -3059, -3059,   379, -3059,
   -3059, -3059,  2406,  2407,  2408, -3059, -3059,   -78,  2404,  2411,
    2412, -3059,  2413,   379, -3059, -3059, -3059, -3059, -3059,   108,
   -3059, -3059,  2415,   379,  2417,  2419,  2421,   108,   108,   -78,
    2416,  2424,  2426,  1983,  2428,  2429,  2430,   108,   108,   -78,
    2432,  2435,   -78,  2437,  2439,  2441,  2442,   108,   108,   -78,
    2444,  2445,  2446,  1199, -3059,  1266, -3059,  1289,  2005,  2448,
    2449,  2450,   108,   108,   -78,  2453,  2455,   -78,  2456,  2062,
    2457,  2458,  2460,   108,   108,   -78,  2462,  2465,   -78,  2466,
     108, -3059, -3059, -3059, -3059, -3059,  2469, -3059, -3059,  2470,
     108,  2471,  2472, -3059, -3059,   379, -3059, -3059, -3059, -3059,
    2473,   379, -3059,  2474,  2475, -3059,  1484, -3059,  5225,   831,
     831,  5225,   831,  2476,  1732, -3059, -3059, -3059, -3059, -3059,
   -3059,  2477,  5225,    38, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059,  1692,  2478,  5225,  1484,
   -3059, -3059, -3059,  2479,  1732,   831,   831,   831,   831,   831,
     831,   831,   831,   831,  2481,  2482, -3059, -3059, -3059, -3059,
    2483, -3059, -3059, -3059,  2485,  2486, -3059, -3059, -3059,   831,
    5225,   831,  2487,  1732,    38,  1692,  1484,  1484, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
    1484,   831,  1648, -3059, -3059,  1484,  1484,   831, -3059, -3059,
   -3059,  1484,  1484, -3059, -3059, -3059, -3059, -3059,   831,   831,
     831,   831,   831,   831,   831,   831,   831,   831, -3059, -3059,
     831,   831,   831,   831,   831,   831,   831,   831,  1958,   831,
     831,   831,  2007,   831,  2390,  2488,   831, -3059,   831,   831,
     831,  2491,  2494, -3059, -3059,  1484,   -34, -3059,  2496,  2500,
   -3059, -3059,  1648,   831, -3059,  2495,  1484,  5225, -3059, -3059,
   -3059,  2502, -3059, -3059, -3059, -3059,  1533,  1533,  1533,  1533,
    1533,  1533,  1533,  1533,  1533, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059,  1732,   831, -3059,   831, -3059,   831,  1484,
     831, -3059,  1648,   831, -3059,   831, -3059,  2367,  2505,  2508,
     831,   831, -3059,   831,   831,  2510,   831,  2512,   831, -3059,
    2513,  2514,  2516,  1484,  2517, -3059,  2518,  5225, -3059, -3059,
   -3059,   831, -3059,   831, -3059,   -34,   813,   831,  2519, -3059,
     831, -3059, -3059,  4802, -3059,  2520,  2521,  2522,  2523,  2524,
    5225,  1484, -3059,   813,   813,   813,  1484, -3059,   813,   -34,
     813,   813,  1484, -3059,   813,   813,   813,  1484, -3059,   813,
     813,  1484,  5225,  1484,   813,  1484,   813,   813,  1484,   813,
    1484,  5225, -3059, -3059,  2527,  4802,  2528,   831, -3059, -3059,
   -3059, -3059,  2530, -3059, -3059, -3059,   379, -3059,   379,   108,
   -3059, -3059, -3059, -3059, -3059, -3059,  2531, -3059, -3059,   108,
     108, -3059, -3059, -3059, -3059, -3059,  2532, -3059, -3059,  2534,
     108, -3059, -3059, -3059, -3059, -3059,  2535, -3059, -3059,   108,
    2536,  2537,  2539,   108,   108,   -78,  2541,  2542,  2543,  2544,
    2545,  2546,   108,   108,   -78,  2548,  2549,  2551,  2552,  2553,
    2554,   108,   108,   -78,  2550,  2556,  2557,   108,   379,   379,
     379,   379,   379,  2559,   379,   379,  2561,   108,   108,   379,
     379,   379,   379,   379,  2562,   379,   379,  2563,   108, -3059,
     108,  2565, -3059,  2566,  2567, -3059,   379, -3059,   379,  4993,
   -3059,   813,  2568,  5225,   813,   831,  5225,  2569, -3059,   813,
   -3059, -3059, -3059,   813, -3059,  5225,  2570,   831,   831,   831,
     831,   831,   831,   831,   831,   831,   831,   831, -3059, -3059,
   -3059,  5225,   813,   831,  5225,  2572, -3059, -3059,  1648,  1648,
     -34,  5225,  1648,  1648,  5225,  5225,  1648,  1648,   831,   831,
     831,   831,   831,   831,  1732,   831,   831,   831,  2396, -3059,
    1732,   831,   831,   831,   831,  1732,   831,   831,  2573,   831,
     831,   831,  2574,   831,   831,  1484,   831,  2014,  1732,   831,
     831, -3059, -3059,   -34,    38,  5225,  5225, -3059, -3059, -3059,
     -34,  1484,  2577, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059,   831, -3059, -3059,  1648,   831, -3059, -3059,
   -3059,  1372,  2578,  2579,  2581,  2582,   831,   831,  2583,   831,
   -3059,  2584,  2585,  2586,   829, -3059, -3059, -3059,   813, -3059,
   -3059, -3059, -3059,  2587, -3059, -3059,  1484,  2589,  2590,  2592,
    2594,  5225,  2595,  1484, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
     -34,   813,   -34, -3059,   -34, -3059, -3059,   -34, -3059,   -34,
    1484,  2597,  1484,  2593, -3059,   831, -3059, -3059, -3059,   379,
     108, -3059, -3059,   108,  2599, -3059,   108, -3059,   379,   379,
     379,   379,   379,  2600,   379,   379,   108,   379,   379,   379,
     379,   379,  2601,   379,   379,   108,   379,   379,   379,   379,
     379,  2602,   379,   379,   108,   379, -3059, -3059, -3059, -3059,
   -3059,   108, -3059, -3059,  2603,   379,   379, -3059, -3059, -3059,
   -3059, -3059,   108, -3059, -3059,  2604,   379, -3059,   108, -3059,
   -3059, -3059, -3059,  1484, -3059,  5225,   813, -3059,  2605,  1484,
     831, -3059, -3059,  1484,   831, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059,   831,   831,   813, -3059,  2607,  1484,
     831,  1648, -3059,    23,   813,   831,  1648,   813,   813,  5225,
   -3059,   831,  2608,  2608,   831,   831,  2608,  1732,  2608, -3059,
    5225,  1978,  1981,  1994,  1997,  2046,  2066,  2083,  2396, -3059,
    2087, -3059, -3059,  1732,  2608,  2608,   831,   831,  1732,  1737,
     831, -3059,   831,   831,   831, -3059,   831, -3059,  1648,   831,
    2609, -3059, -3059,   831,  2608,    38,    30,  1484,  1484,    38,
     -34,  2611, -3059, -3059, -3059,  2612,   831, -3059,  2613,  2615,
    2619,  2620,  2621, -3059,  2622,  2623,  2624,  2627,   831, -3059,
   -3059,  2644,    39,  5225, -3059,  2646,   116,  5225, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059,  2645,    39,   831,
   -3059, -3059, -3059,   108, -3059, -3059, -3059, -3059, -3059, -3059,
     108, -3059, -3059,   379, -3059, -3059, -3059, -3059, -3059,   108,
   -3059, -3059,   379, -3059, -3059, -3059, -3059, -3059,   108, -3059,
   -3059,   379, -3059,   379,   108, -3059, -3059,   379,   108, -3059,
   -3059,   831,   813, -3059,  5225,  5225,   831,  5225,   831, -3059,
   -3059, -3059,  5225,  5225,   831, -3059, -3059,  2648, -3059,  5225,
   -3059, -3059, -3059,   813,  2650, -3059, -3059, -3059,  1732,   831,
   -3059,  2653, -3059, -3059,  1484,  1241,  2656,  2654,  2657,  2666,
    2670,  2672, -3059,    38,  2673, -3059, -3059,  1732,   831,  2681,
    2684, -3059, -3059, -3059, -3059,   831,  5225, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059,    30,  2194,  1935, -3059, -3059,
   -3059,    38,  2688,  2689,  2693, -3059, -3059, -3059,  2695,  2696,
    2697, -3059, -3059, -3059,   192,    39, -3059, -3059, -3059, -3059,
    2698,  5225, -3059, -3059, -3059, -3059, -3059,    39, -3059,  2699,
   -3059,   379, -3059,   379, -3059,   379, -3059, -3059,   379, -3059,
     379,  4993, -3059,   813,   813,   831,   813,  2700,   813,   813,
     831, -3059,   813,   831, -3059, -3059, -3059, -3059,  2701, -3059,
     831, -3059, -3059,  2702, -3059,  2704, -3059, -3059, -3059, -3059,
   -3059,   831, -3059, -3059, -3059,  2705,   831, -3059, -3059, -3059,
   -3059, -3059,  1484, -3059, -3059, -3059,  2194, -3059,  2203,  2157,
    1935, -3059, -3059, -3059,  2706,  2707, -3059, -3059, -3059, -3059,
   -3059, -3059,  1106,  1106, -3059, -3059,  1484, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059,   813, -3059, -3059,  2710, -3059,  4802,
   -3059, -3059,  2711, -3059,  1732, -3059, -3059,  1732,   831, -3059,
    2712, -3059,   831, -3059,  1732,   831, -3059, -3059,  5225, -3059,
    2203, -3059,    38, -3059,  2713,  2714,   831,   831,   831,   831,
     116,  2716,  4802,  1484, -3059,  4802, -3059, -3059,   831, -3059,
    2718, -3059,   831,   813, -3059, -3059, -3059,  2721,  2724,   831,
    2725,   831, -3059, -3059,  1484, -3059, -3059,  1484, -3059, -3059,
    2727, -3059, -3059,  2728,  2730, -3059, -3059,  2732, -3059,  2733,
   -3059, -3059,  1732, -3059,  1732, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -3059, -3059,    -3, -3059,   358, -1098, -1603, -1235,  1915, -3059,
    1246,  -419,  1800,   -39,   -21,  1701,  -314, -2006,  2141,  2211,
   -1066,  1140, -1096,   938,  1307, -1781, -3059, -1291, -3059,  -673,
   -1268, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -1508, -3059, -3059, -3059, -3059, -3059,  -523,
    -557, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -2888,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059,   702, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059,   552, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,  -530,   -63,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -1772, -3059, -3059, -3059, -3059, -3059, -3059,  -817, -3059,
   -3059, -3059, -3059, -3059, -3059,    40, -3059, -3059, -3059, -3059,
    -324,  -825, -1835,  -482, -3059, -3059, -3059, -3059, -3059,  -574,
    -480, -3059, -3059, -3058, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059,  1824, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059, -3059,
   -3059
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1487
static const yytype_int16 yytable[] =
{
      74,  2280,  1552,  1069,  1999,  1827,  2295,  1362,   118,   850,
    1335,  1338,  2461,   187,  2463,   120,   345,   409,   120,   347,
    1727,   322,  1544,  1545,  1546,  2097,  1101,  1757,  3046,  2320,
   -1251,  1379,   372,   972,   343,    70,    71,  2002,   715,   792,
      70,    71,   120,   370,   261,   120,   417,   120,    70,    71,
    1627,   975,   403,    70,    71,   414,   778,  1807,   420,   480,
      70,    71,   426,  2063,   721,   433,   323,   768,   466,  2054,
     437,   439,  1486,  3116,   449,    70,    71,   456,   460,  2235,
     726,   463,   360,   259,   464,   465,  1161,   324,   473,   325,
     174,   474,   120,   175,   475,  1047,   796,    70,    71,  2354,
    3128,    70,    71,   618,  2238,  1050,   515,  1633,  1647,   641,
     496,   500,   505,   506,   510,   512,  1108,  1668, -1486,   731,
    1671,   476,  1971,  1330,  1664,    70,    71,   176,  1054,   373,
    3241,   516,   642,   120,  1380,   177,   361,    70,    71,   189,
    1117,  1706,  1381,   125,   549,   374,   125,   237,  2300,   643,
    3122,  1904,   493,   452,  1758,  1917,  1366,   190,    70,    71,
     938,   889,   968,   265,   238,   429,   525,    70,    71,    83,
     125,  1074,   490,   125,  2301,   125,   477,  2302,  1796,   585,
     779,   593,  3264,   598,   602,  1963,  1964,  1965,  2236,  2303,
    2064,    60,   559,  1789,   638,    70,    71,   584,  1797,   453,
     491,   941,   362,   178,  1321,   716,    70,    71,   619,  1102,
    1497,   683,  2066,  2239,  2304,    70,    71,  1498,   494,   478,
     125,   120,    70,    71,   780,   781,   326,  3204,  1648,   669,
    1055,   722,  2305,   171,  2070,   769,   770,   467,   468,  3207,
     550,   120,   306,   128,   375,   924,   128,   445,   732,  2237,
     644,  3117,   129,   130,   793,   129,   130,  1816,   648,  1109,
     432,   125,   376,   179,    72,    70,    71,  1487,    70,    71,
     128,   782,   733,   128,  2240,   128,  1118,  2306,   277,   129,
     130,  1234,   129,   130,   129,   130,   765,   469,  1665,   944,
    2267,   120,   890,   327,  1192,  1193,   180,   727,   181,   455,
    2003,  1103,  1162,  1790,   364,   262,   959,   807,   808,   307,
     879,   797,   925,  2269,   624,  1618,   628,   481,   120,  2272,
     128,   873,   852,  2055,   860,   717,   862,   182,  3123,   129,
     130,   963,   263,   308,  1235,   783,   865,   868,  1808,   871,
     875,   436,   877,  1759,   328,   794,   771,  1194,   470,   125,
    1331,   723,   887,  1828,   133,   329,   368,   133,   670, -1251,
     973,   128,   784,   348,  3118,   897,   899,  1817,   665,   125,
     129,   130,   173,   185,   349,  1382,  3047,    73,   976,  2065,
     260,   133,  1104,   446,   133,   718,   133,   120,   312,   951,
     402,  1163,   958,   960,   309,   962,   350,   413,   645,   966,
     967,   952,   798,   183,   377,   163,  1075,  3199,   163,  2098,
     981,   983,   164,   165,   646,   164,   165,   984,   418,   125,
     969,  1187,   987,   989,   266,  2330,   304,   552,   447,   448,
     990,   133,   163,   553,   992,   163,   451,   163,   425,   164,
     165,  3124,   164,   165,   164,   165,   125,  2355,  1332,   128,
    1367,   267,  1110,  1002,  1003,  1799,   430,  1401,   129,   130,
    1007,  1008,  1009,  1010,  1011,  1012,  2067,  1014,   440,   128,
    1016,  1017,   133,  1820,   369,  2631,  2023,  2109,   129,   130,
     554,  1368,   163,   671,  2027,  1370,  1236,  1322,  2071,   164,
     165,  2449,  1046,  1032,   926,  1791,  2234,  1033,   970,  1195,
    1196,  1612,  1038,  1039,  1040,  1041,  1042,  1043,   555,  1044,
     314,   500,  1048,  1049,  2657,   125,   672,  1861,  1752,   128,
     853,   500,  1051,   163,  2307,  2264,  2335,   120,   129,   130,
     164,   165,   527,   528,   529,   530,   531,   532,   533,   534,
     535,   536,   121,  3200,  2268,   854,   128,  1433,  2293,  1873,
     293,    93,   331,   855,   856,   129,   130,  1244,   333,  1818,
     133,   773,   398,   556,  1793,   365,   122,  2270,   123,    70,
      71,   294,  1237,  2273,   295,   625,  1076,   629,   964,   929,
     133,  1084,  1085,  1238,   123,  1197,   310,  1098,   557,  3201,
    1245,  1310,   366,   800,   857,   947,  1198,  1199,   910,  1093,
    2206,  1097,   626,  2209,   630,  1371,  2029,  1438,   557,   558,
    1464,   163,  1625,  1753,  1434,   128,   269,   953,   164,   165,
     636,  1239,    70,    71,   129,   130,  1531,   316,  2058,   666,
     133,   163,  1207,   124,  1200,  1120,   311,  1311,   164,   165,
    1208,  1209,   357,  1152,   359,  1376,   930,   270,  1172,   766,
    2395,  1077,    70,    71,   934,   125,   667,   133,   123,  1435,
    1372,  1337,   113,   123,  1444,   912,   805,   806,   296,   278,
    2077,    70,    71,  1548,  1439,    94,   123,  1600,   386,  1754,
    1167,   163,   411,   114,   297,   441,   637,  1340,   164,   165,
      95,  1679,  1341,  1210,    70,    71,  1449,   399,  1688,   870,
     416,   126,   700,  1626,   422,  1905,   954,  1786,   163,  1219,
    1794,   317,  1373,   858,   279,   164,   165,   280,  1795,    96,
     948,  2122,  2123,  2059,    97,   298,   133,   685,  2110,   123,
    1186,  1445,  1909,   271,   379,  1205,   935,   281,  2968,  1221,
    1189,   115,  1913,  1225,   442,   127,   939,   942,   945,  1601,
     272,   955,   443,  1228,  1241,   128,   282,   423,  1247,   131,
    1690,  1066,  1250,  1450,   129,   130,  1755,  2084,  1691,  1692,
    1253,  1342,  1906,   283,  2124,   131,   774,   163,  2095,   284,
     132,  1602,  2153,   299,   164,   165,    98,   380,   701,  2060,
    2154,  2155,  1220,   991,  1312,   400,  1436,  1343,   381,  1910,
     949,   300,  1787,  1515,  1252,  1620,   993,  1067,   801,  1914,
    1374,  1313,  1314,    61,  1879,  1516,  2078,  2072,  1756,   880,
     273,  1693,  1222,  1333,  2079,  1880,  1346,   318,   931,   980,
      99,   382,   285,   702,    70,    71,  1229,  2032,  2033,   100,
     101,   116,   319,  2156,  1389,  1211,  1212,   920,   424,   131,
    1391,   936,    70,    71,   131,   286,  1440,  1392,   881,    93,
      62,   428,  1393,  1394,  1395,  1396,   133,   131,  1397,   274,
    1399,  1344,  1400,   500,  1402,  1603,  2061,   994,   301,   703,
     275,    63,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,    64,  2073,  1446,  1315,  1316,   320,   163,   882,  2034,
     131,  1809,  1324,  1919,   164,   165,  2125,  2126,  2062,  1477,
    1606,  1213,   686,    65,  1604,   457,   302,    66,   687,  1062,
    1310,  1788,  1214,  1215,  2474,  1451,   435,  1216,   462,  1463,
    1923,  1467,    67,   117,  1907,  2464,  1468,  1469,   995,  1470,
    1471,  1473,  1475,  1476,  1243,  2144,  2145,  2178,  1927,  2164,
    2165,   472,   287,  1694,  1695,  2179,  2180,  1489,  1490,  1887,
    1217,  1911,  2074,  2459,  1494,  1495,  1311,  1931,  1935,  1345,
    1920,  1915,   483,  1941,  1310,  2157,  2158,   334,    95,  2627,
    1406,  1325,   288,   289,   484,  1501,  1502,  1503,  1504,  1505,
     486,  1507,  2127,  1509,  1511,   290,  1810,  1924,  2146,   291,
    1949,   383,  2166,  2128,  2129,  2189,  1411,    96,  2181,  2636,
     488,  2522,  2460,  2190,  2191,  1928,  2085,  1526,  1527,  1528,
    1311,  1530,   500,  1532,   883,  1533,   458,  1953,  1058,  1537,
    1063,  2075,  1801,  2536,  1932,  1936,   513,  2377,  2655,  1696,
    1942,  2130,   996,  2546,   632,  1363,  2549,  1536,   997,  1538,
    1697,  1698,   526,  2556,  3063,  1699,   537,   352,   786,  1407,
    1607,  2159,  1541,  2086,  2081,  1182,  2192,  1950,  2593,   500,
    1549,  2596,  2160,  2161,    98,  1551,  3083,  2162,   787,  2604,
    3087,  1326,  2607,  1190,  1428,  1412,  3092,  1430,  1700,    70,
      71,  2091,  1303,  1564,  1954,  1059,   538,  1568,  2713,  2714,
    2715,  2716,  2717,  2718,  2719,  2720,  2721,   539,  2024,  1244,
    2163,  1611,  1613,  1616,  1126,  1127,  1442,   459,    99,  1621,
    1304,  1064,    68,  1312,  1364,   562,  1608,   100,   101,  1628,
    1128,   564,  2087,  2082,   595,  1811,   633,   335,   104,  1680,
    1313,  1314,  1245,   621,  1631,   336,  1689,   337,  1802,   604,
    2147,  2148,  1921,  1609,  2167,  2168,    76,   622,  1030,  1408,
    2182,  2183,    77,  1641,  1683,   605,   623,  1429,  2722,  1349,
    1431,   788,   353,   634,  1377,  1129,    84,  1312,   640,  1925,
    1024,  1025,  1130,   659,   696,  1413,  2092,  1390,    70,    71,
     606,   661,  2560,  2561,  1313,  1314,   105,  1929,  2088,  1443,
     684,  3155,  3156,   662,  1334,  3159,   106,  3161,  2083,    78,
     607,  1131,   664,   107,  1803,    85,  1933,  1937,  2193,  2194,
    3172,  3173,  1943,  1031,  1365,   692,  3178,  3179,   691,  3180,
     608,  1717,   697,  3183,   609,  1132,  2149,    79,  3184,  3185,
    2169,  1066,  1409,  1315,  1316,  2562,  2184,  2150,  2151,  1951,
     694,  2170,  2171,  1792,  1133,   186,  2093,  2185,  2186,  2569,
    2570,   354,  2187,   674,  1732,   714,   610,   611,  1414,   720,
    1305,  1134,   355,  3163,  1819,   675,  1955,   649,  1135,   725,
    2704,   729,  2578,  2579,  1826,  2152,  1136,  1067,   730,  2172,
     734,  1465,    80,  1733,    86,  2188,   763,  1315,  1316,  3225,
     650,  1856,  3226,  1857,  2195,   108,   676,  3229,  1858,  1859,
    1860,  1718,  2571,    70,    71,  2196,  2197,   651,  1866,  3233,
    2198,  1867,  3236,  1869,  1123,  2094,  3237,  1124,  1125,  1734,
     612,   764,    70,    71,   803,  2580,  1306,  1735,    81,   767,
    1871,   613,  1872,  1736,   776,    87,    88,   790,   387,  1137,
    1876,  1877,   804,  2199,   809,    70,    71,   698,   851,   109,
     388,   652,  1518,  1307,  1883,  1737,  1884,   864,   843,    70,
      71,  1885,  1886,  1138,   419,   500,  1888,  1889,  1139,  2751,
    1140,  1028,  1029,  1891,   878,  1892,    70,    71,  1894,  1738,
    1895,   389,   677,  1987,    89,    90,   110,  2563,  2564,  1615,
    1719,  1720,  3279,  2770,   844,   885,  3282,  1739,  1141,  1142,
     845,   614,   615,    70,    71,  1721,  2955,  1143,   886,  2907,
    1975,    70,    71,    70,    71,  2923,  3293,  2348,   888,   111,
    2928,    70,    71,    70,  1472,  3157,  1966,   653,   678,  1144,
    3300,  1967,   892,  3301,  3302,  1968,  1740,  1969,  1970,  2813,
    1981,   894,  1973,   908,  3174,   928,    91,  2043,  2822,   566,
    1510,   507,  1722,   866,  2572,  2573,   900,  2831,  1979,   933,
    1982,  2352,  1984,  1985,  1986,  1988,   957,   390,  1990,  1991,
     965,  1993,  1994,  2565,  1996,   978,  1998,  2581,  2582,  1511,
     616,  1741,   985,   901,  2566,  2567,   986,  1387,   567,  1145,
    1000,   517,  2011,  1026,   654,   846,  1001,  1742,   568,  2017,
    1004,  2030,  1005,  2018,  2019,  2020,  1006,   679,    70,    71,
    1743,  1761,   854,   391,   500,  2025,  1013,   680,  2028,  2050,
     855,   856,  2568,  1015,   121,  1018,  2038,  2044,  2039,  1019,
     508,  2041,   867,    70,    71,  1020,    70,    71,  1480,  1481,
    2574,  1021,  1744,  1762,   988,   655,  1763,   339,  1898,  1899,
     902,  2575,  2576,    70,    71,  2228,   656,  1745,  1022,  1746,
    1747,   857,   847,  2583,  2893,  1023,   123,   497,   681,    70,
      71,   518,   657,   895,  2584,  2585,  1057,  1493,  2099,  1764,
    2100,   499,  3057,  2101,  2102,  3060,  2103,  3062,  2104,  2577,
     903,   904,   392,  1052,  3257,  2107,   519,   520,  1053,  2108,
    1748,  3261,   393,  3075,  3076,   521,  1061,  2945,  2114,  1070,
    1765,  1072,  2586,  1766,  2949,   124,  2045,  2046,    70,    71,
    2231,    70,    71,  3094,  1079,   394,   497,   498,   499,   522,
     509,  2047,  1823,  1082,   395,  1081,   848,  1483,  1484,   523,
     849,  1095,  3061,   540,    70,    71,  2233,  1724,  1725,    70,
      71,  2290,   896,   396,    70,  1563,  1864,  1865,  3074,  3298,
    1100,  3299,  1106,  3079,   541,  1112,  2244,    70,    71,  2263,
    1724,  1725,  2286,  2287,  1113,  1770,  2227,  1115,  2048,  1116,
     858,   542,  1121,   126,  2979,  1147,  2981,  1148,  2982,  2245,
    1870,  2983,  1149,  2984,   543,  2229,  2230,  2232,  1900,  1901,
    1150,   905,  2246,  1151,  1878,    70,    71,  1771,  1724,  1725,
    1772,  3080,  3081,  1773,  1155,  2247,   544,  2242,  1035,  1036,
     545,  1157,  2258,   735,  1655,  1656,   736,   340,  1159,  2248,
    2249,  1902,   906,  1153,  1154,   546,    70,    71,  2292,  1724,
    1725,  1165,  1168,  1774,  1170,  1174,   737,  1179,  2289,  2291,
    1180,  1181,  1767,  1183,  1184,  1185,  1188,   131,  1191,  2298,
    1201,  1202,   132,  1204,  2311,  1203,  1206,  1218,  1230,  1232,
    1233,  2317,  1240,   341,  1775,  1318,  1242,  1776,  1248,  1249,
    1251,  1302,   738,  1309,   547,  1320,  2323,  1768,   739,  1328,
    1417,  1329,  2326,  1383,  1385,  1384,  2328,  1386,  2331,  2332,
    1403,  2334,  2336,  2337,  1405,  2340,  2036,   344,  2343,  2344,
    2345,  1416,  2347,  2349,  2350,  2351,  2353,  2356,  2358,  2359,
    1418,   121,  1419,  2361,  2362,  2363,  2364,  1420,  1423,  1421,
    1422,  1424,  1425,  2370,  2371,  1427,  1426,  2373,  2374,  2375,
    1448,   740,  1453,  2378,  2379,   342,  1454,  2006,  2007,  1455,
    1478,  1491,  1456,  1457,  3101,  1458,  1459,  1479,  2382,  2383,
    1460,  2384,  2385,  2662,  1461,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,  1462,  1482,  2250,  1485,   514,  1492,  1499,
    1496,  1500,  1506,  1554,  1508,  1513,  2251,  2252,  2253,  2254,
    1514,  1517,   124,  1519,  1520,  1524,  1777,  1522,  1291,  1534,
    1535,  1539,  1556,  2707,  1555,  1560,  1558,  2430,  1561,  1562,
    1559,  1605,  1566,  2423,  1292,  2424,  2425,  1567,  1617,  1623,
    2426,  1619,  1629,  1293,  1632,  2428,  2431,  1634,  2433,  2434,
    2435,  1778,  2436,  2437,  1294,  2439,  1635,  2440,  2441,  3256,
    2443,  2444,  1638,  2446,  1639,  2448,  1511,  1642,  1643,   582,
    1644,   589,   592,  1650,   597,   601,  1651,  1669,  2457,  1652,
     126,   741,  1779,  2728,  1653,  1657,  2462,  1658,  1659,  1660,
    1295,  2467,  2468,  1661,  1662,  1663,  1670,  2470,  1672,  1673,
    1675,  2255,  1677,  2487,  1685,  1350,  2473,   689,  1687,  1701,
    1702,   742,   743,  1351,  1296,  2493,  1703,  1704,  1707,  2498,
    1708,  1352,  1709,  1710,   744,  1711,   705,   712,   745,  1712,
    1714,  1715,   719,  1751,  1713,  1728,   724,  1729,  1731,  1353,
    1760,  1769,  1783,  2502,   910,  1780,  1354,  1730,  1784,  1785,
    1750,  2225,  1800,  1805,  1806,  1812,  1815,  1781,  1782,   132,
    1813,  1814,  1821,  1824,  1822,  1804,  1825,  1855,  1890,  2512,
    2513,  1297,  1863,  1355,  1874,  2515,  1875,  1881,  1882,  1893,
    2243,  2517,  1896,  1897,  1356,  2260,  2261,  1918,  1939,  1940,
    1945,  1978,  1946,  1947,  1948,  2051,  1957,  1958,   861,  1959,
    1962,   863,  1960,  1961,  1976,  1977,  1995,   911,  1989,  1992,
    2010,   912,   872,  1983,  2294,  1997,  1298,  2000,  2001,  2005,
    1667,  2012,  2013,  2014,  2026,  -533,  2031,  2313,  2040,  2052,
    1357,  2042,  2053,  2057,  2076,   893,  2318,  2319,  1358,  2068,
    2069,  2080,  2089,  2096,  2106,  1299,  2090,  2112,  2324,  2113,
    2118,   913,   914,  2105,  2132,  2139,   915,  2142,  2265,  2173,
    2175,  2177,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
    2200,  1359,  1300,  2201,  1301,  2202,  2622,  2623,   916,  2625,
    2203,  2207,  2208,  2211,  1360,  2210,  2212,  2215,  2266,  2891,
    2892,  2218,  2271,  2895,  2896,  2221,  2223,  2899,  2900,  2224,
    2220,  2241,  1361,  2257,  2262,  2274,  2275,  2276,  2277,  2278,
    2279,  2281,  2637,  2638,  2639,  2640,  2641,  2642,  2643,  2644,
    2645,  2282,  3189,  2283,  2284,  2288,  2329,  2299,  2309,  2511,
    2314,  2285,  2325,  2327,  2338,  2368,  2651,   917,  2653,  2333,
    1027,  2341,   918,  2367,  2369,  2540,  2380,  2381,  2342,  2346,
    2386,  2360,  2387,  2388,  1037,  2389,  2390,  2953,  2661,   500,
    2391,  2688,  2392,  1045,  2665,  2393,  2394,  2587,  2396,   919,
    2397,  2398,  2401,   920,  2399,  2668,  2669,  2670,  2671,  2672,
    2673,  2674,  2675,  2676,  2677,  2400,   921,  2680,  2681,  2682,
    2683,  2684,  2685,  2686,  2687,  2402,  2689,  2690,  2691,  2403,
    2693,  2694,  2404,  2697,  2405,  2698,  2699,  2700,  2406,  2407,
    2692,  2408,  2409,  2410,  2411,  3189,  2412,  2940,  2413,   500,
    2708,  2414,  2415,  2416,  2598,  2417,  2418,  2419,  2731,  2420,
    2421,  2422,  3065,  2438,  2442,  3066,  2445,  1086,  1087,  2447,
    2450,  2451,  2452,    70,    71,  2454,  2456,  2469,  3067,  2475,
    1091,  3068,  2476,  2477,  2478,  1094,  2479,  2514,  2523,   121,
    2516,  2519,  2520,  2521,  1107,  2524,  1034,  2525,  2526,  2529,
    2537,  2723,  2531,  2724,  2532,  2725,  2533,  2727,  2538,   500,
    2729,  2539,  2730,  2541,  2542,  2543,  2547,  2734,  2735,  2548,
    2736,  2737,  2550,  2739,  2551,  2741,  2552,  2553,  2557,  2558,
    3069,  2559,  2757,  2588,  2589,  2590,  2911,  2594,  2749,  2595,
    2750,  2597,  2599,  2600,  2753,  2601,  2605,  2755,  2912,  2606,
    3070,  2608,  3045,  2610,  2611,  2613,  2614,  3050,  2616,  2618,
    2619,  2626,  2628,  2632,  2635,  2646,  2647,  3071,  2648,  2649,
    2650,  3073,  2654,  2696,  2793,  2701,  1350,  2913,  2702,  2709,
     124,  2705,  1645,  1646,  1351,  2706,  2712,  1175,  1176,  1177,
    2732,  1178,  1352,  2733,  2795,  2738,  2740,  2742,  2743,  3089,
    2744,  2746,  2747, -1269,  2754,  2758,  2759,  2760,  2761,  2762,
    1353,  2791,  2915,  2794,  2796,  2800,  2803,  1354,  2804,  2806,
    2914,  2808,  2809,  1705,  2810,  2814,  2815,  1388,  2816,  2817,
    2818,  2819,  2823,  2824,  2832,   876,  2825,  2826,  2827,  2828,
    2833,  3242,  2834,  2841,  1355,  2844,  2852,  2855,   126,  2858,
    2859,  2860,  2865,  2870,  2874,  1356,  2890,  3272,  2931,  2935,
    2863,  2951,   999,  2957,  2958,  2959,  2960,  2963,  2965,  2966,
    2967,  3203,  2970,  2972,  3072,  2973,  2974,  2988,  2133,  2975,
    2977,  2630,  2986,  2993,  3000,  3009,  3018,  3024,  3028,  3034,
    2143,  3042,  3055,  3186,  3091,  3102,  3243,  3103,  3105,  3106,
     979,  1357,  2868,  3107,  3108,  3109,  3110,  3111,  3112,  1358,
    1348,  3113,  2204,  2205,  2875,  2876,  2877,  2878,  2879,  2880,
    2881,  2882,  2883,  2884,  2885,  3247,  3249,   132,  3115,  3127,
    2888,  3121,  2656,  3151,  3154,   500,   500,  3160,  3165,   500,
     500,  3164,  3166,   500,   500,  2901,  2902,  2903,  2904,  2905,
    2906,  3167,  2908,  2909,  2910,  3168,  3169,  3171,  2924,  2925,
    2926,  2927,  1359,  2929,  2930,  3176,  2932,  2933,  2934,  3177,
    2936,  2937,  3193,  2939,  3194,  1360,  2943,  2944,  3195,  3196,
    3197,  3198,  3205,  3208,  3219,  3227,  3239,  3230,  3231,  3234,
       0,  3244,  3245,  1361,  3252,  3255,     0,  3259,  3266,  3267,
    2952,  3273,  3281,   500,  2954,  2915,  3285,  2916,  2956,  3286,
    3288,  3292,  3294,  2961,  2962,  3295,  2964,  3296,  3297,  1432,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,     0,     0,
       0,     0,     0,     0,     0,  2917,     0,     0,     0,     0,
       0,     0,  2989,  1083,     0,     0,     0,     0,     0,     0,
    1088,     0,     0,  1089,     0,     0,     0,     0,  1090,     0,
       0,     0,  1092,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1523,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1529,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3036,     0,     0,
       0,  3038,   746,   747,   748,     0,     0,     0,     0,     0,
       0,  3039,  3040,     0,  1540,     0,     0,  3044,   500,     0,
       0,     0,  3049,   500,     0,     0,     0,     0,  3054,   749,
    1173,  3058,  3059,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   750,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  3077,  3078,     0,     0,  3082,   751,  3084,
    3085,  3086,     0,  3088,     0,   500,  3090,     0,     0,     0,
    3093,     0,     0,     0,     0,     0,     0,     0,     0,  2115,
    2116,  2117,     0,  3104,     0,     0,     0,  2119,  2120,  2121,
       0,     0,   752,     0,  2131,  3114,     0,     0,  2134,  2135,
    2136,     0,   753,  2137,  2138,     0,  2140,  2141,     0,     0,
       0,  1637,     0,     0,     0,     0,  3129,   810,   811,     0,
       0,     0,     0,     0,   754,     0,     0,     0,     0,     0,
       0,     0,     0,   812,   755,     0,     0,     0,     0,     0,
    2213,  2214,     0,     0,  2216,  2217,     0,     0,  2219,     0,
       0,  2222,     0,     0,   756,     0,     0,     0,  3141,    70,
      71,     0,     0,  3145,     0,  3147,     0,     0,     0,     0,
       0,  3150,     0,     0,     0,   121,     0,     0,   813,     0,
     757,     0,     0,     0,     0,   814,  3158,     0,     0,     0,
       0,     0,  2946,     0,   815,     0,   816,     0,     0,     0,
       0,   817,     0,     0,   818,  3175,     0,  2528,     0,  1798,
     819,     0,  3181,  1398,   820,  2534,  2535,   123,     0,     0,
    1404,   821,   758,     0,     0,  2544,  2545,   759,     0,   822,
       0,     0,  3214,     0,     0,  2554,  2555,     0,   823,     0,
       0,  3202,     0,     0,   760,     0,     0,   761,     0,     0,
    2591,  2592,     0,     0,     0,     0,     0,   824,     0,     0,
       0,  2602,  2603,     0,     0,  1862,   124,     0,  2609,     0,
       0,     0,  3217,     0,     0,  1868,     0,  3222,  2612,     0,
    3224,   825,     0,     0,     0,     0,     0,  3228,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  3232,   826,
       0,     0,     0,  3235,     0,     0,     0,     0,     0,     0,
       0,     0,   827,   828,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  3254,  3246,
    3248,     0,     0,   600,   126,     0,     0,     0,   829,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   121,     0,
       0,     0,     0,     0,     0,  3258,     0,     0,     0,  3260,
       0,  3275,  3262,     0,  3278,     0,     0,   830,  1521,     0,
       0,     0,     0,  3268,  3269,  3270,  3271,     0,  1525,     0,
       0,   831,     0,   832,     0,  3280,     0,     0,     0,  3283,
     123,     0,     0,     0,     0,     0,  3287,     0,  3289,   833,
       0,     0,     0,  1972,   834,     0,     0,     0,   131,     0,
       0,     0,   835,   132,     0,     0,     0,     0,     0,     0,
     836,  1980,     0,     0,     0,     0,     0,  1542,  1543,     0,
       0,     0,  1547,  3095,     0,  1550,     0,  3100,     0,   124,
       0,     0,   837,     0,     0,     0,     0,     0,  1557,     0,
       0,     0,  2008,     0,     0,     0,     0,     0,   838,   839,
    2016,   840,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2022,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2037,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2049,     0,   841,     0,     0,  2056,     0,   126,     0,     0,
       0,     0,     0,     0,     0,     0,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2518,     0,     0,     0,     0,
       0,  3170,     0,     0,     0,     0,     0,     0,     0,     0,
    2527,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2530,   131,     0,     0,     0,     0,   132,     0,     0,  3192,
       0,     0,     0,     0,  1716,     0,     0,  2799,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2801,  2802,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2805,     0,
       0,     0,     0,     0,     0,     0,     0,  2807,     0,     0,
       0,  2811,  2812,     0,     0,     0,     0,     0,     0,     0,
    2820,  2821,     0,     0,     0,     0,     0,     0,     0,  2829,
    2830,     0,  2615,     0,     0,  2835,     0,  2226,  2617,     0,
       0,     0,     0,     0,     0,  2845,  2846,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2856,     0,  2857,     0,
       0,     0,     0,     0,     0,     0,  2259,     0,     0,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,     0,  2296,     0,
       0,  2297,     0,     0,     0,     0,  2310,     0,     0,     0,
    3265,     0,  2315,  2316,     0,     0,  2752,     0,     0,     0,
       0,  2321,     0,     0,     0,     0,     0,     0,  2322,     0,
       0,     0,     0,  2765,  2766,  2767,     0,     0,  2769,     0,
    2771,  2772,     0,     0,  2774,  2775,  2776,     0,     0,  2778,
    2779,     0,     0,     0,  2783,     0,  2785,  2786,     0,  2788,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2365,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2376,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1829,     0,     0,  1974,     0,
    1830,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1831,  1832,     0,  1833,
    1834,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1835,     0,     0,  2009,     0,     0,     0,  2991,     0,
    2015,  2992,     0,     0,  2994,  1836,  1837,     0,     0,     0,
       0,  2021,     0,  1838,  3003,     0,  1839,     0,     0,     0,
       0,  2864,     0,  3012,  2867,     0,     0,     0,     0,  2871,
       0,     0,  3021,  2872,  1840,     0,     0,     0,  2429,  3023,
       0,     0,     0,  1841,  1842,     0,     0,  1843,     0,     0,
    3027,     0,  2887,     0,     0,     0,  3030,     0,     0,     0,
       0,     0,     0,     0,     0,  2453,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1844,
       0,     0,     0,  2466,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2797,     0,  2798,  2471,     0,  2472,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2481,     0,
       0,  2483,  2484,  2485,  2486,  2488,     0,  2490,     0,     0,
    1845,  2491,     0,     0,     0,     0,  2492,  2494,  2495,  2496,
    2497,  2499,     0,     0,  2500,  2501,     0,     0,     0,     0,
    2503,  2504,  2505,  2506,     0,     0,  2507,  2508,  2969,     0,
       0,     0,     0,  2509,  2510,  2836,  2837,  2838,  2839,  2840,
       0,  2842,  2843,     0,     0,   240,  2847,  2848,  2849,  2850,
    2851,     0,  2853,  2854,     0,     0,     0,     0,     0,     0,
       0,  2980,     0,  2861,     0,  2862,  1846,     0,     0,     0,
     241,  3130,  1847,   242,     0,     0,     0,     0,  3131,     0,
       0,     0,     0,     0,     0,     0,     0,  3133,     0,     0,
    1848,     0,     0,     0,     0,     0,  3135,     0,     0,     0,
       0,  1849,  3138,     0,     0,     0,  3140,     0,     0,     0,
       0,   243,     0,     0,     0,     0,     0,     0,   244,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   245,
     246,     0,     0,  1850,  1851,     0,   247,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  3033,     0,     0,  2312,
       0,   405,     0,     0,     0,     0,     0,     0,  1852,   406,
       0,     0,     0,     0,     0,   248,  3041,     0,  2621,     0,
       0,  2624,     0,     0,  3048,     0,     0,  3051,  3052,     0,
       0,     0,  2629,     0,     0,   249,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2633,     0,
       0,     0,     0,   250,   251,     0,  1853,     0,     0,     0,
     252,     0,     0,  2366,     0,     0,     0,     0,     0,  2372,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2652,     0,     0,     0,     0,     0,   253,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2990,     0,     0,     0,
       0,     0,     0,     0,     0,  2995,  2996,  2997,  2998,  2999,
       0,  3001,  3002,     0,  3004,  3005,  3006,  3007,  3008,     0,
    3010,  3011,     0,  3013,  3014,  3015,  3016,  3017,     0,  3019,
    3020,     0,  3022,   254,     0,     0,     0,     0,  1569,  1570,
    1571,     0,  3025,  3026,  2695,     0,     0,     0,     0,     0,
       0,     0,     0,  3029,     0,     0,     0,     0,     0,     0,
       0,     0,  3142,     0,     0,     0,     0,  2711,     0,     0,
       0,  1572,  1573,     0,     0,  1574,  2427,     0,     0,     0,
       0,  2432,  1575,  3153,     0,     0,  1576,     0,     0,   255,
    1577,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1578,  1579,     0,   256,     0,     0,     0,     0,  1580,  2455,
       0,     0,     0,     0,     0,     0,     0,  2458,     0,  1581,
       0,     0,     0,  2465,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   257,     0,  1582,  1583,
       0,   121,  1584,     0,     0,     0,     0,  2748,     0,     0,
    2482,     0,     0,     0,     0,   570,     0,  2489,     0,     0,
       0,     0,  1585,  2756,   407,     0,     0,   408,     0,     0,
    2763,     0,     0,  3215,  3216,     0,  3218,     0,  3220,  3221,
       0,     0,  3223,     0,     0,     0,  1586,     0,     0,     0,
       0,     0,  2781,   571,   572,     0,     0,     0,     0,   573,
    3132,  2790,     0,     0,     0,  2792,     0,     0,     0,  3134,
       0,     0,     0,     0,     0,  1587,     0,     0,  3136,     0,
    3137,     0,   574,   575,  3139,     0,  1588,     0,     0,     0,
       0,     0,   124,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  3251,     0,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,     0,   706,     0,   121,     0,  1589,
       0,  1590,     0,     0,     0,     0,     0,  1591,  1592,     0,
       0,     0,     0,  3284,     0,     0,     0,     0,     0,     0,
     126,     0,     0,     0,     0,  1593,     0,     0,     0,     0,
       0,     0,     0,  2866,     0,   576,  2869,  1594,     0,     0,
       0,   707,     0,     0,     0,  2873,     0,  2620,  3209,     0,
    3210,     0,  3211,     0,     0,  3212,   577,  3213,     0,     0,
       0,  2886,     0,     0,  2889,     0,     0,  1595,     0,  1596,
       0,  2894,     0,     0,  2897,  2898,     0,     0,     0,     0,
    2634,   578,  1597,     0,     0,     0,     0,     0,   124,     0,
       0,     0,     0,  1598,     0,     0,     0,     0,     0,   132,
       0,     0,     0,     0,   708,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2947,  2948,  2658,  2659,     0,
       0,     0,     0,     0,     0,     0,     0,  1599,     0,     0,
       0,  2660,     0,     0,     0,     0,  2663,  2664,     0,     0,
       0,     0,  2666,  2667,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   579,   126,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   580,     0,     0,     0,
       0,  2976,     0,     0,     0,     0,   709,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2703,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2710,   710,     0,
       0,     0,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
       0,   581,     0,     0,     0,   132,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2726,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2745,  3032,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2764,     0,     0,     0,     0,  2768,     0,  3053,
       0,     0,   711,  2773,     0,     0,     0,     0,  2777,     0,
    3064,     0,  2780,     0,  2782,     0,  2784,     0,     0,  2787,
       0,  2789,     0,     0,     0,     0,     0,     0,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,     0,  1254,  1255,  1256,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  3120,     0,     0,     0,  3126,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   121,     0,     0,
    1257,  1258,     0,     0,  1259,     0,     0,  1260,     0,     0,
       0,     0,     0,     0,     0,  1261,     0,     0,     0,  1262,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1263,
    1264,   121,     0,     0,     0,     0,     0,  1265,  1266,   123,
       0,     0,     0,     0,  3143,  3144,     0,  3146,  1267,     0,
       0,     0,  3148,  3149,     0,  1268,     0,     0,     0,  3152,
       0,     0,     0,  1269,     0,     0,     0,  1270,  1271,     0,
       0,  1272,     0,   123,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   121,     0,     0,   124,     0,
       0,  1273,     0,     0,     0,     0,  3182,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1274,  2938,     0,     0,     0,
       0,     0,   124,     0,     0,     0,     0,     0,     0,     0,
     587,  3206,  2950,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1275,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   126,     0,     0,     0,
       0,     0,     0,   121,     0,     0,     0,     0,     0,     0,
       0,     0,  1276,     0,     0,     0,   124,  2971,     0,     0,
       0,     0,     0,     0,  2978,     0,     0,     0,     0,     0,
     126,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1636,     0,     0,  1277,     0,
    1278,  2985,     0,  2987,     0,     0,  1279,  1280,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  3253,
     131,     0,     0,  1281,  1282,   132,     0,     0,     0,     0,
       0,     0,     0,     0,   126,  1283,  1284,     0,  3263,     0,
       0,     0,     0,     0,   124,     0,     0,     0,     0,     0,
       0,     0,  3274,     0,   131,  3277,     0,     0,     0,   132,
       0,     0,     0,     0,  1223,     0,  1285,     0,  1286,  1224,
       0,     0,     0,     0,  3031,     0,     0,     0,     0,     0,
    3035,     0,     0,  1287,  3037,  1288,     0,     0,     0,     0,
     591,     0,  1289,     0,     0,     0,     0,     0,     0,     0,
    3043,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   126,   132,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1290,     0,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,     0,     0,  3098,  3099,
       0,     0,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     588,   132,     0,   121,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   121,     0,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,     0,  3162,  2480,     0,     0,     0,
       0,     0,     0,     0,   124,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159,   160,
     161,   162,  1681,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   124,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   126,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  3238,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   126,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3250,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   132,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  3276,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   132,     0,     0,  3290,     0,     0,  3291,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,  1682,     0,     0,
       0,     0,     0,     0,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159,   160,
     161,   162,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,     1,     0,     0,     2,     0,     0,     3,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     4,     0,     0,     0,     0,     0,     5,
       6,     0,     0,     0,     7,     8,     9,     0,     0,     0,
       0,     0,     0,     0,    10,     0,     0,     0,     0,     0,
       0,    11,     0,    12,    13,     0,     0,     0,     0,     0,
       0,     0,     0,    14,    15,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    16,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    17,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    18,     0,     0,     0,     0,     0,    19,     0,
       0,     0,    20,     0,     0,     0,    21,    22,     0,     0,
       0,     0,    23,    24,     0,     0,    25,     0,     0,     0,
       0,     0,    26,     0,     0,     0,     0,     0,    27,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    28,
       0,     0,     0,     0,    29,    30,    31,     0,     0,    32,
      33,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    34,     0,     0,     0,    35,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    36,     0,
      37,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    39,     0,    40,     0,   192,     0,     0,
     193,     0,    41,   194,     0,     0,    42,     0,     0,     0,
      43,     0,    44,    45,     0,    46,     0,     0,     0,     0,
      47,     0,     0,     0,   195,     0,     0,     0,   196,   197,
     198,     0,     0,     0,     0,     0,    48,     0,   199,     0,
     200,     0,    49,     0,     0,   201,     0,   202,   203,   204,
       0,     0,     0,     0,     0,   205,     0,   206,     0,     0,
       0,    50,     0,    51,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    52,     0,    53,     0,
       0,     0,     0,     0,     0,    54,     0,     0,    55,    56,
       0,     0,   207,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   208,     0,     0,     0,     0,     0,     0,    57,
       0,   209,     0,   210,   211,     0,   212,   213,    58,     0,
     214,     0,     0,     0,   215,     0,   216,     0,     0,     0,
       0,     0,   217,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   218,   219,     0,     0,     0,   220,     0,
       0,     0,     0,     0,     0,     0,   221,     0,     0,     0,
     222,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   223,     0,   224,     0,     0,     0,     0,     0,
       0,   225,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   226,     0,   227,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   228,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   229,     0,   230,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   231,     0,     0,
       0,     0,     0,     0,     0,   232,     0,     0,     0,     0,
       0,   233,     0,   234,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   235
};

static const yytype_int16 yycheck[] =
{
       3,  1773,  1100,   560,  1512,     5,  1787,   832,    11,   323,
     827,   828,  2018,    16,  2020,     4,    37,    56,     4,     5,
    1255,     4,  1088,  1089,  1090,    16,     4,    28,     5,  1810,
       0,     5,    26,     4,    37,     3,     4,    50,     5,     5,
       3,     4,     4,    46,    66,     4,     5,     4,     3,     4,
    1148,     4,    55,     3,     4,    58,     5,     5,    61,     5,
       3,     4,    65,    28,     5,    68,    49,     5,     4,    21,
      73,    74,   106,    34,    77,     3,     4,    80,    81,   116,
       4,    84,    42,    72,    87,    88,    18,    70,    91,    72,
      47,    94,     4,    50,    97,   514,     5,     3,     4,     5,
    2988,     3,     4,   248,   116,   524,   127,  1173,   186,    49,
     113,   114,   115,   116,   117,   118,     4,  1213,     0,     4,
    1216,   226,     4,    16,    16,     3,     4,    84,   113,   123,
    3188,   134,    72,     4,   108,    92,     4,     3,     4,   163,
     149,  1237,   116,   132,   131,   139,   132,    91,    27,    89,
      34,  1419,     4,   155,   155,  1423,     5,   181,     3,     4,
      72,   168,     4,    66,   108,    34,   169,     3,     4,   329,
     132,    89,     5,   132,    53,   132,   281,    56,   261,   200,
     129,   202,  3240,   204,   205,  1453,  1454,  1455,   225,    68,
     155,    72,   195,    38,   215,     3,     4,   200,   281,   201,
      33,    72,    70,   160,    16,   172,     3,     4,   353,   187,
       4,   232,    21,   225,    93,     3,     4,    11,    70,   324,
     132,     4,     3,     4,   173,   174,   209,  3115,   306,    21,
     215,   172,   111,    35,    21,   173,   174,   173,   174,  3127,
     227,     4,     5,   232,   238,    66,   232,   215,   133,   286,
     190,   212,   241,   242,   220,   241,   242,    38,   218,   147,
     138,   132,   256,   220,   227,     3,     4,   301,     3,     4,
     232,   220,   275,   232,   286,   232,   285,   156,    15,   241,
     242,    13,   241,   242,   241,   242,   289,   223,   180,    72,
      21,     4,   299,   276,    13,    14,   253,   221,   255,   227,
     313,   279,   234,   148,    66,   327,   261,   310,   311,    72,
     349,   220,   133,    21,    66,  1140,    66,   263,     4,    21,
     232,   342,     4,   275,   327,   292,   329,   284,   212,   241,
     242,    64,   354,    96,    66,   284,   339,   340,   286,   342,
     343,   138,   345,   344,   327,   311,   284,    66,   284,   132,
     243,   292,   355,   353,   343,   338,   222,   343,   150,   329,
     331,   232,   311,   349,   325,   368,   369,   148,    66,   132,
     241,   242,    14,    15,   360,   349,   353,   340,   331,   344,
      22,   343,   360,   351,   343,   352,   343,     4,    30,   392,
     340,   323,   395,   396,   157,   398,    38,   340,   338,   402,
     403,    18,   311,   360,   398,   394,   324,   215,   394,   400,
     413,   414,   401,   402,   354,   401,   402,   420,    60,   132,
     262,   735,   425,   426,   327,   261,   267,   215,   396,   397,
     433,   343,   394,   221,   437,   394,    78,   394,   340,   401,
     402,   325,   401,   402,   401,   402,   132,   353,   341,   232,
     299,   354,   340,   456,   457,  1280,   325,   876,   241,   242,
     463,   464,   465,   466,   467,   468,   275,   470,     4,   232,
     473,   474,   343,  1298,   340,  2256,  1542,    20,   241,   242,
     268,   330,   394,   275,  1550,    16,   218,   299,   275,   401,
     402,  1999,   513,   496,   315,   340,  1731,   500,   340,   218,
     219,   239,   505,   506,   507,   508,   509,   510,   296,   512,
       5,   514,   515,   516,  2295,   132,   308,  1334,    27,   232,
     202,   524,   525,   394,   403,  1760,   261,     4,   241,   242,
     401,   402,   174,   175,   176,   177,   178,   179,   180,   181,
     182,   183,    19,   351,   275,   227,   232,    66,  1783,  1366,
       5,    30,   327,   235,   236,   241,   242,   178,    72,   340,
     343,     5,     4,   351,   156,   327,    43,   275,    61,     3,
       4,    26,   304,   275,    29,   327,   221,   327,   311,    66,
     343,   584,   585,   315,    61,   304,   349,   608,   396,   397,
     211,    69,   354,     5,   276,    12,   315,   316,    66,   602,
    1696,     4,   354,  1699,   354,   136,     4,    66,   396,   397,
     323,   394,    16,   122,   133,   232,    96,   234,   401,   402,
       5,   353,     3,     4,   241,   242,  1045,    62,    27,   327,
     343,   394,     5,   110,   353,   638,   399,   115,   401,   402,
      13,    14,     4,   664,    96,   331,   133,   127,   687,   291,
    1918,   296,     3,     4,    36,   132,   354,   343,    61,   178,
     191,   139,    43,    61,    66,   133,   308,   309,   123,     4,
     156,     3,     4,  1092,   133,   154,    61,    72,     4,   188,
     683,   394,   267,    64,   139,   221,    71,    38,   401,   402,
     169,  1221,    43,    66,     3,     4,    66,   139,  1228,   341,
       0,   178,   168,   107,   310,    66,   323,    27,   394,    95,
     302,   146,   243,   395,    49,   401,   402,    52,   310,   198,
     137,    13,    14,   122,   203,   180,   343,    15,   271,    61,
     733,   133,    66,   213,    55,   774,   118,    72,  2744,    95,
     743,   122,    66,   782,   280,   222,   388,   389,   390,   144,
     230,   393,   288,    95,   793,   232,    91,     5,   797,   252,
       5,   155,   801,   133,   241,   242,   275,  1592,    13,    14,
     809,   122,   133,   108,    66,   252,   220,   394,  1603,   114,
     257,   176,     5,   238,   401,   402,   265,   108,   254,   188,
      13,    14,   178,   435,   272,   237,   315,   148,   119,   133,
     217,   256,   122,     4,   807,   239,    32,   201,   220,   133,
     341,   289,   290,    11,     5,    16,   302,    27,   327,    59,
     300,    66,   178,   826,   310,    16,   829,   262,   315,   138,
     309,   152,   167,   299,     3,     4,   178,    24,    25,   318,
     319,   222,   277,    66,   847,   218,   219,   315,     4,   252,
     853,   233,     3,     4,   252,   190,   315,   860,    98,    30,
      58,     5,   865,   866,   867,   868,   343,   252,   871,   349,
     873,   222,   875,   876,   877,   270,   275,   103,   333,   345,
     360,    79,   359,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
     387,   109,   122,   315,   392,   393,   351,   394,   158,   106,
     252,    27,    43,    66,   401,   402,   218,   219,   327,   968,
      32,   304,   220,   131,   329,    86,   391,   135,   226,    86,
      69,   261,   315,   316,  2042,   315,   395,   320,     5,   952,
      66,   954,   150,   334,   315,  2021,   959,   960,   184,   962,
     963,   964,   965,   966,    13,    13,    14,     5,    66,    13,
      14,     4,   307,   218,   219,    13,    14,   980,   981,  1398,
     353,   315,   192,   154,   987,   988,   115,    66,    66,   340,
     133,   315,     4,    66,    69,   218,   219,   233,   169,  2234,
      43,   122,   337,   338,    33,  1008,  1009,  1010,  1011,  1012,
       5,  1014,   304,  1016,  1017,   350,   122,   133,    66,   354,
      66,   342,    66,   315,   316,     5,    43,   198,    66,  2264,
       5,  2127,   203,    13,    14,   133,   145,  1040,  1041,  1042,
     115,  1044,  1045,  1046,   284,  1048,   197,    66,   221,  1070,
     197,   261,   145,  2149,   133,   133,   222,  1874,  2293,   304,
     133,   353,   288,  2159,     4,    43,  2162,  1070,   294,  1072,
     315,   316,     4,  2169,  2909,   320,   129,    78,   102,   122,
     182,   304,  1085,   192,   192,   727,    66,   133,  2184,  1092,
    1093,  2187,   315,   316,   265,  1098,  2931,   320,   122,  2195,
    2935,   222,  2198,   745,    95,   122,  2941,    95,   353,     3,
       4,    27,     4,  1116,   133,   288,     5,  1120,  2386,  2387,
    2388,  2389,  2390,  2391,  2392,  2393,  2394,    72,  1547,   178,
     353,  1134,  1135,  1136,     4,     5,    95,   288,   309,  1142,
      32,   288,   340,   272,   122,   329,   248,   318,   319,  1152,
      20,   193,   261,   261,    35,   261,    96,   393,    33,  1222,
     289,   290,   211,    72,  1167,   401,  1229,   403,   261,    48,
     218,   219,   315,   275,   218,   219,   215,     5,     5,   222,
     218,   219,   221,  1186,  1223,    64,    97,   178,  2423,   831,
     178,   215,   193,   133,   836,    65,     4,   272,    15,   315,
       4,     5,    72,   327,    47,   222,   122,   849,     3,     4,
      89,    72,    13,    14,   289,   290,    91,   315,   327,   178,
      97,  3056,  3057,   268,   299,  3060,   101,  3062,   336,   268,
     109,   101,   328,   108,   327,    43,   315,   315,   218,   219,
    3075,  3076,   315,    70,   222,    80,  3081,  3082,    72,  3084,
     129,    90,    95,  3088,   133,   125,   304,   296,  3093,  3094,
     304,   155,   305,   392,   393,    66,   304,   315,   316,   315,
      33,   315,   316,  1276,   144,    70,   192,   315,   316,    13,
      14,   282,   320,    39,    43,     5,   165,   166,   305,     4,
     182,   161,   293,  3065,  1297,    51,   315,    49,   168,     4,
    2366,     5,    13,    14,  1307,   353,   176,   201,     4,   353,
       4,   953,   351,    72,   122,   353,     5,   392,   393,  3154,
      72,  1324,  3157,  1326,   304,   200,    82,  3162,  1331,  1332,
    1333,   170,    66,     3,     4,   315,   316,    89,  1341,  3174,
     320,  1344,  3177,  1346,   642,   261,  3181,   645,   646,   108,
     229,     4,     3,     4,     4,    66,   248,   116,   397,     5,
    1363,   240,  1365,   122,     5,   173,   174,     5,    39,   239,
    1373,  1374,     5,   353,     5,     3,     4,   220,     5,   254,
      51,   133,  1024,   275,  1387,   144,  1389,     5,    72,     3,
       4,  1394,  1395,   263,    64,  1398,  1399,  1400,   268,  2465,
     270,     4,     5,  1406,     4,  1408,     3,     4,  1411,   168,
    1413,    82,   168,    64,   222,   223,   291,   218,   219,    16,
     259,   260,  3257,  2489,   108,     4,  3261,   186,   298,   299,
     114,   310,   311,     3,     4,   274,    64,   307,     4,  2674,
    1479,     3,     4,     3,     4,  2680,  3281,    61,     4,   324,
    2685,     3,     4,     3,     4,  3058,  1459,   209,   214,   329,
    3295,  1464,     5,  3298,  3299,  1468,   225,  1470,  1471,  2565,
    1491,     4,  1475,   133,  3077,     5,   284,    90,  2574,   154,
      32,    43,   321,    43,   218,   219,   106,  2583,  1491,     4,
    1493,    61,  1495,  1496,  1497,  1498,     4,   168,  1501,  1502,
       4,  1504,  1505,   304,  1507,     4,  1509,   218,   219,  1512,
     389,   270,     4,    66,   315,   316,     5,   202,   193,   389,
       4,    37,  1525,     5,   276,   209,   227,   286,   203,  1532,
       4,  1552,     4,  1536,  1537,  1538,     4,   293,     3,     4,
     299,    22,   227,   214,  1547,  1548,     4,   303,  1551,  1570,
     235,   236,   353,     4,    19,     4,  1559,   170,  1561,     4,
     122,  1564,   122,     3,     4,     4,     3,     4,     4,     5,
     304,     4,   331,    54,    11,   327,    57,    42,    45,    46,
     133,   315,   316,     3,     4,     5,   338,   346,     4,   348,
     349,   276,   276,   304,  2660,     4,    61,     8,   354,     3,
       4,   117,   354,    43,   315,   316,   395,    11,  1611,    90,
    1613,    10,  2903,  1616,  1617,  2906,  1619,  2908,  1621,   353,
     173,   174,   293,     5,  3227,  1628,   142,   143,   310,  1632,
     389,  3234,   303,  2924,  2925,   151,   193,  2703,  1641,     4,
     121,     4,   353,   124,  2710,   110,   259,   260,     3,     4,
       5,     3,     4,  2944,   203,   326,     8,     9,    10,   175,
     222,   274,  1304,     4,   335,   193,   350,     4,     5,   185,
     354,     4,  2907,    58,     3,     4,     5,     6,     7,     3,
       4,     5,   122,   354,     3,     4,     4,     5,  2923,  3292,
     226,  3294,   226,  2928,    79,     5,     4,     3,     4,     5,
       6,     7,     4,     5,     5,    22,  1727,     4,   321,   226,
     395,    96,     4,   178,  2780,     4,  2782,   226,  2784,    27,
    1362,  2787,     4,  2789,   109,  1728,  1729,  1730,   195,   196,
       4,   284,    40,     4,  1376,     3,     4,    54,     6,     7,
      57,     4,     5,    60,    72,    53,   131,  1750,   502,   503,
     135,    72,  1755,    49,  1202,  1203,    52,   222,    72,    67,
      68,   228,   315,   216,   216,   150,     3,     4,     5,     6,
       7,   261,     5,    90,   262,     5,    72,     4,  1781,  1782,
       4,     4,   263,     4,     4,   226,     5,   252,     4,  1792,
      95,    95,   257,     5,  1797,    95,     5,    95,     5,     4,
       4,  1804,     5,   268,   121,   108,     5,   124,     5,     5,
       4,   321,   108,     5,   199,     4,  1819,   298,   114,     4,
     106,     5,  1825,    16,     4,    16,  1829,     5,  1831,  1832,
       4,  1834,  1835,  1836,     4,  1838,     4,    37,  1841,  1842,
    1843,     4,  1845,  1846,  1847,  1848,  1849,  1850,  1851,  1852,
       5,    19,     5,  1856,  1857,  1858,  1859,    95,     4,    95,
      95,     5,     5,  1866,  1867,     5,    95,  1870,  1871,  1872,
       4,   167,     5,  1876,  1877,   340,     5,  1519,  1520,     4,
      70,    11,     5,     5,  2950,     4,     4,     4,  1891,  1892,
       5,  1894,  1895,  2312,     5,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,     5,     4,   233,     4,   127,     5,     4,
      11,     4,     4,   187,     5,     5,   244,   245,   246,   247,
       4,     4,   110,     4,     4,     4,   263,     5,    72,     5,
       5,     4,     4,  2372,     5,     4,   178,  1978,     5,     4,
     178,   321,    41,  1966,    88,  1968,  1969,    41,   298,   331,
    1973,   298,   323,    97,     5,  1978,  1979,     4,  1981,  1982,
    1983,   298,  1985,  1986,   108,  1988,     4,  1990,  1991,  3224,
    1993,  1994,     4,  1996,     5,  1998,  1999,     5,     5,   199,
       5,   201,   202,     4,   204,   205,     4,     4,  2011,     5,
     178,   307,   329,  2432,     5,     5,  2019,     5,   312,   312,
     144,  2024,  2025,     5,     5,     5,     4,  2030,     5,     5,
       5,   339,     5,  2054,     5,   100,  2039,   237,     5,     4,
       4,   337,   338,   108,   168,  2066,     5,     5,     4,  2070,
       5,   116,     5,     5,   350,     5,   256,   257,   354,     5,
       5,     5,   262,     5,    13,   275,   266,   275,   116,   134,
     116,     4,   116,  2076,    66,    43,   141,   275,     5,   243,
     275,  1723,    43,   243,     5,     4,   243,   275,   275,   257,
       5,     5,   243,     4,    60,   281,     4,     4,     4,  2102,
    2103,   225,     5,   168,     5,  2108,     5,     5,     5,   122,
    1752,  2114,   122,     4,   179,  1757,  1758,     5,     5,     5,
       4,    11,     5,     5,     4,   275,     5,     5,   328,     4,
       4,   331,     5,     5,     5,     5,     5,   129,     4,     4,
       4,   133,   342,    11,  1786,     5,   270,     5,     5,     5,
    1212,     4,     4,     4,     4,     0,     5,  1799,     4,   275,
     225,     5,   275,   275,   192,   365,  1808,  1809,   233,   275,
     275,   261,     4,   239,     4,   299,   286,     4,  1820,     4,
       4,   173,   174,   226,     5,     4,   178,     4,   275,     5,
       5,     5,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,   387,
     312,   286,   346,     5,   348,     5,  2229,  2230,   220,  2232,
       5,     4,     4,     4,   299,     5,     4,     4,   275,  2658,
    2659,     5,   275,  2662,  2663,     5,     5,  2666,  2667,     5,
      13,     5,   317,     5,     5,   357,   357,     4,     4,     4,
       4,     4,  2265,  2266,  2267,  2268,  2269,  2270,  2271,  2272,
    2273,     4,  3097,     4,   357,     4,   261,     5,     4,   102,
       5,   357,     5,     5,     4,     4,  2289,   279,  2291,   261,
     490,   261,   284,     5,     4,   312,     5,     4,   261,   261,
       5,   261,     5,     4,   504,     5,     5,  2726,  2311,  2312,
       4,   353,     5,   513,  2317,     5,     4,   312,     5,   311,
       5,     4,     4,   315,     5,  2328,  2329,  2330,  2331,  2332,
    2333,  2334,  2335,  2336,  2337,     5,   328,  2340,  2341,  2342,
    2343,  2344,  2345,  2346,  2347,     5,  2349,  2350,  2351,     5,
    2353,  2354,     4,  2356,     5,  2358,  2359,  2360,     5,     4,
     353,     5,     5,     4,     4,  3190,     4,   353,     5,  2372,
    2373,     5,     4,     4,   312,     5,     5,     4,    11,     5,
       5,     4,   404,     5,     4,   404,     5,   587,   588,     5,
       4,     4,     4,     3,     4,     4,     4,     4,   404,     5,
     600,   404,     5,     5,     5,   605,     5,     4,     4,    19,
       5,     5,     5,     5,   614,     4,   501,     5,     5,     4,
       4,  2424,     5,  2426,     5,  2428,     5,  2430,     4,  2432,
    2433,     5,  2435,     5,     5,     5,     4,  2440,  2441,     4,
    2443,  2444,     5,  2446,     5,  2448,     5,     5,     4,     4,
     404,     5,  2473,     5,     5,     5,    60,     4,  2461,     4,
    2463,     5,     5,     5,  2467,     5,     4,  2470,    72,     4,
     404,     5,  2891,     4,     4,     4,     4,  2896,     5,     5,
       5,     5,     5,     5,     5,     4,     4,   404,     5,     4,
       4,   404,     5,     5,  2515,     4,   100,   101,     4,     4,
     110,     5,  1195,  1196,   108,     5,     4,   707,   708,   709,
       5,   711,   116,     5,  2517,     5,     4,     4,     4,  2938,
       4,     4,     4,   329,     5,     5,     5,     5,     5,     5,
     134,     4,   329,     5,     4,     4,     4,   141,     4,     4,
     144,     5,     5,  1236,     5,     4,     4,   846,     5,     5,
       5,     5,     4,     4,     4,   344,     5,     5,     5,     5,
       4,   404,     5,     4,   168,     4,     4,     4,   178,     4,
       4,     4,     4,     4,     4,   179,     4,  3250,     5,     5,
    2619,     4,   441,     5,     5,     4,     4,     4,     4,     4,
       4,  3114,     5,     4,  2918,     5,     4,     4,  1660,     5,
       5,  2243,     5,     4,     4,     4,     4,     4,     4,     4,
    1672,     4,     4,  3095,     5,     4,  3190,     5,     5,     4,
     409,   225,  2625,     4,     4,     4,     4,     4,     4,   233,
     830,     4,  1694,  1695,  2637,  2638,  2639,  2640,  2641,  2642,
    2643,  2644,  2645,  2646,  2647,  3202,  3203,   257,     4,     4,
    2653,     5,  2294,     5,     4,  2658,  2659,     4,     4,  2662,
    2663,     5,     5,  2666,  2667,  2668,  2669,  2670,  2671,  2672,
    2673,     5,  2675,  2676,  2677,     5,     4,     4,  2681,  2682,
    2683,  2684,   286,  2686,  2687,     4,  2689,  2690,  2691,     5,
    2693,  2694,     4,  2696,     5,   299,  2699,  2700,     5,     4,
       4,     4,     4,     4,     4,     4,  3186,     5,     4,     4,
      -1,     5,     5,   317,     4,     4,    -1,     5,     5,     5,
    2723,     5,     4,  2726,  2727,   329,     5,   331,  2731,     5,
       5,     4,     4,  2736,  2737,     5,  2739,     5,     5,   915,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     360,   361,   362,   363,   364,   365,   366,   367,   368,   369,
     370,   371,   372,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,   387,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   389,    -1,    -1,    -1,    -1,
      -1,    -1,  2795,   582,    -1,    -1,    -1,    -1,    -1,    -1,
     589,    -1,    -1,   592,    -1,    -1,    -1,    -1,   597,    -1,
      -1,    -1,   601,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1029,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1043,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2870,    -1,    -1,
      -1,  2874,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,
      -1,  2884,  2885,    -1,  1084,    -1,    -1,  2890,  2891,    -1,
      -1,    -1,  2895,  2896,    -1,    -1,    -1,    -1,  2901,    99,
     689,  2904,  2905,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   112,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2926,  2927,    -1,    -1,  2930,   128,  2932,
    2933,  2934,    -1,  2936,    -1,  2938,  2939,    -1,    -1,    -1,
    2943,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1642,
    1643,  1644,    -1,  2956,    -1,    -1,    -1,  1650,  1651,  1652,
      -1,    -1,   162,    -1,  1657,  2968,    -1,    -1,  1661,  1662,
    1663,    -1,   172,  1666,  1667,    -1,  1669,  1670,    -1,    -1,
      -1,  1181,    -1,    -1,    -1,    -1,  2989,     4,     5,    -1,
      -1,    -1,    -1,    -1,   194,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    20,   204,    -1,    -1,    -1,    -1,    -1,
    1703,  1704,    -1,    -1,  1707,  1708,    -1,    -1,  1711,    -1,
      -1,  1714,    -1,    -1,   224,    -1,    -1,    -1,  3031,     3,
       4,    -1,    -1,  3036,    -1,  3038,    -1,    -1,    -1,    -1,
      -1,  3044,    -1,    -1,    -1,    19,    -1,    -1,    65,    -1,
     250,    -1,    -1,    -1,    -1,    72,  3059,    -1,    -1,    -1,
      -1,    -1,  2704,    -1,    81,    -1,    83,    -1,    -1,    -1,
      -1,    88,    -1,    -1,    91,  3078,    -1,  2139,    -1,  1279,
      97,    -1,  3085,   872,   101,  2147,  2148,    61,    -1,    -1,
     879,   108,   292,    -1,    -1,  2157,  2158,   297,    -1,   116,
      -1,    -1,  3141,    -1,    -1,  2167,  2168,    -1,   125,    -1,
      -1,  3114,    -1,    -1,   314,    -1,    -1,   317,    -1,    -1,
    2182,  2183,    -1,    -1,    -1,    -1,    -1,   144,    -1,    -1,
      -1,  2193,  2194,    -1,    -1,  1335,   110,    -1,  2200,    -1,
      -1,    -1,  3145,    -1,    -1,  1345,    -1,  3150,  2210,    -1,
    3153,   168,    -1,    -1,    -1,    -1,    -1,  3160,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3171,   186,
      -1,    -1,    -1,  3176,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   199,   200,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3219,  3202,
    3203,    -1,    -1,     4,   178,    -1,    -1,    -1,   225,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    19,    -1,
      -1,    -1,    -1,    -1,    -1,  3228,    -1,    -1,    -1,  3232,
      -1,  3252,  3235,    -1,  3255,    -1,    -1,   254,  1027,    -1,
      -1,    -1,    -1,  3246,  3247,  3248,  3249,    -1,  1037,    -1,
      -1,   268,    -1,   270,    -1,  3258,    -1,    -1,    -1,  3262,
      61,    -1,    -1,    -1,    -1,    -1,  3269,    -1,  3271,   286,
      -1,    -1,    -1,  1473,   291,    -1,    -1,    -1,   252,    -1,
      -1,    -1,   299,   257,    -1,    -1,    -1,    -1,    -1,    -1,
     307,  1491,    -1,    -1,    -1,    -1,    -1,  1086,  1087,    -1,
      -1,    -1,  1091,  2945,    -1,  1094,    -1,  2949,    -1,   110,
      -1,    -1,   329,    -1,    -1,    -1,    -1,    -1,  1107,    -1,
      -1,    -1,  1522,    -1,    -1,    -1,    -1,    -1,   345,   346,
    1530,   348,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1541,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1558,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1570,    -1,   389,    -1,    -1,  1575,    -1,   178,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,   387,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2118,    -1,    -1,    -1,    -1,
      -1,  3073,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2133,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2143,   252,    -1,    -1,    -1,    -1,   257,    -1,    -1,  3101,
      -1,    -1,    -1,    -1,  1253,    -1,    -1,  2529,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2539,  2540,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2550,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2559,    -1,    -1,
      -1,  2563,  2564,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2572,  2573,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2581,
    2582,    -1,  2215,    -1,    -1,  2587,    -1,  1727,  2221,    -1,
      -1,    -1,    -1,    -1,    -1,  2597,  2598,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2608,    -1,  2610,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1756,    -1,    -1,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   387,    -1,  1788,    -1,
      -1,  1791,    -1,    -1,    -1,    -1,  1796,    -1,    -1,    -1,
    3242,    -1,  1802,  1803,    -1,    -1,  2466,    -1,    -1,    -1,
      -1,  1811,    -1,    -1,    -1,    -1,    -1,    -1,  1818,    -1,
      -1,    -1,    -1,  2483,  2484,  2485,    -1,    -1,  2488,    -1,
    2490,  2491,    -1,    -1,  2494,  2495,  2496,    -1,    -1,  2499,
    2500,    -1,    -1,    -1,  2504,    -1,  2506,  2507,    -1,  2509,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1861,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1873,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    22,    -1,    -1,  1477,    -1,
      27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    53,    54,    -1,    56,
      57,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    68,    -1,    -1,  1523,    -1,    -1,    -1,  2800,    -1,
    1529,  2803,    -1,    -1,  2806,    82,    83,    -1,    -1,    -1,
      -1,  1540,    -1,    90,  2816,    -1,    93,    -1,    -1,    -1,
      -1,  2621,    -1,  2825,  2624,    -1,    -1,    -1,    -1,  2629,
      -1,    -1,  2834,  2633,   111,    -1,    -1,    -1,  1978,  2841,
      -1,    -1,    -1,   120,   121,    -1,    -1,   124,    -1,    -1,
    2852,    -1,  2652,    -1,    -1,    -1,  2858,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2005,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   156,
      -1,    -1,    -1,  2023,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2526,    -1,  2528,  2036,    -1,  2038,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2048,    -1,
      -1,  2051,  2052,  2053,  2054,  2055,    -1,  2057,    -1,    -1,
     197,  2061,    -1,    -1,    -1,    -1,  2066,  2067,  2068,  2069,
    2070,  2071,    -1,    -1,  2074,  2075,    -1,    -1,    -1,    -1,
    2080,  2081,  2082,  2083,    -1,    -1,  2086,  2087,  2748,    -1,
      -1,    -1,    -1,  2093,  2094,  2588,  2589,  2590,  2591,  2592,
      -1,  2594,  2595,    -1,    -1,    19,  2599,  2600,  2601,  2602,
    2603,    -1,  2605,  2606,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2781,    -1,  2616,    -1,  2618,   263,    -1,    -1,    -1,
      44,  2993,   269,    47,    -1,    -1,    -1,    -1,  3000,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3009,    -1,    -1,
     287,    -1,    -1,    -1,    -1,    -1,  3018,    -1,    -1,    -1,
      -1,   298,  3024,    -1,    -1,    -1,  3028,    -1,    -1,    -1,
      -1,    85,    -1,    -1,    -1,    -1,    -1,    -1,    92,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   103,
     104,    -1,    -1,   330,   331,    -1,   110,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2866,    -1,    -1,  1798,
      -1,    15,    -1,    -1,    -1,    -1,    -1,    -1,   355,    23,
      -1,    -1,    -1,    -1,    -1,   139,  2886,    -1,  2228,    -1,
      -1,  2231,    -1,    -1,  2894,    -1,    -1,  2897,  2898,    -1,
      -1,    -1,  2242,    -1,    -1,   159,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2258,    -1,
      -1,    -1,    -1,   177,   178,    -1,   403,    -1,    -1,    -1,
     184,    -1,    -1,  1862,    -1,    -1,    -1,    -1,    -1,  1868,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2290,    -1,    -1,    -1,    -1,    -1,   210,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2799,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2808,  2809,  2810,  2811,  2812,
      -1,  2814,  2815,    -1,  2817,  2818,  2819,  2820,  2821,    -1,
    2823,  2824,    -1,  2826,  2827,  2828,  2829,  2830,    -1,  2832,
    2833,    -1,  2835,   257,    -1,    -1,    -1,    -1,    20,    21,
      22,    -1,  2845,  2846,  2354,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2856,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  3032,    -1,    -1,    -1,    -1,  2377,    -1,    -1,
      -1,    53,    54,    -1,    -1,    57,  1975,    -1,    -1,    -1,
      -1,  1980,    64,  3053,    -1,    -1,    68,    -1,    -1,   313,
      72,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      82,    83,    -1,   327,    -1,    -1,    -1,    -1,    90,  2008,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2016,    -1,   101,
      -1,    -1,    -1,  2022,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   360,    -1,   120,   121,
      -1,    19,   124,    -1,    -1,    -1,    -1,  2457,    -1,    -1,
    2049,    -1,    -1,    -1,    -1,    33,    -1,  2056,    -1,    -1,
      -1,    -1,   144,  2473,   278,    -1,    -1,   281,    -1,    -1,
    2480,    -1,    -1,  3143,  3144,    -1,  3146,    -1,  3148,  3149,
      -1,    -1,  3152,    -1,    -1,    -1,   168,    -1,    -1,    -1,
      -1,    -1,  2502,    71,    72,    -1,    -1,    -1,    -1,    77,
    3003,  2511,    -1,    -1,    -1,  2515,    -1,    -1,    -1,  3012,
      -1,    -1,    -1,    -1,    -1,   197,    -1,    -1,  3021,    -1,
    3023,    -1,   100,   101,  3027,    -1,   208,    -1,    -1,    -1,
      -1,    -1,   110,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  3214,    -1,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,   387,    -1,    17,    -1,    19,    -1,   261,
      -1,   263,    -1,    -1,    -1,    -1,    -1,   269,   270,    -1,
      -1,    -1,    -1,  3263,    -1,    -1,    -1,    -1,    -1,    -1,
     178,    -1,    -1,    -1,    -1,   287,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2623,    -1,   193,  2626,   299,    -1,    -1,
      -1,    63,    -1,    -1,    -1,  2635,    -1,  2226,  3131,    -1,
    3133,    -1,  3135,    -1,    -1,  3138,   214,  3140,    -1,    -1,
      -1,  2651,    -1,    -1,  2654,    -1,    -1,   329,    -1,   331,
      -1,  2661,    -1,    -1,  2664,  2665,    -1,    -1,    -1,    -1,
    2259,   239,   344,    -1,    -1,    -1,    -1,    -1,   110,    -1,
      -1,    -1,    -1,   355,    -1,    -1,    -1,    -1,    -1,   257,
      -1,    -1,    -1,    -1,   126,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2705,  2706,  2296,  2297,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   389,    -1,    -1,
      -1,  2310,    -1,    -1,    -1,    -1,  2315,  2316,    -1,    -1,
      -1,    -1,  2321,  2322,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   313,   178,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   324,    -1,    -1,    -1,
      -1,  2761,    -1,    -1,    -1,    -1,   198,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2365,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2376,   220,    -1,
      -1,    -1,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,   387,
      -1,   389,    -1,    -1,    -1,   257,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2429,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2453,  2865,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2481,    -1,    -1,    -1,    -1,  2486,    -1,  2899,
      -1,    -1,   334,  2492,    -1,    -1,    -1,    -1,  2497,    -1,
    2910,    -1,  2501,    -1,  2503,    -1,  2505,    -1,    -1,  2508,
      -1,  2510,    -1,    -1,    -1,    -1,    -1,    -1,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,   387,    -1,    20,    21,    22,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2973,    -1,    -1,    -1,  2977,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    19,    -1,    -1,
      53,    54,    -1,    -1,    57,    -1,    -1,    60,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    68,    -1,    -1,    -1,    72,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    82,
      83,    19,    -1,    -1,    -1,    -1,    -1,    90,    91,    61,
      -1,    -1,    -1,    -1,  3034,  3035,    -1,  3037,   101,    -1,
      -1,    -1,  3042,  3043,    -1,   108,    -1,    -1,    -1,  3049,
      -1,    -1,    -1,   116,    -1,    -1,    -1,   120,   121,    -1,
      -1,   124,    -1,    61,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    19,    -1,    -1,   110,    -1,
      -1,   144,    -1,    -1,    -1,    -1,  3086,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   168,  2695,    -1,    -1,    -1,
      -1,    -1,   110,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      64,  3121,  2711,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   197,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   178,    -1,    -1,    -1,
      -1,    -1,    -1,    19,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   225,    -1,    -1,    -1,   110,  2756,    -1,    -1,
      -1,    -1,    -1,    -1,  2763,    -1,    -1,    -1,    -1,    -1,
     178,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,   261,    -1,
     263,  2790,    -1,  2792,    -1,    -1,   269,   270,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3219,
     252,    -1,    -1,   286,   287,   257,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   178,   298,   299,    -1,  3238,    -1,
      -1,    -1,    -1,    -1,   110,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  3252,    -1,   252,  3255,    -1,    -1,    -1,   257,
      -1,    -1,    -1,    -1,   178,    -1,   329,    -1,   331,   183,
      -1,    -1,    -1,    -1,  2863,    -1,    -1,    -1,    -1,    -1,
    2869,    -1,    -1,   346,  2873,   348,    -1,    -1,    -1,    -1,
     322,    -1,   355,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2889,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   178,   257,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   389,    -1,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,   387,    -1,    -1,  2947,  2948,
      -1,    -1,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,   387,
     334,   257,    -1,    19,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,   387,    19,    -1,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,   387,    -1,  3064,   102,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   110,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,   387,   183,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   110,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   178,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
     387,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  3182,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   178,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3206,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   257,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  3253,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   257,    -1,    -1,  3274,    -1,    -1,  3277,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   387,   388,    -1,    -1,
      -1,    -1,    -1,    -1,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,   387,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,    44,    -1,    -1,    47,    -1,    -1,    50,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    64,    -1,    -1,    -1,    -1,    -1,    70,
      71,    -1,    -1,    -1,    75,    76,    77,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    92,    -1,    94,    95,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   104,   105,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   140,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   153,    -1,    -1,    -1,    -1,    -1,   159,    -1,
      -1,    -1,   163,    -1,    -1,    -1,   167,   168,    -1,    -1,
      -1,    -1,   173,   174,    -1,    -1,   177,    -1,    -1,    -1,
      -1,    -1,   183,    -1,    -1,    -1,    -1,    -1,   189,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   200,
      -1,    -1,    -1,    -1,   205,   206,   207,    -1,    -1,   210,
     211,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   223,    -1,    -1,    -1,   227,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   249,    -1,
     251,   252,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   264,    -1,   266,    -1,    44,    -1,    -1,
      47,    -1,   273,    50,    -1,    -1,   277,    -1,    -1,    -1,
     281,    -1,   283,   284,    -1,   286,    -1,    -1,    -1,    -1,
     291,    -1,    -1,    -1,    71,    -1,    -1,    -1,    75,    76,
      77,    -1,    -1,    -1,    -1,    -1,   307,    -1,    85,    -1,
      87,    -1,   313,    -1,    -1,    92,    -1,    94,    95,    96,
      -1,    -1,    -1,    -1,    -1,   102,    -1,   104,    -1,    -1,
      -1,   332,    -1,   334,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   347,    -1,   349,    -1,
      -1,    -1,    -1,    -1,    -1,   356,    -1,    -1,   359,   360,
      -1,    -1,   139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   159,    -1,    -1,    -1,    -1,    -1,    -1,   390,
      -1,   168,    -1,   170,   171,    -1,   173,   174,   399,    -1,
     177,    -1,    -1,    -1,   181,    -1,   183,    -1,    -1,    -1,
      -1,    -1,   189,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   210,   211,    -1,    -1,    -1,   215,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   223,    -1,    -1,    -1,
     227,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   249,    -1,   251,    -1,    -1,    -1,    -1,    -1,
      -1,   258,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   284,    -1,   286,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   313,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   332,    -1,   334,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   344,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   352,    -1,    -1,    -1,    -1,
      -1,   358,    -1,   360,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   399
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint16 yystos[] =
{
       0,    44,    47,    50,    64,    70,    71,    75,    76,    77,
      85,    92,    94,    95,   104,   105,   130,   140,   153,   159,
     163,   167,   168,   173,   174,   177,   183,   189,   200,   205,
     206,   207,   210,   211,   223,   227,   249,   251,   252,   264,
     266,   273,   277,   281,   283,   284,   286,   291,   307,   313,
     332,   334,   347,   349,   356,   359,   360,   390,   399,   406,
      72,    11,    58,    79,   109,   131,   135,   150,   340,   443,
       3,     4,   227,   340,   407,   448,   215,   221,   268,   296,
     351,   397,   450,   329,     4,    43,   122,   173,   174,   222,
     223,   284,   455,    30,   154,   169,   198,   203,   265,   309,
     318,   319,   422,   457,    33,    91,   101,   108,   200,   254,
     291,   324,   459,    43,    64,   122,   222,   334,   407,   470,
       4,    19,    43,    61,   110,   132,   178,   222,   232,   241,
     242,   252,   257,   343,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,   394,   401,   402,   409,   417,   418,   419,
     472,    35,   473,   409,    47,    50,    84,    92,   160,   220,
     253,   255,   284,   360,   408,   409,    70,   407,   475,   163,
     181,   476,    44,    47,    50,    71,    75,    76,    77,    85,
      87,    92,    94,    95,    96,   102,   104,   139,   159,   168,
     170,   171,   173,   174,   177,   181,   183,   189,   210,   211,
     215,   223,   227,   249,   251,   258,   284,   286,   313,   332,
     334,   344,   352,   358,   360,   399,   477,    91,   108,   528,
      19,    44,    47,    85,    92,   103,   104,   110,   139,   159,
     177,   178,   184,   210,   257,   313,   327,   360,   531,    72,
     409,    66,   327,   354,   619,    66,   327,   354,   618,    96,
     127,   213,   230,   300,   349,   360,   537,    15,     4,    49,
      52,    72,    91,   108,   114,   167,   190,   307,   337,   338,
     350,   354,   600,     5,    26,    29,   123,   139,   180,   238,
     256,   333,   391,   540,   267,   561,     5,    72,    96,   157,
     349,   399,   409,   562,     5,   563,    62,   146,   262,   277,
     351,   580,     4,    49,    70,    72,   209,   276,   327,   338,
     601,   327,   617,    72,   233,   393,   401,   403,   602,    42,
     222,   268,   340,   407,   417,   419,   603,     5,   349,   360,
     409,   606,    78,   193,   282,   293,   607,     4,   608,    96,
     580,     4,    70,   615,    66,   327,   354,   616,   222,   340,
     407,   620,    26,   123,   139,   238,   256,   398,   622,    55,
     108,   119,   152,   342,   644,   645,     4,    39,    51,    82,
     168,   214,   293,   303,   326,   335,   354,   436,     4,   139,
     237,   646,   340,   407,   648,    15,    23,   278,   281,   418,
     649,   267,   653,   340,   407,   654,     0,     5,   409,    64,
     407,   444,   310,     5,     4,   340,   407,   445,     5,    34,
     325,   446,   138,   407,   447,   395,   138,   407,   449,   407,
       4,   221,   280,   288,   453,   215,   351,   396,   397,   407,
     452,   409,   155,   201,   451,   227,   407,    86,   197,   288,
     407,   454,     5,   407,   407,   407,     4,   173,   174,   223,
     284,   456,     4,   407,   407,   407,   226,   281,   324,   460,
       5,   263,   461,     4,    33,   462,     5,   463,     5,   467,
       5,    33,   468,     4,    70,   469,   407,     8,     9,    10,
     407,   413,   414,   415,   416,   407,   407,    43,   122,   222,
     407,   471,   407,   222,   417,   419,   407,    37,   117,   142,
     143,   151,   175,   185,   424,   407,     4,   409,   409,   409,
     409,   409,   409,   409,   409,   409,   409,   129,     5,    72,
      58,    79,    96,   109,   131,   135,   150,   199,   480,   131,
     227,   482,   215,   221,   268,   296,   351,   396,   397,   407,
     464,   483,   329,   486,   193,   487,   154,   193,   203,   489,
      33,    71,    72,    77,   100,   101,   193,   214,   239,   313,
     324,   389,   417,   491,   407,   419,   494,    64,   334,   417,
     495,   322,   417,   419,   496,    35,   497,   417,   419,   498,
       4,   417,   419,   499,    48,    64,    89,   109,   129,   133,
     165,   166,   229,   240,   310,   311,   389,   503,   248,   353,
     509,    72,     5,    97,    66,   327,   354,   517,    66,   327,
     354,   516,     4,    96,   133,   501,     5,    71,   419,   500,
      15,    49,    72,    89,   190,   338,   354,   510,   580,    49,
      72,    89,   133,   209,   276,   327,   338,   354,   511,   327,
     515,    72,   268,   513,   328,    66,   327,   354,   514,    21,
     150,   275,   308,   518,    39,    51,    82,   168,   214,   293,
     303,   354,   519,   419,    97,    15,   220,   226,   526,   417,
     529,    72,    80,   532,    33,   533,    47,    95,   220,   534,
     168,   254,   299,   345,   535,   417,    17,    63,   126,   198,
     220,   334,   417,   536,     5,     5,   172,   292,   352,   417,
       4,     5,   172,   292,   417,     4,     4,   221,   539,     5,
       4,     4,   133,   407,     4,    49,    52,    72,   108,   114,
     167,   307,   337,   338,   350,   354,    72,    73,    74,    99,
     112,   128,   162,   172,   194,   204,   224,   250,   292,   297,
     314,   317,   421,     5,     4,   407,   409,     5,     5,   173,
     174,   284,   541,     5,   220,   556,     5,   543,     5,   129,
     173,   174,   220,   284,   311,   544,   102,   122,   215,   560,
       5,   555,     5,   220,   311,   558,     5,   220,   311,   559,
       5,   220,   557,     4,     5,   409,   409,   407,   407,     5,
       4,     5,    20,    65,    72,    81,    83,    88,    91,    97,
     101,   108,   116,   125,   144,   168,   186,   199,   200,   225,
     254,   268,   270,   286,   291,   299,   307,   329,   345,   346,
     348,   389,   564,    72,   108,   114,   209,   276,   350,   354,
     421,     5,     4,   202,   227,   235,   236,   276,   395,   420,
     407,   417,   407,   417,     5,   407,    43,   122,   407,   605,
     409,   407,   417,   419,   604,   407,   424,   407,     4,   418,
      59,    98,   158,   284,   609,     4,     4,   407,     4,   168,
     299,   610,     5,   417,     4,    43,   122,   407,   621,   407,
     106,    66,   133,   173,   174,   284,   315,   624,   133,   643,
      66,   129,   133,   173,   174,   178,   220,   279,   284,   311,
     315,   328,   625,   626,    66,   133,   315,   642,     5,    66,
     133,   315,   623,     4,    36,   118,   233,   614,    72,   409,
     439,    72,   409,   440,    72,   409,   441,    12,   137,   217,
     613,   407,    18,   234,   323,   409,   437,     4,   407,   261,
     407,   442,   407,    64,   311,     4,   407,   407,     4,   262,
     340,   652,     4,   331,   650,     4,   331,   651,     4,   424,
     138,   407,   655,   407,   407,     4,     5,   407,    11,   407,
     407,   409,   407,    32,   103,   184,   288,   294,   423,   423,
       4,   227,   407,   407,     4,     4,     4,   407,   407,   407,
     407,   407,   407,     4,   407,     4,   407,   407,     4,     4,
       4,     4,     4,     4,     4,     5,     5,   417,     4,     5,
       5,    70,   407,   407,   413,   415,   415,   417,   407,   407,
     407,   407,   407,   407,   407,   417,   419,   416,   407,   407,
     416,   407,     5,   310,   113,   215,   481,   395,   221,   288,
     484,   193,    86,   197,   288,   485,   155,   201,   465,   465,
       4,   488,     4,   490,    89,   324,   221,   296,   492,   203,
     493,   193,     4,   424,   407,   407,   417,   417,   424,   424,
     424,   417,   424,   407,   417,     4,   506,     4,   419,   504,
     226,     4,   187,   279,   360,   505,   226,   417,     4,   147,
     340,   508,     5,     5,   478,     4,   226,   149,   285,   410,
     407,     4,   512,   512,   512,   512,     4,     5,    20,    65,
      72,   101,   125,   144,   161,   168,   176,   239,   263,   268,
     270,   298,   299,   307,   329,   389,   574,     4,   226,     4,
       4,     4,   419,   216,   216,    72,   522,    72,   523,    72,
     524,    18,   234,   323,   520,   261,   525,   407,     5,   479,
     262,   527,   418,   424,     5,   417,   417,   417,   417,     4,
       4,     4,   409,     4,     4,   226,   407,   421,     5,   407,
     409,     4,    13,    14,    66,   218,   219,   304,   315,   316,
     353,    95,    95,    95,     5,   418,     5,     5,    13,    14,
      66,   218,   219,   304,   315,   316,   320,   353,    95,    95,
     178,    95,   178,   178,   183,   418,   547,   552,    95,   178,
       5,   545,     4,     4,    13,    66,   218,   304,   315,   353,
       5,   418,     5,    13,   178,   211,   429,   418,     5,     5,
     418,     4,   407,   418,    20,    21,    22,    53,    54,    57,
      60,    68,    72,    82,    83,    90,    91,   101,   108,   116,
     120,   121,   124,   144,   168,   197,   225,   261,   263,   269,
     270,   286,   287,   298,   299,   329,   331,   346,   348,   355,
     389,    72,    88,    97,   108,   144,   168,   225,   270,   299,
     346,   348,   321,     4,    32,   182,   248,   275,   567,     5,
      69,   115,   272,   289,   290,   392,   393,   573,   108,   565,
       4,    16,   299,   571,    43,   122,   222,   572,     4,     5,
      16,   243,   341,   407,   299,   573,   581,   139,   573,   582,
      38,    43,   122,   148,   222,   340,   407,   583,   417,   409,
     100,   108,   116,   134,   141,   168,   179,   225,   233,   286,
     299,   317,   586,    43,   122,   222,     5,   299,   330,   590,
      16,   136,   191,   243,   341,   591,   331,   409,   592,     5,
     108,   116,   349,    16,    16,     4,     5,   202,   420,   407,
     409,   407,   407,   407,   407,   407,   407,   407,   424,   407,
     407,   416,   407,     4,   424,     4,    43,   122,   222,   305,
     611,    43,   122,   222,   305,   612,     4,   106,     5,     5,
      95,    95,    95,     4,     5,     5,    95,     5,    95,   178,
      95,   178,   626,    66,   133,   178,   315,   630,    66,   133,
     315,   641,    95,   178,    66,   133,   315,   628,     4,    66,
     133,   315,   627,     5,     5,     4,     5,     5,     4,     4,
       5,     5,     5,   407,   323,   409,   438,   407,   407,   407,
     407,   407,     4,   407,   647,   407,   407,   418,    70,     4,
       4,     5,     4,     4,     5,     4,   106,   301,   425,   407,
     407,    11,     5,    11,   407,   407,    11,     4,    11,     4,
       4,   407,   407,   407,   407,   407,     4,   407,     5,   407,
      32,   407,   458,     5,     4,     4,    16,     4,   409,     4,
       4,   424,     5,   417,     4,   424,   407,   407,   407,   417,
     407,   416,   407,   407,     5,     5,   407,   419,   407,     4,
     417,   407,   424,   424,   425,   425,   425,   424,   416,   407,
     424,   407,   410,   507,   187,     5,     4,   424,   178,   178,
       4,     5,     4,     4,   407,   502,    41,    41,   407,    20,
      21,    22,    53,    54,    57,    64,    68,    72,    82,    83,
      90,   101,   120,   121,   124,   144,   168,   197,   208,   261,
     263,   269,   270,   287,   299,   329,   331,   344,   355,   389,
      72,   144,   176,   270,   329,   321,    32,   182,   248,   275,
     575,   407,   239,   407,   576,    16,   407,   298,   586,   298,
     239,   407,   577,   331,   578,    16,   107,   410,   407,   323,
     521,   407,     5,   425,     4,     4,    61,   417,     4,     5,
     538,   407,     5,     5,     5,   429,   429,   186,   306,   427,
       4,     4,     5,     5,   542,   542,   542,     5,     5,   312,
     312,     5,     5,     5,    16,   180,   428,   428,   427,     4,
       4,   427,     5,     5,   546,     5,   553,     5,   554,   553,
     554,   183,   388,   418,   550,     5,   549,     5,   553,   554,
       5,    13,    14,    66,   218,   219,   304,   315,   316,   320,
     353,     4,     4,     5,     5,   429,   427,     4,     5,     5,
       5,     5,     5,    13,     5,     5,   424,    90,   170,   259,
     260,   274,   321,   433,     6,     7,   407,   412,   275,   275,
     275,   116,    43,    72,   108,   116,   122,   144,   168,   186,
     225,   270,   286,   299,   331,   346,   348,   349,   389,   566,
     275,     5,    27,   122,   188,   275,   327,    28,   155,   344,
     116,    22,    54,    57,    90,   121,   124,   263,   298,     4,
      22,    54,    57,    60,    90,   121,   124,   263,   298,   329,
      43,   275,   275,   116,     5,   243,    27,   122,   261,    38,
     148,   340,   407,   156,   302,   310,   261,   281,   417,   586,
      43,   145,   261,   327,   281,   243,     5,     5,   286,    27,
     122,   261,     4,     5,     5,   243,    38,   148,   340,   407,
     586,   243,    60,   409,     4,     4,   407,     5,   353,    22,
      27,    53,    54,    56,    57,    68,    82,    83,    90,    93,
     111,   120,   121,   124,   156,   197,   263,   269,   287,   298,
     330,   331,   355,   403,   568,     4,   407,   407,   407,   407,
     407,   573,   417,     5,     4,     5,   407,   407,   417,   407,
     409,   407,   407,   573,     5,     5,   407,   407,   409,     5,
      16,     5,     5,   407,   407,   407,   407,   416,   407,   407,
       4,   407,   407,   122,   407,   407,   122,     4,    45,    46,
     195,   196,   228,   435,   435,    66,   133,   315,   638,    66,
     133,   315,   635,    66,   133,   315,   632,   435,     5,    66,
     133,   315,   629,    66,   133,   315,   640,    66,   133,   315,
     639,    66,   133,   315,   637,    66,   133,   315,   636,     5,
       5,    66,   133,   315,   631,     4,     5,     5,     4,    66,
     133,   315,   634,    66,   133,   315,   633,     5,     5,     4,
       5,     5,     4,   435,   435,   435,   407,   407,   407,   407,
     407,     4,   417,   407,   424,   418,     5,     5,    11,   407,
     417,   419,   407,    11,   407,   407,   407,    64,   407,     4,
     407,   407,     4,   407,   407,     5,   407,     5,   407,   458,
       5,     5,    50,   313,   466,     5,   409,   409,   417,   424,
       4,   407,     4,     4,     4,   424,   417,   407,   407,   407,
     407,   424,   417,   425,   416,   407,     4,   425,   407,     4,
     419,     5,    24,    25,   106,   426,     4,   417,   407,   407,
       4,   407,     5,    90,   170,   259,   260,   274,   321,   417,
     419,   275,   275,   275,    21,   275,   417,   275,    27,   122,
     188,   275,   327,    28,   155,   344,    21,   275,   275,   275,
      21,   275,    27,   122,   192,   261,   192,   156,   302,   310,
     261,   192,   261,   336,   586,   145,   192,   261,   327,     4,
     286,    27,   122,   192,   261,   586,   239,    16,   400,   407,
     407,   407,   407,   407,   407,   226,     4,   407,   407,    20,
     271,   530,     4,     4,   407,   429,   429,   429,     4,   429,
     429,   429,    13,    14,    66,   218,   219,   304,   315,   316,
     353,   429,     5,   428,   429,   429,   429,   429,   429,     4,
     429,   429,     4,   428,    13,    14,    66,   218,   219,   304,
     315,   316,   353,     5,    13,    14,    66,   218,   219,   304,
     315,   316,   320,   353,    13,    14,    66,   218,   219,   304,
     315,   316,   353,     5,   548,     5,   551,     5,     5,    13,
      14,    66,   218,   219,   304,   315,   316,   320,   353,     5,
      13,    14,    66,   218,   219,   304,   315,   316,   320,   353,
     312,     5,     5,     5,   428,   428,   427,     4,     4,   427,
       5,     4,     4,   429,   429,     4,   429,   429,     5,   429,
      13,     5,   429,     5,     5,   409,   417,   419,     5,   407,
     407,     5,   407,     5,   412,   116,   225,   286,   116,   225,
     286,     5,   407,   409,     4,    27,    40,    53,    67,    68,
     233,   244,   245,   246,   247,   339,   430,     5,   407,   417,
     409,   409,     5,     5,   412,   275,   275,    21,   275,    21,
     275,   275,    21,   275,   357,   357,     4,     4,     4,     4,
     566,     4,     4,     4,   357,   357,     4,     5,     4,   407,
       5,   407,     5,   412,   409,   430,   417,   417,   407,     5,
      27,    53,    56,    68,    93,   111,   156,   403,   431,     4,
     417,   407,   424,   409,     5,   417,   417,   407,   409,   409,
     430,   417,   417,   407,   409,     5,   407,     5,   407,   261,
     261,   407,   407,   261,   407,   261,   407,   407,     4,   569,
     407,   261,   261,   407,   407,   407,   261,   407,    61,   407,
     407,   407,    61,   407,     5,   353,   407,   570,   407,   407,
     261,   407,   407,   407,   407,   417,   424,     5,     4,     4,
     407,   407,   424,   407,   407,   407,   417,   573,   407,   407,
       5,     4,   407,   407,   407,   407,     5,     5,     4,     5,
       5,     4,     5,     5,     4,   435,     5,     5,     4,     5,
       5,     4,     5,     5,     4,     5,     5,     4,     5,     5,
       4,     4,     4,     5,     5,     4,     4,     5,     5,     4,
       5,     5,     4,   407,   407,   407,   407,   424,   407,   417,
     419,   407,   424,   407,   407,   407,   407,   407,     5,   407,
     407,   407,     4,   407,   407,     5,   407,     5,   407,   458,
       4,     4,     4,   417,     4,   424,     4,   407,   424,   154,
     203,   422,   407,   422,   425,   424,   417,   407,   407,     4,
     407,   417,   417,   407,   410,     5,     5,     5,     5,     5,
     102,   417,   424,   417,   417,   417,   417,   419,   417,   424,
     417,   417,   417,   419,   417,   417,   417,   417,   419,   417,
     417,   417,   407,   417,   417,   417,   417,   417,   417,   417,
     417,   102,   407,   407,     4,   407,     5,   407,   429,     5,
       5,     5,   427,     4,     4,     5,     5,   429,   428,     4,
     429,     5,     5,     5,   428,   428,   427,     4,     4,     5,
     312,     5,     5,     5,   428,   428,   427,     4,     4,   427,
       5,     5,     5,     5,   428,   428,   427,     4,     4,     5,
      13,    14,    66,   218,   219,   304,   315,   316,   353,    13,
      14,    66,   218,   219,   304,   315,   316,   353,    13,    14,
      66,   218,   219,   304,   315,   316,   353,   312,     5,     5,
       5,   428,   428,   427,     4,     4,   427,     5,   312,     5,
       5,     5,   428,   428,   427,     4,     4,   427,     5,   428,
       4,     4,   428,     4,     4,   429,     5,   429,     5,     5,
     424,   417,   407,   407,   417,   407,     5,   412,     5,   417,
     409,   430,     5,   417,   424,     5,   412,   407,   407,   407,
     407,   407,   407,   407,   407,   407,     4,     4,     5,     4,
       4,   407,   417,   407,     5,   412,   409,   430,   424,   424,
     424,   407,   416,   424,   424,   407,   424,   424,   407,   407,
     407,   407,   407,   407,   407,   407,   407,   407,   579,   587,
     407,   407,   407,   407,   407,   407,   407,   407,   353,   407,
     407,   407,   353,   407,   407,   417,     5,   407,   407,   407,
     407,     4,     4,   424,   425,     5,     5,   416,   407,     4,
     424,   417,     4,   435,   435,   435,   435,   435,   435,   435,
     435,   435,   412,   407,   407,   407,   424,   407,   416,   407,
     407,    11,     5,     5,   407,   407,   407,   407,     5,   407,
       4,   407,     4,     4,     4,   424,     4,     4,   417,   407,
     407,   425,   426,   407,     5,   407,   417,   419,     5,     5,
       5,     5,     5,   417,   424,   426,   426,   426,   424,   426,
     425,   426,   426,   424,   426,   426,   426,   424,   426,   426,
     424,   417,   424,   426,   424,   426,   426,   424,   426,   424,
     417,     4,   417,   419,     5,   407,     4,   429,   429,   428,
       4,   428,   428,     4,     4,   428,     4,   428,     5,     5,
       5,   428,   428,   427,     4,     4,     5,     5,     5,     5,
     428,   428,   427,     4,     4,     5,     5,     5,     5,   428,
     428,   427,     4,     4,     5,   428,   429,   429,   429,   429,
     429,     4,   429,   429,     4,   428,   428,   429,   429,   429,
     429,   429,     4,   429,   429,     4,   428,   428,     4,     4,
       4,   429,   429,   418,   426,     4,   417,   426,   407,   417,
       4,   426,   426,   417,     4,   407,   407,   407,   407,   407,
     407,   407,   407,   407,   407,   407,   417,   426,   407,   417,
       4,   416,   416,   425,   417,   416,   416,   417,   417,   416,
     416,   407,   407,   407,   407,   407,   407,   412,   407,   407,
     407,    60,    72,   101,   144,   329,   331,   389,   584,   585,
     586,   598,   599,   412,   407,   407,   407,   407,   412,   407,
     407,     5,   407,   407,   407,     5,   407,   407,   424,   407,
     353,   411,   412,   407,   407,   425,   409,   417,   417,   425,
     424,     4,   407,   416,   407,    64,   407,     5,     5,     4,
       4,   407,   407,     4,   407,     4,     4,     4,   422,   426,
       5,   424,     4,     5,     4,     5,   417,     5,   424,   425,
     426,   425,   425,   425,   425,   424,     5,   424,     4,   407,
     429,   428,   428,     4,   428,   429,   429,   429,   429,   429,
       4,   429,   429,   428,   429,   429,   429,   429,   429,     4,
     429,   429,   428,   429,   429,   429,   429,   429,     4,   429,
     429,   428,   429,   428,     4,   429,   429,   428,     4,   429,
     428,   424,   417,   426,     4,   424,   407,   424,   407,   407,
     407,   426,     4,   424,   407,   416,     5,   353,   426,   407,
     416,   426,   426,   417,   407,     4,   432,   432,   407,   407,
     432,   412,   432,   587,   417,   404,   404,   404,   404,   404,
     404,   404,   585,   404,   412,   432,   432,   407,   407,   412,
       4,     5,   407,   587,   407,   407,   407,   587,   407,   416,
     407,     5,   587,   407,   432,   409,   588,   589,   424,   424,
     409,   425,     4,     5,   407,     5,     4,     4,     4,     4,
       4,     4,     4,     4,   407,     4,    34,   212,   325,   474,
     417,     5,    34,   212,   325,   434,   417,     4,   474,   407,
     428,   428,   429,   428,   429,   428,   429,   429,   428,   429,
     428,   407,   426,   417,   417,   407,   417,   407,   417,   417,
     407,     5,   417,   426,     4,   587,   587,   411,   407,   587,
       4,   587,   424,   566,     5,     4,     5,     5,     5,     4,
     409,     4,   587,   587,   411,   407,     4,     5,   587,   587,
     587,   407,   417,   587,   587,   587,   588,   595,   596,   586,
     593,   594,   409,     4,     5,     5,     4,     4,     4,   215,
     351,   397,   407,   464,   474,     4,   417,   474,     4,   429,
     429,   429,   429,   429,   418,   426,   426,   407,   426,     4,
     426,   426,   407,   426,   407,   587,   587,     4,   407,   587,
       5,     4,   407,   587,     4,   407,   587,   587,   424,   595,
     597,   598,   404,   594,     5,     5,   407,   465,   407,   465,
     424,   426,     4,   417,   419,     4,   412,   411,   407,     5,
     407,   411,   407,   417,   598,   409,     5,     5,   407,   407,
     407,   407,   434,     5,   417,   419,   424,   417,   419,   587,
     407,     4,   587,   407,   426,     5,     5,   407,     5,   407,
     424,   424,     4,   587,     4,     5,     5,     5,   411,   411,
     587,   587,   587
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
#line 515 "frame/parser.Y"
    {fr->bgColorCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 5:
#line 516 "frame/parser.Y"
    {fr->useBgColorCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 7:
#line 518 "frame/parser.Y"
    {fr->centerCmd();;}
    break;

  case 8:
#line 519 "frame/parser.Y"
    {fr->clearCmd();;}
    break;

  case 10:
#line 521 "frame/parser.Y"
    {fr->colorbarTagCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 17:
#line 528 "frame/parser.Y"
    {fr->DATASECCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 23:
#line 534 "frame/parser.Y"
    {fr->hideCmd();;}
    break;

  case 24:
#line 535 "frame/parser.Y"
    {fr->highliteCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 25:
#line 536 "frame/parser.Y"
    {fr->highliteColorCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 29:
#line 540 "frame/parser.Y"
    {fr->irafAlignCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 38:
#line 549 "frame/parser.Y"
    {fr->nanColorCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 42:
#line 553 "frame/parser.Y"
    {fr->queryCursorCmd();;}
    break;

  case 45:
#line 556 "frame/parser.Y"
    {fr->resetCmd();;}
    break;

  case 51:
#line 562 "frame/parser.Y"
    {fr->showCmd();;}
    break;

  case 53:
#line 564 "frame/parser.Y"
    {fr->threadsCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 55:
#line 566 "frame/parser.Y"
    {fr->unloadFitsCmd();;}
    break;

  case 57:
#line 568 "frame/parser.Y"
    {fr->msg("Frame 1.0");;}
    break;

  case 62:
#line 575 "frame/parser.Y"
    {(yyval.real)=(yyvsp[(1) - (1)].real);;}
    break;

  case 63:
#line 576 "frame/parser.Y"
    {(yyval.real)=(yyvsp[(1) - (1)].integer);;}
    break;

  case 64:
#line 579 "frame/parser.Y"
    {yydebug=(yyvsp[(1) - (1)].integer);;}
    break;

  case 65:
#line 580 "frame/parser.Y"
    {DebugMosaic=(yyvsp[(2) - (2)].integer);;}
    break;

  case 66:
#line 581 "frame/parser.Y"
    {yydebug=(yyvsp[(2) - (2)].integer);;}
    break;

  case 67:
#line 582 "frame/parser.Y"
    {DebugPerf=(yyvsp[(2) - (2)].integer);;}
    break;

  case 68:
#line 583 "frame/parser.Y"
    {DebugWCS=(yyvsp[(2) - (2)].integer);;}
    break;

  case 69:
#line 584 "frame/parser.Y"
    {DebugBin=(yyvsp[(2) - (2)].integer);;}
    break;

  case 70:
#line 585 "frame/parser.Y"
    {DebugBlock=(yyvsp[(2) - (2)].integer);;}
    break;

  case 71:
#line 586 "frame/parser.Y"
    {DebugCompress=(yyvsp[(2) - (2)].integer);;}
    break;

  case 72:
#line 587 "frame/parser.Y"
    {DebugCrop=(yyvsp[(2) - (2)].integer);;}
    break;

  case 73:
#line 588 "frame/parser.Y"
    {DebugGZ=(yyvsp[(2) - (2)].integer);;}
    break;

  case 74:
#line 589 "frame/parser.Y"
    {DebugRGB=(yyvsp[(2) - (2)].integer);;}
    break;

  case 75:
#line 592 "frame/parser.Y"
    {(yyval.integer)=((yyvsp[(1) - (1)].integer) ? 1 : 0);;}
    break;

  case 76:
#line 594 "frame/parser.Y"
    {(yyval.integer)=1;;}
    break;

  case 77:
#line 595 "frame/parser.Y"
    {(yyval.integer)=1;;}
    break;

  case 78:
#line 596 "frame/parser.Y"
    {(yyval.integer)=1;;}
    break;

  case 79:
#line 597 "frame/parser.Y"
    {(yyval.integer)=1;;}
    break;

  case 80:
#line 599 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 81:
#line 600 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 82:
#line 601 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 83:
#line 602 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 84:
#line 605 "frame/parser.Y"
    {(yyval.integer) = Base::ROOTBASE;;}
    break;

  case 85:
#line 606 "frame/parser.Y"
    {(yyval.integer) = Base::ROOTBASE;;}
    break;

  case 86:
#line 607 "frame/parser.Y"
    {(yyval.integer) = Base::FULLBASE;;}
    break;

  case 87:
#line 608 "frame/parser.Y"
    {(yyval.integer) = Base::ROOT;;}
    break;

  case 88:
#line 609 "frame/parser.Y"
    {(yyval.integer) = Base::FULL;;}
    break;

  case 89:
#line 612 "frame/parser.Y"
    {(yyval.real) = 0;;}
    break;

  case 90:
#line 613 "frame/parser.Y"
    {(yyval.real) = (yyvsp[(1) - (1)].real);;}
    break;

  case 91:
#line 616 "frame/parser.Y"
    {(yyval.real) = zeroTWOPI(degToRad((yyvsp[(1) - (1)].real)));;}
    break;

  case 92:
#line 617 "frame/parser.Y"
    {(yyval.real) = zeroTWOPI(degToRad((yyvsp[(1) - (1)].real)));;}
    break;

  case 93:
#line 618 "frame/parser.Y"
    {(yyval.real)=(yyvsp[(1) - (1)].real);;}
    break;

  case 94:
#line 621 "frame/parser.Y"
    {(yyval.real) = parseSEXStr((yyvsp[(1) - (1)].str));;}
    break;

  case 95:
#line 624 "frame/parser.Y"
    {(yyval.real) = parseHMSStr((yyvsp[(1) - (1)].str));;}
    break;

  case 96:
#line 627 "frame/parser.Y"
    {(yyval.real) = parseDMSStr((yyvsp[(1) - (1)].str));;}
    break;

  case 97:
#line 631 "frame/parser.Y"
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
#line 643 "frame/parser.Y"
    {
	  Vector r = Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real));
	  (yyval.vector)[0] = r[0];
	  (yyval.vector)[1] = r[1];
	  (yyval.vector)[2] = r[2];
	;}
    break;

  case 99:
#line 650 "frame/parser.Y"
    {
	  Vector r = Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real));
	  (yyval.vector)[0] = r[0];
	  (yyval.vector)[1] = r[1];
	  (yyval.vector)[2] = r[2];
	;}
    break;

  case 100:
#line 657 "frame/parser.Y"
    {
	  (yyval.vector)[0] = (yyvsp[(1) - (2)].real);
	  (yyval.vector)[1] = (yyvsp[(2) - (2)].real);
	  (yyval.vector)[2] = 1;
	;}
    break;

  case 101:
#line 664 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::IMAGE;;}
    break;

  case 102:
#line 665 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::PHYSICAL;;}
    break;

  case 103:
#line 666 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::DETECTOR;;}
    break;

  case 104:
#line 667 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::AMPLIFIER;;}
    break;

  case 105:
#line 668 "frame/parser.Y"
    {(yyval.integer) = (Coord::CoordSystem)(yyvsp[(1) - (1)].integer);;}
    break;

  case 106:
#line 671 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCS;;}
    break;

  case 107:
#line 672 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSA;;}
    break;

  case 108:
#line 673 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSB;;}
    break;

  case 109:
#line 674 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSC;;}
    break;

  case 110:
#line 675 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSD;;}
    break;

  case 111:
#line 676 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSE;;}
    break;

  case 112:
#line 677 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSF;;}
    break;

  case 113:
#line 678 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSG;;}
    break;

  case 114:
#line 679 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSH;;}
    break;

  case 115:
#line 680 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSI;;}
    break;

  case 116:
#line 681 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSJ;;}
    break;

  case 117:
#line 682 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSK;;}
    break;

  case 118:
#line 683 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSL;;}
    break;

  case 119:
#line 684 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSM;;}
    break;

  case 120:
#line 685 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSN;;}
    break;

  case 121:
#line 686 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSO;;}
    break;

  case 122:
#line 687 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSP;;}
    break;

  case 123:
#line 688 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSQ;;}
    break;

  case 124:
#line 689 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSR;;}
    break;

  case 125:
#line 690 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSS;;}
    break;

  case 126:
#line 691 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCST;;}
    break;

  case 127:
#line 692 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSU;;}
    break;

  case 128:
#line 693 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSV;;}
    break;

  case 129:
#line 694 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSW;;}
    break;

  case 130:
#line 695 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSX;;}
    break;

  case 131:
#line 696 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSY;;}
    break;

  case 132:
#line 697 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCSZ;;}
    break;

  case 133:
#line 698 "frame/parser.Y"
    {(yyval.integer) = currentCoord = Coord::WCS0;;}
    break;

  case 134:
#line 701 "frame/parser.Y"
    {(yyval.integer) = Coord::CANVAS;;}
    break;

  case 135:
#line 702 "frame/parser.Y"
    {(yyval.integer) = Coord::PANNER;;}
    break;

  case 136:
#line 705 "frame/parser.Y"
    {(yyval.integer) = FitsMask::NONZERO;;}
    break;

  case 137:
#line 706 "frame/parser.Y"
    {(yyval.integer) = FitsMask::ZERO;;}
    break;

  case 138:
#line 707 "frame/parser.Y"
    {(yyval.integer) = FitsMask::NONZERO;;}
    break;

  case 139:
#line 708 "frame/parser.Y"
    {(yyval.integer) = FitsMask::NaN;;}
    break;

  case 140:
#line 709 "frame/parser.Y"
    {(yyval.integer) = FitsMask::NONNaN;;}
    break;

  case 141:
#line 710 "frame/parser.Y"
    {(yyval.integer) = FitsMask::RANGE;;}
    break;

  case 142:
#line 711 "frame/parser.Y"
    {(yyval.integer) = FitsMask::LOGICALAND;;}
    break;

  case 143:
#line 714 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SOURCE;;}
    break;

  case 144:
#line 715 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SOURCE;;}
    break;

  case 145:
#line 716 "frame/parser.Y"
    {(yyval.integer) = FitsMask::MULTIPLY;;}
    break;

  case 146:
#line 717 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SCREEN;;}
    break;

  case 147:
#line 718 "frame/parser.Y"
    {(yyval.integer) = FitsMask::OVERLAY;;}
    break;

  case 148:
#line 719 "frame/parser.Y"
    {(yyval.integer) = FitsMask::DARKEN;;}
    break;

  case 149:
#line 720 "frame/parser.Y"
    {(yyval.integer) = FitsMask::LIGHTEN;;}
    break;

  case 150:
#line 721 "frame/parser.Y"
    {(yyval.integer) = FitsMask::COLOR_DODGE;;}
    break;

  case 151:
#line 722 "frame/parser.Y"
    {(yyval.integer) = FitsMask::COLOR_BURN;;}
    break;

  case 152:
#line 723 "frame/parser.Y"
    {(yyval.integer) = FitsMask::HARD_LIGHT;;}
    break;

  case 153:
#line 724 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SOFT_LIGHT;;}
    break;

  case 154:
#line 725 "frame/parser.Y"
    {(yyval.integer) = FitsMask::DIFFERENCE;;}
    break;

  case 155:
#line 726 "frame/parser.Y"
    {(yyval.integer) = FitsMask::EXCLUSION;;}
    break;

  case 156:
#line 727 "frame/parser.Y"
    {(yyval.integer) = FitsMask::HUE;;}
    break;

  case 157:
#line 728 "frame/parser.Y"
    {(yyval.integer) = FitsMask::SATURATION;;}
    break;

  case 158:
#line 729 "frame/parser.Y"
    {(yyval.integer) = FitsMask::COLOR;;}
    break;

  case 159:
#line 730 "frame/parser.Y"
    {(yyval.integer) = FitsMask::LUMINOSITY;;}
    break;

  case 160:
#line 733 "frame/parser.Y"
    {(yyval.integer) = FrScale::LINEARSCALE;;}
    break;

  case 161:
#line 734 "frame/parser.Y"
    {(yyval.integer) = FrScale::LOGSCALE;;}
    break;

  case 162:
#line 735 "frame/parser.Y"
    {(yyval.integer) = FrScale::POWSCALE;;}
    break;

  case 163:
#line 736 "frame/parser.Y"
    {(yyval.integer) = FrScale::SQRTSCALE;;}
    break;

  case 164:
#line 737 "frame/parser.Y"
    {(yyval.integer) = FrScale::SQUAREDSCALE;;}
    break;

  case 165:
#line 738 "frame/parser.Y"
    {(yyval.integer) = FrScale::ASINHSCALE;;}
    break;

  case 166:
#line 739 "frame/parser.Y"
    {(yyval.integer) = FrScale::SINHSCALE;;}
    break;

  case 167:
#line 740 "frame/parser.Y"
    {(yyval.integer) = FrScale::HISTEQUSCALE;;}
    break;

  case 168:
#line 741 "frame/parser.Y"
    {(yyval.integer) = FrScale::GHSSCALE;;}
    break;

  case 169:
#line 744 "frame/parser.Y"
    {(yyval.integer)=FrScale::SCAN;;}
    break;

  case 170:
#line 745 "frame/parser.Y"
    {(yyval.integer)=FrScale::SCAN;;}
    break;

  case 171:
#line 746 "frame/parser.Y"
    {(yyval.integer)=FrScale::SAMPLE;;}
    break;

  case 172:
#line 747 "frame/parser.Y"
    {(yyval.integer)=FrScale::DATAMIN;;}
    break;

  case 173:
#line 748 "frame/parser.Y"
    {(yyval.integer)=FrScale::IRAFMIN;;}
    break;

  case 174:
#line 751 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::ICRS;;}
    break;

  case 175:
#line 752 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::FK4;;}
    break;

  case 176:
#line 753 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::FK4;;}
    break;

  case 177:
#line 754 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::FK5;;}
    break;

  case 178:
#line 755 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::FK5;;}
    break;

  case 179:
#line 756 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::ICRS;;}
    break;

  case 180:
#line 757 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::GALACTIC;;}
    break;

  case 181:
#line 758 "frame/parser.Y"
    {(yyval.integer) = currentSky = Coord::ECLIPTIC;;}
    break;

  case 182:
#line 761 "frame/parser.Y"
    {(yyval.integer)=Coord::DEGREES;;}
    break;

  case 183:
#line 762 "frame/parser.Y"
    {(yyval.integer)=Coord::DEGREES;;}
    break;

  case 184:
#line 763 "frame/parser.Y"
    {(yyval.integer)=Coord::SEXAGESIMAL;;}
    break;

  case 185:
#line 766 "frame/parser.Y"
    {(yyval.integer)=Coord::DEGREE;;}
    break;

  case 186:
#line 767 "frame/parser.Y"
    {(yyval.integer)=Coord::DEGREE;;}
    break;

  case 187:
#line 768 "frame/parser.Y"
    {(yyval.integer)=Coord::ARCMIN;;}
    break;

  case 188:
#line 769 "frame/parser.Y"
    {(yyval.integer)=Coord::ARCSEC;;}
    break;

  case 189:
#line 772 "frame/parser.Y"
    {(yyval.integer) = Base::SHMID;;}
    break;

  case 190:
#line 773 "frame/parser.Y"
    {(yyval.integer) = Base::SHMID;;}
    break;

  case 191:
#line 774 "frame/parser.Y"
    {(yyval.integer) = Base::KEY;;}
    break;

  case 192:
#line 777 "frame/parser.Y"
    {;}
    break;

  case 193:
#line 778 "frame/parser.Y"
    {;}
    break;

  case 194:
#line 779 "frame/parser.Y"
    {;}
    break;

  case 195:
#line 782 "frame/parser.Y"
    {(yyval.integer) = Base::IMG;;}
    break;

  case 196:
#line 783 "frame/parser.Y"
    {(yyval.integer) = Base::IMG;;}
    break;

  case 197:
#line 784 "frame/parser.Y"
    {(yyval.integer) = Base::MASK;;}
    break;

  case 198:
#line 788 "frame/parser.Y"
    {(yyval.integer) = (yyvsp[(1) - (1)].integer) ? Marker::ARROW : Marker::NOEND;;}
    break;

  case 199:
#line 789 "frame/parser.Y"
    {(yyval.integer) = Marker::NOEND;;}
    break;

  case 200:
#line 790 "frame/parser.Y"
    {(yyval.integer) = Marker::ARROW;;}
    break;

  case 201:
#line 791 "frame/parser.Y"
    {(yyval.integer) = Marker::OPENARROW;;}
    break;

  case 202:
#line 792 "frame/parser.Y"
    {(yyval.integer) = Marker::CHEVRON;;}
    break;

  case 203:
#line 793 "frame/parser.Y"
    {(yyval.integer) = Marker::CIRCLE;;}
    break;

  case 204:
#line 794 "frame/parser.Y"
    {(yyval.integer) = Marker::OPENCIRCLE;;}
    break;

  case 205:
#line 795 "frame/parser.Y"
    {(yyval.integer) = Marker::BOX;;}
    break;

  case 206:
#line 796 "frame/parser.Y"
    {(yyval.integer) = Marker::OPENBOX;;}
    break;

  case 207:
#line 797 "frame/parser.Y"
    {(yyval.integer) = Marker::TRIANGLE;;}
    break;

  case 208:
#line 798 "frame/parser.Y"
    {(yyval.integer) = Marker::OPENTRIANGLE;;}
    break;

  case 209:
#line 799 "frame/parser.Y"
    {(yyval.integer) = Marker::BAR;;}
    break;

  case 210:
#line 802 "frame/parser.Y"
    {(yyval.integer) = Point::CIRCLE;;}
    break;

  case 211:
#line 803 "frame/parser.Y"
    {(yyval.integer) = Point::CIRCLE;;}
    break;

  case 212:
#line 804 "frame/parser.Y"
    {(yyval.integer) = Point::BOX;;}
    break;

  case 213:
#line 805 "frame/parser.Y"
    {(yyval.integer) = Point::DIAMOND;;}
    break;

  case 214:
#line 806 "frame/parser.Y"
    {(yyval.integer) = Point::CROSS;;}
    break;

  case 215:
#line 807 "frame/parser.Y"
    {(yyval.integer) = Point::EX;;}
    break;

  case 216:
#line 808 "frame/parser.Y"
    {(yyval.integer) = Point::ARROW;;}
    break;

  case 217:
#line 809 "frame/parser.Y"
    {(yyval.integer) = Point::BOXCIRCLE;;}
    break;

  case 218:
#line 810 "frame/parser.Y"
    {(yyval.integer) = Point::GLYPH;;}
    break;

  case 219:
#line 813 "frame/parser.Y"
    {(yyval.integer) = POINTSIZE;;}
    break;

  case 220:
#line 814 "frame/parser.Y"
    {(yyval.integer) = (yyvsp[(1) - (1)].integer);;}
    break;

  case 221:
#line 817 "frame/parser.Y"
    {(yyval.integer) = Marker::PANDA;;}
    break;

  case 222:
#line 818 "frame/parser.Y"
    {(yyval.integer) = Marker::HISTOGRAM;;}
    break;

  case 223:
#line 819 "frame/parser.Y"
    {(yyval.integer) = Marker::PLOT2D;;}
    break;

  case 224:
#line 820 "frame/parser.Y"
    {(yyval.integer) = Marker::PLOT3D;;}
    break;

  case 225:
#line 821 "frame/parser.Y"
    {(yyval.integer) = Marker::RADIAL;;}
    break;

  case 226:
#line 822 "frame/parser.Y"
    {(yyval.integer) = Marker::STATS;;}
    break;

  case 227:
#line 825 "frame/parser.Y"
    {(yyval.integer) = Marker::AVERAGE;;}
    break;

  case 228:
#line 826 "frame/parser.Y"
    {(yyval.integer) = Marker::AVERAGE;;}
    break;

  case 229:
#line 827 "frame/parser.Y"
    {(yyval.integer) = Marker::SUM;;}
    break;

  case 230:
#line 828 "frame/parser.Y"
    {(yyval.integer) = Marker::MEDIAN;;}
    break;

  case 231:
#line 831 "frame/parser.Y"
    {(yyval.integer) = FitsFile::NATIVE;;}
    break;

  case 232:
#line 832 "frame/parser.Y"
    {(yyval.integer) = FitsFile::NATIVE;;}
    break;

  case 233:
#line 833 "frame/parser.Y"
    {(yyval.integer) = FitsFile::BIG;;}
    break;

  case 234:
#line 834 "frame/parser.Y"
    {(yyval.integer) = FitsFile::BIG;;}
    break;

  case 235:
#line 835 "frame/parser.Y"
    {(yyval.integer) = FitsFile::LITTLE;;}
    break;

  case 236:
#line 836 "frame/parser.Y"
    {(yyval.integer) = FitsFile::LITTLE;;}
    break;

  case 241:
#line 843 "frame/parser.Y"
    {fr->set3dRenderMethodCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 242:
#line 844 "frame/parser.Y"
    {fr->set3dRenderBackgroundCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 244:
#line 846 "frame/parser.Y"
    {fr->set3dScaleCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 245:
#line 847 "frame/parser.Y"
    {fr->set3dSyncCmd((yyvsp[(2) - (2)].integer));}
    break;

  case 246:
#line 849 "frame/parser.Y"
    {/* needed for compatibility with old version of backup */;}
    break;

  case 247:
#line 852 "frame/parser.Y"
    {fr->set3dShadeCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 248:
#line 853 "frame/parser.Y"
    {fr->set3dShadeAmbientCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 249:
#line 854 "frame/parser.Y"
    {fr->set3dShadeStrengthCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 251:
#line 858 "frame/parser.Y"
    {fr->set3dShadeNormalCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 252:
#line 859 "frame/parser.Y"
    {fr->set3dShadeNormalStrengthCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 253:
#line 862 "frame/parser.Y"
    {fr->set3dBorderCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 254:
#line 863 "frame/parser.Y"
    {fr->set3dBorderColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 255:
#line 866 "frame/parser.Y"
    {fr->set3dCompassCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 256:
#line 867 "frame/parser.Y"
    {fr->set3dCompassColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 257:
#line 870 "frame/parser.Y"
    {fr->set3dHighliteCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 258:
#line 871 "frame/parser.Y"
    {fr->set3dHighliteColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 259:
#line 874 "frame/parser.Y"
    {fr->set3dViewCmd((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real));;}
    break;

  case 260:
#line 876 "frame/parser.Y"
    {fr->set3dViewPointCmd(Vector3d((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 262:
#line 880 "frame/parser.Y"
    {fr->binColsCmd((yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].str),(yyvsp[(4) - (4)].str));;}
    break;

  case 263:
#line 881 "frame/parser.Y"
    {fr->binDepthCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 266:
#line 884 "frame/parser.Y"
    {fr->binBufferSizeCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 268:
#line 886 "frame/parser.Y"
    {fr->binFilterCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 269:
#line 889 "frame/parser.Y"
    {fr->binAboutCmd();;}
    break;

  case 270:
#line 890 "frame/parser.Y"
    {fr->binAboutCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 271:
#line 893 "frame/parser.Y"
    {fr->binFactorCmd(Vector((yyvsp[(1) - (1)].real),(yyvsp[(1) - (1)].real)));;}
    break;

  case 272:
#line 894 "frame/parser.Y"
    {fr->binFactorCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 273:
#line 896 "frame/parser.Y"
    {fr->binFactorAboutCmd(Vector((yyvsp[(1) - (4)].real),(yyvsp[(1) - (4)].real)), Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 274:
#line 898 "frame/parser.Y"
    {fr->binFactorAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)), Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 275:
#line 899 "frame/parser.Y"
    {fr->binFactorToCmd(Vector((yyvsp[(2) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 276:
#line 900 "frame/parser.Y"
    {fr->binFactorToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 277:
#line 902 "frame/parser.Y"
    {fr->binFactorToAboutCmd(Vector((yyvsp[(2) - (5)].real),(yyvsp[(2) - (5)].real)), Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 278:
#line 904 "frame/parser.Y"
    {fr->binFactorToAboutCmd(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)), Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 279:
#line 907 "frame/parser.Y"
    {fr->binFunctionCmd(FitsHist::AVERAGE);;}
    break;

  case 280:
#line 908 "frame/parser.Y"
    {fr->binFunctionCmd(FitsHist::SUM);;}
    break;

  case 281:
#line 911 "frame/parser.Y"
    {fr->binToFitCmd();;}
    break;

  case 282:
#line 913 "frame/parser.Y"
    {fr->binCmd(Vector((yyvsp[(1) - (7)].real),(yyvsp[(2) - (7)].real)), (yyvsp[(5) - (7)].str), (yyvsp[(6) - (7)].str), (yyvsp[(7) - (7)].str));;}
    break;

  case 283:
#line 916 "frame/parser.Y"
    {fr->binCmd(Vector((yyvsp[(1) - (11)].real),(yyvsp[(2) - (11)].real)), (yyvsp[(3) - (11)].integer), Vector((yyvsp[(4) - (11)].real),(yyvsp[(5) - (11)].real)), (yyvsp[(8) - (11)].str), (yyvsp[(9) - (11)].str), (yyvsp[(10) - (11)].str), (yyvsp[(11) - (11)].str));;}
    break;

  case 284:
#line 918 "frame/parser.Y"
    {fr->binCmd(Vector((yyvsp[(1) - (8)].real),(yyvsp[(2) - (8)].real)), Vector((yyvsp[(4) - (8)].real),(yyvsp[(5) - (8)].real)), (yyvsp[(6) - (8)].str), (yyvsp[(7) - (8)].str), (yyvsp[(8) - (8)].str));;}
    break;

  case 285:
#line 921 "frame/parser.Y"
    {fr->binCmd(Vector((yyvsp[(1) - (12)].real),(yyvsp[(2) - (12)].real)), (yyvsp[(3) - (12)].integer), Vector((yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real)), Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    (yyvsp[(9) - (12)].str), (yyvsp[(10) - (12)].str), (yyvsp[(11) - (12)].str), (yyvsp[(12) - (12)].str));;}
    break;

  case 286:
#line 925 "frame/parser.Y"
    {fr->blockCmd(Vector((yyvsp[(1) - (1)].real),(yyvsp[(1) - (1)].real)));;}
    break;

  case 287:
#line 926 "frame/parser.Y"
    {fr->blockCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 289:
#line 928 "frame/parser.Y"
    {fr->blockNanZeroCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 290:
#line 931 "frame/parser.Y"
    {fr->blockToFitCmd();;}
    break;

  case 291:
#line 932 "frame/parser.Y"
    {fr->blockToCmd(Vector((yyvsp[(1) - (1)].real),(yyvsp[(1) - (1)].real)));;}
    break;

  case 292:
#line 933 "frame/parser.Y"
    {fr->blockToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 296:
#line 939 "frame/parser.Y"
    {fr->clipUserCmd((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real));;}
    break;

  case 297:
#line 940 "frame/parser.Y"
    {fr->clipUserCmd(NAN,NAN);;}
    break;

  case 299:
#line 943 "frame/parser.Y"
    {
	  // backward compatibility with backup
	;}
    break;

  case 300:
#line 948 "frame/parser.Y"
    {fr->clipScopeCmd(FrScale::GLOBAL);;}
    break;

  case 301:
#line 949 "frame/parser.Y"
    {fr->clipScopeCmd(FrScale::LOCAL);;}
    break;

  case 302:
#line 952 "frame/parser.Y"
    {fr->clipModeCmd((yyvsp[(1) - (1)].real));;}
    break;

  case 303:
#line 953 "frame/parser.Y"
    {fr->clipModeCmd(FrScale::MINMAX);;}
    break;

  case 304:
#line 954 "frame/parser.Y"
    {fr->clipModeCmd(FrScale::ZSCALE);;}
    break;

  case 305:
#line 955 "frame/parser.Y"
    {fr->clipModeCmd(FrScale::ZMAX);;}
    break;

  case 306:
#line 956 "frame/parser.Y"
    {fr->clipModeCmd(FrScale::USERCLIP);;}
    break;

  case 307:
#line 959 "frame/parser.Y"
    {fr->clipMinMaxCmd((FrScale::MinMaxMode)(yyvsp[(2) - (2)].integer),(yyvsp[(1) - (2)].integer));;}
    break;

  case 308:
#line 960 "frame/parser.Y"
    {fr->clipMinMaxModeCmd((FrScale::MinMaxMode)(yyvsp[(2) - (2)].integer));;}
    break;

  case 309:
#line 961 "frame/parser.Y"
    {fr->clipMinMaxSampleCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 310:
#line 962 "frame/parser.Y"
    {fr->clipMinMaxRescanCmd();;}
    break;

  case 311:
#line 965 "frame/parser.Y"
    {fr->clipZScaleCmd((yyvsp[(1) - (3)].real),(yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 312:
#line 967 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->clipZScaleContrastCmd((yyvsp[(2) - (2)].real));
        ;}
    break;

  case 313:
#line 972 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->clipZScaleSampleCmd((yyvsp[(2) - (2)].integer));
        ;}
    break;

  case 314:
#line 977 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->clipZScaleLineCmd((yyvsp[(2) - (2)].integer));
        ;}
    break;

  case 315:
#line 984 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(1) - (5)].integer), (yyvsp[(2) - (5)].real), (yyvsp[(3) - (5)].real), (yyvsp[(4) - (5)].integer), (yyvsp[(5) - (5)].integer));;}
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
    {fr->colormapCmd((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real),(yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real),(yyvsp[(6) - (9)].real),(yyvsp[(7) - (9)].real),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 319:
#line 992 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (7)].integer),(yyvsp[(3) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(yyvsp[(6) - (7)].str),(yyvsp[(7) - (7)].integer));;}
    break;

  case 323:
#line 999 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(1) - (5)].integer), (yyvsp[(2) - (5)].real), (yyvsp[(3) - (5)].real), (yyvsp[(4) - (5)].integer), (yyvsp[(5) - (5)].integer));;}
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
    {fr->colormapCmd((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real),(yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real),(yyvsp[(6) - (9)].real),(yyvsp[(7) - (9)].real),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 327:
#line 1007 "frame/parser.Y"
    {fr->colormapCmd((yyvsp[(2) - (7)].integer),(yyvsp[(3) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(yyvsp[(6) - (7)].str),(yyvsp[(7) - (7)].integer));;}
    break;

  case 328:
#line 1009 "frame/parser.Y"
    {fr->colorScaleCmd((FrScale::ColorScaleType)(yyvsp[(1) - (1)].integer));;}
    break;

  case 329:
#line 1010 "frame/parser.Y"
    {fr->colorScaleLogCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 330:
#line 1012 "frame/parser.Y"
    {fr->colorScaleGhsCmd((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real));;}
    break;

  case 331:
#line 1015 "frame/parser.Y"
    {(yyval.real)=(yyvsp[(1) - (1)].real);;}
    break;

  case 332:
#line 1016 "frame/parser.Y"
    {(yyval.real)=NAN;;}
    break;

  case 334:
#line 1020 "frame/parser.Y"
    {fr->contourDashListCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 341:
#line 1029 "frame/parser.Y"
    {fr->contourAuxNameCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 342:
#line 1030 "frame/parser.Y"
    {fr->contourAuxResetCmd((yyvsp[(2) - (2)].integer),-1);;}
    break;

  case 343:
#line 1031 "frame/parser.Y"
    {fr->contourAuxResetCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 344:
#line 1033 "frame/parser.Y"
    {fr->contourAuxStyleCmd((yyvsp[(2) - (8)].integer),(yyvsp[(3) - (8)].integer),(yyvsp[(4) - (8)].str),(yyvsp[(5) - (8)].integer),(yyvsp[(6) - (8)].integer),(yyvsp[(7) - (8)].integer),(yyvsp[(8) - (8)].integer));;}
    break;

  case 345:
#line 1035 "frame/parser.Y"
    {fr->contourAuxStyleCmd((yyvsp[(2) - (8)].integer),-1,(yyvsp[(4) - (8)].str),(yyvsp[(5) - (8)].integer),(yyvsp[(6) - (8)].integer),(yyvsp[(7) - (8)].integer),(yyvsp[(8) - (8)].integer));;}
    break;

  case 346:
#line 1039 "frame/parser.Y"
    {fr->contourCreateCmd((yyvsp[(1) - (13)].str),(yyvsp[(2) - (13)].integer),(yyvsp[(3) - (13)].integer),(FVContour::Method)(yyvsp[(4) - (13)].integer),(yyvsp[(5) - (13)].integer),(yyvsp[(6) - (13)].integer),(FrScale::ColorScaleType)(yyvsp[(7) - (13)].integer),(yyvsp[(8) - (13)].real),(FrScale::ClipMode)(yyvsp[(9) - (13)].integer),100,(FrScale::ClipScope)(yyvsp[(10) - (13)].integer),(yyvsp[(11) - (13)].real),(yyvsp[(12) - (13)].real),(yyvsp[(13) - (13)].str));;}
    break;

  case 347:
#line 1042 "frame/parser.Y"
    {fr->contourCreateCmd((yyvsp[(1) - (13)].str),(yyvsp[(2) - (13)].integer),(yyvsp[(3) - (13)].integer),(FVContour::Method)(yyvsp[(4) - (13)].integer),(yyvsp[(5) - (13)].integer),(yyvsp[(6) - (13)].integer),(FrScale::ColorScaleType)(yyvsp[(7) - (13)].integer),(yyvsp[(8) - (13)].real),FrScale::AUTOCUT,(yyvsp[(9) - (13)].real),(FrScale::ClipScope)(yyvsp[(10) - (13)].integer),(yyvsp[(11) - (13)].real),(yyvsp[(12) - (13)].real),(yyvsp[(13) - (13)].str));;}
    break;

  case 348:
#line 1045 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->contourCreateCmd((yyvsp[(1) - (12)].str),(yyvsp[(2) - (12)].integer),(yyvsp[(3) - (12)].integer),(FVContour::Method)(yyvsp[(4) - (12)].integer),(yyvsp[(5) - (12)].integer),(yyvsp[(6) - (12)].integer),(FrScale::ColorScaleType)(yyvsp[(7) - (12)].integer),(yyvsp[(8) - (12)].real),(FrScale::ClipMode)(yyvsp[(9) - (12)].integer),100,FrScale::LOCAL,(yyvsp[(10) - (12)].real),(yyvsp[(11) - (12)].real),(yyvsp[(12) - (12)].str));
	;}
    break;

  case 349:
#line 1051 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->contourCreateCmd((yyvsp[(1) - (12)].str),(yyvsp[(2) - (12)].integer),(yyvsp[(3) - (12)].integer),(FVContour::Method)(yyvsp[(4) - (12)].integer),(yyvsp[(5) - (12)].integer),(yyvsp[(6) - (12)].integer),(FrScale::ColorScaleType)(yyvsp[(7) - (12)].integer),(yyvsp[(8) - (12)].real),FrScale::AUTOCUT,(yyvsp[(9) - (12)].real),FrScale::LOCAL,(yyvsp[(10) - (12)].real),(yyvsp[(11) - (12)].real),(yyvsp[(12) - (12)].str));
	;}
    break;

  case 350:
#line 1056 "frame/parser.Y"
    {fr->contourCreatePolygonCmd();;}
    break;

  case 351:
#line 1059 "frame/parser.Y"
    {fr->contourDeleteCmd();;}
    break;

  case 352:
#line 1060 "frame/parser.Y"
    {fr->contourDeleteAuxCmd();;}
    break;

  case 353:
#line 1061 "frame/parser.Y"
    {fr->contourDeleteAuxCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 354:
#line 1064 "frame/parser.Y"
    {fr->contourLoadCmd((yyvsp[(1) - (1)].str));;}
    break;

  case 355:
#line 1065 "frame/parser.Y"
    {fr->contourLoadCmd((yyvsp[(1) - (4)].str),(yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 356:
#line 1067 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->contourLoadCmd((yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer),(yyvsp[(1) - (6)].str),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer));
	;}
    break;

  case 357:
#line 1073 "frame/parser.Y"
    {(yyval.integer) = FrScale::MINMAX;;}
    break;

  case 358:
#line 1074 "frame/parser.Y"
    {(yyval.integer) = FrScale::ZSCALE;;}
    break;

  case 359:
#line 1075 "frame/parser.Y"
    {(yyval.integer) = FrScale::ZMAX;;}
    break;

  case 360:
#line 1076 "frame/parser.Y"
    {(yyval.integer) = FrScale::USERCLIP;;}
    break;

  case 361:
#line 1079 "frame/parser.Y"
    {(yyval.integer) = FrScale::GLOBAL;;}
    break;

  case 362:
#line 1080 "frame/parser.Y"
    {(yyval.integer) = FrScale::LOCAL;;}
    break;

  case 363:
#line 1083 "frame/parser.Y"
    {(yyval.integer) = FVContour::SMOOTH;;}
    break;

  case 364:
#line 1084 "frame/parser.Y"
    {(yyval.integer) = FVContour::BLOCK;;}
    break;

  case 365:
#line 1087 "frame/parser.Y"
    {fr->contourPasteCmd((yyvsp[(1) - (1)].str));;}
    break;

  case 366:
#line 1088 "frame/parser.Y"
    {fr->contourPasteCmd((yyvsp[(1) - (4)].str),(yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 367:
#line 1090 "frame/parser.Y"
    {fr->contourPasteCmd((yyvsp[(1) - (6)].str),(yyvsp[(2) - (6)].str),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 368:
#line 1094 "frame/parser.Y"
    {fr->contourSaveCmd((yyvsp[(1) - (3)].str), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));;}
    break;

  case 369:
#line 1096 "frame/parser.Y"
    {fr->contourSaveAuxCmd((yyvsp[(2) - (4)].str),(Coord::CoordSystem)(yyvsp[(3) - (4)].integer),(Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 370:
#line 1098 "frame/parser.Y"
    {fr->contourSaveAuxCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].str),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 371:
#line 1101 "frame/parser.Y"
    {fr->contourStyleClearCmd();;}
    break;

  case 372:
#line 1102 "frame/parser.Y"
    {fr->contourStyleClearCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 373:
#line 1103 "frame/parser.Y"
    {fr->contourStyleCmd((yyvsp[(1) - (4)].integer),(yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer),0,0);;}
    break;

  case 374:
#line 1104 "frame/parser.Y"
    {fr->contourStyleCmd((yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].str),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 375:
#line 1107 "frame/parser.Y"
    {fr->cropCmd();;}
    break;

  case 376:
#line 1109 "frame/parser.Y"
    {fr->cropCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)), Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 377:
#line 1112 "frame/parser.Y"
    {fr->cropCenterCmd(Vector((yyvsp[(2) - (8)].vector)), (Coord::CoordSystem)(yyvsp[(3) - (8)].integer), (Coord::SkyFrame)(yyvsp[(4) - (8)].integer), Vector((yyvsp[(5) - (8)].real),(yyvsp[(6) - (8)].real)), (Coord::CoordSystem)(yyvsp[(7) - (8)].integer), (Coord::DistFormat)(yyvsp[(8) - (8)].integer));;}
    break;

  case 379:
#line 1114 "frame/parser.Y"
    {fr->cropBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 380:
#line 1115 "frame/parser.Y"
    {fr->cropMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 381:
#line 1116 "frame/parser.Y"
    {fr->cropEndCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 382:
#line 1119 "frame/parser.Y"
    {fr->crop3dCmd();;}
    break;

  case 383:
#line 1121 "frame/parser.Y"
    {fr->crop3dCmd((yyvsp[(1) - (4)].real), (yyvsp[(2) - (4)].real), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 384:
#line 1122 "frame/parser.Y"
    {fr->crop3dBeginCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 385:
#line 1123 "frame/parser.Y"
    {fr->crop3dMotionCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 386:
#line 1124 "frame/parser.Y"
    {fr->crop3dEndCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 387:
#line 1128 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)), (Coord::InternalSystem)(yyvsp[(1) - (3)].integer));;}
    break;

  case 388:
#line 1130 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 389:
#line 1131 "frame/parser.Y"
    {fr->crosshairCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 390:
#line 1132 "frame/parser.Y"
    {fr->crosshairWarpCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 391:
#line 1135 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)), (Coord::InternalSystem)(yyvsp[(3) - (5)].integer));;}
    break;

  case 392:
#line 1137 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)), (Coord::InternalSystem)(yyvsp[(2) - (4)].integer));;}
    break;

  case 393:
#line 1139 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(4) - (4)].vector)), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer));;}
    break;

  case 394:
#line 1141 "frame/parser.Y"
    {fr->crosshairCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer));;}
    break;

  case 395:
#line 1144 "frame/parser.Y"
    {fr->axesOrderCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 396:
#line 1147 "frame/parser.Y"
    {(yyval.integer) = Base::AVERAGE;;}
    break;

  case 397:
#line 1148 "frame/parser.Y"
    {(yyval.integer) = Base::AVERAGE;;}
    break;

  case 398:
#line 1149 "frame/parser.Y"
    {(yyval.integer) = Base::SUM;;}
    break;

  case 399:
#line 1150 "frame/parser.Y"
    {(yyval.integer) = Base::MEDIAN;;}
    break;

  case 400:
#line 1153 "frame/parser.Y"
    {fr->fadeCmd((yyvsp[(1) - (1)].real));;}
    break;

  case 401:
#line 1154 "frame/parser.Y"
    {fr->fadeClearCmd();;}
    break;

  case 402:
#line 1157 "frame/parser.Y"
    {fr->fitsyHasExtCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 403:
#line 1158 "frame/parser.Y"
    {fr->fitsyInfoCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 404:
#line 1161 "frame/parser.Y"
    {fr->getCmd();;}
    break;

  case 405:
#line 1162 "frame/parser.Y"
    {fr->getBgColorCmd();;}
    break;

  case 419:
#line 1176 "frame/parser.Y"
    {fr->getDATASECCmd();;}
    break;

  case 422:
#line 1179 "frame/parser.Y"
    {fr->getHighliteColorCmd();;}
    break;

  case 423:
#line 1180 "frame/parser.Y"
    {fr->getHistogramCmd((yyvsp[(2) - (4)].str),(yyvsp[(3) - (4)].str),(yyvsp[(4) - (4)].integer));;}
    break;

  case 429:
#line 1186 "frame/parser.Y"
    {fr->getIRAFAlignCmd();;}
    break;

  case 430:
#line 1187 "frame/parser.Y"
    {fr->getMinMaxCmd();;}
    break;

  case 435:
#line 1192 "frame/parser.Y"
    {fr->getNANColorCmd();;}
    break;

  case 436:
#line 1193 "frame/parser.Y"
    {fr->getOrientCmd();;}
    break;

  case 438:
#line 1196 "frame/parser.Y"
    {fr->getPixelTableCmd(Vector((yyvsp[(4) - (8)].real),(yyvsp[(5) - (8)].real)), (Coord::InternalSystem)(yyvsp[(3) - (8)].integer), (yyvsp[(6) - (8)].integer), (yyvsp[(7) - (8)].integer), (yyvsp[(8) - (8)].str));;}
    break;

  case 440:
#line 1198 "frame/parser.Y"
    {fr->getRotateCmd();;}
    break;

  case 442:
#line 1200 "frame/parser.Y"
    {fr->getThreadsCmd();;}
    break;

  case 444:
#line 1202 "frame/parser.Y"
    {fr->getTypeCmd();;}
    break;

  case 445:
#line 1204 "frame/parser.Y"
    {fr->getValueCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)),(Coord::InternalSystem)(yyvsp[(2) - (4)].integer));;}
    break;

  case 448:
#line 1207 "frame/parser.Y"
    {fr->getZoomCmd();;}
    break;

  case 449:
#line 1211 "frame/parser.Y"
    {fr->getHorzCutCmd((yyvsp[(1) - (7)].str),(yyvsp[(2) - (7)].str),Vector((yyvsp[(3) - (7)].real),(yyvsp[(4) - (7)].real)),(Coord::InternalSystem)(yyvsp[(5) - (7)].integer),(yyvsp[(6) - (7)].integer),(Base::CutMethod)(yyvsp[(7) - (7)].integer));;}
    break;

  case 450:
#line 1213 "frame/parser.Y"
    {fr->getHorzCutCmd((yyvsp[(1) - (8)].str),(yyvsp[(2) - (8)].str),Vector((yyvsp[(3) - (8)].real),(yyvsp[(4) - (8)].real)),(Coord::CoordSystem)(yyvsp[(5) - (8)].integer),(Coord::SkyFrame)(yyvsp[(6) - (8)].integer),(yyvsp[(7) - (8)].integer),(Base::CutMethod)(yyvsp[(8) - (8)].integer));;}
    break;

  case 451:
#line 1217 "frame/parser.Y"
    {fr->getVertCutCmd((yyvsp[(1) - (7)].str),(yyvsp[(2) - (7)].str),Vector((yyvsp[(3) - (7)].real),(yyvsp[(4) - (7)].real)),(Coord::InternalSystem)(yyvsp[(5) - (7)].integer),(yyvsp[(6) - (7)].integer),(Base::CutMethod)(yyvsp[(7) - (7)].integer));;}
    break;

  case 452:
#line 1219 "frame/parser.Y"
    {fr->getVertCutCmd((yyvsp[(1) - (8)].str),(yyvsp[(2) - (8)].str),Vector((yyvsp[(3) - (8)].real),(yyvsp[(4) - (8)].real)),(Coord::CoordSystem)(yyvsp[(5) - (8)].integer),(Coord::SkyFrame)(yyvsp[(6) - (8)].integer),(yyvsp[(7) - (8)].integer),(Base::CutMethod)(yyvsp[(8) - (8)].integer));;}
    break;

  case 453:
#line 1222 "frame/parser.Y"
    {fr->getBinDepthCmd();;}
    break;

  case 454:
#line 1223 "frame/parser.Y"
    {fr->getBinFactorCmd();;}
    break;

  case 455:
#line 1224 "frame/parser.Y"
    {fr->getBinFunctionCmd();;}
    break;

  case 456:
#line 1225 "frame/parser.Y"
    {fr->getBinBufferSizeCmd();;}
    break;

  case 457:
#line 1226 "frame/parser.Y"
    {fr->getBinCursorCmd();;}
    break;

  case 458:
#line 1227 "frame/parser.Y"
    {fr->getBinFilterCmd();;}
    break;

  case 460:
#line 1229 "frame/parser.Y"
    {fr->getBinListCmd();;}
    break;

  case 461:
#line 1232 "frame/parser.Y"
    {fr->getBinColsCmd();;}
    break;

  case 462:
#line 1233 "frame/parser.Y"
    {fr->getBinColsMinMaxCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 463:
#line 1234 "frame/parser.Y"
    {fr->getBinColsDimCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 464:
#line 1237 "frame/parser.Y"
    {fr->getBlockCmd();;}
    break;

  case 465:
#line 1238 "frame/parser.Y"
    {fr->getBlockNanZeroCmd();;}
    break;

  case 466:
#line 1241 "frame/parser.Y"
    {fr->getClipCmd();;}
    break;

  case 467:
#line 1243 "frame/parser.Y"
    {fr->getClipCmd((FrScale::ClipMode)(yyvsp[(1) - (2)].integer), (FrScale::ClipScope)(yyvsp[(2) - (2)].integer));;}
    break;

  case 468:
#line 1245 "frame/parser.Y"
    {fr->getClipCmd((yyvsp[(1) - (2)].real), (FrScale::ClipScope)(yyvsp[(2) - (2)].integer));;}
    break;

  case 469:
#line 1246 "frame/parser.Y"
    {fr->getClipScopeCmd();;}
    break;

  case 470:
#line 1247 "frame/parser.Y"
    {fr->getClipModeCmd();;}
    break;

  case 472:
#line 1249 "frame/parser.Y"
    {fr->getClipUserCmd();;}
    break;

  case 474:
#line 1252 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->getClipPreserveCmd();
	;}
    break;

  case 475:
#line 1258 "frame/parser.Y"
    {fr->getClipMinMaxModeCmd();;}
    break;

  case 476:
#line 1259 "frame/parser.Y"
    {fr->getClipMinMaxSampleCmd();;}
    break;

  case 477:
#line 1262 "frame/parser.Y"
    {fr->getClipZScaleContrastCmd();;}
    break;

  case 478:
#line 1263 "frame/parser.Y"
    {fr->getClipZScaleSampleCmd();;}
    break;

  case 479:
#line 1264 "frame/parser.Y"
    {fr->getClipZScaleLineCmd();;}
    break;

  case 480:
#line 1267 "frame/parser.Y"
    {fr->getColorbarCmd();;}
    break;

  case 481:
#line 1268 "frame/parser.Y"
    {fr->getColorbarTagCmd();;}
    break;

  case 483:
#line 1274 "frame/parser.Y"
    {fr->getColorMapLevelCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 484:
#line 1276 "frame/parser.Y"
    {fr->getColorMapLevelCmd((yyvsp[(1) - (4)].integer),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)),(Coord::InternalSystem)(yyvsp[(2) - (4)].integer));;}
    break;

  case 485:
#line 1278 "frame/parser.Y"
    {fr->getColorMapLevelCmd((yyvsp[(1) - (5)].integer),(yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(FrScale::ColorScaleType)(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].real));;}
    break;

  case 486:
#line 1281 "frame/parser.Y"
    {fr->getColorScaleCmd();;}
    break;

  case 488:
#line 1283 "frame/parser.Y"
    {fr->getColorScaleLogCmd();;}
    break;

  case 489:
#line 1284 "frame/parser.Y"
    {fr->getColorScaleGhsCmd();;}
    break;

  case 490:
#line 1288 "frame/parser.Y"
    {fr->getColorScaleLevelCmd((yyvsp[(1) - (5)].integer),(yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(FrScale::ColorScaleType)(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].real));;}
    break;

  case 491:
#line 1292 "frame/parser.Y"
    {fr->getContourCmd((Coord::CoordSystem)(yyvsp[(1) - (2)].integer),(Coord::SkyFrame)(yyvsp[(2) - (2)].integer));;}
    break;

  case 492:
#line 1293 "frame/parser.Y"
    {fr->getContourAuxCountCmd();;}
    break;

  case 494:
#line 1295 "frame/parser.Y"
    {fr->getContourColorNameCmd();;}
    break;

  case 495:
#line 1296 "frame/parser.Y"
    {fr->getContourDashCmd();;}
    break;

  case 496:
#line 1297 "frame/parser.Y"
    {fr->getContourDashListCmd();;}
    break;

  case 497:
#line 1298 "frame/parser.Y"
    {fr->getContourLevelCmd();;}
    break;

  case 498:
#line 1299 "frame/parser.Y"
    {fr->getContourNumLevelCmd();;}
    break;

  case 499:
#line 1300 "frame/parser.Y"
    {fr->getContourMethodCmd();;}
    break;

  case 501:
#line 1302 "frame/parser.Y"
    {fr->getContourSmoothCmd();;}
    break;

  case 502:
#line 1303 "frame/parser.Y"
    {fr->getContourStyleCmd();;}
    break;

  case 503:
#line 1304 "frame/parser.Y"
    {fr->getContourStyleCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 504:
#line 1305 "frame/parser.Y"
    {fr->getContourAuxCmd();;}
    break;

  case 505:
#line 1306 "frame/parser.Y"
    {fr->getContourAuxStyleCmd((yyvsp[(3) - (3)].integer));;}
    break;

  case 506:
#line 1307 "frame/parser.Y"
    {fr->getContourLineWidthCmd();;}
    break;

  case 507:
#line 1310 "frame/parser.Y"
    {fr->getContourClipCmd();;}
    break;

  case 508:
#line 1311 "frame/parser.Y"
    {fr->getContourClipModeCmd();;}
    break;

  case 509:
#line 1312 "frame/parser.Y"
    {fr->getContourClipScopeCmd();;}
    break;

  case 510:
#line 1315 "frame/parser.Y"
    {fr->getContourScaleCmd();;}
    break;

  case 511:
#line 1316 "frame/parser.Y"
    {fr->getContourScaleLogCmd();;}
    break;

  case 512:
#line 1320 "frame/parser.Y"
    {fr->getCoordCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)), (Coord::CoordSystem)(yyvsp[(3) - (5)].integer), (Coord::SkyFrame)(yyvsp[(4) - (5)].integer), (Coord::SkyFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 513:
#line 1322 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->getCoordCmd(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer), (Coord::SkyFrame)(yyvsp[(5) - (6)].integer),
	    (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));
	;}
    break;

  case 514:
#line 1330 "frame/parser.Y"
    {fr->getCropCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 515:
#line 1332 "frame/parser.Y"
    {fr->getCropCenterCmd((Coord::CoordSystem)(yyvsp[(2) - (6)].integer), (Coord::SkyFrame)(yyvsp[(3) - (6)].integer), (Coord::SkyFormat)(yyvsp[(4) - (6)].integer), (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 516:
#line 1334 "frame/parser.Y"
    {fr->getCrop3dCmd((Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));;}
    break;

  case 517:
#line 1337 "frame/parser.Y"
    {fr->getCrosshairCmd((Coord::InternalSystem)(yyvsp[(1) - (1)].integer));;}
    break;

  case 518:
#line 1339 "frame/parser.Y"
    {fr->getCrosshairCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 519:
#line 1340 "frame/parser.Y"
    {fr->getCrosshairStatusCmd();;}
    break;

  case 520:
#line 1343 "frame/parser.Y"
    {fr->getAxesOrderCmd();;}
    break;

  case 521:
#line 1346 "frame/parser.Y"
    {fr->getCursorCmd((Coord::InternalSystem)(yyvsp[(1) - (1)].integer));;}
    break;

  case 522:
#line 1348 "frame/parser.Y"
    {fr->getCursorCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 523:
#line 1352 "frame/parser.Y"
    {fr->getDataValuesCmd(1, Vector((yyvsp[(3) - (6)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer), (Coord::SkyFrame)(yyvsp[(2) - (6)].integer), Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)), (yyvsp[(6) - (6)].str));;}
    break;

  case 524:
#line 1354 "frame/parser.Y"
    {fr->getDataValuesCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(2) - (7)].integer), (Coord::SkyFrame)(yyvsp[(3) - (7)].integer), Vector((yyvsp[(5) - (7)].real),(yyvsp[(6) - (7)].real)), (yyvsp[(7) - (7)].str));;}
    break;

  case 525:
#line 1357 "frame/parser.Y"
    {fr->getDataValuesCmd(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),(Coord::InternalSystem)(yyvsp[(1) - (5)].integer),
	    Vector((yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer)));;}
    break;

  case 526:
#line 1361 "frame/parser.Y"
    {fr->getInfoCmd((yyvsp[(1) - (2)].str), (Base::FileNameType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 527:
#line 1362 "frame/parser.Y"
    {fr->getInfoClipCmd();;}
    break;

  case 528:
#line 1364 "frame/parser.Y"
    {fr->getInfoCmd(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)), (Coord::InternalSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (Base::FileNameType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 529:
#line 1367 "frame/parser.Y"
    {fr->iisGetCmd((yyvsp[(1) - (4)].integer),(yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 530:
#line 1368 "frame/parser.Y"
    {fr->iisGetCursorCmd();;}
    break;

  case 532:
#line 1372 "frame/parser.Y"
    {fr->iisGetFileNameCmd();;}
    break;

  case 533:
#line 1373 "frame/parser.Y"
    {fr->iisGetFileNameCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 534:
#line 1374 "frame/parser.Y"
    {fr->iisGetFileNameCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 535:
#line 1377 "frame/parser.Y"
    {fr->getFitsNAxesCmd();;}
    break;

  case 536:
#line 1379 "frame/parser.Y"
    {fr->getFitsCenterCmd((Coord::CoordSystem)(yyvsp[(2) - (4)].integer),(Coord::SkyFrame)(yyvsp[(3) - (4)].integer),(Coord::SkyFormat)(yyvsp[(4) - (4)].integer));;}
    break;

  case 537:
#line 1380 "frame/parser.Y"
    {fr->getFitsCountCmd();;}
    break;

  case 539:
#line 1382 "frame/parser.Y"
    {fr->getBitpixCmd();;}
    break;

  case 543:
#line 1386 "frame/parser.Y"
    {fr->getFitsHeightCmd();;}
    break;

  case 544:
#line 1387 "frame/parser.Y"
    {fr->getFitsObjectNameCmd();;}
    break;

  case 545:
#line 1388 "frame/parser.Y"
    {fr->getFitsSizeCmd();;}
    break;

  case 546:
#line 1390 "frame/parser.Y"
    {fr->getFitsSizeCmd((Coord::CoordSystem)(yyvsp[(2) - (4)].integer),(Coord::SkyFrame)(yyvsp[(3) - (4)].integer),(Coord::DistFormat)(yyvsp[(4) - (4)].integer));;}
    break;

  case 548:
#line 1392 "frame/parser.Y"
    {fr->getFitsWidthCmd();;}
    break;

  case 549:
#line 1395 "frame/parser.Y"
    {fr->getFitsExtCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 550:
#line 1397 "frame/parser.Y"
    {fr->getFitsExtCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)),(Coord::InternalSystem)(yyvsp[(1) - (3)].integer));;}
    break;

  case 551:
#line 1399 "frame/parser.Y"
    {fr->getFitsHeaderCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 552:
#line 1400 "frame/parser.Y"
    {fr->getFitsHeaderKeywordCmd(1,(yyvsp[(2) - (2)].str));;}
    break;

  case 553:
#line 1401 "frame/parser.Y"
    {fr->getFitsHeaderKeywordCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 554:
#line 1402 "frame/parser.Y"
    {fr->getFitsHeaderWCSCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 555:
#line 1403 "frame/parser.Y"
    {fr->getFitsHeaderResampleCmd();;}
    break;

  case 556:
#line 1406 "frame/parser.Y"
    {fr->getFitsDepthCmd(2);;}
    break;

  case 557:
#line 1407 "frame/parser.Y"
    {fr->getFitsDepthCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 558:
#line 1411 "frame/parser.Y"
    {fr->getFitsFileNameCmd((Base::FileNameType)(yyvsp[(1) - (1)].integer));;}
    break;

  case 559:
#line 1413 "frame/parser.Y"
    {fr->getFitsFileNameCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)), (Coord::InternalSystem)(yyvsp[(2) - (4)].integer),
	    (Base::FileNameType)(yyvsp[(1) - (4)].integer));;}
    break;

  case 560:
#line 1416 "frame/parser.Y"
    {fr->getFitsFileNameCmd((yyvsp[(2) - (2)].integer), (Base::FileNameType)(yyvsp[(1) - (2)].integer));;}
    break;

  case 561:
#line 1419 "frame/parser.Y"
    {fr->getFitsSliceCmd(2);;}
    break;

  case 562:
#line 1420 "frame/parser.Y"
    {fr->getFitsSliceCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 563:
#line 1422 "frame/parser.Y"
    {fr->getFitsSliceFromImageCmd((Coord::CoordSystem)(yyvsp[(3) - (3)].integer));;}
    break;

  case 564:
#line 1424 "frame/parser.Y"
    {fr->getFitsSliceFromImageCmd((yyvsp[(3) - (4)].integer), (Coord::CoordSystem)(yyvsp[(4) - (4)].integer));;}
    break;

  case 565:
#line 1426 "frame/parser.Y"
    {fr->getFitsSliceToImageCmd((yyvsp[(3) - (4)].real), (Coord::CoordSystem)(yyvsp[(4) - (4)].integer));;}
    break;

  case 566:
#line 1429 "frame/parser.Y"
    {fr->getGridCmd();;}
    break;

  case 567:
#line 1430 "frame/parser.Y"
    {fr->getGridOptionCmd();;}
    break;

  case 568:
#line 1431 "frame/parser.Y"
    {fr->getGridVarsCmd();;}
    break;

  case 569:
#line 1434 "frame/parser.Y"
    {fr->getLayerCountCmd();;}
    break;

  case 570:
#line 1435 "frame/parser.Y"
    {fr->getLayerNoCmd();;}
    break;

  case 571:
#line 1436 "frame/parser.Y"
    {fr->getLayerColorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 572:
#line 1437 "frame/parser.Y"
    {fr->getLayerBlendCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 573:
#line 1438 "frame/parser.Y"
    {fr->getLayerTransparencyCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 574:
#line 1439 "frame/parser.Y"
    {fr->getLayerViewCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 575:
#line 1442 "frame/parser.Y"
    {fr->getMaskColorCmd();;}
    break;

  case 576:
#line 1443 "frame/parser.Y"
    {fr->getMaskMarkCmd();;}
    break;

  case 577:
#line 1444 "frame/parser.Y"
    {fr->getMaskRangeCmd();;}
    break;

  case 578:
#line 1445 "frame/parser.Y"
    {fr->getMaskSystemCmd();;}
    break;

  case 579:
#line 1446 "frame/parser.Y"
    {fr->getMaskTransparencyCmd();;}
    break;

  case 580:
#line 1447 "frame/parser.Y"
    {fr->getMaskCountCmd();;}
    break;

  case 581:
#line 1448 "frame/parser.Y"
    {fr->getMaskBlendCmd();;}
    break;

  case 582:
#line 1450 "frame/parser.Y"
    {fr->getMaskColorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 583:
#line 1451 "frame/parser.Y"
    {fr->getMaskMarkCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 584:
#line 1452 "frame/parser.Y"
    {fr->getMaskRangeCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 585:
#line 1453 "frame/parser.Y"
    {fr->getMaskViewCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 586:
#line 1455 "frame/parser.Y"
    {fr->getMaskFileNameCmd((yyvsp[(4) - (4)].integer), (Base::FileNameType)(yyvsp[(3) - (4)].integer));;}
    break;

  case 587:
#line 1458 "frame/parser.Y"
    {(yyval.integer) = 0;;}
    break;

  case 588:
#line 1459 "frame/parser.Y"
    {(yyval.integer) = (yyvsp[(1) - (1)].integer);;}
    break;

  case 589:
#line 1462 "frame/parser.Y"
    {fr->getPanPreserveCmd();;}
    break;

  case 590:
#line 1465 "frame/parser.Y"
    {fr->getRGBChannelCmd();;}
    break;

  case 591:
#line 1466 "frame/parser.Y"
    {fr->getRGBSystemCmd();;}
    break;

  case 592:
#line 1467 "frame/parser.Y"
    {fr->getRGBViewCmd();;}
    break;

  case 593:
#line 1470 "frame/parser.Y"
    {fr->getMultiColorSystemCmd();;}
    break;

  case 594:
#line 1473 "frame/parser.Y"
    {fr->getHLSChannelCmd();;}
    break;

  case 595:
#line 1474 "frame/parser.Y"
    {fr->getHLSSystemCmd();;}
    break;

  case 596:
#line 1475 "frame/parser.Y"
    {fr->getHLSViewCmd();;}
    break;

  case 597:
#line 1478 "frame/parser.Y"
    {fr->getHSVChannelCmd();;}
    break;

  case 598:
#line 1479 "frame/parser.Y"
    {fr->getHSVSystemCmd();;}
    break;

  case 599:
#line 1480 "frame/parser.Y"
    {fr->getHSVViewCmd();;}
    break;

  case 600:
#line 1483 "frame/parser.Y"
    {fr->getSmoothFunctionCmd();;}
    break;

  case 601:
#line 1484 "frame/parser.Y"
    {fr->getSmoothRadiusCmd();;}
    break;

  case 602:
#line 1485 "frame/parser.Y"
    {fr->getSmoothRadiusMinorCmd();;}
    break;

  case 603:
#line 1486 "frame/parser.Y"
    {fr->getSmoothSigmaCmd();;}
    break;

  case 604:
#line 1487 "frame/parser.Y"
    {fr->getSmoothSigmaMinorCmd();;}
    break;

  case 605:
#line 1488 "frame/parser.Y"
    {fr->getSmoothAngleCmd();;}
    break;

  case 610:
#line 1495 "frame/parser.Y"
    {fr->get3dRenderMethodCmd();;}
    break;

  case 611:
#line 1496 "frame/parser.Y"
    {fr->get3dRenderBackgroundCmd();;}
    break;

  case 613:
#line 1498 "frame/parser.Y"
    {fr->get3dScaleCmd();;}
    break;

  case 614:
#line 1501 "frame/parser.Y"
    {fr->get3dShadeCmd();;}
    break;

  case 615:
#line 1502 "frame/parser.Y"
    {fr->get3dShadeAmbientCmd();;}
    break;

  case 616:
#line 1503 "frame/parser.Y"
    {fr->get3dShadeStrengthCmd();;}
    break;

  case 618:
#line 1507 "frame/parser.Y"
    {fr->get3dShadeNormalCmd();;}
    break;

  case 619:
#line 1508 "frame/parser.Y"
    {fr->get3dShadeNormalStrengthCmd();;}
    break;

  case 620:
#line 1511 "frame/parser.Y"
    {fr->get3dBorderCmd();;}
    break;

  case 621:
#line 1512 "frame/parser.Y"
    {fr->get3dBorderColorCmd();;}
    break;

  case 622:
#line 1515 "frame/parser.Y"
    {fr->get3dCompassCmd();;}
    break;

  case 623:
#line 1516 "frame/parser.Y"
    {fr->get3dCompassColorCmd();;}
    break;

  case 624:
#line 1519 "frame/parser.Y"
    {fr->get3dHighliteCmd();;}
    break;

  case 625:
#line 1520 "frame/parser.Y"
    {fr->get3dHighliteColorCmd();;}
    break;

  case 626:
#line 1523 "frame/parser.Y"
    {fr->get3dViewCmd();;}
    break;

  case 627:
#line 1524 "frame/parser.Y"
    {fr->get3dViewPointCmd();;}
    break;

  case 628:
#line 1527 "frame/parser.Y"
    {fr->getWCSCmd();;}
    break;

  case 630:
#line 1529 "frame/parser.Y"
    {fr->getWCSMosaicCmd();;}
    break;

  case 631:
#line 1530 "frame/parser.Y"
    {fr->getWCSNameCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 632:
#line 1533 "frame/parser.Y"
    {fr->getWCSAlignCmd();;}
    break;

  case 633:
#line 1534 "frame/parser.Y"
    {fr->getWCSAlignPointerCmd();;}
    break;

  case 635:
#line 1538 "frame/parser.Y"
    {fr->gridDeleteCmd();;}
    break;

  case 636:
#line 1542 "frame/parser.Y"
    {fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (6)].integer), (Coord::SkyFrame)(yyvsp[(2) - (6)].integer),
	    (Coord::SkyFormat)(yyvsp[(3) - (6)].integer), (Grid2d::GridType)(yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].str), (yyvsp[(6) - (6)].str));;}
    break;

  case 637:
#line 1545 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (Coord::SkyFrame)(yyvsp[(2) - (5)].integer),
		      (Coord::SkyFormat)(yyvsp[(3) - (5)].integer), (Grid2d::GridType)(yyvsp[(4) - (5)].integer), (yyvsp[(5) - (5)].str), "");
	;}
    break;

  case 638:
#line 1552 "frame/parser.Y"
    {(yyval.integer)=Grid2d::ANALYSIS;;}
    break;

  case 639:
#line 1553 "frame/parser.Y"
    {(yyval.integer)=Grid2d::PUBLICATION;;}
    break;

  case 640:
#line 1556 "frame/parser.Y"
    {fr->hasAmplifierCmd();;}
    break;

  case 641:
#line 1557 "frame/parser.Y"
    {fr->hasBgColorCmd();;}
    break;

  case 644:
#line 1560 "frame/parser.Y"
    {fr->hasCropCmd();;}
    break;

  case 645:
#line 1561 "frame/parser.Y"
    {fr->hasDATAMINCmd();;}
    break;

  case 646:
#line 1562 "frame/parser.Y"
    {fr->hasDATASECCmd();;}
    break;

  case 647:
#line 1563 "frame/parser.Y"
    {fr->hasDetectorCmd();;}
    break;

  case 649:
#line 1565 "frame/parser.Y"
    {fr->hasGridCmd();;}
    break;

  case 650:
#line 1566 "frame/parser.Y"
    {fr->hasIISCmd();;}
    break;

  case 651:
#line 1567 "frame/parser.Y"
    {fr->hasIRAFMINCmd();;}
    break;

  case 653:
#line 1569 "frame/parser.Y"
    {fr->hasPhysicalCmd();;}
    break;

  case 654:
#line 1570 "frame/parser.Y"
    {fr->hasImageCmd();;}
    break;

  case 655:
#line 1571 "frame/parser.Y"
    {fr->hasSmoothCmd();;}
    break;

  case 656:
#line 1572 "frame/parser.Y"
    {fr->hasSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 658:
#line 1576 "frame/parser.Y"
    {fr->hasBinColCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 659:
#line 1579 "frame/parser.Y"
    {fr->hasContourCmd();;}
    break;

  case 660:
#line 1580 "frame/parser.Y"
    {fr->hasContourAuxCmd();;}
    break;

  case 661:
#line 1583 "frame/parser.Y"
    {fr->hasFitsCmd();;}
    break;

  case 662:
#line 1584 "frame/parser.Y"
    {fr->hasFitsBinCmd();;}
    break;

  case 663:
#line 1585 "frame/parser.Y"
    {fr->hasFitsCubeCmd();;}
    break;

  case 664:
#line 1586 "frame/parser.Y"
    {fr->hasFitsMosaicCmd();;}
    break;

  case 665:
#line 1589 "frame/parser.Y"
    {fr->hasMarkerHighlitedCmd();;}
    break;

  case 666:
#line 1590 "frame/parser.Y"
    {fr->hasMarkerSelectedCmd();;}
    break;

  case 667:
#line 1591 "frame/parser.Y"
    {fr->hasMarkerPasteCmd();;}
    break;

  case 668:
#line 1592 "frame/parser.Y"
    {fr->hasMarkerUndoCmd();;}
    break;

  case 669:
#line 1595 "frame/parser.Y"
    {fr->hasWCSCmd((Coord::CoordSystem)(yyvsp[(1) - (1)].integer));;}
    break;

  case 670:
#line 1596 "frame/parser.Y"
    {fr->hasWCSCelCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 671:
#line 1597 "frame/parser.Y"
    {fr->hasWCSEquCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 672:
#line 1598 "frame/parser.Y"
    {fr->hasWCSLinearCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 673:
#line 1599 "frame/parser.Y"
    {fr->hasWCSAltCmd();;}
    break;

  case 674:
#line 1600 "frame/parser.Y"
    {fr->hasWCSMosaicCmd();;}
    break;

  case 675:
#line 1601 "frame/parser.Y"
    {fr->hasWCS3DCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 676:
#line 1604 "frame/parser.Y"
    {fr->iisCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 677:
#line 1605 "frame/parser.Y"
    {fr->iisEraseCmd();;}
    break;

  case 678:
#line 1606 "frame/parser.Y"
    {fr->iisMessageCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 681:
#line 1610 "frame/parser.Y"
    {fr->iisSetCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 682:
#line 1611 "frame/parser.Y"
    {fr->iisUpdateCmd();;}
    break;

  case 683:
#line 1614 "frame/parser.Y"
    {fr->iisWCSCmd(Matrix((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real),(yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].real),(yyvsp[(7) - (10)].real)),Vector((yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].real)),(yyvsp[(10) - (10)].integer));;}
    break;

  case 684:
#line 1617 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (1)].str));;}
    break;

  case 685:
#line 1618 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].integer));;}
    break;

  case 686:
#line 1622 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),Coord::CANVAS);;}
    break;

  case 687:
#line 1624 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),(Coord::CoordSystem)(yyvsp[(3) - (3)].integer));;}
    break;

  case 688:
#line 1625 "frame/parser.Y"
    {fr->iisCursorModeCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 696:
#line 1638 "frame/parser.Y"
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

  case 697:
#line 1650 "frame/parser.Y"
    {
	  if (!strcmp((yyvsp[(1) - (3)].str),"hips"))
	    fr->loadHiPSCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));
	  else {
	    fr->error("load: unknown type (array, envi, fits, hips, incr, nrrd, photo)");
	    YYERROR;
	  }
	;}
    break;

  case 700:
#line 1663 "frame/parser.Y"
    {fr->loadArrAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 701:
#line 1665 "frame/parser.Y"
    {fr->loadArrAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 702:
#line 1667 "frame/parser.Y"
    {fr->loadArrChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 703:
#line 1668 "frame/parser.Y"
    {fr->loadArrMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 704:
#line 1670 "frame/parser.Y"
    {fr->loadArrMMapIncrCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 705:
#line 1672 "frame/parser.Y"
    {fr->loadArrShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 706:
#line 1674 "frame/parser.Y"
    {fr->loadArrSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 707:
#line 1676 "frame/parser.Y"
    {fr->loadArrSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 708:
#line 1678 "frame/parser.Y"
    {fr->loadArrVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 712:
#line 1684 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 713:
#line 1685 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 714:
#line 1686 "frame/parser.Y"
    {fr->loadRGBArrayCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 715:
#line 1687 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 716:
#line 1688 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapIncrCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 717:
#line 1690 "frame/parser.Y"
    {fr->loadRGBArrayCubeShareCmd((Base::ShmType)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 718:
#line 1691 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 719:
#line 1692 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 720:
#line 1693 "frame/parser.Y"
    {fr->loadRGBArrayCubeVarCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 721:
#line 1696 "frame/parser.Y"
    {fr->loadENVISMMapCmd((yyvsp[(1) - (3)].str),(yyvsp[(2) - (3)].str));;}
    break;

  case 722:
#line 1700 "frame/parser.Y"
    {fr->loadFitsAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 723:
#line 1702 "frame/parser.Y"
    {fr->loadFitsAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 724:
#line 1704 "frame/parser.Y"
    {fr->loadFitsChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 725:
#line 1706 "frame/parser.Y"
    {fr->loadFitsMMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 726:
#line 1708 "frame/parser.Y"
    {fr->loadFitsSMMapCmd((yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 727:
#line 1710 "frame/parser.Y"
    {fr->loadFitsMMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 728:
#line 1712 "frame/parser.Y"
    {fr->loadFitsShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 729:
#line 1714 "frame/parser.Y"
    {fr->loadFitsSShareCmd((Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str),
	  (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 730:
#line 1717 "frame/parser.Y"
    {fr->loadFitsSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 731:
#line 1719 "frame/parser.Y"
    {fr->loadFitsSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 732:
#line 1721 "frame/parser.Y"
    {fr->loadFitsVarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 742:
#line 1733 "frame/parser.Y"
    {fr->loadSliceAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 743:
#line 1734 "frame/parser.Y"
    {fr->loadSliceAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 744:
#line 1735 "frame/parser.Y"
    {fr->loadSliceChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 745:
#line 1736 "frame/parser.Y"
    {fr->loadSliceMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 746:
#line 1737 "frame/parser.Y"
    {fr->loadSliceSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 747:
#line 1738 "frame/parser.Y"
    {fr->loadSliceMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 748:
#line 1740 "frame/parser.Y"
    {fr->loadSliceShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 749:
#line 1742 "frame/parser.Y"
    {fr->loadSliceSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 750:
#line 1743 "frame/parser.Y"
    {fr->loadSliceSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 751:
#line 1744 "frame/parser.Y"
    {fr->loadSliceSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 752:
#line 1745 "frame/parser.Y"
    {fr->loadSliceVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 753:
#line 1748 "frame/parser.Y"
    {fr->loadExtCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 754:
#line 1749 "frame/parser.Y"
    {fr->loadExtCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 755:
#line 1750 "frame/parser.Y"
    {fr->loadExtCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 756:
#line 1751 "frame/parser.Y"
    {fr->loadExtCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 757:
#line 1752 "frame/parser.Y"
    {fr->loadExtCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 758:
#line 1754 "frame/parser.Y"
    {fr->loadExtCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 759:
#line 1755 "frame/parser.Y"
    {fr->loadExtCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 760:
#line 1756 "frame/parser.Y"
    {fr->loadExtCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 761:
#line 1757 "frame/parser.Y"
    {fr->loadExtCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 767:
#line 1768 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 768:
#line 1771 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 769:
#line 1774 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 770:
#line 1777 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 771:
#line 1780 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 772:
#line 1783 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 773:
#line 1786 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 774:
#line 1789 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 775:
#line 1792 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 776:
#line 1797 "frame/parser.Y"
    {fr->loadMosaicAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 777:
#line 1800 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 778:
#line 1803 "frame/parser.Y"
    {fr->loadMosaicChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 779:
#line 1806 "frame/parser.Y"
    {fr->loadMosaicMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 780:
#line 1809 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 781:
#line 1812 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 782:
#line 1815 "frame/parser.Y"
    {fr->loadMosaicShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 783:
#line 1818 "frame/parser.Y"
    {fr->loadMosaicSShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 784:
#line 1821 "frame/parser.Y"
    {fr->loadMosaicSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 785:
#line 1824 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 786:
#line 1827 "frame/parser.Y"
    {fr->loadMosaicVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 787:
#line 1832 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 788:
#line 1835 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 789:
#line 1838 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 790:
#line 1841 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 791:
#line 1844 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 792:
#line 1847 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 793:
#line 1850 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 794:
#line 1853 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 795:
#line 1856 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 796:
#line 1861 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 797:
#line 1863 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 798:
#line 1865 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2ChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 799:
#line 1867 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 800:
#line 1869 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 801:
#line 1871 "frame/parser.Y"
    {
	  fr->loadMosaicImageWFPC2ShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str),
					   (Base::LayerType)(yyvsp[(6) - (6)].integer));
        ;}
    break;

  case 802:
#line 1876 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 803:
#line 1878 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 804:
#line 1880 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2VarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 805:
#line 1884 "frame/parser.Y"
    {fr->loadMosaicAllocCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 806:
#line 1887 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 807:
#line 1890 "frame/parser.Y"
    {fr->loadMosaicChannelCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 808:
#line 1893 "frame/parser.Y"
    {fr->loadMosaicMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 809:
#line 1896 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(2) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 810:
#line 1899 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 811:
#line 1902 "frame/parser.Y"
    {fr->loadMosaicShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 812:
#line 1905 "frame/parser.Y"
    {fr->loadMosaicSShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (8)].integer),
	    (Base::ShmType)(yyvsp[(4) - (8)].integer), (yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), (yyvsp[(2) - (8)].str), (Base::LayerType)(yyvsp[(8) - (8)].integer));;}
    break;

  case 813:
#line 1908 "frame/parser.Y"
    {fr->loadMosaicSocketCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 814:
#line 1911 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 815:
#line 1914 "frame/parser.Y"
    {fr->loadMosaicVarCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 816:
#line 1918 "frame/parser.Y"
    {fr->loadRGBCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 817:
#line 1919 "frame/parser.Y"
    {fr->loadRGBCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 818:
#line 1920 "frame/parser.Y"
    {fr->loadRGBCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 819:
#line 1921 "frame/parser.Y"
    {fr->loadRGBCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 820:
#line 1922 "frame/parser.Y"
    {fr->loadRGBCubeSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 821:
#line 1923 "frame/parser.Y"
    {fr->loadRGBCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 822:
#line 1925 "frame/parser.Y"
    {fr->loadRGBCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 823:
#line 1927 "frame/parser.Y"
    {fr->loadRGBCubeSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 824:
#line 1928 "frame/parser.Y"
    {fr->loadRGBCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 825:
#line 1929 "frame/parser.Y"
    {fr->loadRGBCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 826:
#line 1930 "frame/parser.Y"
    {fr->loadRGBCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 827:
#line 1933 "frame/parser.Y"
    {fr->loadRGBImageAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 828:
#line 1934 "frame/parser.Y"
    {fr->loadRGBImageAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 829:
#line 1935 "frame/parser.Y"
    {fr->loadRGBImageChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 830:
#line 1936 "frame/parser.Y"
    {fr->loadRGBImageMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 831:
#line 1937 "frame/parser.Y"
    {fr->loadRGBImageMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 832:
#line 1939 "frame/parser.Y"
    {fr->loadRGBImageShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 833:
#line 1940 "frame/parser.Y"
    {fr->loadRGBImageSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 834:
#line 1941 "frame/parser.Y"
    {fr->loadRGBImageSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 835:
#line 1942 "frame/parser.Y"
    {fr->loadRGBImageVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 836:
#line 1946 "frame/parser.Y"
    {fr->loadNRRDAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 837:
#line 1948 "frame/parser.Y"
    {fr->loadNRRDChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 838:
#line 1949 "frame/parser.Y"
    {fr->loadNRRDMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 839:
#line 1951 "frame/parser.Y"
    {fr->loadNRRDShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 840:
#line 1953 "frame/parser.Y"
    {fr->loadNRRDSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 841:
#line 1955 "frame/parser.Y"
    {fr->loadNRRDVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 842:
#line 1962 "frame/parser.Y"
    {fr->loadAsdfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 843:
#line 1966 "frame/parser.Y"
    {fr->loadMosaicAsdfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 844:
#line 1974 "frame/parser.Y"
    {fr->loadXisfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 845:
#line 1977 "frame/parser.Y"
    {fr->loadMosaicXisfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 846:
#line 1981 "frame/parser.Y"
    {fr->loadPhotoCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].str));;}
    break;

  case 847:
#line 1982 "frame/parser.Y"
    {fr->loadSlicePhotoCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 848:
#line 1985 "frame/parser.Y"
    {fr->loadMosaicPhotoCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (4)].integer),
	    (yyvsp[(3) - (4)].str), (yyvsp[(4) - (4)].str));;}
    break;

  case 849:
#line 1992 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(1) - (2)].str), (yyvsp[(1) - (2)].str), (Base::LayerType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 850:
#line 1994 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 851:
#line 1996 "frame/parser.Y"
    {fr->loadSliceTiffCmd((yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str));;}
    break;

  case 852:
#line 1998 "frame/parser.Y"
    {fr->loadMosaicTiffCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 853:
#line 2002 "frame/parser.Y"
    {fr->loadIncrDataCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 854:
#line 2003 "frame/parser.Y"
    {fr->loadIncrMinMaxCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 855:
#line 2004 "frame/parser.Y"
    {fr->loadIncrEndCmd();;}
    break;

  case 856:
#line 2007 "frame/parser.Y"
    {;}
    break;

  case 857:
#line 2010 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 858:
#line 2011 "frame/parser.Y"
    {fr->magnifierGraphicsCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 859:
#line 2012 "frame/parser.Y"
    {fr->magnifierCursorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 860:
#line 2013 "frame/parser.Y"
    {fr->magnifierColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 861:
#line 2014 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 862:
#line 2015 "frame/parser.Y"
    {fr->updateMagnifierCmd(Vector((yyvsp[(2) - (3)].real), (yyvsp[(3) - (3)].real)));;}
    break;

  case 863:
#line 2016 "frame/parser.Y"
    {fr->magnifierZoomCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 864:
#line 2020 "frame/parser.Y"
    {
	  fr->matchCmd((yyvsp[(1) - (12)].str),(yyvsp[(2) - (12)].str),(Coord::CoordSystem)(yyvsp[(3) - (12)].integer),(Coord::SkyFrame)(yyvsp[(4) - (12)].integer),
		       (yyvsp[(5) - (12)].str),(yyvsp[(6) - (12)].str),(Coord::CoordSystem)(yyvsp[(7) - (12)].integer),(Coord::SkyFrame)(yyvsp[(8) - (12)].integer),
		       (yyvsp[(9) - (12)].real),(Coord::CoordSystem)(yyvsp[(10) - (12)].integer),(Coord::DistFormat)(yyvsp[(11) - (12)].integer),
		       (yyvsp[(12) - (12)].str));
	;}
    break;

  case 866:
#line 2028 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 867:
#line 2029 "frame/parser.Y"
    {fr->markerCopyCmd();;}
    break;

  case 868:
#line 2031 "frame/parser.Y"
    {fr->markerCommandCmd((Base::MarkerFormat)(yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 869:
#line 2033 "frame/parser.Y"
    {fr->markerCommandVarCmd((Base::MarkerFormat)(yyvsp[(2) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 870:
#line 2034 "frame/parser.Y"
    {fr->markerCompositeDeleteCmd();;}
    break;

  case 871:
#line 2035 "frame/parser.Y"
    {maperr =0;;}
    break;

  case 873:
#line 2036 "frame/parser.Y"
    {fr->markerCutCmd();;}
    break;

  case 876:
#line 2039 "frame/parser.Y"
    {fr->markerEpsilonCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 877:
#line 2040 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 878:
#line 2042 "frame/parser.Y"
    {fr->markerHighliteAllCmd();;}
    break;

  case 879:
#line 2044 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 880:
#line 2046 "frame/parser.Y"
    {fr->markerHighliteToggleCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 881:
#line 2049 "frame/parser.Y"
    {fr->markerAnalysisCmd((yyvsp[(1) - (4)].integer), (Marker::AnalysisTask)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer));;}
    break;

  case 882:
#line 2051 "frame/parser.Y"
    {fr->regionStatsCallbackCmd((yyvsp[(4) - (4)].str));;}
    break;

  case 883:
#line 2053 "frame/parser.Y"
    {fr->regionStatsCallbackCmd(NULL);;}
    break;

  case 884:
#line 2055 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 885:
#line 2056 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].real));;}
    break;

  case 886:
#line 2058 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (5)].integer),(yyvsp[(3) - (5)].real),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 887:
#line 2061 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (8)].integer), (yyvsp[(4) - (8)].real), (yyvsp[(5) - (8)].real), (yyvsp[(6) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(7) - (8)].integer), (Coord::DistFormat)(yyvsp[(8) - (8)].integer));;}
    break;

  case 888:
#line 2064 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 889:
#line 2068 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real), (yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 890:
#line 2071 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 891:
#line 2074 "frame/parser.Y"
    {fr->markerBoxRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 892:
#line 2077 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 893:
#line 2081 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 894:
#line 2085 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 895:
#line 2090 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 896:
#line 2094 "frame/parser.Y"
    {fr->markerCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 897:
#line 2096 "frame/parser.Y"
    {fr->markerCircleRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real), (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 898:
#line 2097 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 899:
#line 2099 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 900:
#line 2101 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 901:
#line 2103 "frame/parser.Y"
    {fr->markerCompassLabelCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 902:
#line 2105 "frame/parser.Y"
    {fr->markerCompassRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].real),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 903:
#line 2107 "frame/parser.Y"
    {fr->markerCompassSystemCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 904:
#line 2108 "frame/parser.Y"
    {fr->markerCompositeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 905:
#line 2109 "frame/parser.Y"
    {fr->markerCompositeAreaCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 906:
#line 2111 "frame/parser.Y"
    {fr->markerCompositeOperationCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 907:
#line 2113 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real), (yyvsp[(6) - (9)].integer), (yyvsp[(7) - (9)].real), (yyvsp[(8) - (9)].real), (yyvsp[(9) - (9)].integer));;}
    break;

  case 908:
#line 2115 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer), (yyvsp[(7) - (10)].real), (yyvsp[(8) - (10)].real), (yyvsp[(9) - (10)].integer));;}
    break;

  case 909:
#line 2118 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer), (yyvsp[(7) - (11)].real), (yyvsp[(8) - (11)].real), (yyvsp[(9) - (11)].integer),
	    (Coord::CoordSystem)(yyvsp[(10) - (11)].integer), (Coord::SkyFrame)(yyvsp[(11) - (11)].integer));;}
    break;

  case 910:
#line 2122 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str), (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 911:
#line 2126 "frame/parser.Y"
    {fr->markerAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 912:
#line 2128 "frame/parser.Y"
    {fr->markerBoxAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 913:
#line 2130 "frame/parser.Y"
    {fr->markerBpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 914:
#line 2132 "frame/parser.Y"
    {fr->markerBpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 915:
#line 2134 "frame/parser.Y"
    {fr->markerEllipseAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 916:
#line 2136 "frame/parser.Y"
    {fr->markerEpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 917:
#line 2138 "frame/parser.Y"
    {fr->markerEpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 918:
#line 2140 "frame/parser.Y"
    {fr->markerCpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 919:
#line 2142 "frame/parser.Y"
    {fr->markerCpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 920:
#line 2144 "frame/parser.Y"
    {fr->markerPolygonCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 921:
#line 2146 "frame/parser.Y"
    {fr->markerSegmentCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 922:
#line 2148 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 923:
#line 2150 "frame/parser.Y"
    {fr->markerAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 924:
#line 2152 "frame/parser.Y"
    {fr->markerBoxAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 925:
#line 2153 "frame/parser.Y"
    {fr->markerBpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 926:
#line 2155 "frame/parser.Y"
    {fr->markerEllipseAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 927:
#line 2157 "frame/parser.Y"
    {fr->markerDeleteCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].str));;}
    break;

  case 928:
#line 2158 "frame/parser.Y"
    {fr->markerEpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 929:
#line 2159 "frame/parser.Y"
    {fr->markerCpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 930:
#line 2161 "frame/parser.Y"
    {fr->markerPolygonDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 931:
#line 2163 "frame/parser.Y"
    {fr->markerSegmentDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 932:
#line 2164 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 933:
#line 2165 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 934:
#line 2166 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 935:
#line 2168 "frame/parser.Y"
    {fr->markerEditBeginCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 936:
#line 2170 "frame/parser.Y"
    {fr->markerEllipseRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real), (yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 937:
#line 2174 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 938:
#line 2177 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 939:
#line 2180 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 940:
#line 2184 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 941:
#line 2188 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 942:
#line 2193 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 943:
#line 2197 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 944:
#line 2198 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 945:
#line 2199 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 946:
#line 2201 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 947:
#line 2202 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 948:
#line 2204 "frame/parser.Y"
    {fr->markerLineCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 949:
#line 2208 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].integer), Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 950:
#line 2209 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 951:
#line 2210 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 952:
#line 2212 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 953:
#line 2215 "frame/parser.Y"
    {fr->markerPolygonPointCmd((yyvsp[(1) - (7)].integer),(yyvsp[(7) - (7)].str),(Coord::CoordSystem)(yyvsp[(4) - (7)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),(Coord::SkyFormat)(yyvsp[(6) - (7)].integer));;}
    break;

  case 954:
#line 2218 "frame/parser.Y"
    {fr->markerPolygonPointVarCmd((yyvsp[(1) - (8)].integer),(yyvsp[(8) - (8)].str),(Coord::CoordSystem)(yyvsp[(4) - (8)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (8)].integer),(Coord::SkyFormat)(yyvsp[(6) - (8)].integer));;}
    break;

  case 955:
#line 2221 "frame/parser.Y"
    {fr->markerPolygonResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 956:
#line 2224 "frame/parser.Y"
    {fr->markerSegmentResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 957:
#line 2227 "frame/parser.Y"
    {fr->markerPointShapeCmd((yyvsp[(1) - (4)].integer),(Point::PointShape)(yyvsp[(4) - (4)].integer));;}
    break;

  case 958:
#line 2228 "frame/parser.Y"
    {fr->markerPointSizeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 959:
#line 2229 "frame/parser.Y"
    {fr->markerPointGlyphCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 960:
#line 2233 "frame/parser.Y"
    {fr->markerProjectionCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(5) - (9)].vector)), Vector((yyvsp[(6) - (9)].vector)),
	    (Coord::CoordSystem)(yyvsp[(3) - (9)].integer), (Coord::SkyFrame)(yyvsp[(4) - (9)].integer), (yyvsp[(7) - (9)].real),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 961:
#line 2237 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 962:
#line 2239 "frame/parser.Y"
    {fr->markerRotateBeginCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 963:
#line 2240 "frame/parser.Y"
    {fr->markerRulerDistSpecCmd((yyvsp[(1) - (4)].integer), (yyvsp[(4) - (4)].str));;}
    break;

  case 964:
#line 2242 "frame/parser.Y"
    {fr->markerRulerPointCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 965:
#line 2245 "frame/parser.Y"
    {fr->markerRulerSystemCmd((yyvsp[(1) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 966:
#line 2248 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 967:
#line 2249 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 968:
#line 2251 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 969:
#line 2252 "frame/parser.Y"
    {fr->markerTextCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 970:
#line 2253 "frame/parser.Y"
    {fr->markerTextRotateCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 971:
#line 2255 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 972:
#line 2256 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 973:
#line 2258 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 974:
#line 2259 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 975:
#line 2262 "frame/parser.Y"
    {fr->markerVectorCmd((yyvsp[(1) - (10)].integer), Vector((yyvsp[(6) - (10)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (10)].integer), (Coord::SkyFrame)(yyvsp[(5) - (10)].integer),
	    (yyvsp[(9) - (10)].real), (Coord::CoordSystem)(yyvsp[(7) - (10)].integer), (Coord::DistFormat)(yyvsp[(8) - (10)].integer), (yyvsp[(10) - (10)].real));;}
    break;

  case 976:
#line 2265 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 977:
#line 2266 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 978:
#line 2268 "frame/parser.Y"
    {fr->markerKeyCmd();;}
    break;

  case 979:
#line 2269 "frame/parser.Y"
    {fr->markerKeyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 983:
#line 2274 "frame/parser.Y"
    {fr->markerPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 984:
#line 2275 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 985:
#line 2277 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 986:
#line 2279 "frame/parser.Y"
    {fr->markerRotateBeginCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 987:
#line 2281 "frame/parser.Y"
    {fr->markerRotateMotionCmd(Vector((yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real)),(yyvsp[(5) - (5)].integer));;}
    break;

  case 988:
#line 2282 "frame/parser.Y"
    {fr->markerRotateEndCmd();;}
    break;

  case 992:
#line 2288 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 993:
#line 2289 "frame/parser.Y"
    {fr->markerCopyCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 994:
#line 2290 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 995:
#line 2291 "frame/parser.Y"
    {fr->markerCutCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 996:
#line 2292 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 997:
#line 2293 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 998:
#line 2294 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 999:
#line 2295 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].str),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1000:
#line 2296 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1001:
#line 2297 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1002:
#line 2299 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].str),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 1003:
#line 2301 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1004:
#line 2302 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1005:
#line 2303 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1006:
#line 2304 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1007:
#line 2305 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1008:
#line 2307 "frame/parser.Y"
    {fr->markerTagEditCmd((yyvsp[(3) - (4)].str),(yyvsp[(4) - (4)].str));;}
    break;

  case 1009:
#line 2308 "frame/parser.Y"
    {fr->markerTagDeleteCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1010:
#line 2309 "frame/parser.Y"
    {fr->markerTagDeleteAllCmd();;}
    break;

  case 1011:
#line 2310 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1012:
#line 2311 "frame/parser.Y"
    {fr->markerTagUpdateCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1013:
#line 2313 "frame/parser.Y"
    {fr->markerPasteCmd();;}
    break;

  case 1014:
#line 2314 "frame/parser.Y"
    {fr->markerPasteCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1015:
#line 2315 "frame/parser.Y"
    {fr->markerUndoCmd();;}
    break;

  case 1016:
#line 2316 "frame/parser.Y"
    {fr->markerUnhighliteAllCmd();;}
    break;

  case 1017:
#line 2317 "frame/parser.Y"
    {fr->markerUnselectAllCmd();;}
    break;

  case 1018:
#line 2318 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1019:
#line 2319 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1020:
#line 2322 "frame/parser.Y"
    {(yyval.integer) = CallBack::SELECTCB;;}
    break;

  case 1021:
#line 2323 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNSELECTCB;;}
    break;

  case 1022:
#line 2324 "frame/parser.Y"
    {(yyval.integer) = CallBack::HIGHLITECB;;}
    break;

  case 1023:
#line 2325 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNHIGHLITECB;;}
    break;

  case 1024:
#line 2326 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEBEGINCB;;}
    break;

  case 1025:
#line 2327 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVECB;;}
    break;

  case 1026:
#line 2328 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEENDCB;;}
    break;

  case 1027:
#line 2329 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITBEGINCB;;}
    break;

  case 1028:
#line 2330 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITCB;;}
    break;

  case 1029:
#line 2331 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITENDCB;;}
    break;

  case 1030:
#line 2332 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEBEGINCB;;}
    break;

  case 1031:
#line 2333 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATECB;;}
    break;

  case 1032:
#line 2334 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEENDCB;;}
    break;

  case 1033:
#line 2335 "frame/parser.Y"
    {(yyval.integer) = CallBack::DELETECB;;}
    break;

  case 1034:
#line 2336 "frame/parser.Y"
    {(yyval.integer) = CallBack::TEXTCB;;}
    break;

  case 1035:
#line 2337 "frame/parser.Y"
    {(yyval.integer) = CallBack::COLORCB;;}
    break;

  case 1036:
#line 2338 "frame/parser.Y"
    {(yyval.integer) = CallBack::LINEWIDTHCB;;}
    break;

  case 1037:
#line 2339 "frame/parser.Y"
    {(yyval.integer) = CallBack::PROPERTYCB;;}
    break;

  case 1038:
#line 2340 "frame/parser.Y"
    {(yyval.integer) = CallBack::FONTCB;;}
    break;

  case 1039:
#line 2341 "frame/parser.Y"
    {(yyval.integer) = CallBack::KEYCB;;}
    break;

  case 1040:
#line 2342 "frame/parser.Y"
    {(yyval.integer) = CallBack::UPDATECB;;}
    break;

  case 1041:
#line 2345 "frame/parser.Y"
    {fr->markerCentroidCmd();;}
    break;

  case 1042:
#line 2346 "frame/parser.Y"
    {fr->markerCentroidCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1043:
#line 2347 "frame/parser.Y"
    {fr->markerCentroidAutoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1044:
#line 2348 "frame/parser.Y"
    {fr->markerCentroidRadiusCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1045:
#line 2349 "frame/parser.Y"
    {fr->markerCentroidIterationCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1046:
#line 2351 "frame/parser.Y"
    {
	  fr->markerCentroidIterationCmd((yyvsp[(2) - (3)].integer));
	  fr->markerCentroidRadiusCmd((yyvsp[(3) - (3)].real));
	;}
    break;

  case 1047:
#line 2361 "frame/parser.Y"
    {fr->createCircleCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1048:
#line 2369 "frame/parser.Y"
    {fr->createEllipseCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1049:
#line 2378 "frame/parser.Y"
    {fr->createBoxCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1050:
#line 2386 "frame/parser.Y"
    {fr->createPolygonCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
            Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1051:
#line 2392 "frame/parser.Y"
    {fr->createPolygonCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1052:
#line 2397 "frame/parser.Y"
    {fr->createSegmentCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1053:
#line 2403 "frame/parser.Y"
    {fr->createSegmentCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1054:
#line 2410 "frame/parser.Y"
    {fr->createLineCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    0, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1055:
#line 2418 "frame/parser.Y"
    {fr->createVectCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1056:
#line 2426 "frame/parser.Y"
    {fr->createTextCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real), 1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1057:
#line 2431 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1058:
#line 2436 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1059:
#line 2441 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::DIAMOND, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1060:
#line 2446 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CROSS, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1061:
#line 2451 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::EX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1062:
#line 2456 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::ARROW, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1063:
#line 2461 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOXCIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1064:
#line 2466 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::GLYPH, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(5) - (6)].str));;}
    break;

  case 1065:
#line 2471 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (7)].real),(yyvsp[(4) - (7)].real)),Coord::CANVAS),
	    Point::GLYPH, (yyvsp[(5) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(6) - (7)].str));;}
    break;

  case 1066:
#line 2480 "frame/parser.Y"
    {fr->createRulerCmd(fr->mapToRef(Vector((yyvsp[(2) - (11)].real),(yyvsp[(3) - (11)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (11)].real),(yyvsp[(5) - (11)].real)),Coord::CANVAS),
            (Coord::CoordSystem)(yyvsp[(6) - (11)].integer), (Coord::SkyFrame)(yyvsp[(7) - (11)].integer),
            (Coord::CoordSystem)(yyvsp[(8) - (11)].integer), (Coord::DistFormat)(yyvsp[(9) - (11)].integer), (yyvsp[(10) - (11)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1067:
#line 2490 "frame/parser.Y"
    {fr->createCompassCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),
	    "N", "E", 1, 1,
	    (Coord::CoordSystem)(yyvsp[(5) - (7)].integer), (Coord::SkyFrame)(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1068:
#line 2500 "frame/parser.Y"
    {fr->createProjectionCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1069:
#line 2509 "frame/parser.Y"
    {fr->createAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real),(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1070:
#line 2517 "frame/parser.Y"
    {fr->createEllipseAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1071:
#line 2527 "frame/parser.Y"
    {fr->createBoxAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1072:
#line 2537 "frame/parser.Y"
    {fr->createCpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].integer),
	    (yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1073:
#line 2547 "frame/parser.Y"
    {fr->createEpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1074:
#line 2559 "frame/parser.Y"
    {fr->createBpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1075:
#line 2568 "frame/parser.Y"
    {fr->createCompositeCmd(
	    (yyvsp[(2) - (3)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1077:
#line 2576 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 1078:
#line 2578 "frame/parser.Y"
    {
	  if ((yyvsp[(1) - (1)].integer) < 0 || (yyvsp[(1) - (1)].integer) > 1) {
	    fr->error("composite operation must be 0 (union) or 1 (intersection)");
	    YYERROR;
	  }
	  (yyval.integer)=(yyvsp[(1) - (1)].integer);
	;}
    break;

  case 1079:
#line 2587 "frame/parser.Y"
    {fr->createTemplateCmd(fr->mapToRef(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)),Coord::CANVAS), (yyvsp[(1) - (3)].str));;}
    break;

  case 1080:
#line 2589 "frame/parser.Y"
    {fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)),Coord::CANVAS), (yyvsp[(2) - (4)].str));;}
    break;

  case 1081:
#line 2591 "frame/parser.Y"
    {
	    // backward compatibility
	    fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Coord::CANVAS), (yyvsp[(4) - (4)].str));
	  ;}
    break;

  case 1082:
#line 2596 "frame/parser.Y"
    {fr->createTemplateCmd(Vector((yyvsp[(4) - (4)].vector)),(Coord::CoordSystem)(yyvsp[(2) - (4)].integer),(Coord::SkyFrame)(yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 1083:
#line 2599 "frame/parser.Y"
    {fr->markerDeleteAllCmd(0);;}
    break;

  case 1084:
#line 2600 "frame/parser.Y"
    {fr->markerDeleteAllCmd(1);;}
    break;

  case 1085:
#line 2601 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerDeleteAllCmd(0);
        ;}
    break;

  case 1086:
#line 2608 "frame/parser.Y"
    {fr->markerEditBeginCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1087:
#line 2610 "frame/parser.Y"
    {fr->markerEditMotionCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1088:
#line 2611 "frame/parser.Y"
    {fr->markerEditEndCmd();;}
    break;

  case 1089:
#line 2614 "frame/parser.Y"
    {(yyval.integer) = Base::DS9;;}
    break;

  case 1090:
#line 2615 "frame/parser.Y"
    {(yyval.integer) = Base::XML;;}
    break;

  case 1091:
#line 2616 "frame/parser.Y"
    {(yyval.integer) = Base::CIAO;;}
    break;

  case 1092:
#line 2617 "frame/parser.Y"
    {(yyval.integer) = Base::SAOTNG;;}
    break;

  case 1093:
#line 2618 "frame/parser.Y"
    {(yyval.integer) = Base::SAOIMAGE;;}
    break;

  case 1094:
#line 2619 "frame/parser.Y"
    {(yyval.integer) = Base::PROS;;}
    break;

  case 1095:
#line 2620 "frame/parser.Y"
    {(yyval.integer) = Base::RAWXY;;}
    break;

  case 1097:
#line 2624 "frame/parser.Y"
    {fr->getMarkerColorCmd();;}
    break;

  case 1098:
#line 2625 "frame/parser.Y"
    {fr->getMarkerFontCmd();;}
    break;

  case 1099:
#line 2626 "frame/parser.Y"
    {fr->getMarkerEpsilonCmd();;}
    break;

  case 1100:
#line 2627 "frame/parser.Y"
    {fr->getMarkerHandleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1101:
#line 2628 "frame/parser.Y"
    {fr->getMarkerIdCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1102:
#line 2631 "frame/parser.Y"
    {fr->getMarkerAnalysisPandaCmd((yyvsp[(1) - (8)].integer),(yyvsp[(4) - (8)].str),(yyvsp[(5) - (8)].str),(yyvsp[(6) - (8)].str),(Coord::CoordSystem)(yyvsp[(7) - (8)].integer),(yyvsp[(8) - (8)].integer));;}
    break;

  case 1103:
#line 2633 "frame/parser.Y"
    {fr->getMarkerAnalysisHistogramCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(yyvsp[(5) - (6)].str),(yyvsp[(6) - (6)].integer));;}
    break;

  case 1104:
#line 2635 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot2dCmd((yyvsp[(1) - (10)].integer),(yyvsp[(4) - (10)].str),(yyvsp[(5) - (10)].str),(yyvsp[(6) - (10)].str),(yyvsp[(7) - (10)].str),(Coord::CoordSystem)(yyvsp[(8) - (10)].integer), (Coord::SkyFrame)(yyvsp[(9) - (10)].integer), (Marker::AnalysisMethod)(yyvsp[(10) - (10)].integer));;}
    break;

  case 1105:
#line 2637 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot3dCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Marker::AnalysisMethod)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1106:
#line 2639 "frame/parser.Y"
    {fr->getMarkerAnalysisRadialCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(yyvsp[(6) - (7)].str),(Coord::CoordSystem)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1107:
#line 2641 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1108:
#line 2643 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1109:
#line 2645 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataAllCmd((Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1110:
#line 2647 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsFieldsCmd();;}
    break;

  case 1111:
#line 2649 "frame/parser.Y"
    {fr->getMarkerIdAllCmd();;}
    break;

  case 1112:
#line 2650 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1113:
#line 2651 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1114:
#line 2653 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (4)].integer),(Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1115:
#line 2655 "frame/parser.Y"
    {fr->getMarkerAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1116:
#line 2658 "frame/parser.Y"
    {fr->getMarkerBoxAnnulusRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1117:
#line 2660 "frame/parser.Y"
    {fr->getMarkerBoxRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1118:
#line 2661 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1119:
#line 2662 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1120:
#line 2664 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1121:
#line 2666 "frame/parser.Y"
    {fr->getMarkerBpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1122:
#line 2669 "frame/parser.Y"
    {fr->getMarkerCenterCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(3) - (5)].integer), (Coord::SkyFrame)(yyvsp[(4) - (5)].integer),
	    (Coord::SkyFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1123:
#line 2672 "frame/parser.Y"
    {fr->getMarkerCircleRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1124:
#line 2673 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1125:
#line 2674 "frame/parser.Y"
    {fr->getMarkerCompassArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1126:
#line 2675 "frame/parser.Y"
    {fr->getMarkerCompassEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1127:
#line 2676 "frame/parser.Y"
    {fr->getMarkerCompassLabelCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1128:
#line 2678 "frame/parser.Y"
    {fr->getMarkerCompassRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1129:
#line 2679 "frame/parser.Y"
    {fr->getMarkerCompassSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1130:
#line 2680 "frame/parser.Y"
    {fr->getMarkerCompositeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1131:
#line 2681 "frame/parser.Y"
    {fr->getMarkerCompositeAreaCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1132:
#line 2682 "frame/parser.Y"
    {fr->getMarkerCompositeOperationCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1133:
#line 2683 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1134:
#line 2684 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1135:
#line 2686 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1136:
#line 2688 "frame/parser.Y"
    {fr->getMarkerCpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1137:
#line 2690 "frame/parser.Y"
    {fr->getMarkerEllipseRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1138:
#line 2692 "frame/parser.Y"
    {fr->getMarkerEllipseAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1139:
#line 2694 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1140:
#line 2695 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1141:
#line 2697 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1142:
#line 2699 "frame/parser.Y"
    {fr->getMarkerEpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1143:
#line 2701 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1144:
#line 2702 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1145:
#line 2703 "frame/parser.Y"
    {fr->getMarkerLineArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1146:
#line 2704 "frame/parser.Y"
    {fr->getMarkerLineEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1147:
#line 2706 "frame/parser.Y"
    {fr->getMarkerLineLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1148:
#line 2708 "frame/parser.Y"
    {fr->getMarkerLineCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1149:
#line 2711 "frame/parser.Y"
    {fr->getMarkerMapLenFromRefCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1150:
#line 2714 "frame/parser.Y"
    {fr->getMarkerPointShapeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1151:
#line 2715 "frame/parser.Y"
    {fr->getMarkerPointSizeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1152:
#line 2716 "frame/parser.Y"
    {fr->getMarkerPointGlyphCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1153:
#line 2718 "frame/parser.Y"
    {fr->getMarkerPolygonPointCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer),(Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1154:
#line 2721 "frame/parser.Y"
    {fr->getMarkerProjectionPointsCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1155:
#line 2724 "frame/parser.Y"
    {fr->getMarkerProjectionLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1156:
#line 2727 "frame/parser.Y"
    {fr->getMarkerProjectionWidthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1157:
#line 2728 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1158:
#line 2729 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1159:
#line 2730 "frame/parser.Y"
    {fr->getMarkerRulerDistSpecCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1160:
#line 2732 "frame/parser.Y"
    {fr->getMarkerRulerLengthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1161:
#line 2734 "frame/parser.Y"
    {fr->getMarkerRulerPointCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1162:
#line 2736 "frame/parser.Y"
    {fr->getMarkerRulerSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1163:
#line 2737 "frame/parser.Y"
    {fr->getMarkerSelectedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1164:
#line 2739 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1165:
#line 2740 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1166:
#line 2741 "frame/parser.Y"
    {fr->getMarkerTextCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1167:
#line 2742 "frame/parser.Y"
    {fr->getMarkerTextRotateCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1168:
#line 2743 "frame/parser.Y"
    {fr->getMarkerTypeCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1169:
#line 2745 "frame/parser.Y"
    {fr->getMarkerVectorArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1170:
#line 2746 "frame/parser.Y"
    {fr->getMarkerVectorEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1171:
#line 2748 "frame/parser.Y"
    {fr->getMarkerVectorLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1172:
#line 2750 "frame/parser.Y"
    {fr->getMarkerVectorCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1173:
#line 2752 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1174:
#line 2753 "frame/parser.Y"
    {fr->getMarkerDashListCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1176:
#line 2755 "frame/parser.Y"
    {fr->getMarkerHighlitedNumberCmd();;}
    break;

  case 1177:
#line 2756 "frame/parser.Y"
    {fr->getMarkerNumberCmd();;}
    break;

  case 1178:
#line 2758 "frame/parser.Y"
    {fr->getMarkerPolygonSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1179:
#line 2760 "frame/parser.Y"
    {fr->getMarkerSegmentSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1180:
#line 2761 "frame/parser.Y"
    {fr->getMarkerPreserveCmd();;}
    break;

  case 1181:
#line 2762 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1183:
#line 2764 "frame/parser.Y"
    {fr->getMarkerSelectedNumberCmd();;}
    break;

  case 1185:
#line 2768 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1186:
#line 2769 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1187:
#line 2770 "frame/parser.Y"
    {fr->getMarkerIdCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1188:
#line 2771 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1189:
#line 2772 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1190:
#line 2773 "frame/parser.Y"
    {fr->getMarkerTagNumberCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1191:
#line 2775 "frame/parser.Y"
    {fr->getMarkerTagsCmd();;}
    break;

  case 1192:
#line 2776 "frame/parser.Y"
    {fr->getMarkerTagDefaultNameCmd();;}
    break;

  case 1193:
#line 2778 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd();;}
    break;

  case 1194:
#line 2779 "frame/parser.Y"
    {fr->getMarkerDashListCmd();;}
    break;

  case 1195:
#line 2782 "frame/parser.Y"
    {fr->getMarkerCentroidAutoCmd();;}
    break;

  case 1196:
#line 2783 "frame/parser.Y"
    {fr->getMarkerCentroidRadiusCmd();;}
    break;

  case 1197:
#line 2784 "frame/parser.Y"
    {fr->getMarkerCentroidIterationCmd();;}
    break;

  case 1198:
#line 2785 "frame/parser.Y"
    {fr->getMarkerCentroidOptionCmd();;}
    break;

  case 1199:
#line 2788 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd();;}
    break;

  case 1200:
#line 2789 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1201:
#line 2792 "frame/parser.Y"
    {fr->getMarkerSelectedCmd();;}
    break;

  case 1202:
#line 2793 "frame/parser.Y"
    {fr->getMarkerSelectedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1203:
#line 2796 "frame/parser.Y"
    {fr->getMarkerShowCmd();;}
    break;

  case 1204:
#line 2797 "frame/parser.Y"
    {fr->getMarkerShowTextCmd();;}
    break;

  case 1205:
#line 2800 "frame/parser.Y"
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

  case 1206:
#line 2813 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1207:
#line 2814 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1208:
#line 2818 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1209:
#line 2819 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1210:
#line 2823 "frame/parser.Y"
    {fr->markerLayerCmd(Base::CATALOG);;}
    break;

  case 1211:
#line 2824 "frame/parser.Y"
    {fr->markerLayerCmd(Base::FOOTPRINT);;}
    break;

  case 1212:
#line 2829 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(1) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(2) - (7)].integer), (Coord::SkyFrame)(yyvsp[(3) - (7)].integer), (Coord::SkyFormat)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), 0, propQMask, propQValue, taglist);;}
    break;

  case 1213:
#line 2833 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(2) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(3) - (8)].integer), (Coord::SkyFrame)(yyvsp[(4) - (8)].integer), (Coord::SkyFormat)(yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), 1, propQMask, propQValue, taglist);;}
    break;

  case 1214:
#line 2838 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1215:
#line 2840 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].str),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1216:
#line 2843 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1217:
#line 2845 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1218:
#line 2848 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (2)].str), "green");;}
    break;

  case 1219:
#line 2850 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (3)].str), (yyvsp[(3) - (3)].str));;}
    break;

  case 1220:
#line 2853 "frame/parser.Y"
    {fr->markerMoveCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1221:
#line 2854 "frame/parser.Y"
    {fr->markerFrontCmd();;}
    break;

  case 1222:
#line 2855 "frame/parser.Y"
    {fr->markerBackCmd();;}
    break;

  case 1223:
#line 2856 "frame/parser.Y"
    {fr->markerMoveBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1224:
#line 2857 "frame/parser.Y"
    {fr->markerMoveMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1225:
#line 2858 "frame/parser.Y"
    {fr->markerMoveEndCmd();;}
    break;

  case 1226:
#line 2860 "frame/parser.Y"
    {fr->markerMoveToCmd(Vector((yyvsp[(4) - (4)].vector)), (Coord::CoordSystem)(yyvsp[(2) - (4)].integer), (Coord::SkyFrame)(yyvsp[(3) - (4)].integer));;}
    break;

  case 1229:
#line 2867 "frame/parser.Y"
    {setProps(&currentProps,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1230:
#line 2868 "frame/parser.Y"
    {strncpy(currentColor,(yyvsp[(3) - (3)].str),16);;}
    break;

  case 1231:
#line 2869 "frame/parser.Y"
    {currentDash[0]=(yyvsp[(3) - (4)].integer);currentDash[1]=(yyvsp[(4) - (4)].integer);;}
    break;

  case 1232:
#line 2870 "frame/parser.Y"
    {currentWidth = (yyvsp[(3) - (3)].integer);;}
    break;

  case 1233:
#line 2871 "frame/parser.Y"
    {strncpy(currentFont,(yyvsp[(3) - (3)].str),32);;}
    break;

  case 1234:
#line 2872 "frame/parser.Y"
    {strncpy(currentText,(yyvsp[(3) - (3)].str),80);;}
    break;

  case 1237:
#line 2877 "frame/parser.Y"
    {(yyval.integer) = Marker::NONE;;}
    break;

  case 1238:
#line 2878 "frame/parser.Y"
    {(yyval.integer) = Marker::SELECT;;}
    break;

  case 1239:
#line 2879 "frame/parser.Y"
    {(yyval.integer) = Marker::HIGHLITE;;}
    break;

  case 1240:
#line 2880 "frame/parser.Y"
    {(yyval.integer) = Marker::DASH;;}
    break;

  case 1241:
#line 2881 "frame/parser.Y"
    {(yyval.integer) = Marker::FIXED;;}
    break;

  case 1242:
#line 2882 "frame/parser.Y"
    {(yyval.integer) = Marker::EDIT;;}
    break;

  case 1243:
#line 2883 "frame/parser.Y"
    {(yyval.integer) = Marker::MOVE;;}
    break;

  case 1244:
#line 2884 "frame/parser.Y"
    {(yyval.integer) = Marker::ROTATE;;}
    break;

  case 1245:
#line 2885 "frame/parser.Y"
    {(yyval.integer) = Marker::DELETE;;}
    break;

  case 1246:
#line 2886 "frame/parser.Y"
    {(yyval.integer) = Marker::INCLUDE;;}
    break;

  case 1247:
#line 2887 "frame/parser.Y"
    {(yyval.integer) = Marker::SOURCE;;}
    break;

  case 1248:
#line 2888 "frame/parser.Y"
    {(yyval.integer) = Marker::FILL;;}
    break;

  case 1251:
#line 2895 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1252:
#line 2896 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1254:
#line 2900 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(1) - (6)].str), (Base::MarkerFormat)(yyvsp[(2) - (6)].integer), (Coord::CoordSystem)(yyvsp[(3) - (6)].integer), (Coord::SkyFrame)(yyvsp[(4) - (6)].integer), (Coord::SkyFormat)(yyvsp[(5) - (6)].integer), (yyvsp[(6) - (6)].integer), 0);;}
    break;

  case 1255:
#line 2902 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(2) - (7)].str), (Base::MarkerFormat)(yyvsp[(3) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer), (Coord::SkyFormat)(yyvsp[(6) - (7)].integer), (yyvsp[(7) - (7)].integer), 1);;}
    break;

  case 1256:
#line 2903 "frame/parser.Y"
    {fr->markerSaveTemplateCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1257:
#line 2906 "frame/parser.Y"
    {fr->markerSelectAllCmd();;}
    break;

  case 1258:
#line 2907 "frame/parser.Y"
    {fr->markerSelectOnlyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1259:
#line 2908 "frame/parser.Y"
    {fr->markerSelectToggleCmd();;}
    break;

  case 1260:
#line 2909 "frame/parser.Y"
    {fr->markerSelectToggleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1261:
#line 2910 "frame/parser.Y"
    {fr->markerSelectFirstCmd();;}
    break;

  case 1262:
#line 2911 "frame/parser.Y"
    {fr->markerSelectLastCmd();;}
    break;

  case 1263:
#line 2914 "frame/parser.Y"
    {fr->markerShowCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1264:
#line 2915 "frame/parser.Y"
    {fr->markerShowTextCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1267:
#line 2923 "frame/parser.Y"
    {propQMask |= (yyvsp[(1) - (3)].integer); setProps(&propQValue,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1268:
#line 2926 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1269:
#line 2927 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1273:
#line 2934 "frame/parser.Y"
    {taglist.append(new Tag((yyvsp[(3) - (3)].str)));;}
    break;

  case 1274:
#line 2937 "frame/parser.Y"
    {cblist.append(
	new CallBack(fr->getInterp(),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str)));;}
    break;

  case 1275:
#line 2941 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1276:
#line 2942 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1277:
#line 2943 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1278:
#line 2944 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1279:
#line 2945 "frame/parser.Y"
    {fr->layerColorCmd(0,(yyvsp[(2) - (2)].str));;}
    break;

  case 1280:
#line 2946 "frame/parser.Y"
    {fr->layerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1281:
#line 2947 "frame/parser.Y"
    {fr->layerBlendCmd(0,(FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1282:
#line 2948 "frame/parser.Y"
    {fr->layerBlendCmd((yyvsp[(1) - (3)].integer),(FitsMask::MaskBlend)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1283:
#line 2949 "frame/parser.Y"
    {fr->layerTransparencyCmd(0,(yyvsp[(2) - (2)].real));;}
    break;

  case 1284:
#line 2950 "frame/parser.Y"
    {fr->layerTransparencyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 1285:
#line 2951 "frame/parser.Y"
    {fr->layerViewCmd(0,(yyvsp[(2) - (2)].integer));;}
    break;

  case 1286:
#line 2952 "frame/parser.Y"
    {fr->layerViewCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1287:
#line 2954 "frame/parser.Y"
    {fr->layerShowCmd(0);;}
    break;

  case 1288:
#line 2955 "frame/parser.Y"
    {fr->layerShowCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1289:
#line 2956 "frame/parser.Y"
    {fr->layerHideCmd(0);;}
    break;

  case 1290:
#line 2957 "frame/parser.Y"
    {fr->layerHideCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1291:
#line 2958 "frame/parser.Y"
    {fr->layerDeleteCmd(0);;}
    break;

  case 1292:
#line 2959 "frame/parser.Y"
    {fr->layerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1293:
#line 2960 "frame/parser.Y"
    {fr->layerUpCmd(0);;}
    break;

  case 1294:
#line 2961 "frame/parser.Y"
    {fr->layerUpCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1295:
#line 2962 "frame/parser.Y"
    {fr->layerDownCmd(0);;}
    break;

  case 1296:
#line 2963 "frame/parser.Y"
    {fr->layerDownCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1297:
#line 2964 "frame/parser.Y"
    {fr->layerTopCmd(0);;}
    break;

  case 1298:
#line 2965 "frame/parser.Y"
    {fr->layerTopCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1299:
#line 2966 "frame/parser.Y"
    {fr->layerBottomCmd(0);;}
    break;

  case 1300:
#line 2967 "frame/parser.Y"
    {fr->layerBottomCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1301:
#line 2970 "frame/parser.Y"
    {fr->maskClearCmd();;}
    break;

  case 1302:
#line 2971 "frame/parser.Y"
    {fr->maskColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1303:
#line 2972 "frame/parser.Y"
    {fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1304:
#line 2974 "frame/parser.Y"
    {fr->maskMarkCmd(FitsMask::LOGICALAND,(yyvsp[(3) - (3)].real));;}
    break;

  case 1305:
#line 2975 "frame/parser.Y"
    {fr->maskRangeCmd((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real));;}
    break;

  case 1306:
#line 2976 "frame/parser.Y"
    {fr->maskSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1307:
#line 2977 "frame/parser.Y"
    {fr->maskTransparencyCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1308:
#line 2978 "frame/parser.Y"
    {fr->maskBlendCmd((FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1309:
#line 2979 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1310:
#line 2984 "frame/parser.Y"
    {fr->maskColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1311:
#line 2985 "frame/parser.Y"
    {fr->maskMarkCmd((yyvsp[(1) - (3)].integer),(FitsMask::MaskType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1312:
#line 2987 "frame/parser.Y"
    {fr->maskMarkCmd((yyvsp[(1) - (4)].integer),FitsMask::LOGICALAND,(yyvsp[(4) - (4)].real));;}
    break;

  case 1313:
#line 2988 "frame/parser.Y"
    {fr->maskRangeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real));;}
    break;

  case 1314:
#line 2989 "frame/parser.Y"
    {fr->maskViewCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1315:
#line 2990 "frame/parser.Y"
    {fr->maskDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1316:
#line 2991 "frame/parser.Y"
    {fr->maskUpCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1317:
#line 2992 "frame/parser.Y"
    {fr->maskDownCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1318:
#line 2995 "frame/parser.Y"
    {fr->orientCmd(Coord::XX);;}
    break;

  case 1319:
#line 2996 "frame/parser.Y"
    {fr->orientCmd(Coord::YY);;}
    break;

  case 1320:
#line 2997 "frame/parser.Y"
    {fr->orientCmd(Coord::XY);;}
    break;

  case 1321:
#line 2998 "frame/parser.Y"
    {fr->orientCmd(Coord::NORMAL);;}
    break;

  case 1322:
#line 3002 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1323:
#line 3003 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1324:
#line 3005 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1325:
#line 3010 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1327:
#line 3012 "frame/parser.Y"
    {fr->panBBoxCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1329:
#line 3014 "frame/parser.Y"
    {fr->panPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1330:
#line 3017 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1331:
#line 3019 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1332:
#line 3024 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1333:
#line 3027 "frame/parser.Y"
    {fr->panBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1334:
#line 3028 "frame/parser.Y"
    {fr->panMotionCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1335:
#line 3029 "frame/parser.Y"
    {fr->panEndCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1336:
#line 3032 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1337:
#line 3034 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->pannerCmd((Coord::CoordSystem)(yyvsp[(2) - (3)].integer),(Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1338:
#line 3038 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 1339:
#line 3039 "frame/parser.Y"
    {fr->updatePannerCmd();;}
    break;

  case 1340:
#line 3043 "frame/parser.Y"
    {fr->psColorSpaceCmd((PSColorSpace)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1341:
#line 3044 "frame/parser.Y"
    {fr->psLevelCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1342:
#line 3045 "frame/parser.Y"
    {fr->psResolutionCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1343:
#line 3046 "frame/parser.Y"
    {
	  // backward compatibility with backup
	;}
    break;

  case 1344:
#line 3052 "frame/parser.Y"
    {fr->precCmd((yyvsp[(1) - (9)].integer),(yyvsp[(2) - (9)].integer),(yyvsp[(3) - (9)].integer),(yyvsp[(4) - (9)].integer),(yyvsp[(5) - (9)].integer),(yyvsp[(6) - (9)].integer),(yyvsp[(7) - (9)].integer),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 1345:
#line 3053 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->precCmd((yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));
	;}
    break;

  case 1346:
#line 3059 "frame/parser.Y"
    {(yyval.integer) = BW;;}
    break;

  case 1347:
#line 3060 "frame/parser.Y"
    {(yyval.integer) = GRAY;;}
    break;

  case 1348:
#line 3061 "frame/parser.Y"
    {(yyval.integer) = RGB;;}
    break;

  case 1349:
#line 3062 "frame/parser.Y"
    {(yyval.integer) = CMYK;;}
    break;

  case 1352:
#line 3070 "frame/parser.Y"
    {fr->regionHighliteBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1353:
#line 3072 "frame/parser.Y"
    {fr->regionHighliteMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1354:
#line 3073 "frame/parser.Y"
    {fr->regionHighliteEndCmd();;}
    break;

  case 1355:
#line 3074 "frame/parser.Y"
    {fr->regionHighliteShiftEndCmd();;}
    break;

  case 1356:
#line 3078 "frame/parser.Y"
    {fr->regionSelectBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1357:
#line 3079 "frame/parser.Y"
    {fr->regionSelectMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1358:
#line 3080 "frame/parser.Y"
    {fr->regionSelectEndCmd();;}
    break;

  case 1359:
#line 3081 "frame/parser.Y"
    {fr->regionSelectShiftEndCmd();;}
    break;

  case 1360:
#line 3084 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::MIP;;}
    break;

  case 1361:
#line 3085 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AIP;;}
    break;

  case 1362:
#line 3086 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::FIP;;}
    break;

  case 1363:
#line 3089 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::NONE;;}
    break;

  case 1364:
#line 3090 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AZIMUTH;;}
    break;

  case 1365:
#line 3091 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::ELEVATION;;}
    break;

  case 1366:
#line 3094 "frame/parser.Y"
    {fr->revealCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1367:
#line 3095 "frame/parser.Y"
    {fr->revealClearCmd();;}
    break;

  case 1368:
#line 3098 "frame/parser.Y"
    {fr->setRGBChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1369:
#line 3099 "frame/parser.Y"
    {fr->setRGBSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1370:
#line 3100 "frame/parser.Y"
    {fr->setRGBViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1371:
#line 3104 "frame/parser.Y"
    {fr->setMultiColorSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1372:
#line 3107 "frame/parser.Y"
    {fr->setHLSChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1373:
#line 3108 "frame/parser.Y"
    {fr->setHLSChannelCmd("hue");;}
    break;

  case 1374:
#line 3109 "frame/parser.Y"
    {fr->setHLSChannelCmd("saturation");;}
    break;

  case 1375:
#line 3110 "frame/parser.Y"
    {fr->setHLSSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1376:
#line 3111 "frame/parser.Y"
    {fr->setHLSViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1377:
#line 3114 "frame/parser.Y"
    {fr->setHSVChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1378:
#line 3115 "frame/parser.Y"
    {fr->setHSVChannelCmd("hue");;}
    break;

  case 1379:
#line 3116 "frame/parser.Y"
    {fr->setHSVChannelCmd("saturation");;}
    break;

  case 1380:
#line 3117 "frame/parser.Y"
    {fr->setHSVChannelCmd("value");;}
    break;

  case 1381:
#line 3118 "frame/parser.Y"
    {fr->setHSVSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1382:
#line 3119 "frame/parser.Y"
    {fr->setHSVViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1383:
#line 3122 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1384:
#line 3123 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (2)].real))));;}
    break;

  case 1386:
#line 3125 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (2)].real))));;}
    break;

  case 1387:
#line 3126 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (3)].real))));;}
    break;

  case 1388:
#line 3129 "frame/parser.Y"
    {fr->rotateBeginCmd();;}
    break;

  case 1389:
#line 3130 "frame/parser.Y"
    {fr->rotateMotionCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1390:
#line 3131 "frame/parser.Y"
    {fr->rotateEndCmd();;}
    break;

  case 1396:
#line 3139 "frame/parser.Y"
    {fr->savePhotoCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1397:
#line 3142 "frame/parser.Y"
    {fr->savePixelMaskFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1398:
#line 3143 "frame/parser.Y"
    {fr->savePixelMaskChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1399:
#line 3144 "frame/parser.Y"
    {fr->savePixelMaskSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1400:
#line 3148 "frame/parser.Y"
    {fr->saveArrayFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1401:
#line 3150 "frame/parser.Y"
    {fr->saveArrayChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1402:
#line 3152 "frame/parser.Y"
    {fr->saveArraySocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1419:
#line 3173 "frame/parser.Y"
    {fr->saveFitsFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1420:
#line 3174 "frame/parser.Y"
    {fr->saveFitsChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1421:
#line 3175 "frame/parser.Y"
    {fr->saveFitsSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1422:
#line 3178 "frame/parser.Y"
    {fr->saveFitsTableFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1423:
#line 3179 "frame/parser.Y"
    {fr->saveFitsTableChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1424:
#line 3180 "frame/parser.Y"
    {fr->saveFitsTableSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1425:
#line 3183 "frame/parser.Y"
    {fr->saveFitsSliceFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1426:
#line 3184 "frame/parser.Y"
    {fr->saveFitsSliceChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1427:
#line 3185 "frame/parser.Y"
    {fr->saveFitsSliceSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1428:
#line 3188 "frame/parser.Y"
    {fr->saveFitsExtCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1429:
#line 3189 "frame/parser.Y"
    {fr->saveFitsExtCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1430:
#line 3190 "frame/parser.Y"
    {fr->saveFitsExtCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1432:
#line 3194 "frame/parser.Y"
    {fr->saveFitsMosaicFileCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1433:
#line 3195 "frame/parser.Y"
    {fr->saveFitsMosaicChannelCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1434:
#line 3196 "frame/parser.Y"
    {fr->saveFitsMosaicSocketCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1435:
#line 3199 "frame/parser.Y"
    {fr->saveFitsMosaicImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1436:
#line 3200 "frame/parser.Y"
    {fr->saveFitsMosaicImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1437:
#line 3201 "frame/parser.Y"
    {fr->saveFitsMosaicImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1438:
#line 3205 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1439:
#line 3207 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1440:
#line 3209 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1441:
#line 3212 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1442:
#line 3213 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1443:
#line 3214 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1444:
#line 3217 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1445:
#line 3218 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1446:
#line 3219 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1447:
#line 3223 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1448:
#line 3225 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1449:
#line 3227 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1450:
#line 3230 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1451:
#line 3231 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1452:
#line 3232 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1453:
#line 3235 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1454:
#line 3236 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1455:
#line 3237 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1456:
#line 3241 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1457:
#line 3243 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1458:
#line 3245 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1459:
#line 3248 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1460:
#line 3249 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1461:
#line 3250 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1462:
#line 3253 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1463:
#line 3254 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1464:
#line 3255 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1465:
#line 3258 "frame/parser.Y"
    {fr->saveFitsResampleFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1466:
#line 3259 "frame/parser.Y"
    {fr->saveFitsResampleChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1467:
#line 3260 "frame/parser.Y"
    {fr->saveFitsResampleSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1468:
#line 3264 "frame/parser.Y"
    {fr->saveNRRDFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1469:
#line 3266 "frame/parser.Y"
    {fr->saveNRRDChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1470:
#line 3268 "frame/parser.Y"
    {fr->saveNRRDSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1471:
#line 3272 "frame/parser.Y"
    {fr->saveENVIFileCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (FitsFile::ArchType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1472:
#line 3276 "frame/parser.Y"
    {fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real));;}
    break;

  case 1473:
#line 3278 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1474:
#line 3282 "frame/parser.Y"
    {fr->smoothDeleteCmd();;}
    break;

  case 1475:
#line 3285 "frame/parser.Y"
    {(yyval.integer) = Context::BOXCAR;;}
    break;

  case 1476:
#line 3286 "frame/parser.Y"
    {(yyval.integer) = Context::TOPHAT;;}
    break;

  case 1477:
#line 3287 "frame/parser.Y"
    {(yyval.integer) = Context::GAUSSIAN;;}
    break;

  case 1478:
#line 3288 "frame/parser.Y"
    {(yyval.integer) = Context::ELLIPTIC;;}
    break;

  case 1479:
#line 3291 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1480:
#line 3293 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(1) - (5)].integer),BBox((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1481:
#line 3295 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1482:
#line 3298 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(2) - (6)].integer),BBox((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 1484:
#line 3300 "frame/parser.Y"
    {fr->updateFitsCenterCmd();;}
    break;

  case 1485:
#line 3302 "frame/parser.Y"
    {fr->updateFitsCenterCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1486:
#line 3305 "frame/parser.Y"
    {fr->sliceCmd(2,(yyvsp[(1) - (1)].integer));;}
    break;

  case 1487:
#line 3306 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1488:
#line 3307 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].real), (Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1489:
#line 3310 "frame/parser.Y"
    {fr->warpCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1490:
#line 3311 "frame/parser.Y"
    {fr->warpToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1491:
#line 3315 "frame/parser.Y"
    {fr->wcsCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1493:
#line 3317 "frame/parser.Y"
    {fr->wcsResetCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1496:
#line 3322 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1497:
#line 3323 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1498:
#line 3324 "frame/parser.Y"
    {fr->wcsAppendTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1499:
#line 3327 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1500:
#line 3328 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1501:
#line 3329 "frame/parser.Y"
    {fr->wcsReplaceTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1502:
#line 3332 "frame/parser.Y"
    {fr->wcsAlignCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1503:
#line 3334 "frame/parser.Y"
    {
	  // used by backup
	  fr->wcsAlignCmd((yyvsp[(1) - (3)].integer), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1504:
#line 3339 "frame/parser.Y"
    {fr->wcsAlign2Cmd((yyvsp[(2) - (4)].integer), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1505:
#line 3340 "frame/parser.Y"
    {fr->wcsAlignPointerClearCmd();;}
    break;

  case 1506:
#line 3343 "frame/parser.Y"
    {
#ifdef __WIN32
	  fr->win32PrintCmd();
#endif
	;}
    break;

  case 1507:
#line 3350 "frame/parser.Y"
    {fr->zoomCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1508:
#line 3352 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1509:
#line 3354 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1510:
#line 3359 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(6) - (6)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 1512:
#line 3363 "frame/parser.Y"
    {fr->zoomToFitCmd(1);;}
    break;

  case 1513:
#line 3364 "frame/parser.Y"
    {fr->zoomToFitCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1514:
#line 3365 "frame/parser.Y"
    {fr->zoomToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1515:
#line 3367 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1516:
#line 3369 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1517:
#line 3374 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)), Vector((yyvsp[(6) - (6)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (6)].integer), (Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;


/* Line 1267 of yacc.c.  */
#line 12650 "frame/parser.C"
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


#line 3378 "frame/parser.Y"


static void setProps(unsigned short* props, unsigned short prop, int value)
{
  if (value)
    *props |= prop;
  else
    *props &= ~prop;
}

