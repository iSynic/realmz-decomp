#!/usr/bin/env python3
"""
Generate unified single-executable Classic Mac C headers, global definition
files (split < 24 KB each for THINK C 5.0.1), and per-segment project wrappers
for a decompiled Realmz version (versions/<ver>/).

Outputs under versions/<ver>/:
  src/variables.h     - Unified struct typedefs + extern globals
  src/prototypes.h    - Unified K&R prototypes for all game functions
  src/globals_1.c     - Contiguous fread/fwrite blocks + scalar globals + main()
  src/globals_2.c     - Large global arrays (chunk 1, < 24 KB)
  src/globals_3.c     - Large global arrays (chunk 2, < 24 KB)
  project/seg*.c      - Per-segment translation units (#include'ing src/*.c)
  project/segments.json - Segment-to-CODE-ID manifest for build_unified_app.py
"""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

# Dummy intra-segment stub files used only by standalone harness tests
DUMMY_FILES = {
    "1.2.2": {"misc_seg10.c", "tickcheck.c-updatetorch.c"},
    "2.0.4": set(),
    "3.3": set(),
}

# Canonical type overrides for the few minor type mismatches across standalone harness stubs
CANONICAL_TYPES_122 = {
    "c": "CharRecord c[6];",
    "combatround": "char combatround;",
    "enemy": "char enemy[12];",
    "field": "short field[90][90];",
    "floorx": "long floorx;",
    "floory": "long floory;",
    "identified": "char identified;",
    "mapstats": "char mapstats[0x2C];",
    "numenemy": "char numenemy;",
    "numitems_g": "char numitems_g;",
    "range": "char range[62];",
    "reclevel": "long reclevel[5];",
    "target": "char target[40][2];",
    "tiny": "Rect tiny[24];",
    "track": "char track[60];",
}

# Structs/large arrays that go into globals_2.c / globals_3.c to keep every TU < 24 KB data
LARGE_GLOBALS_2 = {"field", "c", "monster"}
LARGE_GLOBALS_3 = {"door", "themap", "look", "treasure_buf", "enc_buf", "enc2_buf", "note_buf", "logdata", "str_buf", "monrec", "shop"}


def extract_typedefs(harness_dir: Path) -> dict[str, str]:
    """Extract all `typedef struct { ... } Name;` from harness segment/part2 files."""
    typedefs: dict[str, str] = {}
    pat = re.compile(r"typedef\s+struct\s*\{[^}]*\}\s*([A-Za-z_]\w*)\s*;", re.S)
    for p in sorted(harness_dir.glob("code*.c")):
        if p.name.endswith("_stubs.c"):
            continue
        txt = p.read_text(encoding="utf-8", errors="replace")
        for m in pat.finditer(txt):
            name = m.group(1)
            body = m.group(0)
            if name not in typedefs or len(body) > len(typedefs[name]):
                typedefs[name] = body
    return typedefs


