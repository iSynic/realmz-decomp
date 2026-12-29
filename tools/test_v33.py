#!/usr/bin/env python3
"""
Automated verification test suite for all 14 Realmz 3.3 game CODE segments
(CODE 2..12 and CODE 14..16, 375 spec entries / 377 functions across 37 THINK C 5.0.1 units).
"""

from __future__ import annotations

import json
import unittest
from pathlib import Path

import build_thinkc5
import match_segment

SRC_DIR = Path("versions/3.3/src")
HARNESS_DIR = Path("versions/3.3/harness")
EXTRACTED_33 = Path("extracted_33")
OUT_DIR = Path("build/v33")


def _run_unit(
    seg_id: int,
    stem: str,
    *,
    has_part2: bool = False,
    expected_reports: int | None = None,
) -> dict[str, dict]:
    spec_path = HARNESS_DIR / f"{stem}_spec.json"
    specs = json.loads(spec_path.read_text(encoding="utf-8"))
    src2 = (HARNESS_DIR / f"{stem}_part2.c") if has_part2 else None
    _, reports = match_segment.match_segment_spec(
        seg_id,
        HARNESS_DIR / f"{stem}_segment.c",
        HARNESS_DIR / f"{stem}_stubs.c",
        specs,
        OUT_DIR / f"{stem}_out.rsrc",
        src2_path=src2,
        extracted_dir=EXTRACTED_33,
        show_diffs=False,
    )
    want = len(specs) if expected_reports is None else expected_reports
    if len(reports) != want:
        raise AssertionError(f"{stem}: expected {want} funcs, got {len(reports)}")
    return {r["name"]: r for r in reports}


