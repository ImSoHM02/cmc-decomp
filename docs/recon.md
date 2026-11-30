# Recon: Yu-Gi-Oh! Capsule Monster Coliseum (PS2, USA)

Phase 0 findings, 2026-11-06: the target binary, prior art, tools and compilers. The detailed, sourced research reports stay outside the repository; this is the durable summary. It records what was known before Phase 1. Where later work settled a question, the item says so and points to the current doc: compilers and regions in `docs/toolchain.md` section 1, the build in `docs/building.md`, the rules in `docs/contributing.md`.

## Summary

| | |
|---|---|
| Target | PS2, USA, SLUS-20940, v1.00 (NTSC). Disc image matches Redump exactly (entry 21303; 2,079,490,048 bytes, SHA-1 `62e1a2b79175af6d85aad64a5b283e892135adb6`). Main ELF `SLUS_209.40`, 3,598,896 bytes, SHA-1 `7e40ec73e5d6c3f7712c144f50c2f37a44166cce`. Stripped, linked 2004-08-06. |
| Executables | One EE ELF, no overlays (archives were scanned for code; none). One game-written IOP module, `SNDCTLTX.IRX` ("WinkySoundDriver" v4.00, about 44 functions). |
| Size | About 11,200 functions, 2.9 MB of code. The game's own code is about 3,290 functions (1.23 MB); the rest is middleware and libraries. |
| Language | C++ (MW RTTI and exception strings, vtables), much of the game code written in a C style. |
| Prior art | No public decomp, disassembly, split or port of this game in any region. Importable: only zlib 1.1.3 and libpng 1.0.8 from upstream source. Nothing public for Alchemy or for Sony SDK 2.7. |
| Learn from | `kira-502/dotr-decomp` (Konami, CodeWarrior PS2, CC0, fully matched main ELF) and its `decomp-kit`; `2Tie/mh1j`. Not `dreamingmoths/memory-of-alessa` (Konami, MWCC PS2): since 2026-09-26 that project bars AI agents, so this project neither reads nor uses it. |
| Compilers | Three toolchains (table below). Game code: a Metrowerks CodeWarrior PS2 build close to 3.0–3.0.3 but **not reproduced by any of the 22 builds on decomp.me**. Alchemy: a CodeWarrior build with the 3.0–3.0.3 shape. Sony SDK: Sony's prebuilt ee-gcc. The `.comment` banner names only the linker. Phase 1 confirms by a fingerprint lane. Since then: zlib, libpng and Alchemy have their builds, and the game uses a reconstructed compiler (`docs/toolchain.md` section 1). |
| Tools | splat 0.50.1 (`ps2`, `MWCCPS2` set by hand), mwccgap, binutils-mips-ps2-decompals v0.10, objdiff 3.8.3, m2c (`mipsee-mwcc-c++`), PCSX2 v2.8.2, mwccps2-debugger (needs a profile for our build). Compilers run natively on Windows with the stub licence DLL. |
| Symbols | None, in any region or demo. Alchemy's reflection data leaves 457 class names and about 1,260 field names as strings. |

### Risks
1. **The game's compiler build is not in hand.** Its code pairs `paddub` register moves with `sd $ra` saves; 2.3.3/2.4 give `paddub` with `sq $ra`, and 3.0–3.0.3 give `daddu` with `sd $ra`. If no flag explains it, the build may be one nobody has published, which would block matching the game code until it turns up. Outcome: none of the 23 public builds tested is the game's, and the game builds with a patched public build instead (`docs/contributing.md` "Goal"; its open differences are in `docs/toolchain.md` 5.11).
2. **Two thirds of the code is middleware with no outside help.** Alchemy alone is 6,858 functions (1.4 MB), proprietary, and built with a different compiler build than the game.
3. **Byte-identical relink is unproven.** The shipped ELF has one merged, unnamed load section, which `mwldps2` probably does not emit as is; a post-link step may be needed. Outcome: the build is byte-identical; the ELF header and section-header tail are linked as blobs (`docs/building.md` "What the build does").
4. **Function discovery.** About 4,300 functions are reached only through vtables and pointer tables (including a 1,308-entry handler table); the splitter will merge them unless those tables are seeded.
5. **Checking tools.** No MIPS equivalence checker exists (we port ours; they are now the gates in `tools/README-gates.md`); m2c has no VU0/COP2 support (17 Alchemy functions use VU0). The decomp.me compilers and the licence stub are community copies with no stated licence.

