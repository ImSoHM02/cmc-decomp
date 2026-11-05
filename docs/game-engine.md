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

### 2.1 Alchemy's reflection system (lane types1)
- Alchemy describes its own classes at run time: 469 classes register an igMetaObject (462 Alchemy, 7 in the game code: four `ss*` classes registered from `0x340CA0`-`0x341790` and `ParticleArray`, `ParticleTimer`, `ParticleInfo` from `0x3D5060`-`0x3D59F0`), plus igObject, which the ark core (`func_00135060`) creates by hand with the first meta-field types. Nothing is a static table; each class's registration function passes its name, size, parent and callbacks to the register routine `0x15E830`, and a field-setup callback declares the fields with their types, names and byte offsets. `tools/alchemy_meta.py` reads those calls back and writes `include/alchemy/` (one C++ header per class), `docs/alchemy-classes.md` (the evidence and a table of every class) and `config/alchemy_names.txt`.
- What it holds: 1,591 fields with offset and type (int, float, bool, enum, string, object reference with the referenced class, memory reference with the element type, fixed arrays with their counts, vectors and matrices), 66 enums with member names and values, and each field's default and copy/persist flags. The metadata describes the metadata too: igMetaObject and igMetaField are registered classes, so their own members (`_sizeofSize`, `_vTablePointer`, `_offset`, `_metaObject`...) name the register routine's arguments.
- Virtual getMeta is at vtable offset 0x50 in every class; it ties 465 classes to their vtables. 123 more vtables inherit their base's getMeta: unregistered subclasses, probably template instances (the typed lists' constructors pass through one each).
- The generated layouts compile with the Alchemy compiler (3.0b38-030307, `-lang c++`) with every sizeof and field offset checked at compile time (2,025 checks).
- Three getMeta functions, `0x116340`, `0x116370` and `0x1C9470`, are 16-byte functions reached only through vtables; the current split leaves them inside the function before them.

