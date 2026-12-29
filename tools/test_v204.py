#!/usr/bin/env python3
"""
Automated verification test suite for all 12 Realmz 2.0.4 game CODE segments
(CODE 2..12 and CODE 17, 241/241 functions across 24 THINK C 5.0.1 units).
"""

from __future__ import annotations

import json
import unittest
from pathlib import Path

import build_thinkc5
import match_segment

SRC_DIR = Path("versions/2.0.4/src")
HARNESS_DIR = Path("versions/2.0.4/harness")
EXTRACTED_204 = Path("extracted_204")
OUT_DIR = Path("build/v204")


def _run_unit(seg_id: int, stem: str, *, has_part2: bool = False) -> dict[str, dict]:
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
        extracted_dir=EXTRACTED_204,
        show_diffs=False,
    )
    if len(reports) != len(specs):
        raise AssertionError(f"{stem}: expected {len(specs)} funcs, got {len(reports)}")
    return {r["name"]: r for r in reports}


class TestRealmz204Segments(unittest.TestCase):
    def _require_toolchain(self) -> None:
        if not EXTRACTED_204.exists():
            self.skipTest(f"extracted_204 not found at {EXTRACTED_204}")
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

    def test_v204_all_c_sources_thinkc5_limits(self) -> None:
        src_c_files = sorted(SRC_DIR.glob("*.c"))
        harness_c_files = sorted(HARNESS_DIR.glob("*.c"))
        self.assertGreaterEqual(len(src_c_files), 100)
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

    def test_v204_spec_inventory(self) -> None:
        specs = sorted(HARNESS_DIR.glob("*_spec.json"))
        self.assertEqual(len(specs), 24)
        total = sum(len(json.loads(p.read_text(encoding="utf-8"))) for p in specs)
        self.assertEqual(total, 241)

    def test_v204_code02_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(2, "code02_a", has_part2=True)
        b = _run_unit(2, "code02_b", has_part2=True)
        self.assertEqual(len(a) + len(b), 10)
        self._assert_exact(a, "CODE 2A", ("actionpicker", "attack", "beast"))
        self._assert_pcrel(a, "CODE 2A", {"attack2": 99.5})
        self._assert_exact(b, "CODE 2B", ("updatebootymoney", "cansee"))

    def test_v204_code03_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(3, "code03_a")
        b = _run_unit(3, "code03_b")
        c = _run_unit(3, "code03_c")
        d = _run_unit(3, "code03_d")
        self.assertEqual(len(a) + len(b) + len(c) + len(d), 20)
        self._assert_exact(a, "CODE 3A", ("showspelllist",))
        self._assert_exact(b, "CODE 3B", ("checkmoney", "checkrange"))
        self._assert_pcrel(b, "CODE 3B", {"nexttarget": 97.0})
        self._assert_exact(c, "CODE 3C", ("chooseclass", "combaterror"))

    def test_v204_code04_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(4, "code04_a")
        b = _run_unit(4, "code04_b", has_part2=True)
        self.assertEqual(len(a) + len(b), 14)
        self._assert_pcrel(a, "CODE 4A", {"combatchoice": 99.0})
        self._assert_exact(
            b,
            "CODE 4B",
            (
                "checkdelay",
                "combatupdate",
                "delay",
                "Display",
                "drawbody",
                "dropitem",
                "thiefenc",
                "encounter",
                "encounter2",
            ),
        )
        self._assert_pcrel(b, "CODE 4B", {"combatinfo": 96.0, "combatsetup": 99.5})

    def test_v204_code05_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(5, "code05_a")
        b = _run_unit(5, "code05_b")
        c = _run_unit(5, "code05_c")
        self.assertEqual(len(a) + len(b) + len(c), 20)
        self._assert_exact(
            a,
            "CODE 5A",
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
                "getscroll",
                "getselection",
            ),
        )
        self._assert_pcrel(b, "CODE 5B", {"getup": 98.0})
        self._assert_exact(c, "CODE 5C", ("getword", "Gender", "heal", "iconselect", "inwindow"))

    def test_v204_code06_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(6, "code06_a")
        b = _run_unit(6, "code06_b", has_part2=True)
        self.assertEqual(len(a) + len(b), 16)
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
        self._assert_pcrel(b, "CODE 6B", {"iteminfo": 98.0})

    def test_v204_code07_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(7, "code07_a")
        b = _run_unit(7, "code07_b", has_part2=True)
        c = _run_unit(7, "code07_c", has_part2=True)
        self.assertEqual(len(a) + len(b) + len(c), 30)
        self._assert_exact(
            a,
            "CODE 7A",
            (
                "cleartarget",
                "pict",
                "string",
                "tween",
                "twixt",
                "randrange",
                "updateprep",
                "movecalc",
                "strength",
                "GetDialogNum",
                "xy",
                "setfiletype",
                "setfilekind",
            ),
        )
        self._assert_pcrel(a, "CODE 7A", {"loadextracode": 95.0, "preferences": 99.5})
        self._assert_exact(
            b,
            "CODE 7B",
            ("scrollitems", "scratch", "modify", "cancast", "itemcost", "movemonster", "moveparty"),
        )
        self._assert_pcrel(b, "CODE 7B", {"moveicon": 98.0, "Name": 99.0})

    def test_v204_code08_match(self) -> None:
        self._require_toolchain()
        r = _run_unit(8, "code08", has_part2=True)
        self.assertEqual(len(r), 22)
        self._assert_exact(
            r,
            "CODE 8",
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
                "pickrace",
                "reduce",
                "pickclass",
                "removeitem",
            ),
        )
        self._assert_pcrel(r, "CODE 8", {"partyselect": 99.5, "resolvespell": 99.5, "picklock": 97.5})

    def test_v204_code09_match(self) -> None:
        self._require_toolchain()
        r = _run_unit(9, "code09", has_part2=True)
        self.assertEqual(len(r), 27)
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
                "scatter",
                "showcharge2",
                "seg09_2396",
                "warn",
            ),
        )
        self._assert_pcrel(r, "CODE 9", {"showspecial": 96.0})

    def test_v204_code10_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(10, "code10_a", has_part2=True)
        b = _run_unit(10, "code10_b", has_part2=True)
        self.assertEqual(len(a) + len(b), 25)
        self._assert_exact(
            a,
            "CODE 10A",
            (
                "showresults",
                "showspellinfo",
                "spellinfoupdate",
                "ShowStats",
                "spelleffect",
                "spelltargets",
            ),
        )
        self._assert_pcrel(a, "CODE 10A", {"spelllist": 98.0, "swap": 99.0})
        self._assert_exact(
            b,
            "CODE 10B",
            ("plotwall", "tickcheck", "downbutton", "upbutton", "missileset"),
        )
        self._assert_pcrel(b, "CODE 10B", {"temple": 98.0, "textbox": 95.0, "finddxdy": 99.0})

    def test_v204_code11_match(self) -> None:
        self._require_toolchain()
        a = _run_unit(11, "code11_a")
        b = _run_unit(11, "code11_b")
        self.assertEqual(len(a) + len(b), 26)
        self._assert_exact(
            a,
            "CODE 11A",
            (
                "SetupFade",
                "CalcFadeStep",
                "FadeOut",
                "FadeIn",
                "FadeBlack",
                "CleanupFade",
                "FadeScreen",
                "getversion",
                "MenuInit",
                "updatemonstermenu",
                "updatemoney",
                "updatearrow",
                "updatebooty",
            ),
        )
        self._assert_exact(
            b,
            "CODE 11B",
            (
                "updatecharinfo",
                "updatecontrols",
                "updatefat",
                "updatelight",
                "updatepictbox",
                "updatespell",
                "viewcharacter",
                "setfree",
            ),
        )
        self._assert_pcrel(b, "CODE 11B", {"updatechar": 99.5, "updatecharshort": 99.0, "wear": 99.5})

    def test_v204_code12_match(self) -> None:
        self._require_toolchain()
        r = _run_unit(12, "code12", has_part2=True)
        self.assertEqual(len(r), 26)
        self._assert_exact(
            r,
            "CODE 12",
            (
                "MainLoop",
                "showgold",
                "openmain",
                "updatemain",
                "allocbuffers",
                "drawparty",
                "updatepartyselect",
                "centeronwho",
                "memout",
                "checkstat",
                "initbuffers",
                "drawline",
                "quitgame",
                "makepath",
                "saveback",
                "restoreback",
                "quiet",
            ),
        )
        self._assert_pcrel(r, "CODE 12", {"realmz_main": 95.0, "selectportrait": 98.0})

    def test_v204_code17_match(self) -> None:
        self._require_toolchain()
        r = _run_unit(17, "code17")
        self.assertEqual(len(r), 5)
        self._assert_exact(r, "CODE 17", ("updatecompass", "UpdateWindow", "Render", "GWorldInit"))


if __name__ == "__main__":
    unittest.main()