## Details

### Compilers by region

Idiom counts over the whole ELF (2026-11-06). The callee-saved store width separates the toolchains: Alchemy saves with 128-bit `sq` like the CodeWarrior regions, while the Sony block uses `sd`.

| Region | Range | Functions | KB | Moves (`paddub` / `daddu`) | `$sN` saves (`sq` / `sd`) | Compiler (best guess) |
|---|---|---|---|---|---|---|
| CodeWarrior C++ runtime | `0x100000`–`0x1027f0` | 45 | 10 | 179 / 0 | 84 / 0 | the game's CodeWarrior build |
| Intrinsic Alchemy v3.0 -0614 ("Built by terada", 2004-06-14) | `0x1027f0`–`0x262280` | 6,858 | 1,407 | 0 / 32,490 | 9,728 / 63 | CodeWarrior, 3.0–3.0.3 shape (test compiles of one function) |
| libpng 1.0.8 + zlib 1.1.3 | `0x262280`–`0x2790b8` | 163 | 92 | 0 / 1,977 | 390 / 8 | same as Alchemy; can calibrate that build |
| Sony SDK 2.7.0/2.7.1, crt0 (entry `0x2790b8`), newlib libc | `0x2790b8`–`0x2a7270` | 887 | 184 | 0 / 5,298 | 1 / 1,451 | Sony's prebuilt ee-gcc |
| Game code | `0x2a7270`–`0x3d8748` | 3,243 | 1,221 | 17,612 / 0 | 5,371 / 1 | a CodeWarrior build not on decomp.me |
| Alchemy VU1 microcode | `0x3d8780`–`0x3ec6c0` | 167 entry points | 80 | | | hand-written |

Data and rodata run to `0x46e800`, bss to `0x50ab80`; gp is `0x476670` with about 1 KB of small data. The function count is a heuristic (jal targets, starts after `jr ra`, starts reached from data; about ±5%); spimdisasm alone finds 4,809.

### Duplicates
Masked duplicate bodies are rare in game code (2,491 distinct among 2,578 functions of 8+ instructions) and common in Alchemy (3,388 among 5,164, from templates). Only 4 bodies are shared between executables.

### Tool choices
The build follows the pattern of `2Tie/mh1j` and other MWCC PS2 decomps: splat, mwccgap with `mwccps2.exe`, decompals binutils, an `mwldps2` `.lcf`, objdiff. The byte-identical check starts on the loadable image (segment 0) plus an ELF-header check, then the whole file once the post-link step is known. PCSX2 runs portable or with `-datapath` in a scratch folder, `-batch -nogui -fastboot`, muted, PINE on 127.0.0.1.

### Community
decomp.dev closed its public index on 2026-10-16 over AI "finish" forks and rushed ports; it does not ban AI. N64Recomp and Zelda64Recomp ban AI-written contributions. Same-platform AI-assisted decomps (DotR, GT4, DQ8) say so openly in their READMEs. The living community for this game is its modders: MajinWamu (CMC Randomizer), ManakoDE, Oak (Libra Mod), cecilbowen (stat calculator), Arapapa (widescreen patch). Credit any of their findings we use (`CREDITS.md`).

Projects whose policy bars AI agents are neither read nor used: `dreamingmoths/memory-of-alessa` (Silent Hill 2 and 3, since 2026-09-26). Repositories that ship game files are not cloned (`cnk-decomp` carries a retail ELF). The rules are in `docs/contributing.md` "Repository rules".

### Open questions
- The game's exact CodeWarrior build and flags (Phase 1 fingerprint lane, first). Still open: no public build is the game's; the build uses a reconstruction (`docs/compiler-id.md`, `docs/toolchain.md` section 5).
- Whether `mwldps2` (or `eefixup.exe` in the 3.0.1b95+ bundles) produces the merged single-section ELF. Settled: the header and section-header tail are linked as blobs, and the output is byte-identical (`docs/building.md` "What the build does").
- The developer (WinkySoft, possibly with KCEJ): unverified.
- The `D_*.BIN` table-of-contents format and the `Q_` image format (not needed for matching).
- `SNDCTLTX.IRX` (IOP, R3000, iop-gcc) is not analysed; it is a separate small target.
- sce-symbol-scanner's accuracy and licence on this ELF.
