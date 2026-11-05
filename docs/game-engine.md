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

### 2.1 Alchemy's reflection system (lane types1)
- Alchemy describes its own classes at run time: 469 classes register an igMetaObject (462 Alchemy, 7 in the game code: four `ss*` classes registered from `0x340CA0`-`0x341790` and `ParticleArray`, `ParticleTimer`, `ParticleInfo` from `0x3D5060`-`0x3D59F0`), plus igObject, which the ark core (`func_00135060`) creates by hand with the first meta-field types. Nothing is a static table; each class's registration function passes its name, size, parent and callbacks to the register routine `0x15E830`, and a field-setup callback declares the fields with their types, names and byte offsets. `tools/alchemy_meta.py` reads those calls back and writes `include/alchemy/` (one C++ header per class), `docs/alchemy-classes.md` (the evidence and a table of every class) and `config/alchemy_names.txt`.
- What it holds: 1,591 fields with offset and type (int, float, bool, enum, string, object reference with the referenced class, memory reference with the element type, fixed arrays with their counts, vectors and matrices), 66 enums with member names and values, and each field's default and copy/persist flags. The metadata describes the metadata too: igMetaObject and igMetaField are registered classes, so their own members (`_sizeofSize`, `_vTablePointer`, `_offset`, `_metaObject`...) name the register routine's arguments.
- Virtual getMeta is at vtable offset 0x50 in every class; it ties 465 classes to their vtables. 123 more vtables inherit their base's getMeta: unregistered subclasses, probably template instances (the typed lists' constructors pass through one each).
- The generated layouts compile with the Alchemy compiler (3.0b38-030307, `-lang c++`) with every sizeof and field offset checked at compile time (2,025 checks).
- Three getMeta functions, `0x116340`, `0x116370` and `0x1C9470`, are 16-byte functions reached only through vtables; the current split leaves them inside the function before them.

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
- **3.0b38 (zlib, libpng):** the official zlib 1.1.3 and libpng 1.0.8 sources, compiled whole with `-O4,p -sdatathreshold 0 -str readonly`, rebuild all 149 functions and their data byte for byte (lane zlib1). No construct needed adjusting, so for this build the compiler is fully deterministic from the source.
- **`long` is 64 bits** under MWCC PS2: `unsigned long` arithmetic uses `ld`/`sd` and calls `__umoddi3` (zlib's `adler32`). `int` is 32 bits. (zlib1)
- **Sections:** one section per function and per data object, in source order; a function's string literals and jump tables come right after the previous function, before it. Data sections take the size class's alignment (4, 8 or 16), and the image raises the 4s to 8. (zlib1)
- **Dead-stripping:** the original linker dropped every unreferenced function and data object: zlib keeps 23 of its functions (`deflate.c` gives only `deflateEnd`, `zutil.c` only `zcalloc`/`zcfree`), libpng 126; the copyright strings, `z_errmsg` and `png_pass_mask` are gone. (zlib1)
- **Floating point:** `float` is hardware single precision; `double` is software, through the Metrowerks runtime calls `fptodp`, `dpadd`, `dpmul`, `dpdiv`, `dptofp` and others (`0x2a64a8`-`0x2a7270`, at the end of the Sony block) and the comparisons `_dpfne`/`_dpflt`/`_dpfle`/`_dpfgt` and `_d_utod` at `0x100000`. (zlib1)
- **`-str readonly`:** string literals sit with the read-only data. (zlib1)

### 8.3 The libraries' place in the game
- libpng is used read-only by an Alchemy PNG loader (probably `igFileImagePng`, whose name is in the strings): `png_create_read_struct_2` with Alchemy's allocator (`PNG_USER_MEM_SUPPORTED`), `png_set_strip_16`, `png_set_packing` for paletted images under 8 bits, `png_set_gray_1_2_4_to_8`, `png_set_tRNS_to_alpha` and a user transform (`func_001B1240`). Interlaced PNGs and iCCP profiles are not supported in this build. (zlib1)
- The 15 functions after zlib (`0x278e10`-`0x2790b8`, `lib/after_zlib`) are Alchemy-compiled C++ (the `daddu`/`sq` idioms), called from the game code: three identical destructors of a holder of a reference-counted Alchemy object (decrement the count at `+4`, masked to 23 bits, call `0x15f5d0` when it reaches zero, then `operator delete` at `0x1004f0` when asked), three static getters returning class metadata pointers from `.bss` (`0x46ede8`, `0x46ee38`, `0x46efe8`), field getters and two virtual-call thunks (vtable slots `0x50` and `0x5c`). They look like out-of-line inline members of Alchemy-derived classes, emitted in one object that the link placed after zlib. (zlib1)

## 9. Unused and leftover content
- Six archives named in the ELF are not on the disc (section 4).
