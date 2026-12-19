#!/usr/bin/env python3
"""
D-0 of TODO_support_asdf_mosaics.md: how far does DS9's per-tile affine
mosaic alignment drift from the exact WCS mapping?

DS9 places each `mosaic wcs` tile with one 2x3 affine matrix, wcsToRef_,
computed in Base::calcAlignWCS (tksao/frame/base.C) as astLinearApprox() of
the exact tile-pixel -> reference-pixel mapping over a +/-10 pixel box at the
*tile's* centre. Rendering then draws the whole tile through that matrix
(FitsImage::updateMatrices, dataToRef = wcsToRef_ * rgbToRef).

This script evaluates, for each tile against the reference tile (the first
file, as in DS9, where the first tile loaded is the reference):

  exact     M(p) = ref.world_to_pixel(tile.pixel_to_world(p))
  ds9       affine least-squares fit of M on a 5x5 grid in the +/-10 px
            centre box - emulates astLinearApprox over that box
  footprint (option D-1) one affine least-squares fit over the whole tile
  cells=k   (option D-2) a k x k grid of cells, one affine per cell

and reports the max / RMS of |M(p) - A(p)| over a dense grid covering the
tile (edges included), in *reference* pixels and arcsec.

With --sip DEG it also refits every GWCS as FITS TAN-SIP (gwcs to_fits_sip)
and repeats the measurement through astropy's SIP code: the FITS baseline,
showing whether FITS distortion hits the same limit.

Pixel convention: 0-based pixel centres (GWCS); errors are differences so
the DS9 1-based offset does not matter.

Usage:
  measure_affine_alignment.py [--sip 5] [--grid 129] [--cells 2,4,8,16]
                              [--csv out.csv] ref.asdf tile2.asdf ...
"""
import argparse, csv, math, sys, warnings
import numpy as np
import asdf

warnings.simplefilter("ignore")


def load(fn):
    with asdf.open(fn, lazy_load=True) as af:
        r = af.tree["roman"]
        w = r["meta"]["wcs"]
        d = r["data"]
        shape = tuple(getattr(d, "_shape", None) or d.shape)
    ny, nx = shape[-2], shape[-1]
    return w, nx, ny


class GwcsMap:
    def __init__(self, w):
        self.w = w

    def fwd(self, x, y):
        return self.w(x, y, with_bounding_box=False)

    def inv(self, a, d):
        return self.w.invert(a, d, with_bounding_box=False)


class SipMap:
    def __init__(self, hdr):
        from astropy.wcs import WCS
        self.w = WCS(hdr)

    def fwd(self, x, y):
        return self.w.all_pix2world(x, y, 0)

    def inv(self, a, d):
        return self.w.all_world2pix(a, d, 0, tolerance=1e-6, maxiter=50,
                                    adaptive=True, quiet=True)


class TanMap:
    """Undistorted TAN grid matching ref's centre, scale and orientation:
    what a mosaic would align to if the reference were not tile 1's own
    distorted pixel grid."""
    def __init__(self, ref, nx, ny):
        from astropy.wcs import WCS
        cx, cy = (nx - 1) / 2, (ny - 1) / 2
        a0, d0 = ref.fwd(np.array([cx]), np.array([cy]))
        t = WCS(naxis=2)
        t.wcs.ctype = ["RA---TAN", "DEC--TAN"]
        t.wcs.crval = [float(a0[0]), float(d0[0])]
        t.wcs.crpix = [cx + 1, cy + 1]
        t.wcs.cd = np.eye(2)
        # local Jacobian of ref in TAN intermediate coords (deg) at centre
        h = 1.0
        xs = np.array([cx + h, cx - h, cx, cx])
        ys = np.array([cy, cy, cy + h, cy - h])
        a, d = ref.fwd(xs, ys)
        u, v = t.all_world2pix(a, d, 0)
        u, v = u - cx, v - cy      # with cd=I these are degrees
        J = np.array([[(u[0] - u[1]) / (2 * h), (u[2] - u[3]) / (2 * h)],
                      [(v[0] - v[1]) / (2 * h), (v[2] - v[3]) / (2 * h)]])
        t.wcs.cd = J
        t.wcs.set()
        self.w = t

    def fwd(self, x, y):
        return self.w.all_pix2world(x, y, 0)

    def inv(self, a, d):
        return self.w.all_world2pix(a, d, 0)


def affine_fit(px, py, mx, my):
    ok = np.isfinite(mx) & np.isfinite(my)
    A = np.column_stack([px[ok], py[ok], np.ones(ok.sum())])
    cx, *_ = np.linalg.lstsq(A, mx[ok], rcond=None)
    cy, *_ = np.linalg.lstsq(A, my[ok], rcond=None)
    return cx, cy


def apply(c, px, py):
    return c[0] * px + c[1] * py + c[2]


def errs(cx, cy, px, py, mx, my):
    e = np.hypot(apply(cx, px, py) - mx, apply(cy, px, py) - my)
    e = e[np.isfinite(e)]
    return e.max(), math.sqrt((e ** 2).mean())


def pixscale_arcsec(m, nx, ny):
    cx, cy = (nx - 1) / 2, (ny - 1) / 2
    a0, d0 = m.fwd(np.array([cx]), np.array([cy]))
    a1, d1 = m.fwd(np.array([cx + 1]), np.array([cy]))
    from astropy.coordinates import SkyCoord
    import astropy.units as u
    s0 = SkyCoord(a0 * u.deg, d0 * u.deg)
    s1 = SkyCoord(a1 * u.deg, d1 * u.deg)
    return s0.separation(s1).arcsec[0]