def parse_var_decls_from_line(line: str, extra_types: set[str]) -> list[tuple[str, str]]:
    s = re.sub(r"/\*.*?\*/", "", line).strip()
    if not s or s.startswith("#") or s.startswith("extern ") or s.startswith("typedef ") or s.startswith("}") or s.startswith("{"):
        return []
    if "(" in s or not s.endswith(";"):
        return []
    s = s[:-1].strip()
    parts = [p.strip() for p in s.split(",")]
    first = parts[0]
    type_names = {
        "unsigned", "signed", "short", "long", "int", "char", "void", "float", "double",
        "FILE", "Boolean", "OSErr", "Handle", "Ptr", "WindowPtr", "DialogPtr", "PicHandle",
        "GrafPtr", "RGBColor", "Point", "Rect", "Fixed", "OSType", "ResType", "ControlHandle",
        "MenuHandle", "CWindowPtr", "CGrafPtr", "GDHandle", "GWorldPtr", "Str255", "StringPtr",
        "PixMapHandle", "CTabHandle", "CCrsrHandle", "CIconHandle", "BitMap", "FInfo",
        "EventRecord", "SndChannelPtr", "CharRecord", "MonsterRecord", "DoorRecord",
        "ItemRecord", "MapRecord", "LookRecord", "QueRecord", "BattleRecord", "ThiefRecord",
        "EncRecord", "NoteRecord", "ShopRecord", "TreasureRecord", "LogRecord",
    } | extra_types
    # Match leading type tokens (including `struct foo`)
    tokens = first.split()
    t_end = 0
    while t_end < len(tokens):
        tok = tokens[t_end]
        if tok == "struct" and t_end + 1 < len(tokens):
            t_end += 2
        elif tok in type_names:
            t_end += 1
        else:
            break
    if t_end == 0 or t_end >= len(tokens):
        return []
    base_type = " ".join(tokens[:t_end])
    rest_list = [" ".join(tokens[t_end:])] + parts[1:]
    out = []
    for item in rest_list:
        item = item.strip()
        if not item:
            continue
        nm = re.match(r"^(\**)\s*([A-Za-z_]\w*)(.*)$", item)
        if nm:
            stars, name, arr = nm.group(1), nm.group(2), nm.group(3).strip()
            out.append((name, f"{base_type} {stars}{name}{arr};"))
    return out


def extract_extern_vars_from_header(hdr_path: Path, extra_types: set[str]) -> dict[str, str]:
    out: dict[str, str] = {}
    for line in hdr_path.read_text(encoding="utf-8", errors="replace").splitlines():
        s = line.strip()
        if s.startswith("extern ") and "(" not in s:
            for nm, decl in parse_var_decls_from_line(s[len("extern "):], extra_types):
                out[nm] = decl
    return out


def extract_all_globals(ver_dir: Path, extra_types: set[str], overrides: dict[str, str]) -> dict[str, str]:
    rg_vars = extract_extern_vars_from_header(ver_dir / "src/realmz_globals.h", extra_types)
    all_vars: dict[str, str] = dict(rg_vars)

    # Also collect from all harness/code*_stubs.c
    for p in sorted((ver_dir / "harness").glob("code*_stubs.c")):
        in_func = 0
        for line in p.read_text(encoding="utf-8", errors="replace").splitlines():
            s = line.strip()
            if "{" in s:
                in_func += s.count("{")
            if "}" in s:
                in_func -= s.count("}")
                continue
            if in_func > 0:
                continue
            for nm, decl in parse_var_decls_from_line(s, extra_types):
                if nm not in all_vars:
                    all_vars[nm] = decl

    # Also collect any externs in harness/code*_segment.c and code*_part2.c not yet in all_vars
    for p in sorted((ver_dir / "harness").glob("code*.c")):
        if p.name.endswith("_stubs.c"):
            continue
        for line in p.read_text(encoding="utf-8", errors="replace").splitlines():
            s = line.strip()
            if s.startswith("extern ") and "(" not in s:
                for nm, decl in parse_var_decls_from_line(s[len("extern "):], extra_types):
                    if nm not in all_vars:
                        all_vars[nm] = decl

    for nm, decl in overrides.items():
        if nm in all_vars:
            all_vars[nm] = decl

    return all_vars


