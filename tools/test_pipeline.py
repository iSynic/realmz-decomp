#!/usr/bin/env python3
"""
Automated verification test suite for the Realmz 1.2.2 decompilation pipeline.
"""

from __future__ import annotations

import json
import struct
import unittest
from pathlib import Path

import thinkc_unpack
import thinkc_to_elf
import segment_diff
import build_thinkc5


class TestRealmz122Pipeline(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.rsrc_path = Path("Ref/Realmz 1.2.2/Realmz 1.2.2.rsrc")
        cls.extracted_dir = Path("extracted")
        cls.elf_path = Path("build/realmz_122.elf")
        cls.manifest = json.loads((cls.extracted_dir / "manifest.json").read_text(encoding="utf-8"))

    def test_code_segments_inventory(self) -> None:
        # 15 CODE resources total (CODE 0 + 14 segments CODE 1..16 excluding 12, 14)
        code_files = sorted((self.extracted_dir / "code").glob("CODE_*.bin"))
        self.assertEqual(len(code_files), 15)
        total_bytes = sum(p.stat().st_size for p in code_files)
        self.assertEqual(total_bytes, 237018)
        self.assertEqual(len(self.manifest["segments"]), 14)

    def test_globals_decompression_and_drel(self) -> None:
        globals_buf = (self.extracted_dir / "relocated" / "globals_below_a5.bin").read_bytes()
        self.assertEqual(len(globals_buf), 72292)
        self.assertEqual(self.manifest["below_a5_size"], 72292)
        self.assertEqual(self.manifest["data0_size"], 10806)
        self.assertEqual(self.manifest["zero0_size"], 668)
        self.assertEqual(self.manifest["drel0_count"], 20)
        # Verify signature Realmz 1.2.2 strings survived ZERO decompression intact
        self.assertIn(b"Fantasoft Inc.", globals_buf)
        self.assertIn(b"Sorry, this monitor must be set to display 256 colors.", globals_buf)
        self.assertIn(b":Scenarios:City of Bywater:Scenario", globals_buf)
        # Verify all DREL relocated values point into valid A5 global/above-A5 range
        a5 = self.manifest["a5_base"]
        for d in self.manifest["drel_entries"]:
            self.assertGreaterEqual(d["new_val"], a5 - 72292)
            self.assertLess(d["new_val"], a5 + self.manifest["above_a5_size"])

    def test_crel_relocations_in_bounds(self) -> None:
        a5 = self.manifest["a5_base"]
        lo = a5 - self.manifest["below_a5_size"]
        hi = a5 + self.manifest["above_a5_size"]
        total_crel = 0
        for seg in self.manifest["segments"]:
            if seg["crel_count"] > 0:
                total_crel += seg["crel_count"]
                self.assertGreaterEqual(seg["crel_min_target"], lo, f"CODE {seg['id']} CREL underflow")
                self.assertLess(seg["crel_max_target"], hi, f"CODE {seg['id']} CREL overflow")
        self.assertEqual(total_crel, 14234)

    def test_jump_table_targets_valid(self) -> None:
        self.assertEqual(self.manifest["jt_count"], 249)
        seg_ranges = {s["id"]: (s["vaddr"], s["vaddr"] + s["size"]) for s in self.manifest["segments"]}
        for jt in self.manifest["jump_table"]:
            lo, hi = seg_ranges[jt["seg_id"]]
            self.assertGreaterEqual(jt["target_vaddr"], lo)
            self.assertLess(jt["target_vaddr"], hi)

    def test_elf_structure(self) -> None:
        elf = self.elf_path.read_bytes()
        self.assertEqual(elf[:4], b"\x7fELF")
        ei_class, ei_data = elf[4], elf[5]
        self.assertEqual(ei_class, 1)  # ELF32
        self.assertEqual(ei_data, 2)   # Big-endian
        e_type, e_machine = struct.unpack_from(">HH", elf, 16)
        self.assertEqual(e_type, 2)    # ET_EXEC
        self.assertEqual(e_machine, 4) # EM_68K

    def test_segment_diff_exact_and_mismatch(self) -> None:
        c13 = (self.extracted_dir / "code" / "CODE_13.bin").read_bytes()
        self.assertEqual(len(c13), 334)
        res_ok = segment_diff.diff_segments(c13, c13)
        self.assertTrue(res_ok["exact_match"])
        self.assertEqual(res_ok["matched_bytes"], 334)
        self.assertEqual(res_ok["match_percent"], 100.0)

        mutated = bytearray(c13)
        mutated[10] ^= 0xFF
        res_bad = segment_diff.diff_segments(c13, bytes(mutated))
        self.assertFalse(res_bad["exact_match"])
        self.assertEqual(res_bad["mismatched_bytes"], 1)
        self.assertEqual(res_bad["diff_clusters"], 1)

    def test_compiler_fingerprint_and_function_map_exist(self) -> None:
        fp = json.loads(Path("versions/1.2.2/docs/compiler_fingerprint.json").read_text(encoding="utf-8"))
        self.assertIn("68020", fp["inferred_flags"]["cpu_target"])
        self.assertTrue(fp["inferred_flags"]["far_data"])
        fmap = json.loads(Path("versions/1.2.2/docs/function_map.json").read_text(encoding="utf-8"))
        self.assertEqual(len(fmap["segments"]), 14)

    def test_ghidra_mac68k_smoke_output(self) -> None:
        smoke = Path("build/ghidra_smoke.txt").read_text(encoding="utf-8")
        self.assertIn("Language: 68000:BE:32:Mac", smoke)
        self.assertIn("Functions discovered: 723", smoke)
        self.assertIn("Mac A-traps annotated: 3033", smoke)
        self.assertIn("syscall(0xa00c)", smoke)

    def test_thinkc5_headless_build_canary_exact_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        out_rsrc = Path("build/canary_out.rsrc")
        result = build_thinkc5.build_application(
            Path("versions/1.2.2/harness/canary_match.c"),
            out_rsrc,
            globals_src=Path("versions/1.2.2/harness/canary_globals.c"),
        )
        res = result["parsed"]
        c1 = res[(b"CODE", 1)]["data"]
        c2 = res[(b"CODE", 2)]["data"]
        crel2 = res[(b"CREL", 2)]["data"]
        self.assertEqual(len(c1), 1214)
        self.assertEqual(len(crel2), 4)  # 2 Far DATA fixups

        # 1. CODE 1 Far DATA loader body: 1,198 / 1,198 exact bytes
        orig_c1 = (self.extracted_dir / "code" / "CODE_01.bin").read_bytes()
        rep_c1 = segment_diff.diff_segments(orig_c1, c1, skip_header=16)
        self.assertTrue(rep_c1["exact_match"])
        self.assertEqual(rep_c1["matched_bytes"], 1198)

        # 2. getselection() (CODE 5 + 0x2E96, 28B): 24/24 non-CREL exact bytes
        orig_c5 = (self.extracted_dir / "code" / "CODE_05.bin").read_bytes()
        mask_c5 = segment_diff.load_crel_mask(self.extracted_dir / "data" / "CREL_05.bin", len(orig_c5))
        rep_getsel = segment_diff.diff_segments(
            orig_c5[0x2E96 : 0x2E96 + 28],
            c2[0x0006 : 0x0006 + 28],
            crel_mask={m - 0x2E96 for m in mask_c5 if 0x2E96 <= m < 0x2E96 + 28},
        )
        self.assertTrue(rep_getsel["exact_match"])
        self.assertEqual(rep_getsel["matched_bytes"], 24)

        # 3. delay() (CODE 4 + 0x5B04, 48B): 44/44 non-CREL exact bytes
        orig_c4 = (self.extracted_dir / "code" / "CODE_04.bin").read_bytes()
        mask_c4 = segment_diff.load_crel_mask(self.extracted_dir / "data" / "CREL_04.bin", len(orig_c4))
        rep_delay = segment_diff.diff_segments(
            orig_c4[0x5B04 : 0x5B04 + 48],
            c2[0x0022 : 0x0022 + 48],
            crel_mask={m - 0x5B04 for m in mask_c4 if 0x5B04 <= m < 0x5B04 + 48},
        )
        self.assertTrue(rep_delay["exact_match"])
        self.assertEqual(rep_delay["matched_bytes"], 44)

        # 4. Rand() (CODE 9 + 0x14A6, 56B): 56/56 exact bytes (zero CREL)
        orig_c9 = (self.extracted_dir / "code" / "CODE_09.bin").read_bytes()
        rep_rand = segment_diff.diff_segments(
            orig_c9[0x14A6 : 0x14A6 + 56],
            c2[0x0052 : 0x0052 + 56],
        )
        self.assertTrue(rep_rand["exact_match"])
        self.assertEqual(rep_rand["matched_bytes"], 56)

    def test_ghidra_mcp_stdio_protocol(self) -> None:
        import subprocess
        import sys

        reqs = [
            {"jsonrpc": "2.0", "id": 1, "method": "initialize", "params": {"protocolVersion": "2024-11-05", "capabilities": {}, "clientInfo": {"name": "test", "version": "1.0"}}},
            {"jsonrpc": "2.0", "method": "notifications/initialized", "params": {}},
            {"jsonrpc": "2.0", "id": 2, "method": "tools/list", "params": {}},
            {"jsonrpc": "2.0", "id": 3, "method": "tools/call", "params": {"name": "ghidra_ping", "arguments": {}}},
            {"jsonrpc": "2.0", "id": 4, "method": "tools/call", "params": {"name": "ghidra_decompile", "arguments": {"target": "getselection"}}},
        ]
        stdin_data = "".join(json.dumps(r) + "\n" for r in reqs)
        proc = subprocess.run(
            [sys.executable, "tools/ghidra_mcp.py", "--mcp"],
            input=stdin_data,
            capture_output=True,
            text=True,
            timeout=60,
        )
        self.assertEqual(proc.returncode, 0, proc.stderr)
        lines = [json.loads(ln) for ln in proc.stdout.splitlines() if ln.strip()]
        self.assertEqual(len(lines), 4)
        self.assertEqual(lines[0]["result"]["serverInfo"]["name"], "realmz-ghidra")
        tool_names = {t["name"] for t in lines[1]["result"]["tools"]}
        self.assertIn("ghidra_decompile", tool_names)
        self.assertIn("ghidra_rename_symbol", tool_names)
        ping_res = json.loads(lines[2]["result"]["content"][0]["text"])
        self.assertEqual(ping_res["language"], "68000:BE:32:Mac")
        self.assertEqual(ping_res["function_count"], 723)
        dec_res = json.loads(lines[3]["result"]["content"][0]["text"])
        self.assertEqual(dec_res["name"], "getselection")
        self.assertIn("tempselection", dec_res["c"])

    def test_thinkc5_multisegment_code06_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs = json.loads(Path("versions/1.2.2/harness/code06_spec.json").read_text(encoding="utf-8"))
        _, reports = match_segment.match_segment_spec(
            6,
            Path("versions/1.2.2/harness/code06_segment.c"),
            Path("versions/1.2.2/harness/code06_stubs.c"),
            specs,
            Path("build/code06_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code06_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(reports), 14)
        by_name = {r["name"]: r for r in reports}
        exact_names = [
            "levelup",
            "savelog",
            "loadlog",
            "loaditem",
            "loadland",
            "loadpixmap",
            "loadspell2",
            "loadspell",
            "makescroll",
            "fastplotmap",
            "setspellsmenu",
        ]
        for nm in exact_names:
            self.assertIn(nm, by_name)
            self.assertTrue(by_name[nm]["exact_match"], f"CODE 6 {nm} regressed: {by_name[nm]['match_percent']}%")

    def test_thinkc5_multisegment_code11_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs = json.loads(Path("versions/1.2.2/harness/code11_spec.json").read_text(encoding="utf-8"))
        _, reports = match_segment.match_segment_spec(
            11,
            Path("versions/1.2.2/harness/code11_segment.c"),
            Path("versions/1.2.2/harness/code11_stubs.c"),
            specs,
            Path("build/code11_out.rsrc"),
            show_diffs=False,
        )
        self.assertEqual(len(reports), 25)
        by_name = {r["name"]: r for r in reports}
        exact_names = [
            "SetupFade", "CalcFadeStep", "FadeOut", "FadeIn", "FadeBlack",
            "CleanupFade", "FadeScreen", "getversion", "updatemoney",
            "updatearrow", "updatebooty", "updatecharinfo", "updatecontrols",
            "updatefat", "updatelight", "updatepictbox", "updatespell",
            "viewcharacter", "checkdemo", "warn",
        ]
        for nm in exact_names:
            self.assertTrue(by_name[nm]["exact_match"], f"CODE 11 {nm} regressed: {by_name[nm]['match_percent']}%")
        # PC-relative only diffs (100% instruction parity)
        for nm in ("wear", "updatechar", "updatecharshort"):
            self.assertEqual(by_name[nm]["reb_len"], by_name[nm]["orig_len"])
            self.assertGreaterEqual(by_name[nm]["match_percent"], 98.5)

    def test_thinkc5_multisegment_code09_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs = json.loads(Path("versions/1.2.2/harness/code09_spec.json").read_text(encoding="utf-8"))
        _, reports = match_segment.match_segment_spec(
            9,
            Path("versions/1.2.2/harness/code09_segment.c"),
            Path("versions/1.2.2/harness/code09_stubs.c"),
            specs,
            Path("build/code09_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code09_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(reports), 25)
        by_name = {r["name"]: r for r in reports}
        for nm in (
            "savegame", "saveland", "direction", "save_0b38", "Rand", "DialogNumLong", "DialogNum",
            "DialogStr", "seg09_15ae", "scatter", "showcharge", "showcharge2",
            "seg09_2396", "openshop",
        ):
            self.assertTrue(by_name[nm]["exact_match"], f"CODE 9 {nm} regressed: {by_name[nm]['match_percent']}%")
        self.assertGreaterEqual(by_name["initscenario"]["match_percent"], 95.0)
        self.assertEqual(by_name["showspecial"]["reb_len"], by_name["showspecial"]["orig_len"])
        self.assertGreaterEqual(by_name["showspecial"]["match_percent"], 96.0)
        self.assertEqual(by_name["shareware"]["reb_len"], by_name["shareware"]["orig_len"])
        self.assertGreaterEqual(by_name["shareware"]["match_percent"], 95.0)

    def test_all_c_sources_thinkc5_limits(self) -> None:
        src_c_files = sorted(Path("versions/1.2.2/src").glob("*.c"))
        harness_c_files = sorted(Path("versions/1.2.2/harness").glob("*.c"))
        self.assertGreaterEqual(len(src_c_files), 30)
        self.assertGreaterEqual(len(harness_c_files), 20)
        for p in src_c_files + harness_c_files:
            sz = p.stat().st_size
            self.assertLess(sz, 32768, f"{p} exceeds THINK C 5.0.1 32 KB limit ({sz} B)")
            txt = p.read_text(encoding="utf-8", errors="replace")
            for lineno, ln in enumerate(txt.splitlines(), 1):
                self.assertFalse(
                    "//" in ln and "://" not in ln,
                    f"{p}:{lineno} contains C++ // comment (forbidden in THINK C 5.0.1 C89)",
                )

    def test_thinkc5_multisegment_code02_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs_a = json.loads(Path("versions/1.2.2/harness/code02_a_spec.json").read_text(encoding="utf-8"))
        _, rep_a = match_segment.match_segment_spec(
            2,
            Path("versions/1.2.2/harness/code02_a_segment.c"),
            Path("versions/1.2.2/harness/code02_a_stubs.c"),
            specs_a,
            Path("build/code02_a_out.rsrc"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_a), 6)
        by_a = {r["name"]: r for r in rep_a}
        for nm in ("actionpicker", "attack", "beast"):
            self.assertTrue(by_a[nm]["exact_match"], f"CODE 2a {nm} regressed: {by_a[nm]['match_percent']}%")
        self.assertEqual(by_a["attack2"]["reb_len"], by_a["attack2"]["orig_len"])
        self.assertGreaterEqual(by_a["attack2"]["match_percent"], 99.0)

        specs_b = json.loads(Path("versions/1.2.2/harness/code02_b_spec.json").read_text(encoding="utf-8"))
        _, rep_b = match_segment.match_segment_spec(
            2,
            Path("versions/1.2.2/harness/code02_b_segment.c"),
            Path("versions/1.2.2/harness/code02_b_stubs.c"),
            specs_b,
            Path("build/code02_b_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code02_b_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_b), 8)
        by_b = {r["name"]: r for r in rep_b}
        for nm in ("updatebootymoney", "cansee", "showspelllist"):
            self.assertTrue(by_b[nm]["exact_match"], f"CODE 2b {nm} regressed: {by_b[nm]['match_percent']}%")
        self.assertEqual(by_b["animatespell"]["reb_len"], by_b["animatespell"]["orig_len"])
        self.assertGreaterEqual(by_b["animatespell"]["match_percent"], 99.0)

    def test_thinkc5_multisegment_code04_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs_a = json.loads(Path("versions/1.2.2/harness/code04_a_spec.json").read_text(encoding="utf-8"))
        _, rep_a = match_segment.match_segment_spec(
            4,
            Path("versions/1.2.2/harness/code04_a_segment.c"),
            Path("versions/1.2.2/harness/code04_a_stubs.c"),
            specs_a,
            Path("build/code04_a_out.rsrc"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_a), 1)
        self.assertEqual(rep_a[0]["name"], "combatchoice")

        specs_b = json.loads(Path("versions/1.2.2/harness/code04_b_spec.json").read_text(encoding="utf-8"))
        _, rep_b = match_segment.match_segment_spec(
            4,
            Path("versions/1.2.2/harness/code04_b_segment.c"),
            Path("versions/1.2.2/harness/code04_b_stubs.c"),
            specs_b,
            Path("build/code04_b_out.rsrc"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_b), 11)
        by_b = {r["name"]: r for r in rep_b}
        for nm in ("checkdelay", "combatupdate", "delay", "drawbody", "dropitem"):
            self.assertTrue(by_b[nm]["exact_match"], f"CODE 4b {nm} regressed: {by_b[nm]['match_percent']}%")
        for nm in ("combatinfo", "Display"):
            self.assertEqual(by_b[nm]["reb_len"], by_b[nm]["orig_len"])
            self.assertGreaterEqual(by_b[nm]["match_percent"], 96.0)

    def test_thinkc5_multisegment_code05_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs_a = json.loads(Path("versions/1.2.2/harness/code05_a_spec.json").read_text(encoding="utf-8"))
        _, rep_a = match_segment.match_segment_spec(
            5,
            Path("versions/1.2.2/harness/code05_a_segment.c"),
            Path("versions/1.2.2/harness/code05_a_stubs.c"),
            specs_a,
            Path("build/code05_a_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code05_a_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_a), 18)
        by_a = {r["name"]: r for r in rep_a}
        for nm in (
            "encounter", "fastplot", "flashrange", "loaddoor", "loaddoor2",
            "savedoor2", "flashmessage", "getselection", "getword", "Gender",
        ):
            self.assertTrue(by_a[nm]["exact_match"], f"CODE 5a {nm} regressed: {by_a[nm]['match_percent']}%")

        specs_b = json.loads(Path("versions/1.2.2/harness/code05_b_spec.json").read_text(encoding="utf-8"))
        _, rep_b = match_segment.match_segment_spec(
            5,
            Path("versions/1.2.2/harness/code05_b_segment.c"),
            Path("versions/1.2.2/harness/code05_b_stubs.c"),
            specs_b,
            Path("build/code05_b_out.rsrc"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_b), 5)
        by_b = {r["name"]: r for r in rep_b}
        for nm in ("heal", "iconselect", "inwindow"):
            self.assertTrue(by_b[nm]["exact_match"], f"CODE 5b {nm} regressed: {by_b[nm]['match_percent']}%")

        specs_c = json.loads(Path("versions/1.2.2/harness/code05_c_spec.json").read_text(encoding="utf-8"))
        _, rep_c = match_segment.match_segment_spec(
            5,
            Path("versions/1.2.2/harness/code05_c_segment.c"),
            Path("versions/1.2.2/harness/code05_c_stubs.c"),
            specs_c,
            Path("build/code05_c_out.rsrc"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_c), 2)
        by_c = {r["name"]: r for r in rep_c}
        self.assertEqual(by_c["iteminfo"]["reb_len"], by_c["iteminfo"]["orig_len"])
        self.assertGreaterEqual(by_c["iteminfo"]["match_percent"], 97.0)

    def test_thinkc5_multisegment_code07_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs_a = json.loads(Path("versions/1.2.2/harness/code07_a_spec.json").read_text(encoding="utf-8"))
        _, rep_a = match_segment.match_segment_spec(
            7,
            Path("versions/1.2.2/harness/code07_a_segment.c"),
            Path("versions/1.2.2/harness/code07_a_stubs.c"),
            specs_a,
            Path("build/code07_a_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code07_a_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_a), 21)
        by_a = {r["name"]: r for r in rep_a}
        for nm in (
            "MenuInit", "getexp", "cleartarget", "pict", "string", "loadextracode",
            "tween", "twixt", "randrange", "updateprep", "strength", "GetDialogNum",
            "xy", "modify", "cancast", "itemcost",
        ):
            self.assertTrue(by_a[nm]["exact_match"], f"CODE 7a {nm} regressed: {by_a[nm]['match_percent']}%")
        for nm in ("number", "picklock", "moveparty", "movemonster"):
            self.assertEqual(by_a[nm]["reb_len"], by_a[nm]["orig_len"])

        specs_b = json.loads(Path("versions/1.2.2/harness/code07_b_spec.json").read_text(encoding="utf-8"))
        _, rep_b = match_segment.match_segment_spec(
            7,
            Path("versions/1.2.2/harness/code07_b_segment.c"),
            Path("versions/1.2.2/harness/code07_b_stubs.c"),
            specs_b,
            Path("build/code07_b_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code07_b_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_b), 4)
        by_b = {r["name"]: r for r in rep_b}
        self.assertTrue(by_b["movecalc"]["exact_match"], f"CODE 7b movecalc regressed: {by_b['movecalc']['match_percent']}%")

    def test_thinkc5_multisegment_code10_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs_a = json.loads(Path("versions/1.2.2/harness/code10_a_spec.json").read_text(encoding="utf-8"))
        _, rep_a = match_segment.match_segment_spec(
            10,
            Path("versions/1.2.2/harness/code10_a_segment.c"),
            Path("versions/1.2.2/harness/code10_a_stubs.c"),
            specs_a,
            Path("build/code10_a_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code10_a_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_a), 10)
        by_a = {r["name"]: r for r in rep_a}
        for nm in ("showspellinfo", "spelleffect", "spellinfoupdate", "spelltargets"):
            self.assertTrue(by_a[nm]["exact_match"], f"CODE 10a {nm} regressed: {by_a[nm]['match_percent']}%")
        for nm in ("spelllist", "swap"):
            self.assertEqual(by_a[nm]["reb_len"], by_a[nm]["orig_len"])
            self.assertGreaterEqual(by_a[nm]["match_percent"], 98.0)

        specs_b = json.loads(Path("versions/1.2.2/harness/code10_b_spec.json").read_text(encoding="utf-8"))
        _, rep_b = match_segment.match_segment_spec(
            10,
            Path("versions/1.2.2/harness/code10_b_segment.c"),
            Path("versions/1.2.2/harness/code10_b_stubs.c"),
            specs_b,
            Path("build/code10_b_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code10_b_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(rep_b), 14)
        by_b = {r["name"]: r for r in rep_b}
        for nm in ("plotwall", "tickcheck", "downbutton", "upbutton", "missileset"):
            self.assertTrue(by_b[nm]["exact_match"], f"CODE 10b {nm} regressed: {by_b[nm]['match_percent']}%")
        self.assertEqual(by_b["finddxdy"]["reb_len"], by_b["finddxdy"]["orig_len"])
        self.assertGreaterEqual(by_b["finddxdy"]["match_percent"], 99.0)

    def test_thinkc5_multisegment_code15_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs = json.loads(Path("versions/1.2.2/harness/code15_spec.json").read_text(encoding="utf-8"))
        _, reports = match_segment.match_segment_spec(
            15,
            Path("versions/1.2.2/harness/code15_segment.c"),
            Path("versions/1.2.2/harness/code15_stubs.c"),
            specs,
            Path("build/code15_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code15_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(reports), 31)
        by_name = {r["name"]: r for r in reports}
        for nm in (
            "MainLoop", "showgold", "updatemain", "allocbuffers", "saveback",
            "restoreback", "drawparty", "updatepartyselect", "centeronwho",
            "err_38", "checksave", "setfiletype", "setfilekind", "drawline",
            "makepath", "openscenario", "sound", "openmain", "scrollitems",
        ):
            self.assertTrue(by_name[nm]["exact_match"], f"CODE 15 {nm} regressed: {by_name[nm]['match_percent']}%")
        for nm in ("realmz_main", "HandleEvent", "selectportrait", "err_2e", "quitgame", "mainloop2", "initbuffers"):
            self.assertEqual(by_name[nm]["reb_len"], by_name[nm]["orig_len"])

    def test_thinkc5_multisegment_code03_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs = json.loads(Path("versions/1.2.2/harness/code03_spec.json").read_text(encoding="utf-8"))
        _, reports = match_segment.match_segment_spec(
            3,
            Path("versions/1.2.2/harness/code03_segment.c"),
            Path("versions/1.2.2/harness/code03_stubs.c"),
            specs,
            Path("build/code03_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code03_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(reports), 14)
        by_name = {r["name"]: r for r in reports}
        for nm in ("centerpict", "nexttarget", "change", "checkmoney", "checkrange", "chooseclass", "combaterror"):
            self.assertTrue(by_name[nm]["exact_match"], f"CODE 3 {nm} regressed: {by_name[nm]['match_percent']}%")
        self.assertEqual(by_name["checkkeypad"]["reb_len"], by_name["checkkeypad"]["orig_len"])
        self.assertGreaterEqual(by_name["checkkeypad"]["match_percent"], 99.0)

    def test_thinkc5_multisegment_code08_match(self) -> None:
        if not build_thinkc5.DEFAULT_ORACLE.exists():
            self.skipTest(f"Systemless oracle not found at {build_thinkc5.DEFAULT_ORACLE}")
        import match_segment

        specs = json.loads(Path("versions/1.2.2/harness/code08_spec.json").read_text(encoding="utf-8"))
        _, reports = match_segment.match_segment_spec(
            8,
            Path("versions/1.2.2/harness/code08_segment.c"),
            Path("versions/1.2.2/harness/code08_stubs.c"),
            specs,
            Path("build/code08_out.rsrc"),
            src2_path=Path("versions/1.2.2/harness/code08_part2.c"),
            show_diffs=False,
        )
        self.assertEqual(len(reports), 18)
        by_name = {r["name"]: r for r in reports}
        for nm in (
            "partyloss", "addcharlist", "deletechar", "poolmoney", "choice2",
            "reduce", "removeitem", "ploticon", "ploticon3", "plotitem",
        ):
            self.assertTrue(by_name[nm]["exact_match"], f"CODE 8 {nm} regressed: {by_name[nm]['match_percent']}%")
        for nm in ("pickportrait", "yesno", "pickrace", "pickclass"):
            self.assertEqual(by_name[nm]["reb_len"], by_name[nm]["orig_len"])
            self.assertGreaterEqual(by_name[nm]["match_percent"], 98.0)


if __name__ == "__main__":
    unittest.main(verbosity=2)
