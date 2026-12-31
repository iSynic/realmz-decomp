# Realmz 6.2 vs Realmz 6.1.2 Binary & Function Diff Manifest

Generated from `build\extracted_62\unpacked\Realmz 6.2\Realmz 6.2.rsrc` (`build\extracted_62\extracted\`) against `versions/6.1.2/`.

## 1. Executive Summary

| Metric | Realmz 6.1.2 | Realmz 6.2 | Delta / Notes |
|---|---:|---:|---|
| **Compiler / ABI** | Metrowerks CodeWarrior 68k Far-Model | **Metrowerks CodeWarrior 68k Far-Model** | Same compiler & flat `CODE 1` layout |
| **`CODE 0` Size** | 24 B | **24 B** | `belowA5` unchanged (`0x1F48`) |
| **`CODE 1` Size** | 469,956 B | **475,360 B** | **+5,404 B** |
| **Game Code Region** | `0x116E4..0x72BC4` (398,560 B) | **`0x116E4..0x740E0` (403,964 B)** | **+5,404 B** |
| **`DATA 0` Size** | 50,881 B | **51,343 B** | **+462 B** (100% exact decode: 51,343 / 51,343 B) |
| **`belowA5` / `aboveA5`** | `8,008 B` / `258,024 B` (`0x3EFE8`) | **`8,008 B` / `258,968 B` (`0x3F398`)** | `belowA5` byte-identical; `aboveA5` +944 B (+64 B init, +880 B BSS for AP call stack) |
| **CW Relocations** | 26,519 (`26,093` code->A5, `391` code->CODE1, `35` data) | **26,813** (`26,387` code->A5, `391` code->CODE1, `35` data) | +294 code->A5 relocs |
| **MacsBug Symbols** | 316 (308 game + 8 runtime) | **319 (311 game + 8 runtime)** | **+3 added**, **0 removed** |
| **Resources Exported** | 107 (`Realmz_6.1.2_resources.rsrc`) | **107 (`Realmz_6.2_resources.rsrc`)** | Only `vers 1` changed (`6.1.2` -> `6.2.0`); all other 106 resources byte-identical |
| **Ghidra Analysis** | `Realmz612` (671 funcs, 5,938 A-traps) | **`Realmz62` (674 funcs, 5,988 A-traps)** | `build/ghidra_smoke_62.txt` |
| **Host MSVC `/TC` C89** | 60 TUs, 0 errors | **60 TUs, 0 compile errors, 0 dup symbols** | 100% strict C89 clean |

## 2. Complete Function-Level Classification (311 Game Functions)

Every game function was verified against `extracted_612/raw/CODE_01.bin` with exact `DATA 0` relocation masking and call-target comparison:

- **Byte-identical to 6.1.2 (modulo relocations & PC-rel calls):** **276 / 311**
- **Added functions (3):**
  - `updatecanlist` (`0xA0083EDC`, 332 B) — `ap_stack_62.c`: scans every PC's `spellbook[7][12]` and refreshes `canheal` (57), `canidentify` (48), and `candetect` (63).
  - `pushonstack` (`0xA0084038`, 60 B) — `ap_stack_62.c`: pushes current `DoorRec` and step index onto the 20-deep `ap_stack[]` / `ap_step_stack[]`.
  - `pulloffstack` (`0xA0084082`, 78 B) — `ap_stack_62.c`: pops caller `DoorRec` into `curdoor` and returns saved step index (or `8` if empty).
- **Removed functions:** **0**
- **Size-changed functions (22):**
  1. `newland` (+2,644 B) — Negative-opcode AP subroutine call stack (`ap_stack_flag`, `ap_stack_pos`, `pushonstack`, `pulloffstack`); new opcodes `76` (modify scenario counter + branch), `77` (branch on scenario counter), `78` (branch on `tiledef_515` property/tile ID), `105` (`noholdover_62` toggle), `111` (return from AP subroutine), `112` (drop stack entry); `case 25` resets stack; `case 21` pushes stack on branch.
  2. `cast` (+720 B, `spellanim.c`) — 5 new procedural QuickDraw spell animations (`spellinfo[19]` cases `20..24`: straight XOR beam, jittery lightning beam, expanding oval, shrinking oval, double pulsing oval).
  3. `spelltargets` (+412 B, `spelltargets.c`) — Whole-battlefield target types `spellinfo[23] == 9` (all friends), `10` (all enemies), and `12` (all combatants); unsigned `magres` check.
  4. `ShowStats` (+280 B, `showstats.c`) — Extended attacks/round switch from `12` (`6/1`) through `19` (`19/2`), with `> 10` display for `> 12`.
  5. `combatchoice` (+204 B, `combatinfo-combatchoice.c`) — `shownextroundmessage` guards on 4 `flashmessage` calls; `itemused < -99` executes AP (`newland(0, 0, 1, abs(itemused) - 100, 0)`) after drawing pict 203; `moveforward:` clears `canundo_33` and `c[charup].condition[25]` when `> 0`; unsigned `magres`.
  6. `updatechar` (+98 B, `updatechar.c`) — Extended attacks/round switch from `12` through `19` (`"13  2"`..`"19  2"`, default `">  10"`).
  7. `buttonchoice` (+76 B, `buttonchoice.c`) — Runs `globalmacro[4]` AP on shop entry (`logloaded`) and `globalmacro[5]` AP on temple entry (`templeavail`).
  8. `combatsetup` (+64 B, `combatsetup.c`) — Guards `heldover` load & clear on `!noholdover_62`; toggles `monster33[].traiter` instead of clearing when `battle.battle[t][tt] < 0`; unsigned `magres`.
  9. `flashmessage` (+64 B, `flashmessage.c`) — Falls back to `mainwin` if `!look`; early-returns safely (disposing `flashwindow` if present) when `!thePort`.
  10. `moveicon` (+54 B, `moveicon.c`) — Fixes dual shop item-ID range check using `outcount == 2` instead of `||` (so items matching either range are accepted).
  11. `booty` (+48 B, `booty.c`) — Calls `updatecanlist()` after `compactheap()`; guards both `bodycount()` calls on `!noholdover_62`; sets `SetPort(bootywindow)` before `ForeColor`/`BackColor`; guards identify/detect `flashmessage` calls on `shownextroundmessage`.
  12. `items` (+42 B, `items.c`) — Calls real `updatecanlist()` once via `updatelist` flag; supports `item.sp1 == -23` usable in combat.
  13. `resolvespell` (+32 B, `resolvespell.c`) — Dimension-door (`special == 56`) clears `c[charup].pad3b_odd` when `!spellinfo[24]` instead of decrementing `lightthresh`; guards `spellinfo[23] == 9/10` `flashmessage` calls on `shownextroundmessage`.
  14. `MenuInit` (+28 B, `menuinit.c`) — Appends 21 blank map items (`t < 22`); updates Character Editor `OpenResFile` list to `6.2`, `6.2.1`, `6.2.2`, `6.3`, `6.0 DEMO`, `6.2 DEMO`.
  15. `savevs` (+28 B, `files_seg11.c` `checksave`) — Bounds-checks `kind < 0 || kind > 7` (returns 1) and guards monster save lookup on `kind < 7 && kind > -1`.
  16. `checkforenemy` (+26 B, `checkforenemy.c`) — Breaks out of monster melee loop if `monster[monsterup].target < 0`.
  17. `combat` (+26 B, `combat.c`) — Guards `pos[monster[monsterup].target]` lookup on `target > -1`.
  18. `movemonster` (+20 B, `movemonster.c`) — Guards `pos[temptarget]` on `temptarget > -1` and `monpos` on `temptarget > 9`, returning `FALSE` otherwise.
  19. `partyselect` (+12 B, `partyselect_seg08.c`) — Closes `:Character Files:Data CD` (`else fclose(fp);`) when it already exists.
  20. `buildmonster` (+8 B, `buildmonster.c`) — Unsigned `monpick.magres < 99` comparison (`bcc`).
  21. `warn` (+8 B, `warn.c`) — Returns early if no window port is available; moves `SetPort(oldport)` before `ForeColor`/`BackColor`.
  22. `updatecompass` (-6 B, `MacrocosmMain.c`) — Removes trailing `ForeColor(blackColor)`.
- **Same-size code-changed functions (9):**
  - `attack`, `attack2` (also `magres > 99` instead of `> 100`), `beast`, `combatupdate2`, `resist`, `spelllist` — `MonsterRecord.ac` / `MonsterRecord.magres` (and `MonRec2.ac` / `MonRec2.movementmax`) changed from signed `char` to `unsigned char`.
  - `threed`, `choice`, `mainscreen` — `threed()` 4th parameter `dir` passed as `char` (`clr.b -(a7)`).
- **Same-size string-changed function (1):**
  - `HandleMenuChoice` (`handlemenuchoice.c`) — `"\pSorry, you can only edit a note you are standing on."` (was `"\pSorry....You can only edit a note you are standing on."`).

## 3. Non-CODE Resource Delta

Out of 107 exported resources in `versions/6.2/resources/Realmz_6.2_resources.rsrc`, **106 are byte-for-byte identical** to `6.1.2`. Only `vers 1` changed (`Version 6.1.2` -> `Version 6.2.0`, `v6.1.2` -> `v6.2.0`).