def extract_func_defs(src_dir: Path, dummy_files: set[str]) -> dict[str, tuple[str, str]]:
    """Return {func_name: (return_type, filename)} for every real function definition."""
    funcs: dict[str, tuple[str, str]] = {}
    ret_pat = re.compile(
        r"^(?:static\s+)?((?:(?:unsigned|signed|short|long|int|char|void|Boolean|OSErr|Handle|Ptr|WindowPtr|DialogPtr|PicHandle|GrafPtr|RGBColor|Point|Rect|Fixed|OSType|ResType|ControlHandle|MenuHandle|CWindowPtr|CGrafPtr|GDHandle|GWorldPtr|Str255|StringPtr|FILE|struct\s+\w+)(?:\s+|\s*\*+\s*))+?)([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:[^;{]*;)*\s*\{",
        re.M,
    )
    for p in sorted(src_dir.glob("*.c")):
        if p.name in dummy_files or p.name.startswith("globals_"):
            continue
        txt = p.read_text(encoding="utf-8", errors="replace")
        clean = re.sub(r"/\*.*?\*/", "", txt, flags=re.S)
        for m in ret_pat.finditer(clean):
            ret = re.sub(r"\s+", " ", m.group(1).strip())
            nm = m.group(2)
            if nm in ("if", "for", "while", "switch", "else", "do"):
                continue
            funcs[nm] = (ret, p.name)
    return funcs


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("version", help="e.g. 1.2.2")
    args = ap.parse_args()

    ver = args.version
    ver_dir = Path("versions") / ver
    src_dir = ver_dir / "src"
    harness_dir = ver_dir / "harness"
    proj_dir = ver_dir / "project"
    proj_dir.mkdir(parents=True, exist_ok=True)

    dummy_files = DUMMY_FILES.get(ver, set())
    overrides = CANONICAL_TYPES_122 if ver == "1.2.2" else {}

    typedefs = extract_typedefs(harness_dir)
    extra_types = set(typedefs.keys())
    print(f"[{ver}] Extracted {len(typedefs)} harness struct typedefs: {sorted(extra_types)}")

    all_globals = extract_all_globals(ver_dir, extra_types, overrides)
    rg_vars = extract_extern_vars_from_header(src_dir / "realmz_globals.h", extra_types)
    print(f"[{ver}] Total unified globals: {len(all_globals)} ({len(rg_vars)} in realmz_globals.h)")

    funcs = extract_func_defs(src_dir, dummy_files)
    print(f"[{ver}] Total real function definitions: {len(funcs)}")

    # 1. Write src/variables.h
    var_lines = [
        f"/*",
        f" * Realmz {ver} -- Unified global types & extern declarations (variables.h)",
        f" * Auto-generated for unified multi-segment Classic Mac builds.",
        f" */",
        f"",
        f"#ifndef REALMZ_VARIABLES_H",
        f"#define REALMZ_VARIABLES_H",
        f"",
        f"#define REALMZ_UNIFIED_BUILD 1",
        f"",
        f"#include <Sound.h>",
        f"#include <time.h>",
        f'#include "realmz_globals.h"',
        f"",
    ]
    for nm in sorted(typedefs):
        var_lines.append(typedefs[nm])
        var_lines.append("")

    for nm in sorted(all_globals):
        if nm in rg_vars:
            continue
        var_lines.append(f"extern {all_globals[nm]}")
    var_lines.append("")
    var_lines.append("#endif /* REALMZ_VARIABLES_H */")
    (src_dir / "variables.h").write_text("\n".join(var_lines) + "\n", encoding="utf-8")

    # 2. Write src/prototypes.h (K&R unprototyped declarations for C89 compatibility)
    # Also ensure every function listed in harness/code*_spec.json is present
    for sp_path in sorted(harness_dir.glob("code*_spec.json")):
        for sp in json.loads(sp_path.read_text(encoding="utf-8")):
            nm = sp["name"]
            if nm not in funcs:
                # Default to short/void based on name
                ret = "void"
                funcs[nm] = (ret, sp_path.name)

    proto_lines = [
        f"/*",
        f" * Realmz {ver} -- Unified cross-segment function prototypes (prototypes.h)",
        f" */",
        f"",
        f"#ifndef REALMZ_PROTOTYPES_H",
        f"#define REALMZ_PROTOTYPES_H",
        f"",
        f"#include <math.h>",
        f"",
    ]
    for nm in sorted(funcs):
        ret, fname = funcs[nm]
        proto_lines.append(f"extern {ret} {nm}(); /* {fname} */")

    if ver == "1.2.2":
        aliases_122 = {
            "CharacterGen": "newcharacter",
            "DoMenu": "HandleMenuChoice",
            "GetVersStr": "getversion",
            "Showitems": "openshop",
            "_GetIndString": "GetIndString",
            "aboutrealmz": "shareware",
            "addspells": "getnumspells",
            "calcw": "movecalc",
            "canuse": "modify",
            "cast": "animatespell",
            "center": "centeronwho",
            "center_who": "centeronwho",
            "centercombat": "centerfield",
            "centermap": "centerfield",
            "centerstage": "nexttarget",
            "check_067_seg03": "checkmoney",
            "check_43a": "twixt",
            "checkcaps": "warn",
            "checkcombatend": "combatupdate",
            "checkcursor": "updatearrow",
            "checkdead": "partyloss",
            "checkmoneypool": "checkmoney",
            "checkscen": "openscenario",
            "combataction": "combatchoice",
            "combaterrors": "combaterror",
            "compactheap": "compactitems",
            "confirm": "yesno",
            "do_equip": "swap",
            "do_order": "order",
            "do_scroll": "getscroll",
            "doreg": "checkdemo",
            "drawborder": "pict",
            "drawitemicon": "plotitem",
            "drawspell": "drawspellfields",
            "drawtext": "flashmessage",
            "emptyque": "updatecharshort",
            "enc1_dialog": "encounter",
            "enc2_dialog": "encounter2",
            "fadeinout": "FadeScreen",
            "flashmessage5": "flashmessage",
            "flee_helper": "combaterror",
            "getfilename": "makepath",
            "getitemstr": "getselection",
            "getmovecost": "seg09_15ae",
            "getorder": "getchoice",
            "gettargets": "spelltargets",
            "handleshopevent": "shopchoice",
            "iconpicture": "iconselect",
            "in": "saveback",
            "in_func": "saveback",
            "inview": "twixt",
            "items_entry": "items",
            "items_func": "items",
            "killchar": "savechar",
            "loaddark": "seg09_2396",
            "mainscreeninit": "openmain",
            "out": "restoreback",
            "out_func": "restoreback",
            "pickchar": "partyselect",
            "ploticon2": "ploticon",
            "plotportrait": "selectportrait",
            "pool": "poolmoney",
            "portrait": "pickportrait",
            "prep_spell": "updateprep",
            "question": "yesno",
            "question2": "choice2",
            "redrawshop": "openshop",
            "refreshright": "updateitems",
            "refreshshop": "showgold",
            "savecharacter": "savechar",
            "saveshop": "openshop",
            "savevs": "checksave",
            "scratch": "err_2e",
            "seeshop": "openshop",
            "selectscenario": "openscenario",
            "setftype": "setfiletype",
            "setupnewgame": "initscenario",
            "share": "dividemoney",
            "shift": "scatter",
            "shortupdate": "drawparty",
            "showcondition": "showpartyinfo",
            "showcondition2": "showmoninfo",
            "showdialogtext": "DialogStr",
            "showiteminfo": "iteminfo",
            "showque": "drawspellfields",
            "showrange": "showtargets_10",
            "showresults2": "showresults",
            "swap_money": "dividemoney",
            "swapmoney": "swap",
            "takedamage": "reduce",
            "textmsg": "textbox",
            "upbutton1": "upbutton",
            "updatecanlist": "updateitems",
            "updatechar3": "updatefat",
            "updateshopscroll": "scrollitems",
            "viewchar": "viewcharacter",
        }
        proto_lines.append("")
        proto_lines.append("/* Cross-segment symbol aliases verified against Realmz 1.2.2 A5 jump table */")
        for alias, target in sorted(aliases_122.items()):
            proto_lines.append(f"#define {alias} {target}")

    proto_lines.append("")
    proto_lines.append("#endif /* REALMZ_PROTOTYPES_H */")
    (src_dir / "prototypes.h").write_text("\n".join(proto_lines) + "\n", encoding="utf-8")

    # 3. Write src/globals_1.c, globals_2.c, globals_3.c
    # Keep 7 contiguous fread/fwrite blocks in exact Realmz 1.2.2 order in globals_1.c
    # (for any member present in all_globals)
    ordered_blocks = [
        # Block 1: Preferences (20B starting at delayspeed)
        "delayspeed", "oldspeed", "musicvolume", "volume",
        "defaultspell", "showcast", "usehashmarks", "numchannel",
        "lastgame", "horseicon", "dropitemprotection", "forgettreasure",
        "fasttrade", "autocash", "autojoin", "autoid",
        # Block 2: currentscenario (26B = 13 shorts)
        "currentscenario", "howhard", "fat", "partycondition",
        # Block 3: percent (8B = 2 floats)
        "percent", "hardpercent",
        # Block 4: deltax (240B)
        "deltax", "deltay", "scenarioname",
        # Block 5: x (76B = 19 longs)
        "x", "y", "wallx", "wally", "dunglevel", "partyx", "partyy",
        "reclevel", "maxlevel", "landlevel", "lookx", "looky",
        "fieldx", "fieldy", "floorx", "floory", "moneypool",
        # Block 6: tyme (18B)
        "tyme",
        # Block 7: extracode (10B)
        "extracode",
    ]
    g1, g2, g3 = [], [], []
    placed = set()
    for nm in ordered_blocks:
        if nm in all_globals and nm not in placed:
            g1.append(all_globals[nm])
            placed.add(nm)
    for nm in sorted(all_globals):
        if nm in placed:
            continue
        if nm in LARGE_GLOBALS_2:
            g2.append(all_globals[nm])
        elif nm in LARGE_GLOBALS_3:
            g3.append(all_globals[nm])
        else:
            g1.append(all_globals[nm])
        placed.add(nm)

    def write_globals_file(fname: str, decls: list[str], include_main: bool = False) -> None:
        lines = [
            f"/* Realmz {ver} -- {fname} (unified global definitions) */",
            '#include "variables.h"',
            '#include "prototypes.h"',
            "",
        ] + decls
        if include_main:
            lines += [
                "",
                "void main(void)",
                "{",
                "\trealmz_main();",
                "}",
            ]
        (src_dir / fname).write_text("\n".join(lines) + "\n", encoding="utf-8")

    write_globals_file("globals_1.c", g1, include_main=True)
    write_globals_file("globals_2.c", g2, include_main=False)
    write_globals_file("globals_3.c", g3, include_main=False)
    print(f"[{ver}] Wrote globals_1.c ({len(g1)} vars), globals_2.c ({len(g2)} vars), globals_3.c ({len(g3)} vars)")

    # 4. Generate project/seg*.c from harness/code*_segment.c and code*_part2.c
    segments_manifest = []
    # Map segment prefix -> CODE ID
    for p in sorted(harness_dir.glob("code*.c")):
        if p.name.endswith("_stubs.c"):
            continue
        m = re.match(r"code(\d+)((?:_[a-z])?)(_segment|_part2)\.c$", p.name)
        if not m:
            continue
        seg_num = int(m.group(1))
        sub = m.group(2)
        part = m.group(3)
        out_name = f"seg{seg_num:02d}{sub}{'_p2' if part == '_part2' else ''}.c"
        txt = p.read_text(encoding="utf-8", errors="replace")
        incs = [i for i in re.findall(r'#include\s+"([^"]+\.c)"', txt) if i not in dummy_files]
        if not incs:
            continue
        seg_lines = [
            f"/* Realmz {ver} -- {out_name} (CODE {seg_num}) */",
            '#include "variables.h"',
            '#include "prototypes.h"',
            "",
        ]
        for inc in incs:
            seg_lines.append(f'#include "{inc}"')
        (proj_dir / out_name).write_text("\n".join(seg_lines) + "\n", encoding="utf-8")
        segments_manifest.append({"file": out_name, "code_id": seg_num, "includes": incs})

    (proj_dir / "segments.json").write_text(json.dumps(segments_manifest, indent=2) + "\n", encoding="utf-8")
    print(f"[{ver}] Generated {len(segments_manifest)} segment wrappers in {proj_dir}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