class TestRealmz33Segments(unittest.TestCase):
    def _require_toolchain(self) -> None:
        if not EXTRACTED_33.exists():
            self.skipTest(f"extracted_33 not found at {EXTRACTED_33}")
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")

    def _assert_exact(self, by_name: dict[str, dict], seg_label: str, names: tuple[str, ...]) -> None:
        for nm in names:
            self.assertIn(nm, by_name, f"{seg_label}: missing {nm}")
            self.assertTrue(
                by_name[nm]["exact_match"],
                f"{seg_label} {nm} regressed: {by_name[nm]['match_percent']}%",
            )

    def _assert_pcrel(
        self, by_name: dict[str, dict], seg_label: str, checks: dict[str, float]
    ) -> None:
        for nm, min_pct in checks.items():
            self.assertIn(nm, by_name, f"{seg_label}: missing {nm}")
            self.assertEqual(
                by_name[nm]["reb_len"],
                by_name[nm]["orig_len"],
                f"{seg_label} {nm} length changed: {by_name[nm]['reb_len']} vs {by_name[nm]['orig_len']}",
            )
            self.assertGreaterEqual(
                by_name[nm]["match_percent"],
                min_pct,
                f"{seg_label} {nm} regressed: {by_name[nm]['match_percent']}% < {min_pct}%",
            )

    def test_v33_all_c_sources_thinkc5_limits(self) -> None:
        src_c_files = sorted(SRC_DIR.glob("*.c"))
        harness_c_files = sorted(HARNESS_DIR.glob("*.c"))
        self.assertGreaterEqual(len(src_c_files), 250)
        self.assertGreaterEqual(len(harness_c_files), 50)
        for p in src_c_files + harness_c_files:
            sz = p.stat().st_size
            self.assertLess(sz, 32768, f"{p} exceeds THINK C 5.0.1 32 KB limit ({sz} B)")
            txt = p.read_text(encoding="utf-8", errors="replace")
            for lineno, ln in enumerate(txt.splitlines(), 1):
                self.assertFalse(
                    "//" in ln and "://" not in ln,
                    f"{p}:{lineno} contains C++ // comment (forbidden in THINK C 5.0.1 C89)",
                )

    def test_v33_spec_inventory(self) -> None:
        specs = sorted(HARNESS_DIR.glob("*_spec.json"))
        self.assertEqual(len(specs), 37)
        total = sum(len(json.loads(p.read_text(encoding="utf-8"))) for p in specs)
        self.assertEqual(total, 375)

    def test_v33_code02_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(2, "code02_a", has_part2=True)
        b = _run_unit(2, "code02_b", has_part2=True)
        self.assertEqual(len(a) + len(b), 10)
        self._assert_exact(a, "CODE 2A", ("actionpicker", "bodyfield"))
        self._assert_exact(b, "CODE 2B", ("updatebootymoney", "checkpirate"))

    def test_v33_code03_match(self) -> None:
        self._require_toolchain()
        a1 = _run_unit(3, "code03_a1")
        a2 = _run_unit(3, "code03_a2")
        b = _run_unit(3, "code03_b")
        c = _run_unit(3, "code03_c")
        self.assertEqual(len(a1) + len(a2) + len(b) + len(c), 19)
        self._assert_exact(a1, "CODE 3A1", ("showspelllist", "drawquickslot"))
        self._assert_exact(b, "CODE 3B", ("checkmoney",))
        self._assert_pcrel(b, "CODE 3B", {"nexttarget": 95.0})
        self._assert_exact(c, "CODE 3C", ("chooseclass", "combaterror"))

    def test_v33_code04_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(4, "code04_a")
        b = _run_unit(4, "code04_b")
        c = _run_unit(4, "code04_c")
        self.assertEqual(len(a) + len(b) + len(c), 9)
        self._assert_exact(
            c, "CODE 4C", ("checkdelay", "delay", "Display", "drawbody", "dropitem")
        )
        self._assert_pcrel(c, "CODE 4C", {"combatinfo": 96.0})

    def test_v33_code05_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(5, "code05_a")
        b = _run_unit(5, "code05_b")
        c = _run_unit(5, "code05_c")
        d = _run_unit(5, "code05_d")
        self.assertEqual(len(a) + len(b) + len(c) + len(d), 23)
        self._assert_exact(a, "CODE 5A", ("combatupdate",))
        self._assert_exact(
            b,
            "CODE 5B",
            (
                "fastplot",
                "fileprep",
                "flashrange",
                "loaddoor",
                "loaddoor2",
                "savedoor2",
                "flashmessage",
                "getbattleorder",
                "getchoice",
                "getselection",
            ),
        )
        self._assert_pcrel(b, "CODE 5B", {"getscroll": 95.0})
        self._assert_exact(d, "CODE 5D", ("getword", "Gender", "heal", "iconselect", "inwindow"))

    def test_v33_code06_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(6, "code06_a")
        b = _run_unit(6, "code06_b", has_part2=True)
        self.assertEqual(len(a) + len(b), 15)
        self._assert_exact(
            b,
            "CODE 6B",
            (
                "loadlog",
                "savelog",
                "loaditem",
                "loadland",
                "loadpixmap",
                "loadspell2",
                "loadspell",
                "makescroll",
                "fastplotmap",
                "setspellsmenu",
            ),
        )

    def test_v33_code07_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(7, "code07_a", has_part2=True)
        b = _run_unit(7, "code07_b")
        self.assertEqual(len(a) + len(b), 7)
        self._assert_exact(
            a, "CODE 7A", ("modify", "cancast", "itemcost", "moveicon", "moveparty", "scrolltext")
        )

    def test_v33_code08_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(8, "code08_a", has_part2=True)
        b = _run_unit(8, "code08_b", has_part2=True)
        c = _run_unit(8, "code08_c", has_part2=True)
        self.assertEqual(len(a) + len(b) + len(c), 25)
        self._assert_pcrel(a, "CODE 8A", {"Name": 98.0})
        self._assert_exact(
            b,
            "CODE 8B",
            (
                "number",
                "partyloss",
                "placemonster",
                "ploticon",
                "ploticon3",
                "plotitem",
                "plotportrait",
                "updateport",
                "addcharlist",
                "deletechar",
                "poolmoney",
                "pickportrait",
                "yesno",
                "choice2",
            ),
        )
        self._assert_pcrel(b, "CODE 8B", {"picklock": 97.0})
        self._assert_pcrel(c, "CODE 8C", {"pickrace": 98.0, "pickclass": 98.0})
        self._assert_exact(c, "CODE 8C", ("removeitem",))

    def test_v33_code09_match(self) -> None:
        self._require_toolchain()
        # checkdemo + checkscenarios are frameless and merge with scatter in split_code_functions
        r = _run_unit(9, "code09", has_part2=True, expected_reports=26)
        self._assert_exact(
            r,
            "CODE 9",
            (
                "saveland",
                "direction",
                "save_0b38",
                "Rand",
                "DialogNumLong",
                "DialogNum",
                "DialogStr",
                "seg09_15ae",
            ),
        )
        self.assertEqual(r["scatter"]["reb_len"], 410 + 70 + 138)

    def test_v33_code10_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(10, "code10_a", has_part2=True)
        b = _run_unit(10, "code10_b", has_part2=True)
        self.assertEqual(len(a) + len(b), 25)
        self._assert_exact(
            a,
            "CODE 10A",
            ("showspellinfo", "spellinfoupdate", "ShowStats", "spelleffect", "spelltargets"),
        )
        self._assert_pcrel(a, "CODE 10A", {"spelllist": 98.0, "swap": 99.0})
        self._assert_exact(
            b,
            "CODE 10B",
            ("plotwall", "tickcheck", "downbutton", "upbutton", "tomissle", "missileset"),
        )
        self._assert_pcrel(b, "CODE 10B", {"temple": 95.0, "finddxdy": 99.0})

    def test_v33_code11_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(11, "code11_a", has_part2=True)
        b = _run_unit(11, "code11_b")
        c = _run_unit(11, "code11_c", has_part2=True)
        self.assertEqual(len(a) + len(b) + len(c), 53)
        self._assert_exact(
            a,
            "CODE 11A",
            (
                "getversion",
                "MenuInit",
                "cleartarget",
                "pict",
                "string",
                "tween",
                "twixt",
                "randrange",
                "movecalc",
                "strength",
                "GetDialogNum",
                "xy",
                "setfiletype",
                "setfilekind",
                "scrollitems",
            ),
        )
        self._assert_pcrel(
            a,
            "CODE 11A",
            {
                "updatemonstermenu": 95.0,
                "loadextracode": 94.0,
                "updateprep": 95.0,
                "scratch": 99.0,
                "scratch2": 99.0,
            },
        )
        self._assert_exact(
            b,
            "CODE 11B",
            ("clearshoptext", "checkstat", "drawline", "makepath", "saveback", "restoreback"),
        )
        self._assert_pcrel(
            b,
            "CODE 11B",
            {
                "showgold": 95.0,
                "drawparty": 87.0,
                "updatepartyselect": 90.0,
                "centeronwho": 94.0,
                "quitgame": 95.0,
            },
        )
        self._assert_exact(
            c, "CODE 11C", ("updatemoney", "updatearrow", "updatecharinfo", "updatelight")
        )
        self._assert_pcrel(
            c,
            "CODE 11C",
            {
                "updatebooty": 95.0,
                "updatechar": 95.0,
                "updatecharshort": 95.0,
                "updatecontrols": 94.0,
                "updatefat": 95.0,
                "updatepictbox": 95.0,
                "updatespell": 95.0,
            },
        )

    def test_v33_code12_match(self) -> None:
        self._require_toolchain()
        # selectmusic + sound + showitemstats merge in split_code_functions (frameless boundary)
        r = _run_unit(12, "code12", has_part2=True, expected_reports=16)
        self._assert_exact(
            r,
            "CODE 12",
            ("centercursor", "openmain", "allocbuffers", "memout", "quiet"),
        )
        self._assert_pcrel(
            r,
            "CODE 12",
            {"realmz_main": 95.0, "MainLoop": 95.0, "selectportrait": 95.0},
        )

    def test_v33_code14_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(14, "code14_a", has_part2=True)
        b = _run_unit(14, "code14_b", has_part2=True)
        self.assertEqual(len(a) + len(b), 18)
        self._assert_exact(
            a,
            "CODE 14A",
            ("GWorldInit", "HideMenuBar+ShowMenuBar", "updatecompass", "UpdateWindow", "Render"),
        )
        self._assert_exact(
            b,
            "CODE 14B",
            ("Copy_Part_Of_String", "printstat", "getappname", "createpref"),
        )
        self._assert_pcrel(b, "CODE 14B", {"savepref": 95.0})

    def test_v33_code15_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(15, "code15_a", has_part2=True)
        b = _run_unit(15, "code15_b", has_part2=True)
        c = _run_unit(15, "code15_c")
        self.assertEqual(len(a) + len(b) + len(c), 35)
        self._assert_exact(a, "CODE 15A", ("monsterupdate",))
        self._assert_exact(b, "CODE 15B", ("cansee",))
        self._assert_exact(c, "CODE 15C", ("emptyque", "lookupicon"))

    def test_v33_code16_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(16, "code16_a", has_part2=True)
        b = _run_unit(16, "code16_b", has_part2=True)
        c = _run_unit(16, "code16_c")
        d = _run_unit(16, "code16_d")
        e = _run_unit(16, "code16_e")
        self.assertEqual(len(a) + len(b) + len(c) + len(d) + len(e), 90)
        self._assert_exact(a, "CODE 16A", ("thiefenc", "encounter"))
        self._assert_exact(b, "CODE 16B", ("fade_gamma", "show_splash", "delay", "GetMADCommand"))
        self._assert_pcrel(b, "CODE 16B", {"SampleStereo16": 95.0, "SampleStereo8": 95.0})
        self._assert_exact(c, "CODE 16C", ("MADIdentity",))
        self._assert_pcrel(c, "CODE 16C", {"MADLoadMusicRsrc": 95.0, "MADLoadMusicPtr": 89.0})
        self._assert_pcrel(
            d,
            "CODE 16D",
            {"SampleInt16": 95.0, "SampleInt16Multi": 95.0, "SampleInt8": 93.0, "SampleInt8Multi": 95.0},
        )
        self._assert_exact(e, "CODE 16E", ("CreateSndChannel", "GetSoundHeaderLen"))
        self._assert_pcrel(e, "CODE 16E", {"LoadMODFile": 95.0})


if __name__ == "__main__":
    unittest.main()
