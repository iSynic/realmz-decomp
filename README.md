# Realmz Decompilation (`realmz-decomp`)

C89 source reconstruction, automated Classic Mac 68k build pipeline, and Systemless differential verification for **Realmz** (1994–2002) by Tim Phillips / Fantasoft.

All **23 reconstructed versions** (**7,362 / 7,362 functions**) compile cleanly into bootable Classic Mac applications using headless **THINK C 5.0.1** inside [Systemless](https://github.com/benletchford/systemless) and pass automated side-by-side pixel/state differential oracles against the original binaries.

---

## Supported Versions

| Version | Year | Original Compiler | Functions | Highlights | Unified Build & Oracle |
|---|---|---|---:|---|---|
| **[1.2.2](versions/1.2.2/docs/diff_122_vs_modern.md)** | 1994 | THINK C 5.0.1 | 227 / 227 | Original shareware release (11 segs) | **PASS** (boot + 26-ckpt combat actions) |
| **[1.5.4](versions/1.5.4/DIFF_VS_122.md)** | 1994 | THINK C 5.0.1 | 224 / 224 | 210-byte `Monster204`, 32-byte `Realmz Preferences`, `DLOG 167` | **PASS** (`0.060%` overland, `0.107%` items) |
| **[1.6.2](versions/1.6.2/DIFF_VS_122.md)** | 1995 | THINK C 5.0.1 | 226 / 226 | Expanded `CODE 2..12` engine, `MENU 130` scenarios, Note Keeper | **PASS** (`0.060%` overland, `0.023%` items) |
| **[2.0.4](versions/2.0.4/docs/diff_204_vs_122_modern.md)** | 1995 | THINK C 5.0.1 | 241 / 241 | Offscreen `GWorld` 3D dungeon renderer | **PASS** (`0.060%` overland, `0.029%` items) |
| **[2.2](versions/2.2/DIFF_VS_204.md)** | 1995 | THINK C 5.0.1 | 310 / 310 | `:Data Files:*` layout, MAD1/PlayerPRO music, `MENU 145/146` | **PASS** (`0.060%` overland, `0.274%` items) |
| **[2.2.2](versions/2.2.2/DIFF_VS_204.md)** | 1995 | THINK C 5.0.1 | 279 / 279 | 2.2 bugfix release, MAD1 tables, 61-row combat tiles | **PASS** (`0.157%` overland, `0.274%` items) |
| **[2.4](versions/2.4/DIFF_VS_204.md)** | 1995 | THINK C 6 / Symantec 7 | 242 / 242 | `:Character Files:Data CD`, `:Realmz Aux A/B`, 40-byte `PRFN 128` | **PASS** (`0.194%` overland, `0.441%` items) |
| **[2.5](versions/2.5/DIFF_VS_204.md)** | 1996 | THINK C 6 / Symantec 7 | 325 / 325 | 307 KB engine, 57-byte `PRFN 128`, `CODE 14/15` GWorld/NPCs | **PASS** (`0.193%` overland, `0.392%` items) |
| **[3.0](versions/3.0/DIFF_VS_33.md)** | 1996 | THINK C 6 / Symantec 7 | 337 / 337 | First 3.x release; PlayerPRO 4 (`CODE 16`), 3-`ppat` UI, `0x7110` maps | **PASS** (`0.076%` overland, `0.186%` items) |
| **[3.1](versions/3.1/DIFF_VS_33.md)** | 1996 | THINK C 6 / Symantec 7 | 355 / 355 | 3.x update; 76-entry serial / 30-entry name tables, 3-`ppat` UI | **PASS** (`0.076%` overland, `0.186%` items) |
| **[3.3](versions/3.3/docs/diff_33_vs_204.md)** | 1996 | THINK C 6 / Symantec 7 | 377 / 377 | PlayerPRO 4 MOD music, fog-of-war, `scrolltext` | **PASS** (Bywater + brothel combat) |
| **[4.1.2](versions/4.1.2/DIFF_VS_33.md)** | 1997 | THINK C 6 / Symantec 7 | 382 / 382 | 6-attribute system, ascending AC, custom names | **PASS** (`0.061%` overland) |
| **[4.2](versions/4.2/DIFF_VS_412.md)** | 1997 | THINK C 6 / Symantec 7 | 382 / 382 | `combat` in `CODE 4`, monster Haste `bonusattack`, 91-serial `checkpirate` | **PASS** (`0.061%` overland, `0.060%` walked) |
| **[4.3.4](versions/4.3.4/DIFF_VS_412.md)** | 1997 | THINK C 6 / Symantec 7 | 371 / 371 | Separate `STRS 0`, 64-byte `PRFN 128`, `Data Desert`, `Data Solids` | **PASS** (`0.000%` title, `0.061%` overland) |
| **[5.1](versions/5.1/DIFF_VS_515.md)** | 1998 | THINK C 6 / Symantec 7 | 380 / 380 | Data-driven `Data Race`/`Data Caste`, 1-arg `cancast`, 15 game segments | **PASS** (`0.000%` title, `0.061%` overland) |
| **[5.1.5](versions/5.1.5/DIFF_VS_412.md)** | 1998 | THINK C 6 / Symantec 7 | 418 / 418 | Final 68k THINK C release; data-driven races/castes/tiles | **PASS** (`0.061%` overland) |
| **[6.1.2](versions/6.1.2/DIFF_VS_515.md)** | 1999 | CodeWarrior 68k Far | 308 / 308 | External *Family Jewels* resources, QuickTime `movie`, ColorGammaLib | **PASS** (`0.061%` overland) |
| **[6.2](versions/6.2/DIFF_VS_612.md)** | 1999 | CodeWarrior 68k Far | 311 / 311 | 20-deep AP call stack (`pushonstack`/`pulloffstack`), `updatecanlist`, 5 spell anims | **PASS** (`0.000%` title, `0.061%` overland) |
| **[7.0.4](versions/7.0.4/DIFF_VS_612.md)** | 1999 | CodeWarrior 68k Far | 333 / 333 | Myriad `Myr*` cross-platform layer, `DoQuitRealmz`, stat cap 30, +4 scenarios | **PASS** (`0.000%` title, `0.061%` overland) |
| **[7.0.9](versions/7.0.9/DIFF_VS_612.md)** | 2000 | CodeWarrior 68k Far | 339 / 339 | *Divine Right 7.0.9* (`DVRT`) engine + Divinity scenario-testing extensions (`warp`) | **PASS** (`0.000%` exact, 10/10 ckpts) |
| **[7.1.2](versions/7.1.2/DIFF_VS_612.md)** | 2000 | CodeWarrior 68k Far | 333 / 333 | Final 640×480 68k release; 5,999-line journal, Update Gems 1..7, custom scen reg | **PASS** (`0.000%` title, `0.061%` overland) |
| **[8.0.7-beta](versions/8.0.7-beta/DIFF_VS_712.md)** | 2002 | CodeWarrior 68k Far | 331 / 331 | 800×600 widescreen UI (`15×13` viewport), `quickinfo`/`updateshopwings`, PlayerPRO removed (`CODE 2` ANSI) | **PASS** (`0.000%` title/items, `0.061%` overland) |
| **[8r1](versions/8r1/DIFF_VS_712.md)** | 2002 | CodeWarrior 68k Far | 331 / 331 | Final Classic Mac 68k release (`v8.0.7`); 800×600 UI, `quickinfo` bar, 16B `DeathQueueEntry`, opcode 105 | **PASS** (`0.000%` title, `0.061%` overland) |

> See **[`docs/VERSIONS.md`](docs/VERSIONS.md)** for full per-segment match tables, version diffs, function maps, and the complete `tools/` index.

---

## Quick Start

Full build, IDE (THINK C 5/6/7, CodeWarrior Pro, Retro68K), and verification instructions live in **[`BUILD.md`](BUILD.md)**.

```bash
# 1. Fast (<1s) host C89 syntax & cross-TU pre-check across all 23 versions
python tools/check_c89_host.py --all

# 2. Build a bootable unified Classic Mac 68k app (1.2.2 .. 8r1)
python tools/build_unified_app.py 1.2.2

# 3. Run side-by-side Systemless differential oracles (original vs rebuilt) across all 23 versions
python tools/oracle_diff.py --all --repackage

# 4. Run the binary-truth static auditors (jump tables, A5 globals, DATA 0, I/O, click coords)
python tools/audit_jt_and_a5.py --all
python tools/audit_a5_truth.py --all
python tools/verify_binary_truth.py --all

# 5. Run the 52-test byte-matching regression suite (requires reference binaries + THINK C 5.0.1)
python -m unittest discover -s tools -p "test_*.py" -v
```

---

## Standalone Libraries

- **[`libs/playerpro4/`](libs/playerpro4/README.md)** — Standalone, zero-dependency C89 reconstruction of Antoine Rosset's 68k **PlayerPRO 4 / MADLibrary (`MADG`)** tracker music engine (**94 functions**, 8 modular `.c` files + `include/PlayerPRO4.h`), used by Realmz `3.3`–`5.1.5` and portable to THINK C, CodeWarrior 68k, and Retro68K.
- **[`libs/playerpro5/`](libs/playerpro5/README.md)** — Standalone, zero-dependency C89 reconstruction of Antoine Rosset's 68k **PlayerPRO 5 / MADLibrary 5 (`MADH`)** tracker music engine (**145 functions**, 8 modular `.c` files + `include/PlayerPRO5.h`), used by Realmz `6.1.2` with multi-sample instruments, envelopes, plug-ins, linear interpolation, MicroDelay, Reverb, Surround, and de-clicking.

---

## Repository Layout

```text
BUILD.md              Build, boot-test, Classic Mac IDE, and verification guide
docs/VERSIONS.md      Complete per-segment tables, version docs index, and tools list
libs/playerpro4/      Standalone 68k PlayerPRO 4 / MADLibrary C89 music engine
versions/<ver>/       Per-version 8.x-named C89 source (src/), build config (project/),
                      CC BY-NC-SA 4.0 resources (resources/), harnesses, and docs
tools/                Headless THINK C builder, Systemless oracles, binary-truth auditors, & tests
```

---

## License

Reconstructed C89 source code and Classic Mac non-code UI/art/audio resources under `versions/*/resources/` are distributed under **CC BY-NC-SA 4.0** — the same license under which Tim Phillips / Fantasoft released the Realmz source code. See [`LICENSE`](LICENSE) for full terms.

> Reference binaries, extracted dumps, and build outputs (`Ref/`, `extracted*/`, `build/`) are excluded via `.gitignore`.
