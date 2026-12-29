"""Tests for wcsdiff.py, the AST-against-wcslib differential harness."""

import contextlib
import io
import math
import tempfile
import unittest
from pathlib import Path

import numpy as np

import wcsdiff

ORACLE = """# transform oracle
[wcsconv/inputs/a.head  nin=2 nout=2 dir=forward]
# axes: lon|rad lat|rad
  1 1  0.5 0.25
  2 2  BAD BAD

[wcsconv/inputs/a.head  nin=2 nout=2 dir=inverse]
  0.5 0.25  1 1

[simplify/x.map  nin=1 nout=1 dir=forward]
  1  2

[wcsconv/inputs/b.head  nin=1 nout=1 dir=forward]
  3  4
"""


class TestParse(unittest.TestCase):
    def test_sections_axes_and_bad(self):
        fx = wcsdiff.parse_oracle(ORACLE)
        self.assertEqual(sorted(fx), ["wcsconv/inputs/a.head", "wcsconv/inputs/b.head"])
        a = fx["wcsconv/inputs/a.head"]
        self.assertEqual(a.axes, [("lon", "rad"), ("lat", "rad")])
        self.assertEqual(a.forward.inputs.shape, (2, 2))
        self.assertTrue(np.isnan(a.forward.outputs[1]).all())
        self.assertEqual(a.inverse.outputs.tolist(), [[1.0, 1.0]])
        self.assertIsNone(fx["wcsconv/inputs/b.head"].axes)

    def test_read_cards_pads_truncates_and_skips_blank(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "cards.head"
            p.write_text("SIMPLE  =                    T\n\n" + "X" * 90 + "\n")
            cards = wcsdiff.read_cards(p)
        self.assertEqual([len(c) for c in cards], [80, 80])
        self.assertEqual(cards[1], "X" * 80)

    def test_native_detection(self):
        self.assertTrue(wcsdiff.is_native(["BEGAST  = 'Begin FrameSet'".ljust(80)]))
        self.assertFalse(wcsdiff.is_native(["CTYPE1  = 'RA---TAN'".ljust(80)]))


class TestClassify(unittest.TestCase):
    def test_precedence_and_thresholds(self):
        r = wcsdiff.Result("x", sky_arcsec=2e-6)
        self.assertEqual(wcsdiff.classify(r, set()), "DIFF")
        r = wcsdiff.Result("x", mask_diff=1)
        self.assertEqual(wcsdiff.classify(r, set()), "MASK")
        r = wcsdiff.Result("x", mask_diff=1, inv_px=1e-2)
        self.assertEqual(wcsdiff.classify(r, set()), "DIFF")
        r = wcsdiff.Result("x", sky_arcsec=5.0)
        self.assertEqual(wcsdiff.classify(r, {"OFFSET"}), "OFFSET")
        self.assertEqual(wcsdiff.classify(r, {"NATIVE", "WCSLIB_REJECT"}), "NATIVE")
        self.assertEqual(wcsdiff.classify(wcsdiff.Result("x"), set()), "AGREE")
        self.assertEqual(wcsdiff.classify(wcsdiff.Result("x", other_rel=1e-8), set()), "DIFF")

    def test_csc_has_a_looser_sky_limit(self):
        self.assertEqual(wcsdiff.sky_limit(["RA---CSC", "DEC--CSC"]), wcsdiff.CSC_ARCSEC)
        self.assertEqual(wcsdiff.sky_limit(["FREQ", "GLON-CSC", "GLAT-CSC"]), wcsdiff.CSC_ARCSEC)
        self.assertEqual(wcsdiff.sky_limit(["RA---TSC", "DEC--TSC"]), wcsdiff.SKY_ARCSEC)
        self.assertEqual(wcsdiff.sky_limit(["FREQ", ""]), wcsdiff.SKY_ARCSEC)
        r = wcsdiff.Result("x", sky_arcsec=0.01)
        self.assertEqual(wcsdiff.classify(r, set()), "DIFF")
        r.sky_limit = wcsdiff.CSC_ARCSEC
        self.assertEqual(wcsdiff.classify(r, set()), "AGREE")
        r.sky_arcsec = 0.05
        self.assertEqual(wcsdiff.classify(r, set()), "DIFF")

    def test_error_text_keeps_informative_lines(self):
        exc = ValueError(
            "ERROR 5 in wcsset() at line 2868 of file cextern/wcslib/C/wcs.c:\n"
            "Invalid parameter value.\n"
            "ERROR 4 in linset(): Failed to initialize distortion functions.\n"
            "ERROR 3 in dssset(): Coefficient scale for DSS on axis 1 is zero."
        )
        text = wcsdiff.error_text(exc)
        self.assertNotIn("at line 2868", text)
        self.assertIn("Invalid parameter value.", text)
        self.assertIn("Coefficient scale for DSS on axis 1 is zero.", text)
        self.assertEqual(wcsdiff.error_text(ValueError("")), "ValueError")

    def test_missing_fixture_is_a_class(self):
        fx = wcsdiff.parse_oracle(ORACLE)["wcsconv/inputs/b.head"]
        r = wcsdiff.compare_fixture(fx, Path("/nonexistent"))
        self.assertEqual(r.cls, "MISSING")
        self.assertIn("b.head", r.note)


class TestCompare(unittest.TestCase):
    ROOT = Path(__file__).resolve().parent / "fixtures"

    def _fixture(self, relpath):
        text = (self.ROOT / "oracle" / "headers.oracle").read_text()
        return wcsdiff.parse_oracle(text)[relpath]

    def test_units_conversion(self):
        out = wcsdiff.to_oracle_units(np.array([1.0e9]), "Hz", "GHz")
        np.testing.assert_allclose(out, [1.0])
        self.assertIsNone(wcsdiff.to_oracle_units(np.array([1.0]), "Hz", "furlongs"))
        np.testing.assert_allclose(wcsdiff.to_oracle_units(np.array([2.0]), "", "-"), [2.0])

    def test_sky_separation(self):
        sep = wcsdiff.sky_sep_arcsec(
            np.array([0.0]), np.array([0.0]), np.array([math.radians(1 / 3600)]), np.array([0.0])
        )
        np.testing.assert_allclose(sep, [1.0], rtol=1e-9)

    def test_sky_header_agrees(self):
        r = wcsdiff.compare_fixture(self._fixture("wcsconv/inputs/cobe.head"), self.ROOT)
        self.assertEqual(r.cls, "AGREE", r.note)
        self.assertLess(r.sky_arcsec, wcsdiff.SKY_ARCSEC)

    def test_offset_header_is_offset_class(self):
        r = wcsdiff.compare_fixture(self._fixture("wcsconv/inputs/offset-sky.head"), self.ROOT)
        self.assertEqual(r.cls, "OFFSET")

    def test_wcslib_reject_carries_message(self):
        r = wcsdiff.compare_fixture(self._fixture("wcsconv/inputs/tnx.head"), self.ROOT)
        self.assertEqual(r.cls, "WCSLIB_REJECT")
        self.assertTrue(r.note)

    def test_mask_mismatch_is_counted(self):
        fx = wcsdiff.parse_oracle(ORACLE)["wcsconv/inputs/a.head"]
        ast_out = fx.forward.outputs
        wcs_out = np.array([[0.5, 0.25], [0.1, 0.1]])  # wcslib valid where AST is BAD
        r = wcsdiff.Result("a")
        wcsdiff.compare_forward(r, fx, ast_out, wcs_out)
        self.assertEqual(r.mask_diff, 1)
        self.assertEqual(wcsdiff.classify(r, set()), "MASK")

    def test_axis_mismatch_is_axes_class(self):
        fx = wcsdiff.parse_oracle(ORACLE)["wcsconv/inputs/a.head"]
        self.assertEqual(wcsdiff.axes_flag(fx, naxis=3, lng=0, lat=1), "AXES")
        self.assertEqual(wcsdiff.axes_flag(fx, naxis=2, lng=1, lat=0), "AXES")
        self.assertIsNone(wcsdiff.axes_flag(fx, naxis=2, lng=0, lat=1))

    def test_unparseable_unit_is_units_class(self):
        text = ORACLE.replace("lon|rad lat|rad", "spec|10**(-3)_W other|-")
        fx = wcsdiff.parse_oracle(text)["wcsconv/inputs/a.head"]
        r = wcsdiff.Result("a")
        flag = wcsdiff.convert_other_axes(r, fx, ["Hz", ""], np.array([[1.0, 2.0], [3.0, 4.0]]))
        self.assertEqual(flag, "UNITS")
        self.assertIn("10**(-3) W", r.note)

    def test_no_convergence_is_reported(self):
        from astropy.wcs import NoConvergence

        class Stub:
            def all_world2pix(self, world, origin):
                raise NoConvergence("stub")

        pix, note = wcsdiff.inverse_pixels(Stub(), np.array([[1.0, 2.0]]))
        self.assertTrue(np.isnan(pix).all())
        self.assertIn("converge", note)


class TestTables(unittest.TestCase):
    """Headers whose axes are described by a look-up table."""

    # Pixel 3 is half way between the last two entries of each table.
    HEAD = """CTYPE1  = 'DEC--TAB'
CTYPE2  = 'RA---TAB'
CRPIX1  = 1.0
CRPIX2  = 1.0
CRVAL1  = 1.0
CRVAL2  = 1.0
CDELT1  = 1.0
CDELT2  = 1.0
PS1_0   = 'WCS-TAB'
PS1_1   = 'COORDS1'
PS1_2   = 'INDEX1'
PS2_0   = 'WCS-TAB'
PS2_1   = 'COORDS2'
PS2_2   = 'INDEX2'
"""
    TABLE = """WCS-TAB
COORDS1 1 3
10 20 40
INDEX1 3
1 2 4
COORDS2 1 3
100 120 160
INDEX2 3
1 2 4
"""

    def _compare(self, dec, ra, table):
        oracle = (
            "[t.head  nin=2 nout=2 dir=forward]\n# axes: lat|rad lon|rad\n"
            f"  3 3  {math.radians(dec)!r} {math.radians(ra)!r}\n"
        )
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "t.head").write_text(self.HEAD)
            if table:
                (root / "t.tab").write_text(self.TABLE)
            return wcsdiff.compare_fixture(wcsdiff.parse_oracle(oracle)["t.head"], root)

    def test_table_is_used(self):
        r = self._compare(30.0, 140.0, table=True)
        self.assertEqual(r.cls, "AGREE", r.note)

    def test_wrong_position_differs(self):
        self.assertEqual(self._compare(30.0, 140.001, table=True).cls, "DIFF")

    def test_missing_table_is_rejected(self):
        self.assertEqual(self._compare(30.0, 140.0, table=False).cls, "WCSLIB_REJECT")


