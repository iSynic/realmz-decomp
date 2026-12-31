# Realmz 4.2 vs Realmz 4.1.2 Binary & Function Diff Manifest

Generated from `build/extracted_42/unpacked/Realmz™ 4.2/Realmz 4.2.rsrc` (`build/extracted_42/extracted/`) against `extracted_412/` and `versions/4.1.2/docs/diff_vs_33.json`.

## 1. Executive Summary

| Metric | Realmz 4.1.2 | Realmz 4.2 | Delta |
|---|---:|---:|---:|
| **Compiler / ABI** | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B, 68020+) | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B, 68020+) | **Identical compiler & ANSI runtime** |
| **`CODE` Resources** | 17 (`CODE 0` + `CODE 1..16`) | 17 (`CODE 0` + `CODE 1..16`) | `0` |
| **Game `CODE` Segments** | 14 (`CODE 2..12`, `CODE 14..16`) | 14 (`CODE 2..12`, `CODE 14..16`) | `0` |
| **Total Game Code Size** | 339,086 B | 339,518 B | `+432 B` |
| **`belowA5` Globals** | 234,480 B | 234,868 B | `+388 B` |
| **`aboveA5` Size** | 2,640 B | 2,624 B | `-16 B` |
| **Jump Table Entries (`CODE 0`)** | 326 | 324 | `-2` (`combat` moved back to `CODE 04`) |
| **CREL Fixups** | 21,781 | 21,810 | `+29` |
| **Game Functions** | 382 | **382** | `0` |
| **Resources Exported** | `Realmz_4.1.2_resources.rsrc` (1,746 rsrcs, 4,884,252 B) | `Realmz_4.2_resources.rsrc` (1,746 rsrcs, 4,884,499 B) | `+247 B` (8 modified, 0 added/removed) |
| **Ghidra Smoke** | `Realmz412` (960 funcs, 5,178 A-traps) | `build/ghidra_smoke_42.txt` (958 funcs, 5,183 A-traps) | Analyzed |

### Function Classification (382 Game Functions)

- **(a) Byte-identical to 4.1.2 (CREL/JT/A5-masked):** **368 / 382 (96.3%)** — `CODE 7, 9, 14, 15, 16` and the 17 remaining functions in `CODE 12` are 100% byte-identical!
- **(b) Modified from 4.1.2:** **14 / 382 (3.7%)** — all targeted bug fixes, anti-piracy updates, and UI polish (plus 1 string literal update in `ToolBoxInit`).
- **(c) Brand new in 4.2:** **0**
- **(d) Removed from 4.1.2:** **0**
- **Cross-segment moves:** **1** — `combat` (`10,062 -> 10,092 B`, `+30 B`) moved from `CODE 12 @ 0x2BCC` back to `CODE 04 @ 0x0004` (same segment as `combatchoice`, eliminating 2 JT entries).
- **Runtime segments (`CODE 1` & `CODE 13`):** Identical size (`1,234 B` & `26,872 B`); `CODE 1` differs in 1 byte (`c_entry_a5_offset` `0x6C2 -> 0x6BA`), `CODE 13` differs in 22 A5/JT offset bytes.

---

## 2. Per-Segment Breakdown

| Segment | Base VAddr | 4.1.2 Size | 4.2 Size | Delta | Funcs | Identical | Modified | Notes |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `CODE 02` | `0xA0020000` | 27,390 | 27,402 | +12 | 7 | 6 | 1 | `booty` (+12 B) |
| `CODE 03` | `0xA0030000` | 24,908 | 24,938 | +30 | 19 | 18 | 1 | `checkforenemy` (+30 B) |
| `CODE 04` | `0xA0040000` | 21,244 | 31,340 | +10,096 | 9 | 7 | 2 | Absorbed `combat` (+30 B) from `CODE 12`; `combatchoice` (+4 B) |
| `CODE 05` | `0xA0050000` | 28,926 | 28,928 | +2 | 23 | 22 | 1 | `getup` (+2 B) |
| `CODE 06` | `0xA0060000` | 23,896 | 23,898 | +2 | 15 | 14 | 1 | `makescroll` (+2 B) |
| `CODE 07` | `0xA0070000` | 24,332 | 24,332 | 0 | 7 | 7 | 0 | 100% identical |
| `CODE 08` | `0xA0080000` | 27,050 | 27,104 | +54 | 25 | 21 | 4 | `Name` (+0 B), `partyselect` (+6 B), `addcharlist` (+24 B), `deletechar` (+24 B) |
| `CODE 09` | `0xA0090000` | 16,672 | 16,672 | 0 | 28 | 28 | 0 | 100% identical |
| `CODE 10` | `0xA00A0000` | 28,656 | 28,952 | +296 | 27 | 24 | 3 | `checkpirate` (+10 B), `checkpiratename` (+380 B), `showresults` (-94 B) |
| `CODE 11` | `0xA00B0000` | 28,402 | 28,394 | -8 | 54 | 53 | 1 | `getexp` (-8 B) |
| `CODE 12` | `0xA00C0000` | 21,274 | 11,212 | -10,062 | 17 | 17 | 0 | `combat` moved to `CODE 04`; `ToolBoxInit` string `:Divinity:Divinity Data:Bag of Holding` |
| `CODE 14` | `0xA00E0000` | 18,526 | 18,526 | 0 | 19 | 19 | 0 | 100% identical |
| `CODE 15` | `0xA00F0000` | 17,258 | 17,258 | 0 | 36 | 36 | 0 | 100% identical |
| `CODE 16` | `0xA0100000` | 30,552 | 30,552 | 0 | 96 | 96 | 0 | 100% identical (including all 85 PlayerPRO/MADLibrary funcs) |

