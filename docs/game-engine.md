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
- **Alchemy's build layout** (units1; evidence in `docs/units.md` "Alchemy translation units"): the library was compiled as a few large files, probably one per Alchemy library, not one per class. Seven are found: `0x1027F0`–`0x1169E0` (attributes: `igViewportAttr`, `igVertexBlendStateAttr`, …), `0x1169E0`–`0x18D5C0` (the core: meta fields, lists, memory, files), `0x18D5C0`–`0x1911B0`, `0x1911B0`–`0x1C9820` (graphics: `IG_GFX_*` enums), `0x1C9820`–`0x1DDC30` (math: `igAABox`, vector code), `0x1DDC30`–`0x238790` (scene graph), `0x238790`–`0x23DC20`. Each file begins with a module-init function guarded by a one-byte `.sbss` flag that calls the file's class registrations, and ends with the out-of-line copies of its inline virtual methods (a run of three-instruction `getMeta` copies).
- **Alchemy class pattern:** per class, a constructor that stores the vtables, a registration function that takes the class-name string and the class's `_Meta` (a `.bss` pointer), getters for its own and its parent's `_Meta`, and a field-registration function that takes four parallel `.data` arrays (field type getters, field-name strings, field-key pointers in `.bss`, sizes). Alchemy's vtables carry no typeinfo (built without RTTI).
- **Static initialisers:** 20 `__sinit_*` functions sit in `.init` (`0x45A300`–`0x45BBD0`, inside the data block) and the constructor table `.ctor` (`0x45BBD0`–`0x45BC20`) lists them in link order; entries 1-6 are Alchemy's, 7-20 the game's. crt0 calls `func_00134C70` (an Alchemy stub that jumps to the runtime's `func_001027A0`), which walks the table through `func_00100AC0`; `func_00100A90` registers a static object's destructor and `func_00102790` (via `func_00134C80`) runs them at exit.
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
- **Sections and their order** (MWCC 3.0b38 and `mwldps2`, tested with small C++ files; units1). Every function and every data object gets its own section: `.text` per function, `.data` per initialised object and per string literal (in the test build; in the shipped image Alchemy's strings sit in `.rodata`, so its build used another string option), `.rodata` per const object, switch table and typeinfo, `.bss` per object, `.vtables` per vtable, `.init` for the file's `__sinit_<file>` and `.ctor` for its pointer. The linker places output sections in the order `.data`, `.rodata`, `.init`, `.ctor`, `.vtables`, small data, `.sdata`, `.sbss`, `.bss` (shipped image, `docs/units.md` "Data") and inside each section takes the objects in link order, the same order as their code.
- **Order inside one file's section** is the object's section order, which the linker keeps: file-scope objects first, in definition order, then each function's literals, switch tables and local statics, in function order; vtables come last in reverse order of class definition (the test file's `Derived` before `Base`). zlib in the shipped image follows it: `inftrees.c`'s `fixed_bl`, `fixed_bd`, `fixed_tl`, `fixed_td` at `0x3FD090`…`0x3FE0A0` in definition order, then `infutil.c`'s `inflate_mask` at `0x3FE1A0`; in `.rodata`, `inftrees.c`'s `cplens`, `cplext`, `cpdist`, `cpdext` (`0x43D810`…`0x43D990`) and then the strings of `inflate_trees_bits` and of `inflate_trees_dynamic`, in function order; `infblock.c`'s `border` (`0x43D570`), then `inflate_blocks`'s strings, then its switch table (`0x43D650`). No data order is reversed except vtables.
- **Literal pooling:** equal string literals are pooled within one object (the test: one `"%d"` for two functions) and never merged across objects by `mwldps2` (two objects with the same literals keep two copies each). zlib's "invalid distance code" exists twice, once for `infcodes.c` and once for `inffast.c`. Copies of one literal inside one file come only from inline or template instances (Alchemy has a message five times, 0x30 bytes apart).
- **Deferred inline functions:** out-of-line copies of inline functions (Alchemy's inline virtual `getMeta`) are written after all other functions of the file; weak copies the linker keeps (destructors of `igRef<T>`) follow them. A file's last functions are therefore a run of small, vtable-only functions.
- **Dead stripping** removes whole files' code too: Alchemy's second static initialiser owns a static object at `0x46F348` but its file has no function left in `.text`.

## 9. Unused and leftover content
- Six archives named in the ELF are not on the disc (section 4).