class TestCli(unittest.TestCase):
    def _main(self, value, *options):
        """The exit status for a header that gives 5.0, compared with ``value``."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "x.head").write_text(
                "CTYPE1  = 'DIST'\nCRPIX1  = 1.0\nCRVAL1  = 4.0\nCDELT1  = 1.0\n"
            )
            (root / "x.oracle").write_text(
                f"[x.head  nin=1 nout=1 dir=forward]\n# axes: other|-\n  2  {value!r}\n"
            )
            argv = ["--root", tmp, "--oracle", str(root / "x.oracle"), *options]
            with contextlib.redirect_stdout(io.StringIO()):
                return wcsdiff.main(argv)

    def test_require_agreement(self):
        self.assertEqual(self._main(5.0, "--require-agreement"), 0)
        self.assertEqual(self._main(5.0 + 1e-6), 0)
        self.assertEqual(self._main(5.0 + 1e-6, "--require-agreement"), 1)

    def test_other_rel_changes_the_threshold(self):
        value = 5.0 + 1e-6
        self.assertEqual(self._main(value, "--require-agreement", "--other-rel", "1e-6"), 0)
        self.assertEqual(self._main(value, "--require-agreement", "--other-rel", "1e-7"), 1)

    def test_require_agreement_needs_a_header(self):
        with tempfile.TemporaryDirectory() as tmp:
            oracle = Path(tmp) / "empty.oracle"
            oracle.write_text("# transform oracle\n")
            argv = ["--root", tmp, "--oracle", str(oracle), "--require-agreement"]
            with contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(wcsdiff.main(argv), 1)

    def test_check_reports_class_change_and_row_mismatch(self):
        results = [wcsdiff.Result("a.head", cls="AGREE"), wcsdiff.Result("b.head", cls="DIFF")]
        expected = {"a.head": ("DIFF", "was different"), "c.head": ("AGREE", "")}
        problems = wcsdiff.check_expected(results, expected)
        self.assertEqual(len(problems), 3)
        self.assertTrue(any("a.head" in p and "DIFF" in p and "AGREE" in p for p in problems))
        self.assertTrue(any("b.head" in p for p in problems))
        self.assertTrue(any("c.head" in p for p in problems))

    def test_write_expected_keeps_notes(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "expected.txt"
            p.write_text("# header\na.head | AGREE | 0 | 0 | 0 | 0 | keep me\n")
            wcsdiff.write_expected([wcsdiff.Result("a.head", cls="DIFF", sky_arcsec=3.0)], p)
            row = [l for l in p.read_text().splitlines() if l.startswith("a.head")][0]
            self.assertIn("DIFF", row)
            self.assertTrue(row.endswith("keep me"))
            self.assertEqual(wcsdiff.load_expected(p)["a.head"], ("DIFF", "keep me"))

    def test_format_row(self):
        row = wcsdiff.format_row(wcsdiff.Result("x.head", cls="DIFF", sky_arcsec=1.23456e-5, inv_px=math.inf))
        self.assertEqual(row, "x.head | DIFF | 1.23e-05 | 0 | inf | 0")


class TestMinors(unittest.TestCase):
    def test_relative_metric_scales_by_axis(self):
        # wcslib gives exactly zero at one point: judged against the axis's
        # magnitude, not against zero, so 1e-12 against 0 is not a divergence.
        text = ORACLE.replace("lon|rad lat|rad", "spec|Hz other|-")
        fx = wcsdiff.parse_oracle(text)["wcsconv/inputs/a.head"]
        ast_out = np.array([[1e-12, 5.0], [1e9, 5.0]])
        wcs_out = np.array([[0.0, 5.0], [1e9, 5.0]])
        r = wcsdiff.Result("a")
        wcsdiff.compare_forward(r, fx, ast_out, wcs_out)
        self.assertLess(r.other_rel, wcsdiff.OTHER_REL)
        self.assertTrue(math.isfinite(r.other_rel))
        # A whole axis at zero on one side and not the other is a divergence.
        r = wcsdiff.Result("a")
        wcsdiff.compare_forward(r, fx, np.array([[1.0, 5.0], [2.0, 5.0]]), np.array([[0.0, 5.0], [0.0, 5.0]]))
        self.assertGreaterEqual(r.other_rel, 1.0)

    def test_nometa_outranks_native(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "wcsconv" / "inputs").mkdir(parents=True)
            (root / "wcsconv" / "inputs" / "b.head").write_text("BEGAST  = 'Begin Frame'\n")
            fx = wcsdiff.parse_oracle(ORACLE)["wcsconv/inputs/b.head"]  # no axes line
            self.assertEqual(wcsdiff.compare_fixture(fx, root).cls, "NOMETA")

    def test_malformed_row_names_the_section(self):
        bad = ORACLE.replace("  2 2  BAD BAD", "  2 2  BAD")
        with self.assertRaises(ValueError) as cm:
            wcsdiff.parse_oracle(bad)
        self.assertIn("wcsconv/inputs/a.head", str(cm.exception))

    def test_empty_section_is_not_agreement(self):
        # A header that exists in the fixture tree, with an empty forward section.
        text = ORACLE.replace("  1 1  0.5 0.25\n  2 2  BAD BAD\n", "").replace(
            "wcsconv/inputs/a.head", "wcsconv/inputs/cobe.head"
        )
        fx = wcsdiff.parse_oracle(text)["wcsconv/inputs/cobe.head"]
        self.assertEqual(fx.forward.inputs.shape[0], 0)
        r = wcsdiff.compare_fixture(fx, Path(__file__).resolve().parent / "fixtures")
        self.assertEqual(r.cls, "NOMETA")
        self.assertIn("no rows", r.note)

    def test_metric_moved_ignores_noise(self):
        self.assertFalse(wcsdiff.metric_moved("1e-10", "2e-10", wcsdiff.SKY_ARCSEC))
        self.assertFalse(wcsdiff.metric_moved("0", "1e-12", wcsdiff.SKY_ARCSEC))
        self.assertTrue(wcsdiff.metric_moved("1e-10", "6e-07", wcsdiff.SKY_ARCSEC))
        self.assertTrue(wcsdiff.metric_moved("1e-10", "5e-09", wcsdiff.SKY_ARCSEC))
        self.assertTrue(wcsdiff.metric_moved("inf", "0.5", wcsdiff.INV_PX))
        self.assertFalse(wcsdiff.metric_moved("3", "3", 1))

    def test_worst_points_are_unique_pixels(self):
        text = ORACLE.replace("  1 1  0.5 0.25\n", "  1 1  0.5 0.25\n  1 1  0.5 0.25\n  3 3  0.5 0.25\n")
        fx = wcsdiff.parse_oracle(text)["wcsconv/inputs/a.head"]
        ast_out = fx.forward.outputs
        wcs_out = ast_out + 1e-6
        r = wcsdiff.Result("a")
        wcsdiff.compare_forward(r, fx, ast_out, wcs_out)
        pixels = [w.split(":")[0] for w in r.worst]
        self.assertEqual(len(pixels), len(set(pixels)))


if __name__ == "__main__":
    unittest.main()