def measure(ref, refshape, tile, tshape, grid, cells):
    rnx, rny = refshape
    nx, ny = tshape
    # dense evaluation grid over the tile, pixel centres incl. the edges
    gx, gy = np.meshgrid(np.linspace(0, nx - 1, grid),
                         np.linspace(0, ny - 1, grid))
    px, py = gx.ravel(), gy.ravel()
    a, d = tile.fwd(px, py)
    mx, my = ref.inv(a, d)
    mx, my = np.asarray(mx), np.asarray(my)

    inside = np.isfinite(mx) & (mx >= -0.5) & (mx <= rnx - 0.5) & \
        (my >= -0.5) & (my <= rny - 0.5)

    out = {}
    # DS9 today: affine from the +/-10 px box at the tile centre
    cxp, cyp = (nx - 1) / 2, (ny - 1) / 2
    bx, by = np.meshgrid(np.linspace(cxp - 10, cxp + 10, 5),
                         np.linspace(cyp - 10, cyp + 10, 5))
    bx, by = bx.ravel(), by.ravel()
    ba, bd = tile.fwd(bx, by)
    bmx, bmy = ref.inv(ba, bd)
    c = affine_fit(bx, by, np.asarray(bmx), np.asarray(bmy))
    out["ds9"] = errs(*c, px, py, mx, my)

    # D-1: one affine over the whole footprint
    c = affine_fit(px, py, mx, my)
    out["footprint"] = errs(*c, px, py, mx, my)

    # D-2: k x k cells, one affine each
    for k in cells:
        worst, sq, n = 0.0, 0.0, 0
        ex = np.linspace(0, nx - 1, k + 1)
        ey = np.linspace(0, ny - 1, k + 1)
        for i in range(k):
            for j in range(k):
                sel = (px >= ex[i]) & (px <= ex[i + 1]) & \
                      (py >= ey[j]) & (py <= ey[j + 1])
                if sel.sum() < 3:
                    continue
                c = affine_fit(px[sel], py[sel], mx[sel], my[sel])
                e = np.hypot(apply(c[0], px[sel], py[sel]) - mx[sel],
                             apply(c[1], px[sel], py[sel]) - my[sel])
                e = e[np.isfinite(e)]
                worst = max(worst, e.max())
                sq += (e ** 2).sum()
                n += e.size
        out[f"cells{k}"] = (worst, math.sqrt(sq / n))
    return out, inside.mean()


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="+")
    ap.add_argument("--grid", type=int, default=129)
    ap.add_argument("--cells", default="2,4,8,16")
    ap.add_argument("--sip", type=int, default=0,
                    help="also measure a TAN-SIP refit of each GWCS, this degree")
    ap.add_argument("--tanref", action="store_true",
                    help="align to an undistorted TAN grid at tile 1's centre "
                         "instead of tile 1's own pixel grid")
    ap.add_argument("--csv")
    args = ap.parse_args()
    cells = [int(c) for c in args.cells.split(",") if c]

    tiles = []
    for fn in args.files:
        w, nx, ny = load(fn)
        tiles.append((fn, w, nx, ny))
        print(f"loaded {fn.split('/')[-1]}  {nx}x{ny}", file=sys.stderr)

    variants = [("gwcs", lambda w, nx, ny: GwcsMap(w))]
    if args.sip:
        def mksip(w, nx, ny):
            hdr = w.to_fits_sip(bounding_box=((-0.5, nx - 0.5), (-0.5, ny - 0.5)),
                                degree=args.sip, max_pix_error=0.01,
                                verbose=False)
            return SipMap(hdr)
        variants.append((f"sip{args.sip}", mksip))

    cols = ["ds9", "footprint"] + [f"cells{k}" for k in cells]
    rows = []
    for vname, mk in variants:
        maps = [mk(w, nx, ny) for _, w, nx, ny in tiles]
        ref = maps[0]
        _, _, rnx, rny = tiles[0]
        if args.tanref:
            ref = TanMap(ref, rnx, rny)
            vname += "+tanref"
        scale = pixscale_arcsec(ref, rnx, rny)
        print(f"\n== {vname}: reference {tiles[0][0].split('/')[-1]}  "
              f"({scale:.4f}\"/px)")
        print(f"{'tile':48s} {'inRef':>6s} " +
              " ".join(f"{c:>17s}" for c in cols))
        print(f"{'':48s} {'':>6s} " +
              " ".join(f"{'max/rms px':>17s}" for c in cols))
        todo = list(zip(tiles, maps)) if args.tanref else \
            list(zip(tiles[1:], maps[1:]))
        for (fn, _, nx, ny), m in todo:
            res, frac = measure(ref, (rnx, rny), m, (nx, ny), args.grid, cells)
            name = fn.split("/")[-1]
            print(f"{name[:48]:48s} {frac:6.2f} " +
                  " ".join(f"{res[c][0]:8.3f}/{res[c][1]:<8.3f}" for c in cols))
            row = {"variant": vname, "ref": tiles[0][0].split('/')[-1],
                   "tile": name, "ref_arcsec_per_px": scale,
                   "frac_in_ref": frac}
            for c in cols:
                row[f"{c}_max_px"], row[f"{c}_rms_px"] = res[c]
            rows.append(row)

    if args.csv and rows:
        with open(args.csv, "w", newline="") as f:
            wr = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
            wr.writeheader()
            wr.writerows(rows)


if __name__ == "__main__":
    main()
