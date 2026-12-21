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
#define YYLAST   6060

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  405
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  251
/* YYNRULES -- Number of rules.  */
#define YYNRULES  1516
/* YYNRULES -- Number of states.  */
#define YYNSTATES  3302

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
    1666,  1670,  1672,  1675,  1679,  1682,  1683,  1685,  1687,  1692,
    1695,  1696,  1698,  1702,  1707,  1712,  1713,  1715,  1717,  1719,
    1721,  1724,  1727,  1730,  1733,  1735,  1737,  1739,  1741,  1743,
    1745,  1747,  1750,  1753,  1756,  1759,  1764,  1765,  1767,  1769,
    1771,  1773,  1775,  1777,  1779,  1781,  1783,  1785,  1787,  1789,
    1791,  1793,  1796,  1798,  1801,  1803,  1806,  1809,  1812,  1815,
    1817,  1819,  1822,  1824,  1825,  1827,  1829,  1832,  1833,  1835,
    1836,  1838,  1839,  1841,  1842,  1844,  1845,  1847,  1848,  1851,
    1853,  1856,  1857,  1859,  1862,  1864,  1871,  1877,  1879,  1881,
    1883,  1886,  1889,  1892,  1894,  1896,  1898,  1900,  1903,  1905,
    1907,  1909,  1912,  1914,  1916,  1918,  1921,  1924,  1927,  1928,
    1930,  1931,  1933,  1935,  1937,  1939,  1941,  1943,  1945,  1947,
    1950,  1953,  1956,  1958,  1960,  1963,  1967,  1969,  1972,  1975,
    1980,  1986,  1988,  1999,  2001,  2004,  2008,  2012,  2015,  2018,
    2021,  2024,  2027,  2030,  2033,  2036,  2039,  2043,  2046,  2049,
    2054,  2059,  2064,  2068,  2072,  2078,  2083,  2088,  2093,  2097,
    2101,  2105,  2109,  2113,  2117,  2120,  2123,  2128,  2132,  2136,
    2140,  2144,  2149,  2154,  2159,  2164,  2170,  2175,  2182,  2190,
    2195,  2200,  2206,  2209,  2213,  2217,  2221,  2225,  2229,  2233,
    2237,  2240,  2244,  2248,  2252,  2256,  2261,  2265,  2271,  2278,
    2282,  2286,  2291,  2295,  2299,  2303,  2307,  2311,  2317,  2321,
    2325,  2330,  2334,  2337,  2340,  2342,  2346,  2351,  2356,  2361,
    2366,  2371,  2378,  2383,  2388,  2394,  2399,  2404,  2409,  2414,
    2420,  2425,  2432,  2440,  2445,  2450,  2456,  2462,  2468,  2474,
    2480,  2486,  2494,  2500,  2506,  2513,  2518,  2523,  2528,  2533,
    2538,  2545,  2550,  2555,  2561,  2567,  2573,  2579,  2585,  2592,
    2598,  2606,  2615,  2621,  2627,  2634,  2638,  2642,  2646,  2650,
    2655,  2659,  2665,  2672,  2676,  2680,  2685,  2689,  2693,  2697,
    2701,  2705,  2711,  2715,  2719,  2724,  2729,  2734,  2738,  2744,
    2749,  2754,  2759,  2766,  2771,  2778,  2781,  2785,  2790,  2793,
    2798,  2804,  2811,  2818,  2825,  2827,  2829,  2831,  2834,  2837,
    2840,  2844,  2848,  2851,  2864,  2867,  2870,  2872,  2876,  2881,
    2884,  2885,  2889,  2891,  2894,  2897,  2900,  2903,  2906,  2911,
    2916,  2921,  2926,  2930,  2934,  2939,  2945,  2954,  2961,  2971,
    2978,  2986,  2997,  3009,  3022,  3032,  3038,  3045,  3049,  3055,
    3061,  3067,  3074,  3080,  3085,  3090,  3095,  3105,  3116,  3128,
    3138,  3145,  3152,  3159,  3166,  3173,  3180,  3187,  3194,  3201,
    3209,  3217,  3220,  3225,  3230,  3235,  3240,  3246,  3251,  3256,
    3262,  3268,  3272,  3277,  3282,  3287,  3295,  3305,  3312,  3323,
    3335,  3348,  3358,  3362,  3365,  3369,  3375,  3381,  3389,  3394,
    3398,  3402,  3409,  3417,  3426,  3434,  3442,  3447,  3452,  3457,
    3467,  3472,  3476,  3481,  3489,  3497,  3500,  3504,  3508,  3512,
    3517,  3520,  3523,  3528,  3533,  3544,  3548,  3553,  3555,  3559,
    3562,  3565,  3568,  3571,  3575,  3581,  3586,  3592,  3595,  3598,
    3601,  3604,  3608,  3611,  3614,  3617,  3621,  3624,  3628,  3633,
    3637,  3641,  3648,  3653,  3656,  3660,  3663,  3666,  3671,  3675,
    3679,  3682,  3686,  3688,  3691,  3693,  3696,  3699,  3702,  3706,
    3708,  3710,  3712,  3714,  3717,  3719,  3722,  3725,  3727,  3730,
    3733,  3735,  3738,  3740,  3742,  3744,  3746,  3748,  3750,  3752,
    3754,  3755,  3757,  3760,  3763,  3766,  3770,  3776,  3784,  3792,
    3799,  3805,  3811,  3818,  3825,  3832,  3838,  3845,  3852,  3859,
    3866,  3873,  3880,  3887,  3894,  3902,  3914,  3922,  3930,  3938,
    3948,  3958,  3969,  3982,  3995,  3999,  4002,  4003,  4005,  4009,
    4014,  4019,  4024,  4025,  4027,  4029,  4034,  4039,  4041,  4043,
    4045,  4047,  4049,  4051,  4053,  4055,  4058,  4060,  4062,  4064,
    4068,  4072,  4081,  4088,  4099,  4107,  4115,  4121,  4128,  4135,
    4139,  4142,  4145,  4149,  4154,  4160,  4166,  4172,  4176,  4181,
    4187,  4193,  4199,  4205,  4208,  4212,  4216,  4220,  4226,  4230,
    4234,  4238,  4242,  4246,  4251,  4257,  4263,  4269,  4275,  4279,
    4284,  4290,  4296,  4299,  4302,  4306,  4310,  4316,  4323,  4330,
    4334,  4338,  4342,  4349,  4356,  4362,  4368,  4371,  4375,  4379,
    4385,  4392,  4396,  4399,  4402,  4406,  4409,  4413,  4416,  4420,
    4424,  4430,  4437,  4440,  4443,  4446,  4449,  4451,  4456,  4461,
    4463,  4466,  4469,  4472,  4475,  4478,  4481,  4484,  4488,  4491,
    4495,  4498,  4502,  4504,  4506,  4508,  4510,  4512,  4514,  4515,
    4518,  4519,  4522,  4523,  4525,  4526,  4527,  4529,  4531,  4533,
    4535,  4537,  4545,  4554,  4557,  4564,  4567,  4574,  4577,  4581,
    4584,  4586,  4588,  4592,  4596,  4598,  4603,  4606,  4608,  4612,
    4616,  4621,  4625,  4629,  4633,  4635,  4637,  4639,  4641,  4643,
    4645,  4647,  4649,  4651,  4653,  4655,  4657,  4659,  4661,  4663,
    4666,  4667,  4668,  4671,  4678,  4686,  4689,  4691,  4695,  4697,
    4701,  4703,  4705,  4707,  4710,  4713,  4715,  4719,  4720,  4721,
    4724,  4727,  4729,  4733,  4739,  4740,  4742,  4744,  4747,  4750,
    4754,  4757,  4761,  4764,  4768,  4771,  4775,  4777,  4780,  4782,
    4785,  4787,  4790,  4792,  4795,  4797,  4800,  4802,  4805,  4807,
    4810,  4812,  4815,  4818,  4822,  4826,  4829,  4832,  4835,  4838,
    4842,  4846,  4851,  4856,  4860,  4863,  4866,  4869,  4871,  4873,
    4875,  4877,  4882,  4885,  4889,  4893,  4896,  4900,  4903,  4906,
    4909,  4913,  4917,  4921,  4924,  4928,  4930,  4934,  4938,  4940,
    4943,  4946,  4949,  4952,  4962,  4969,  4971,  4973,  4975,  4977,
    4980,  4983,  4987,  4991,  4993,  4996,  5000,  5004,  5006,  5009,
    5011,  5013,  5015,  5017,  5019,  5021,  5023,  5025,  5028,  5031,
    5036,  5039,  5042,  5045,  5048,  5051,  5056,  5059,  5062,  5065,
    5068,  5071,  5076,  5078,  5081,  5084,  5087,  5091,  5093,  5095,
    5097,  5100,  5103,  5106,  5109,  5112,  5115,  5118,  5121,  5124,
    5128,  5132,  5136,  5140,  5144,  5148,  5150,  5153,  5156,  5159,
    5163,  5166,  5170,  5174,  5178,  5182,  5186,  5190,  5193,  5196,
    5199,  5202,  5205,  5208,  5211,  5214,  5217,  5220,  5223,  5226,
    5229,  5232,  5236,  5240,  5244,  5247,  5250,  5253,  5257,  5261,
    5265,  5268,  5271,  5274,  5277,  5280,  5283,  5287,  5291,  5295,
    5298,  5301,  5304,  5307,  5310,  5313,  5317,  5321,  5325,  5328,
    5331,  5334,  5337,  5340,  5343,  5346,  5349,  5352,  5356,  5360,
    5364,  5369,  5376,  5379,  5381,  5383,  5385,  5387,  5389,  5390,
    5396,  5398,  5405,  5409,  5412,  5417,  5419,  5422,  5425,  5428,
    5432,  5436,  5439,  5442,  5445,  5448,  5451,  5454,  5458,  5461,
    5464,  5468,  5470,  5474,  5479,  5482,  5484,  5487,  5493,  5500,
    5507,  5510,  5512,  5515,  5518,  5524,  5531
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
       4,    -1,    -1,     4,    -1,   410,    -1,   410,   419,   407,
     407,    -1,   410,     4,    -1,    -1,     4,    -1,   147,   178,
     417,    -1,   147,   178,     4,   417,    -1,   340,   178,   407,
     417,    -1,    -1,   248,    -1,   353,    -1,    89,    -1,   190,
      -1,    72,   512,    -1,    49,   512,    -1,   338,   512,    -1,
     354,   512,    -1,    72,    -1,   209,    -1,   276,    -1,   327,
      -1,   338,    -1,    89,    -1,    49,    -1,    72,     4,    -1,
     209,     4,    -1,   276,     4,    -1,   354,     4,    -1,   133,
     226,   410,     4,    -1,    -1,     4,    -1,   268,    -1,    66,
      -1,   327,    -1,   354,    -1,   327,    -1,    66,    -1,   327,
      -1,   354,    -1,    66,    -1,   327,    -1,   354,    -1,   150,
      -1,   275,    -1,   275,   216,    -1,   308,    -1,   308,   216,
      -1,    21,    -1,   354,   525,    -1,    51,   522,    -1,    82,
     523,    -1,   168,   524,    -1,   214,    -1,    39,    -1,   303,
     520,    -1,   293,    -1,    -1,    18,    -1,   323,    -1,   234,
     521,    -1,    -1,   323,    -1,    -1,    72,    -1,    -1,    72,
      -1,    -1,    72,    -1,    -1,   261,    -1,    -1,    15,   527,
      -1,   220,    -1,   226,   418,    -1,    -1,   262,    -1,    91,
     529,    -1,   108,    -1,   417,   424,   425,   530,     5,     5,
      -1,   417,   424,   425,   530,     5,    -1,    20,    -1,   271,
      -1,    19,    -1,    44,    72,    -1,    47,   532,    -1,    85,
     533,    -1,    92,    -1,   103,    -1,   104,    -1,   110,    -1,
     139,   534,    -1,   159,    -1,   177,    -1,   184,    -1,   210,
     535,    -1,   257,    -1,   178,    -1,   313,    -1,   327,   417,
      -1,   360,   536,    -1,    80,     5,    -1,    -1,    33,    -1,
      -1,    47,    -1,    95,    -1,   220,    -1,   168,    -1,   299,
      -1,   254,    -1,   345,    -1,   417,    -1,    63,   417,    -1,
     126,   417,    -1,   198,   417,    -1,    17,    -1,   220,    -1,
     334,   417,    -1,   230,     4,     4,    -1,   127,    -1,   213,
       5,    -1,    96,   539,    -1,   300,   133,   226,   538,    -1,
     300,     4,     4,     4,     4,    -1,   349,    -1,   360,   407,
     407,   407,   407,   407,   407,   407,   407,     4,    -1,     5,
      -1,     5,     4,    -1,     4,     4,    61,    -1,     4,     4,
     417,    -1,   221,   409,    -1,    26,   541,    -1,    29,   556,
      -1,   123,   543,    -1,   139,   544,    -1,   180,   560,    -1,
     238,   555,    -1,   256,   558,    -1,     5,     5,    -1,     5,
       5,     4,    -1,   333,   559,    -1,   391,   557,    -1,     5,
      13,     5,   429,    -1,     5,    14,     5,   429,    -1,     5,
      66,     5,   429,    -1,     5,   218,   429,    -1,     5,   219,
     429,    -1,     5,   304,   427,     4,   429,    -1,     5,   315,
       4,   429,    -1,     5,   316,     4,   429,    -1,     5,   353,
       5,   429,    -1,   284,    95,   542,    -1,   174,    95,   542,
      -1,   173,    95,   542,    -1,     5,    13,     5,    -1,     5,
      14,     5,    -1,     5,    66,     5,    -1,     5,   218,    -1,
       5,   219,    -1,     5,   304,   427,     4,    -1,     5,   315,
       4,    -1,     5,   316,     4,    -1,     5,   353,     5,    -1,
       5,     5,   312,    -1,     5,    13,     5,   429,    -1,     5,
      14,     5,   429,    -1,     5,    66,     5,   429,    -1,     5,
     218,   428,   429,    -1,     5,     5,   312,   428,   429,    -1,
       5,   219,   428,   429,    -1,     5,   304,   427,     4,   428,
     429,    -1,     5,   320,   427,     4,     4,   428,   429,    -1,
       5,   315,     4,   429,    -1,     5,   316,     4,   429,    -1,
       5,   353,     5,   428,   429,    -1,   311,   545,    -1,   129,
      95,   546,    -1,   284,   178,   554,    -1,   284,    95,   553,
      -1,   174,   178,   554,    -1,   174,    95,   553,    -1,   173,
     178,   554,    -1,   173,    95,   553,    -1,   220,   547,    -1,
       5,    13,     5,    -1,     5,    14,     5,    -1,     5,    66,
       5,    -1,     5,   218,   428,    -1,     5,     5,   312,   428,
      -1,     5,   219,   428,    -1,     5,   304,   427,     4,   428,
      -1,     5,   320,   427,     4,     4,   428,    -1,     5,   315,
       4,    -1,     5,   316,     4,    -1,     5,   353,     5,   428,
      -1,     5,    13,     5,    -1,     5,    14,     5,    -1,     5,
      66,     5,    -1,     5,   218,   428,    -1,     5,   219,   428,
      -1,     5,   304,   427,     4,   428,    -1,     5,   315,     4,
      -1,     5,   316,     4,    -1,     5,   353,     5,   428,    -1,
     178,   183,   548,    -1,   183,   549,    -1,   178,   550,    -1,
     552,    -1,   178,   388,   551,    -1,     5,    13,     5,   429,
      -1,     5,    14,     5,   429,    -1,     5,    66,     5,   429,
      -1,     5,   218,   428,   429,    -1,     5,   219,   428,   429,
      -1,     5,   304,   427,     4,   428,   429,    -1,     5,   315,
       4,   429,    -1,     5,   316,     4,   429,    -1,     5,   353,
       5,   428,   429,    -1,     5,    13,     5,   429,    -1,     5,
      14,     5,   429,    -1,     5,    66,     5,   429,    -1,     5,
     218,   428,   429,    -1,     5,     5,   312,   428,   429,    -1,
       5,   219,   428,   429,    -1,     5,   304,   427,     4,   428,
     429,    -1,     5,   320,   427,     4,     4,   428,   429,    -1,
       5,   315,     4,   429,    -1,     5,   316,     4,   429,    -1,
       5,   353,     5,   428,   429,    -1,   418,     5,    13,     5,
     429,    -1,   418,     5,    14,     5,   429,    -1,   418,     5,
      66,     5,   429,    -1,   418,     5,   218,   428,   429,    -1,
     418,     5,   219,   428,   429,    -1,   418,     5,   304,   427,
       4,   428,   429,    -1,   418,     5,   315,     4,   429,    -1,
     418,     5,   316,     4,   429,    -1,   418,     5,   353,     5,
     428,   429,    -1,     5,    13,     5,   429,    -1,     5,    14,
       5,   429,    -1,     5,    66,     5,   429,    -1,     5,   218,
     428,   429,    -1,     5,   219,   428,   429,    -1,     5,   304,
     427,     4,   428,   429,    -1,     5,   315,     4,   429,    -1,
       5,   316,     4,   429,    -1,     5,   353,     5,   428,   429,
      -1,   418,     5,    13,     5,   429,    -1,   418,     5,    14,
       5,   429,    -1,   418,     5,    66,     5,   429,    -1,   418,
       5,   218,   428,   429,    -1,   418,     5,     5,   312,   428,
     429,    -1,   418,     5,   219,   428,   429,    -1,   418,     5,
     304,   427,     4,   428,   429,    -1,   418,     5,   320,   427,
       4,     4,   428,   429,    -1,   418,     5,   315,     4,   429,
      -1,   418,     5,   316,     4,   429,    -1,   418,     5,   353,
       5,   428,   429,    -1,     5,    13,     5,    -1,     5,    14,
       5,    -1,     5,    66,     5,    -1,     5,   218,   428,    -1,
       5,     5,   312,   428,    -1,     5,   219,   428,    -1,     5,
     304,   427,     4,   428,    -1,     5,   320,   427,     4,     4,
     428,    -1,     5,   315,     4,    -1,     5,   316,     4,    -1,
       5,   353,     5,   428,    -1,     5,    13,     5,    -1,     5,
      14,     5,    -1,     5,    66,     5,    -1,     5,   218,   428,
      -1,     5,   219,   428,    -1,     5,   304,   427,     4,   428,
      -1,     5,   315,     4,    -1,     5,   316,     4,    -1,     5,
     353,     5,   428,    -1,     5,    13,     5,   429,    -1,     5,
      66,     5,   429,    -1,     5,   218,   429,    -1,     5,   304,
     427,     4,   429,    -1,     5,   315,     4,   429,    -1,     5,
     353,     5,   429,    -1,     5,     5,     5,   429,    -1,   220,
     418,     5,     5,     5,   429,    -1,     5,     5,     5,   429,
      -1,   220,   418,     5,     5,     5,   429,    -1,     5,     5,
      -1,   311,     5,     5,    -1,   220,   418,     5,     5,    -1,
       5,   429,    -1,     5,    13,     5,   429,    -1,   311,     5,
      13,     5,   429,    -1,   220,   418,     5,    13,     5,   429,
      -1,   102,     4,     4,     4,     4,     4,    -1,   215,     4,
       4,     4,     4,     4,    -1,   122,    -1,   267,    -1,   409,
      -1,   157,   409,    -1,    96,   409,    -1,    72,     5,    -1,
       5,     4,     4,    -1,   349,   407,   407,    -1,   399,   407,
      -1,     5,     5,   418,   424,     5,     5,   418,   424,   407,
     418,   426,     5,    -1,    65,   567,    -1,    72,     5,    -1,
      88,    -1,    81,   573,     5,    -1,    81,   573,   353,     5,
      -1,    83,   108,    -1,    -1,    91,   565,   568,    -1,    97,
      -1,   108,   571,    -1,   116,   572,    -1,   125,     4,    -1,
     144,     5,    -1,   168,    16,    -1,   168,   243,   407,   407,
      -1,   168,   341,   407,   407,    -1,     4,    20,   433,   409,
      -1,    20,   321,    60,     5,    -1,    20,   321,    60,    -1,
       4,    21,   412,    -1,     4,    21,   412,   419,    -1,     4,
      21,   412,   417,   424,    -1,     4,    22,   275,   407,   407,
       4,   417,   426,    -1,     4,    22,   275,     5,   417,   426,
      -1,     4,    54,   275,   407,   407,   407,     4,   417,   426,
      -1,     4,    54,   275,     5,   417,   426,    -1,     4,    53,
     275,   407,   407,   417,   426,    -1,     4,    57,   116,   412,
     412,     4,   407,   407,   407,     4,    -1,     4,    57,   116,
     412,   412,     4,   407,   407,   407,     4,   419,    -1,     4,
      57,   116,   412,   412,     4,   407,   407,   407,     4,   417,
     424,    -1,     4,    57,   116,     5,     5,   417,   424,   417,
     426,    -1,     4,    60,   566,     5,     5,    -1,     4,    68,
     275,   407,   417,   426,    -1,     4,    72,     5,    -1,     4,
      82,    27,   409,   409,    -1,     4,    82,   122,   430,   430,
      -1,     4,    82,   188,     5,     5,    -1,     4,    82,   275,
     407,   417,   426,    -1,     4,    82,   327,   417,   424,    -1,
       4,    83,   155,   409,    -1,     4,    83,    28,   409,    -1,
       4,    83,   344,     5,    -1,     4,    90,   116,   412,   412,
       4,   407,   407,     4,    -1,     4,    90,   116,   412,   412,
       4,   407,   407,     4,   419,    -1,     4,    90,   116,   412,
     412,     4,   407,   407,     4,   417,   424,    -1,     4,    90,
     116,     5,     5,   417,   424,   417,   426,    -1,     4,    91,
      22,   275,   407,   407,    -1,     4,    91,    54,   275,   407,
     407,    -1,     4,    91,    57,    21,   407,   407,    -1,     4,
      91,    57,   275,   407,   407,    -1,     4,    91,   121,   275,
     407,   407,    -1,     4,    91,   124,    21,   407,   407,    -1,
       4,    91,   124,   275,   407,   407,    -1,     4,    91,    90,
      21,   407,   407,    -1,     4,    91,    90,   275,   407,   407,
      -1,     4,    91,   263,   357,     4,   407,   407,    -1,     4,
      91,   298,   357,     4,   407,   407,    -1,     4,   108,    -1,
       4,   108,    22,     4,    -1,     4,   108,    54,     4,    -1,
       4,   108,    57,     4,    -1,     4,   108,   121,     4,    -1,
       4,   108,    60,   566,     5,    -1,     4,   108,   124,     4,
      -1,     4,   108,    90,     4,    -1,     4,   108,   263,   357,
       4,    -1,     4,   108,   298,   357,     4,    -1,     4,   108,
     329,    -1,     4,   108,   329,     5,    -1,     4,   108,   329,
       4,    -1,     4,   116,    43,     4,    -1,     4,   120,   275,
     407,   407,   417,   426,    -1,     4,   121,   275,   407,   407,
     407,     4,   417,   426,    -1,     4,   121,   275,     5,   417,
     426,    -1,     4,   124,   116,   412,   412,     4,   407,   407,
     407,     4,    -1,     4,   124,   116,   412,   412,     4,   407,
     407,   407,     4,   419,    -1,     4,   124,   116,   412,   412,
       4,   407,   407,   407,     4,   417,   424,    -1,     4,   124,
     116,     5,     5,   417,   424,   417,   426,    -1,     4,   144,
       5,    -1,     4,   168,    -1,     4,   168,   243,    -1,     4,
     197,    27,   409,   409,    -1,     4,   197,   122,   430,   430,
      -1,     4,   197,   261,   417,   424,   416,   416,    -1,     4,
     225,   407,   407,    -1,     4,   225,   148,    -1,     4,   225,
      38,    -1,     4,   225,   340,   417,   424,   416,    -1,     4,
     263,   261,   417,   424,   425,     5,    -1,     4,   263,   261,
     417,   424,   425,   353,     5,    -1,     4,   263,   281,   407,
     407,   417,   426,    -1,     4,   298,   281,   407,   407,   417,
     426,    -1,     4,   261,   302,   431,    -1,     4,   261,   310,
       4,    -1,     4,   261,   156,     5,    -1,     4,   269,   417,
     424,   416,   416,   407,   417,   426,    -1,     4,   270,   586,
     409,    -1,     4,   286,    43,    -1,     4,   287,   145,     5,
      -1,     4,   287,   261,   417,   424,   416,   416,    -1,     4,
     287,   327,   417,   424,   417,   426,    -1,     4,   299,    -1,
       4,   299,   243,    -1,     4,   329,     5,    -1,     4,   331,
       5,    -1,     4,   331,   286,   409,    -1,     4,   346,    -1,
       4,   348,    -1,     4,   355,    27,   409,    -1,     4,   355,
     122,   430,    -1,     4,   355,   261,   417,   424,   416,   417,
     426,   407,   412,    -1,     4,   389,     4,    -1,     4,   101,
       4,     4,    -1,   186,    -1,   186,   407,   407,    -1,   199,
     581,    -1,   200,   582,    -1,   225,   583,    -1,   268,   409,
      -1,   270,   586,   409,    -1,   270,   586,   409,   407,   407,
      -1,   286,    43,   407,   407,    -1,   286,   222,   407,   407,
       4,    -1,   286,   122,    -1,   291,   590,    -1,   299,   591,
      -1,   307,   592,    -1,     5,    72,     5,    -1,     5,    88,
      -1,     5,   108,    -1,     5,    97,    -1,     5,   144,     5,
      -1,     5,   168,    -1,     5,   168,   243,    -1,     5,   225,
     407,   407,    -1,     5,   225,   148,    -1,     5,   225,    38,
      -1,     5,   225,   340,   417,   424,   416,    -1,     5,   270,
     586,   409,    -1,     5,   299,    -1,     5,   299,   243,    -1,
       5,   346,    -1,     5,   348,    -1,   329,   116,     5,     5,
      -1,   329,   108,     5,    -1,   329,   108,    16,    -1,   329,
       5,    -1,   329,   349,     5,    -1,   254,    -1,   254,   417,
      -1,   345,    -1,   346,    16,    -1,   348,    16,    -1,   389,
       4,    -1,   101,     4,     4,    -1,   299,    -1,   348,    -1,
     168,    -1,   346,    -1,    43,   225,    -1,   225,    -1,   122,
     225,    -1,    43,   116,    -1,   116,    -1,   122,   116,    -1,
      43,   286,    -1,   286,    -1,   122,   286,    -1,   108,    -1,
     331,    -1,    72,    -1,   389,    -1,   270,    -1,   144,    -1,
     186,    -1,   349,    -1,    -1,     4,    -1,    32,   409,    -1,
     275,   407,    -1,   182,     4,    -1,   248,     4,   407,    -1,
      68,   407,   407,   407,   587,    -1,   120,   407,   407,   407,
     407,   411,   587,    -1,    53,   407,   407,   407,   407,   411,
     587,    -1,   263,   407,   407,   407,   407,   587,    -1,   263,
      61,   353,     5,   587,    -1,   298,    61,   353,     5,   587,
      -1,   298,   407,   407,   407,   407,   587,    -1,   197,   407,
     407,   407,   407,   587,    -1,   355,   407,   407,   407,   407,
     587,    -1,   331,   407,   407,   411,   587,    -1,    68,   261,
     407,   407,   432,   587,    -1,    53,   261,   407,   407,   432,
     587,    -1,   111,   261,   407,   407,   432,   587,    -1,    93,
     261,   407,   407,   432,   587,    -1,   403,   261,   407,   407,
     432,   587,    -1,    27,   261,   407,   407,   432,   587,    -1,
      56,   261,   407,   407,   432,   587,    -1,   156,   261,   407,
     407,     5,   587,    -1,   156,   261,   407,   407,     4,     5,
     587,    -1,   287,   407,   407,   407,   407,   417,   424,   417,
     426,     5,   587,    -1,    82,   407,   407,   407,   417,   424,
     587,    -1,   269,   407,   407,   407,   407,   407,   587,    -1,
      22,   407,   407,   407,   407,     4,   587,    -1,   121,   407,
     407,   407,   407,   407,     4,   411,   587,    -1,    54,   407,
     407,   407,   407,   407,     4,   411,   587,    -1,    90,   407,
     407,   412,   412,     4,   407,   407,     4,   587,    -1,   124,
     407,   407,   412,   412,     4,   407,   407,   407,     4,   411,
     587,    -1,    57,   407,   407,   412,   412,     4,   407,   407,
     407,     4,   411,   587,    -1,    83,   569,   587,    -1,   330,
     570,    -1,    -1,     4,    -1,     5,   407,   407,    -1,   353,
       5,   407,   407,    -1,   407,   407,   353,     5,    -1,     5,
     417,   424,   416,    -1,    -1,   299,    -1,    16,    -1,    43,
     407,   407,     4,    -1,   222,   407,   407,     4,    -1,   122,
      -1,   115,    -1,   392,    -1,    69,    -1,   290,    -1,   289,
      -1,   272,    -1,   393,    -1,    65,   575,    -1,    72,    -1,
     144,    -1,   125,    -1,   161,   407,   407,    -1,   176,   407,
     407,    -1,     4,    20,    90,     5,     5,     5,   417,     4,
      -1,     4,    20,   170,     5,     5,     4,    -1,     4,    20,
     259,     5,     5,     5,     5,   417,   424,   434,    -1,     4,
      20,   260,     5,     5,   417,   434,    -1,     4,    20,   274,
       5,     5,     5,   417,    -1,     4,    20,   321,   417,   424,
      -1,     4,    20,   321,   102,   417,   424,    -1,    20,   321,
      16,   102,   417,   424,    -1,    20,   321,   400,    -1,   176,
      16,    -1,     4,    21,    -1,     4,    21,   419,    -1,     4,
      21,   417,   424,    -1,     4,    22,   275,   417,   426,    -1,
       4,    54,   275,   417,   426,    -1,     4,    53,   275,   417,
     426,    -1,     4,    57,    21,    -1,     4,    57,    21,   419,
      -1,     4,    57,    21,   417,   424,    -1,     4,    57,   275,
     417,   426,    -1,     4,    64,   417,   424,   425,    -1,     4,
      68,   275,   417,   426,    -1,     4,    72,    -1,     4,    82,
      27,    -1,     4,    82,   122,    -1,     4,    82,   188,    -1,
       4,    82,   275,   417,   426,    -1,     4,    82,   327,    -1,
       4,    83,   155,    -1,     4,    83,    28,    -1,     4,    83,
     344,    -1,     4,    90,    21,    -1,     4,    90,    21,   419,
      -1,     4,    90,    21,   417,   424,    -1,     4,    90,   275,
     417,   426,    -1,     4,   120,   275,   417,   426,    -1,     4,
     121,   275,   417,   426,    -1,     4,   124,    21,    -1,     4,
     124,    21,   419,    -1,     4,   124,    21,   417,   424,    -1,
       4,   124,   275,   417,   426,    -1,     4,   144,    -1,     4,
     168,    -1,     4,   197,    27,    -1,     4,   197,   122,    -1,
       4,   197,   192,   417,   426,    -1,     4,   197,   261,   417,
     424,   425,    -1,     4,   208,   192,   407,   417,   426,    -1,
       4,   261,   302,    -1,     4,   261,   310,    -1,     4,   261,
     156,    -1,     4,   263,   261,   417,   424,   425,    -1,     4,
     269,   261,   417,   424,   425,    -1,     4,   269,   192,   417,
     426,    -1,     4,   269,   336,   417,   426,    -1,     4,   270,
      -1,     4,   270,   586,    -1,     4,   287,   145,    -1,     4,
     287,   192,   417,   426,    -1,     4,   287,   261,   417,   424,
     425,    -1,     4,   287,   327,    -1,     4,   299,    -1,     4,
     329,    -1,     4,   329,     4,    -1,     4,   331,    -1,     4,
     331,   286,    -1,     4,   344,    -1,     4,   355,    27,    -1,
       4,   355,   122,    -1,     4,   355,   192,   417,   426,    -1,
       4,   355,   261,   417,   424,   425,    -1,     4,   389,    -1,
       4,   101,    -1,   168,   576,    -1,   168,   239,    -1,   239,
      -1,   263,   298,   407,   407,    -1,   298,   298,   407,   407,
      -1,   268,    -1,   270,   586,    -1,   299,   577,    -1,   299,
     239,    -1,   307,   578,    -1,     5,    72,    -1,     5,   144,
      -1,     5,   176,    -1,     5,   270,   586,    -1,     5,   329,
      -1,     5,   329,   239,    -1,   329,    16,    -1,   329,   107,
     226,    -1,   389,    -1,   101,    -1,    32,    -1,   275,    -1,
     182,    -1,   248,    -1,    -1,   407,   407,    -1,    -1,   407,
     407,    -1,    -1,   331,    -1,    -1,    -1,   262,    -1,   277,
      -1,   351,    -1,    62,    -1,   146,    -1,   573,   417,   424,
     425,   409,   588,   595,    -1,   299,   573,   417,   424,   425,
     409,   588,   595,    -1,   573,     5,    -1,   573,     5,     4,
       5,   417,   424,    -1,   573,     4,    -1,   573,     4,     4,
       5,   417,   424,    -1,   139,     5,    -1,   139,     5,     5,
      -1,   407,   407,    -1,   148,    -1,    38,    -1,    43,   407,
     407,    -1,   222,   407,   407,    -1,   122,    -1,   340,   417,
     424,   416,    -1,   584,   585,    -1,   585,    -1,   586,   404,
     409,    -1,    72,   404,     5,    -1,   101,   404,     4,     4,
      -1,   389,   404,     4,    -1,   144,   404,     5,    -1,   331,
     404,     5,    -1,   598,    -1,   599,    -1,   233,    -1,   299,
      -1,   168,    -1,   100,    -1,   141,    -1,   116,    -1,   225,
      -1,   286,    -1,   108,    -1,   179,    -1,   317,    -1,   134,
      -1,   579,    -1,   579,   584,    -1,    -1,    -1,   589,   593,
      -1,     5,   573,   417,   424,   425,   409,    -1,   299,     5,
     573,   417,   424,   425,   409,    -1,   330,     5,    -1,    16,
      -1,   243,   407,   407,    -1,   341,    -1,   341,   407,   407,
      -1,   136,    -1,   191,    -1,   409,    -1,   331,   409,    -1,
     593,   594,    -1,   594,    -1,   586,   404,   409,    -1,    -1,
      -1,   596,   597,    -1,   597,   598,    -1,   598,    -1,   329,
     404,     5,    -1,    60,   404,   566,     5,     5,    -1,    -1,
      91,    -1,     4,    -1,   190,     4,    -1,    72,     5,    -1,
       4,    72,     5,    -1,    49,   421,    -1,     4,    49,   421,
      -1,   338,   407,    -1,     4,   338,   407,    -1,   354,   409,
      -1,     4,   354,   409,    -1,   307,    -1,     4,   307,    -1,
     167,    -1,     4,   167,    -1,   108,    -1,     4,   108,    -1,
     350,    -1,     4,   350,    -1,   114,    -1,     4,   114,    -1,
     337,    -1,     4,   337,    -1,    52,    -1,     4,    52,    -1,
      70,    -1,    72,     5,    -1,   209,   420,    -1,   209,   202,
     407,    -1,   276,   407,   407,    -1,   327,   417,    -1,   338,
     407,    -1,    49,   421,    -1,   209,     4,    -1,     4,    72,
       5,    -1,     4,   209,   420,    -1,     4,   209,   202,   407,
      -1,     4,   276,   407,   407,    -1,     4,   354,   409,    -1,
       4,   108,    -1,     4,   350,    -1,     4,   114,    -1,   403,
      -1,   401,    -1,   393,    -1,   233,    -1,   407,   407,   407,
     407,    -1,   407,   407,    -1,   419,   407,   407,    -1,   417,
     424,   416,    -1,   340,   604,    -1,    42,   407,   407,    -1,
     222,   605,    -1,   268,   409,    -1,   407,   407,    -1,   419,
     407,   407,    -1,   417,   424,   416,    -1,    43,   407,   407,
      -1,   407,   407,    -1,   122,   407,   407,    -1,   409,    -1,
     360,   418,   424,    -1,     5,     4,     4,    -1,   349,    -1,
      78,   609,    -1,   193,     4,    -1,   282,     4,    -1,   293,
     407,    -1,     4,     4,     4,     4,     4,     4,     4,     4,
       4,    -1,     4,     4,     4,     4,     4,     4,    -1,    59,
      -1,   158,    -1,   284,    -1,    98,    -1,   168,   611,    -1,
     299,   612,    -1,    43,   407,   407,    -1,   222,   407,   407,
      -1,   122,    -1,   305,   122,    -1,    43,   407,   407,    -1,
     222,   407,   407,    -1,   122,    -1,   305,   122,    -1,   217,
      -1,    12,    -1,   137,    -1,   233,    -1,    36,    -1,   118,
      -1,     4,    -1,    70,    -1,    66,     5,    -1,   327,   417,
      -1,   354,     4,     4,     4,    -1,   327,   417,    -1,    66,
       5,    -1,    66,   172,    -1,    66,   292,    -1,   327,   417,
      -1,   354,     4,     4,     4,    -1,    66,     5,    -1,    66,
     172,    -1,    66,   292,    -1,    66,   352,    -1,   327,   417,
      -1,   354,     4,     4,     4,    -1,   407,    -1,   407,   106,
      -1,   222,   621,    -1,   340,   407,    -1,   340,   407,   106,
      -1,    43,    -1,   407,    -1,   122,    -1,    26,   624,    -1,
     139,   625,    -1,   398,   623,    -1,   238,   642,    -1,   123,
     643,    -1,   256,     5,    -1,   133,     5,    -1,    66,     5,
      -1,   315,     4,    -1,   133,     5,   435,    -1,    66,     5,
     435,    -1,   315,     4,   435,    -1,   284,    95,   632,    -1,
     174,    95,   635,    -1,   173,    95,   638,    -1,   626,    -1,
     178,   626,    -1,   328,   627,    -1,   311,   628,    -1,   129,
      95,   629,    -1,   220,   630,    -1,   284,   178,   633,    -1,
     284,    95,   634,    -1,   174,   178,   636,    -1,   174,    95,
     637,    -1,   173,   178,   639,    -1,   173,    95,   640,    -1,
     279,   641,    -1,   133,     5,    -1,    66,     5,    -1,   315,
       4,    -1,   133,     5,    -1,    66,     5,    -1,   315,     4,
      -1,   133,     5,    -1,    66,     5,    -1,   315,     4,    -1,
     133,     5,    -1,    66,     5,    -1,   315,     4,    -1,   178,
     631,    -1,   133,     5,     4,    -1,    66,     5,     4,    -1,
     315,     4,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     315,     4,    -1,   133,     5,   435,    -1,    66,     5,   435,
      -1,   315,     4,   435,    -1,   133,     5,    -1,    66,     5,
      -1,   315,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     315,     4,    -1,   133,     5,   435,    -1,    66,     5,   435,
      -1,   315,     4,   435,    -1,   133,     5,    -1,    66,     5,
      -1,   315,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     315,     4,    -1,   133,     5,   435,    -1,    66,     5,   435,
      -1,   315,     4,   435,    -1,   133,     5,    -1,    66,     5,
      -1,   315,     4,    -1,   133,     5,    -1,    66,     5,    -1,
     315,     4,    -1,   133,     5,    -1,    66,     5,    -1,   315,
       4,    -1,   133,     5,   435,    -1,    66,     5,   435,    -1,
     315,     4,   435,    -1,   133,     5,     5,   435,    -1,   645,
       4,     4,   407,   407,   412,    -1,   645,     4,    -1,   108,
      -1,    55,    -1,   342,    -1,   152,    -1,   119,    -1,    -1,
       4,   407,   407,   407,   407,    -1,   237,    -1,   237,     4,
     407,   407,   407,   407,    -1,   139,   311,   647,    -1,   139,
      64,    -1,   139,    64,   407,   407,    -1,     4,    -1,     4,
       4,    -1,   407,   417,    -1,   407,   407,    -1,   340,   407,
     407,    -1,   418,   424,   425,    -1,    15,   652,    -1,   281,
       4,    -1,   278,   651,    -1,    23,   650,    -1,     4,     4,
      -1,     4,     5,    -1,   331,     4,     5,    -1,     4,     4,
      -1,     4,     5,    -1,   331,     4,     5,    -1,     4,    -1,
       4,   418,   424,    -1,   340,     4,   418,   424,    -1,   262,
      70,    -1,   267,    -1,   407,   407,    -1,   407,   407,    11,
     407,   407,    -1,   407,   407,    11,   419,   407,   407,    -1,
     407,   407,    11,   417,   424,   416,    -1,   340,   655,    -1,
     138,    -1,   138,   407,    -1,   407,   407,    -1,   407,   407,
      11,   407,   407,    -1,   407,   407,    11,   419,   407,   407,
      -1,   407,   407,    11,   417,   424,   416,    -1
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
    1396,  1399,  1400,  1401,  1402,  1405,  1406,  1409,  1411,  1414,
    1418,  1419,  1420,  1422,  1424,  1428,  1429,  1430,  1433,  1434,
    1435,  1436,  1437,  1438,  1441,  1442,  1443,  1444,  1445,  1446,
    1447,  1449,  1450,  1451,  1452,  1453,  1457,  1458,  1461,  1464,
    1465,  1466,  1469,  1472,  1473,  1474,  1477,  1478,  1479,  1482,
    1483,  1484,  1485,  1486,  1487,  1490,  1491,  1492,  1493,  1494,
    1495,  1496,  1497,  1500,  1501,  1502,  1503,  1506,  1507,  1510,
    1511,  1514,  1515,  1518,  1519,  1522,  1523,  1526,  1527,  1528,
    1529,  1532,  1533,  1536,  1537,  1540,  1543,  1551,  1552,  1555,
    1556,  1557,  1558,  1559,  1560,  1561,  1562,  1563,  1564,  1565,
    1566,  1567,  1568,  1569,  1570,  1571,  1572,  1575,  1578,  1579,
    1582,  1583,  1584,  1585,  1588,  1589,  1590,  1591,  1594,  1595,
    1596,  1597,  1598,  1599,  1600,  1603,  1604,  1605,  1606,  1607,
    1608,  1610,  1611,  1616,  1617,  1620,  1622,  1624,  1627,  1628,
    1629,  1630,  1631,  1632,  1633,  1636,  1648,  1657,  1658,  1661,
    1663,  1665,  1667,  1668,  1670,  1672,  1674,  1676,  1678,  1679,
    1680,  1683,  1684,  1685,  1686,  1687,  1688,  1690,  1691,  1692,
    1695,  1698,  1700,  1702,  1704,  1706,  1708,  1710,  1712,  1715,
    1717,  1719,  1721,  1722,  1723,  1724,  1725,  1726,  1727,  1728,
    1729,  1732,  1733,  1734,  1735,  1736,  1737,  1738,  1740,  1742,
    1743,  1744,  1747,  1748,  1749,  1750,  1751,  1752,  1754,  1755,
    1756,  1759,  1760,  1761,  1762,  1763,  1766,  1769,  1772,  1775,
    1778,  1781,  1784,  1787,  1790,  1795,  1798,  1801,  1804,  1807,
    1810,  1813,  1816,  1819,  1822,  1825,  1830,  1833,  1836,  1839,
    1842,  1845,  1848,  1851,  1854,  1859,  1861,  1863,  1865,  1867,
    1869,  1874,  1876,  1878,  1882,  1885,  1888,  1891,  1894,  1897,
    1900,  1903,  1906,  1909,  1912,  1917,  1918,  1919,  1920,  1921,
    1922,  1923,  1925,  1927,  1928,  1929,  1932,  1933,  1934,  1935,
    1936,  1937,  1939,  1940,  1941,  1944,  1946,  1948,  1949,  1951,
    1953,  1960,  1964,  1972,  1975,  1980,  1981,  1983,  1991,  1992,
    1994,  1996,  2001,  2002,  2003,  2006,  2009,  2010,  2011,  2012,
    2013,  2014,  2015,  2018,  2026,  2027,  2028,  2029,  2031,  2033,
    2034,  2034,  2035,  2036,  2037,  2038,  2039,  2041,  2042,  2044,
    2047,  2049,  2051,  2054,  2055,  2056,  2059,  2062,  2065,  2069,
    2072,  2075,  2078,  2082,  2087,  2092,  2094,  2096,  2097,  2099,
    2101,  2103,  2105,  2107,  2108,  2109,  2111,  2113,  2115,  2119,
    2124,  2126,  2128,  2130,  2132,  2134,  2136,  2138,  2140,  2142,
    2144,  2147,  2148,  2150,  2152,  2153,  2155,  2157,  2158,  2159,
    2161,  2163,  2164,  2165,  2167,  2168,  2171,  2175,  2178,  2181,
    2185,  2190,  2196,  2197,  2198,  2200,  2201,  2202,  2206,  2208,
    2209,  2210,  2213,  2216,  2219,  2222,  2225,  2227,  2228,  2230,
    2235,  2238,  2239,  2240,  2243,  2247,  2248,  2250,  2251,  2252,
    2254,  2255,  2257,  2258,  2259,  2264,  2265,  2267,  2268,  2270,
    2271,  2272,  2273,  2274,  2275,  2277,  2279,  2281,  2282,  2283,
    2285,  2287,  2288,  2289,  2290,  2291,  2292,  2293,  2294,  2295,
    2296,  2297,  2299,  2301,  2302,  2303,  2304,  2306,  2307,  2308,
    2309,  2310,  2312,  2313,  2314,  2315,  2316,  2317,  2318,  2321,
    2322,  2323,  2324,  2325,  2326,  2327,  2328,  2329,  2330,  2331,
    2332,  2333,  2334,  2335,  2336,  2337,  2338,  2339,  2340,  2341,
    2344,  2345,  2346,  2347,  2348,  2349,  2357,  2364,  2373,  2382,
    2389,  2394,  2399,  2406,  2414,  2422,  2429,  2434,  2439,  2444,
    2449,  2454,  2459,  2464,  2469,  2475,  2485,  2495,  2505,  2512,
    2522,  2532,  2541,  2553,  2566,  2572,  2575,  2576,  2585,  2587,
    2589,  2594,  2598,  2599,  2600,  2606,  2608,  2610,  2613,  2614,
    2615,  2616,  2617,  2618,  2619,  2622,  2623,  2624,  2625,  2626,
    2627,  2629,  2631,  2633,  2635,  2637,  2639,  2641,  2643,  2645,
    2648,  2649,  2650,  2651,  2653,  2656,  2658,  2660,  2661,  2662,
    2664,  2667,  2670,  2672,  2673,  2674,  2675,  2676,  2678,  2679,
    2680,  2681,  2682,  2683,  2684,  2686,  2688,  2690,  2693,  2694,
    2695,  2697,  2700,  2701,  2702,  2703,  2704,  2706,  2709,  2713,
    2714,  2715,  2716,  2719,  2722,  2725,  2727,  2728,  2729,  2730,
    2732,  2735,  2736,  2738,  2739,  2740,  2741,  2742,  2744,  2745,
    2746,  2748,  2751,  2752,  2753,  2754,  2755,  2756,  2758,  2760,
    2761,  2762,  2763,  2765,  2767,  2768,  2769,  2770,  2771,  2772,
    2774,  2775,  2777,  2778,  2781,  2782,  2783,  2784,  2787,  2788,
    2791,  2792,  2795,  2796,  2799,  2812,  2813,  2817,  2818,  2822,
    2823,  2826,  2830,  2836,  2838,  2841,  2843,  2846,  2848,  2852,
    2853,  2854,  2855,  2856,  2857,  2858,  2862,  2863,  2866,  2867,
    2868,  2869,  2870,  2871,  2872,  2873,  2876,  2877,  2878,  2879,
    2880,  2881,  2882,  2883,  2884,  2885,  2886,  2887,  2890,  2891,
    2894,  2895,  2895,  2898,  2900,  2902,  2905,  2906,  2907,  2908,
    2909,  2910,  2913,  2914,  2917,  2918,  2921,  2925,  2926,  2926,
    2929,  2930,  2933,  2936,  2940,  2941,  2942,  2943,  2944,  2945,
    2946,  2947,  2948,  2949,  2950,  2951,  2953,  2954,  2955,  2956,
    2957,  2958,  2959,  2960,  2961,  2962,  2963,  2964,  2965,  2966,
    2969,  2970,  2971,  2972,  2974,  2975,  2976,  2977,  2978,  2983,
    2984,  2985,  2987,  2988,  2989,  2990,  2991,  2994,  2995,  2996,
    2997,  3000,  3002,  3003,  3008,  3010,  3011,  3012,  3013,  3016,
    3017,  3022,  3026,  3027,  3028,  3031,  3032,  3037,  3038,  3041,
    3043,  3044,  3045,  3050,  3052,  3058,  3059,  3060,  3061,  3064,
    3065,  3068,  3070,  3072,  3073,  3076,  3078,  3079,  3080,  3083,
    3084,  3085,  3088,  3089,  3090,  3093,  3094,  3097,  3098,  3099,
    3102,  3106,  3107,  3108,  3109,  3110,  3113,  3114,  3115,  3116,
    3117,  3118,  3121,  3122,  3123,  3124,  3125,  3128,  3129,  3130,
    3133,  3134,  3135,  3136,  3137,  3138,  3141,  3142,  3143,  3146,
    3148,  3150,  3152,  3153,  3154,  3157,  3158,  3159,  3160,  3161,
    3162,  3163,  3164,  3165,  3166,  3167,  3168,  3169,  3172,  3173,
    3174,  3177,  3178,  3179,  3182,  3183,  3184,  3187,  3188,  3189,
    3192,  3193,  3194,  3195,  3198,  3199,  3200,  3203,  3205,  3207,
    3211,  3212,  3213,  3216,  3217,  3218,  3221,  3223,  3225,  3229,
    3230,  3231,  3234,  3235,  3236,  3239,  3241,  3243,  3247,  3248,
    3249,  3252,  3253,  3254,  3257,  3258,  3259,  3262,  3264,  3266,
    3270,  3274,  3276,  3281,  3284,  3285,  3286,  3287,  3290,  3291,
    3294,  3296,  3298,  3299,  3300,  3304,  3305,  3306,  3309,  3310,
    3313,  3315,  3316,  3317,  3318,  3321,  3322,  3323,  3326,  3327,
    3328,  3331,  3332,  3337,  3339,  3342,  3349,  3350,  3352,  3357,
    3359,  3362,  3363,  3364,  3365,  3367,  3372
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
     504,   505,   505,   505,   505,   506,   506,   507,   507,   507,
     508,   508,   508,   508,   508,   509,   509,   509,   510,   510,
     510,   510,   510,   510,   511,   511,   511,   511,   511,   511,
     511,   511,   511,   511,   511,   511,   512,   512,   513,   514,
     514,   514,   515,   516,   516,   516,   517,   517,   517,   518,
     518,   518,   518,   518,   518,   519,   519,   519,   519,   519,
     519,   519,   519,   520,   520,   520,   520,   521,   521,   522,
     522,   523,   523,   524,   524,   525,   525,   526,   526,   526,
     526,   527,   527,   528,   528,   529,   529,   530,   530,   531,
     531,   531,   531,   531,   531,   531,   531,   531,   531,   531,
     531,   531,   531,   531,   531,   531,   531,   532,   533,   533,
     534,   534,   534,   534,   535,   535,   535,   535,   536,   536,
     536,   536,   536,   536,   536,   537,   537,   537,   537,   537,
     537,   537,   537,   538,   538,   539,   539,   539,   540,   540,
     540,   540,   540,   540,   540,   540,   540,   540,   540,   541,
     541,   541,   541,   541,   541,   541,   541,   541,   541,   541,
     541,   542,   542,   542,   542,   542,   542,   542,   542,   542,
     543,   544,   544,   544,   544,   544,   544,   544,   544,   544,
     544,   544,   544,   544,   544,   544,   544,   544,   544,   544,
     544,   545,   545,   545,   545,   545,   545,   545,   545,   545,
     545,   545,   546,   546,   546,   546,   546,   546,   546,   546,
     546,   547,   547,   547,   547,   547,   548,   548,   548,   548,
     548,   548,   548,   548,   548,   549,   549,   549,   549,   549,
     549,   549,   549,   549,   549,   549,   550,   550,   550,   550,
     550,   550,   550,   550,   550,   551,   551,   551,   551,   551,
     551,   551,   551,   551,   552,   552,   552,   552,   552,   552,
     552,   552,   552,   552,   552,   553,   553,   553,   553,   553,
     553,   553,   553,   553,   553,   553,   554,   554,   554,   554,
     554,   554,   554,   554,   554,   555,   555,   555,   555,   555,
     555,   556,   556,   557,   557,   558,   558,   558,   559,   559,
     559,   559,   560,   560,   560,   561,   562,   562,   562,   562,
     562,   562,   562,   563,   564,   564,   564,   564,   564,   564,
     565,   564,   564,   564,   564,   564,   564,   564,   564,   564,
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
     564,   564,   564,   564,   564,   564,   564,   564,   564,   566,
     566,   566,   566,   566,   566,   566,   566,   566,   566,   566,
     566,   566,   566,   566,   566,   566,   566,   566,   566,   566,
     567,   567,   567,   567,   567,   567,   568,   568,   568,   568,
     568,   568,   568,   568,   568,   568,   568,   568,   568,   568,
     568,   568,   568,   568,   568,   568,   568,   568,   568,   568,
     568,   568,   568,   568,   568,   568,   569,   569,   570,   570,
     570,   570,   571,   571,   571,   572,   572,   572,   573,   573,
     573,   573,   573,   573,   573,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   574,   574,   574,   574,   574,   574,
     574,   574,   574,   574,   575,   575,   575,   575,   576,   576,
     577,   577,   578,   578,   579,   580,   580,   580,   580,   580,
     580,   581,   581,   582,   582,   582,   582,   582,   582,   583,
     583,   583,   583,   583,   583,   583,   584,   584,   585,   585,
     585,   585,   585,   585,   585,   585,   586,   586,   586,   586,
     586,   586,   586,   586,   586,   586,   586,   586,   587,   587,
     588,   589,   588,   590,   590,   590,   591,   591,   591,   591,
     591,   591,   592,   592,   593,   593,   594,   595,   596,   595,
     597,   597,   598,   599,   600,   600,   600,   600,   600,   600,
     600,   600,   600,   600,   600,   600,   600,   600,   600,   600,
     600,   600,   600,   600,   600,   600,   600,   600,   600,   600,
     601,   601,   601,   601,   601,   601,   601,   601,   601,   601,
     601,   601,   601,   601,   601,   601,   601,   602,   602,   602,
     602,   603,   603,   603,   603,   603,   603,   603,   603,   604,
     604,   604,   605,   605,   605,   606,   606,   606,   606,   607,
     607,   607,   607,   608,   608,   609,   609,   609,   609,   610,
     610,   611,   611,   611,   611,   612,   612,   612,   612,   613,
     613,   613,   614,   614,   614,   615,   615,   616,   616,   616,
     617,   618,   618,   618,   618,   618,   619,   619,   619,   619,
     619,   619,   620,   620,   620,   620,   620,   621,   621,   621,
     622,   622,   622,   622,   622,   622,   623,   623,   623,   624,
     624,   624,   624,   624,   624,   625,   625,   625,   625,   625,
     625,   625,   625,   625,   625,   625,   625,   625,   626,   626,
     626,   627,   627,   627,   628,   628,   628,   629,   629,   629,
     630,   630,   630,   630,   631,   631,   631,   632,   632,   632,
     633,   633,   633,   634,   634,   634,   635,   635,   635,   636,
     636,   636,   637,   637,   637,   638,   638,   638,   639,   639,
     639,   640,   640,   640,   641,   641,   641,   642,   642,   642,
     643,   644,   644,   644,   645,   645,   645,   645,   646,   646,
     646,   646,   646,   646,   646,   647,   647,   647,   648,   648,
     649,   649,   649,   649,   649,   650,   650,   650,   651,   651,
     651,   652,   652,   652,   652,   653,   654,   654,   654,   654,
     654,   655,   655,   655,   655,   655,   655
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
       3,     1,     2,     3,     2,     0,     1,     1,     4,     2,
       0,     1,     3,     4,     4,     0,     1,     1,     1,     1,
       2,     2,     2,     2,     1,     1,     1,     1,     1,     1,
       1,     2,     2,     2,     2,     4,     0,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     1,     2,     1,     2,     2,     2,     2,     1,
       1,     2,     1,     0,     1,     1,     2,     0,     1,     0,
       1,     0,     1,     0,     1,     0,     1,     0,     2,     1,
       2,     0,     1,     2,     1,     6,     5,     1,     1,     1,
       2,     2,     2,     1,     1,     1,     1,     2,     1,     1,
       1,     2,     1,     1,     1,     2,     2,     2,     0,     1,
       0,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       2,     2,     1,     1,     2,     3,     1,     2,     2,     4,
       5,     1,    10,     1,     2,     3,     3,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     3,     2,     2,     4,
       4,     4,     3,     3,     5,     4,     4,     4,     3,     3,
       3,     3,     3,     3,     2,     2,     4,     3,     3,     3,
       3,     4,     4,     4,     4,     5,     4,     6,     7,     4,
       4,     5,     2,     3,     3,     3,     3,     3,     3,     3,
       2,     3,     3,     3,     3,     4,     3,     5,     6,     3,
       3,     4,     3,     3,     3,     3,     3,     5,     3,     3,
       4,     3,     2,     2,     1,     3,     4,     4,     4,     4,
       4,     6,     4,     4,     5,     4,     4,     4,     4,     5,
       4,     6,     7,     4,     4,     5,     5,     5,     5,     5,
       5,     7,     5,     5,     6,     4,     4,     4,     4,     4,
       6,     4,     4,     5,     5,     5,     5,     5,     6,     5,
       7,     8,     5,     5,     6,     3,     3,     3,     3,     4,
       3,     5,     6,     3,     3,     4,     3,     3,     3,     3,
       3,     5,     3,     3,     4,     4,     4,     3,     5,     4,
       4,     4,     6,     4,     6,     2,     3,     4,     2,     4,
       5,     6,     6,     6,     1,     1,     1,     2,     2,     2,
       3,     3,     2,    12,     2,     2,     1,     3,     4,     2,
       0,     3,     1,     2,     2,     2,     2,     2,     4,     4,
       4,     4,     3,     3,     4,     5,     8,     6,     9,     6,
       7,    10,    11,    12,     9,     5,     6,     3,     5,     5,
       5,     6,     5,     4,     4,     4,     9,    10,    11,     9,
       6,     6,     6,     6,     6,     6,     6,     6,     6,     7,
       7,     2,     4,     4,     4,     4,     5,     4,     4,     5,
       5,     3,     4,     4,     4,     7,     9,     6,    10,    11,
      12,     9,     3,     2,     3,     5,     5,     7,     4,     3,
       3,     6,     7,     8,     7,     7,     4,     4,     4,     9,
       4,     3,     4,     7,     7,     2,     3,     3,     3,     4,
       2,     2,     4,     4,    10,     3,     4,     1,     3,     2,
       2,     2,     2,     3,     5,     4,     5,     2,     2,     2,
       2,     3,     2,     2,     2,     3,     2,     3,     4,     3,
       3,     6,     4,     2,     3,     2,     2,     4,     3,     3,
       2,     3,     1,     2,     1,     2,     2,     2,     3,     1,
       1,     1,     1,     2,     1,     2,     2,     1,     2,     2,
       1,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       0,     1,     2,     2,     2,     3,     5,     7,     7,     6,
       5,     5,     6,     6,     6,     5,     6,     6,     6,     6,
       6,     6,     6,     6,     7,    11,     7,     7,     7,     9,
       9,    10,    12,    12,     3,     2,     0,     1,     3,     4,
       4,     4,     0,     1,     1,     4,     4,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     1,     1,     1,     3,
       3,     8,     6,    10,     7,     7,     5,     6,     6,     3,
       2,     2,     3,     4,     5,     5,     5,     3,     4,     5,
       5,     5,     5,     2,     3,     3,     3,     5,     3,     3,
       3,     3,     3,     4,     5,     5,     5,     5,     3,     4,
       5,     5,     2,     2,     3,     3,     5,     6,     6,     3,
       3,     3,     6,     6,     5,     5,     2,     3,     3,     5,
       6,     3,     2,     2,     3,     2,     3,     2,     3,     3,
       5,     6,     2,     2,     2,     2,     1,     4,     4,     1,
       2,     2,     2,     2,     2,     2,     2,     3,     2,     3,
       2,     3,     1,     1,     1,     1,     1,     1,     0,     2,
       0,     2,     0,     1,     0,     0,     1,     1,     1,     1,
       1,     7,     8,     2,     6,     2,     6,     2,     3,     2,
       1,     1,     3,     3,     1,     4,     2,     1,     3,     3,
       4,     3,     3,     3,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       0,     0,     2,     6,     7,     2,     1,     3,     1,     3,
       1,     1,     1,     2,     2,     1,     3,     0,     0,     2,
       2,     1,     3,     5,     0,     1,     1,     2,     2,     3,
       2,     3,     2,     3,     2,     3,     1,     2,     1,     2,
       1,     2,     1,     2,     1,     2,     1,     2,     1,     2,
       1,     2,     2,     3,     3,     2,     2,     2,     2,     3,
       3,     4,     4,     3,     2,     2,     2,     1,     1,     1,
       1,     4,     2,     3,     3,     2,     3,     2,     2,     2,
       3,     3,     3,     2,     3,     1,     3,     3,     1,     2,
       2,     2,     2,     9,     6,     1,     1,     1,     1,     2,
       2,     3,     3,     1,     2,     3,     3,     1,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     2,     2,     4,
       2,     2,     2,     2,     2,     4,     2,     2,     2,     2,
       2,     4,     1,     2,     2,     2,     3,     1,     1,     1,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     3,
       3,     3,     3,     3,     3,     1,     2,     2,     2,     3,
       2,     3,     3,     3,     3,     3,     3,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     3,     3,     3,     2,     2,     2,     3,     3,     3,
       2,     2,     2,     2,     2,     2,     3,     3,     3,     2,
       2,     2,     2,     2,     2,     3,     3,     3,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     3,     3,     3,
       4,     6,     2,     1,     1,     1,     1,     1,     0,     5,
       1,     6,     3,     2,     4,     1,     2,     2,     2,     3,
       3,     2,     2,     2,     2,     2,     2,     3,     2,     2,
       3,     1,     3,     4,     2,     1,     2,     5,     6,     6,
       2,     1,     2,     2,     5,     6,     6
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,     0,     7,     8,     0,     0,     0,     0,
       0,   375,     0,     0,     0,     0,     0,     0,   404,     0,
       0,    23,     0,     0,     0,     0,     0,  1274,     0,     0,
       0,     0,  1205,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1205,    45,     0,     0,     0,     0,    51,     0,
       0,     0,    55,  1478,    57,     0,     0,     0,     0,     0,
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
       0,     0,     0,     0,     0,     0,   419,     0,   565,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1205,     0,
     430,     0,     0,   436,     0,     0,     0,   440,     0,   442,
       0,   444,     0,     0,   627,   448,    20,     0,   634,    21,
     639,     0,     0,   658,   643,   644,   645,   646,   660,   648,
     649,   653,   650,     0,   652,   654,     0,     0,    22,     0,
      24,     0,     0,     0,    26,     0,     0,     0,    27,     0,
     676,     0,     0,     0,   681,     0,    28,     0,  1276,   143,
    1298,     0,  1275,  1290,  1294,  1288,     0,  1286,  1296,     0,
    1292,     0,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,   855,    31,     0,     0,     0,     0,
       0,     0,   856,    32,     0,    33,  1209,  1210,  1206,  1207,
    1208,     0,     0,   143,  1300,     0,   136,     0,     0,     0,
      35,     0,    37,     0,  1320,  1319,  1318,  1317,    39,     0,
       0,     0,     0,     0,   174,     0,    40,     0,  1338,     0,
    1335,    41,     0,     0,     0,     0,    44,     0,    43,    42,
       0,  1365,  1366,    47,     0,     0,     0,    48,     0,     0,
    1382,    49,     0,     0,     0,     0,     0,     0,    50,  1474,
    1473,  1477,  1476,  1475,    52,     0,    53,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    54,     0,     0,
    1480,    56,     0,     0,    58,     0,     0,     0,     0,   174,
      59,  1505,    60,     0,     0,    61,     1,     4,     5,   269,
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
       0,   174,     0,   418,   539,     0,   537,   555,     0,     0,
       0,   543,   535,     0,   545,   560,   548,   420,   566,   567,
     421,   422,     0,     0,   596,   597,   598,   425,   593,   594,
     595,   426,     0,   530,     0,   427,    84,   527,     0,   428,
     429,   586,   586,   568,   569,   586,   586,   433,     0,   580,
     574,   579,     0,   575,   576,   577,   578,     0,   432,   592,
     434,   435,   588,   437,     0,   589,   590,   591,   439,   604,
     599,   600,   602,   441,   610,   619,   621,   623,   609,   612,
     613,   625,   443,     0,     0,   631,   629,     0,   447,   174,
     633,   640,     0,   641,   659,   642,   661,   662,   663,   647,
     664,   666,   665,   667,   651,   655,   672,     0,     0,     0,
     673,     0,   668,   656,    25,  1376,  1377,  1378,  1379,  1380,
       0,  1371,  1372,  1373,  1374,     0,     0,     0,   678,   677,
       0,     0,     0,     0,    29,   143,  1299,     0,  1291,  1295,
    1289,  1287,  1297,     0,  1293,     0,   158,   151,   150,   148,
     154,   155,   152,   156,   149,   159,   145,   147,   157,   146,
     153,   144,  1280,  1278,  1277,  1282,  1284,   695,     0,     0,
       0,     0,   688,     0,     0,   689,     0,   690,     0,     0,
       0,     0,     0,     0,     0,   691,     0,   854,     0,   692,
       0,   693,     0,     0,     0,   694,   195,     0,     0,   697,
       0,     0,   698,     0,   859,   858,   857,     0,   862,     0,
       0,     0,     0,  1040,     0,     0,     0,   866,   870,   872,
       0,  1082,     0,     0,     0,     0,   977,     0,     0,     0,
    1012,     0,     0,     0,     0,     0,     0,     0,  1014,     0,
       0,     0,    34,     0,  1314,  1316,   136,     0,  1315,     0,
    1307,  1301,  1308,   142,   139,   140,   138,   141,   137,  1302,
       0,  1305,  1306,  1370,    38,     0,     0,     0,     0,  1327,
    1328,     0,   174,     0,  1325,  1322,     0,     0,     0,   174,
    1345,  1348,  1346,  1347,  1339,  1340,  1341,  1342,     0,     0,
       0,    46,  1367,  1368,     0,  1387,  1389,  1388,  1384,  1385,
    1383,     0,     0,     0,     0,     0,     0,  1390,     0,  1394,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1391,  1405,     0,     0,     0,  1393,  1395,     0,
       0,     0,  1392,  1472,  1363,  1364,  1362,   242,     0,   253,
     238,     0,   255,   239,     0,   257,   240,  1360,  1361,  1359,
     241,   244,     0,     0,     0,   247,   243,   245,   246,     0,
       0,   237,     0,  1483,     0,     0,     0,  1488,  1501,     0,
       0,  1491,     0,     0,  1494,     0,     0,  1493,  1492,   182,
    1511,     0,  1510,  1506,   270,   266,     0,   275,     0,   272,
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
     182,   174,     0,     0,   174,   556,   538,   549,     0,   540,
      84,   551,     0,     0,   542,   544,   174,   561,     0,     0,
     547,     0,     0,   424,     0,   532,    88,    87,   526,     0,
     587,   571,   570,   572,   573,     0,     0,     0,     0,  1096,
    1193,  1098,  1097,     0,  1198,     0,  1176,     0,  1179,     0,
       0,  1200,  1202,     0,  1192,   431,   581,    84,   582,   583,
     584,     0,   601,   603,   620,   606,   622,   607,   624,   608,
     614,   617,   615,   611,   626,   605,     0,     0,   446,   632,
     628,   630,   182,   657,   669,   670,   671,   674,     0,     0,
       0,   687,   675,     0,     0,     0,  1281,  1279,  1283,  1285,
     696,     0,     0,     0,   195,   195,   189,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     192,   192,   189,     0,     0,   189,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   740,   764,     0,     0,     0,
     732,     0,     0,     0,     0,   195,   189,     0,     0,   845,
       0,     0,     0,   196,   197,   848,     0,     0,     0,     0,
     860,   861,   174,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   921,     0,     0,
       0,     0,     0,   943,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   965,     0,     0,   970,   971,     0,     0,
       0,   992,   994,   993,     0,   996,     0,     0,  1003,  1005,
    1006,     0,  1041,     0,     0,     0,     0,   864,   865,  1090,
    1088,  1093,  1092,  1091,  1089,  1094,     0,   869,     0,     0,
    1084,  1083,   873,     0,  1087,     0,   874,   875,   876,   877,
       0,     0,     0,     0,     0,   979,     0,     0,   980,  1221,
       0,  1224,  1220,     0,     0,     0,   981,  1013,   982,  1239,
    1244,  1241,  1247,  1240,  1238,  1245,  1242,  1236,  1243,  1237,
    1246,     0,     0,   987,     0,     0,     0,     0,   988,  1256,
    1260,  1261,     0,  1258,   989,     0,  1262,   990,  1010,     0,
       0,     0,  1015,  1016,  1017,  1309,   142,  1310,     0,  1313,
    1303,  1304,  1326,     0,     0,  1333,  1329,     0,     0,     0,
    1324,  1323,  1337,  1336,     0,     0,  1353,     0,     0,  1349,
       0,  1357,     0,     0,  1350,     0,  1386,   231,   231,     0,
       0,     0,   231,     0,  1419,     0,  1418,     0,     0,     0,
       0,  1406,     0,     0,     0,     0,  1410,     0,     0,     0,
    1417,     0,     0,     0,     0,     0,  1408,  1420,     0,     0,
       0,  1407,   231,   231,   231,  1397,  1396,  1398,     0,   254,
     256,   258,   248,     0,   251,   250,   249,     0,   259,     0,
       0,    63,     0,  1482,     0,  1489,   174,  1504,     0,  1495,
    1496,     0,  1498,  1499,     0,   183,   184,  1490,  1512,  1513,
       0,   262,     0,   276,     0,     0,     0,     0,   311,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   332,
     331,     0,   341,   343,     0,     0,     0,     0,     0,     0,
     368,     0,   174,     0,     0,     0,     0,     0,   174,     0,
     393,     0,   392,   463,   462,     0,     0,     0,   505,   174,
       0,   182,   516,   514,   518,   522,     0,     0,     0,   182,
       0,   557,   541,     0,   552,   554,   185,     0,     0,   423,
       0,     0,    63,     0,   531,    86,    85,     0,     0,  1111,
       0,     0,     0,     0,     0,     0,  1123,     0,     0,     0,
    1173,     0,     0,     0,  1142,  1143,     0,     0,     0,     0,
       0,  1156,     0,  1162,  1163,  1165,  1167,     0,  1172,  1184,
    1185,  1186,     0,  1188,     0,  1194,  1196,  1197,  1195,  1095,
       0,  1175,     0,  1174,  1110,     0,     0,  1180,     0,  1182,
       0,  1181,  1203,  1183,  1190,     0,     0,     0,   618,   616,
     445,     0,     0,  1381,  1375,   685,   686,     0,   683,   679,
       0,   195,   195,   195,   702,   703,   191,   190,     0,   195,
     195,   195,     0,   710,   709,   708,   195,     0,   720,   192,
     195,   195,   195,   193,   194,   195,   195,     0,   195,   195,
       0,   192,     0,   733,     0,   739,     0,   738,   737,   736,
       0,     0,     0,   763,     0,   762,     0,   735,   734,     0,
       0,     0,     0,   192,   192,   189,     0,     0,   189,     0,
       0,     0,   195,   195,   837,     0,   195,   195,     0,   846,
     195,     0,     0,   195,     0,     0,   221,   222,   223,   224,
     225,   226,     0,    92,    93,    91,   883,     0,     0,     0,
       0,     0,  1034,  1032,  1027,     0,  1037,  1021,  1038,  1024,
    1036,  1030,  1019,  1033,  1022,  1020,  1039,  1035,     0,     0,
     897,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   931,     0,
       0,     0,     0,   942,   944,     0,     0,     0,   950,   949,
       0,     0,     0,   210,     0,     0,     0,   174,     0,   961,
       0,     0,     0,     0,   966,   967,   968,     0,     0,     0,
       0,   975,   991,   995,   997,  1000,   999,     0,     0,     0,
    1004,   882,  1042,  1044,     0,  1043,   867,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1076,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   871,  1018,     0,     0,     0,     0,   978,
       0,   174,  1217,  1215,  1213,     0,     0,   174,  1219,   983,
       0,     0,     0,     0,  1255,     0,     0,  1263,  1008,  1009,
       0,  1011,  1311,  1312,  1332,  1334,  1331,  1330,  1321,     0,
       0,     0,  1354,     0,     0,  1358,  1369,   233,   234,   235,
     236,   232,  1400,  1399,     0,     0,     0,  1404,     0,     0,
       0,  1403,     0,     0,     0,  1402,  1401,   231,     0,     0,
       0,  1409,     0,     0,     0,  1416,     0,     0,     0,  1415,
       0,     0,     0,  1414,     0,     0,     0,  1413,     0,     0,
       0,     0,     0,  1430,     0,  1465,  1464,  1466,     0,     0,
       0,  1412,     0,     0,     0,  1411,  1425,  1424,  1426,  1422,
    1421,  1423,  1468,  1467,  1469,     0,   252,     0,     0,  1484,
    1486,  1487,     0,  1502,   174,  1497,  1500,     0,     0,   174,
       0,     0,     0,   273,     0,     0,     0,     0,   315,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   364,   363,     0,     0,   355,   366,   174,   369,   373,
       0,   384,   386,   385,   383,   174,   391,     0,     0,     0,
     182,   174,     0,     0,     0,     0,   536,   550,   559,     0,
     553,   187,   188,   186,   546,     0,   562,     0,     0,   529,
     534,    84,     0,     0,     0,     0,     0,     0,   174,  1112,
       0,     0,     0,  1117,     0,   174,     0,  1124,  1125,  1126,
       0,  1128,  1130,  1129,  1131,  1132,     0,     0,     0,  1138,
       0,  1144,  1145,     0,     0,     0,  1151,  1149,  1150,     0,
       0,     0,     0,  1157,  1158,     0,     0,  1161,  1164,  1166,
    1168,  1169,     0,     0,  1187,  1189,     0,  1109,  1099,  1199,
    1100,     0,     0,  1201,  1191,   585,     0,     0,   637,   638,
       0,   680,   684,     0,   699,   700,   701,   195,   705,   706,
     707,     0,     0,     0,   714,   715,   189,     0,     0,     0,
     841,     0,   195,   721,   722,   723,   724,   726,   192,   729,
     730,     0,   195,     0,     0,     0,   192,   192,   189,     0,
       0,     0,     0,     0,     0,     0,   192,   192,   189,     0,
       0,   189,     0,     0,     0,     0,   192,   192,   189,     0,
       0,     0,     0,   761,     0,   765,     0,     0,     0,     0,
       0,   192,   192,   189,     0,     0,   189,     0,     0,     0,
       0,     0,   192,   192,   189,     0,     0,   189,     0,   192,
     741,   742,   743,   744,   746,     0,   749,   750,     0,   192,
       0,     0,   835,   836,   195,   839,   840,   847,   849,     0,
     195,   843,     0,     0,   880,   174,   884,     0,     0,     0,
       0,     0,     0,     0,  1026,  1023,  1029,  1028,  1025,  1031,
       0,     0,     0,   198,   200,   209,   205,   202,   203,   199,
     201,   206,   204,   208,   207,     0,     0,     0,   174,   904,
     903,   905,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   976,   922,   923,   924,     0,
     928,   925,   927,     0,     0,   933,   932,   934,     0,     0,
       0,     0,     0,     0,     0,   174,   174,   948,   958,   216,
     212,   217,   211,   214,   213,   218,   215,   956,   957,   174,
       0,     0,   960,   962,   174,   174,     0,   969,   972,   973,
     174,   174,   998,  1002,   881,  1045,   868,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1077,  1204,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1075,     0,     0,     0,
       0,     0,   878,   879,   174,   182,  1218,     0,     0,  1222,
    1223,     0,     0,   985,     0,   174,     0,  1257,  1259,  1007,
       0,  1351,  1352,  1355,  1356,   231,   231,   231,   231,   231,
     231,   231,   231,   231,  1470,  1428,  1427,  1429,  1462,  1461,
    1463,  1459,  1458,  1460,  1453,  1452,  1454,  1450,  1449,  1451,
    1432,  1431,  1435,  1434,  1436,  1433,  1444,  1443,  1445,  1441,
    1440,  1442,     0,     0,  1479,     0,  1503,     0,   174,     0,
    1507,     0,     0,   277,     0,   274,     0,     0,     0,     0,
       0,   323,     0,     0,     0,     0,     0,     0,   330,     0,
       0,     0,   174,     0,   370,     0,     0,   376,   168,   161,
       0,   484,     0,   512,   182,   185,     0,     0,   525,     0,
     563,   564,     0,   528,     0,     0,     0,     0,     0,     0,
     174,  1113,   185,   185,   185,   174,  1118,   185,   182,   185,
     185,   174,  1133,   185,   185,   185,   174,  1139,   185,   185,
     174,     0,   174,   185,   174,   185,   185,   174,   185,   174,
       0,  1177,  1178,     0,     0,   636,     0,   704,   711,   712,
     713,     0,   717,   718,   719,   195,   725,   195,   192,   731,
     752,   753,   754,   755,   756,     0,   758,   759,   192,   192,
     815,   816,   817,   818,   820,     0,   823,   824,     0,   192,
     826,   827,   828,   829,   830,     0,   832,   833,   192,     0,
       0,     0,   192,   192,   189,     0,     0,     0,     0,     0,
       0,   192,   192,   189,     0,     0,     0,     0,     0,     0,
     192,   192,   189,     0,     0,     0,   192,   195,   195,   195,
     195,   195,     0,   195,   195,     0,   192,   192,   195,   195,
     195,   195,   195,     0,   195,   195,     0,   192,   745,   192,
       0,   751,     0,     0,   838,   195,   850,   195,     0,   885,
     185,     0,     0,   185,     0,     0,     0,   895,   185,   898,
     899,   900,   185,   902,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   926,   929,   930,
       0,   185,     0,     0,     0,   945,   946,     0,     0,   182,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1248,  1074,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   174,     0,     0,    89,     0,     0,
    1085,  1086,   182,     0,     0,     0,  1225,   984,   986,   182,
     174,  1344,  1456,  1455,  1457,  1447,  1446,  1448,  1438,  1437,
    1439,  1471,     0,  1481,  1514,     0,     0,  1509,  1508,   278,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   319,
       0,     0,     0,     0,   356,   367,   374,   185,   485,   490,
     513,   515,     0,   523,   558,   174,     0,     0,     0,     0,
       0,     0,   174,  1106,  1114,  1116,  1115,  1119,  1120,  1121,
    1122,  1127,  1134,  1135,  1136,  1137,  1140,  1141,  1146,   182,
     185,   182,  1154,   182,  1155,  1159,   182,  1170,   182,   174,
       0,   174,     0,   635,     0,   716,   842,   727,   195,   192,
     760,   819,   192,     0,   825,   192,   834,   195,   195,   195,
     195,   195,     0,   195,   195,   192,   195,   195,   195,   195,
     195,     0,   195,   195,   192,   195,   195,   195,   195,   195,
       0,   195,   195,   192,   195,   775,   776,   777,   778,   780,
     192,   783,   784,     0,   195,   195,   804,   805,   806,   807,
     809,   192,   812,   813,     0,   195,   747,   192,   852,   853,
     851,   844,   174,   887,     0,   185,   889,     0,   174,     0,
     896,   901,   174,     0,   910,   911,   912,   913,   917,   918,
     914,   915,   916,     0,     0,   185,   937,     0,   174,     0,
       0,   951,     0,   185,     0,     0,   185,   185,     0,  1001,
       0,   219,   219,     0,     0,   219,     0,   219,  1204,     0,
       0,     0,     0,     0,     0,     0,     0,  1249,  1227,     0,
    1234,  1235,     0,   219,   219,     0,     0,     0,     0,     0,
    1204,     0,     0,     0,  1204,     0,  1078,     0,     0,     0,
    1204,    90,     0,   219,     0,  1251,   174,   174,     0,   182,
       0,   260,  1516,  1515,     0,     0,   282,     0,     0,     0,
       0,     0,   327,     0,     0,     0,     0,     0,   377,   524,
       0,   396,     0,  1102,     0,   227,     0,  1107,  1147,  1148,
    1152,  1153,  1160,  1171,  1108,   438,     0,   396,     0,   728,
     757,   821,   192,   831,   766,   767,   768,   769,   770,   192,
     772,   773,   195,   795,   796,   797,   798,   799,   192,   801,
     802,   195,   786,   787,   788,   789,   790,   192,   792,   793,
     195,   779,   195,   192,   785,   808,   195,   192,   814,   748,
       0,   185,   890,     0,     0,     0,     0,     0,   919,   920,
     935,     0,     0,     0,   947,   952,     0,   954,     0,   963,
     964,   955,   185,     0,   220,  1204,  1204,    89,     0,  1204,
       0,  1204,  1046,   174,     0,     0,     0,     0,     0,     0,
       0,  1226,     0,     0,  1204,  1204,    89,     0,     0,     0,
    1204,  1204,  1050,  1204,     0,     0,  1051,  1204,  1081,  1079,
    1080,  1055,  1204,  1204,  1251,  1267,     0,  1216,  1214,  1253,
       0,     0,     0,     0,   284,   317,   318,     0,     0,     0,
     316,   344,   345,     0,   396,   397,   399,   398,   449,     0,
       0,   228,   230,   229,  1104,  1105,   396,   451,     0,   822,
     195,   774,   195,   803,   195,   794,   781,   195,   810,   195,
       0,   886,   185,   185,     0,   185,     0,   185,   185,     0,
     953,   185,     0,  1204,  1061,  1057,  1204,     0,  1062,     0,
    1056,  1204,     0,  1229,     0,  1232,  1272,  1233,  1231,  1228,
       0,  1059,  1058,  1204,     0,     0,  1204,  1063,  1053,  1049,
    1204,   174,  1052,  1054,  1060,  1267,  1211,     0,     0,  1252,
    1265,  1254,  1343,     0,     0,   325,   326,   324,   357,   360,
     358,     0,     0,   450,  1101,   174,   452,   682,   771,   800,
     791,   782,   811,   185,   888,   894,     0,   909,   906,   936,
     941,     0,   959,     0,  1068,  1048,    89,     0,  1066,     0,
    1230,     0,  1047,    89,     0,  1064,  1067,     0,  1212,  1269,
    1271,     0,  1264,     0,     0,     0,     0,     0,     0,   227,
       0,   891,   174,   907,   938,   974,  1204,     0,  1273,     0,
    1204,     0,   185,  1270,  1266,   283,     0,     0,     0,     0,
       0,  1103,   863,   174,   892,   908,   174,   939,  1070,     0,
    1204,  1069,     0,     0,   285,   349,     0,   348,     0,   893,
     940,    89,  1071,    89,  1204,   347,   346,  1204,  1204,  1065,
    1073,  1072
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    59,  1725,   184,   166,  1118,  2940,  2941,   501,   502,
     503,   504,   167,   168,   169,   859,   762,   102,   998,   524,
    1487,  2034,  1648,  1665,  1245,  2255,  2307,  3055,  1722,  3124,
    1902,   397,   956,  1465,   940,   943,   946,   961,    69,   421,
     427,   431,   434,    75,   438,    82,   454,   450,   444,   461,
      92,   471,   103,  1511,   112,   479,   482,   485,   487,   560,
    1068,  2003,   489,   492,   495,   119,   511,   170,   172,  3118,
     188,   191,   236,  1113,  1168,   548,  1056,   551,   561,  1060,
    1065,   563,   565,  1071,   569,  1073,   583,  1078,  1080,   586,
     590,   594,   596,   599,   603,   639,   635,  1564,   617,  1099,
    1104,  1096,  1552,  1110,   620,   647,   658,  1121,   663,   668,
     660,   631,   627,   673,   682,  1163,  1629,  1155,  1157,  1159,
    1165,   688,  1170,   239,   690,  2110,   258,   693,   695,   699,
     704,   713,   276,  1639,   728,   303,   772,  1653,   777,   785,
    1230,  1673,  1225,  2173,  1685,  1683,  2175,  1226,  1675,  1677,
     791,   775,   802,   795,   799,   789,   305,   313,   315,   842,
    1318,  1748,  1307,  1853,  2338,  2356,  1322,  1326,  1316,  1145,
    1609,  1613,  1621,  1623,  2677,   321,  1335,  1338,  1346,  2917,
    2918,  2919,  2678,  3095,  3096,  1368,  1374,  1377,  3189,  3190,
    3186,  3187,  3239,  2920,  2921,   292,   330,   338,   346,   874,
     869,   351,   356,   358,   884,   891,  1409,  1414,   950,   937,
     363,   367,   332,   268,   264,   371,   898,   378,   932,   907,
     922,   923,  1451,  1446,  1921,  1436,  1943,  1915,  1955,  1951,
    1911,  1937,  1933,  1907,  1929,  1925,  1440,   927,   909,   384,
     385,   401,  1473,   404,   410,   974,   977,   971,   412,   415,
     982
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -3060
static const yytype_int16 yypact[] =
{
    5437,    93,   159,    50, -3060, -3060,  1663,  -178,  1204,  1466,
    1001,   279,  3857,   169,   477,    43,   791,   512,  5661,   826,
    1603, -3060,    14,   -34,    52,  1158,   586,   873,    35,  -108,
     227,   660,   629,   741,   295,   678,  1218,  1202,    18,   -15,
     648,   671,   629, -3060,   157,   203,    65,    33, -3060,  1039,
     787,  1463, -3060,    29, -3060,    69,  1870,   557,    92,   852,
     209,  1152,   556,   855,   893,    95,   898,   153,  1200, -3060,
   -3060, -3060,   518,  1214,   699, -3060,   568,    46,   477,    22,
     122,   602, -3060,   913,   699, -3060, -3060,   699,   699,   802,
     924,   699, -3060, -3060,   699, -3060, -3060,   699, -3060, -3060,
   -3060, -3060, -3060, -3060,   -81,    87,   944,   919,   991,   997,
     158,   683, -3060,   699,  1672,   699,   699,  1431,   699, -3060,
   -3060, -3060,   764, -3060, -3060, -3060, -3060,  4775, -3060, -3060,
   -3060, -3060, -3060, -3060,   699, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060,  1754, -3060,   699,
   -3060,  1027, -3060, -3060,   477,   477,   477,   477,   477,   477,
     477,   477,   477,   477, -3060, -3060, -3060, -3060, -3060,   915,
    1043, -3060,   983,  1823,   351,    32,   737,   867,  1323,  4436,
     702,  4859,  4805,  1046,  4775,  1831, -3060,   531,  -114,  1012,
    1082,   994,   215,   269,   137,   736,  1085,   569,   629,   505,
   -3060,   800,  1065, -3060,   877,   813,   428, -3060,   464, -3060,
     522, -3060,   492,  1063,   105, -3060, -3060,  5093, -3060, -3060,
   -3060,  1078,  1092,  1129, -3060, -3060, -3060, -3060,   957, -3060,
   -3060, -3060, -3060,   701, -3060, -3060,  5093,  4724, -3060,  1174,
   -3060,    23,  5093,  1181, -3060,   191,  5093,  1184, -3060,    85,
   -3060,  1208,  1205,   132, -3060,   699, -3060,  1215,  1432,  3251,
   -3060,  1226, -3060, -3060, -3060, -3060,  1230, -3060, -3060,   699,
   -3060,   477, -3060,  1232,   538,   150,  1237,   371,  1126,  1245,
     114,   207,   546, -3060, -3060, -3060,  1255,  1264,   477,   477,
     699,   699, -3060, -3060,  1268, -3060, -3060, -3060, -3060, -3060,
   -3060,  4437,   950,  3251, -3060,  1281,    78,   699,  5093,   699,
   -3060,  5093, -3060,  1284, -3060, -3060, -3060, -3060, -3060,   699,
    1320,   477,  2166,   699,  1754,   699, -3060,  1287, -3060,  4991,
   -3060, -3060,   751,  1309,  1314,   699, -3060,  1339, -3060, -3060,
     382, -3060, -3060, -3060,  1344,  5093,  1361, -3060,  1363,   699,
    1273, -3060,   993,  1275,  1638,   124,  1392,   659, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060,  1397, -3060,   550,   245,   326,
     383,   216,   699,   206,  1406,   699,    97, -3060,   699,    44,
    1413, -3060,   699,   699, -3060,    42,    63,    83,  1419,  1754,
   -3060, -3060, -3060,  1267,   699, -3060, -3060, -3060, -3060, -3060,
     699, -3060,  1429,  1435, -3060,   699,  1587, -3060, -3060, -3060,
   -3060, -3060, -3060,   699, -3060,   477, -3060,   699, -3060, -3060,
     539,   539, -3060,  1439, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060,  1238,   699,   699,  1471,  1476,
    1482, -3060, -3060,   699,   699,   699,   699,   699,   699,  1491,
     699, -3060,  1495,   699,   699, -3060,  1502,  1505,  1507, -3060,
    1509, -3060, -3060,  1516,  1518, -3060,   939, -3060,  1524, -3060,
    5093,  1170, -3060,   171, -3060, -3060,   699, -3060, -3060, -3060,
     699,  1523,  1525,  1525,  5093,   699,   699,   699,   699,   699,
     699, -3060,   699,  4775,  1672,   699,   699, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060,  1672,   699, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060,  1534, -3060, -3060,
    1231,    10, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
    1159, -3060,   -72, -3060, -3060, -3060,  1368, -3060,   476,    96,
      96, -3060, -3060, -3060,  1588, -3060, -3060,  1601, -3060, -3060,
     240,   -59, -3060,  1403, -3060, -3060, -3060, -3060,  1421, -3060,
    1612, -3060,  1754, -3060,   699,   699, -3060,  5093,  5093,  1754,
   -3060, -3060,  1754, -3060, -3060, -3060, -3060,  1754, -3060, -3060,
    5093,  1754,   699, -3060, -3060,  5093, -3060,  1614,   112,  1420,
      11, -3060, -3060,  1422,  5093,    62, -3060, -3060, -3060, -3060,
   -3060, -3060,  1618,  1622, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060,  1625, -3060,  1423, -3060,    -9, -3060,   699, -3060,
   -3060,  1628,  1628, -3060, -3060,  1628,  1628, -3060,   612, -3060,
    1641, -3060,  1426,  1653,  1655, -3060, -3060,  1656, -3060, -3060,
   -3060, -3060, -3060, -3060,   492, -3060, -3060, -3060, -3060, -3060,
   -3060,  1447,  1454, -3060, -3060,  1593,  1600,  1606, -3060, -3060,
      24,  1412, -3060,   699,  1674,  1424, -3060,  4991, -3060,  1754,
   -3060, -3060,  1678, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060,  5093,  5093,  5093,
   -3060,  5093, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
    1680, -3060, -3060, -3060, -3060,  1685,  1705,   477, -3060, -3060,
    1706,  1708,  1492,   699, -3060,  3251, -3060,  1715, -3060, -3060,
   -3060, -3060, -3060,   699, -3060,   477, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060,  1717,   617,  1632,
    1634,  1639, -3060,  1731,  4991, -3060,  1733, -3060,   514,  1646,
      48,    58,  3258,   498,  1738, -3060,  1740, -3060,  1741, -3060,
     347, -3060,  1742,  4991,  1743, -3060,    84,  4991,  1744, -3060,
    1745,  4991, -3060,  1750, -3060, -3060, -3060,   699, -3060,  4991,
    3228,  1792,  1436,   720,  1753,   743,  1651, -3060, -3060, -3060,
    1757,   177,    66,  1759,  1763,   108,   699,   731,   832,   126,
    5093,   477,  1804,    79,   180,   543,   314,    36, -3060,  1756,
    1758,  1769, -3060,  1771, -3060, -3060,  1464,   699, -3060,   477,
   -3060, -3060, -3060,   699, -3060, -3060, -3060, -3060, -3060, -3060,
     699, -3060, -3060, -3060, -3060,   699,   699,   699,   699, -3060,
   -3060,   699,  1754,   699, -3060,   699,  1672,   699,  1775,  1754,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,  1779,   576,
     888, -3060, -3060, -3060,  1786, -3060, -3060, -3060, -3060,  1686,
   -3060,  1789,  1790,  1702,  1704,  1713,  1797, -3060,  1802, -3060,
    1805,  1714,  1809,   532,   564,   712,   571,   765,   662,   839,
    1815,   846, -3060, -3060,  1817,  1818,  1816, -3060, -3060,  1819,
    1821,  1825, -3060,  1829, -3060, -3060, -3060, -3060,  1835, -3060,
   -3060,  1844, -3060, -3060,  1846, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060,   699,   453,   699, -3060, -3060, -3060, -3060,   699,
     699, -3060,   699,   699,  1276,   699,   699, -3060,  4991,  1787,
    1852, -3060,  1292,  1857, -3060,  1326,  1865, -3060, -3060,   -49,
     699,   699, -3060,  1859, -3060, -3060,  1869,  1599,   699,  1864,
     652, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060,  1875,  1878,   699,   699,
     699,   699,   699,  1879,   699,  1881,   699,  1303,  1889,  1891,
     713,  1895, -3060, -3060,   477,  1897,  1899,  1754,  1906,  5093,
    1909, -3060, -3060, -3060, -3060, -3060, -3060,  1754, -3060, -3060,
     699,   699,   699,  5093,   699,  1672,   699, -3060,   699, -3060,
   -3060, -3060, -3060, -3060,  1910,  1913, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
     702, -3060,   699, -3060, -3060,  1917, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060,  5093,   699,  1754,  1754,   -49,   -49,
     -49,  1754,  1672,   699,  1754, -3060, -3060, -3060,   699, -3060,
      -9,  1727,  1918,  1920, -3060, -3060,  1754, -3060,  1747,  1749,
   -3060,  1924,  1928, -3060,  1930,  1343,  1894,  1896, -3060,   699,
   -3060, -3060, -3060, -3060, -3060,  3718,   981,  1619,   639, -3060,
   -3060, -3060, -3060,   699,   580,   204, -3060,  1644, -3060,  1804,
    1645,   650,  1613,   138, -3060, -3060, -3060,    -9, -3060, -3060,
   -3060,   699, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060,  1623, -3060, -3060, -3060, -3060,   699,  1942, -3060, -3060,
   -3060, -3060,   -49, -3060, -3060, -3060, -3060, -3060,  1944,  1946,
    4937, -3060, -3060,  1947,  1950,   699, -3060, -3060, -3060, -3060,
   -3060,  1952,  1956,  1962,     8,     8,  -135,  1948,  1964,  1965,
    1966,  1966,  1966,  1971,  1975,  1673,  1679,  1988,  1991,  1992,
     558,   558,  -135,  1995,  1998,  -135,  2000,  2001,  2003,  2005,
    2003,  2005,  5064,  2006,  2007, -3060, -3060,  2003,  2005,   584,
   -3060,  2009,  2012,  2013,  2014,     8,  -135,  2019,  2020, -3060,
    2023,  2025,  2026, -3060, -3060, -3060,  2028,  2011,  2029,  2040,
   -3060, -3060,  1754,  1434,  1636,  1772,  1782,  1783,  1938,  1130,
    1784,  2041,   490,     2,  1951,  1332,  2059,  1227,  2021,  1791,
    1793,  1953,  2065,  1828,   548,    41,  1034,   -17,  5093,  1804,
    2030,   692,  1794,  1833,  2069,    26, -3060, -3060,   647,  2073,
    2074, -3060, -3060, -3060,  2076,  1839,   144,  1804,  1841, -3060,
   -3060,  2018, -3060,   477,  2081,  2082,   699, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060,     9, -3060,  2822,  2085,
   -3060, -3060, -3060,   699, -3060,   699, -3060, -3060, -3060, -3060,
     699,   699,   699,   743,  5093, -3060,  2087,  1370, -3060, -3060,
     699, -3060, -3060,   699,  5093,   699, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060,   477,   699, -3060,   699,   743,  2088,  2089, -3060, -3060,
   -3060, -3060,   699,   699, -3060,   477, -3060, -3060, -3060,   656,
    2090,  2091, -3060, -3060, -3060, -3060,   699, -3060,   699, -3060,
   -3060, -3060, -3060,   699,   699, -3060, -3060,  1672,   699,   699,
   -3060, -3060, -3060, -3060,  2093,   699, -3060,   699,  1978, -3060,
     699, -3060,   699,  1979, -3060,  2098, -3060,  1062,  1062,   849,
     850,   984,  1062,  2100, -3060,  1035, -3060,  1045,  1053,  1103,
    1110, -3060,  2101,  2102,  1131,  2107, -3060,  2108,  2111,  2113,
   -3060,  1132,  1133,  2114,  2115,  2118, -3060, -3060,  2119,  2120,
    2122, -3060,  1062,  1062,  1062, -3060, -3060, -3060,   699, -3060,
   -3060, -3060, -3060,   699, -3060, -3060, -3060,   699, -3060,   699,
     699,   801,  5093, -3060,   699, -3060,  1754, -3060,  4991, -3060,
   -3060,  2123, -3060, -3060,  2124, -3060, -3060, -3060, -3060,  2112,
    2166, -3060,   699,  2121,   699,   699,   699,  1257, -3060,  2127,
     699,   699,  2130,   699,   699,  2131,   699,  2132,   699, -3060,
   -3060,  1303, -3060, -3060,  2134,  2137,     6,  2139,   477,   477,
   -3060,  5093,  1754,  2141,   699,  2142,  2145,  2146,  1754,  5093,
   -3060,   699, -3060, -3060, -3060,   699,   699,   699, -3060,  1754,
    5093,   -49, -3060, -3060, -3060, -3060,  1672,   699,  2148,   -49,
     699,   640, -3060,  2149, -3060, -3060,  1258,  3954,   699, -3060,
     699,  2151,  2135,   699, -3060, -3060, -3060,  2152,  1544,  4775,
    1837,  1843,  1883,   146,  5093,  1884, -3060,   665,    47,   197,
   -3060,  1885,  1886,   213, -3060, -3060,  1335,  1961,  1074,  1901,
     622,  1804,   961, -3060,  2159,  1882, -3060,  1401, -3060, -3060,
   -3060, -3060,  1804,  1932,     4, -3060, -3060, -3060, -3060, -3060,
     699, -3060,   699, -3060, -3060,   699,   699, -3060,   699, -3060,
     699, -3060, -3060, -3060, -3060,  1941,  2168,   699, -3060, -3060,
   -3060,   699,    40, -3060, -3060, -3060, -3060,  2169,  2170, -3060,
     699,     8,     8,     8, -3060, -3060, -3060, -3060,  2171,     8,
       8,     8,   620, -3060, -3060, -3060,     8,  2173, -3060,   558,
       8,     8,     8, -3060, -3060,     8,     8,  2172,     8,     8,
    2175,   558,   708, -3060,   880, -3060,   952, -3060, -3060, -3060,
    2176,  2177,  2178, -3060,   925, -3060,  1083, -3060, -3060,  1868,
    2179,  2181,  2182,   558,   558,  -135,  2184,  2185,  -135,  2214,
    2186,  2216,     8,     8, -3060,  2217,     8,     8,  2218, -3060,
       8,  2209,  2219,     8,  2224,  2253, -3060, -3060, -3060, -3060,
   -3060, -3060,   477, -3060, -3060, -3060,  4775,  1693,   699,  1698,
    1903,   967, -3060, -3060, -3060,   989, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,  2254,   699,
   -3060,   477,  1305,  2255,   699,  5093,   477,   477,  2265,  2035,
    1996,  1997,   214,   221,  1999,   233,  1921,  1922,  2271,  2273,
    2276,  2278,  1130,  2279,  2280,  2282,  1933,  1935,  1388,  2289,
     699,  1712,  2046, -3060, -3060,   477,  1305,  5093, -3060, -3060,
    5093,   699,  2290,    49,  2293,  5093,   699,  1754,   477, -3060,
    2294,  5093,  5093,   699, -3060, -3060, -3060,   477,   477,  1305,
    5093, -3060, -3060, -3060, -3060, -3060, -3060,  5093,   699,   477,
   -3060,  2296, -3060, -3060,   699, -3060, -3060,  2297,   699,  2033,
     299,   699,  2037,   699,   329,   699,  2300,   699,  2044,  2045,
     699,   699,   699,  2048,   699,   218,   699,   699,  1533,    21,
     699,   699,  2049, -3060, -3060,   699,   699,   699,   699, -3060,
    5093,  1754,  2306,  2310,  2311,   699,   699,  1754, -3060,   699,
     699,   699,  5093,   743, -3060,   699,   699, -3060, -3060, -3060,
    2312, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,  2314,
     699,   699, -3060,   699,   699, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060,  2315,  2316,  2318, -3060,  2329,  2330,
    2319, -3060,  2343,  2346,  2349, -3060, -3060,  1062,  2352,  2353,
    2355, -3060,  2356,  2357,  2359, -3060,  2360,  2362,  2366, -3060,
    2367,  2370,  2372, -3060,  2374,  2375,  2379, -3060,  2380,  2381,
    2384,  2385,  2387, -3060,  2390, -3060, -3060, -3060,  2391,  2392,
    2394, -3060,  2395,  2396,  2398, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060,   699, -3060,   699,   699, -3060,
   -3060, -3060,   699, -3060,  1754, -3060, -3060,  2166,   699,  1754,
     699,   699,   699, -3060,   699,   699,  2400,   699, -3060,   699,
     699,  2399,   699,   699,  2401,   699,  2402,   699,  1303,  2405,
    2406, -3060, -3060,  2407,  5093, -3060,  2408,  1754, -3060,  2410,
     699, -3060, -3060, -3060, -3060,  1754, -3060,  1487,   699,  1487,
     -49,  1754,  5093,   699,   699,  2411, -3060, -3060, -3060,   699,
   -3060, -3060, -3060, -3060, -3060,  5093, -3060,  5093,   699, -3060,
   -3060,    -9,  2412,  2414,  2416,  2420,  2422,  5019,  1754, -3060,
    5093,  5093,  5093,  4775,  5093,  1754,  5093, -3060, -3060, -3060,
    5093, -3060, -3060, -3060, -3060,  4775,  5093,  5093,  5093,  4775,
    5093, -3060, -3060,  5093,  5093,   699, -3060, -3060, -3060,  5093,
    5093,  5093,  5093, -3060, -3060,  5093,  5093, -3060, -3060, -3060,
   -3060, -3060,  5093,  5093, -3060, -3060,  2258, -3060, -3060, -3060,
   -3060,   699,   699, -3060, -3060, -3060,  2426,   699, -3060, -3060,
    2427, -3060, -3060,   699, -3060, -3060, -3060,     8, -3060, -3060,
   -3060,  2428,  2429,  2430, -3060, -3060,  -135,  2434,  2439,  2440,
   -3060,  2441,     8, -3060, -3060, -3060, -3060, -3060,   558, -3060,
   -3060,  2443,     8,  2444,  2445,  2447,   558,   558,  -135,  2449,
    2450,  2451,  2004,  2453,  2455,  2456,   558,   558,  -135,  2458,
    2460,  -135,  2462,  2463,  2464,  2465,   558,   558,  -135,  2461,
    2467,  2468,  1115, -3060,  1407, -3060,  1449,  2052,  2469,  2470,
    2471,   558,   558,  -135,  2473,  2474,  -135,  2475,  2083,  2476,
    2477,  2478,   558,   558,  -135,  2480,  2481,  -135,  2482,   558,
   -3060, -3060, -3060, -3060, -3060,  2484, -3060, -3060,  2485,   558,
    2486,  2487, -3060, -3060,     8, -3060, -3060, -3060, -3060,  2489,
       8, -3060,  2490,  2491, -3060,  1754, -3060,  5093,   699,   699,
    5093,   699,  2492,  1636, -3060, -3060, -3060, -3060, -3060, -3060,
    2493,  5093,   477, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060,  1305,  2495,  5093,  1754, -3060,
   -3060, -3060,  2496,  1636,   699,   699,   699,   699,   699,   699,
     699,   699,   699,  2488,  2498, -3060, -3060, -3060, -3060,  2499,
   -3060, -3060, -3060,  2501,  2505, -3060, -3060, -3060,   699,  5093,
     699,  2506,  1636,   477,  1305,  1754,  1754, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,  1754,
     699,  1672, -3060, -3060,  1754,  1754,   699, -3060, -3060, -3060,
    1754,  1754, -3060, -3060, -3060, -3060, -3060,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699, -3060, -3060,   699,
     699,   699,   699,   699,   699,   699,   699,  2063,   699,   699,
     699,  2095,   699,  2389,  2507,   699, -3060,   699,   699,   699,
    2510,  2511, -3060, -3060,  1754,   -49, -3060,  2512,  2513, -3060,
   -3060,  1672,   699, -3060,  2515,  1754,  5093, -3060, -3060, -3060,
    2516, -3060, -3060, -3060, -3060,  1062,  1062,  1062,  1062,  1062,
    1062,  1062,  1062,  1062, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060,  1636,   699, -3060,   699, -3060,   699,  1754,   699,
   -3060,  1672,   699, -3060,   699, -3060,  2308,  2517,  2518,   699,
     699, -3060,   699,   699,  2519,   699,  2521,   699, -3060,  2550,
    2551,  2552,  1754,  2553, -3060,  2554,  5093, -3060, -3060, -3060,
     699, -3060,   699, -3060,   -49,  1258,   699,  2555, -3060,   699,
   -3060, -3060,  4775, -3060,  2556,  2557,  2558,  2559,  2560,  5093,
    1754, -3060,  1258,  1258,  1258,  1754, -3060,  1258,   -49,  1258,
    1258,  1754, -3060,  1258,  1258,  1258,  1754, -3060,  1258,  1258,
    1754,  5093,  1754,  1258,  1754,  1258,  1258,  1754,  1258,  1754,
    5093, -3060, -3060,  2562,  4775,  2563,   699, -3060, -3060, -3060,
   -3060,  2565, -3060, -3060, -3060,     8, -3060,     8,   558, -3060,
   -3060, -3060, -3060, -3060, -3060,  2566, -3060, -3060,   558,   558,
   -3060, -3060, -3060, -3060, -3060,  2568, -3060, -3060,  2569,   558,
   -3060, -3060, -3060, -3060, -3060,  2570, -3060, -3060,   558,  2571,
    2572,  2575,   558,   558,  -135,  2578,  2579,  2580,  2581,  2582,
    2583,   558,   558,  -135,  2585,  2586,  2587,  2589,  2590,  2591,
     558,   558,  -135,  2593,  2594,  2596,   558,     8,     8,     8,
       8,     8,  2595,     8,     8,  2598,   558,   558,     8,     8,
       8,     8,     8,  2599,     8,     8,  2600,   558, -3060,   558,
    2601, -3060,  2603,  2604, -3060,     8, -3060,     8,  4991, -3060,
    1258,  2605,  5093,  1258,   699,  5093,  2606, -3060,  1258, -3060,
   -3060, -3060,  1258, -3060,  5093,  2608,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699, -3060, -3060, -3060,
    5093,  1258,   699,  5093,  2609, -3060, -3060,  1672,  1672,   -49,
    5093,  1672,  1672,  5093,  5093,  1672,  1672,   699,   699,   699,
     699,   699,   699,  1636,   699,   699,   699,  2905, -3060,  1636,
     699,   699,   699,   699,  1636,   699,   699,  2612,   699,   699,
     699,  2613,   699,   699,  1754,   699,  2126,  1636,   699,   699,
   -3060, -3060,   -49,   477,  5093,  5093, -3060, -3060, -3060,   -49,
    1754,  2610, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060,   699, -3060, -3060,  1672,   699, -3060, -3060, -3060,
    1408,  2614,  2615,  2618,  2619,   699,   699,  2620,   699, -3060,
    2621,  2622,  2623,  1487, -3060, -3060, -3060,  1258, -3060, -3060,
   -3060, -3060,  2625, -3060, -3060,  1754,  2624,  2626,  2628,  2642,
    5093,  2643,  1754, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,   -49,
    1258,   -49, -3060,   -49, -3060, -3060,   -49, -3060,   -49,  1754,
    2645,  1754,  2648, -3060,   699, -3060, -3060, -3060,     8,   558,
   -3060, -3060,   558,  2652, -3060,   558, -3060,     8,     8,     8,
       8,     8,  2653,     8,     8,   558,     8,     8,     8,     8,
       8,  2656,     8,     8,   558,     8,     8,     8,     8,     8,
    2657,     8,     8,   558,     8, -3060, -3060, -3060, -3060, -3060,
     558, -3060, -3060,  2666,     8,     8, -3060, -3060, -3060, -3060,
   -3060,   558, -3060, -3060,  2670,     8, -3060,   558, -3060, -3060,
   -3060, -3060,  1754, -3060,  5093,  1258, -3060,  2671,  1754,   699,
   -3060, -3060,  1754,   699, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060,   699,   699,  1258, -3060,  2672,  1754,   699,
    1672, -3060,    16,  1258,   699,  1672,  1258,  1258,  5093, -3060,
     699,  2677,  2677,   699,   699,  2677,  1636,  2677, -3060,  5093,
    1967,  2051,  2068,  2099,  2117,  2155,  2180,  2905, -3060,  2187,
   -3060, -3060,  1636,  2677,  2677,   699,   699,  1636,  1410,   699,
   -3060,   699,   699,   699, -3060,   699, -3060,  1672,   699,  2679,
   -3060, -3060,   699,  2677,   477,    27,  1754,  1754,   477,   -49,
    2684, -3060, -3060, -3060,  2686,   699, -3060,  2688,  2690,  2693,
    2694,  2695, -3060,  2696,  2697,  2698,  2699,   699, -3060, -3060,
    2700,   195,  5093, -3060,  2701,   311,  5093, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060,  2703,   195,   699, -3060,
   -3060, -3060,   558, -3060, -3060, -3060, -3060, -3060, -3060,   558,
   -3060, -3060,     8, -3060, -3060, -3060, -3060, -3060,   558, -3060,
   -3060,     8, -3060, -3060, -3060, -3060, -3060,   558, -3060, -3060,
       8, -3060,     8,   558, -3060, -3060,     8,   558, -3060, -3060,
     699,  1258, -3060,  5093,  5093,   699,  5093,   699, -3060, -3060,
   -3060,  5093,  5093,   699, -3060, -3060,  2704, -3060,  5093, -3060,
   -3060, -3060,  1258,  2706, -3060, -3060, -3060,  1636,   699, -3060,
    2707, -3060, -3060,  1754,  1130,  2708,  2710,  2711,  2712,  2713,
    2716, -3060,   477,  2717, -3060, -3060,  1636,   699,  2720,  2723,
   -3060, -3060, -3060, -3060,   699,  5093, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060,    27,  2157,  1804, -3060, -3060, -3060,
     477,  2721,  2724,  2725, -3060, -3060, -3060,  2727,  2730,  2733,
   -3060, -3060, -3060,   129,   195, -3060, -3060, -3060, -3060,  2734,
    5093, -3060, -3060, -3060, -3060, -3060,   195, -3060,  2735, -3060,
       8, -3060,     8, -3060,     8, -3060, -3060,     8, -3060,     8,
    4991, -3060,  1258,  1258,   699,  1258,  2736,  1258,  1258,   699,
   -3060,  1258,   699, -3060, -3060, -3060, -3060,  2737, -3060,   699,
   -3060, -3060,  2738, -3060,  2740, -3060, -3060, -3060, -3060, -3060,
     699, -3060, -3060, -3060,  2741,   699, -3060, -3060, -3060, -3060,
   -3060,  1754, -3060, -3060, -3060,  2157, -3060,  2246,  2301,  1804,
   -3060, -3060, -3060,  2742,  2743, -3060, -3060, -3060, -3060, -3060,
   -3060,   892,   892, -3060, -3060,  1754, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060,  1258, -3060, -3060,  2773, -3060,  4775, -3060,
   -3060,  2774, -3060,  1636, -3060, -3060,  1636,   699, -3060,  2775,
   -3060,   699, -3060,  1636,   699, -3060, -3060,  5093, -3060,  2246,
   -3060,   477, -3060,  2776,  2777,   699,   699,   699,   699,   311,
    2778,  4775,  1754, -3060,  4775, -3060, -3060,   699, -3060,  2780,
   -3060,   699,  1258, -3060, -3060, -3060,  2782,  2783,   699,  2784,
     699, -3060, -3060,  1754, -3060, -3060,  1754, -3060, -3060,  2788,
   -3060, -3060,  2790,  2791, -3060, -3060,  2792, -3060,  2793, -3060,
   -3060,  1636, -3060,  1636, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -3060, -3060,    -3, -3060,   358, -1099, -1781, -1235,  2015, -3060,
     980,  -284,  1799,   -39,   -21,  1862,  -311, -2012,  2274,  1699,
   -1051,   504, -1132,   922,  1766, -1780, -3060, -1269, -3060,  -537,
   -1315, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -1507, -3060, -3060, -3060, -3060, -3060,  -371,
    -557, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -2298,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060,   955, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060,   357, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -1021,  -231,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -1770, -3060, -3060, -3060, -3060, -3060, -3060,  -817, -3060,
   -3060, -3060, -3060, -3060, -3060,   489, -3060, -3060, -3060, -3060,
    -171,  -823, -1941,  -315, -3060, -3060, -3060, -3060, -3060,  -394,
    -386, -3060, -3060, -3059, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060,  1887, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060, -3060,
   -3060
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1486
static const yytype_int16 yytable[] =
{
      74,  1551,  2279,  1069,  1998,  2460,  2294,  2462,   118,  1361,
    1334,  1337,   850,   187,  1826,  1101,   345,   409,   120,  1726,
    2096,  3045,   120,   347,    70,    71,  2353, -1250,   715,  2319,
    1756,  1806,   261,   398,   343,    70,    71,  1543,  1544,  1545,
     293,  1378,  1160,   370,    70,    71,   968,   120,  1626,    70,
      71,  1646,   403,    70,    71,   414,  2001,  1485,   420,   372,
    2108,   294,   426,   352,   295,   433,  1107,   972,    70,    71,
     437,   439,    70,    71,   449,  2062,  2299,   456,   460,  1788,
    1667,   463,   852,  1670,   464,   465,   259,   975,   473,   726,
     174,   474,   480,   175,   475,    70,    71,  1242,    70,    71,
      70,    71,  2300,  1903,  1705,  2301,   515,  1916,   963,  1323,
     496,   500,   505,   506,   510,   512,  1097,  2302,   265,   792,
     685,  1632,  1362,  1054,  1329,    70,    71,   176,  3240,    70,
      71,   516,    70,    71,   618,   177,   731,  1962,  1963,  1964,
    1116,   632,  2303,  1218,  1379,   476,   125,    70,    71,  1058,
     125,    83,  1380,  1220,  1624,   773,   373,  1757,   296,   304,
    2304,   361,  1076,   490,  1339,    60,   525,  2053,   399,  1340,
      61,  1647,   374,   123,   297,   125,  1030,   452,   353,   585,
    3263,   593,  1815,   598,   602,  1365,  1243,   429,  1324,  1789,
     924,   491,   559,  1320,   638,   716,   721,   584,  1102,  1678,
     477,  1363,  2063,   178,   171,  2305,  1687,    70,    71,  1108,
     120,   683,   796,   120,   417,   298,  1059,    62,  2065,  1244,
    1614,    70,    71,   453,   952,  1055,  1219,   362,   947,  3115,
    1047,   120,   306,   633,  2069,  2266,  1221,  1077,    63,   619,
    1050,  1031,  2268,   478,  1795,  1625,   128,   552,  1341,   120,
     128,  1066,  1486,   553,  2271,   129,   130,   925,  1161,   129,
     130,   445,  1243,   179,  1796,   732,   400,   354,    64,   364,
     634,   375,   733,   299,  1342,   128,  1117,    72,   355,  2347,
     853,   624,    70,    71,   129,   130,   765,   368,  1325,   376,
      65,   300,  1816,   262,    66,  1244,   180,  1067,   181,   307,
     554,  1364,    70,    71,   969,   854,   727,   807,   808,    67,
     879,  2109,  1807,   855,   856,   717,  1617,   938,   120,  2002,
     263,   873,   113,   308,   860,   686,   862,   182,   555,  1074,
     120,   687,    70,    71,   793,   628,   865,   868,   125,   871,
     875,   125,   877,   114,  3198,  3121,  1758,  1162,  1343,   455,
     481,  1330,   887,   948,   857,   964, -1250,   133,   959,   125,
    1233,   133,  1827,   722,   131,   897,   899,   348,   301,  3046,
     774,  1103,   173,   185,  2354,   718,   778,   125,   349,   266,
     260,  1790,   970,   556,   309,  1381,   133,   120,   312,   951,
      73,  2064,   958,   960,   973,   962,   350,   446,   941,   966,
     967,   115,  1109,   183,  2097,   369,   267,  3116,   163,   402,
     981,   983,   163,  1234,   976,   164,   165,   984,   418,   164,
     165,  2054,   987,   989,  1186,   794,   302,   797,   557,   558,
     990,   377,   413,   949,   992,   425,   451,   163,   128,   926,
     953,   128,   447,   448,   164,   165,   125,   129,   130,  1331,
     129,   130,  2306,  1002,  1003,   944,  1798,   120,   125,   128,
    1007,  1008,  1009,  1010,  1011,  1012,  1344,  1014,   129,   130,
    1016,  1017,  2066,   858,  1819,  2630,  1321,   128,   430,  1366,
    3199,   120,   549,   723,  1817,   669,   129,   130,  2070,  2267,
    2022,  2448,  1046,  1032,   665,  2233,  2269,  1033,  2026,    68,
     779,   116,  1038,  1039,  1040,  1041,  1042,  1043,  2272,  1044,
    1367,   500,  1048,  1049,  2656,   125,  1860,  1751,   798,  1206,
    3117,   500,  1051,  3122,  2263,   557,  3200,  1207,  1208,   954,
     365,   360,   527,   528,   529,   530,   531,   532,   533,   534,
     535,   536,   625,   768,   780,   781,   128,  2292,  1872,   133,
     889,   800,   133,   123,   649,   129,   130,   366,   128,  1369,
    2329,   674,  1062,  2205,  1075,  1235,  2208,   129,   130,   626,
     133,   993,   440,   675,  1663,  1785,   310,   650,   550,   604,
    1209,  1084,  1085,    70,    71,   125,   934,  1098,   133,  1689,
    2334,   782,  1400,  1227,   651,   605,   629,  1690,  1691,  1093,
     163,   277,  2394,   163,   676,    70,    71,   164,   165,   125,
     164,   165,  1752,   117,   670,   128,  1125,  1126,   641,  1405,
     606,   163,   331,   630,   129,   130,   311,  1427,   164,   165,
    1191,  1192,  1127,  2121,  2122,  1119,  3123,  1432,   652,   163,
     607,   642,   994,  1151,  2028,  1375,   164,   165,  1171,   766,
    1692,  1236,   357,    70,    71,   783,  1496,   133,   643,  1429,
     608,  1878,  1237,  1497,   609,   314,   805,   806,   935,   133,
    1786,  1605,  1879,  1063,  1808,   189,  1228,  1128,  1753,  1370,
    1166,   890,   784,  1193,  1129,   128,  2123,   493,   457,  3127,
     677,   316,  2057,   190,   129,   130,   610,   611,  1406,   870,
    1238,   123,    70,    71,  1433,    70,    71,   648,   163,   128,
    1428,   769,   770,  1130,   653,   164,   165,  1514,   129,   130,
     163,  2143,  2144,   995,  1302,   929,   133,   164,   165,  1515,
    1185,  2967,  1210,  1211,  1371,  1204,   678,  1131,  1664,   671,
    1188,   636,  1430,  1224,   131,   322,   939,   942,   945,  1434,
     333,   955,  1303,   494,  1240,   666,  1132,  1441,  1246,   644,
     612,  1530,  1249,   123,  1064,  1754,   801,   359,  2083,  1809,
    1252,   613,   672,  1133,  2145,   317,  1463,   163,   910,  2094,
    1134,   654,   667,   936,   164,   165,  1372,  2058,  1135,   441,
     323,   386,   930,   991,    70,    71,   133,   123,  1407,   458,
    1309, -1485,  1693,  1694,  1251,  1970,   466,   637,  1547,  1787,
     880,   324,  1309,   325,  2080,   679,  3203,  1755,  1212,  1611,
     133,  1606,   771,  1332,   411,   680,  1345,   996,  3206,  1213,
    1214,  1437,   655,   997,  1215,  1194,  1195,  1800,  2124,  2125,
    1442,   614,   615,   656,  1388,   912,  1310,   163,   442,   881,
    1390,  1136,   416,  2059,   164,   165,   443,  1391,  1310,   657,
     423,   186,  1392,  1393,  1394,  1395,   422,  1216,  1396,   700,
    1398,   163,  1399,   500,  1401,  1137,   681,   278,   164,   165,
    1138,  1408,  1139,  2081,  1373,  2152,  1435,  1607,  1695,  1619,
     459,   318,   131,  2153,  2154,    70,    71,   424,  1438,  1696,
    1697,  1309,  1304,   428,  1698,  1443,   319,   645,  1810,   882,
    1140,  1141,  1448,   435,  1608,  1904,  1908,   237,   462,  1142,
     616,  1196,   279,   646,  2126,   280,  2146,  2147,   472,  1476,
    2177,  1410,  1197,  1198,   238,  2127,  2128,  1699,  2178,  2179,
    2060,  1143,  2473,  1024,  1025,   281,  2155,  1310,   483,  1462,
     326,  1466,   484,  1801,   131,   701,  1467,  1468,  2082,  1469,
    1470,  1472,  1474,  1475,   282,  2163,  2164,  3062,  1305,  2463,
    1199,  1336,  1444,  2129,   931,   467,   468,  1488,  1489,  1449,
     320,   283,  1905,  1909,  1493,  1494,   513,   284,   131,  3082,
    1679,  2180,  2061,  3086,  2521,  1306,   486,  1688,  2626,  3091,
     702,  1144,   488,  1311,   696,  1500,  1501,  1502,  1503,  1504,
    1411,  1506,  2148,  1508,  1510,  1311,  2535,   327,  2165,  1802,
    1312,  1313,   843,  2149,  2150,   469,  2545,   920,  2635,  2548,
    1333,   526,  1312,  1313,   104,   883,  2555,  1525,  1526,  1527,
     285,  1529,   500,  1531,   537,  1532,   703,  1066,   538,  1536,
    1912,  2592,   697,  1599,  2595,   539,  2376,  2654,   844,   901,
     564,  2151,  2603,   286,   845,  2606,   562,  1535,   328,  1537,
    2712,  2713,  2714,  2715,  2716,  2717,  2718,  2719,  2720,   329,
    1439,   595,  1540,  2234,   621,  1181,   470,   622,  2188,   500,
    1548,   623,   105,  1067,   379,  1550,  2189,  2190,  2156,  2157,
     640,  1918,   106,  1189,  1311,  2237,  2084,  1897,  1898,   107,
    1412,  1922,  1563,  1886,  3154,  3155,  1567,  1913,  3158,  1926,
    3160,  1312,  1313,  1314,  1315,  1600,   902,   659,  2559,  2560,
    1610,  1612,  1615,  3171,  3172,  1314,  1315,   661,  1620,  3177,
    3178,   664,  3179,  2181,  2182,   662,  3182,   380,  1627,  2191,
     691,  3183,  3184,  2085,  1445,    70,    71,  1601,   381,   846,
     684,  1450,   694,  1630,  1906,  1910,   903,   904,  1919,  1930,
    2166,  2167,   692,  1731,  1028,  1029,  1934,   698,  1923,   714,
     287,  2561,  1640,  1682,  2158,   720,  1927,  2721,   725,  1348,
    1792,   382,  2235,  1413,  1376,  2159,  2160,  1940,  1948,  1952,
    2161,   108,  1732,    70,    71,    70,    71,  1389,    84,   730,
     288,   289,  3224,   729,  2238,  3225,   419,    70,    71,   734,
    3228,   121,  2086,   290,  1314,  1315,   847,   291,   786,  2183,
    2076,   763,  3232,  2162,   764,  3235,  1931,   767,  1733,  3236,
    2184,  2185,   776,  1935,   339,  2186,  1734,    85,   787,  1769,
     790,  1602,  1735,  2236,   269,   109,  2168,  1899,  1900,   803,
      70,    71,  2023,   123,  1941,  1949,  1953,  2169,  2170,   804,
      70,    71,  1791,   809,  1736,  2239,  3156,   905,  2187,    70,
    1471,  1770,  2031,  2032,  1771,   270,   851,  1772,  2087,   864,
    1901,   878,   110,  1818,  3162,  3173,  1479,  1480,  1737,  1914,
     848,  2192,  2193,  1825,   849,  2171,    70,    71,   906,  2243,
    1603,  1464,   124,   885,  2703,  3278,  1738,  1773,   886,  3281,
    1855,  1986,  1856,    70,    71,   111,    86,  1857,  1858,  1859,
    1482,  1483,  2244,  2562,  2563,  1509,  1793,  1865,   432,  3292,
    1866,   788,  1868,   888,  1794,  2245,    70,  1562,  1774,   892,
    1920,  1775,   436,  3299,  1760,  1739,  3300,  3301,  2246,  1870,
    1924,  1871,  2071,   866,  2033,   894,    70,    71,  1928,  1875,
    1876,   271,  2247,  2248,  1863,  1864,  2077,    87,    88,   900,
     126,   383,  1517,  1882,  2078,  1883,  1761,  2194,   272,  1762,
    1884,  1885,  2285,  2286,   500,  1887,  1888,   928,  2195,  2196,
    1740,   933,  1890,  2197,  1891,   980,   895,  1893,   908,  1894,
     957,    70,    71,  2750,  3079,  3080,  1741,   965,  1932,  2564,
    2568,  2569,  1763,   978,   340,  1936,    89,    90,  2090,  1742,
    2565,  2566,  2812,   985,    70,    71,  2198,  2769,  2906,  1974,
     986,  2821,   867,  1000,  2922,  3256,  1942,  1950,  1954,  2927,
    2830,   334,  3260,  1764,   131,  1965,  1765,  2072,   273,   132,
    1966,  1743,  2577,  2578,  1967,  1001,  1968,  1969,  2567,  1980,
     341,  1972,  2954,  2570,   507,  1004,  1744,   566,  1745,  1746,
    1005,   735,  1035,  1036,   736,   896,  1006,  1978,    91,  1981,
    1776,  1983,  1984,  1985,  1987,  1013,    93,  1989,  1990,  1015,
    1992,  1993,   387,  1995,   737,  1997,  1018,   274,  1510,  1019,
    3297,  1020,  3298,  1021,   388,  2579,   567,    93,   275,  1747,
    1022,  2010,  1023,  2091,  1716,  1777,   568,  2073,  2016,  1026,
    2029,   497,  2017,  2018,  2019,   499,    70,    71,  2249,  1052,
     738,  1053,   342,   500,  2024,   389,   739,  2027,  2049,  2250,
    2251,  2252,  2253,   508,  1057,  2037,  1778,  2038,  1654,  1655,
    2040,  1061,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
      70,    71,  1070,  2092,  2351,  1766,  2074,  1122,   988,   740,
    1123,  1124,    70,    71,  1717,  1072,  1079,  2098,  2892,  2099,
    1492,   335,  2100,  2101,  1081,  2102,  1082,  2103,  1095,   336,
      94,   337,   240,  1111,  2106,  2571,  2572,  1112,  2107,  1114,
    1767,   390,  1120,  3056,  2042,    95,  3059,  2113,  3061,    70,
      71,  2458,  1723,  1724,  2254,  1146,  1100,   241,  1105,  1115,
     242,  2944,  1147,   509,  3074,  3075,    95,  1148,  2948,  1149,
    1150,  1822,  2093,  1152,    96,  1154,  1386,  2580,  2581,    97,
    1153,  3060,  1156,  1164,  3093,    70,    71,   391,  1158,  1167,
     497,   498,   499,  1173,  1178,    96,  1169,  3073,   243,  1179,
    2459,   854,  3078,  1718,  1719,   244,    70,    71,  2227,   855,
     856,    70,    71,  2230,   910,  2226,   245,   246,  1720,  1180,
    1182,  2573,  1183,   247,  2043,    70,    71,  2289,  1184,  1869,
    1187,  1190,  2574,  2575,  2228,  2229,  2231,  1200,  2978,  1201,
    2980,    98,  2981,  1877,  1202,  2982,  1203,  2983,  1205,   741,
     857,  1217,   248,  1229,  1231,  1232,  2241,  1239,  1241,  1247,
    1248,  2257,    98,  2582,  1250,  1721,   392,  1301,  1308,  1317,
    2576,  1319,   249,  1327,  2583,  2584,   393,   911,  1328,   742,
     743,   912,  1382,  1384,  1383,    99,  1385,  2288,  2290,  1402,
     250,   251,   744,  1404,   100,   101,   745,   252,  2297,   394,
    1415,   517,  1416,  2310,  1417,  1418,    99,  1419,   395,  1420,
    2316,  1422,  2585,  2044,  2045,   100,   101,  1423,  1421,  1425,
    1424,   913,   914,   253,  1426,  2322,   915,   396,  2046,  1447,
    1454,  2325,  1452,  1453,  1455,  2327,  1456,  2330,  2331,  1457,
    2333,  2335,  2336,  1458,  2339,   600,   344,  2342,  2343,  2344,
    1459,  2346,  2348,  2349,  2350,  2352,  2355,  2357,  2358,  1460,
     121,  1461,  2360,  2361,  2362,  2363,  1478,  1477,   916,   858,
     254,  1481,  2369,  2370,  1290,  2047,  2372,  2373,  2374,  1484,
    1490,   518,  2377,  2378,  1491,  1495,  2005,  2006,    76,  1498,
    1291,   540,  1499,  1505,    77,   405,  1507,  2381,  2382,  1292,
    2383,  2384,   123,   406,  1512,  1513,   519,   520,  3100,  1516,
    1293,  1518,   541,  1519,  1349,   521,    70,    71,  2232,  1723,
    1724,  1521,  1350,  1523,  1553,  1533,   255,   917,  1534,   542,
    1351,  1538,   918,  1554,  1555,  1557,   514,  1558,  1559,   522,
     256,    78,   543,  1560,  1561,  1565,  1294,  1566,  1352,   523,
    1604,   124,  1616,  1618,  1622,  1353,  1628,  1631,  1633,   919,
    1634,  1637,  1649,   920,   544,  1638,  2429,  1641,   545,    79,
    1295,  1642,  2422,   257,  2423,  2424,   921,  1643,  1650,  2425,
    1651,  1652,  1354,   546,  2427,  2430,  1656,  2432,  2433,  2434,
    1657,  2435,  2436,  1355,  2438,  1658,  2439,  2440,  3255,  2442,
    2443,  1659,  2445,  1660,  2447,  1510,  1661,  1662,   582,  1668,
     589,   592,  1669,   597,   601,  1671,  1672,  2456,  1674,   126,
    1676,  1684,  1686,  1700,    80,  2461,  1701,  1296,  1702,  1703,
    2466,  2467,   547,  1706,  1712,  1707,  2469,  2661,  1708,  1356,
    1709,  1710,  2486,  1711,  1713,  2472,   689,  1357,    70,    71,
    2262,  1723,  1724,   876,  2492,  1714,  1750,  1727,  2497,    70,
      71,  2291,  1723,  1724,  1730,   705,   712,  1728,  1729,  1749,
      81,   719,  1297,  1768,  1779,   724,  1780,  1759,  1781,  1782,
    1783,  1784,  2501,  1799,  1805,  1803,  1804,  1811,  1821,  1812,
    2224,  1813,  1814,   131,  1820,  1823,  1824,  2706,   132,  1854,
    1358,  1298,  1862,  1873,  1874,  1880,  1881,  1889,  2511,  2512,
    1892,  1895,  1896,  1359,  2514,  1917,  1938,  1939,   979,  2242,
    2516,  1944,  2050,  1945,  2259,  2260,  1946,  1947,  2051,  1956,
    1957,  1360,  1958,  1977,  1959,  1960,  1961,   861,  1975,  1976,
     863,  1988,  1982,  1666,  1991,  -533,  1994,  1996,  1299,  1999,
    1300,   872,  2000,  2293,  2004,  2009,  2011,  2727,   407,  2012,
    2013,   408,  2025,  2075,  2030,  2039,  2312,  2041,  2052,  2056,
    2067,  2068,  2079,  2088,   893,  2317,  2318,  2104,  2089,    70,
      71,  2095,  2105,  2111,  2112,  2117,  2138,  2323,  2131,  2141,
    2199,  2172,  2174,  2176,  2200,   121,  2201,  2202,  2206,  2207,
    2210,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,  2209,
    2211,  2214,  2219,  2217,  2220,  2621,  2622,   123,  2624,  2222,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,  2223,  2240,
    2256,  2636,  2637,  2638,  2639,  2640,  2641,  2642,  2643,  2644,
    2261,  2264,  2265,  3188,  2270,  2275,   124,  2276,  2273,  2274,
    2277,  1083,  2278,  2280,  2281,  2650,  2282,  2652,  1088,  1027,
    2283,  1089,  2284,  2287,  2328,  2298,  1090,  2308,  2332,  2313,
    1092,  2324,  2326,  1037,  2337,  2340,  2341,  2660,   500,  2345,
    2359,  2366,  1045,  2664,  2367,  2368,  2539,  2379,  2380,  2730,
    2385,  2386,  2387,  2390,  2667,  2668,  2669,  2670,  2671,  2672,
    2673,  2674,  2675,  2676,  2388,  2389,  2679,  2680,  2681,  2682,
    2683,  2684,  2685,  2686,   126,  2688,  2689,  2690,  2391,  2692,
    2693,  2392,  2696,  2393,  2697,  2698,  2699,  2395,  2396,  2397,
    2510,  2398,  2399,  2400,  2586,  2401,  3188,  2402,   500,  2707,
    2403,  3064,  2404,  2890,  2891,  2405,  2406,  2894,  2895,  2407,
    2408,  2898,  2899,  2409,  2410,  2411,  1086,  1087,  1172,  2412,
    2413,  2414,    70,    71,  2415,  2597,  2416,  2417,  2418,  1091,
    2419,  2420,  2421,  2441,  1094,  2437,  2444,  2446,   121,  2449,
    2450,  2451,  2453,  1106,  2455,  2468,  2687,  2474,   131,  2475,
    2722,  2476,  2723,   132,  2724,  2477,  2726,  2478,   500,  2728,
    2513,  2729,  2515,  2518,  2519,  2520,  2733,  2734,  2522,  2735,
    2736,  2952,  2738,  2523,  2740,  2524,  2525,  2528,  2691,  2530,
    2531,  2756,  2532,  2536,  2537,  3065,  2538,  2748,  2540,  2749,
    2541,  2542,  2546,  2752,  2547,  2556,  2754,  2549,  2550,  2551,
    2552,  2557,  3066,  2558,  2587,  2588,  2589,  2593,  2594,  2939,
    2596,  2598,  2599,  2600,  2604,  2605, -1268,  2607,  2609,  2610,
    2612,  2613,  2645,  2792,  2615,  2617,  2618,  2625,  2627,   124,
    2631,  2634,  2646,  3067,  2647,  2648,  1174,  1175,  1176,  2649,
    1177,  2653,  2695,  2794,  2700,  2701,  1034,  2704,  2705,  2708,
    2711,  3068,  2731,  2732,  2737,  2739,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,  2741,  2742,  2743,  2745,  2746,  3069,
    2753,  2757,  2758,  2759,  2760,  2761,  2790,   126,  2793,  2795,
    2799,  1397,  2802,  2803,  2805,  2914,  2807,  2808,  1403,  2862,
    2809,  2132,  2813,  2814,  3070,  2815,  2816,  2817,  2818,  2822,
    2823,  3072,  2824,  2142,  2825,  2826,  2827,  2831,  2832,  2840,
    2629,  2833,  2843,  2851,  2854,  2857,  3044,  2858,  2859,  2864,
    2869,  3049,  2873,  2889,  2950,  2203,  2204,  2930,  2934,  2956,
    2957,  2867,  2958,  2959,  2962,  2964,  2965,  2966,  2971,  1347,
    2969,  2972,  2973,  2874,  2875,  2876,  2877,  2878,  2879,  2880,
    2881,  2882,  2883,  2884,  3246,  3248,   132,  2974,  2976,  2887,
    2985,  2655,  2987,  3088,   500,   500,  2992,  2999,   500,   500,
    3008,  3017,   500,   500,  2900,  2901,  2902,  2903,  2904,  2905,
    3023,  2907,  2908,  2909,  3027,  3033,  3041,  2923,  2924,  2925,
    2926,  3054,  2928,  2929,  3090,  2931,  2932,  2933,  3101,  2935,
    2936,  3102,  2938,  3104,  3105,  2942,  2943,  3106,  3107,  3108,
    3109,  3110,  3111,  3112,  3114,  3241,  3120,  3126,  1387,  3150,
    3153,  3159,  3271,  3163,  3164,   999,  3165,  3166,  3167,  2951,
    3168,  3170,   500,  2953,  3175,  3192,  1520,  2955,  3176,  3193,
    3194,  3195,  2960,  2961,  3196,  2963,  1524,  3197,  3204,  3207,
    3218,  3226,  3202,  3229,  3230,  3233,  3071,  3243,  3244,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,  3251,  3254,  3185,
    3258,  3265,  3266,  3272,  3280,  1541,  1542,  3284,  3285,  3287,
    1546,  2988,  3291,  1549,  3293,  3242,  3294,  3295,  3296,  3238,
       0,     0,  1431,     0,     0,  1556,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1522,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1528,     0,  1828,     0,     0,     0,     0,  1829,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  3035,     0,     0,     0,
    3037,     0,     0,     0,     0,  1830,  1831,     0,  1832,  1833,
    3038,  3039,     0,  1539,     0,     0,  3043,   500,     0,     0,
    1834,  3048,   500,     0,     0,     0,     0,  3053,     0,     0,
    3057,  3058,     0,     0,  1835,  1836,     0,     0,     0,     0,
       0,     0,  1837,     0,     0,  1838,     0,     0,     0,     0,
       0,     0,  3076,  3077,     0,     0,  3081,     0,  3083,  3084,
    3085,     0,  3087,  1839,   500,  3089,     0,     0,     0,  3092,
       0,     0,  1840,  1841,     0,     0,  1842,     0,     0,     0,
       0,  1715,  3103,     0,     0,     0,     0,     0,     0,     0,
    1644,  1645,     0,     0,  3113,  2910,     0,     0,     0,  2751,
       0,     0,     0,     0,     0,     0,     0,  2911,  1843,  1636,
       0,     0,     0,     0,     0,  3128,  2764,  2765,  2766,     0,
       0,  2768,     0,  2770,  2771,     0,     0,  2773,  2774,  2775,
       0,  1704,  2777,  2778,     0,  1349,  2912,  2782,     0,  2784,
    2785,     0,  2787,  1350,     0,     0,     0,     0,     0,  1844,
       0,  1351,     0,     0,     0,     0,     0,  3140,     0,     0,
       0,     0,  3144,     0,  3146,     0,     0,     0,     0,  1352,
    3149,     0,     0,     0,     0,     0,  1353,     0,     0,  2913,
       0,     0,     0,     0,     0,  3157,     0,     0,     0,     0,
    2527,  2945,     0,     0,     0,     0,     0,     0,  2533,  2534,
       0,     0,     0,  1354,  3174,     0,     0,  1797,  2543,  2544,
       0,  3180,     0,     0,  1355,  1845,     0,     0,  2553,  2554,
       0,  1846,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  3213,     0,  2590,  2591,     0,     0,     0,     0,  1847,
    3201,     0,     0,     0,  2601,  2602,     0,     0,     0,     0,
    1848,  2608,     0,     0,  2863,     0,     0,  2866,     0,     0,
    1356,  2611,  2870,  1861,     0,     0,  2871,     0,  1357,     0,
       0,  3216,     0,  1867,     0,     0,  3221,     0,     0,  3223,
       0,     0,  1849,  1850,     0,  2886,  3227,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3231,     0,     0,
       0,     0,  3234,     0,     0,  1973,     0,  1851,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1358,     0,     0,     0,     0,     0,  3253,  3245,  3247,
       0,     0,     0,     0,  1359,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2008,  1360,     0,  3257,  1852,     0,  2014,  3259,     0,
    3274,  3261,     0,  3277,  2914,     0,  2915,     0,  2020,     0,
       0,     0,  3267,  3268,  3269,  3270,     0,     0,  1253,  1254,
    1255,  2968,     0,     0,  3279,     0,     0,     0,  3282,     0,
       0,     0,     0,     0,     0,  3286,     0,  3288,     0,     0,
       0,  1971,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1256,  1257,     0,  2979,  1258,     0,     0,  1259,  1979,
       0,     0,     0,     0,  2916,     0,  1260,     0,     0,     0,
    1261,     0,  3094,     0,     0,     0,  3099,     0,     0,     0,
    1262,  1263,     0,     0,     0,     0,     0,     0,  1264,  1265,
    2007,     0,     0,   746,   747,   748,     0,     0,  2015,  1266,
       0,     0,     0,     0,     0,     0,  1267,     0,     0,  2021,
       0,     0,     0,     0,  1268,     0,     0,     0,  1269,  1270,
     749,     0,  1271,     0,     0,     0,  2036,     0,     0,     0,
       0,     0,     0,   750,     0,     0,     0,     0,  2048,  3032,
       0,     0,  1272,  2055,     0,     0,     0,     0,     0,   751,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  3040,
       0,     0,     0,     0,     0,     0,  1273,  3047,     0,     0,
    3050,  3051,     0,     0,     0,     0,     0,  2114,  2115,  2116,
       0,     0,     0,   752,     0,  2118,  2119,  2120,     0,     0,
       0,     0,  2130,   753,     0,  1274,  2133,  2134,  2135,     0,
    3169,  2136,  2137,     0,  2139,  2140,  1222,     0,     0,     0,
       0,  1223,     0,     0,     0,   754,     0,     0,     0,     0,
    2798,     0,     0,  1275,     0,   755,     0,     0,  3191,     0,
    2800,  2801,     0,     0,     0,     0,     0,     0,  2212,  2213,
       0,  2804,  2215,  2216,     0,   756,  2218,     0,     0,  2221,
    2806,     0,     0,     0,  2810,  2811,     0,     0,     0,  1276,
       0,  1277,     0,  2819,  2820,     0,  2311,  1278,  1279,     0,
       0,   757,  2828,  2829,     0,     0,     0,     0,  2834,     0,
       0,     0,     0,     0,  1280,  1281,     0,     0,  2844,  2845,
       0,     0,     0,     0,     0,  2225,  1282,  1283,     0,  2855,
       0,  2856,     0,     0,     0,  3141,     0,     0,     0,     0,
       0,     0,     0,   758,     0,     0,     0,     0,   759,     0,
       0,     0,     0,     0,  2258,     0,  3152,  1284,     0,  1285,
    2365,     0,     0,     0,     0,   760,  2371,     0,   761,     0,
       0,     0,     0,     0,  1286,     0,  1287,     0,     0,     0,
       0,     0,     0,  1288,     0,     0,  2295,     0,     0,  2296,
       0,     0,     0,     0,  2309,     0,     0,     0,     0,  3264,
    2314,  2315,     0,     0,     0,     0,     0,     0,     0,  2320,
       0,     0,     0,     0,     0,     0,  2321,  1289,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,  3214,  3215,     0,  3217,
       0,  3219,  3220,     0,     0,  3222,     0,     0,     0,  2364,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2375,     0,  2426,     0,     0,     0,     0,  2431,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2454,     0,     0,     0,
       0,     0,     0,     0,  2457,     0,     0,  3250,     0,     0,
    2464,  2990,     0,     0,  2991,     0,     0,  2993,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3002,  1568,  1569,
    1570,     0,     0,     0,     0,     0,  3011,  2481,     0,     0,
       0,     0,     0,     0,  2488,  3020,     0,     0,     0,     0,
       0,     0,  3022,     0,     0,     0,  3283,     0,     0,     0,
       0,  1571,  1572,  3026,     0,  1573,  2428,     0,     0,  3029,
       0,     0,  1574,     0,     0,     0,  1575,     0,     0,     0,
    1576,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1577,  1578,     0,  2452,     0,     0,     0,     0,  1579,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1580,
       0,  2465,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2470,     0,  2471,     0,  1581,  1582,
       0,     0,  1583,     0,     0,     0,  2480,     0,     0,  2482,
    2483,  2484,  2485,  2487,     0,  2489,     0,     0,     0,  2490,
       0,   120,  1584,     0,  2491,  2493,  2494,  2495,  2496,  2498,
       0,     0,  2499,  2500,     0,     0,   121,     0,  2502,  2503,
    2504,  2505,     0,  2517,  2506,  2507,  1585,     0,     0,     0,
       0,  2508,  2509,     0,     0,     0,     0,     0,  2526,     0,
     122,     0,     0,     0,     0,     0,     0,     0,  2529,     0,
       0,     0,     0,     0,  3129,  1586,     0,     0,   123,     0,
       0,  3130,     0,     0,  2619,     0,  1587,     0,     0,     0,
    3132,     0,     0,     0,     0,     0,     0,     0,     0,  3134,
       0,     0,     0,     0,     0,  3137,     0,     0,     0,  3139,
       0,     0,     0,     0,     0,     0,     0,  2633,  2035,     0,
       0,     0,     0,     0,     0,     0,     0,   124,     0,     0,
       0,     0,     0,   121,     0,     0,     0,     0,     0,  1588,
    2614,  1589,     0,     0,     0,     0,  2616,  1590,  1591,   125,
       0,     0,     0,     0,  2657,  2658,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1592,     0,     0,  2659,     0,
       0,     0,     0,  2662,  2663,     0,     0,  1593,     0,  2665,
    2666,     0,     0,     0,     0,     0,  2620,     0,     0,  2623,
       0,     0,     0,     0,     0,   126,     0,     0,     0,     0,
    2628,     0,     0,     0,     0,     0,     0,  1594,     0,  1595,
       0,     0,     0,     0,     0,     0,  2632,     0,     0,     0,
       0,     0,  1596,  2702,   124,     0,     0,     0,     0,     0,
       0,     0,     0,  1597,  2709,     0,     0,     0,     0,   127,
       0,     0,     0,     0,     0,     0,     0,     0,  2651,   128,
       0,     0,     0,     0,     0,     0,     0,     0,   129,   130,
       0,     0,     0,     0,     0,     0,     0,  1598,     0,   131,
       0,     0,     0,     0,   132,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2725,     0,     0,
       0,     0,   126,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2744,  2694,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2710,     0,     0,     0,  2763,
       0,     0,     0,     0,  2767,     0,     0,     0,     0,     0,
    2772,     0,     0,     0,     0,  2776,     0,     0,     0,  2779,
     133,  2781,     0,  2783,     0,     0,  2786,     0,  2788,     0,
       0,   132,     0,     0,     0,     0,   134,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,     0,     0,     0,     0,     0,
       0,   163,     0,     0,     0,  2747,     0,     0,   164,   165,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2755,     0,     0,     0,     0,     0,     0,  2762,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2796,     0,  2797,     0,     0,     0,     0,     0,     0,
    2780,     0,     0,     0,     0,     0,     0,     0,     0,  2789,
       0,     0,     0,  2791,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159,   160,
     161,   162,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2835,  2836,  2837,  2838,  2839,     0,  2841,
    2842,     0,     0,     0,  2846,  2847,  2848,  2849,  2850,     0,
    2852,  2853,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2860,     0,  2861,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2937,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2949,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2865,     0,     0,  2868,     0,     0,     0,     0,     0,
       0,     0,     0,  2872,     0,     0,     0,     0,     0,     0,
       0,   810,   811,     0,     0,     0,     0,     0,     0,  2885,
       0,     0,  2888,     0,  2970,   121,     0,   812,     0,  2893,
       0,  2977,  2896,  2897,     0,     0,     0,     0,     0,   570,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2984,     0,
    2986,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   813,  2946,  2947,     0,     0,   571,   572,   814,
       0,     0,     0,   573,     0,     0,     0,     0,   815,     0,
     816,     0,     0,     0,     0,   817,     0,     0,   818,     0,
       0,     0,     0,     0,   819,     0,   574,   575,   820,     0,
       0,     0,     0,     0,     0,   821,   124,     0,     0,     0,
       0,     0,     0,   822,     0,     0,     0,     0,     0,  2975,
       0,  3030,   823,     0,  2989,     0,     0,  3034,     0,     0,
       0,  3036,     0,  2994,  2995,  2996,  2997,  2998,     0,  3000,
    3001,   824,  3003,  3004,  3005,  3006,  3007,  3042,  3009,  3010,
       0,  3012,  3013,  3014,  3015,  3016,     0,  3018,  3019,     0,
    3021,     0,     0,     0,     0,   825,     0,     0,     0,     0,
    3024,  3025,     0,     0,   126,     0,     0,     0,     0,     0,
       0,  3028,     0,   826,     0,     0,     0,     0,     0,   576,
       0,     0,     0,     0,     0,     0,   827,   828,     0,     0,
       0,     0,     0,     0,     0,  3097,  3098,     0,     0,     0,
     577,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   829,  3031,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   578,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   830,     0,   132,     0,     0,     0,  3052,     0,     0,
       0,     0,     0,     0,     0,   831,     0,   832,  3063,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   833,     0,     0,     0,     0,   834,     0,
       0,     0,     0,     0,     0,     0,   835,     0,     0,     0,
       0,   706,     0,   121,   836,     0,     0,     0,     0,   579,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     580,     0,  3161,     0,     0,     0,   837,     0,  3131,     0,
       0,  3119,     0,     0,     0,  3125,     0,  3133,     0,     0,
       0,     0,   838,   839,     0,   840,  3135,   707,  3136,     0,
       0,     0,  3138,     0,   121,     0,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   121,   581,   841,     0,     0,     0,
       0,     0,  3142,  3143,   124,  3145,   123,     0,     0,     0,
    3147,  3148,     0,     0,     0,     0,     0,  3151,     0,     0,
     708,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   123,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   121,     0,
    3237,     0,     0,     0,  3181,   124,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  3208,     0,  3209,     0,
    3210,     0,   126,  3211,  3249,  3212,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   124,     0,     0,     0,  3205,
       0,     0,   709,   587,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   710,     0,     0,     0,     0,     0,
       0,  3275,     0,   126,     0,     0,   121,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   124,
       0,     0,  3289,     0,     0,  3290,     0,     0,     0,     0,
       0,   132,     0,   126,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1635,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3252,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   131,     0,     0,
       0,     0,   132,     0,     0,     0,  3262,   126,   121,     0,
       0,     0,     0,     0,     0,     0,     0,   124,     0,     0,
    3273,     0,     0,  3276,     0,     0,     0,   131,   711,     0,
       0,     0,   132,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   121,     0,     0,   126,   132,     0,     0,     0,
       0,  2479,     0,     0,     0,     0,     0,   591,     0,   124,
       0,     0,     0,     0,     0,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,     0,     0,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,   588,   132,     0,     0,   126,     0,     0,
       0,     0,     0,   124,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,  1680,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   126,     0,     0,     0,     0,   132,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     132,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   159,   160,   161,   162,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159,   160,
     161,   162,  1681,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,     1,     0,     0,     2,     0,     0,     3,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     4,     0,     0,     0,     0,     0,     5,     6,     0,
       0,     0,     7,     8,     9,     0,     0,     0,     0,     0,
       0,     0,    10,     0,     0,     0,     0,     0,     0,    11,
       0,    12,    13,     0,     0,     0,     0,     0,     0,     0,
       0,    14,    15,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    16,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    17,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      18,     0,     0,     0,     0,     0,    19,     0,     0,     0,
      20,     0,     0,     0,    21,    22,     0,     0,     0,     0,
      23,    24,     0,     0,    25,     0,     0,     0,     0,     0,
      26,     0,     0,     0,     0,     0,    27,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    28,     0,     0,
       0,     0,    29,    30,    31,     0,     0,    32,    33,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      34,     0,     0,     0,    35,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    36,     0,    37,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    39,     0,    40,     0,   192,     0,     0,   193,     0,
      41,   194,     0,     0,    42,     0,     0,     0,    43,     0,
      44,    45,     0,    46,     0,     0,     0,     0,    47,     0,
       0,     0,   195,     0,     0,     0,   196,   197,   198,     0,
       0,     0,     0,     0,    48,     0,   199,     0,   200,     0,
      49,     0,     0,   201,     0,   202,   203,   204,     0,     0,
       0,     0,     0,   205,     0,   206,     0,     0,     0,    50,
       0,    51,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    52,     0,    53,     0,     0,     0,
       0,     0,     0,    54,     0,     0,    55,    56,     0,     0,
     207,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     208,     0,     0,     0,     0,     0,     0,    57,     0,   209,
       0,   210,   211,     0,   212,   213,    58,     0,   214,     0,
       0,     0,   215,     0,   216,     0,     0,     0,     0,     0,
     217,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   218,   219,     0,     0,     0,   220,     0,     0,     0,
       0,     0,     0,     0,   221,     0,     0,     0,   222,     0,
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
       0,   234,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     235
};

static const yytype_int16 yycheck[] =
{
       3,  1100,  1772,   560,  1511,  2017,  1786,  2019,    11,   832,
     827,   828,   323,    16,     5,     4,    37,    56,     4,  1254,
      16,     5,     4,     5,     3,     4,     5,     0,     5,  1809,
      28,     5,    66,     4,    37,     3,     4,  1088,  1089,  1090,
       5,     5,    18,    46,     3,     4,     4,     4,  1147,     3,
       4,   186,    55,     3,     4,    58,    50,   106,    61,    26,
      20,    26,    65,    78,    29,    68,     4,     4,     3,     4,
      73,    74,     3,     4,    77,    28,    27,    80,    81,    38,
    1212,    84,     4,  1215,    87,    88,    72,     4,    91,     4,
      47,    94,     5,    50,    97,     3,     4,    13,     3,     4,
       3,     4,    53,  1418,  1236,    56,   127,  1422,    64,    43,
     113,   114,   115,   116,   117,   118,     4,    68,    66,     5,
      15,  1172,    43,   113,    16,     3,     4,    84,  3187,     3,
       4,   134,     3,     4,   248,    92,     4,  1452,  1453,  1454,
     149,     4,    93,    95,   108,   226,   132,     3,     4,   221,
     132,   329,   116,    95,    16,     5,   123,   155,   123,   267,
     111,     4,   221,     5,    38,    72,   169,    21,   139,    43,
      11,   306,   139,    61,   139,   132,     5,   155,   193,   200,
    3239,   202,    38,   204,   205,     5,   178,    34,   122,   148,
      66,    33,   195,    16,   215,   172,     5,   200,   187,  1220,
     281,   122,   155,   160,    35,   156,  1227,     3,     4,   147,
       4,   232,     5,     4,     5,   180,   288,    58,    21,   211,
      16,     3,     4,   201,    18,   215,   178,    70,    12,    34,
     514,     4,     5,    96,    21,    21,   178,   296,    79,   353,
     524,    70,    21,   324,   261,   107,   232,   215,   122,     4,
     232,   155,   301,   221,    21,   241,   242,   133,   234,   241,
     242,   215,   178,   220,   281,   133,   237,   282,   109,    66,
     133,   238,   275,   238,   148,   232,   285,   227,   293,    61,
     202,    66,     3,     4,   241,   242,   289,   222,   222,   256,
     131,   256,   148,   327,   135,   211,   253,   201,   255,    72,
     268,   222,     3,     4,   262,   227,   221,   310,   311,   150,
     349,   271,   286,   235,   236,   292,  1139,    72,     4,   313,
     354,   342,    43,    96,   327,   220,   329,   284,   296,    89,
       4,   226,     3,     4,   220,    66,   339,   340,   132,   342,
     343,   132,   345,    64,   215,    34,   344,   323,   222,   227,
     263,   243,   355,   137,   276,   311,   329,   343,   261,   132,
      13,   343,   353,   172,   252,   368,   369,   349,   333,   353,
     220,   360,    14,    15,   353,   352,     5,   132,   360,   327,
      22,   340,   340,   351,   157,   349,   343,     4,    30,   392,
     340,   344,   395,   396,   331,   398,    38,   351,    72,   402,
     403,   122,   340,   360,   400,   340,   354,   212,   394,   340,
     413,   414,   394,    66,   331,   401,   402,   420,    60,   401,
     402,   275,   425,   426,   735,   311,   391,   220,   396,   397,
     433,   398,   340,   217,   437,   340,    78,   394,   232,   315,
     234,   232,   396,   397,   401,   402,   132,   241,   242,   341,
     241,   242,   403,   456,   457,    72,  1279,     4,   132,   232,
     463,   464,   465,   466,   467,   468,   340,   470,   241,   242,
     473,   474,   275,   395,  1297,  2255,   299,   232,   325,   299,
     351,     4,   131,   292,   340,    21,   241,   242,   275,   275,
    1541,  1998,   513,   496,    66,  1730,   275,   500,  1549,   340,
     129,   222,   505,   506,   507,   508,   509,   510,   275,   512,
     330,   514,   515,   516,  2294,   132,  1333,    27,   311,     5,
     325,   524,   525,   212,  1759,   396,   397,    13,    14,   323,
     327,    42,   174,   175,   176,   177,   178,   179,   180,   181,
     182,   183,   327,     5,   173,   174,   232,  1782,  1365,   343,
     168,     5,   343,    61,    49,   241,   242,   354,   232,    16,
     261,    39,    86,  1695,   324,   218,  1698,   241,   242,   354,
     343,    32,     4,    51,    16,    27,   349,    72,   227,    48,
      66,   584,   585,     3,     4,   132,    36,   608,   343,     5,
     261,   220,   876,    95,    89,    64,   327,    13,    14,   602,
     394,    15,  1917,   394,    82,     3,     4,   401,   402,   132,
     401,   402,   122,   334,   150,   232,     4,     5,    49,    43,
      89,   394,   327,   354,   241,   242,   399,    95,   401,   402,
      13,    14,    20,    13,    14,   638,   325,    66,   133,   394,
     109,    72,   103,   664,     4,   331,   401,   402,   687,   291,
      66,   304,     4,     3,     4,   284,     4,   343,    89,    95,
     129,     5,   315,    11,   133,     5,   308,   309,   118,   343,
     122,    32,    16,   197,    27,   163,   178,    65,   188,   136,
     683,   299,   311,    66,    72,   232,    66,     4,    86,  2987,
     168,    62,    27,   181,   241,   242,   165,   166,   122,   341,
     353,    61,     3,     4,   133,     3,     4,   218,   394,   232,
     178,   173,   174,   101,   209,   401,   402,     4,   241,   242,
     394,    13,    14,   184,     4,    66,   343,   401,   402,    16,
     733,  2743,   218,   219,   191,   774,   214,   125,   180,   275,
     743,     5,   178,   782,   252,     4,   388,   389,   390,   178,
      72,   393,    32,    70,   793,   327,   144,    95,   797,   190,
     229,  1045,   801,    61,   288,   275,   220,    96,  1591,   122,
     809,   240,   308,   161,    66,   146,   323,   394,    66,  1602,
     168,   276,   354,   233,   401,   402,   243,   122,   176,   221,
      49,     4,   133,   435,     3,     4,   343,    61,   222,   197,
      69,     0,   218,   219,   807,     4,     4,    71,  1092,   261,
      59,    70,    69,    72,   192,   293,  3114,   327,   304,   239,
     343,   182,   284,   826,   267,   303,   829,   288,  3126,   315,
     316,    66,   327,   294,   320,   218,   219,   145,   218,   219,
     178,   310,   311,   338,   847,   133,   115,   394,   280,    98,
     853,   239,     0,   188,   401,   402,   288,   860,   115,   354,
       5,    70,   865,   866,   867,   868,   310,   353,   871,   168,
     873,   394,   875,   876,   877,   263,   354,     4,   401,   402,
     268,   305,   270,   261,   341,     5,   315,   248,   304,   239,
     288,   262,   252,    13,    14,     3,     4,     4,   133,   315,
     316,    69,   182,     5,   320,    66,   277,   338,   261,   158,
     298,   299,    66,   395,   275,    66,    66,    91,     5,   307,
     389,   304,    49,   354,   304,    52,   218,   219,     4,   968,
       5,    43,   315,   316,   108,   315,   316,   353,    13,    14,
     275,   329,  2041,     4,     5,    72,    66,   115,     4,   952,
     209,   954,    33,   261,   252,   254,   959,   960,   336,   962,
     963,   964,   965,   966,    91,    13,    14,  2908,   248,  2020,
     353,   139,   133,   353,   315,   173,   174,   980,   981,   133,
     351,   108,   133,   133,   987,   988,   222,   114,   252,  2930,
    1221,    66,   327,  2934,  2126,   275,     5,  1228,  2233,  2940,
     299,   389,     5,   272,    47,  1008,  1009,  1010,  1011,  1012,
     122,  1014,   304,  1016,  1017,   272,  2148,   276,    66,   327,
     289,   290,    72,   315,   316,   223,  2158,   315,  2263,  2161,
     299,     4,   289,   290,    33,   284,  2168,  1040,  1041,  1042,
     167,  1044,  1045,  1046,   129,  1048,   345,   155,     5,  1070,
      66,  2183,    95,    72,  2186,    72,  1873,  2292,   108,    66,
     193,   353,  2194,   190,   114,  2197,   329,  1070,   327,  1072,
    2385,  2386,  2387,  2388,  2389,  2390,  2391,  2392,  2393,   338,
     315,    35,  1085,   116,    72,   727,   284,     5,     5,  1092,
    1093,    97,    91,   201,    55,  1098,    13,    14,   218,   219,
      15,    66,   101,   745,   272,   116,   145,    45,    46,   108,
     222,    66,  1115,  1397,  3055,  3056,  1119,   133,  3059,    66,
    3061,   289,   290,   392,   393,   144,   133,   327,    13,    14,
    1133,  1134,  1135,  3074,  3075,   392,   393,    72,  1141,  3080,
    3081,   328,  3083,   218,   219,   268,  3087,   108,  1151,    66,
      72,  3092,  3093,   192,   315,     3,     4,   176,   119,   209,
      97,   315,    33,  1166,   315,   315,   173,   174,   133,    66,
     218,   219,    80,    43,     4,     5,    66,   220,   133,     5,
     307,    66,  1185,  1222,   304,     4,   133,  2422,     4,   831,
     156,   152,   225,   305,   836,   315,   316,    66,    66,    66,
     320,   200,    72,     3,     4,     3,     4,   849,     4,     4,
     337,   338,  3153,     5,   225,  3156,    64,     3,     4,     4,
    3161,    19,   261,   350,   392,   393,   276,   354,   102,   304,
     156,     5,  3173,   353,     4,  3176,   133,     5,   108,  3180,
     315,   316,     5,   133,    42,   320,   116,    43,   122,    22,
       5,   270,   122,   286,    96,   254,   304,   195,   196,     4,
       3,     4,  1546,    61,   133,   133,   133,   315,   316,     5,
       3,     4,  1275,     5,   144,   286,  3057,   284,   353,     3,
       4,    54,    24,    25,    57,   127,     5,    60,   327,     5,
     228,     4,   291,  1296,  3064,  3076,     4,     5,   168,   315,
     350,   218,   219,  1306,   354,   353,     3,     4,   315,     4,
     329,   953,   110,     4,  2365,  3256,   186,    90,     4,  3260,
    1323,    64,  1325,     3,     4,   324,   122,  1330,  1331,  1332,
       4,     5,    27,   218,   219,    32,   302,  1340,   138,  3280,
    1343,   215,  1345,     4,   310,    40,     3,     4,   121,     5,
     315,   124,   138,  3294,    22,   225,  3297,  3298,    53,  1362,
     315,  1364,    27,    43,   106,     4,     3,     4,   315,  1372,
    1373,   213,    67,    68,     4,     5,   302,   173,   174,   106,
     178,   342,  1024,  1386,   310,  1388,    54,   304,   230,    57,
    1393,  1394,     4,     5,  1397,  1398,  1399,     5,   315,   316,
     270,     4,  1405,   320,  1407,   138,    43,  1410,   133,  1412,
       4,     3,     4,  2464,     4,     5,   286,     4,   315,   304,
      13,    14,    90,     4,   222,   315,   222,   223,    27,   299,
     315,   316,  2564,     4,     3,     4,   353,  2488,  2673,  1478,
       5,  2573,   122,     4,  2679,  3226,   315,   315,   315,  2684,
    2582,   233,  3233,   121,   252,  1458,   124,   122,   300,   257,
    1463,   331,    13,    14,  1467,   227,  1469,  1470,   353,  1490,
     268,  1474,    64,    66,    43,     4,   346,   154,   348,   349,
       4,    49,   502,   503,    52,   122,     4,  1490,   284,  1492,
     263,  1494,  1495,  1496,  1497,     4,    30,  1500,  1501,     4,
    1503,  1504,    39,  1506,    72,  1508,     4,   349,  1511,     4,
    3291,     4,  3293,     4,    51,    66,   193,    30,   360,   389,
       4,  1524,     4,   122,    90,   298,   203,   192,  1531,     5,
    1551,     8,  1535,  1536,  1537,    10,     3,     4,   233,     5,
     108,   310,   340,  1546,  1547,    82,   114,  1550,  1569,   244,
     245,   246,   247,   122,   395,  1558,   329,  1560,  1201,  1202,
    1563,   193,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,   387,
       3,     4,     4,   192,    61,   263,   261,   642,    11,   167,
     645,   646,     3,     4,   170,     4,   203,  1610,  2659,  1612,
      11,   393,  1615,  1616,   193,  1618,     4,  1620,     4,   401,
     154,   403,    19,     5,  1627,   218,   219,     5,  1631,     4,
     298,   168,     4,  2902,    90,   169,  2905,  1640,  2907,     3,
       4,   154,     6,     7,   339,     4,   226,    44,   226,   226,
      47,  2702,   226,   222,  2923,  2924,   169,     4,  2709,     4,
       4,  1303,   261,   216,   198,    72,   202,   218,   219,   203,
     216,  2906,    72,   261,  2943,     3,     4,   214,    72,     5,
       8,     9,    10,     5,     4,   198,   262,  2922,    85,     4,
     203,   227,  2927,   259,   260,    92,     3,     4,     5,   235,
     236,     3,     4,     5,    66,  1726,   103,   104,   274,     4,
       4,   304,     4,   110,   170,     3,     4,     5,   226,  1361,
       5,     4,   315,   316,  1727,  1728,  1729,    95,  2779,    95,
    2781,   265,  2783,  1375,    95,  2786,     5,  2788,     5,   307,
     276,    95,   139,     5,     4,     4,  1749,     5,     5,     5,
       5,  1754,   265,   304,     4,   321,   293,   321,     5,   108,
     353,     4,   159,     4,   315,   316,   303,   129,     5,   337,
     338,   133,    16,     4,    16,   309,     5,  1780,  1781,     4,
     177,   178,   350,     4,   318,   319,   354,   184,  1791,   326,
       4,    37,   106,  1796,     5,     5,   309,    95,   335,    95,
    1803,     4,   353,   259,   260,   318,   319,     5,    95,    95,
       5,   173,   174,   210,     5,  1818,   178,   354,   274,     4,
       4,  1824,     5,     5,     5,  1828,     5,  1830,  1831,     4,
    1833,  1834,  1835,     4,  1837,     4,    37,  1840,  1841,  1842,
       5,  1844,  1845,  1846,  1847,  1848,  1849,  1850,  1851,     5,
      19,     5,  1855,  1856,  1857,  1858,     4,    70,   220,   395,
     257,     4,  1865,  1866,    72,   321,  1869,  1870,  1871,     4,
      11,   117,  1875,  1876,     5,    11,  1518,  1519,   215,     4,
      88,    58,     4,     4,   221,    15,     5,  1890,  1891,    97,
    1893,  1894,    61,    23,     5,     4,   142,   143,  2949,     4,
     108,     4,    79,     4,   100,   151,     3,     4,     5,     6,
       7,     5,   108,     4,   187,     5,   313,   279,     5,    96,
     116,     4,   284,     5,     4,   178,   127,   178,     4,   175,
     327,   268,   109,     5,     4,    41,   144,    41,   134,   185,
     321,   110,   298,   298,   331,   141,   323,     5,     4,   311,
       4,     4,     4,   315,   131,     5,  1977,     5,   135,   296,
     168,     5,  1965,   360,  1967,  1968,   328,     5,     4,  1972,
       5,     5,   168,   150,  1977,  1978,     5,  1980,  1981,  1982,
       5,  1984,  1985,   179,  1987,   312,  1989,  1990,  3223,  1992,
    1993,   312,  1995,     5,  1997,  1998,     5,     5,   199,     4,
     201,   202,     4,   204,   205,     5,     5,  2010,     5,   178,
       5,     5,     5,     4,   351,  2018,     4,   225,     5,     5,
    2023,  2024,   199,     4,    13,     5,  2029,  2311,     5,   225,
       5,     5,  2053,     5,     5,  2038,   237,   233,     3,     4,
       5,     6,     7,   344,  2065,     5,     5,   275,  2069,     3,
       4,     5,     6,     7,   116,   256,   257,   275,   275,   275,
     397,   262,   270,     4,    43,   266,   275,   116,   275,   116,
       5,   243,  2075,    43,     5,   281,   243,     4,    60,     5,
    1722,     5,   243,   252,   243,     4,     4,  2371,   257,     4,
     286,   299,     5,     5,     5,     5,     5,     4,  2101,  2102,
     122,   122,     4,   299,  2107,     5,     5,     5,   409,  1751,
    2113,     4,   275,     5,  1756,  1757,     5,     4,   275,     5,
       5,   317,     4,    11,     5,     5,     4,   328,     5,     5,
     331,     4,    11,  1211,     4,     0,     5,     5,   346,     5,
     348,   342,     5,  1785,     5,     4,     4,  2431,   278,     4,
       4,   281,     4,   192,     5,     4,  1798,     5,   275,   275,
     275,   275,   261,     4,   365,  1807,  1808,   226,   286,     3,
       4,   239,     4,     4,     4,     4,     4,  1819,     5,     4,
     312,     5,     5,     5,     5,    19,     5,     5,     4,     4,
       4,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,   387,     5,
       4,     4,    13,     5,     5,  2228,  2229,    61,  2231,     5,
     360,   361,   362,   363,   364,   365,   366,   367,   368,   369,
     370,   371,   372,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,   387,     5,     5,
       5,  2264,  2265,  2266,  2267,  2268,  2269,  2270,  2271,  2272,
       5,   275,   275,  3096,   275,     4,   110,     4,   357,   357,
       4,   582,     4,     4,     4,  2288,     4,  2290,   589,   490,
     357,   592,   357,     4,   261,     5,   597,     4,   261,     5,
     601,     5,     5,   504,     4,   261,   261,  2310,  2311,   261,
     261,     5,   513,  2316,     4,     4,   312,     5,     4,    11,
       5,     5,     4,     4,  2327,  2328,  2329,  2330,  2331,  2332,
    2333,  2334,  2335,  2336,     5,     5,  2339,  2340,  2341,  2342,
    2343,  2344,  2345,  2346,   178,  2348,  2349,  2350,     5,  2352,
    2353,     5,  2355,     4,  2357,  2358,  2359,     5,     5,     4,
     102,     5,     5,     4,   312,     5,  3189,     5,  2371,  2372,
       4,   404,     5,  2657,  2658,     5,     4,  2661,  2662,     5,
       5,  2665,  2666,     4,     4,     4,   587,   588,   689,     5,
       5,     4,     3,     4,     4,   312,     5,     5,     4,   600,
       5,     5,     4,     4,   605,     5,     5,     5,    19,     4,
       4,     4,     4,   614,     4,     4,   353,     5,   252,     5,
    2423,     5,  2425,   257,  2427,     5,  2429,     5,  2431,  2432,
       4,  2434,     5,     5,     5,     5,  2439,  2440,     4,  2442,
    2443,  2725,  2445,     4,  2447,     5,     5,     4,   353,     5,
       5,  2472,     5,     4,     4,   404,     5,  2460,     5,  2462,
       5,     5,     4,  2466,     4,     4,  2469,     5,     5,     5,
       5,     4,   404,     5,     5,     5,     5,     4,     4,   353,
       5,     5,     5,     5,     4,     4,   329,     5,     4,     4,
       4,     4,     4,  2514,     5,     5,     5,     5,     5,   110,
       5,     5,     4,   404,     5,     4,   707,   708,   709,     4,
     711,     5,     5,  2516,     4,     4,   501,     5,     5,     4,
       4,   404,     5,     5,     5,     4,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,   387,     4,     4,     4,     4,     4,   404,
       5,     5,     5,     5,     5,     5,     4,   178,     5,     4,
       4,   872,     4,     4,     4,   329,     5,     5,   879,  2618,
       5,  1659,     4,     4,   404,     5,     5,     5,     5,     4,
       4,   404,     5,  1671,     5,     5,     5,     4,     4,     4,
    2242,     5,     4,     4,     4,     4,  2890,     4,     4,     4,
       4,  2895,     4,     4,     4,  1693,  1694,     5,     5,     5,
       5,  2624,     4,     4,     4,     4,     4,     4,     4,   830,
       5,     5,     4,  2636,  2637,  2638,  2639,  2640,  2641,  2642,
    2643,  2644,  2645,  2646,  3201,  3202,   257,     5,     5,  2652,
       5,  2293,     4,  2937,  2657,  2658,     4,     4,  2661,  2662,
       4,     4,  2665,  2666,  2667,  2668,  2669,  2670,  2671,  2672,
       4,  2674,  2675,  2676,     4,     4,     4,  2680,  2681,  2682,
    2683,     4,  2685,  2686,     5,  2688,  2689,  2690,     4,  2692,
    2693,     5,  2695,     5,     4,  2698,  2699,     4,     4,     4,
       4,     4,     4,     4,     4,   404,     5,     4,   846,     5,
       4,     4,  3249,     5,     4,   441,     5,     5,     5,  2722,
       4,     4,  2725,  2726,     4,     4,  1027,  2730,     5,     5,
       5,     4,  2735,  2736,     4,  2738,  1037,     4,     4,     4,
       4,     4,  3113,     5,     4,     4,  2917,     5,     5,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   387,     4,     4,  3094,
       5,     5,     5,     5,     4,  1086,  1087,     5,     5,     5,
    1091,  2794,     4,  1094,     4,  3189,     5,     5,     5,  3185,
      -1,    -1,   915,    -1,    -1,  1106,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1029,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1043,    -1,    22,    -1,    -1,    -1,    -1,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2869,    -1,    -1,    -1,
    2873,    -1,    -1,    -1,    -1,    53,    54,    -1,    56,    57,
    2883,  2884,    -1,  1084,    -1,    -1,  2889,  2890,    -1,    -1,
      68,  2894,  2895,    -1,    -1,    -1,    -1,  2900,    -1,    -1,
    2903,  2904,    -1,    -1,    82,    83,    -1,    -1,    -1,    -1,
      -1,    -1,    90,    -1,    -1,    93,    -1,    -1,    -1,    -1,
      -1,    -1,  2925,  2926,    -1,    -1,  2929,    -1,  2931,  2932,
    2933,    -1,  2935,   111,  2937,  2938,    -1,    -1,    -1,  2942,
      -1,    -1,   120,   121,    -1,    -1,   124,    -1,    -1,    -1,
      -1,  1252,  2955,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1194,  1195,    -1,    -1,  2967,    60,    -1,    -1,    -1,  2465,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,   156,  1180,
      -1,    -1,    -1,    -1,    -1,  2988,  2482,  2483,  2484,    -1,
      -1,  2487,    -1,  2489,  2490,    -1,    -1,  2493,  2494,  2495,
      -1,  1235,  2498,  2499,    -1,   100,   101,  2503,    -1,  2505,
    2506,    -1,  2508,   108,    -1,    -1,    -1,    -1,    -1,   197,
      -1,   116,    -1,    -1,    -1,    -1,    -1,  3030,    -1,    -1,
      -1,    -1,  3035,    -1,  3037,    -1,    -1,    -1,    -1,   134,
    3043,    -1,    -1,    -1,    -1,    -1,   141,    -1,    -1,   144,
      -1,    -1,    -1,    -1,    -1,  3058,    -1,    -1,    -1,    -1,
    2138,  2703,    -1,    -1,    -1,    -1,    -1,    -1,  2146,  2147,
      -1,    -1,    -1,   168,  3077,    -1,    -1,  1278,  2156,  2157,
      -1,  3084,    -1,    -1,   179,   263,    -1,    -1,  2166,  2167,
      -1,   269,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3140,    -1,  2181,  2182,    -1,    -1,    -1,    -1,   287,
    3113,    -1,    -1,    -1,  2192,  2193,    -1,    -1,    -1,    -1,
     298,  2199,    -1,    -1,  2620,    -1,    -1,  2623,    -1,    -1,
     225,  2209,  2628,  1334,    -1,    -1,  2632,    -1,   233,    -1,
      -1,  3144,    -1,  1344,    -1,    -1,  3149,    -1,    -1,  3152,
      -1,    -1,   330,   331,    -1,  2651,  3159,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3170,    -1,    -1,
      -1,    -1,  3175,    -1,    -1,  1476,    -1,   355,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   286,    -1,    -1,    -1,    -1,    -1,  3218,  3201,  3202,
      -1,    -1,    -1,    -1,   299,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1522,   317,    -1,  3227,   403,    -1,  1528,  3231,    -1,
    3251,  3234,    -1,  3254,   329,    -1,   331,    -1,  1539,    -1,
      -1,    -1,  3245,  3246,  3247,  3248,    -1,    -1,    20,    21,
      22,  2747,    -1,    -1,  3257,    -1,    -1,    -1,  3261,    -1,
      -1,    -1,    -1,    -1,    -1,  3268,    -1,  3270,    -1,    -1,
      -1,  1472,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    53,    54,    -1,  2780,    57,    -1,    -1,    60,  1490,
      -1,    -1,    -1,    -1,   389,    -1,    68,    -1,    -1,    -1,
      72,    -1,  2944,    -1,    -1,    -1,  2948,    -1,    -1,    -1,
      82,    83,    -1,    -1,    -1,    -1,    -1,    -1,    90,    91,
    1521,    -1,    -1,    72,    73,    74,    -1,    -1,  1529,   101,
      -1,    -1,    -1,    -1,    -1,    -1,   108,    -1,    -1,  1540,
      -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,   121,
      99,    -1,   124,    -1,    -1,    -1,  1557,    -1,    -1,    -1,
      -1,    -1,    -1,   112,    -1,    -1,    -1,    -1,  1569,  2865,
      -1,    -1,   144,  1574,    -1,    -1,    -1,    -1,    -1,   128,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2885,
      -1,    -1,    -1,    -1,    -1,    -1,   168,  2893,    -1,    -1,
    2896,  2897,    -1,    -1,    -1,    -1,    -1,  1641,  1642,  1643,
      -1,    -1,    -1,   162,    -1,  1649,  1650,  1651,    -1,    -1,
      -1,    -1,  1656,   172,    -1,   197,  1660,  1661,  1662,    -1,
    3072,  1665,  1666,    -1,  1668,  1669,   178,    -1,    -1,    -1,
      -1,   183,    -1,    -1,    -1,   194,    -1,    -1,    -1,    -1,
    2528,    -1,    -1,   225,    -1,   204,    -1,    -1,  3100,    -1,
    2538,  2539,    -1,    -1,    -1,    -1,    -1,    -1,  1702,  1703,
      -1,  2549,  1706,  1707,    -1,   224,  1710,    -1,    -1,  1713,
    2558,    -1,    -1,    -1,  2562,  2563,    -1,    -1,    -1,   261,
      -1,   263,    -1,  2571,  2572,    -1,  1797,   269,   270,    -1,
      -1,   250,  2580,  2581,    -1,    -1,    -1,    -1,  2586,    -1,
      -1,    -1,    -1,    -1,   286,   287,    -1,    -1,  2596,  2597,
      -1,    -1,    -1,    -1,    -1,  1726,   298,   299,    -1,  2607,
      -1,  2609,    -1,    -1,    -1,  3031,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   292,    -1,    -1,    -1,    -1,   297,    -1,
      -1,    -1,    -1,    -1,  1755,    -1,  3052,   329,    -1,   331,
    1861,    -1,    -1,    -1,    -1,   314,  1867,    -1,   317,    -1,
      -1,    -1,    -1,    -1,   346,    -1,   348,    -1,    -1,    -1,
      -1,    -1,    -1,   355,    -1,    -1,  1787,    -1,    -1,  1790,
      -1,    -1,    -1,    -1,  1795,    -1,    -1,    -1,    -1,  3241,
    1801,  1802,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1810,
      -1,    -1,    -1,    -1,    -1,    -1,  1817,   389,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,   387,  3142,  3143,    -1,  3145,
      -1,  3147,  3148,    -1,    -1,  3151,    -1,    -1,    -1,  1860,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1872,    -1,  1974,    -1,    -1,    -1,    -1,  1979,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2007,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2015,    -1,    -1,  3213,    -1,    -1,
    2021,  2799,    -1,    -1,  2802,    -1,    -1,  2805,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2815,    20,    21,
      22,    -1,    -1,    -1,    -1,    -1,  2824,  2048,    -1,    -1,
      -1,    -1,    -1,    -1,  2055,  2833,    -1,    -1,    -1,    -1,
      -1,    -1,  2840,    -1,    -1,    -1,  3262,    -1,    -1,    -1,
      -1,    53,    54,  2851,    -1,    57,  1977,    -1,    -1,  2857,
      -1,    -1,    64,    -1,    -1,    -1,    68,    -1,    -1,    -1,
      72,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      82,    83,    -1,  2004,    -1,    -1,    -1,    -1,    90,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   101,
      -1,  2022,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2035,    -1,  2037,    -1,   120,   121,
      -1,    -1,   124,    -1,    -1,    -1,  2047,    -1,    -1,  2050,
    2051,  2052,  2053,  2054,    -1,  2056,    -1,    -1,    -1,  2060,
      -1,     4,   144,    -1,  2065,  2066,  2067,  2068,  2069,  2070,
      -1,    -1,  2073,  2074,    -1,    -1,    19,    -1,  2079,  2080,
    2081,  2082,    -1,  2117,  2085,  2086,   168,    -1,    -1,    -1,
      -1,  2092,  2093,    -1,    -1,    -1,    -1,    -1,  2132,    -1,
      43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2142,    -1,
      -1,    -1,    -1,    -1,  2992,   197,    -1,    -1,    61,    -1,
      -1,  2999,    -1,    -1,  2225,    -1,   208,    -1,    -1,    -1,
    3008,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3017,
      -1,    -1,    -1,    -1,    -1,  3023,    -1,    -1,    -1,  3027,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2258,     4,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,    -1,    -1,
      -1,    -1,    -1,    19,    -1,    -1,    -1,    -1,    -1,   261,
    2214,   263,    -1,    -1,    -1,    -1,  2220,   269,   270,   132,
      -1,    -1,    -1,    -1,  2295,  2296,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   287,    -1,    -1,  2309,    -1,
      -1,    -1,    -1,  2314,  2315,    -1,    -1,   299,    -1,  2320,
    2321,    -1,    -1,    -1,    -1,    -1,  2227,    -1,    -1,  2230,
      -1,    -1,    -1,    -1,    -1,   178,    -1,    -1,    -1,    -1,
    2241,    -1,    -1,    -1,    -1,    -1,    -1,   329,    -1,   331,
      -1,    -1,    -1,    -1,    -1,    -1,  2257,    -1,    -1,    -1,
      -1,    -1,   344,  2364,   110,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   355,  2375,    -1,    -1,    -1,    -1,   222,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2289,   232,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   241,   242,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   389,    -1,   252,
      -1,    -1,    -1,    -1,   257,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2428,    -1,    -1,
      -1,    -1,   178,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2452,  2353,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2376,    -1,    -1,    -1,  2480,
      -1,    -1,    -1,    -1,  2485,    -1,    -1,    -1,    -1,    -1,
    2491,    -1,    -1,    -1,    -1,  2496,    -1,    -1,    -1,  2500,
     343,  2502,    -1,  2504,    -1,    -1,  2507,    -1,  2509,    -1,
      -1,   257,    -1,    -1,    -1,    -1,   359,   360,   361,   362,
     363,   364,   365,   366,   367,   368,   369,   370,   371,   372,
     373,   374,   375,   376,   377,   378,   379,   380,   381,   382,
     383,   384,   385,   386,   387,    -1,    -1,    -1,    -1,    -1,
      -1,   394,    -1,    -1,    -1,  2456,    -1,    -1,   401,   402,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2472,    -1,    -1,    -1,    -1,    -1,    -1,  2479,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2525,    -1,  2527,    -1,    -1,    -1,    -1,    -1,    -1,
    2501,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2510,
      -1,    -1,    -1,  2514,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,   387,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2587,  2588,  2589,  2590,  2591,    -1,  2593,
    2594,    -1,    -1,    -1,  2598,  2599,  2600,  2601,  2602,    -1,
    2604,  2605,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2615,    -1,  2617,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2694,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2710,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2622,    -1,    -1,  2625,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2634,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     4,     5,    -1,    -1,    -1,    -1,    -1,    -1,  2650,
      -1,    -1,  2653,    -1,  2755,    19,    -1,    20,    -1,  2660,
      -1,  2762,  2663,  2664,    -1,    -1,    -1,    -1,    -1,    33,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2789,    -1,
    2791,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    65,  2704,  2705,    -1,    -1,    71,    72,    72,
      -1,    -1,    -1,    77,    -1,    -1,    -1,    -1,    81,    -1,
      83,    -1,    -1,    -1,    -1,    88,    -1,    -1,    91,    -1,
      -1,    -1,    -1,    -1,    97,    -1,   100,   101,   101,    -1,
      -1,    -1,    -1,    -1,    -1,   108,   110,    -1,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    -1,    -1,    -1,  2760,
      -1,  2862,   125,    -1,  2798,    -1,    -1,  2868,    -1,    -1,
      -1,  2872,    -1,  2807,  2808,  2809,  2810,  2811,    -1,  2813,
    2814,   144,  2816,  2817,  2818,  2819,  2820,  2888,  2822,  2823,
      -1,  2825,  2826,  2827,  2828,  2829,    -1,  2831,  2832,    -1,
    2834,    -1,    -1,    -1,    -1,   168,    -1,    -1,    -1,    -1,
    2844,  2845,    -1,    -1,   178,    -1,    -1,    -1,    -1,    -1,
      -1,  2855,    -1,   186,    -1,    -1,    -1,    -1,    -1,   193,
      -1,    -1,    -1,    -1,    -1,    -1,   199,   200,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2946,  2947,    -1,    -1,    -1,
     214,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   225,  2864,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   239,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   254,    -1,   257,    -1,    -1,    -1,  2898,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   268,    -1,   270,  2909,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   286,    -1,    -1,    -1,    -1,   291,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   299,    -1,    -1,    -1,
      -1,    17,    -1,    19,   307,    -1,    -1,    -1,    -1,   313,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     324,    -1,  3063,    -1,    -1,    -1,   329,    -1,  3002,    -1,
      -1,  2972,    -1,    -1,    -1,  2976,    -1,  3011,    -1,    -1,
      -1,    -1,   345,   346,    -1,   348,  3020,    63,  3022,    -1,
      -1,    -1,  3026,    -1,    19,    -1,   360,   361,   362,   363,
     364,   365,   366,   367,   368,   369,   370,   371,   372,   373,
     374,   375,   376,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,   387,    19,   389,   389,    -1,    -1,    -1,
      -1,    -1,  3033,  3034,   110,  3036,    61,    -1,    -1,    -1,
    3041,  3042,    -1,    -1,    -1,    -1,    -1,  3048,    -1,    -1,
     126,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    61,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    19,    -1,
    3181,    -1,    -1,    -1,  3085,   110,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  3130,    -1,  3132,    -1,
    3134,    -1,   178,  3137,  3205,  3139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   110,    -1,    -1,    -1,  3120,
      -1,    -1,   198,    64,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   220,    -1,    -1,    -1,    -1,    -1,
      -1,  3252,    -1,   178,    -1,    -1,    19,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,
      -1,    -1,  3273,    -1,    -1,  3276,    -1,    -1,    -1,    -1,
      -1,   257,    -1,   178,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    61,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3218,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   252,    -1,    -1,
      -1,    -1,   257,    -1,    -1,    -1,  3237,   178,    19,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,    -1,    -1,
    3251,    -1,    -1,  3254,    -1,    -1,    -1,   252,   334,    -1,
      -1,    -1,   257,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,   387,    19,    -1,    -1,   178,   257,    -1,    -1,    -1,
      -1,   102,    -1,    -1,    -1,    -1,    -1,   322,    -1,   110,
      -1,    -1,    -1,    -1,    -1,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,    -1,    -1,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,   334,   257,    -1,    -1,   178,    -1,    -1,
      -1,    -1,    -1,   110,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   387,   183,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   178,    -1,    -1,    -1,    -1,   257,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   360,   361,   362,
     363,   364,   365,   366,   367,   368,   369,   370,   371,   372,
     373,   374,   375,   376,   377,   378,   379,   380,   381,   382,
     383,   384,   385,   386,   387,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     257,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   377,   378,
     379,   380,   381,   382,   383,   384,   385,   386,   387,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   387,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,   387,   388,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
     387,    44,    -1,    -1,    47,    -1,    -1,    50,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    64,    -1,    -1,    -1,    -1,    -1,    70,    71,    -1,
      -1,    -1,    75,    76,    77,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    -1,    -1,    -1,    -1,    -1,    -1,    92,
      -1,    94,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   104,   105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   140,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     153,    -1,    -1,    -1,    -1,    -1,   159,    -1,    -1,    -1,
     163,    -1,    -1,    -1,   167,   168,    -1,    -1,    -1,    -1,
     173,   174,    -1,    -1,   177,    -1,    -1,    -1,    -1,    -1,
     183,    -1,    -1,    -1,    -1,    -1,   189,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   200,    -1,    -1,
      -1,    -1,   205,   206,   207,    -1,    -1,   210,   211,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     223,    -1,    -1,    -1,   227,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   249,    -1,   251,   252,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   264,    -1,   266,    -1,    44,    -1,    -1,    47,    -1,
     273,    50,    -1,    -1,   277,    -1,    -1,    -1,   281,    -1,
     283,   284,    -1,   286,    -1,    -1,    -1,    -1,   291,    -1,
      -1,    -1,    71,    -1,    -1,    -1,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,   307,    -1,    85,    -1,    87,    -1,
     313,    -1,    -1,    92,    -1,    94,    95,    96,    -1,    -1,
      -1,    -1,    -1,   102,    -1,   104,    -1,    -1,    -1,   332,
      -1,   334,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   347,    -1,   349,    -1,    -1,    -1,
      -1,    -1,    -1,   356,    -1,    -1,   359,   360,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,    -1,    -1,    -1,    -1,    -1,    -1,   390,    -1,   168,
      -1,   170,   171,    -1,   173,   174,   399,    -1,   177,    -1,
      -1,    -1,   181,    -1,   183,    -1,    -1,    -1,    -1,    -1,
     189,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   210,   211,    -1,    -1,    -1,   215,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   223,    -1,    -1,    -1,   227,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     249,    -1,   251,    -1,    -1,    -1,    -1,    -1,    -1,   258,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   284,    -1,   286,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   313,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   332,    -1,   334,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   344,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   352,    -1,    -1,    -1,    -1,    -1,   358,
      -1,   360,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     399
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
     226,     4,   187,   360,   505,   226,   417,     4,   147,   340,
     508,     5,     5,   478,     4,   226,   149,   285,   410,   407,
       4,   512,   512,   512,   512,     4,     5,    20,    65,    72,
     101,   125,   144,   161,   168,   176,   239,   263,   268,   270,
     298,   299,   307,   329,   389,   574,     4,   226,     4,     4,
       4,   419,   216,   216,    72,   522,    72,   523,    72,   524,
      18,   234,   323,   520,   261,   525,   407,     5,   479,   262,
     527,   418,   424,     5,   417,   417,   417,   417,     4,     4,
       4,   409,     4,     4,   226,   407,   421,     5,   407,   409,
       4,    13,    14,    66,   218,   219,   304,   315,   316,   353,
      95,    95,    95,     5,   418,     5,     5,    13,    14,    66,
     218,   219,   304,   315,   316,   320,   353,    95,    95,   178,
      95,   178,   178,   183,   418,   547,   552,    95,   178,     5,
     545,     4,     4,    13,    66,   218,   304,   315,   353,     5,
     418,     5,    13,   178,   211,   429,   418,     5,     5,   418,
       4,   407,   418,    20,    21,    22,    53,    54,    57,    60,
      68,    72,    82,    83,    90,    91,   101,   108,   116,   120,
     121,   124,   144,   168,   197,   225,   261,   263,   269,   270,
     286,   287,   298,   299,   329,   331,   346,   348,   355,   389,
      72,    88,    97,   108,   144,   168,   225,   270,   299,   346,
     348,   321,     4,    32,   182,   248,   275,   567,     5,    69,
     115,   272,   289,   290,   392,   393,   573,   108,   565,     4,
      16,   299,   571,    43,   122,   222,   572,     4,     5,    16,
     243,   341,   407,   299,   573,   581,   139,   573,   582,    38,
      43,   122,   148,   222,   340,   407,   583,   417,   409,   100,
     108,   116,   134,   141,   168,   179,   225,   233,   286,   299,
     317,   586,    43,   122,   222,     5,   299,   330,   590,    16,
     136,   191,   243,   341,   591,   331,   409,   592,     5,   108,
     116,   349,    16,    16,     4,     5,   202,   420,   407,   409,
     407,   407,   407,   407,   407,   407,   407,   424,   407,   407,
     416,   407,     4,   424,     4,    43,   122,   222,   305,   611,
      43,   122,   222,   305,   612,     4,   106,     5,     5,    95,
      95,    95,     4,     5,     5,    95,     5,    95,   178,    95,
     178,   626,    66,   133,   178,   315,   630,    66,   133,   315,
     641,    95,   178,    66,   133,   315,   628,     4,    66,   133,
     315,   627,     5,     5,     4,     5,     5,     4,     4,     5,
       5,     5,   407,   323,   409,   438,   407,   407,   407,   407,
     407,     4,   407,   647,   407,   407,   418,    70,     4,     4,
       5,     4,     4,     5,     4,   106,   301,   425,   407,   407,
      11,     5,    11,   407,   407,    11,     4,    11,     4,     4,
     407,   407,   407,   407,   407,     4,   407,     5,   407,    32,
     407,   458,     5,     4,     4,    16,     4,   409,     4,     4,
     424,     5,   417,     4,   424,   407,   407,   407,   417,   407,
     416,   407,   407,     5,     5,   407,   419,   407,     4,   417,
     407,   424,   424,   425,   425,   425,   424,   416,   407,   424,
     407,   410,   507,   187,     5,     4,   424,   178,   178,     4,
       5,     4,     4,   407,   502,    41,    41,   407,    20,    21,
      22,    53,    54,    57,    64,    68,    72,    82,    83,    90,
     101,   120,   121,   124,   144,   168,   197,   208,   261,   263,
     269,   270,   287,   299,   329,   331,   344,   355,   389,    72,
     144,   176,   270,   329,   321,    32,   182,   248,   275,   575,
     407,   239,   407,   576,    16,   407,   298,   586,   298,   239,
     407,   577,   331,   578,    16,   107,   410,   407,   323,   521,
     407,     5,   425,     4,     4,    61,   417,     4,     5,   538,
     407,     5,     5,     5,   429,   429,   186,   306,   427,     4,
       4,     5,     5,   542,   542,   542,     5,     5,   312,   312,
       5,     5,     5,    16,   180,   428,   428,   427,     4,     4,
     427,     5,     5,   546,     5,   553,     5,   554,   553,   554,
     183,   388,   418,   550,     5,   549,     5,   553,   554,     5,
      13,    14,    66,   218,   219,   304,   315,   316,   320,   353,
       4,     4,     5,     5,   429,   427,     4,     5,     5,     5,
       5,     5,    13,     5,     5,   424,    90,   170,   259,   260,
     274,   321,   433,     6,     7,   407,   412,   275,   275,   275,
     116,    43,    72,   108,   116,   122,   144,   168,   186,   225,
     270,   286,   299,   331,   346,   348,   349,   389,   566,   275,
       5,    27,   122,   188,   275,   327,    28,   155,   344,   116,
      22,    54,    57,    90,   121,   124,   263,   298,     4,    22,
      54,    57,    60,    90,   121,   124,   263,   298,   329,    43,
     275,   275,   116,     5,   243,    27,   122,   261,    38,   148,
     340,   407,   156,   302,   310,   261,   281,   417,   586,    43,
     145,   261,   327,   281,   243,     5,     5,   286,    27,   122,
     261,     4,     5,     5,   243,    38,   148,   340,   407,   586,
     243,    60,   409,     4,     4,   407,     5,   353,    22,    27,
      53,    54,    56,    57,    68,    82,    83,    90,    93,   111,
     120,   121,   124,   156,   197,   263,   269,   287,   298,   330,
     331,   355,   403,   568,     4,   407,   407,   407,   407,   407,
     573,   417,     5,     4,     5,   407,   407,   417,   407,   409,
     407,   407,   573,     5,     5,   407,   407,   409,     5,    16,
       5,     5,   407,   407,   407,   407,   416,   407,   407,     4,
     407,   407,   122,   407,   407,   122,     4,    45,    46,   195,
     196,   228,   435,   435,    66,   133,   315,   638,    66,   133,
     315,   635,    66,   133,   315,   632,   435,     5,    66,   133,
     315,   629,    66,   133,   315,   640,    66,   133,   315,   639,
      66,   133,   315,   637,    66,   133,   315,   636,     5,     5,
      66,   133,   315,   631,     4,     5,     5,     4,    66,   133,
     315,   634,    66,   133,   315,   633,     5,     5,     4,     5,
       5,     4,   435,   435,   435,   407,   407,   407,   407,   407,
       4,   417,   407,   424,   418,     5,     5,    11,   407,   417,
     419,   407,    11,   407,   407,   407,    64,   407,     4,   407,
     407,     4,   407,   407,     5,   407,     5,   407,   458,     5,
       5,    50,   313,   466,     5,   409,   409,   417,   424,     4,
     407,     4,     4,     4,   424,   417,   407,   407,   407,   407,
     424,   417,   425,   416,   407,     4,   425,   407,     4,   419,
       5,    24,    25,   106,   426,     4,   417,   407,   407,     4,
     407,     5,    90,   170,   259,   260,   274,   321,   417,   419,
     275,   275,   275,    21,   275,   417,   275,    27,   122,   188,
     275,   327,    28,   155,   344,    21,   275,   275,   275,    21,
     275,    27,   122,   192,   261,   192,   156,   302,   310,   261,
     192,   261,   336,   586,   145,   192,   261,   327,     4,   286,
      27,   122,   192,   261,   586,   239,    16,   400,   407,   407,
     407,   407,   407,   407,   226,     4,   407,   407,    20,   271,
     530,     4,     4,   407,   429,   429,   429,     4,   429,   429,
     429,    13,    14,    66,   218,   219,   304,   315,   316,   353,
     429,     5,   428,   429,   429,   429,   429,   429,     4,   429,
     429,     4,   428,    13,    14,    66,   218,   219,   304,   315,
     316,   353,     5,    13,    14,    66,   218,   219,   304,   315,
     316,   320,   353,    13,    14,    66,   218,   219,   304,   315,
     316,   353,     5,   548,     5,   551,     5,     5,    13,    14,
      66,   218,   219,   304,   315,   316,   320,   353,     5,    13,
      14,    66,   218,   219,   304,   315,   316,   320,   353,   312,
       5,     5,     5,   428,   428,   427,     4,     4,   427,     5,
       4,     4,   429,   429,     4,   429,   429,     5,   429,    13,
       5,   429,     5,     5,   409,   417,   419,     5,   407,   407,
       5,   407,     5,   412,   116,   225,   286,   116,   225,   286,
       5,   407,   409,     4,    27,    40,    53,    67,    68,   233,
     244,   245,   246,   247,   339,   430,     5,   407,   417,   409,
     409,     5,     5,   412,   275,   275,    21,   275,    21,   275,
     275,    21,   275,   357,   357,     4,     4,     4,     4,   566,
       4,     4,     4,   357,   357,     4,     5,     4,   407,     5,
     407,     5,   412,   409,   430,   417,   417,   407,     5,    27,
      53,    56,    68,    93,   111,   156,   403,   431,     4,   417,
     407,   424,   409,     5,   417,   417,   407,   409,   409,   430,
     417,   417,   407,   409,     5,   407,     5,   407,   261,   261,
     407,   407,   261,   407,   261,   407,   407,     4,   569,   407,
     261,   261,   407,   407,   407,   261,   407,    61,   407,   407,
     407,    61,   407,     5,   353,   407,   570,   407,   407,   261,
     407,   407,   407,   407,   417,   424,     5,     4,     4,   407,
     407,   424,   407,   407,   407,   417,   573,   407,   407,     5,
       4,   407,   407,   407,   407,     5,     5,     4,     5,     5,
       4,     5,     5,     4,   435,     5,     5,     4,     5,     5,
       4,     5,     5,     4,     5,     5,     4,     5,     5,     4,
       4,     4,     5,     5,     4,     4,     5,     5,     4,     5,
       5,     4,   407,   407,   407,   407,   424,   407,   417,   419,
     407,   424,   407,   407,   407,   407,   407,     5,   407,   407,
     407,     4,   407,   407,     5,   407,     5,   407,   458,     4,
       4,     4,   417,     4,   424,     4,   407,   424,   154,   203,
     422,   407,   422,   425,   424,   417,   407,   407,     4,   407,
     417,   417,   407,   410,     5,     5,     5,     5,     5,   102,
     417,   424,   417,   417,   417,   417,   419,   417,   424,   417,
     417,   417,   419,   417,   417,   417,   417,   419,   417,   417,
     417,   407,   417,   417,   417,   417,   417,   417,   417,   417,
     102,   407,   407,     4,   407,     5,   407,   429,     5,     5,
       5,   427,     4,     4,     5,     5,   429,   428,     4,   429,
       5,     5,     5,   428,   428,   427,     4,     4,     5,   312,
       5,     5,     5,   428,   428,   427,     4,     4,   427,     5,
       5,     5,     5,   428,   428,   427,     4,     4,     5,    13,
      14,    66,   218,   219,   304,   315,   316,   353,    13,    14,
      66,   218,   219,   304,   315,   316,   353,    13,    14,    66,
     218,   219,   304,   315,   316,   353,   312,     5,     5,     5,
     428,   428,   427,     4,     4,   427,     5,   312,     5,     5,
       5,   428,   428,   427,     4,     4,   427,     5,   428,     4,
       4,   428,     4,     4,   429,     5,   429,     5,     5,   424,
     417,   407,   407,   417,   407,     5,   412,     5,   417,   409,
     430,     5,   417,   424,     5,   412,   407,   407,   407,   407,
     407,   407,   407,   407,   407,     4,     4,     5,     4,     4,
     407,   417,   407,     5,   412,   409,   430,   424,   424,   424,
     407,   416,   424,   424,   407,   424,   424,   407,   407,   407,
     407,   407,   407,   407,   407,   407,   407,   579,   587,   407,
     407,   407,   407,   407,   407,   407,   407,   353,   407,   407,
     407,   353,   407,   407,   417,     5,   407,   407,   407,   407,
       4,     4,   424,   425,     5,     5,   416,   407,     4,   424,
     417,     4,   435,   435,   435,   435,   435,   435,   435,   435,
     435,   412,   407,   407,   407,   424,   407,   416,   407,   407,
      11,     5,     5,   407,   407,   407,   407,     5,   407,     4,
     407,     4,     4,     4,   424,     4,     4,   417,   407,   407,
     425,   426,   407,     5,   407,   417,   419,     5,     5,     5,
       5,     5,   417,   424,   426,   426,   426,   424,   426,   425,
     426,   426,   424,   426,   426,   426,   424,   426,   426,   424,
     417,   424,   426,   424,   426,   426,   424,   426,   424,   417,
       4,   417,   419,     5,   407,     4,   429,   429,   428,     4,
     428,   428,     4,     4,   428,     4,   428,     5,     5,     5,
     428,   428,   427,     4,     4,     5,     5,     5,     5,   428,
     428,   427,     4,     4,     5,     5,     5,     5,   428,   428,
     427,     4,     4,     5,   428,   429,   429,   429,   429,   429,
       4,   429,   429,     4,   428,   428,   429,   429,   429,   429,
     429,     4,   429,   429,     4,   428,   428,     4,     4,     4,
     429,   429,   418,   426,     4,   417,   426,   407,   417,     4,
     426,   426,   417,     4,   407,   407,   407,   407,   407,   407,
     407,   407,   407,   407,   407,   417,   426,   407,   417,     4,
     416,   416,   425,   417,   416,   416,   417,   417,   416,   416,
     407,   407,   407,   407,   407,   407,   412,   407,   407,   407,
      60,    72,   101,   144,   329,   331,   389,   584,   585,   586,
     598,   599,   412,   407,   407,   407,   407,   412,   407,   407,
       5,   407,   407,   407,     5,   407,   407,   424,   407,   353,
     411,   412,   407,   407,   425,   409,   417,   417,   425,   424,
       4,   407,   416,   407,    64,   407,     5,     5,     4,     4,
     407,   407,     4,   407,     4,     4,     4,   422,   426,     5,
     424,     4,     5,     4,     5,   417,     5,   424,   425,   426,
     425,   425,   425,   425,   424,     5,   424,     4,   407,   429,
     428,   428,     4,   428,   429,   429,   429,   429,   429,     4,
     429,   429,   428,   429,   429,   429,   429,   429,     4,   429,
     429,   428,   429,   429,   429,   429,   429,     4,   429,   429,
     428,   429,   428,     4,   429,   429,   428,     4,   429,   428,
     424,   417,   426,     4,   424,   407,   424,   407,   407,   407,
     426,     4,   424,   407,   416,     5,   353,   426,   407,   416,
     426,   426,   417,   407,     4,   432,   432,   407,   407,   432,
     412,   432,   587,   417,   404,   404,   404,   404,   404,   404,
     404,   585,   404,   412,   432,   432,   407,   407,   412,     4,
       5,   407,   587,   407,   407,   407,   587,   407,   416,   407,
       5,   587,   407,   432,   409,   588,   589,   424,   424,   409,
     425,     4,     5,   407,     5,     4,     4,     4,     4,     4,
       4,     4,     4,   407,     4,    34,   212,   325,   474,   417,
       5,    34,   212,   325,   434,   417,     4,   474,   407,   428,
     428,   429,   428,   429,   428,   429,   429,   428,   429,   428,
     407,   426,   417,   417,   407,   417,   407,   417,   417,   407,
       5,   417,   426,     4,   587,   587,   411,   407,   587,     4,
     587,   424,   566,     5,     4,     5,     5,     5,     4,   409,
       4,   587,   587,   411,   407,     4,     5,   587,   587,   587,
     407,   417,   587,   587,   587,   588,   595,   596,   586,   593,
     594,   409,     4,     5,     5,     4,     4,     4,   215,   351,
     397,   407,   464,   474,     4,   417,   474,     4,   429,   429,
     429,   429,   429,   418,   426,   426,   407,   426,     4,   426,
     426,   407,   426,   407,   587,   587,     4,   407,   587,     5,
       4,   407,   587,     4,   407,   587,   587,   424,   595,   597,
     598,   404,   594,     5,     5,   407,   465,   407,   465,   424,
     426,     4,   417,   419,     4,   412,   411,   407,     5,   407,
     411,   407,   417,   598,   409,     5,     5,   407,   407,   407,
     407,   434,     5,   417,   419,   424,   417,   419,   587,   407,
       4,   587,   407,   426,     5,     5,   407,     5,   407,   424,
     424,     4,   587,     4,     5,     5,     5,   411,   411,   587,
     587,   587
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
#line 1405 "frame/parser.Y"
    {fr->getFitsDepthCmd(2);;}
    break;

  case 556:
#line 1406 "frame/parser.Y"
    {fr->getFitsDepthCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 557:
#line 1410 "frame/parser.Y"
    {fr->getFitsFileNameCmd((Base::FileNameType)(yyvsp[(1) - (1)].integer));;}
    break;

  case 558:
#line 1412 "frame/parser.Y"
    {fr->getFitsFileNameCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)), (Coord::InternalSystem)(yyvsp[(2) - (4)].integer),
	    (Base::FileNameType)(yyvsp[(1) - (4)].integer));;}
    break;

  case 559:
