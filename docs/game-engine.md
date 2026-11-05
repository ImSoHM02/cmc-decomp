# How the game works (handbook)

The one place that explains the game: engine layers, systems, data, file formats, the original's own quirks and bugs, and the compiler facts that shape the code. Every lane that learns something new about the game adds it here in the same commit.

Rules:
- Facts only, each with its evidence: a function name, an address, a file offset, or an emulator run with its settings. Say "probably" where it is an inference.
- Keep sections numbered. Other docs cite them as "handbook 3.6".
- When a section passes about 30 KB, give it a short summary at its top and keep the details below.

## 1. Overview
- PlayStation 2, Emotion Engine (R5900). One main executable, `SLUS_209.40`, linked 2004-08-06; no overlays or code modules on the disc (the `D_*.BIN` archives hold data only). Recon: `docs/recon.md`.
- One load segment at `0x100000`: code to `0x3d8748`, Alchemy VU1 microcode `0x3d8780`-`0x3ec6c0`, data and rodata to `0x46e800`, bss to `0x50ab80`. gp is `0x476670`. Entry (crt0) at `0x2790b8`.
- Code regions, in address order: CodeWarrior C++ runtime (45 functions), Intrinsic Alchemy v3.0 (6,858), libpng 1.0.8 + zlib 1.1.3 (163), Sony SDK 2.7.0/2.7.1 with crt0 and newlib libc (887), game code (3,243, `0x2a7270`-`0x3d8748`). Counts are recon estimates.
- C++: Metrowerks RTTI and exception strings, vtables; much of the game code is written in a C style. A 1,308-entry handler table sits at `0x415180`-`0x417c68`.
- Game-defined Alchemy classes include `ssTimeTransform`, `ssExBlendFunctionAttr`, `ssCustomAnimationCombiner` and `ssBlendFunctionAttr`.

## 2. Engine layers
- **Rendering:** Intrinsic Alchemy v3.0 -0614 (Static/Release), "Built by terada" on 2004-06-14. Settings come from `ALCHEMY.INI` on the disc (`IG_GFX_*` array sizes, module and shader paths, a pool pre-size of 27,839,744 bytes). Its VU1 microcode has 167 named entry points (transform, lighting, clipping, fog, multipass, skinning, particles); a table of their names sits at `0x3f98f0`.
- **Disc and modules:** the game loads the IOP image `IOPRP271.IMG` and IOP modules from `cdrom0:\IRX\`, and plays `MOVIE\MOVnnn.PSS` movies.
- **Saves:** memory card directory `BASLUS-20940`.

## 3. Systems

## 4. Data and file formats
- The ELF names 24 archives; 18 are on the disc (`D_MESS`, `D_SCE`, `D_BTTDAT`, `D_ANM`, `D_BTTUNI`, `D_SYS`, `D_SE`, `D_AUDIO`, `D_MAP`, `D_BTTFAC`, `D_MOJI`, `D_FACE`, `D_BTTF~1`, `D_CAM`, `D_EFF`, `D_MAPUNI`, `D_CHAR`, `D_MODEL`, all `.BIN`) plus `VOICE.BIN`. Six named ones are absent: `D_BTUNIT`, `D_RBG`, `D_BITM`, `D_EVENT`, `D_MOVIE`, `D_BGM`. Their name table is at `0x440a60`-`0x440be8`.
- The archives mostly hold Alchemy IGB scene files (about 4,370), Sony sound banks, images and audio. The table-of-contents layout and the `Q_` image format are not decoded yet.

## 5. Text and fonts

## 6. Sound driver
- IOP module `SNDCTLTX.IRX`, "WinkySoundDriver" v4.00, about 44 functions in 10.6 KB; the only game-written IOP code. Stock Sony modules beside it: LIBSD, MODHSYN, MODMIDI, MODSEIN, SDRDRV, PADMAN, SIO2MAN, CDVDSTM, MCMAN, MCSERV.

## 7. The original's bugs and quirks
What the decompilation reproduces on purpose. For each one: what happens, whether a player can see it, and the evidence.

## 8. Compiler facts
### 8.1 Compilers and flags per region (summary; the evidence is in `docs/compiler-id.md`)
- Game and CW runtime: Metrowerks CodeWarrior for PS2, exact build being identified (`paddub` moves, `sq` callee saves, `sd $ra`).
- Alchemy, zlib, libpng: CodeWarrior for PS2 with the 3.0-3.0.3 shape (`daddu` moves, `sq` saves).
- Sony SDK and libc: Sony's prebuilt ee-gcc (`sd` saves).
- The `.comment` banner `MW MIPS C Compiler (2.4.1.01)` comes from the linker and does not identify the compiler build.
### 8.2 Codegen rules verified on this codebase
Allocator, scheduler, pools, stack, inlining, and so on. Each rule has its evidence and the lanes that found it.

## 9. Unused and leftover content
- Six archives named in the ELF are not on the disc (section 4).