---

## 3. Complete Function & Data Deltas (`4.1.2 → 4.2`)

1. **Monster Haste `bonusattack` Fix (`getup.c`, `checkforenemy.c`, `combat.c`):**
   - Instead of permanently mutating `monster[monsterup].numattacks += 2` (capped at 5) when Hasted (`condition[23]`), `getup` sets `monster[monsterup].bonusattack = 2` (offset `+0xA5` in `MonsterRecord`) when Hasted and `0` otherwise.
   - `getup`, `checkforenemy`, and `combat` all loop/check up to `numattacks + bonusattack`.
2. **`booty` (`CODE 02`, `+12 B`, `booty.c`):**
   - Explicitly sets `ic.left = 590; ic.right = 640;` before `NewControl` for the Detect Magic button and again immediately before `pict(139, ic)`.
3. **`combatchoice` (`CODE 04`, `+4 B`, `combatinfo-combatchoice.c`):**
   - When `poss || C[charup].condition[25]` (possessed/confused PC bumps an ally), jumps back to `loopposs` instead of falling through into Swap Positions.
4. **`makescroll` (`CODE 06`, `+2 B`, `makescroll.c`):**
   - Resets `numparch = 0;` on redraw before counting parchment items for the selected PC.
5. **`Data CD` Error Handling & Party Select UI (`name.c`, `addcharlist.c`, `partyselect_seg08.c`):**
   - `addcharlist` and `deletechar` fall back to `fopen(":Character Files:Data CD", "w+b")` and call `scratch(10)` on failure (was `scratch(2)`).
   - `Name` calls `scratch(10)` on `Data CD` open failure (was `scratch(121)`).
   - `partyselect` calls `SetPort(party); ForeColor(yellowColor);` before `MoveWindow`/`ShowWindow`, uses `scratch(10)` on `Data CD` failure (was `scratch(131)`), and renders unselected roster entries in `cyanColor` (`0x111`) instead of `blackColor` (`0x21`).
6. **Anti-Piracy Updates (`checkpirate.c`, `checkpiratename.c`, `DATA 0`):**
   - `checkpirate`: updated `bad[100]` serial table to exact 91 non-zero entries from 4.2 `DATA 0` (indices 83..90 updated/extended) and added `remove(":Realmz PC Editor 4.1.2")`.
   - `checkpiratename`: prepended 15 new blacklist strings (`<Sharing Owner Name>`, `<Sharing Machine Name>`, `John Bennett`, `Nigel Davies`, `Stuart Amelio`, `Kevin Williams`, `Hugh Banks`, `Terry Oyston`, `Ethel Gibson`, `Matthew Thompson`, `Cliff Keegan`, `Lee Heseltine`, `Nuouoldopvwq`, `Tomdvrvvuayiynsu Wphvd`, `Nf Krq Ptx`) and added `remove(":Realmz PC Editor 4.1.2")` and `remove(":Realmz PC Editor 4.0")`.
7. **`showresults` (`CODE 10`, `-94 B`, `showresults_seg10.c`):**
   - In the out-of-combat results display when `tar >= 6`, replaced monster icon plotting with `ForeColor(yellowColor); MoveTo(30, 400); DrawString("\pAll Allies Are Affected"); MoveTo(30, 420);`.
8. **`getexp` (`CODE 11`, `-8 B`, `misc_seg11.c`):**
   - Widened `level` parameter from `char` to `short` (512-byte XP table in `DATA 0` is 100% byte-identical to 4.1.2).
9. **`ToolBoxInit` (`CODE 12`, `+0 B`, `centercursor.c`):**
   - Development `OpenResFile` path updated from `"\p:Lost Realmz:Lost Realmz Data:Bag of Holding"` to `"\p:Divinity:Divinity Data:Bag of Holding"`.
10. **Non-CODE Resources (8 changed, 0 added/removed):**
    - `PRFN 128` is 100% byte-identical (57 B) to 4.1.2.
    - `MENU 133` copyright year updated `1994-96` → `1994-97`.
    - `DITL 128`, `DITL 138`, `PICT 15`, `RLMZ 0`, `STR# 5`, `ZERO 0`, `vers 1` updated in `versions/4.2/resources/Realmz_4.2_resources.rsrc`.