### 2.2 Sony SDK and libc (lane sdknames1)
Library extents are in `docs/units.md` "Sony SDK"; the names are in `config/sdk_names.txt`, written by `tools/sdk_names.py` with one evidence note per hand-assigned name. Counts below are direct calls (`jal`/`j`) from the game code (`0x2A7270`-`0x3D8748`) and from Alchemy; 1,241 of the game's 1,280 call sites into the block now land on a named function.
- **Start-up:** crt0's `_start` clears bss, runs SetupThread/SetupHeap and `_InitSys` (the kernel patches), FlushCache(0), Alchemy's static-init walker `0x134C70`, then `main` at `0x2B70F0` with argc/argv from `0x47EC80`, then `exit`.
- **Sound (libsdr):** the game's sound code drives the IOP sound library through `sceSdRemote` (86 calls), after one `sceSdRemoteInit`. Alchemy does not use it.
- **Own IOP modules:** the game calls `sceSifCallRpc` 44 times and `sceSifCheckStatRpc` 44 times itself, so it talks to IOP modules of its own over RPC besides the Sony ones; it allocates IOP memory with `SifAllocIopHeap` (19 calls) and frees it through the wrapper `0x289DA8` (20 calls, around `SifFreeIopHeap`, its Sony name unknown). It reboots the IOP with `SifIopReboot` (2 calls, probably with `IOPRP271.IMG`) and waits on `SifIopSync`; modules load with `SifLoadModule`.
- **Disc (libcdvd):** `sceCdInit`, `sceCdMmode`, `sceCdDiskReady`, `sceCdSearchFile`, `sceCdRead`, `sceCdSync`, `sceCdGetError`, and the streaming set `sceCdStInit`/`sceCdStStart`/`sceCdStRead`/`sceCdStStop` (probably the movie player's data feed).
- **Movies (libmpeg/libipu):** nine libmpeg entry points are called once or twice each from the game (`0x280AF8`, `0x280BA8` with "The size of work area is too small", `0x280270`/`0x280290` demultiplexers, `0x280E00` and others). Their Sony names are not proven yet, so they keep `func_` names.
- **Memory card (libmc):** `mcInit`, `mcGetInfo`, `mcOpen`/`mcClose`/`mcRead`/`mcWrite`, `mcSync` (polled after each), `mcMkDir`, `mcDelete`, `mcFormat`, `mcUnformat`, `mcChangeThreadPriority`, all from the game; names follow ps2sdk's libmc, matched on the RPC command numbers.
- **Pad (libpad, libmtap):** Alchemy's input layer does the pad work (`padInit`, `padPortOpen`, `padSetMainMode`, `padSetActAlign`, `padSetActDirect`, press mode, `padGetState`); the game itself only calls `padRead` once. Alchemy opens the multitap (`sceMtapPortOpen`).
- **Graphics (libgraph, libdma):** Alchemy calls `0x2792E8` 16 times (it ends in SetGsCrt, so probably the GS reset); the game calls `sceGsSyncPath`, `0x2795A0` (its message names sceGsDefDispEnv) and two small libgraph functions. The game makes no direct libdma calls.
- **libc and math:** `memcpy` (153), `memset` (113), `sprintf`, `strlen`, `strcpy`, `printf`, `rand`/`srand`, `atoi`, `strcmp`, `qsort`, `bsearch`; float maths through `sqrtf` (28), `sinf`, `cosf`, `acosf`, and double `sqrt`, `sin`, `cos`, `atan2`, `acos`. Alchemy adds `sscanf`, `strstr`, `strcat` and the `str*` family.
- **Compiler runtime:** MWCC's soft-double calls land in Sony's libgcc (fp-bit with the GOFAST names): `fptoui` (float to unsigned, 197 calls), `fptodp`, `dptofp`, `dpmul`, `dpadd`, and the 64-bit `__divdi3`, `__muldi3`, `__udivdi3`, `__umoddi3`, `__floatdisf`.
- **Syscall numbering:** Sony's alarm stubs are SetAlarm `0xFC`, ReleaseAlarm `0xFD`, iSetAlarm `-0xFE`, iReleaseAlarm `-0xFF` (ps2sdk numbers the middle two the other way); the SIF RPC end handler `0x285860` re-arms itself through iSetAlarm(10, ...) when the reply DMA is busy. The main stub table numbers `0x54`-`0x5A` as event flags, while the kernel-patch objects call the same numbers as the TLB functions the patches install.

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
- **Sections and their order** (MWCC 3.0b38 and `mwldps2`, tested with small C++ files; units1). Every function and every data object gets its own section: `.text` per function, `.data` per initialised object and per string literal (in the test build, without `-str readonly`; with it, as zlib1 found for the libraries, they go with the read-only data, where Alchemy's are), `.rodata` per const object, switch table and typeinfo, `.bss` per object, `.vtables` per vtable, `.init` for the file's `__sinit_<file>` and `.ctor` for its pointer. The linker places output sections in the order `.data`, `.rodata`, `.init`, `.ctor`, `.vtables`, small data, `.sdata`, `.sbss`, `.bss` (shipped image, `docs/units.md` "Data") and inside each section takes the objects in link order, the same order as their code.
- **Order inside one file's section** is the object's section order, which the linker keeps: file-scope objects first, in definition order, then each function's literals, switch tables and local statics, in function order; vtables come last in reverse order of class definition (the test file's `Derived` before `Base`). zlib in the shipped image follows it: `inftrees.c`'s `fixed_bl`, `fixed_bd`, `fixed_tl`, `fixed_td` at `0x3FD090`…`0x3FE0A0` in definition order, then `infutil.c`'s `inflate_mask` at `0x3FE1A0`; in `.rodata`, `inftrees.c`'s `cplens`, `cplext`, `cpdist`, `cpdext` (`0x43D810`…`0x43D990`) and then the strings of `inflate_trees_bits` and of `inflate_trees_dynamic`, in function order; `infblock.c`'s `border` (`0x43D570`), then `inflate_blocks`'s strings, then its switch table (`0x43D650`). No data order is reversed except vtables.
- **Literal pooling:** equal string literals are pooled within one object (the test: one `"%d"` for two functions) and never merged across objects by `mwldps2` (two objects with the same literals keep two copies each). zlib's "invalid distance code" exists twice, once for `infcodes.c` and once for `inffast.c`. Copies of one literal inside one file come only from inline or template instances (Alchemy has a message five times, 0x30 bytes apart).
- **Deferred inline functions:** out-of-line copies of inline functions (Alchemy's inline virtual `getMeta`) are written after all other functions of the file; weak copies the linker keeps (destructors of `igRef<T>`) follow them. A file's last functions are therefore a run of small, vtable-only functions.
- **Dead stripping** removes whole files' code too: Alchemy's second static initialiser owns a static object at `0x46F348` but its file has no function left in `.text`.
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