#line 1415 "frame/parser.Y"
    {fr->getFitsFileNameCmd((yyvsp[(2) - (2)].integer), (Base::FileNameType)(yyvsp[(1) - (2)].integer));;}
    break;

  case 560:
#line 1418 "frame/parser.Y"
    {fr->getFitsSliceCmd(2);;}
    break;

  case 561:
#line 1419 "frame/parser.Y"
    {fr->getFitsSliceCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 562:
#line 1421 "frame/parser.Y"
    {fr->getFitsSliceFromImageCmd((Coord::CoordSystem)(yyvsp[(3) - (3)].integer));;}
    break;

  case 563:
#line 1423 "frame/parser.Y"
    {fr->getFitsSliceFromImageCmd((yyvsp[(3) - (4)].integer), (Coord::CoordSystem)(yyvsp[(4) - (4)].integer));;}
    break;

  case 564:
#line 1425 "frame/parser.Y"
    {fr->getFitsSliceToImageCmd((yyvsp[(3) - (4)].real), (Coord::CoordSystem)(yyvsp[(4) - (4)].integer));;}
    break;

  case 565:
#line 1428 "frame/parser.Y"
    {fr->getGridCmd();;}
    break;

  case 566:
#line 1429 "frame/parser.Y"
    {fr->getGridOptionCmd();;}
    break;

  case 567:
#line 1430 "frame/parser.Y"
    {fr->getGridVarsCmd();;}
    break;

  case 568:
#line 1433 "frame/parser.Y"
    {fr->getLayerCountCmd();;}
    break;

  case 569:
#line 1434 "frame/parser.Y"
    {fr->getLayerNoCmd();;}
    break;

  case 570:
#line 1435 "frame/parser.Y"
    {fr->getLayerColorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 571:
#line 1436 "frame/parser.Y"
    {fr->getLayerBlendCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 572:
#line 1437 "frame/parser.Y"
    {fr->getLayerTransparencyCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 573:
#line 1438 "frame/parser.Y"
    {fr->getLayerViewCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 574:
#line 1441 "frame/parser.Y"
    {fr->getMaskColorCmd();;}
    break;

  case 575:
#line 1442 "frame/parser.Y"
    {fr->getMaskMarkCmd();;}
    break;

  case 576:
#line 1443 "frame/parser.Y"
    {fr->getMaskRangeCmd();;}
    break;

  case 577:
#line 1444 "frame/parser.Y"
    {fr->getMaskSystemCmd();;}
    break;

  case 578:
#line 1445 "frame/parser.Y"
    {fr->getMaskTransparencyCmd();;}
    break;

  case 579:
#line 1446 "frame/parser.Y"
    {fr->getMaskCountCmd();;}
    break;

  case 580:
#line 1447 "frame/parser.Y"
    {fr->getMaskBlendCmd();;}
    break;

  case 581:
#line 1449 "frame/parser.Y"
    {fr->getMaskColorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 582:
#line 1450 "frame/parser.Y"
    {fr->getMaskMarkCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 583:
#line 1451 "frame/parser.Y"
    {fr->getMaskRangeCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 584:
#line 1452 "frame/parser.Y"
    {fr->getMaskViewCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 585:
#line 1454 "frame/parser.Y"
    {fr->getMaskFileNameCmd((yyvsp[(4) - (4)].integer), (Base::FileNameType)(yyvsp[(3) - (4)].integer));;}
    break;

  case 586:
#line 1457 "frame/parser.Y"
    {(yyval.integer) = 0;;}
    break;

  case 587:
#line 1458 "frame/parser.Y"
    {(yyval.integer) = (yyvsp[(1) - (1)].integer);;}
    break;

  case 588:
#line 1461 "frame/parser.Y"
    {fr->getPanPreserveCmd();;}
    break;

  case 589:
#line 1464 "frame/parser.Y"
    {fr->getRGBChannelCmd();;}
    break;

  case 590:
#line 1465 "frame/parser.Y"
    {fr->getRGBSystemCmd();;}
    break;

  case 591:
#line 1466 "frame/parser.Y"
    {fr->getRGBViewCmd();;}
    break;

  case 592:
#line 1469 "frame/parser.Y"
    {fr->getMultiColorSystemCmd();;}
    break;

  case 593:
#line 1472 "frame/parser.Y"
    {fr->getHLSChannelCmd();;}
    break;

  case 594:
#line 1473 "frame/parser.Y"
    {fr->getHLSSystemCmd();;}
    break;

  case 595:
#line 1474 "frame/parser.Y"
    {fr->getHLSViewCmd();;}
    break;

  case 596:
#line 1477 "frame/parser.Y"
    {fr->getHSVChannelCmd();;}
    break;

  case 597:
#line 1478 "frame/parser.Y"
    {fr->getHSVSystemCmd();;}
    break;

  case 598:
#line 1479 "frame/parser.Y"
    {fr->getHSVViewCmd();;}
    break;

  case 599:
#line 1482 "frame/parser.Y"
    {fr->getSmoothFunctionCmd();;}
    break;

  case 600:
#line 1483 "frame/parser.Y"
    {fr->getSmoothRadiusCmd();;}
    break;

  case 601:
#line 1484 "frame/parser.Y"
    {fr->getSmoothRadiusMinorCmd();;}
    break;

  case 602:
#line 1485 "frame/parser.Y"
    {fr->getSmoothSigmaCmd();;}
    break;

  case 603:
#line 1486 "frame/parser.Y"
    {fr->getSmoothSigmaMinorCmd();;}
    break;

  case 604:
#line 1487 "frame/parser.Y"
    {fr->getSmoothAngleCmd();;}
    break;

  case 609:
#line 1494 "frame/parser.Y"
    {fr->get3dRenderMethodCmd();;}
    break;

  case 610:
#line 1495 "frame/parser.Y"
    {fr->get3dRenderBackgroundCmd();;}
    break;

  case 612:
#line 1497 "frame/parser.Y"
    {fr->get3dScaleCmd();;}
    break;

  case 613:
#line 1500 "frame/parser.Y"
    {fr->get3dShadeCmd();;}
    break;

  case 614:
#line 1501 "frame/parser.Y"
    {fr->get3dShadeAmbientCmd();;}
    break;

  case 615:
#line 1502 "frame/parser.Y"
    {fr->get3dShadeStrengthCmd();;}
    break;

  case 617:
#line 1506 "frame/parser.Y"
    {fr->get3dShadeNormalCmd();;}
    break;

  case 618:
#line 1507 "frame/parser.Y"
    {fr->get3dShadeNormalStrengthCmd();;}
    break;

  case 619:
#line 1510 "frame/parser.Y"
    {fr->get3dBorderCmd();;}
    break;

  case 620:
#line 1511 "frame/parser.Y"
    {fr->get3dBorderColorCmd();;}
    break;

  case 621:
#line 1514 "frame/parser.Y"
    {fr->get3dCompassCmd();;}
    break;

  case 622:
#line 1515 "frame/parser.Y"
    {fr->get3dCompassColorCmd();;}
    break;

  case 623:
#line 1518 "frame/parser.Y"
    {fr->get3dHighliteCmd();;}
    break;

  case 624:
#line 1519 "frame/parser.Y"
    {fr->get3dHighliteColorCmd();;}
    break;

  case 625:
#line 1522 "frame/parser.Y"
    {fr->get3dViewCmd();;}
    break;

  case 626:
#line 1523 "frame/parser.Y"
    {fr->get3dViewPointCmd();;}
    break;

  case 627:
#line 1526 "frame/parser.Y"
    {fr->getWCSCmd();;}
    break;

  case 629:
#line 1528 "frame/parser.Y"
    {fr->getWCSMosaicCmd();;}
    break;

  case 630:
#line 1529 "frame/parser.Y"
    {fr->getWCSNameCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 631:
#line 1532 "frame/parser.Y"
    {fr->getWCSAlignCmd();;}
    break;

  case 632:
#line 1533 "frame/parser.Y"
    {fr->getWCSAlignPointerCmd();;}
    break;

  case 634:
#line 1537 "frame/parser.Y"
    {fr->gridDeleteCmd();;}
    break;

  case 635:
#line 1541 "frame/parser.Y"
    {fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (6)].integer), (Coord::SkyFrame)(yyvsp[(2) - (6)].integer),
	    (Coord::SkyFormat)(yyvsp[(3) - (6)].integer), (Grid2d::GridType)(yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].str), (yyvsp[(6) - (6)].str));;}
    break;

  case 636:
#line 1544 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->gridCmd((Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (Coord::SkyFrame)(yyvsp[(2) - (5)].integer),
		      (Coord::SkyFormat)(yyvsp[(3) - (5)].integer), (Grid2d::GridType)(yyvsp[(4) - (5)].integer), (yyvsp[(5) - (5)].str), "");
	;}
    break;

  case 637:
#line 1551 "frame/parser.Y"
    {(yyval.integer)=Grid2d::ANALYSIS;;}
    break;

  case 638:
#line 1552 "frame/parser.Y"
    {(yyval.integer)=Grid2d::PUBLICATION;;}
    break;

  case 639:
#line 1555 "frame/parser.Y"
    {fr->hasAmplifierCmd();;}
    break;

  case 640:
#line 1556 "frame/parser.Y"
    {fr->hasBgColorCmd();;}
    break;

  case 643:
#line 1559 "frame/parser.Y"
    {fr->hasCropCmd();;}
    break;

  case 644:
#line 1560 "frame/parser.Y"
    {fr->hasDATAMINCmd();;}
    break;

  case 645:
#line 1561 "frame/parser.Y"
    {fr->hasDATASECCmd();;}
    break;

  case 646:
#line 1562 "frame/parser.Y"
    {fr->hasDetectorCmd();;}
    break;

  case 648:
#line 1564 "frame/parser.Y"
    {fr->hasGridCmd();;}
    break;

  case 649:
#line 1565 "frame/parser.Y"
    {fr->hasIISCmd();;}
    break;

  case 650:
#line 1566 "frame/parser.Y"
    {fr->hasIRAFMINCmd();;}
    break;

  case 652:
#line 1568 "frame/parser.Y"
    {fr->hasPhysicalCmd();;}
    break;

  case 653:
#line 1569 "frame/parser.Y"
    {fr->hasImageCmd();;}
    break;

  case 654:
#line 1570 "frame/parser.Y"
    {fr->hasSmoothCmd();;}
    break;

  case 655:
#line 1571 "frame/parser.Y"
    {fr->hasSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 657:
#line 1575 "frame/parser.Y"
    {fr->hasBinColCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 658:
#line 1578 "frame/parser.Y"
    {fr->hasContourCmd();;}
    break;

  case 659:
#line 1579 "frame/parser.Y"
    {fr->hasContourAuxCmd();;}
    break;

  case 660:
#line 1582 "frame/parser.Y"
    {fr->hasFitsCmd();;}
    break;

  case 661:
#line 1583 "frame/parser.Y"
    {fr->hasFitsBinCmd();;}
    break;

  case 662:
#line 1584 "frame/parser.Y"
    {fr->hasFitsCubeCmd();;}
    break;

  case 663:
#line 1585 "frame/parser.Y"
    {fr->hasFitsMosaicCmd();;}
    break;

  case 664:
#line 1588 "frame/parser.Y"
    {fr->hasMarkerHighlitedCmd();;}
    break;

  case 665:
#line 1589 "frame/parser.Y"
    {fr->hasMarkerSelectedCmd();;}
    break;

  case 666:
#line 1590 "frame/parser.Y"
    {fr->hasMarkerPasteCmd();;}
    break;

  case 667:
#line 1591 "frame/parser.Y"
    {fr->hasMarkerUndoCmd();;}
    break;

  case 668:
#line 1594 "frame/parser.Y"
    {fr->hasWCSCmd((Coord::CoordSystem)(yyvsp[(1) - (1)].integer));;}
    break;

  case 669:
#line 1595 "frame/parser.Y"
    {fr->hasWCSCelCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 670:
#line 1596 "frame/parser.Y"
    {fr->hasWCSEquCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 671:
#line 1597 "frame/parser.Y"
    {fr->hasWCSLinearCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 672:
#line 1598 "frame/parser.Y"
    {fr->hasWCSAltCmd();;}
    break;

  case 673:
#line 1599 "frame/parser.Y"
    {fr->hasWCSMosaicCmd();;}
    break;

  case 674:
#line 1600 "frame/parser.Y"
    {fr->hasWCS3DCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 675:
#line 1603 "frame/parser.Y"
    {fr->iisCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 676:
#line 1604 "frame/parser.Y"
    {fr->iisEraseCmd();;}
    break;

  case 677:
#line 1605 "frame/parser.Y"
    {fr->iisMessageCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 680:
#line 1609 "frame/parser.Y"
    {fr->iisSetCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 681:
#line 1610 "frame/parser.Y"
    {fr->iisUpdateCmd();;}
    break;

  case 682:
#line 1613 "frame/parser.Y"
    {fr->iisWCSCmd(Matrix((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real),(yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].real),(yyvsp[(7) - (10)].real)),Vector((yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].real)),(yyvsp[(10) - (10)].integer));;}
    break;

  case 683:
#line 1616 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (1)].str));;}
    break;

  case 684:
#line 1617 "frame/parser.Y"
    {fr->iisSetFileNameCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].integer));;}
    break;

  case 685:
#line 1621 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),Coord::CANVAS);;}
    break;

  case 686:
#line 1623 "frame/parser.Y"
    {fr->iisSetCursorCmd(Vector((yyvsp[(1) - (3)].integer),(yyvsp[(2) - (3)].integer)),(Coord::CoordSystem)(yyvsp[(3) - (3)].integer));;}
    break;

  case 687:
#line 1624 "frame/parser.Y"
    {fr->iisCursorModeCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 695:
#line 1637 "frame/parser.Y"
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

  case 696:
#line 1649 "frame/parser.Y"
    {
	  if (!strcmp((yyvsp[(1) - (3)].str),"hips"))
	    fr->loadHiPSCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));
	  else {
	    fr->error("load: unknown type (array, envi, fits, hips, incr, nrrd, photo)");
	    YYERROR;
	  }
	;}
    break;

  case 699:
#line 1662 "frame/parser.Y"
    {fr->loadArrAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 700:
#line 1664 "frame/parser.Y"
    {fr->loadArrAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 701:
#line 1666 "frame/parser.Y"
    {fr->loadArrChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 702:
#line 1667 "frame/parser.Y"
    {fr->loadArrMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 703:
#line 1669 "frame/parser.Y"
    {fr->loadArrMMapIncrCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 704:
#line 1671 "frame/parser.Y"
    {fr->loadArrShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 705:
#line 1673 "frame/parser.Y"
    {fr->loadArrSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 706:
#line 1675 "frame/parser.Y"
    {fr->loadArrSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 707:
#line 1677 "frame/parser.Y"
    {fr->loadArrVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 711:
#line 1683 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 712:
#line 1684 "frame/parser.Y"
    {fr->loadRGBArrayCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 713:
#line 1685 "frame/parser.Y"
    {fr->loadRGBArrayCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 714:
#line 1686 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 715:
#line 1687 "frame/parser.Y"
    {fr->loadRGBArrayCubeMMapIncrCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 716:
#line 1689 "frame/parser.Y"
    {fr->loadRGBArrayCubeShareCmd((Base::ShmType)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 717:
#line 1690 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 718:
#line 1691 "frame/parser.Y"
    {fr->loadRGBArrayCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 719:
#line 1692 "frame/parser.Y"
    {fr->loadRGBArrayCubeVarCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 720:
#line 1695 "frame/parser.Y"
    {fr->loadENVISMMapCmd((yyvsp[(1) - (3)].str),(yyvsp[(2) - (3)].str));;}
    break;

  case 721:
#line 1699 "frame/parser.Y"
    {fr->loadFitsAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 722:
#line 1701 "frame/parser.Y"
    {fr->loadFitsAllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 723:
#line 1703 "frame/parser.Y"
    {fr->loadFitsChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 724:
#line 1705 "frame/parser.Y"
    {fr->loadFitsMMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 725:
#line 1707 "frame/parser.Y"
    {fr->loadFitsSMMapCmd((yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 726:
#line 1709 "frame/parser.Y"
    {fr->loadFitsMMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 727:
#line 1711 "frame/parser.Y"
    {fr->loadFitsShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 728:
#line 1713 "frame/parser.Y"
    {fr->loadFitsSShareCmd((Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str),
	  (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 729:
#line 1716 "frame/parser.Y"
    {fr->loadFitsSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 730:
#line 1718 "frame/parser.Y"
    {fr->loadFitsSocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 731:
#line 1720 "frame/parser.Y"
    {fr->loadFitsVarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 741:
#line 1732 "frame/parser.Y"
    {fr->loadSliceAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 742:
#line 1733 "frame/parser.Y"
    {fr->loadSliceAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 743:
#line 1734 "frame/parser.Y"
    {fr->loadSliceChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 744:
#line 1735 "frame/parser.Y"
    {fr->loadSliceMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 745:
#line 1736 "frame/parser.Y"
    {fr->loadSliceSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 746:
#line 1737 "frame/parser.Y"
    {fr->loadSliceMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 747:
#line 1739 "frame/parser.Y"
    {fr->loadSliceShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 748:
#line 1741 "frame/parser.Y"
    {fr->loadSliceSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 749:
#line 1742 "frame/parser.Y"
    {fr->loadSliceSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 750:
#line 1743 "frame/parser.Y"
    {fr->loadSliceSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 751:
#line 1744 "frame/parser.Y"
    {fr->loadSliceVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 752:
#line 1747 "frame/parser.Y"
    {fr->loadExtCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 753:
#line 1748 "frame/parser.Y"
    {fr->loadExtCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 754:
#line 1749 "frame/parser.Y"
    {fr->loadExtCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 755:
#line 1750 "frame/parser.Y"
    {fr->loadExtCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 756:
#line 1751 "frame/parser.Y"
    {fr->loadExtCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 757:
#line 1753 "frame/parser.Y"
    {fr->loadExtCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 758:
#line 1754 "frame/parser.Y"
    {fr->loadExtCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 759:
#line 1755 "frame/parser.Y"
    {fr->loadExtCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 760:
#line 1756 "frame/parser.Y"
    {fr->loadExtCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 766:
#line 1767 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 767:
#line 1770 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 768:
#line 1773 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str),(Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 769:
#line 1776 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 770:
#line 1779 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 771:
#line 1782 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 772:
#line 1785 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 773:
#line 1788 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 774:
#line 1791 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 775:
#line 1796 "frame/parser.Y"
    {fr->loadMosaicAllocCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 776:
#line 1799 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 777:
#line 1802 "frame/parser.Y"
    {fr->loadMosaicChannelCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 778:
#line 1805 "frame/parser.Y"
    {fr->loadMosaicMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 779:
#line 1808 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 780:
#line 1811 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 781:
#line 1814 "frame/parser.Y"
    {fr->loadMosaicShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 782:
#line 1817 "frame/parser.Y"
    {fr->loadMosaicSShareCmd(Base::IRAF, Coord::WCS,
	    (Base::ShmType)(yyvsp[(3) - (7)].integer), (yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(1) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 783:
#line 1820 "frame/parser.Y"
    {fr->loadMosaicSocketCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 784:
#line 1823 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 785:
#line 1826 "frame/parser.Y"
    {fr->loadMosaicVarCmd(Base::IRAF, Coord::WCS,
	    (yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 786:
#line 1831 "frame/parser.Y"
    {fr->loadMosaicImageAllocCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 787:
#line 1834 "frame/parser.Y"
    {fr->loadMosaicImageAllocGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 788:
#line 1837 "frame/parser.Y"
    {fr->loadMosaicImageChannelCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 789:
#line 1840 "frame/parser.Y"
    {fr->loadMosaicImageMMapCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 790:
#line 1843 "frame/parser.Y"
    {fr->loadMosaicImageMMapIncrCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 791:
#line 1846 "frame/parser.Y"
    {fr->loadMosaicImageShareCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 792:
#line 1849 "frame/parser.Y"
    {fr->loadMosaicImageSocketCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 793:
#line 1852 "frame/parser.Y"
    {fr->loadMosaicImageSocketGZCmd(Base::WCSMOSAIC,
	    (Coord::CoordSystem)(yyvsp[(1) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 794:
#line 1855 "frame/parser.Y"
    {fr->loadMosaicImageVarCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 795:
#line 1860 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 796:
#line 1862 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2AllocGZCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 797:
#line 1864 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2ChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 798:
#line 1866 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 799:
#line 1868 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2MMapIncrCmd((yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 800:
#line 1870 "frame/parser.Y"
    {
	  fr->loadMosaicImageWFPC2ShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(1) - (6)].str),
					   (Base::LayerType)(yyvsp[(6) - (6)].integer));
        ;}
    break;

  case 801:
#line 1875 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 802:
#line 1877 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2SocketGZCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 803:
#line 1879 "frame/parser.Y"
    {fr->loadMosaicImageWFPC2VarCmd((yyvsp[(3) - (5)].str), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 804:
#line 1883 "frame/parser.Y"
    {fr->loadMosaicAllocCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 805:
#line 1886 "frame/parser.Y"
    {fr->loadMosaicAllocGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 806:
#line 1889 "frame/parser.Y"
    {fr->loadMosaicChannelCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 807:
#line 1892 "frame/parser.Y"
    {fr->loadMosaicMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 808:
#line 1895 "frame/parser.Y"
    {fr->loadMosaicSMMapCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(2) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 809:
#line 1898 "frame/parser.Y"
    {fr->loadMosaicMMapIncrCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 810:
#line 1901 "frame/parser.Y"
    {fr->loadMosaicShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (7)].integer),
	    (Base::ShmType)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), (yyvsp[(2) - (7)].str), (Base::LayerType)(yyvsp[(7) - (7)].integer));;}
    break;

  case 811:
#line 1904 "frame/parser.Y"
    {fr->loadMosaicSShareCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (8)].integer),
	    (Base::ShmType)(yyvsp[(4) - (8)].integer), (yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), (yyvsp[(2) - (8)].str), (Base::LayerType)(yyvsp[(8) - (8)].integer));;}
    break;

  case 812:
#line 1907 "frame/parser.Y"
    {fr->loadMosaicSocketCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 813:
#line 1910 "frame/parser.Y"
    {fr->loadMosaicSocketGZCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (5)].integer),
	    (yyvsp[(4) - (5)].integer), (yyvsp[(2) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 814:
#line 1913 "frame/parser.Y"
    {fr->loadMosaicVarCmd((Base::WCSMOSAIC), (Coord::CoordSystem)(yyvsp[(1) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(2) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 815:
#line 1917 "frame/parser.Y"
    {fr->loadRGBCubeAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 816:
#line 1918 "frame/parser.Y"
    {fr->loadRGBCubeAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 817:
#line 1919 "frame/parser.Y"
    {fr->loadRGBCubeChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 818:
#line 1920 "frame/parser.Y"
    {fr->loadRGBCubeMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 819:
#line 1921 "frame/parser.Y"
    {fr->loadRGBCubeSMMapCmd((yyvsp[(1) - (4)].str), (yyvsp[(2) - (4)].str));;}
    break;

  case 820:
#line 1922 "frame/parser.Y"
    {fr->loadRGBCubeMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 821:
#line 1924 "frame/parser.Y"
    {fr->loadRGBCubeShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 822:
#line 1926 "frame/parser.Y"
    {fr->loadRGBCubeSShareCmd((Base::ShmType)(yyvsp[(3) - (6)].integer), (yyvsp[(4) - (6)].integer), (yyvsp[(5) - (6)].integer), (yyvsp[(1) - (6)].str));;}
    break;

  case 823:
#line 1927 "frame/parser.Y"
    {fr->loadRGBCubeSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 824:
#line 1928 "frame/parser.Y"
    {fr->loadRGBCubeSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 825:
#line 1929 "frame/parser.Y"
    {fr->loadRGBCubeVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 826:
#line 1932 "frame/parser.Y"
    {fr->loadRGBImageAllocCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 827:
#line 1933 "frame/parser.Y"
    {fr->loadRGBImageAllocGZCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 828:
#line 1934 "frame/parser.Y"
    {fr->loadRGBImageChannelCmd((yyvsp[(3) - (3)].str), (yyvsp[(1) - (3)].str));;}
    break;

  case 829:
#line 1935 "frame/parser.Y"
    {fr->loadRGBImageMMapCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 830:
#line 1936 "frame/parser.Y"
    {fr->loadRGBImageMMapIncrCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 831:
#line 1938 "frame/parser.Y"
    {fr->loadRGBImageShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str));;}
    break;

  case 832:
#line 1939 "frame/parser.Y"
    {fr->loadRGBImageSocketCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 833:
#line 1940 "frame/parser.Y"
    {fr->loadRGBImageSocketGZCmd((yyvsp[(3) - (3)].integer), (yyvsp[(1) - (3)].str));;}
    break;

  case 834:
#line 1941 "frame/parser.Y"
    {fr->loadRGBImageVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str));;}
    break;

  case 835:
#line 1945 "frame/parser.Y"
    {fr->loadNRRDAllocCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 836:
#line 1947 "frame/parser.Y"
    {fr->loadNRRDChannelCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 837:
#line 1948 "frame/parser.Y"
    {fr->loadNRRDMMapCmd((yyvsp[(1) - (3)].str), (Base::LayerType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 838:
#line 1950 "frame/parser.Y"
    {fr->loadNRRDShareCmd((Base::ShmType)(yyvsp[(3) - (5)].integer), (yyvsp[(4) - (5)].integer), (yyvsp[(1) - (5)].str), (Base::LayerType)(yyvsp[(5) - (5)].integer));;}
    break;

  case 839:
#line 1952 "frame/parser.Y"
    {fr->loadNRRDSocketCmd((yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 840:
#line 1954 "frame/parser.Y"
    {fr->loadNRRDVarCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 841:
#line 1961 "frame/parser.Y"
    {fr->loadAsdfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 842:
#line 1965 "frame/parser.Y"
    {fr->loadMosaicAsdfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 843:
#line 1973 "frame/parser.Y"
    {fr->loadXisfCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 844:
#line 1976 "frame/parser.Y"
    {fr->loadMosaicXisfCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(4) - (6)].str), (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 845:
#line 1980 "frame/parser.Y"
    {fr->loadPhotoCmd((yyvsp[(1) - (2)].str),(yyvsp[(2) - (2)].str));;}
    break;

  case 846:
#line 1981 "frame/parser.Y"
    {fr->loadSlicePhotoCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 847:
#line 1984 "frame/parser.Y"
    {fr->loadMosaicPhotoCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (4)].integer),
	    (yyvsp[(3) - (4)].str), (yyvsp[(4) - (4)].str));;}
    break;

  case 848:
#line 1991 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(1) - (2)].str), (yyvsp[(1) - (2)].str), (Base::LayerType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 849:
#line 1993 "frame/parser.Y"
    {fr->loadTiffCmd((yyvsp[(3) - (4)].str), (yyvsp[(1) - (4)].str), (Base::LayerType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 850:
#line 1995 "frame/parser.Y"
    {fr->loadSliceTiffCmd((yyvsp[(4) - (5)].str), (yyvsp[(2) - (5)].str));;}
    break;

  case 851:
#line 1997 "frame/parser.Y"
    {fr->loadMosaicTiffCmd(Base::WCSMOSAIC, (Coord::CoordSystem)(yyvsp[(2) - (6)].integer),
	    (yyvsp[(5) - (6)].str), (yyvsp[(3) - (6)].str), (Base::LayerType)(yyvsp[(6) - (6)].integer));;}
    break;

  case 852:
#line 2001 "frame/parser.Y"
    {fr->loadIncrDataCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 853:
#line 2002 "frame/parser.Y"
    {fr->loadIncrMinMaxCmd((yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));;}
    break;

  case 854:
#line 2003 "frame/parser.Y"
    {fr->loadIncrEndCmd();;}
    break;

  case 855:
#line 2006 "frame/parser.Y"
    {;}
    break;

  case 856:
#line 2009 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 857:
#line 2010 "frame/parser.Y"
    {fr->magnifierGraphicsCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 858:
#line 2011 "frame/parser.Y"
    {fr->magnifierCursorCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 859:
#line 2012 "frame/parser.Y"
    {fr->magnifierColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 860:
#line 2013 "frame/parser.Y"
    {fr->magnifierCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 861:
#line 2014 "frame/parser.Y"
    {fr->updateMagnifierCmd(Vector((yyvsp[(2) - (3)].real), (yyvsp[(3) - (3)].real)));;}
    break;

  case 862:
#line 2015 "frame/parser.Y"
    {fr->magnifierZoomCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 863:
#line 2019 "frame/parser.Y"
    {
	  fr->matchCmd((yyvsp[(1) - (12)].str),(yyvsp[(2) - (12)].str),(Coord::CoordSystem)(yyvsp[(3) - (12)].integer),(Coord::SkyFrame)(yyvsp[(4) - (12)].integer),
		       (yyvsp[(5) - (12)].str),(yyvsp[(6) - (12)].str),(Coord::CoordSystem)(yyvsp[(7) - (12)].integer),(Coord::SkyFrame)(yyvsp[(8) - (12)].integer),
		       (yyvsp[(9) - (12)].real),(Coord::CoordSystem)(yyvsp[(10) - (12)].integer),(Coord::DistFormat)(yyvsp[(11) - (12)].integer),
		       (yyvsp[(12) - (12)].str));
	;}
    break;

  case 865:
#line 2027 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 866:
#line 2028 "frame/parser.Y"
    {fr->markerCopyCmd();;}
    break;

  case 867:
#line 2030 "frame/parser.Y"
    {fr->markerCommandCmd((Base::MarkerFormat)(yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 868:
#line 2032 "frame/parser.Y"
    {fr->markerCommandVarCmd((Base::MarkerFormat)(yyvsp[(2) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 869:
#line 2033 "frame/parser.Y"
    {fr->markerCompositeDeleteCmd();;}
    break;

  case 870:
#line 2034 "frame/parser.Y"
    {maperr =0;;}
    break;

  case 872:
#line 2035 "frame/parser.Y"
    {fr->markerCutCmd();;}
    break;

  case 875:
#line 2038 "frame/parser.Y"
    {fr->markerEpsilonCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 876:
#line 2039 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 877:
#line 2041 "frame/parser.Y"
    {fr->markerHighliteAllCmd();;}
    break;

  case 878:
#line 2043 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 879:
#line 2045 "frame/parser.Y"
    {fr->markerHighliteToggleCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 880:
#line 2048 "frame/parser.Y"
    {fr->markerAnalysisCmd((yyvsp[(1) - (4)].integer), (Marker::AnalysisTask)(yyvsp[(3) - (4)].integer), (yyvsp[(4) - (4)].integer));;}
    break;

  case 881:
#line 2050 "frame/parser.Y"
    {fr->regionStatsCallbackCmd((yyvsp[(4) - (4)].str));;}
    break;

  case 882:
#line 2052 "frame/parser.Y"
    {fr->regionStatsCallbackCmd(NULL);;}
    break;

  case 883:
#line 2054 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 884:
#line 2055 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].real));;}
    break;

  case 885:
#line 2057 "frame/parser.Y"
    {fr->markerAngleCmd((yyvsp[(1) - (5)].integer),(yyvsp[(3) - (5)].real),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 886:
#line 2060 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (8)].integer), (yyvsp[(4) - (8)].real), (yyvsp[(5) - (8)].real), (yyvsp[(6) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(7) - (8)].integer), (Coord::DistFormat)(yyvsp[(8) - (8)].integer));;}
    break;

  case 887:
#line 2063 "frame/parser.Y"
    {fr->markerAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 888:
#line 2067 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real), (yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 889:
#line 2070 "frame/parser.Y"
    {fr->markerBoxAnnulusRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 890:
#line 2073 "frame/parser.Y"
    {fr->markerBoxRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 891:
#line 2076 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 892:
#line 2080 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 893:
#line 2084 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 894:
#line 2089 "frame/parser.Y"
    {fr->markerBpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 895:
#line 2093 "frame/parser.Y"
    {fr->markerCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 896:
#line 2095 "frame/parser.Y"
    {fr->markerCircleRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real), (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 897:
#line 2096 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 898:
#line 2098 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 899:
#line 2100 "frame/parser.Y"
    {fr->markerCompassArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 900:
#line 2102 "frame/parser.Y"
    {fr->markerCompassLabelCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str));;}
    break;

  case 901:
#line 2104 "frame/parser.Y"
    {fr->markerCompassRadiusCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].real),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 902:
#line 2106 "frame/parser.Y"
    {fr->markerCompassSystemCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 903:
#line 2107 "frame/parser.Y"
    {fr->markerCompositeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 904:
#line 2108 "frame/parser.Y"
    {fr->markerCompositeAreaCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 905:
#line 2110 "frame/parser.Y"
    {fr->markerCompositeOperationCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 906:
#line 2112 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].real), (yyvsp[(5) - (9)].real), (yyvsp[(6) - (9)].integer), (yyvsp[(7) - (9)].real), (yyvsp[(8) - (9)].real), (yyvsp[(9) - (9)].integer));;}
    break;

  case 907:
#line 2114 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer), (yyvsp[(7) - (10)].real), (yyvsp[(8) - (10)].real), (yyvsp[(9) - (10)].integer));;}
    break;

  case 908:
#line 2117 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer), (yyvsp[(7) - (11)].real), (yyvsp[(8) - (11)].real), (yyvsp[(9) - (11)].integer),
	    (Coord::CoordSystem)(yyvsp[(10) - (11)].integer), (Coord::SkyFrame)(yyvsp[(11) - (11)].integer));;}
    break;

  case 909:
#line 2121 "frame/parser.Y"
    {fr->markerCpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str), (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 910:
#line 2125 "frame/parser.Y"
    {fr->markerAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 911:
#line 2127 "frame/parser.Y"
    {fr->markerBoxAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 912:
#line 2129 "frame/parser.Y"
    {fr->markerBpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 913:
#line 2131 "frame/parser.Y"
    {fr->markerBpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 914:
#line 2133 "frame/parser.Y"
    {fr->markerEllipseAnnulusCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 915:
#line 2135 "frame/parser.Y"
    {fr->markerEpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 916:
#line 2137 "frame/parser.Y"
    {fr->markerEpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 917:
#line 2139 "frame/parser.Y"
    {fr->markerCpandaCreateAnglesCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 918:
#line 2141 "frame/parser.Y"
    {fr->markerCpandaCreateRadiusCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 919:
#line 2143 "frame/parser.Y"
    {fr->markerPolygonCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 920:
#line 2145 "frame/parser.Y"
    {fr->markerSegmentCreateVertexCmd((yyvsp[(1) - (7)].integer),(yyvsp[(5) - (7)].integer),Vector((yyvsp[(6) - (7)].real),(yyvsp[(7) - (7)].real)));;}
    break;

  case 921:
#line 2147 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 922:
#line 2149 "frame/parser.Y"
    {fr->markerAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 923:
#line 2151 "frame/parser.Y"
    {fr->markerBoxAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 924:
#line 2152 "frame/parser.Y"
    {fr->markerBpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 925:
#line 2154 "frame/parser.Y"
    {fr->markerEllipseAnnulusDeleteRadiusCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 926:
#line 2156 "frame/parser.Y"
    {fr->markerDeleteCallBackCmd((yyvsp[(1) - (5)].integer),(CallBack::Type)(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].str));;}
    break;

  case 927:
#line 2157 "frame/parser.Y"
    {fr->markerEpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 928:
#line 2158 "frame/parser.Y"
    {fr->markerCpandaDeleteCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 929:
#line 2160 "frame/parser.Y"
    {fr->markerPolygonDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 930:
#line 2162 "frame/parser.Y"
    {fr->markerSegmentDeleteVertexCmd((yyvsp[(1) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 931:
#line 2163 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 932:
#line 2164 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 933:
#line 2165 "frame/parser.Y"
    {fr->markerDeleteTagCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 934:
#line 2167 "frame/parser.Y"
    {fr->markerEditBeginCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 935:
#line 2169 "frame/parser.Y"
    {fr->markerEllipseRadiusCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real), (yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 936:
#line 2173 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(5) - (9)].real)/(yyvsp[(4) - (9)].real)), (yyvsp[(7) - (9)].integer), (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 937:
#line 2176 "frame/parser.Y"
    {fr->markerEllipseAnnulusRadiusCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 938:
#line 2179 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (10)].integer), (yyvsp[(4) - (10)].real), (yyvsp[(5) - (10)].real), (yyvsp[(6) - (10)].integer),
	    Vector((yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real)), Vector((yyvsp[(9) - (10)].real),(yyvsp[(9) - (10)].real)*(yyvsp[(8) - (10)].real)/(yyvsp[(7) - (10)].real)), (yyvsp[(10) - (10)].integer));;}
    break;

  case 939:
#line 2183 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (11)].integer), (yyvsp[(4) - (11)].real), (yyvsp[(5) - (11)].real), (yyvsp[(6) - (11)].integer),
	    Vector((yyvsp[(7) - (11)].real),(yyvsp[(8) - (11)].real)), Vector((yyvsp[(9) - (11)].real),(yyvsp[(9) - (11)].real)*(yyvsp[(8) - (11)].real)/(yyvsp[(7) - (11)].real)), (yyvsp[(10) - (11)].integer));;}
    break;

  case 940:
#line 2187 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (12)].integer), (yyvsp[(4) - (12)].real), (yyvsp[(5) - (12)].real), (yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)), Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(8) - (12)].real)/(yyvsp[(7) - (12)].real)), (yyvsp[(10) - (12)].integer),
	    (Coord::CoordSystem)(yyvsp[(11) - (12)].integer), (Coord::SkyFrame)(yyvsp[(12) - (12)].integer));;}
    break;

  case 941:
#line 2192 "frame/parser.Y"
    {fr->markerEpandaEditCmd((yyvsp[(1) - (9)].integer), (yyvsp[(4) - (9)].str), (yyvsp[(5) - (9)].str),
	    (Coord::CoordSystem)(yyvsp[(6) - (9)].integer), (Coord::SkyFrame)(yyvsp[(7) - (9)].integer),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 942:
#line 2196 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 943:
#line 2197 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 944:
#line 2198 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 945:
#line 2200 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 946:
#line 2201 "frame/parser.Y"
    {fr->markerLineArrowCmd((yyvsp[(1) - (5)].integer),(yyvsp[(4) - (5)].integer),(yyvsp[(5) - (5)].integer));;}
    break;

  case 947:
#line 2203 "frame/parser.Y"
    {fr->markerLineCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 948:
#line 2207 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].integer), Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 949:
#line 2208 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 950:
#line 2209 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 951:
#line 2211 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].integer),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 952:
#line 2214 "frame/parser.Y"
    {fr->markerPolygonPointCmd((yyvsp[(1) - (7)].integer),(yyvsp[(7) - (7)].str),(Coord::CoordSystem)(yyvsp[(4) - (7)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),(Coord::SkyFormat)(yyvsp[(6) - (7)].integer));;}
    break;

  case 953:
#line 2217 "frame/parser.Y"
    {fr->markerPolygonPointVarCmd((yyvsp[(1) - (8)].integer),(yyvsp[(8) - (8)].str),(Coord::CoordSystem)(yyvsp[(4) - (8)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (8)].integer),(Coord::SkyFormat)(yyvsp[(6) - (8)].integer));;}
    break;

  case 954:
#line 2220 "frame/parser.Y"
    {fr->markerPolygonResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 955:
#line 2223 "frame/parser.Y"
    {fr->markerSegmentResetCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 956:
#line 2226 "frame/parser.Y"
    {fr->markerPointShapeCmd((yyvsp[(1) - (4)].integer),(Point::PointShape)(yyvsp[(4) - (4)].integer));;}
    break;

  case 957:
#line 2227 "frame/parser.Y"
    {fr->markerPointSizeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 958:
#line 2228 "frame/parser.Y"
    {fr->markerPointGlyphCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].str));;}
    break;

  case 959:
#line 2232 "frame/parser.Y"
    {fr->markerProjectionCmd((yyvsp[(1) - (9)].integer), Vector((yyvsp[(5) - (9)].vector)), Vector((yyvsp[(6) - (9)].vector)),
	    (Coord::CoordSystem)(yyvsp[(3) - (9)].integer), (Coord::SkyFrame)(yyvsp[(4) - (9)].integer), (yyvsp[(7) - (9)].real),
	    (Coord::CoordSystem)(yyvsp[(8) - (9)].integer), (Coord::DistFormat)(yyvsp[(9) - (9)].integer));;}
    break;

  case 960:
#line 2236 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 961:
#line 2238 "frame/parser.Y"
    {fr->markerRotateBeginCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 962:
#line 2239 "frame/parser.Y"
    {fr->markerRulerDistSpecCmd((yyvsp[(1) - (4)].integer), (yyvsp[(4) - (4)].str));;}
    break;

  case 963:
#line 2241 "frame/parser.Y"
    {fr->markerRulerPointCmd((yyvsp[(1) - (7)].integer), Vector((yyvsp[(6) - (7)].vector)), Vector((yyvsp[(7) - (7)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer));;}
    break;

  case 964:
#line 2244 "frame/parser.Y"
    {fr->markerRulerSystemCmd((yyvsp[(1) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Coord::DistFormat)(yyvsp[(7) - (7)].integer));;}
    break;

  case 965:
#line 2247 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 966:
#line 2248 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 967:
#line 2250 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 968:
#line 2251 "frame/parser.Y"
    {fr->markerTextCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 969:
#line 2252 "frame/parser.Y"
    {fr->markerTextRotateCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 970:
#line 2254 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 971:
#line 2255 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 972:
#line 2257 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 973:
#line 2258 "frame/parser.Y"
    {fr->markerVectorArrowCmd((yyvsp[(1) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 974:
#line 2261 "frame/parser.Y"
    {fr->markerVectorCmd((yyvsp[(1) - (10)].integer), Vector((yyvsp[(6) - (10)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (10)].integer), (Coord::SkyFrame)(yyvsp[(5) - (10)].integer),
	    (yyvsp[(9) - (10)].real), (Coord::CoordSystem)(yyvsp[(7) - (10)].integer), (Coord::DistFormat)(yyvsp[(8) - (10)].integer), (yyvsp[(10) - (10)].real));;}
    break;

  case 975:
#line 2264 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 976:
#line 2265 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 977:
#line 2267 "frame/parser.Y"
    {fr->markerKeyCmd();;}
    break;

  case 978:
#line 2268 "frame/parser.Y"
    {fr->markerKeyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 982:
#line 2273 "frame/parser.Y"
    {fr->markerPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 983:
#line 2274 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 984:
#line 2276 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(2) - (5)].integer),(yyvsp[(3) - (5)].integer),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 985:
#line 2278 "frame/parser.Y"
    {fr->markerRotateBeginCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 986:
#line 2280 "frame/parser.Y"
    {fr->markerRotateMotionCmd(Vector((yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real)),(yyvsp[(5) - (5)].integer));;}
    break;

  case 987:
#line 2281 "frame/parser.Y"
    {fr->markerRotateEndCmd();;}
    break;

  case 991:
#line 2287 "frame/parser.Y"
    {fr->markerColorCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 992:
#line 2288 "frame/parser.Y"
    {fr->markerCopyCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 993:
#line 2289 "frame/parser.Y"
    {fr->markerDeleteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 994:
#line 2290 "frame/parser.Y"
    {fr->markerCutCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 995:
#line 2291 "frame/parser.Y"
    {fr->markerFontCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].str));;}
    break;

  case 996:
#line 2292 "frame/parser.Y"
    {fr->markerHighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 997:
#line 2293 "frame/parser.Y"
    {fr->markerHighliteOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 998:
#line 2294 "frame/parser.Y"
    {fr->markerMoveCmd((yyvsp[(1) - (4)].str),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 999:
#line 2295 "frame/parser.Y"
    {fr->markerFrontCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1000:
#line 2296 "frame/parser.Y"
    {fr->markerBackCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1001:
#line 2298 "frame/parser.Y"
    {fr->markerMoveToCmd((yyvsp[(1) - (6)].str),Vector((yyvsp[(6) - (6)].vector)),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 1002:
#line 2300 "frame/parser.Y"
    {fr->markerPropertyCmd((yyvsp[(1) - (4)].str),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1003:
#line 2301 "frame/parser.Y"
    {fr->markerSelectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1004:
#line 2302 "frame/parser.Y"
    {fr->markerSelectOnlyCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1005:
#line 2303 "frame/parser.Y"
    {fr->markerUnhighliteCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1006:
#line 2304 "frame/parser.Y"
    {fr->markerUnselectCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1007:
#line 2306 "frame/parser.Y"
    {fr->markerTagEditCmd((yyvsp[(3) - (4)].str),(yyvsp[(4) - (4)].str));;}
    break;

  case 1008:
#line 2307 "frame/parser.Y"
    {fr->markerTagDeleteCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1009:
#line 2308 "frame/parser.Y"
    {fr->markerTagDeleteAllCmd();;}
    break;

  case 1010:
#line 2309 "frame/parser.Y"
    {fr->markerTagCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1011:
#line 2310 "frame/parser.Y"
    {fr->markerTagUpdateCmd((yyvsp[(3) - (3)].str));;}
    break;

  case 1012:
#line 2312 "frame/parser.Y"
    {fr->markerPasteCmd();;}
    break;

  case 1013:
#line 2313 "frame/parser.Y"
    {fr->markerPasteCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1014:
#line 2314 "frame/parser.Y"
    {fr->markerUndoCmd();;}
    break;

  case 1015:
#line 2315 "frame/parser.Y"
    {fr->markerUnhighliteAllCmd();;}
    break;

  case 1016:
#line 2316 "frame/parser.Y"
    {fr->markerUnselectAllCmd();;}
    break;

  case 1017:
#line 2317 "frame/parser.Y"
    {fr->markerLineWidthCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1018:
#line 2318 "frame/parser.Y"
    {fr->markerDashListCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1019:
#line 2321 "frame/parser.Y"
    {(yyval.integer) = CallBack::SELECTCB;;}
    break;

  case 1020:
#line 2322 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNSELECTCB;;}
    break;

  case 1021:
#line 2323 "frame/parser.Y"
    {(yyval.integer) = CallBack::HIGHLITECB;;}
    break;

  case 1022:
#line 2324 "frame/parser.Y"
    {(yyval.integer) = CallBack::UNHIGHLITECB;;}
    break;

  case 1023:
#line 2325 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEBEGINCB;;}
    break;

  case 1024:
#line 2326 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVECB;;}
    break;

  case 1025:
#line 2327 "frame/parser.Y"
    {(yyval.integer) = CallBack::MOVEENDCB;;}
    break;

  case 1026:
#line 2328 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITBEGINCB;;}
    break;

  case 1027:
#line 2329 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITCB;;}
    break;

  case 1028:
#line 2330 "frame/parser.Y"
    {(yyval.integer) = CallBack::EDITENDCB;;}
    break;

  case 1029:
#line 2331 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEBEGINCB;;}
    break;

  case 1030:
#line 2332 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATECB;;}
    break;

  case 1031:
#line 2333 "frame/parser.Y"
    {(yyval.integer) = CallBack::ROTATEENDCB;;}
    break;

  case 1032:
#line 2334 "frame/parser.Y"
    {(yyval.integer) = CallBack::DELETECB;;}
    break;

  case 1033:
#line 2335 "frame/parser.Y"
    {(yyval.integer) = CallBack::TEXTCB;;}
    break;

  case 1034:
#line 2336 "frame/parser.Y"
    {(yyval.integer) = CallBack::COLORCB;;}
    break;

  case 1035:
#line 2337 "frame/parser.Y"
    {(yyval.integer) = CallBack::LINEWIDTHCB;;}
    break;

  case 1036:
#line 2338 "frame/parser.Y"
    {(yyval.integer) = CallBack::PROPERTYCB;;}
    break;

  case 1037:
#line 2339 "frame/parser.Y"
    {(yyval.integer) = CallBack::FONTCB;;}
    break;

  case 1038:
#line 2340 "frame/parser.Y"
    {(yyval.integer) = CallBack::KEYCB;;}
    break;

  case 1039:
#line 2341 "frame/parser.Y"
    {(yyval.integer) = CallBack::UPDATECB;;}
    break;

  case 1040:
#line 2344 "frame/parser.Y"
    {fr->markerCentroidCmd();;}
    break;

  case 1041:
#line 2345 "frame/parser.Y"
    {fr->markerCentroidCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1042:
#line 2346 "frame/parser.Y"
    {fr->markerCentroidAutoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1043:
#line 2347 "frame/parser.Y"
    {fr->markerCentroidRadiusCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1044:
#line 2348 "frame/parser.Y"
    {fr->markerCentroidIterationCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1045:
#line 2350 "frame/parser.Y"
    {
	  fr->markerCentroidIterationCmd((yyvsp[(2) - (3)].integer));
	  fr->markerCentroidRadiusCmd((yyvsp[(3) - (3)].real));
	;}
    break;

  case 1046:
#line 2360 "frame/parser.Y"
    {fr->createCircleCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1047:
#line 2368 "frame/parser.Y"
    {fr->createEllipseCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1048:
#line 2377 "frame/parser.Y"
    {fr->createBoxCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),
            (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1049:
#line 2385 "frame/parser.Y"
    {fr->createPolygonCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
            Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1050:
#line 2391 "frame/parser.Y"
    {fr->createPolygonCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1051:
#line 2396 "frame/parser.Y"
    {fr->createSegmentCanvasVarCmd((yyvsp[(4) - (5)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1052:
#line 2402 "frame/parser.Y"
    {fr->createSegmentCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1053:
#line 2409 "frame/parser.Y"
    {fr->createLineCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    0, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1054:
#line 2417 "frame/parser.Y"
    {fr->createVectCmd(fr->mapToRef(Vector((yyvsp[(2) - (6)].real),(yyvsp[(3) - (6)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real)),Coord::CANVAS),
	    1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1055:
#line 2425 "frame/parser.Y"
    {fr->createTextCmd(fr->mapToRef(Vector((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (5)].real), 1,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1056:
#line 2430 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1057:
#line 2435 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1058:
#line 2440 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::DIAMOND, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1059:
#line 2445 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::CROSS, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1060:
#line 2450 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::EX, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1061:
#line 2455 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::ARROW, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1062:
#line 2460 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::BOXCIRCLE, (yyvsp[(5) - (6)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1063:
#line 2465 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real)),Coord::CANVAS),
	    Point::GLYPH, 0,
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(5) - (6)].str));;}
    break;

  case 1064:
#line 2470 "frame/parser.Y"
    {fr->createPointCmd(fr->mapToRef(Vector((yyvsp[(3) - (7)].real),(yyvsp[(4) - (7)].real)),Coord::CANVAS),
	    Point::GLYPH, (yyvsp[(5) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist,(yyvsp[(6) - (7)].str));;}
    break;

  case 1065:
#line 2479 "frame/parser.Y"
    {fr->createRulerCmd(fr->mapToRef(Vector((yyvsp[(2) - (11)].real),(yyvsp[(3) - (11)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (11)].real),(yyvsp[(5) - (11)].real)),Coord::CANVAS),
            (Coord::CoordSystem)(yyvsp[(6) - (11)].integer), (Coord::SkyFrame)(yyvsp[(7) - (11)].integer),
            (Coord::CoordSystem)(yyvsp[(8) - (11)].integer), (Coord::DistFormat)(yyvsp[(9) - (11)].integer), (yyvsp[(10) - (11)].str),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1066:
#line 2489 "frame/parser.Y"
    {fr->createCompassCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),
	    "N", "E", 1, 1,
	    (Coord::CoordSystem)(yyvsp[(5) - (7)].integer), (Coord::SkyFrame)(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1067:
#line 2499 "frame/parser.Y"
    {fr->createProjectionCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    fr->mapToRef(Vector((yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(6) - (7)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1068:
#line 2508 "frame/parser.Y"
    {fr->createAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (7)].real),(yyvsp[(3) - (7)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (7)].real),(yyvsp[(5) - (7)].real),(yyvsp[(6) - (7)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1069:
#line 2516 "frame/parser.Y"
    {fr->createEllipseAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),
	    Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1070:
#line 2526 "frame/parser.Y"
    {fr->createBoxAnnulusCmd(fr->mapToRef(Vector((yyvsp[(2) - (9)].real),(yyvsp[(3) - (9)].real)),Coord::CANVAS),
	    Vector((yyvsp[(4) - (9)].real),(yyvsp[(5) - (9)].real)),Vector((yyvsp[(6) - (9)].real),(yyvsp[(6) - (9)].real)*(yyvsp[(4) - (9)].real)/(yyvsp[(5) - (9)].real)),(yyvsp[(7) - (9)].integer),
	    (yyvsp[(8) - (9)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1071:
#line 2536 "frame/parser.Y"
    {fr->createCpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (10)].real),(yyvsp[(3) - (10)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (10)].real),(yyvsp[(5) - (10)].real),(yyvsp[(6) - (10)].integer),
	    (yyvsp[(7) - (10)].real),(yyvsp[(8) - (10)].real),(yyvsp[(9) - (10)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1072:
#line 2546 "frame/parser.Y"
    {fr->createEpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1073:
#line 2558 "frame/parser.Y"
    {fr->createBpandaCmd(fr->mapToRef(Vector((yyvsp[(2) - (12)].real),(yyvsp[(3) - (12)].real)),Coord::CANVAS),
	    (yyvsp[(4) - (12)].real),(yyvsp[(5) - (12)].real),(yyvsp[(6) - (12)].integer),
	    Vector((yyvsp[(7) - (12)].real),(yyvsp[(8) - (12)].real)),
	    Vector((yyvsp[(9) - (12)].real),(yyvsp[(9) - (12)].real)*(yyvsp[(7) - (12)].real)/(yyvsp[(8) - (12)].real)),(yyvsp[(10) - (12)].integer),
	    (yyvsp[(11) - (12)].real),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1074:
#line 2567 "frame/parser.Y"
    {fr->createCompositeCmd(
	    (yyvsp[(2) - (3)].integer),
	    currentColor,currentDash,currentWidth,currentFont,
	    currentText,currentProps,NULL,taglist,cblist);;}
    break;

  case 1076:
#line 2575 "frame/parser.Y"
    {(yyval.integer)=0;;}
    break;

  case 1077:
#line 2577 "frame/parser.Y"
    {
	  if ((yyvsp[(1) - (1)].integer) < 0 || (yyvsp[(1) - (1)].integer) > 1) {
	    fr->error("composite operation must be 0 (union) or 1 (intersection)");
	    YYERROR;
	  }
	  (yyval.integer)=(yyvsp[(1) - (1)].integer);
	;}
    break;

  case 1078:
#line 2586 "frame/parser.Y"
    {fr->createTemplateCmd(fr->mapToRef(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)),Coord::CANVAS), (yyvsp[(1) - (3)].str));;}
    break;

  case 1079:
#line 2588 "frame/parser.Y"
    {fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)),Coord::CANVAS), (yyvsp[(2) - (4)].str));;}
    break;

  case 1080:
#line 2590 "frame/parser.Y"
    {
	    // backward compatibility
	    fr->createTemplateVarCmd(fr->mapToRef(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Coord::CANVAS), (yyvsp[(4) - (4)].str));
	  ;}
    break;

  case 1081:
#line 2595 "frame/parser.Y"
    {fr->createTemplateCmd(Vector((yyvsp[(4) - (4)].vector)),(Coord::CoordSystem)(yyvsp[(2) - (4)].integer),(Coord::SkyFrame)(yyvsp[(3) - (4)].integer), (yyvsp[(1) - (4)].str));;}
    break;

  case 1082:
#line 2598 "frame/parser.Y"
    {fr->markerDeleteAllCmd(0);;}
    break;

  case 1083:
#line 2599 "frame/parser.Y"
    {fr->markerDeleteAllCmd(1);;}
    break;

  case 1084:
#line 2600 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerDeleteAllCmd(0);
        ;}
    break;

  case 1085:
#line 2607 "frame/parser.Y"
    {fr->markerEditBeginCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1086:
#line 2609 "frame/parser.Y"
    {fr->markerEditMotionCmd(Vector((yyvsp[(2) - (4)].real),(yyvsp[(3) - (4)].real)),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1087:
#line 2610 "frame/parser.Y"
    {fr->markerEditEndCmd();;}
    break;

  case 1088:
#line 2613 "frame/parser.Y"
    {(yyval.integer) = Base::DS9;;}
    break;

  case 1089:
#line 2614 "frame/parser.Y"
    {(yyval.integer) = Base::XML;;}
    break;

  case 1090:
#line 2615 "frame/parser.Y"
    {(yyval.integer) = Base::CIAO;;}
    break;

  case 1091:
#line 2616 "frame/parser.Y"
    {(yyval.integer) = Base::SAOTNG;;}
    break;

  case 1092:
#line 2617 "frame/parser.Y"
    {(yyval.integer) = Base::SAOIMAGE;;}
    break;

  case 1093:
#line 2618 "frame/parser.Y"
    {(yyval.integer) = Base::PROS;;}
    break;

  case 1094:
#line 2619 "frame/parser.Y"
    {(yyval.integer) = Base::RAWXY;;}
    break;

  case 1096:
#line 2623 "frame/parser.Y"
    {fr->getMarkerColorCmd();;}
    break;

  case 1097:
#line 2624 "frame/parser.Y"
    {fr->getMarkerFontCmd();;}
    break;

  case 1098:
#line 2625 "frame/parser.Y"
    {fr->getMarkerEpsilonCmd();;}
    break;

  case 1099:
#line 2626 "frame/parser.Y"
    {fr->getMarkerHandleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1100:
#line 2627 "frame/parser.Y"
    {fr->getMarkerIdCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1101:
#line 2630 "frame/parser.Y"
    {fr->getMarkerAnalysisPandaCmd((yyvsp[(1) - (8)].integer),(yyvsp[(4) - (8)].str),(yyvsp[(5) - (8)].str),(yyvsp[(6) - (8)].str),(Coord::CoordSystem)(yyvsp[(7) - (8)].integer),(yyvsp[(8) - (8)].integer));;}
    break;

  case 1102:
#line 2632 "frame/parser.Y"
    {fr->getMarkerAnalysisHistogramCmd((yyvsp[(1) - (6)].integer),(yyvsp[(4) - (6)].str),(yyvsp[(5) - (6)].str),(yyvsp[(6) - (6)].integer));;}
    break;

  case 1103:
#line 2634 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot2dCmd((yyvsp[(1) - (10)].integer),(yyvsp[(4) - (10)].str),(yyvsp[(5) - (10)].str),(yyvsp[(6) - (10)].str),(yyvsp[(7) - (10)].str),(Coord::CoordSystem)(yyvsp[(8) - (10)].integer), (Coord::SkyFrame)(yyvsp[(9) - (10)].integer), (Marker::AnalysisMethod)(yyvsp[(10) - (10)].integer));;}
    break;

  case 1104:
#line 2636 "frame/parser.Y"
    {fr->getMarkerAnalysisPlot3dCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(Coord::CoordSystem)(yyvsp[(6) - (7)].integer), (Marker::AnalysisMethod)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1105:
#line 2638 "frame/parser.Y"
    {fr->getMarkerAnalysisRadialCmd((yyvsp[(1) - (7)].integer),(yyvsp[(4) - (7)].str),(yyvsp[(5) - (7)].str),(yyvsp[(6) - (7)].str),(Coord::CoordSystem)(yyvsp[(7) - (7)].integer));;}
    break;

  case 1106:
#line 2640 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1107:
#line 2642 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1108:
#line 2644 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsDataAllCmd((Coord::CoordSystem)(yyvsp[(5) - (6)].integer), (Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1109:
#line 2646 "frame/parser.Y"
    {fr->getMarkerAnalysisStatsFieldsCmd();;}
    break;

  case 1110:
#line 2648 "frame/parser.Y"
    {fr->getMarkerIdAllCmd();;}
    break;

  case 1111:
#line 2649 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1112:
#line 2650 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1113:
#line 2652 "frame/parser.Y"
    {fr->getMarkerAngleCmd((yyvsp[(1) - (4)].integer),(Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1114:
#line 2654 "frame/parser.Y"
    {fr->getMarkerAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1115:
#line 2657 "frame/parser.Y"
    {fr->getMarkerBoxAnnulusRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1116:
#line 2659 "frame/parser.Y"
    {fr->getMarkerBoxRadiusCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1117:
#line 2660 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1118:
#line 2661 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1119:
#line 2663 "frame/parser.Y"
    {fr->getMarkerBpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1120:
#line 2665 "frame/parser.Y"
    {fr->getMarkerBpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1121:
#line 2668 "frame/parser.Y"
    {fr->getMarkerCenterCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(3) - (5)].integer), (Coord::SkyFrame)(yyvsp[(4) - (5)].integer),
	    (Coord::SkyFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1122:
#line 2671 "frame/parser.Y"
    {fr->getMarkerCircleRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1123:
#line 2672 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1124:
#line 2673 "frame/parser.Y"
    {fr->getMarkerCompassArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1125:
#line 2674 "frame/parser.Y"
    {fr->getMarkerCompassEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1126:
#line 2675 "frame/parser.Y"
    {fr->getMarkerCompassLabelCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1127:
#line 2677 "frame/parser.Y"
    {fr->getMarkerCompassRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1128:
#line 2678 "frame/parser.Y"
    {fr->getMarkerCompassSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1129:
#line 2679 "frame/parser.Y"
    {fr->getMarkerCompositeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1130:
#line 2680 "frame/parser.Y"
    {fr->getMarkerCompositeAreaCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1131:
#line 2681 "frame/parser.Y"
    {fr->getMarkerCompositeOperationCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1132:
#line 2682 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1133:
#line 2683 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1134:
#line 2685 "frame/parser.Y"
    {fr->getMarkerCpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1135:
#line 2687 "frame/parser.Y"
    {fr->getMarkerCpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1136:
#line 2689 "frame/parser.Y"
    {fr->getMarkerEllipseRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1137:
#line 2691 "frame/parser.Y"
    {fr->getMarkerEllipseAnnulusRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1138:
#line 2693 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1139:
#line 2694 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (4)].integer));;}
    break;

  case 1140:
#line 2696 "frame/parser.Y"
    {fr->getMarkerEpandaAnglesCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::SkyFrame)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1141:
#line 2698 "frame/parser.Y"
    {fr->getMarkerEpandaRadiusCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1142:
#line 2700 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1143:
#line 2701 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1144:
#line 2702 "frame/parser.Y"
    {fr->getMarkerLineArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1145:
#line 2703 "frame/parser.Y"
    {fr->getMarkerLineEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1146:
#line 2705 "frame/parser.Y"
    {fr->getMarkerLineLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1147:
#line 2707 "frame/parser.Y"
    {fr->getMarkerLineCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1148:
#line 2710 "frame/parser.Y"
    {fr->getMarkerMapLenFromRefCmd((yyvsp[(1) - (6)].integer), (yyvsp[(4) - (6)].real),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::DistFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1149:
#line 2713 "frame/parser.Y"
    {fr->getMarkerPointShapeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1150:
#line 2714 "frame/parser.Y"
    {fr->getMarkerPointSizeCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1151:
#line 2715 "frame/parser.Y"
    {fr->getMarkerPointGlyphCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1152:
#line 2717 "frame/parser.Y"
    {fr->getMarkerPolygonPointCmd((yyvsp[(1) - (6)].integer),(Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer),(Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1153:
#line 2720 "frame/parser.Y"
    {fr->getMarkerProjectionPointsCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1154:
#line 2723 "frame/parser.Y"
    {fr->getMarkerProjectionLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer),
	    (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1155:
#line 2726 "frame/parser.Y"
    {fr->getMarkerProjectionWidthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1156:
#line 2727 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1157:
#line 2728 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1158:
#line 2729 "frame/parser.Y"
    {fr->getMarkerRulerDistSpecCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1159:
#line 2731 "frame/parser.Y"
    {fr->getMarkerRulerLengthCmd((yyvsp[(1) - (5)].integer),(Coord::CoordSystem)(yyvsp[(4) - (5)].integer),(Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1160:
#line 2733 "frame/parser.Y"
    {fr->getMarkerRulerPointCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1161:
#line 2735 "frame/parser.Y"
    {fr->getMarkerRulerSystemCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1162:
#line 2736 "frame/parser.Y"
    {fr->getMarkerSelectedCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1163:
#line 2738 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1164:
#line 2739 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1165:
#line 2740 "frame/parser.Y"
    {fr->getMarkerTextCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1166:
#line 2741 "frame/parser.Y"
    {fr->getMarkerTextRotateCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1167:
#line 2742 "frame/parser.Y"
    {fr->getMarkerTypeCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1168:
#line 2744 "frame/parser.Y"
    {fr->getMarkerVectorArrowCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1169:
#line 2745 "frame/parser.Y"
    {fr->getMarkerVectorEndCmd((yyvsp[(1) - (3)].integer));;}
    break;

  case 1170:
#line 2747 "frame/parser.Y"
    {fr->getMarkerVectorLengthCmd((yyvsp[(1) - (5)].integer), (Coord::CoordSystem)(yyvsp[(4) - (5)].integer), (Coord::DistFormat)(yyvsp[(5) - (5)].integer));;}
    break;

  case 1171:
#line 2749 "frame/parser.Y"
    {fr->getMarkerVectorCmd((yyvsp[(1) - (6)].integer), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),
	    (Coord::SkyFrame)(yyvsp[(5) - (6)].integer), (Coord::SkyFormat)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1172:
#line 2751 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1173:
#line 2752 "frame/parser.Y"
    {fr->getMarkerDashListCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1175:
#line 2754 "frame/parser.Y"
    {fr->getMarkerHighlitedNumberCmd();;}
    break;

  case 1176:
#line 2755 "frame/parser.Y"
    {fr->getMarkerNumberCmd();;}
    break;

  case 1177:
#line 2757 "frame/parser.Y"
    {fr->getMarkerPolygonSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1178:
#line 2759 "frame/parser.Y"
    {fr->getMarkerSegmentSegmentCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1179:
#line 2760 "frame/parser.Y"
    {fr->getMarkerPreserveCmd();;}
    break;

  case 1180:
#line 2761 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1182:
#line 2763 "frame/parser.Y"
    {fr->getMarkerSelectedNumberCmd();;}
    break;

  case 1184:
#line 2767 "frame/parser.Y"
    {fr->getMarkerColorCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1185:
#line 2768 "frame/parser.Y"
    {fr->getMarkerFontCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1186:
#line 2769 "frame/parser.Y"
    {fr->getMarkerIdCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1187:
#line 2770 "frame/parser.Y"
    {fr->getMarkerPropertyCmd((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1188:
#line 2771 "frame/parser.Y"
    {fr->getMarkerTagCmd((yyvsp[(1) - (2)].str));;}
    break;

  case 1189:
#line 2772 "frame/parser.Y"
    {fr->getMarkerTagNumberCmd((yyvsp[(1) - (3)].str));;}
    break;

  case 1190:
#line 2774 "frame/parser.Y"
    {fr->getMarkerTagsCmd();;}
    break;

  case 1191:
#line 2775 "frame/parser.Y"
    {fr->getMarkerTagDefaultNameCmd();;}
    break;

  case 1192:
#line 2777 "frame/parser.Y"
    {fr->getMarkerLineWidthCmd();;}
    break;

  case 1193:
#line 2778 "frame/parser.Y"
    {fr->getMarkerDashListCmd();;}
    break;

  case 1194:
#line 2781 "frame/parser.Y"
    {fr->getMarkerCentroidAutoCmd();;}
    break;

  case 1195:
#line 2782 "frame/parser.Y"
    {fr->getMarkerCentroidRadiusCmd();;}
    break;

  case 1196:
#line 2783 "frame/parser.Y"
    {fr->getMarkerCentroidIterationCmd();;}
    break;

  case 1197:
#line 2784 "frame/parser.Y"
    {fr->getMarkerCentroidOptionCmd();;}
    break;

  case 1198:
#line 2787 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd();;}
    break;

  case 1199:
#line 2788 "frame/parser.Y"
    {fr->getMarkerHighlitedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1200:
#line 2791 "frame/parser.Y"
    {fr->getMarkerSelectedCmd();;}
    break;

  case 1201:
#line 2792 "frame/parser.Y"
    {fr->getMarkerSelectedCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1202:
#line 2795 "frame/parser.Y"
    {fr->getMarkerShowCmd();;}
    break;

  case 1203:
#line 2796 "frame/parser.Y"
    {fr->getMarkerShowTextCmd();;}
    break;

  case 1204:
#line 2799 "frame/parser.Y"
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

  case 1205:
#line 2812 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1206:
#line 2813 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1207:
#line 2817 "frame/parser.Y"
    {fr->markerLayerCmd(Base::USER);;}
    break;

  case 1208:
#line 2818 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->markerLayerCmd(Base::USER);
	  ;}
    break;

  case 1209:
#line 2822 "frame/parser.Y"
    {fr->markerLayerCmd(Base::CATALOG);;}
    break;

  case 1210:
#line 2823 "frame/parser.Y"
    {fr->markerLayerCmd(Base::FOOTPRINT);;}
    break;

  case 1211:
#line 2828 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(1) - (7)].integer),
	    (Coord::CoordSystem)(yyvsp[(2) - (7)].integer), (Coord::SkyFrame)(yyvsp[(3) - (7)].integer), (Coord::SkyFormat)(yyvsp[(4) - (7)].integer), (yyvsp[(5) - (7)].integer), 0, propQMask, propQValue, taglist);;}
    break;

  case 1212:
#line 2832 "frame/parser.Y"
    {fr->markerListCmd((Base::MarkerFormat)(yyvsp[(2) - (8)].integer),
	    (Coord::CoordSystem)(yyvsp[(3) - (8)].integer), (Coord::SkyFrame)(yyvsp[(4) - (8)].integer), (Coord::SkyFormat)(yyvsp[(5) - (8)].integer), (yyvsp[(6) - (8)].integer), 1, propQMask, propQValue, taglist);;}
    break;

  case 1213:
#line 2837 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1214:
#line 2839 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].str),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1215:
#line 2842 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer),0,"green",Coord::PHYSICAL,Coord::ICRS);;}
    break;

  case 1216:
#line 2844 "frame/parser.Y"
    {fr->markerLoadCmd((Base::MarkerFormat)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].str),
	    (Coord::CoordSystem)(yyvsp[(5) - (6)].integer),(Coord::SkyFrame)(yyvsp[(6) - (6)].integer));;}
    break;

  case 1217:
#line 2847 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (2)].str), "green");;}
    break;

  case 1218:
#line 2849 "frame/parser.Y"
    {fr->markerLoadFitsCmd((yyvsp[(2) - (3)].str), (yyvsp[(3) - (3)].str));;}
    break;

  case 1219:
#line 2852 "frame/parser.Y"
    {fr->markerMoveCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1220:
#line 2853 "frame/parser.Y"
    {fr->markerFrontCmd();;}
    break;

  case 1221:
#line 2854 "frame/parser.Y"
    {fr->markerBackCmd();;}
    break;

  case 1222:
#line 2855 "frame/parser.Y"
    {fr->markerMoveBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1223:
#line 2856 "frame/parser.Y"
    {fr->markerMoveMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1224:
#line 2857 "frame/parser.Y"
    {fr->markerMoveEndCmd();;}
    break;

  case 1225:
#line 2859 "frame/parser.Y"
    {fr->markerMoveToCmd(Vector((yyvsp[(4) - (4)].vector)), (Coord::CoordSystem)(yyvsp[(2) - (4)].integer), (Coord::SkyFrame)(yyvsp[(3) - (4)].integer));;}
    break;

  case 1228:
#line 2866 "frame/parser.Y"
    {setProps(&currentProps,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1229:
#line 2867 "frame/parser.Y"
    {strncpy(currentColor,(yyvsp[(3) - (3)].str),16);;}
    break;

  case 1230:
#line 2868 "frame/parser.Y"
    {currentDash[0]=(yyvsp[(3) - (4)].integer);currentDash[1]=(yyvsp[(4) - (4)].integer);;}
    break;

  case 1231:
#line 2869 "frame/parser.Y"
    {currentWidth = (yyvsp[(3) - (3)].integer);;}
    break;

  case 1232:
#line 2870 "frame/parser.Y"
    {strncpy(currentFont,(yyvsp[(3) - (3)].str),32);;}
    break;

  case 1233:
#line 2871 "frame/parser.Y"
    {strncpy(currentText,(yyvsp[(3) - (3)].str),80);;}
    break;

  case 1236:
#line 2876 "frame/parser.Y"
    {(yyval.integer) = Marker::NONE;;}
    break;

  case 1237:
#line 2877 "frame/parser.Y"
    {(yyval.integer) = Marker::SELECT;;}
    break;

  case 1238:
#line 2878 "frame/parser.Y"
    {(yyval.integer) = Marker::HIGHLITE;;}
    break;

  case 1239:
#line 2879 "frame/parser.Y"
    {(yyval.integer) = Marker::DASH;;}
    break;

  case 1240:
#line 2880 "frame/parser.Y"
    {(yyval.integer) = Marker::FIXED;;}
    break;

  case 1241:
#line 2881 "frame/parser.Y"
    {(yyval.integer) = Marker::EDIT;;}
    break;

  case 1242:
#line 2882 "frame/parser.Y"
    {(yyval.integer) = Marker::MOVE;;}
    break;

  case 1243:
#line 2883 "frame/parser.Y"
    {(yyval.integer) = Marker::ROTATE;;}
    break;

  case 1244:
#line 2884 "frame/parser.Y"
    {(yyval.integer) = Marker::DELETE;;}
    break;

  case 1245:
#line 2885 "frame/parser.Y"
    {(yyval.integer) = Marker::INCLUDE;;}
    break;

  case 1246:
#line 2886 "frame/parser.Y"
    {(yyval.integer) = Marker::SOURCE;;}
    break;

  case 1247:
#line 2887 "frame/parser.Y"
    {(yyval.integer) = Marker::FILL;;}
    break;

  case 1250:
#line 2894 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1251:
#line 2895 "frame/parser.Y"
    {propQMask=0;propQValue=0;;}
    break;

  case 1253:
#line 2899 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(1) - (6)].str), (Base::MarkerFormat)(yyvsp[(2) - (6)].integer), (Coord::CoordSystem)(yyvsp[(3) - (6)].integer), (Coord::SkyFrame)(yyvsp[(4) - (6)].integer), (Coord::SkyFormat)(yyvsp[(5) - (6)].integer), (yyvsp[(6) - (6)].integer), 0);;}
    break;

  case 1254:
#line 2901 "frame/parser.Y"
    {fr->markerSaveCmd((yyvsp[(2) - (7)].str), (Base::MarkerFormat)(yyvsp[(3) - (7)].integer), (Coord::CoordSystem)(yyvsp[(4) - (7)].integer), (Coord::SkyFrame)(yyvsp[(5) - (7)].integer), (Coord::SkyFormat)(yyvsp[(6) - (7)].integer), (yyvsp[(7) - (7)].integer), 1);;}
    break;

  case 1255:
#line 2902 "frame/parser.Y"
    {fr->markerSaveTemplateCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1256:
#line 2905 "frame/parser.Y"
    {fr->markerSelectAllCmd();;}
    break;

  case 1257:
#line 2906 "frame/parser.Y"
    {fr->markerSelectOnlyCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1258:
#line 2907 "frame/parser.Y"
    {fr->markerSelectToggleCmd();;}
    break;

  case 1259:
#line 2908 "frame/parser.Y"
    {fr->markerSelectToggleCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1260:
#line 2909 "frame/parser.Y"
    {fr->markerSelectFirstCmd();;}
    break;

  case 1261:
#line 2910 "frame/parser.Y"
    {fr->markerSelectLastCmd();;}
    break;

  case 1262:
#line 2913 "frame/parser.Y"
    {fr->markerShowCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1263:
#line 2914 "frame/parser.Y"
    {fr->markerShowTextCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1266:
#line 2922 "frame/parser.Y"
    {propQMask |= (yyvsp[(1) - (3)].integer); setProps(&propQValue,(yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1267:
#line 2925 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1268:
#line 2926 "frame/parser.Y"
    {taglist.deleteAll();;}
    break;

  case 1272:
#line 2933 "frame/parser.Y"
    {taglist.append(new Tag((yyvsp[(3) - (3)].str)));;}
    break;

  case 1273:
#line 2936 "frame/parser.Y"
    {cblist.append(
	new CallBack(fr->getInterp(),(CallBack::Type)(yyvsp[(3) - (5)].integer),(yyvsp[(4) - (5)].str),(yyvsp[(5) - (5)].str)));;}
    break;

  case 1274:
#line 2940 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1275:
#line 2941 "frame/parser.Y"
    {fr->layerCreateCmd();;}
    break;

  case 1276:
#line 2942 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1277:
#line 2943 "frame/parser.Y"
    {fr->layerNoCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1278:
#line 2944 "frame/parser.Y"
    {fr->layerColorCmd(0,(yyvsp[(2) - (2)].str));;}
    break;

  case 1279:
#line 2945 "frame/parser.Y"
    {fr->layerColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1280:
#line 2946 "frame/parser.Y"
    {fr->layerBlendCmd(0,(FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1281:
#line 2947 "frame/parser.Y"
    {fr->layerBlendCmd((yyvsp[(1) - (3)].integer),(FitsMask::MaskBlend)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1282:
#line 2948 "frame/parser.Y"
    {fr->layerTransparencyCmd(0,(yyvsp[(2) - (2)].real));;}
    break;

  case 1283:
#line 2949 "frame/parser.Y"
    {fr->layerTransparencyCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].real));;}
    break;

  case 1284:
#line 2950 "frame/parser.Y"
    {fr->layerViewCmd(0,(yyvsp[(2) - (2)].integer));;}
    break;

  case 1285:
#line 2951 "frame/parser.Y"
    {fr->layerViewCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1286:
#line 2953 "frame/parser.Y"
    {fr->layerShowCmd(0);;}
    break;

  case 1287:
#line 2954 "frame/parser.Y"
    {fr->layerShowCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1288:
#line 2955 "frame/parser.Y"
    {fr->layerHideCmd(0);;}
    break;

  case 1289:
#line 2956 "frame/parser.Y"
    {fr->layerHideCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1290:
#line 2957 "frame/parser.Y"
    {fr->layerDeleteCmd(0);;}
    break;

  case 1291:
#line 2958 "frame/parser.Y"
    {fr->layerDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1292:
#line 2959 "frame/parser.Y"
    {fr->layerUpCmd(0);;}
    break;

  case 1293:
#line 2960 "frame/parser.Y"
    {fr->layerUpCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1294:
#line 2961 "frame/parser.Y"
    {fr->layerDownCmd(0);;}
    break;

  case 1295:
#line 2962 "frame/parser.Y"
    {fr->layerDownCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1296:
#line 2963 "frame/parser.Y"
    {fr->layerTopCmd(0);;}
    break;

  case 1297:
#line 2964 "frame/parser.Y"
    {fr->layerTopCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1298:
#line 2965 "frame/parser.Y"
    {fr->layerBottomCmd(0);;}
    break;

  case 1299:
#line 2966 "frame/parser.Y"
    {fr->layerBottomCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1300:
#line 2969 "frame/parser.Y"
    {fr->maskClearCmd();;}
    break;

  case 1301:
#line 2970 "frame/parser.Y"
    {fr->maskColorCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1302:
#line 2971 "frame/parser.Y"
    {fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1303:
#line 2973 "frame/parser.Y"
    {fr->maskMarkCmd(FitsMask::LOGICALAND,(yyvsp[(3) - (3)].real));;}
    break;

  case 1304:
#line 2974 "frame/parser.Y"
    {fr->maskRangeCmd((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real));;}
    break;

  case 1305:
#line 2975 "frame/parser.Y"
    {fr->maskSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1306:
#line 2976 "frame/parser.Y"
    {fr->maskTransparencyCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1307:
#line 2977 "frame/parser.Y"
    {fr->maskBlendCmd((FitsMask::MaskBlend)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1308:
#line 2978 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->maskMarkCmd((FitsMask::MaskType)(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1309:
#line 2983 "frame/parser.Y"
    {fr->maskColorCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1310:
#line 2984 "frame/parser.Y"
    {fr->maskMarkCmd((yyvsp[(1) - (3)].integer),(FitsMask::MaskType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1311:
#line 2986 "frame/parser.Y"
    {fr->maskMarkCmd((yyvsp[(1) - (4)].integer),FitsMask::LOGICALAND,(yyvsp[(4) - (4)].real));;}
    break;

  case 1312:
#line 2987 "frame/parser.Y"
    {fr->maskRangeCmd((yyvsp[(1) - (4)].integer),(yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real));;}
    break;

  case 1313:
#line 2988 "frame/parser.Y"
    {fr->maskViewCmd((yyvsp[(1) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1314:
#line 2989 "frame/parser.Y"
    {fr->maskDeleteCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1315:
#line 2990 "frame/parser.Y"
    {fr->maskUpCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1316:
#line 2991 "frame/parser.Y"
    {fr->maskDownCmd((yyvsp[(1) - (2)].integer));;}
    break;

  case 1317:
#line 2994 "frame/parser.Y"
    {fr->orientCmd(Coord::XX);;}
    break;

  case 1318:
#line 2995 "frame/parser.Y"
    {fr->orientCmd(Coord::YY);;}
    break;

  case 1319:
#line 2996 "frame/parser.Y"
    {fr->orientCmd(Coord::XY);;}
    break;

  case 1320:
#line 2997 "frame/parser.Y"
    {fr->orientCmd(Coord::NORMAL);;}
    break;

  case 1321:
#line 3001 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (4)].real),(yyvsp[(2) - (4)].real)),Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1322:
#line 3002 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1323:
#line 3004 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1324:
#line 3009 "frame/parser.Y"
    {fr->panCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1326:
#line 3011 "frame/parser.Y"
    {fr->panBBoxCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1328:
#line 3013 "frame/parser.Y"
    {fr->panPreserveCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1329:
#line 3016 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1330:
#line 3018 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->panToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));
	;}
    break;

  case 1331:
#line 3023 "frame/parser.Y"
    {fr->panToCmd(Vector((yyvsp[(3) - (3)].vector)), (Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer));;}
    break;

  case 1332:
#line 3026 "frame/parser.Y"
    {fr->panBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1333:
#line 3027 "frame/parser.Y"
    {fr->panMotionCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1334:
#line 3028 "frame/parser.Y"
    {fr->panEndCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1335:
#line 3031 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1336:
#line 3033 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->pannerCmd((Coord::CoordSystem)(yyvsp[(2) - (3)].integer),(Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1337:
#line 3037 "frame/parser.Y"
    {fr->pannerCmd((yyvsp[(1) - (3)].str), (yyvsp[(2) - (3)].integer), (yyvsp[(3) - (3)].integer));;}
    break;

  case 1338:
#line 3038 "frame/parser.Y"
    {fr->updatePannerCmd();;}
    break;

  case 1339:
#line 3042 "frame/parser.Y"
    {fr->psColorSpaceCmd((PSColorSpace)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1340:
#line 3043 "frame/parser.Y"
    {fr->psLevelCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1341:
#line 3044 "frame/parser.Y"
    {fr->psResolutionCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1342:
#line 3045 "frame/parser.Y"
    {
	  // backward compatibility with backup
	;}
    break;

  case 1343:
#line 3051 "frame/parser.Y"
    {fr->precCmd((yyvsp[(1) - (9)].integer),(yyvsp[(2) - (9)].integer),(yyvsp[(3) - (9)].integer),(yyvsp[(4) - (9)].integer),(yyvsp[(5) - (9)].integer),(yyvsp[(6) - (9)].integer),(yyvsp[(7) - (9)].integer),(yyvsp[(8) - (9)].integer),(yyvsp[(9) - (9)].integer));;}
    break;

  case 1344:
#line 3052 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->precCmd((yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].integer),(yyvsp[(5) - (6)].integer),(yyvsp[(6) - (6)].integer));
	;}
    break;

  case 1345:
#line 3058 "frame/parser.Y"
    {(yyval.integer) = BW;;}
    break;

  case 1346:
#line 3059 "frame/parser.Y"
    {(yyval.integer) = GRAY;;}
    break;

  case 1347:
#line 3060 "frame/parser.Y"
    {(yyval.integer) = RGB;;}
    break;

  case 1348:
#line 3061 "frame/parser.Y"
    {(yyval.integer) = CMYK;;}
    break;

  case 1351:
#line 3069 "frame/parser.Y"
    {fr->regionHighliteBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1352:
#line 3071 "frame/parser.Y"
    {fr->regionHighliteMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1353:
#line 3072 "frame/parser.Y"
    {fr->regionHighliteEndCmd();;}
    break;

  case 1354:
#line 3073 "frame/parser.Y"
    {fr->regionHighliteShiftEndCmd();;}
    break;

  case 1355:
#line 3077 "frame/parser.Y"
    {fr->regionSelectBeginCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1356:
#line 3078 "frame/parser.Y"
    {fr->regionSelectMotionCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1357:
#line 3079 "frame/parser.Y"
    {fr->regionSelectEndCmd();;}
    break;

  case 1358:
#line 3080 "frame/parser.Y"
    {fr->regionSelectShiftEndCmd();;}
    break;

  case 1359:
#line 3083 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::MIP;;}
    break;

  case 1360:
#line 3084 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AIP;;}
    break;

  case 1361:
#line 3085 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::FIP;;}
    break;

  case 1362:
#line 3088 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::NONE;;}
    break;

  case 1363:
#line 3089 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::AZIMUTH;;}
    break;

  case 1364:
#line 3090 "frame/parser.Y"
    {(yyval.integer) = Frame3dBase::ELEVATION;;}
    break;

  case 1365:
#line 3093 "frame/parser.Y"
    {fr->revealCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1366:
#line 3094 "frame/parser.Y"
    {fr->revealClearCmd();;}
    break;

  case 1367:
#line 3097 "frame/parser.Y"
    {fr->setRGBChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1368:
#line 3098 "frame/parser.Y"
    {fr->setRGBSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1369:
#line 3099 "frame/parser.Y"
    {fr->setRGBViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1370:
#line 3103 "frame/parser.Y"
    {fr->setMultiColorSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1371:
#line 3106 "frame/parser.Y"
    {fr->setHLSChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1372:
#line 3107 "frame/parser.Y"
    {fr->setHLSChannelCmd("hue");;}
    break;

  case 1373:
#line 3108 "frame/parser.Y"
    {fr->setHLSChannelCmd("saturation");;}
    break;

  case 1374:
#line 3109 "frame/parser.Y"
    {fr->setHLSSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1375:
#line 3110 "frame/parser.Y"
    {fr->setHLSViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1376:
#line 3113 "frame/parser.Y"
    {fr->setHSVChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1377:
#line 3114 "frame/parser.Y"
    {fr->setHSVChannelCmd("hue");;}
    break;

  case 1378:
#line 3115 "frame/parser.Y"
    {fr->setHSVChannelCmd("saturation");;}
    break;

  case 1379:
#line 3116 "frame/parser.Y"
    {fr->setHSVChannelCmd("value");;}
    break;

  case 1380:
#line 3117 "frame/parser.Y"
    {fr->setHSVSystemCmd((Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1381:
#line 3118 "frame/parser.Y"
    {fr->setHSVViewCmd((yyvsp[(2) - (4)].integer),(yyvsp[(3) - (4)].integer),(yyvsp[(4) - (4)].integer));;}
    break;

  case 1382:
#line 3121 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1383:
#line 3122 "frame/parser.Y"
    {fr->rotateCmd(zeroTWOPI(degToRad((yyvsp[(1) - (2)].real))));;}
    break;

  case 1385:
#line 3124 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (2)].real))));;}
    break;

  case 1386:
#line 3125 "frame/parser.Y"
    {fr->rotateToCmd(zeroTWOPI(degToRad((yyvsp[(2) - (3)].real))));;}
    break;

  case 1387:
#line 3128 "frame/parser.Y"
    {fr->rotateBeginCmd();;}
    break;

  case 1388:
#line 3129 "frame/parser.Y"
    {fr->rotateMotionCmd(zeroTWOPI(degToRad((yyvsp[(1) - (1)].real))));;}
    break;

  case 1389:
#line 3130 "frame/parser.Y"
    {fr->rotateEndCmd();;}
    break;

  case 1395:
#line 3138 "frame/parser.Y"
    {fr->savePhotoCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1396:
#line 3141 "frame/parser.Y"
    {fr->savePixelMaskFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1397:
#line 3142 "frame/parser.Y"
    {fr->savePixelMaskChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1398:
#line 3143 "frame/parser.Y"
    {fr->savePixelMaskSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1399:
#line 3147 "frame/parser.Y"
    {fr->saveArrayFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1400:
#line 3149 "frame/parser.Y"
    {fr->saveArrayChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1401:
#line 3151 "frame/parser.Y"
    {fr->saveArraySocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1418:
#line 3172 "frame/parser.Y"
    {fr->saveFitsFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1419:
#line 3173 "frame/parser.Y"
    {fr->saveFitsChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1420:
#line 3174 "frame/parser.Y"
    {fr->saveFitsSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1421:
#line 3177 "frame/parser.Y"
    {fr->saveFitsTableFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1422:
#line 3178 "frame/parser.Y"
    {fr->saveFitsTableChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1423:
#line 3179 "frame/parser.Y"
    {fr->saveFitsTableSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1424:
#line 3182 "frame/parser.Y"
    {fr->saveFitsSliceFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1425:
#line 3183 "frame/parser.Y"
    {fr->saveFitsSliceChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1426:
#line 3184 "frame/parser.Y"
    {fr->saveFitsSliceSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1427:
#line 3187 "frame/parser.Y"
    {fr->saveFitsExtCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1428:
#line 3188 "frame/parser.Y"
    {fr->saveFitsExtCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1429:
#line 3189 "frame/parser.Y"
    {fr->saveFitsExtCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1431:
#line 3193 "frame/parser.Y"
    {fr->saveFitsMosaicFileCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1432:
#line 3194 "frame/parser.Y"
    {fr->saveFitsMosaicChannelCmd((yyvsp[(2) - (3)].str),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1433:
#line 3195 "frame/parser.Y"
    {fr->saveFitsMosaicSocketCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].integer));;}
    break;

  case 1434:
#line 3198 "frame/parser.Y"
    {fr->saveFitsMosaicImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1435:
#line 3199 "frame/parser.Y"
    {fr->saveFitsMosaicImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1436:
#line 3200 "frame/parser.Y"
    {fr->saveFitsMosaicImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1437:
#line 3204 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1438:
#line 3206 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1439:
#line 3208 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1440:
#line 3211 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1441:
#line 3212 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1442:
#line 3213 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1443:
#line 3216 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1444:
#line 3217 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1445:
#line 3218 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1446:
#line 3222 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1447:
#line 3224 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1448:
#line 3226 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1449:
#line 3229 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1450:
#line 3230 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1451:
#line 3231 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1452:
#line 3234 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1453:
#line 3235 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1454:
#line 3236 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1455:
#line 3240 "frame/parser.Y"
    {fr->saveRGBArrayCubeFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1456:
#line 3242 "frame/parser.Y"
    {fr->saveRGBArrayCubeChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1457:
#line 3244 "frame/parser.Y"
    {fr->saveRGBArrayCubeSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1458:
#line 3247 "frame/parser.Y"
    {fr->saveRGBImageFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1459:
#line 3248 "frame/parser.Y"
    {fr->saveRGBImageChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1460:
#line 3249 "frame/parser.Y"
    {fr->saveRGBImageSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1461:
#line 3252 "frame/parser.Y"
    {fr->saveRGBCubeFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1462:
#line 3253 "frame/parser.Y"
    {fr->saveRGBCubeChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1463:
#line 3254 "frame/parser.Y"
    {fr->saveRGBCubeSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1464:
#line 3257 "frame/parser.Y"
    {fr->saveFitsResampleFileCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1465:
#line 3258 "frame/parser.Y"
    {fr->saveFitsResampleChannelCmd((yyvsp[(2) - (2)].str));;}
    break;

  case 1466:
#line 3259 "frame/parser.Y"
    {fr->saveFitsResampleSocketCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1467:
#line 3263 "frame/parser.Y"
    {fr->saveNRRDFileCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1468:
#line 3265 "frame/parser.Y"
    {fr->saveNRRDChannelCmd((yyvsp[(2) - (3)].str), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1469:
#line 3267 "frame/parser.Y"
    {fr->saveNRRDSocketCmd((yyvsp[(2) - (3)].integer), (FitsFile::ArchType)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1470:
#line 3271 "frame/parser.Y"
    {fr->saveENVIFileCmd((yyvsp[(2) - (4)].str), (yyvsp[(3) - (4)].str), (FitsFile::ArchType)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1471:
#line 3275 "frame/parser.Y"
    {fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (6)].integer),(yyvsp[(2) - (6)].integer),(yyvsp[(3) - (6)].integer),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real));;}
    break;

  case 1472:
#line 3277 "frame/parser.Y"
    {
	  // backward compatibility with backup
	  fr->smoothCmd((Context::SmoothFunction)(yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));
	;}
    break;

  case 1473:
#line 3281 "frame/parser.Y"
    {fr->smoothDeleteCmd();;}
    break;

  case 1474:
#line 3284 "frame/parser.Y"
    {(yyval.integer) = Context::BOXCAR;;}
    break;

  case 1475:
#line 3285 "frame/parser.Y"
    {(yyval.integer) = Context::TOPHAT;;}
    break;

  case 1476:
#line 3286 "frame/parser.Y"
    {(yyval.integer) = Context::GAUSSIAN;;}
    break;

  case 1477:
#line 3287 "frame/parser.Y"
    {(yyval.integer) = Context::ELLIPTIC;;}
    break;

  case 1478:
#line 3290 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1479:
#line 3292 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(1) - (5)].integer),BBox((yyvsp[(2) - (5)].real),(yyvsp[(3) - (5)].real),(yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1480:
#line 3294 "frame/parser.Y"
    {fr->updateFitsCmd();;}
    break;

  case 1481:
#line 3297 "frame/parser.Y"
    {fr->updateFitsCmd((yyvsp[(2) - (6)].integer),BBox((yyvsp[(3) - (6)].real),(yyvsp[(4) - (6)].real),(yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));;}
    break;

  case 1483:
#line 3299 "frame/parser.Y"
    {fr->updateFitsCenterCmd();;}
    break;

  case 1484:
#line 3301 "frame/parser.Y"
    {fr->updateFitsCenterCmd(Vector((yyvsp[(3) - (4)].real),(yyvsp[(4) - (4)].real)));;}
    break;

  case 1485:
#line 3304 "frame/parser.Y"
    {fr->sliceCmd(2,(yyvsp[(1) - (1)].integer));;}
    break;

  case 1486:
#line 3305 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1487:
#line 3306 "frame/parser.Y"
    {fr->sliceCmd((yyvsp[(1) - (2)].real), (Coord::CoordSystem)(yyvsp[(2) - (2)].integer));;}
    break;

  case 1488:
#line 3309 "frame/parser.Y"
    {fr->warpCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1489:
#line 3310 "frame/parser.Y"
    {fr->warpToCmd(Vector((yyvsp[(2) - (3)].real),(yyvsp[(3) - (3)].real)));;}
    break;

  case 1490:
#line 3314 "frame/parser.Y"
    {fr->wcsCmd((Coord::CoordSystem)(yyvsp[(1) - (3)].integer), (Coord::SkyFrame)(yyvsp[(2) - (3)].integer), (Coord::SkyFormat)(yyvsp[(3) - (3)].integer));;}
    break;

  case 1492:
#line 3316 "frame/parser.Y"
    {fr->wcsResetCmd((yyvsp[(2) - (2)].integer));;}
    break;

  case 1495:
#line 3321 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1496:
#line 3322 "frame/parser.Y"
    {fr->wcsAppendCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1497:
#line 3323 "frame/parser.Y"
    {fr->wcsAppendTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1498:
#line 3326 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].integer));;}
    break;

  case 1499:
#line 3327 "frame/parser.Y"
    {fr->wcsReplaceCmd((yyvsp[(1) - (2)].integer),(yyvsp[(2) - (2)].str));;}
    break;

  case 1500:
#line 3328 "frame/parser.Y"
    {fr->wcsReplaceTxtCmd((yyvsp[(2) - (3)].integer),(yyvsp[(3) - (3)].str));;}
    break;

  case 1501:
#line 3331 "frame/parser.Y"
    {fr->wcsAlignCmd((yyvsp[(1) - (1)].integer));;}
    break;

  case 1502:
#line 3333 "frame/parser.Y"
    {
	  // used by backup
	  fr->wcsAlignCmd((yyvsp[(1) - (3)].integer), (Coord::CoordSystem)(yyvsp[(2) - (3)].integer), (Coord::SkyFrame)(yyvsp[(3) - (3)].integer));
	;}
    break;

  case 1503:
#line 3338 "frame/parser.Y"
    {fr->wcsAlign2Cmd((yyvsp[(2) - (4)].integer), (Coord::CoordSystem)(yyvsp[(3) - (4)].integer), (Coord::SkyFrame)(yyvsp[(4) - (4)].integer));;}
    break;

  case 1504:
#line 3339 "frame/parser.Y"
    {fr->wcsAlignPointerClearCmd();;}
    break;

  case 1505:
#line 3342 "frame/parser.Y"
    {
#ifdef __WIN32
	  fr->win32PrintCmd();
#endif
	;}
    break;

  case 1506:
#line 3349 "frame/parser.Y"
    {fr->zoomCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1507:
#line 3351 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1508:
#line 3353 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1509:
#line 3358 "frame/parser.Y"
    {fr->zoomAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(6) - (6)].vector)), (Coord::CoordSystem)(yyvsp[(4) - (6)].integer),(Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;

  case 1511:
#line 3362 "frame/parser.Y"
    {fr->zoomToFitCmd(1);;}
    break;

  case 1512:
#line 3363 "frame/parser.Y"
    {fr->zoomToFitCmd((yyvsp[(2) - (2)].real));;}
    break;

  case 1513:
#line 3364 "frame/parser.Y"
    {fr->zoomToCmd(Vector((yyvsp[(1) - (2)].real),(yyvsp[(2) - (2)].real)));;}
    break;

  case 1514:
#line 3366 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (5)].real),(yyvsp[(2) - (5)].real)),Vector((yyvsp[(4) - (5)].real),(yyvsp[(5) - (5)].real)));;}
    break;

  case 1515:
#line 3368 "frame/parser.Y"
    {
	  // backward compatibility
	  fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)),Vector((yyvsp[(5) - (6)].real),(yyvsp[(6) - (6)].real)));
	;}
    break;

  case 1516:
#line 3373 "frame/parser.Y"
    {fr->zoomToAboutCmd(Vector((yyvsp[(1) - (6)].real),(yyvsp[(2) - (6)].real)), Vector((yyvsp[(6) - (6)].vector)),
	    (Coord::CoordSystem)(yyvsp[(4) - (6)].integer), (Coord::SkyFrame)(yyvsp[(5) - (6)].integer));;}
    break;


/* Line 1267 of yacc.c.  */
#line 12619 "frame/parser.C"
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


#line 3377 "frame/parser.Y"


static void setProps(unsigned short* props, unsigned short prop, int value)
{
  if (value)
    *props |= prop;
  else
    *props &= ~prop;
}

