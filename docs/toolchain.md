# Toolchain reference

How the compilers, libraries and tools of this project behave, by tool. The evidence logs stay where they are; each fact points to them in brackets as (lane; doc "section"). Doc names are short: CI `docs/compiler-id.md`, MN `docs/matching-notes.md`, CO `docs/contributing.md` "Rulings", GE `docs/game-engine.md`, BU `docs/building.md`, GR `tools/README-gates.md`, ML `docs/matching-log.md` (search it with `grep -n "## LANE"`), HF `docs/hard-functions.md`, MP `tools/mwcc_patch/README.md`. Confidence: **many** means verified on many functions or a full build, **few** means seen once or on a handful, **hyp** means a hypothesis. Facts marked *(GC)* come from the owner's earlier GameCube project (MWCC GC 1.2.5n to 1.3.2, PowerPC; `.claude/playbooks/lessons.md`) and are unproven here.

## 1. Regions and builds

| Region | Range | Compiler | Flags (per file in `config/cflags.txt`) |
|---|---|---|---|
| CodeWarrior runtime | `0x100000`-`0x1027D0` | reconstructed game compiler (section 4); first file with `-Cpp_exceptions on` | `-O4,p -sdatathreshold 0 -lang c++` |
| Alchemy v3.0 (seven big units) | `0x1027D0`-`0x23DC20` | MWCC PS2 3.0b52-030722 (3.0b50-030527 ties) | `-O4,s -inline level=8,bottomup -prefix config/alchemy_prefix.h -flag explicit_zero_data -sdatathreshold 2 -str readonly -lang c++ -Cpp_exceptions off -RTTI off` |
| Alchemy PS2 layer (plain C in C++ mode) | `0x23DC20`-`0x262280` | 3.0.3-020716 patched `blockend_nop` (`3.0.3-020716-bn`) | `-O4,s -sdatathreshold 1 -str readonly -lang c++ -Cpp_exceptions off -RTTI off` |
| libpng 1.0.8, zlib 1.1.3 | `0x262280`-`0x278E10` | 3.0b38-030307 | `-O4,p -sdatathreshold 0 -str readonly -lang c` plus libpng's defines |
| after-zlib Alchemy object | `0x278E10`-`0x2790B8` | Alchemy idioms (`daddu`, `sq`) | stays assembly |
| Sony SDK 2.7, crt0, newlib | `0x2790B8`-`0x2A7270` | Sony's prebuilt ee-gcc | assembly (owner decision) |
| Game code | `0x2A7270`-`0x3D8748` | reconstructed `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3` | `-O4,p -sdatathreshold 0 -lang c++ -Cpp_exceptions off`; exceptions noted in section 2 |

Sources: `configure.py` `REGION_COMPILERS` and `config/cflags.txt` (current); compiler-id's opening table (zlib1, alch1, unify1, alch27/28, hazard2). Confidence: many (the build is byte-identical with these). The game's real compiler is none of the 23 public builds tested (compid1, compid2, deep1, cwinv1; CI "Game code", "Vendor evidence").

The executable's `.comment` banner, `MW MIPS C Compiler (2.4.1.01)`, comes from the linker and does not identify a compiler build (recon; GE 8.1). The Japanese R3.03 installer's linker is "MIPS PS2 Linker 2.4.1.0038" (cwinv1; CI "Vendor evidence").

## 2. Flags

| Flag | Effect in the output | Where it matters |
|---|---|---|
| `-O4,p` | Speed: under 3.0.3 it strength-reduces counted loops to an added offset and pads a `nop`; under 3.0b52 it adds a `nop` after a function-ending inlined destructor call and restores `s0` before `v0` | game, runtime, zlib, libpng (alch1; cflags comment for `alchemy_18D5C0`). Many |
| `-O4,s` | Size: counted loops index with an `sll` in the bottom test's slot; under 3.0b52 it switches off label alignment (`[0x5a5d32]` set) | Alchemy and the PS2 layer (alch1, alch28, kd33; CI "Join nops are label alignment"). Many |
| `-O3,p` | Same objects as `-O4,p` on every game unit | (compid3; CI "Inline settings"). Many |
| `-inline` (default) | A heuristic depth with no fixed level; in 2.3, levels 2-8 gave the same objects as the default on the game's C at the time | game (compid3). Many |
| `-inline level=N` | Inlines N levels; also inlines a recursive inline N times, calling the inner constructor only in the innermost copy; 8 is the maximum (9 is clipped) | `game_317E20` uses `level=5`; Alchemy `level=8` (alch4, compid3). Many |
| `-inline level=1` | Breaks two-level chains (an `igRef` destructor calling the inline `release`) | lost 28 game functions (compid3). Many |
| `-inline auto` | Inlines non-`inline` functions defined earlier in the file and still emits their global copy ("inline after use") | `game_2B2C00`, `game_300F70`, `game_32B1C0` (game66; cflags). Few |
| `-inline deferred` | Changes function order in every object | lost functions (compid3). Many |
| `,bottomup` (3.0b52) | Bottom-up inliner with a size limit; with `inline_max_size(240)` gives the original's out-of-line parent and `igRef` destructors in `instantiateVtable` | Alchemy (inline1, inline2; CI "Alchemy's inliner"). Many |
| `-prefix FILE` | Same objects as writing the file's pragmas at the top; the only way to give `#pragma inline_max_size(N)` (no command-line form) | `config/alchemy_prefix.h` (inline2). Many |
| `-sdatathreshold N` | Objects up to N bytes go to `.sdata`/`.sbss` and are reached through `$gp`; float and double literals go to the shared `$gp` pool when N > 0 | game 0 (but `game_340C20`, `game_3D4F40` use 1: a 1-byte module-init static through `$gp`); Alchemy 2 (a `short` in `alchemy_1027D0`'s `.sbss`); PS2 layer 1; zlib/libpng 0 (two zlib functions use `lui $at` for small statics) (zlib1, game3, alch60). Many |
| `-flag explicit_zero_data` | `= 0` globals and statics go to `.data` instead of `.bss`; a local aggregate with non-constant elements is cleared by copying a zero template instead of a byte loop | the 3.0b52 units (zdata1, clear1, clear2; MN 2). 2.3 and 3.0.3 have no `-flag` option; 3.0.3 takes the pragma. Many |
| `-str readonly` | String literals go to `.rodata` beside const data and jump tables (else `.data`) | zlib, libpng, Alchemy, `game_340C20` (zlib1, alchinfra1). Many |
| `-Cpp_exceptions off` | Calls in tail position become `j`; no `.exceptix` | everything but the runtime's first file. With exceptions on, every function with a frame gets a 12-byte `.exceptix` entry and tail calls stay `jal`+`jr` (alchinfra1; GE 8.2). Many |
| `-RTTI off` | Vtable word 0 is 0, no `__RTTI__` objects | Alchemy (alchinfra1). Many |
| `-lang c++` / `-lang c` | C-style game code compiles to the same words either way (47 functions) | (compid1). Many |
| `-cwd include` | The library's own headers are found next to its sources | zlib, libpng (cflags). Many |

Ruled out for the game's idiom set (moves, `$ra` width, branch-likely): every optimiser level, inline mode, language option, code model, debug flag, every backend pragma through `-pragma`, `#pragma processor` and the gcc-style `-m` options of the 3.0bNN builds (compid1; CI "Ruled out"). `#pragma interrupt on` saves `$ra` with `sd` only by saving every register.

Pragmas of interest to a matcher: `opt_strength_reduction off` (difference 3 probes), `opt_loop_invariants off` (crashes the game compiler if it starts after a unit's first function, since cpatch4's ported passes; hoist1), `explicit_zero_data off`/`reset` around a function (clear1, ruling pending), `conditional_move off` (2.4 only, +93 exact over 2.4's default; gcevid1), `fast_fptosi`, `inline_bottom_up`, `inline_max_size(N)` and `opt_unroll_count` (2.4 and 3.0 only), `padloop`, `dividefix`, `usefloatacc` (2.3.3 on; flag bytes `0x557BA1 + id`), `alignlabel` (2.3.3 only) (CI "Differences 1, 4, 5 and 21", gcevid1).

## 3. Telling the MWCC PS2 builds apart

Three opcode choices split the public builds into two families, and the game mixes them (compid1; CI "Three idiom markers"). Many.

| Build | Moves | Branch-likely | `$ra` save | Other markers |
|---|---|---|---|---|
| 2.3-991202 | `paddub rd,rs,$zero` | yes | `sq`/`lq` | narrow compares without promotion (`sltiu` on a `u8`); `mula.s`/`madda.s`; `$at` for every compare; no padloop, dividefix, inliner pragmas or unroller; 4-aligned functions |
| 2.3.3-000906 | `paddub` | yes | `sq` | promotes narrow compares; `mul.s, mul.s, adda.s, madd.s`; padloop (pads loops of up to 6 instructions to 7), dividefix, usefloatacc; `p2alignl 3` label alignment in loops; HI/LO hazard rule reversed against 2.3 |
| 2.4-001213 (EB0017) | `paddub` | yes | `sq` | as 2.3.3, plus `fast_fptosi`, `inline_bottom_up`, `opt_unroll_count` (unroll by 2); different if/else block order and list scheduler; `new T` keeps the constructor's return value |
| 3.0-011126 to 3.0.1b103 | `daddu` | never | `sd`/`ld` | base-plus-offset loop induction; IR invariant motion dead (bug, cpatch8); unroller (`IRO_LoopUnroller`); join `nop` on the join block |
| 3.0b38-030307 | `daddu` | never | `sd` | `addi` for a switch's case base; float constants built with `lui`; no block-end load `nop` |
| 3.0b50-030527, 3.0b52-030722 | `daddu` | never | `sd` | `addiu` case base; identical objects on every Alchemy file (unify1); aligns every label at `-O4,p` |
| 3.0.3-020716 | `daddu` | never | `sd` | pads a block that ends in a load with one `nop`; narrows an `int` load feeding a `short` store to `lh` |
| game code | `paddub` (17,612) | yes (1,789) | `sd` (1,956, no `sq $ra`) | traits of 2.3.3 (compares, multiply-add, padloop, dividefix, label alignment) and of 3.0 (`$ra`, invariant handling, unroller limits) |

Where the builds decide (compid2, CI "Where the builds decide"; addresses are virtual in each `mwccps2.exe`): the processor setup's R5900 case sets the general move opcode (2.3 word `0x50d194`, 2.4 `0x572c5a`, 3.0 `0x57dc3a` = `dmove`); 3.0's `$ra` save reads separate `sd`/`ld` opcode words. 2.4 and 3.0 set the same R5900 feature flags, so 3.0's missing branch-likely comes from somewhere other than a processor flag; its switch was not found.

Internal version numbers (PE resources): 2.4-001213 = 2.4.0.0 Build 0017; 3.0-011126 = 2.4.5.0048; 3.0.1-020123 = 2.4.5.0051; 3.0.3-020716 = 2.4.5.0069 (deep1). The game's compiler sits between 2.4.0 EB0017 and 2.4.5.0048, probably a 2.4.1 to 2.4.4 build or the announced CodeWarrior PS2 2.5 (2001-01-18). Metrowerks' R3.01 notes list "Upgrade to 2.4.5 FrontEnd", "Replaced qmove 128 bit instruction with double word (64 bit) equivalent" and "Save and restore return address with sd/ld", which shipped together in R3.0; the game has the second without the first (deep1, archive.org `cw_consoles` release notes; CI "Vendor evidence"). Hyp, medium.

Quick test for any 2001 build that turns up: `paddub` moves, branch-likely, `sd $ra` with `sq $sN`, bottom-up inlining on by default, unroll by 8, base-plus-offset loops (gcevid1). Rerun `tools/compiler_fp/fp.py rank` on it.

Also tested: 3.0b22-011126/-020123/-020716 in the `ps2_compilers` bundle are byte-identical to 3.0-011126, 3.0.1-020123 and 3.0.3-020716. Never run 3.0.1b119-040914 or later: they postdate the game, and b145 and later open a FlexLM dialog (compid1). GameCube builds report their front end with `-version`: GC 1.2.5n is 2.3.3, GC 1.3/1.3.2 are 2.4.2, GC 2.0-2.6 are 2.4.7 (gcevid1).

## 4. Behaviour shared by the MWCC PS2 builds

### Objects, sections and data

- One section per function and per data object, in source order; a function's strings and jump tables follow it. `.text` per function, `.data`/`.rodata`/`.bss` per object, `.vtables` per vtable, `.init` for `__sinit_<file>`, `.ctor` for its pointer, `.exceptix` with exceptions on (units1, zlib1; BU "C++ sections", GE 8.2). Many.
- Within a file: file-scope objects first in definition order, then each function's literals, switch tables and local statics in function order; vtables last in reverse order of class definition (units1). Many.
- Equal string literals are pooled within one object and never merged across objects by `mwldps2` (zlib's "invalid distance code" twice). Before cutting a unit, check that its strings repeat at the cut (units1, split3; MN 5). Many.
- The original linker places output sections `.data`, `.rodata`, `.init`, `.ctor`, `.vtables`, small data, `.sdata`, `.sbss`, `.bss`, every non-small object at least 8-aligned and small data 4-aligned; MWCC aligns by size, so `tools/cc.py` raises it (alchinfra1; BU "Data alignment"). Functions are 16-aligned in 3.x and 4-aligned in 2.3-991202; `cc.py` pads every function to 16 with zeros, which is the original's padding (BU). Many.
- The original linker dead-strips every unreferenced function and data object, keeps one copy of each out-of-line inline, and dropped whole files' code (Alchemy's second static initialiser) (zlib1; GE 8.2). Many.
- The `$gp` literal pool (`0x46E680`-`0x46E728`) is the linker's: entries serve several files, some values have two entries, and the order is not link order (units5, gppool1; GE 8.2). Many.
- Constant indexes fold into the address: `D_X[i - 0x10000]` loads `%hi/%lo(D_X - 0x40000)`, and splat names the folded address (split2; MN 3). Many.
- `long` is 64 bits; `int` 32. `unsigned long` arithmetic uses `ld`/`sd` and calls `__umoddi3`; libpng needed `png_uint_32` as `int` (zlib1). Many.
- `double` is software: `fptodp`, `dpadd`, `dpmul`, `dpdiv`, `dptofp`, `litodp`, `dptoli`, compares `_dpfgt` and others in `0x2A64A8`-`0x2A7270` and `0x100000`-`0x1000E0` (zlib1). Many.

### C++

- Vtable: global `__vt__<class>` in `.vtables`, word 0 the typeinfo pointer (0 with `-RTTI off`), word 1 the `this` offset 0, then virtuals, destructor first; so the first virtual is at 0x08 (alchinfra1; MN 5). Many.
- A vtable is emitted where the first declared virtual is defined (an override counts), and in every object that needs it when the class declares none; pure slots are 0 (alch1; GE 8.2). Many.
- Static objects: `__sinit_<file>` in `.init` constructs each in definition order and registers it with `__register_global_object` (`0x100A90`) through a 12-byte `.bss` link (alchinfra1, order2, sinit1). Many.
- Static member functions mangle without `S` (`getClassMeta__8igWindowFv`); a class returned by value comes back through a hidden pointer in `a0` with `v0 = 0`; a 4-byte class copies through `lwc1`/`swc1` (alch1). Many.
- Implicit constructors store each base's vtable in turn, then the members; implicit destructors store the class's vtable only when they have work; `delete` of a trivially destructible class calls `operator delete` without a null test (alch1). Many.
- An empty user-declared destructor (`~T() {}`) still makes `delete p` test `p` for null and take the destructor path, 16 bytes more than for a trivially destructible class on 2.3-991202; the game's two `delete mgr->sides[n]` show it, so `UnkBattleSide` declares one (fold8). Few.
- A `switch`'s jump table can list its case blocks in the reverse of their order in the code: in `func_001D4290` (alchemy_1C9820, 3.0b52) case 0 is the last block (aread3). Read the table, not the block order, before naming cases. Few.
- Copying a function's result into a local of a class with a member-wise copy constructor (Alchemy's `igVec4f`) gives a different copy order from a plain 4-float struct copy on 2.3-991202: `script_op_camera_turn_side`'s `rot = *xform_get_angles(g_camera)` matched only as `igVec4f` (fold9). Few.
- Template members of 3.0b38/b52 are WEAK; 2.3-991202 binds an out-of-line inline copy with ELF binding 13, which GNU ld reads as GLOBAL; `cc.py` makes it WEAK (BU "Inline functions"). Many.
- MWCC 2.3 C++ has no anonymous structs (`union { struct { int a, b; }; double d; }` fails) (types16). Few.
- An `extern "C"` redeclaration keeps the linkage of the first declaration: a C++ `double sqrt(double)` seen first gives `sqrt__Fd` everywhere after (game50; MN 5). Many.
- An object local declared at its first use after early returns has its constructor run there, after the tests; declared at the top of the function, the constructor runs before them. The game's order of `igMatrix44f` constructor calls against its early returns shows where the declaration stood (`camera_state_anim`, 2.3; cdraft15).

### Carried state and repeatability

- Carried state: in one `mwccps2` run that compiles several files, the first call to a runtime helper taking `a0`/`a1` (double multiply or compare, 64-bit multiply or divide, `dptoli`) makes every later helper call treat `a0`/`a1` as in use. Present in 2.3-991202, 2.3.3, 2.4, 3.0-011126; absent in 3.0b38, 3.0b52, 3.0.3. Only code changes. Found first by the Duelists of the Roses decomp (`kira-502/dotr-decomp`, CC0) (carry1, warm1; CI "Carried state"). Many. The build reproduces it per unit with `config/warm_files.txt` (section 12).
- 2.3 is not quite repeatable: about 1 compile in 100 schedules a tie the other way (`script_op_points_add_actor_gain` in `game_37E970`), independent of the path (pathdep1; MN 7). flake1 measured more units on unchanged sources, one compile at a time: `game_2D2310` gives a second object in about 1 run in 20 (`script_op_415750_15`: an `mtc1` into `$f12` or `$f13`, 4 words), `game_378090` 1 in 50 (`func_00378090` 4 bytes shorter), `game_2B7750` and `game_2D9980` about 1 in 30; the other game units gave one object in 30 runs each. The rate is the same with the raw compiler (no `cc.py`), under a debugger (ntdll's debug heap, so not the low-fragmentation heap's random allocation order) and with two compiles at once, so it is per process and not caused by the parallel build. The executable has no ASLR flag and imports `GetTickCount` and the clock functions; the cause inside `mwccps2` is not found. A merge build compiles every unit, so in many builds some unit comes out odd: that was the merge's "worse, right when rebuilt alone" (game_2D2310, game_378090, game_33D360, game_2C3500, 2026-11-20). `cc.py` therefore runs every 2.3 compile until one object leads every other by 3 (`stable_compile`, BU "Repeatable compiles"): 25 rebuilds of seven such units in one `ninja -j2` run gave no differing object (12 odd compiles outvoted), against 2 rounds of 25 with `CC_STABLE=off`. Many.
- 2.3-991202 (ours) writes a second object when Windows loads `mwccps2.exe` high: its output depends on the image base. The exe has relocations and no ASLR flag, but this machine's system policy forces relocation (`MitigationOptions` ForceRelocateImages on), so every run gets a random base between `0x10000` and about `0xFF0000`. game_2D2310 and game_2D9980 gave their odd object at every base from `0xED0000` up and the common one at every base up to `0xEB0000` (23 of 200 and 13 of 200 runs; 130 bases seen). Our patches bring it in, not 2.3-991202 itself: the unpatched build gave one object in 150 runs of game_2D2310 and 200 of game_2D9980 at bases up to `0xFE0000`-`0xFF0000`, and so did the `-ff-fa` build (150 and 100 runs). The `pcrel` patch (`promote_cmp_rel`, cpatch6/7) brings it in for game_2D2310 (13 odd of 150, all at `0xED0000` and up) but not for game_2D9980 (100 runs clean); the `lc` patch (`loopinv_reset`, cpatch8) then brings it in for game_2D9980 (6 odd of 100). It is the compiler's own image addresses, not the heap's: with `GlobalAlloc` replaced by a bump allocator at a fixed address (`0x20000000` or `0x21000000`) the split stayed between `0xEC0000` and `0xED0000`. At `0xED0000` the end of `.data` (RVA `0x130000`-`0x13F3C0`) passes `0x1000000`, so a pointer into it gets a non-zero top byte. The `pcrel` cave tests a whole word (`cmp dword [esp+0x4c],0`, taken as the caller's third argument); if that argument is a byte pushed from a register that last held such a pointer, the test fails only at high bases. The `lc` cave clears bit 0 of byte +3 of every node it walks, the same top byte of a word at +0. Neither is confirmed (hyp, medium). Launched with `PROCESS_CREATION_MITIGATION_POLICY_FORCE_RELOCATE_IMAGES_ALWAYS_OFF` (`0x20000`, `PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY`), the exe loads at `0x10000` every time and gave the common object in 200 of 200 runs of game_2D2310 and of game_2D9980. Constant time functions were not needed (flake2; `hookrun.py`, `repeat2.py` in `worker_tools/flake2/`). The same cause probably explains the earlier "1 compile in 100" tie in `game_37E970` (pathdep1; MN 7) and flake1's `stable_compile` cases. Many.
- 3.0b52 (alchemy_1169E0, alchemy_1DDC30), 3.0.3-bn (alchemy_251940) and 3.0b38 (zlib `deflate.c`, libpng `pngrutil.c`) gave one object in 30 of 30 runs each, with bases up to `0xF20000`-`0xFF0000` among them (flake2). Few (30 runs a unit).
- The odd object comes from the image base (flake2): with the system's forced relocation `mwccps2.exe` loads at a random base each run, and the `pcrel` and `lc` patched builds write the second object at bases from about `0xED0000` up. Since flake3 `cc.py` starts every 2.3 compile through `tools/fixedbase.py`, a `CreateProcessW` launcher (ctypes) that passes `PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY` = `0x20000` (force-relocate always off), a handle list (the child inherits only its stdin, stdout and stderr) and a kill-on-close job object; Python's `subprocess` cannot pass the attribute. Each compile then runs once. Through the launcher, 200 raw compiles each of game_2D2310 and game_2D9980 gave one object (the common one), against 10 odd of 100 for game_2D2310 started plainly; two full builds of every linked and objdiff base object gave the same objects, and the same game objects as the repeating build; four units (game_2D2310, game_378090, game_33D360, game_2C3500) rebuilt in one `ninja -j2` run five times gave no differing object. A full rebuild of the compiles for `SLUS_209.40.ok` took 177 s against 410 s with the repeat. The repeat stays for `CC_STABLE=all`, for `config/stable_units.txt` units of other compilers, and when the launcher cannot start the compiler (`cc.py: warning: could not start ...`); `CC_FIXEDBASE=off` turns the launcher off. The 3.0 builds gave one object at every base seen (flake2), and `cc.py` starts them as before. Many.
- `alchemy_1169E0` and `alchemy_1DDC30`'s linked objects differ in every build: a local static-initialiser symbol keeps the name of mwccgap's temporary copy (`.p__sinit_tmpXXXXXXXX.c`), which `replace_sinit` does not rename. The linked ELF is not affected (flake3). Many.
- 2.3 and 3.0 accept `-M` with the same flags, which `cc.py` uses for header dependencies (BU). Many.
- Compile time on an `asm` function grows with about the cube of its length: 2.3-991202 (ours) took 0.5 s on a function of 1000 `nop`s, 3.4 s on 2000 and 27.6 s on 4000. A label line every 200 `nop`s brought the 4000 down to 0.09 s with a byte-identical object (labels emit nothing). mwccgap's second compile gives every `INCLUDE_ASM` function such a stub, so the long stubs were most of a unit's compile: game_3BC880 took 23.4 s, game_38C400 13.7 s. Since buildspeed1 `cc.py` puts a label every 64 `nop`s (`label_stub_nops`): those two now take 1.2 s and 1.0 s, all 54 game units 217 s -> 37 s and the 13 Alchemy units (3.0b52) 172 s -> 74 s of compile, and the image stays byte-identical. alchemy_1169E0 (35,000 lines of C) still takes 34 s; a plain 2.3 compile of game_3BC880 without stubs takes 0.15 s, and `-E` 0.1 s (game_3BC880) to 0.4 s (alchemy_1169E0) (buildspeed1). Few (two builds measured).

## 5. The game compiler (reconstructed 2.3-991202)

### 5.1 Base and lineage

Base: `mwccmips.exe` 2.3-991202 from decomp.me's `ps2_compilers` bundle, run as `mwccps2.exe` (SHA-256 `cb17a8aa...`, MP "Bases"). compid2 found that patching its `$ra` save brought 32 of 50 sampled functions exact against 22 for 2.3.3 and 21 for 2.4, and that the rest differed in at least five passes; the owner chose this base on 2026-11-06 (CI "Patched build experiment"). cbase24 rechecked 2.4 as a base: 334 exact functions lost for 45 gained, mostly to 2.4's list scheduler (CI "2.4 base"). Many.

Lineage (hyp, medium; compid2, gcevid1, kdsurvey1): a mainline build between 2.4 EB0017 and 3.0 with 2.3-991202's scheduler, block order and delay-slot filling; 2.3.3's front end, multiply-add fusion, padloop and dividefix; 3.0's `$ra` save, loop invariant handling and unroller limits; and a bottom-up inliner. 2.3.3 and 2.4 look like a side branch for block order, prologue and slot filling.

### 5.2 Patches and ports

Every patch is made by `tools/download_tools.py` from public bases (2.3-991202, and 2.3.3-000906 for the copied passes); `tools/mwcc_patch/patch.py` writes byte patches and `port_passes.py` adds the `.cpat` section (RVA `0x155000`, now 0x600 bytes). Each new executable was run once alone with a timeout and exited without a window before any bulk use. The id grows by one suffix per patch. The README lists every byte (MP "Patches").

| Suffix | Patch | Lane | From | What it changes | Why (difference) | Gain |
|---|---|---|---|---|---|---|
| `ra_sd` | `ra_sd` | compid2 | written | `$ra` saved with `sd`/`ld`, other GPRs keep `sq`/`lq` and 16-byte slots | the game's frames | 11 to 32 of 50 sampled |
| `k25` | `ra_reserved` | cpatch1 | 3.0b52's setup | reserves `$ra` in the register table (`0x508798`), `k` = 25, `$ra` out of the volatile list and the scheduler's pressure counts | 28 (colouring) | 9 |
| `ge` | `ge_vreg` | cpatch2 | 2.3.3's rule, 2.3's emitters | `x >= y` emits `slt`/`slti` into a virtual register and branches on it; `x > K-1` keeps `$at` | 9 (compare register) | 23 (five respelled) |
| `hl` | `hilo_nops` | cpatch2 | 2.3.3's flag bits | swaps the HI/LO hazard masks: two `nop` slots between a HI/LO write and `mfhi`/`mflo` | 8 | 29 |
| `df` | `dividefix` | cpatch3/4 | 2.3.3 code, copied | keeps `div.s`/`sqrt.s`/`rsqrt.s` out of delay slots and away from a block end (`nop`s until three instructions follow) | 5, part of 21 | 7 |
| `pl` | `padloop` | cpatch3/4 | 2.3.3 code, copied | loops of at most 6 instructions padded with `nop`s to 7, loop branch slot left empty (R5900 short-loop erratum) | 4 | 4 |
| `ff` | `usefloatacc` | cpatch5 | 2.3.3 code head | second fusion core: `(p + q) + r*s` becomes `adda.s p,q; madd.s r,s`; dot products `mul.s, mul.s, adda.s, madd.s` | 2 | (with fa) |
| `fa` | `fast_fptosi` | cpatch5 | 2.4's rule, written for 2.3 | `(int)` of a float inlines `cvt.w.s` + `mfc1`; a double source or 64-bit result still calls the runtime | 7 | |
| `pc`, then `pcrel` | `promote_cmp_rel` | cpatch6, cpatch7 | 2.3.3's rule | relational operators always promote narrow operands (`andi`, `slti`); `==`/`!=` keep 2.3's same-type shortcut and promote against constants | 1 | 18, none lost |
| `lc` | `loopinv_reset` | cpatch8 | 3.0-011126's behaviour | clears the IR invariance mark (node bit 0x100) before the motion, so only the back end hoists, and it skips loops with a call | 31 | 17 |
| `bh` | `load_hoist` | cpatch9 | 3.0-011126's rule, reduced | a load through a pointer is invariant when the loop has no store and no call | 32 | 6 closer, 0 exact |
| `al` | `alignlabel` | cpatch12 | 2.3.3's rule, written | a label whose falling block has loop weight >= 8 gets a `nop` at the end of that block when it would sit at 4 mod 8 | 33 | 27 drafts exact |
| `al2` | `alignlabel_empty` | cpatch13 | written | the `nop` goes into the empty block 2.3 starts after a call, which survives when a branch-likely copied the label's head | 33 | 22 drafts at 100% |
| `al3` | `alignlabel_fill`, `alignlabel_slot` | cpatch13 | written | no pad after the nop fill's block-end `nop` (it already aligns); the slot filler takes nothing from a marked fall-through head | 33 | `node_cluts_mark_dirty` |

Tried and not adopted: `move_qmove` on 3.0-011126 (compid2), the value-1 variant of `ra_reserved` (same bytes), `promote_cmp`, `_ns`, `_nss` (cpatch7), `loop_limit200` (cpatch9: one function worse), `sr_callskip` and `sr_callshl` (cpatch10: 14 and 12 exact lost; the game does strength-reduce in some call loops), `alignlabel_bslot` (cpatch13: over-applies), the kdsched1 "true arm first" conditional move (moves 34 matched functions), kd1study's first `promote_cmp` site (became cpatch6). Many.

Writing a patch (cpatch1, cpatch12; CI "Patches"): Windows may load the compiler at another base (on the owner's machine a random one every run, flake2), so a patch must also give the same object at every base: test a new build with flake2's `repeat2.py ... --hook show` (`worker_tools/flake2/`) over 100 runs or more and check no object goes with high bases only (the `pcrel` and `lc` caves fail this, section 4 "Carried state and repeatability"). Also caves use only relative calls and jumps, find data relative to themselves, and no patch site may hold a relocated word; a replaced instruction with a base relocation needs its `.reloc` entry made absolute. Free space after `.text` is `0x4E9926`-`0x4E9A00`; larger code goes in `.cpat`. A pass inserted into 2.3 must not create a pseudo-instruction 2.3's scheduler and slot filler don't know; cpatch12 marks blocks (block size 0x30 to 0x34) and pads in the layout instead. 2.3's layout emits the instruction flagged `0x40000000` (delay slot) last, so a `nop` appended to a block must go before it.

The build's launcher hides a patch that depends on the image base (section 4, flake3), so test a new patched build over many runs and many bases: at least 100 raw compiles started plainly (flake3's `repeat3.py ... --plain`, or flake2's `repeat2.py --hook show`, which prints each run's base), and check that no object comes only from high bases. flake3 checked flake2's two guesses about the `pcrel` and `lc` caves statically and found neither: `0x46C330` keeps a 0x40-byte frame on every path to `0x46C3EA`, so `[esp+0x4c]` is its third argument, which all six callers push as a whole word (`push 0`, `push 1`), and nothing calls it through a pointer; the `lc` cave's `and byte [ecx+3],0xfe` clears bit `0x100` of the node's flags word at +2, as 2.3's own walk does (`and eax,0xfffffeff` on `[esi+2]` at `0x4C9BBF`), and node +0 is a byte (`cmp byte [esi],0`). The base dependence is somewhere else, behind code these patches reach.

A new patched build needs a copy of the mwdump profile with the new SHA-256 once every address it names is checked (`tools/mwdump_profiles/README.md`).

### 5.3 Register allocation

- Allocator: simplify and select are the same code in 2.3-991202 and 3.0b52; `tools/mwdump_read.py --sim` reproduces the colouring on `func_0032E6F0`, `func_00332AD0`, `readPad` (dumps1; CI "Allocator facts"). Many.
- `k` is 25 in the build (`$ra` reserved, cpatch1); stock 2.3 and 2.4 have 26. The game behaves as 25 (dumps1: reserving `$ra` changed 69 disagreeing functions and none of 950 agreeing). Many.
- Numbering in 2.3: arguments lowest; temporaries in code-selection order above all variables; user locals in reverse declaration order, so the first declared gets the highest number, is coloured first and takes the lowest free register (`$s0` among saved registers). Compiler-made variables (a propagated pointer re-created by CSE, a hoisted invariant) sit below the user locals. A float constant shared across branches stays a temporary and is coloured before the locals (game42, game44, refit4; MN 4). Many.
- In one sweep the higher virtual register takes the lower physical register; one neighbour more or less can swap two registers (dumps1; MN "Reading a dump"). Many.
- A reused local is split into webs at allocation: the first site keeps the variable's number, later sites get new numbers above the temporaries (colour2). Seen on 3.0b52 and 3.0.3. Many.
- Propagation: `T *p = arg;`, `int n = p;`, single-use flag locals (`bool has = c ? true : false;`) and an inline's by-value parameters used once are propagated away, so their declaration order moves nothing (game42, kdsched1, reread3). Many.
- Scratch registers follow the pre-allocation order: a value in a lower scratch register than the game's means the game's value was live across a point where ours is not (reread4; MN 4). Many.
- Coalescing merges the higher vreg into the lower; a named local coalesced with the optimiser's copy takes the named number (game100). Few.
- The compare result register: `x >= K` a general register, `x > K-1` `$at` (difference 9, cpatch2). A named compare local is refused as copying a compiler rule into the source (structdiag1, levers1; CO). Many.
- `daddiu reg, zero, N` is a constant assigned to an unsigned narrow variable (`bool`, `u8`, `u16`); `s8`, `s16`, `int` and a ternary give `li`. Both 2.3 and 3.0b52; from the Monster Hunter 2 decomp's notes, CC0 (refs1; MN 4). Many.

### 5.4 Scheduling

- 2.3's list scheduler (per block `0x4a5790`) issues one instruction per cycle. Before allocation it always runs in register-pressure mode (two register classes have threshold 0, so the test always holds): among ready instructions it takes the one adding the fewest live registers, ties to code-selection order. After allocation: an overdue deadline, then the most successors made ready, then height, then list order (kdsched1; CI "Scheduling and flag colouring"). Many.
- Memory order edges join only accesses of the same object or an unknown one, so globals that were fields of one struct keep their source order, and separate symbols may swap (a zero store first). A store order or reload no statement order gives means one struct (kdsched1, views1, levers1; MN 3, 4). Many.
- Argument setup ties: two loads before a call with equal deadline and height keep the pre-allocation order; the nop-fill stage may then move the first into the `jal` slot (dumpprof9). Explicit `(void *)` casts on pointer arguments change 2.3's argument order (gamefree11, rpc1; GE 8.2). Many.
- The nop-fill stage moves a free instruction down into a closing branch's slot unless a later instruction redefines its source; compare `after-postallocation-scheduling` with `after-nop-fill` before blaming the scheduler (game102). Few.
- Open: the `sceSdRemote` swap (`ori a1` before `addiu a0`) only in the first call of a function; no build reproduces it (kdsched1). The `li 1; movz` flag numbered like an early local (kdsched1). A wrap-to-zero branch that 2.3 turns into `addiu; movz X, zero, at` (difference 34, gamebig12).
- A store to an address-taken stack local (a struct copied to the stack and then changed field by field) is a memory edge for every later load through a pointer, so the scheduler keeps `actor->field` loads below it. When the game loads all the fields before the first store, read them into `f32` locals first (cdraft17, board_actors_frame_update: `dx`/`dy`/`dz` from the saved pose; a different struct type for the copy (UnkWorldPos) did not help).

### 5.5 Stack frames

- Locals are placed in rounds by alignment, smallest first, then in list order: named locals in declaration order (inner blocks at their place), then expression temporaries in creation order, then the locals and temporaries of inlined calls. 3.0b52 gives the first in the list the highest slot; 2.3 gives the last the highest slot (`int a, b, c`: c 28, b 24, a 20) (kdframe1; CI "Stack-slot order"). Many on probes.
- Parameter homes (address taken) come after all locals, in reverse parameter order, in both builds. Spills follow in vreg order; a spilled variable takes a home of its own type's size, or a 16-byte 16-aligned slot when its vreg was a coalesce root (3.0b52 traced; 2.3 not read) (kdframe1). Many.
- Under 2.3 an inlined function's locals come after the caller's temporaries, and an inline call's arguments are evaluated right to left (kdlead1). Few.
- A class object passed by value through a member inline taking `const T &` (a converting constructor in the caller) gives the game's conversion temporary plus out-of-line copy; called directly, 2.3 builds the converted object straight into the argument and skips the copy constructor (worldh2, `actor_cell_marker_update`'s `cellAt`). An object built as `T(a, b, c, d)` in an argument is a temporary created before its own arguments are evaluated (worldh2 b3). Few.
- A 12-byte float struct is 8-aligned; the empty tag struct `igTakeReference` is 4-aligned (kdframe1). Few.
- An unused stack slot is the unused end of a real object *(GC)*, confirmed in this project's rows (MN 4).
- An automatic object with a destructor (`-Cpp_exceptions off`): 2.3 calls the destructor (`__dt__...(p, -1)`) once per `return`, with the return value computed into a saved register first (`return found != 0` on an `s32` gives `sltu $s0, $zero, $sN` before the call; `u8`/`bool` add an `andi 0xFF`). Explicit `__dt__` calls in C let the result be read (and masked) after the call (cdraft19, `func_0037C660`). The game keeps a member subobject's address in a saved register for the constructor and destructors where ours recomputes it from `sp` (open). Few.

- Addresses of an address-taken local's parts: 2.3 keeps `&a[1]`, `&a[2]` of a local array (and `&v.y`, `&v.z`, `&v.w` of a struct whose fields are stored one by one) in saved registers across calls, while element 0 / the first field folds into `sp`. Separate locals of the same type get no saved registers, which also shrinks the frame by their `sq` slots; a saved register holding `&x[1]` with `&x[0]` from `sp` points to an array (cdraft20, `camera_node_orbit`). An inline constructor or `set` with a loaded argument evaluates the load before the stores, plain field stores keep their order. Few.

### 5.6 Inlining and emission order

- Only a callee defined earlier in the same file is inlined (small1). Many.
- The default depth gives the game's results for two-level `igRef` chains; four-level chains need `level=4` or more; a recursion inlined exactly once with nothing inlined into the out-of-line copy (difference 13) and recursion inlined 5-6 deep (17) need a bottom-up inliner 2.3 lacks; `layer2d_unit_world_matrix` matches with `level=5` (compid3, gcevid1). Many.
- 2.3 holds back the code of a function that uses a class template member (any `igRef` user) until the next file-scope declaration that is not a function definition (an extern, a prototype, a typedef, a braced `extern "C" { }`, or `;;`). `INCLUDE_ASM` placeholders count as functions. `try.sh` reports `OUT OF ORDER` for a held body (game55, game81, order1; MN 5). Many.
- An inline defined after an earlier call is emitted only where C calls it out of line; `cc.py` handles callers still in assembly (BU "Inline functions"). Many.
- Function-local statics get a byte guard (module init); `-sdatathreshold 1` makes both `$gp`-relative (MN 5). Many.
- A member array whose element class has a constructor, even an empty inline one, is built through `__construct_array` with an out-of-line element constructor, also inside an inlined constructor; 2.3 never writes the element loop inline. The game's scene creators' empty inline loops over the lights' colours (cdraft7) are therefore not member-array construction under this compiler. A class-scope `static void *operator new(u32 size) { return operator_new(size); }` does give `new`'s call to `operator_new` (cdraft11). Few.
- Under `-inline auto` a held function (the rule above) is compiled only when the hold ends, so it can inline a callee defined after it but before that point (in the test without a template member the later callee stayed a call). In 2.3-991202 with `-O4,p -inline auto`, these ended the hold in small test files: one typedef, one data `extern`, one braced `extern "C" { }`, or a second empty declaration `;` anywhere in between (`;;`, `; proto ;`). These did not: one `;`, function definitions, and unbraced function prototypes (three in a row were tried) (`tools/inline_hold_test.py`, linkcheck1). The objects show the same order: in these cases the caller's code comes after the callee's exactly when it inlines it, so an unbraced `extern "C"` prototype did not end the hold here, unlike the prototype in the bullet above. Each `INCLUDE_ASM` line is an empty declaration to the compiler (the macro is empty), and so is each one in mwccgap's first compile, which the linked object's C comes from. The objdiff base object leaves out the `INCLUDE_ASM` lines of guarded functions (`#else` side), so it can inline where the linked object calls: `camera_node_set_points` (game_2B2C00, an `igRef` user, written in C) inlines `camera_node_free_points` in the base object, where one `INCLUDE_ASM` line (`camera_node_move_point_y`) lies between them, but calls it in the linked object, where there are two (`move_point_x` and `move_point_y`, both guarded). Taking the `#ifdef` lines away, or adding a `;`, flips it, but the draft between them doesn't matter (cdraft22, linkcheck1). The checkers read the base object, so they WARN on such a draft. `tools/lane/trycheck.sh` runs them on a trial linked object instead (`--object`, `docs/building.md`). Once every function between is C, two such declarations are still needed there for the call to stay out of line. One.
- The game keeps a loop-invariant `u16` in a stack slot and copies it into a saved register each pass when the loop body has a local set from it (`u16 frames = steps;`); 2.3 does the same with that local, and without it holds the value in a saved register (camera_node_set_points, cdraft22). One.

### 5.7 Control flow, switches, branches

- A jump table needs about 3/4 of the range labelled (MN 5). Few.
- If/else block order follows 2.3-991202 and 3.0 in the game; 2.4 inverts the test and drops the branch-over (compid2). Many.
- Branch-likely: 2.3 fills a slot with the target's first instruction and branches past it (`bnel`, `beql`, `beqzl`); `x ? p->count : 0` or two `return`s give `beqzl`, a local set in an `if` gives `beqz` (MN 4). Many. Open: the game sometimes keeps the original instruction after a branch-likely fill (difference 19), and forward branch-likely choice (6).
- Loops: `while` and `for` with an init rotate (test at the bottom); `for (;;) { if (c) break; }` keeps it on top; 2.3 counts down with `bnez` for signed and unsigned (refs1, from MH2, CC0). Many.
- Short loops: padloop pads loops of at most 6 instructions to 7, slot empty (difference 4, closed). `nop`s in long loops (`board_show`) are something else (cpatch3). 3.0-011126's padloop pads up to 7 to 8 (cpatch11). Many.
- Label alignment (difference 33, closed by `-al3`): inside a loop a branch-target label reached from a conditional branch or `jal` is 8-aligned when the falling block's loop weight is at least 8; the `nop` belongs to the falling block, so branches land after it. Outside loops never; after `b` almost never (3 of 1,266); loop heads entered from outside never (kd33). Open shape 33b: a `nop` the game leaves in a branch slot before an 8-aligned block whose first instruction ours copies into the slot (gamefree8). Many.
- Conditional moves: `x == 0`/`x != 0` with simple arms selects `movz`/`movn` (`0x499c90`), compare operand first, true arm second (kdsched1). A 0/1 ternary on enum constants gives `movz`, on `int` folds to `sltu`/`xori` (refs1, 3.0b52). Many.

### 5.8 Integer details

- Narrow compares (difference 1): relational operators promote `u8`/`u16`/`s8` operands (`andi 0xFF`, or `dsll32`/`dsra32` for `s8`) and compare signed; a `lbu` value needs no extension; `if (x)` is not a relational operator and keeps no promotion. C fitted to 2.3's old rule needs an `int` local or parameter (cpatch6; MN 2). Many.
- 2.3 narrowing: `(s16)` directly on a float doesn't narrow, `(s16)(s32)f` does; `s16 v = expr; f32 f = v` drops the extension (MN 4). Many.
- A byte zero-extended to 64 bits (`dsll32`/`dsrl32 0`) before use: no build gives it (difference 20). `& 0x7FFFFF` gives `dsll32 9; dsrl32 9` (game16). Many.
- A 32-bit mask built as a 64-bit constant (`ori 0xFFFF`, `dsll 16`, `ori 0xFF00`, then `dsll32`/`dsra32`) is `(s32)(x | 0xFFFFFF00L)`: the `L` literal is a positive 64-bit `long`; `(s32)(x | 0xFFFFFF00)` gives a 32-bit `li` (file_decompress, cdraft24). A `long` loop counter gives `daddiu`; `long j` as an array index gives `dsll32`/`dsra32` before the `addu` (file_init).
- Struct copies: four `u8` bytes are copied 3..0 by the game and 0..3 by 2.3 and 2.3.3 (difference 14). An 8-byte two-word struct copies through FPRs; a 2-aligned 60-byte struct by `lh`/`sh` (types16). Few.
- `multu`/`srl` pointer difference: `((u32)p - (u32)base) / sizeof(T)` (MN 4). Few.
- The second pipeline (`mult1`, `div1`/`mflo1`): 2.3 never emits it; 2.3.3 and later do (difference 22, kdsurvey1). Many.
- 64-bit multiply by a constant (muldi1; test files `build/muldi1/mt*.c`, script `mo.sh`): every MWCC PS2 build tried (game build, stock 2.3-991202, 2.3.3, 2.4, 3.0-011126, 3.0b52) expands `x * 1000000000` into the `dsll`/`dsubu`/`daddu` chain whenever the constant is the right operand at code selection, at `-O0` too: a literal on either side (the front end moves it right), `LL`/`L`/`(s64)` spellings, a `const` or `static const` local, a local or inline parameter the optimizer propagates (`s32`, `long`, `u32` or `s64`), `*=` with the literal or a propagated constant on the right, a field or global as the `*=` target, `u64`, and every use context (argument, compare, `-=`, `%`, `>>`, loop). Only two shapes keep `__muldi3`: a constant-valued variable as the left side of `*=` (`k = 1000000000; k *= x;`, also through a modified inline parameter), which passes the constant in `a0` and `x` in `a1`; and a variable the optimizer cannot propagate (two definitions), which keeps the constant in a saved register. The game's calls pass `x` in `a0` and build the constant with `lui`/`ori` into `a1` in the call's slot, next to expanded products by the same constant in the same function; no source shape found gives that (candidate known difference, below). Few (5 game functions).
- Constant bit-field stores: the game sometimes inserts a constant 1 from a register that already holds 1 for a compare (`andi a2, a3, 1`, or `andi v1,v1,1` then `sll 4` and `sll 3` for two fields), where 2.3 folds the constant (`daddiu a0, zero, 1`, `daddiu a2, zero, 16`); no C spelling found (cdraft17, board_cursor_pick_actor: plain stores, a `? 0 : 1` ternary and a chained `a = b = 1` tried). A bit-field set from an `if`/`else` of two constant stores gives the game's two `(x & ~m) | (c & 1)` sequences; a boolean `&&` chain as the value is computed into a register first. MWCC reads `t > 0.0f` as `c.le.s t, 0` + `bc1f`.

### 5.9 Loops

- Strength reduction: the game reduces in call-free loops and in some loops with a call; where it recomputes `i * size` each pass, an unsigned index (`a[(u32)i]`, or a shared accessor taking `u32`) stops 2.3's reduction (ind1, from the Monster Hunter 2 decomp, CC0; cpatch10). Difference 3 remainder (byte offset `addu base, off`) is open. Many.
- Invariants: closed for loops with a call (cpatch8) and for pointer loads in loops with no store (cpatch9). A narrow local the game never re-extends in such a loop was an `int` (`script_op_side_set_channels`). 2.3's back-end pass skips loops over 100 instructions (3.0: 200); the game keeps 100 (cpatch9). Many.
- Unrolling: 2.3 has no unroller; the game unrolls by 8 and fully unrolls 8 stores as 3.0's `IRO_LoopUnroller` does (difference 16; kdsurvey1). A port would be a whole IR pass. Many.
- Index against byte offset (cdraft24, camera_node_set_points): a loop written `&node->points[i]`, `&src[i]` lets the compiler make its own induction variable, whose zero it sets after the loop's entry test (in the preheader); a byte offset `off` stepped beside `i` by hand is zeroed with `i` before the test. The order of the pointer locals at the top of the body (`to` before `from`) sets which field load comes first. Rotated scans keep `if (x) do ... while (x)` (ruling gamefree15); a ternary `D = D == 0 ? 7 : D - 1` on a global gives one store after a join, `if (D == 0) D = 7; else D--;` a store in each arm, as the game.
- 2.3 hoists a small constant out of a loop into a spare register (`li a2, 0xFF` before a fetch loop, `li a1, 7` before a decrement scan) where the game rematerialises it in each pass (`addiu a2, zero, 0xFF` right before the `beq`); seen in file_decompress and script_op_edit_board_grid (cdraft24). Not yet closed by any spelling tried.

### 5.10 Floats

- `float` is hardware single; `(int)` of a float is inline `cvt.w.s` (cpatch5); `fptoui` takes its argument in `$f12`.
- Hazard `nop`s: after `mtc1` (difference 21: 2.4 gives it, 2.3.3 doesn't; open), around `div.s` (dividefix).
- `if (f)` gives `c.eq.s f, 0`; `f != 0.0f` gives `c.eq.s 0, f` (MN 4). Products in double are `(f64)a * a` with two `fptodp` per square; equal subexpressions such as `phi / 2.0f` are CSE'd (game50). Many.
- 0.0f stored from the live compare register (`swc1 $f0` where 2.3 stores `sw zero`, difference 25) is open.
- Operand order of a float multiply: a local (or a register-held copy) goes first and a memory read second, whichever way the C writes it: `v[0] * scale` with `f32 scale` gives `mul.s f, scale, v0`, while `f32 x = v[0]; x * scale` gives `mul.s f, x, scale` (cdraft11, `script_op_actor_move_forward`). Few.
- A float literal is rounded to single precision by the compiler, so two spellings of pi give different words: `3.141592f` is 0x40490FD8 and `3.1415925f` 0x40490FDA. Match the word in the game's literal pool, not the familiar digits (cdraft15).

### 5.11 Open known differences

Numbers as in MN 2 "Known compiler differences"; rows in HF cite them as `kind: compiler N`. Counts are rows in `docs/hard-kinds.tsv` at `af66fd22`.

| N | Shape | State | Rows |
|---|---|---|---|
| 1 | narrow compares | closed by `pcrel` except `script_op_459650_18`-like `==` and the switch-bias split | 11 |
| 2, 5, 7, 8, 9, 28, 31, 32 | multiply-add, epilogue `nop`s, `fptosi`, HI/LO, compare register, `k`, invariants, load hoist | closed by patches | 29 cite 7, 14 cite 9 (rows not rechecked) |
| 3 | loop induction, byte offset | open | 22 |
| 4 | short-loop padding | closed; long-loop `nop`s open | 3 |
| 6 | forward branch-likely | open, may be C | |
| 10 | switch default after the cases with a `nop` slot | open | 2 |
| 11 | constructor keeps `this` in a stack slot | open | 10 |
| 12 | address-taken `s8` parameter stored `sw`, read `lb` | open | |
| 13, 17 | recursion inlined once or 5-6 deep (bottom-up inliner) | open | 4 |
| 14 | `u8` struct copy bytes 3..0 | open | |
| 15 | low-half mask as `ori 0xFFFF; and` | open | 3 |
| 16 | unrolling | open | 6 |
| 18 | a logical or used as a value: `sltu; bnel; andi 0xFF` per operand | open | |
| 19 | original instruction kept after a branch-likely fill | open | 8 |
| 20 | byte zero-extended to 64 bits | open | 19 |
| 21 | `nop` after `mtc1` | open | 9 |
| 22 | `mult1`/`div1` | open | |
| 24 | constant reused from a case compare's register | open | 5 |
| 25 | 0.0f stored from the compare register | open | 3 |
| 29, 30 | runtime: 16-bit destructor flag, exception-spec landing pad (section 6) | open | |
| 33 | label alignment | closed by `al3`; 33b open | 13 |
| 34 | wrap-to-zero as `movz` on `$at` | provisional | |
| 23, 26, 27 | split globals that are one object | not compiler differences: fixed in C with a one-object view | |

Two more are classified but unproven: the flag-byte reuse shape (`kind: compiler` candidate, types17; CO) and `colornode_set_color`'s copy order (compid3). A third candidate: a 64-bit multiply by a constant called through `__muldi3(x, K)` with `K` built by `lui`/`ori` in the call's slot (`timed_track_setup`, `timed_track_update`, `update__9AnimTrackFv`, `script_op_actors_fader`; section 5.8, muldi1).

### 5.12 Local initialiser templates

- A local aggregate with an initialiser (`s8 heights[8] = {0};`, `UnkActorStep steps[2] = { f, g };`, `u8 digits[10] = {0};`) is filled by copying an anonymous template `@NNN` (`ld`/`sd` for 8 bytes, `lq`/`sq` for 16, words otherwise), whether its elements are constant or not; a 64-byte `char path[64] = {0}` (game_3D3290) copies one too. The template is its own section, aligned by size (8 for the 8- and 10-byte ones, 16 for 64 bytes), in the function's place in the file's data order (tmpl1 probe `build/tmpl1/probe.c`). Many.
- Our 2.3 build puts every template in `.data`, zeros included; `#pragma explicit_zero_data off` changes nothing (2.3 takes it silently). The game's put the all-zero ones in `.bss`: `D_005033A8` (game_35A5E0 `func_00362940`, between `g_board` and `g_cam_anims`), `D_004FDFD8`-`D_004FE028` (game_30A050's six number writers, 16 apart), and game_3D3290's 64-byte `path` templates (six `card_cmd_*` functions score higher with the change). Templates with function pointers are in `.data` (`D_00417150`, `D_004154F0`, `D_00415ED0`). So the original's `.data`/`.bss` choice for a template follows the same rule as for a zero-initialised static (zeros to `.bss` at 2.3's default), and ours doesn't apply it to templates. `tools/cc.py` closes it after the compile: an anonymous all-zero `.data` object with no relocations is accepted at a `.bss` address the original's operand gives (`name_data_refs`, `zero_template`), and `place_data` turns it into a `.bss` section placed there (tmpl1; BU "Data placement").

### 5.13 Small observations (cdraft12)

- A constant 4-pass `for` (`v[i] = src[i]`, `v[i] *= scale` on an igVec4f) is not unrolled; `v[i] *= scale` inside it multiplies `v * scale` (operand order of the source).
- `memcpy(&local, &src, 4)` stays a call to `memcpy`; no builtin copy.
- `void *meta = _Meta__X; if (node->getMeta() == meta)` reads the meta before the virtual call into a saved register and compares `bne v0,s3`; `_Meta__X == node->getMeta()` also reads it first but compares `bne s3,v0`; `node->getMeta() == _Meta__X` reads it after the call (datapump_info_move_tree).
- A u32:31 bitfield used in arithmetic (`entry->offset + offset`, the size difference) is read as `dsll32 1`/`dsrl32 1`; the game also has `and 0x7FFFFFFF` (lui/ori) for a lone read of the same field (file_load_start, file_load_start_at); which C gives the mask form is open.
- A POD struct of four floats swaps for Alchemy's `igVec4f` (empty inline constructor, member-wise copy constructor and `operator=`) without a byte changing in pointer uses, plain locals and struct members (typename2, 13 game units), but a local of a struct holding an array of them (game_341B00's `Layer2DUnit`, `corners[4]`) makes 2.3 emit `__ct__7igVec4fFv` out of line for the array construction (the image grew by 32 bytes and the unit's emission order moved). Check for such locals and defined globals before swapping a vector type in a shared header.
- (cdraft21, script_op_entry_copy) Three `f32` locals initialised from `(s16)(op[i+1] << 8 | op[i])` one after another are evaluated second, first, third: declared `x, y, z` they compute y, x, z; to get the game's z, x, y, declare them `x, z, y`. A `u8 code = op[1]` local at function level passed to a `u16` parameter gets an `andi 0xFF` at the call (the game's `beql` slot); `op[1]` passed directly gets none.
- (cdraft21, script_op_board_timer_add_card) 2.3 accesses a `u16` bitfield that lies inside one byte with `lbu`/`sb` at that byte, and one that straddles the two bytes with `lhu`/`sh`; a float stored to an unsigned bitfield converts through a call to `fptoui`.
- (typename7) A local of a class whose implicit constructor runs a base and a member constructor (`TempActor : Actor`, `Actor` holding an `IntList`) is built from one saved register holding `this`: the member constructor and the implicit destructor at each return get `this + 0x210`. Explicit `__ct__9ActorBaseFv(&tmp)`, `__ct__7IntListFv(tmp.list)`, `__dt__7IntListFv(tmp.list, -1)` calls on a view instead keep `&tmp.list` in a saved register of its own and compute `&tmp` afresh (one more saved register, a 16-byte larger frame); the game's status opcodes (game_34A070) show the second form. The implicit destructors (`__dt__9TempActorFv`, `__dt__5ActorFv`) are inlined at the returns and their weak copies go to `.dead`.
- (cdraft26, script_op_entry_track_setup) An `s16` local set to a constant (`s16 b = -1;`) or copied from another `s16` is re-sign-extended (`dsll32`/`dsra32 16`) at each assignment; `s32` locals filled from `(s16)(op[0] | op[1] << 8)` give the game's plain `li`/`move` and one extension per read. A `u8` local passed as an `f32` argument converts through the unsigned path (`bltz`, `srl`/`or`, `add.s`); an `s32` one through a plain `cvt.s.w`.
- (cdraft26, script_op_tile_side_bonuses) A function that ends `if (n == 0) { ... } else { ... } return 1;` shares the one `li v0, 1` before the epilogue; an early `return 1;` in the first branch gives it its own `li v0, 1` and a `b` to the epilogue.
- (cdraft26, script_op_slot_row_first_half) 2.3 does not strength-reduce `&g_battle_state.items[first + i]` (`first` a loop-invariant local, `i` the counter): it keeps `first` and does `addu`/`sll 2` each pass, where the game's build keeps one induction offset `first * 4` stepped by 4 (and `(first + 5) * 4` for `i` from 5). `items[i + first]`, `row * 10 + i`, a second counter, and a `[5][10]` view did not give it.

## 6. The CodeWarrior runtime

- Built by a compiler between 2.3-991202 and 2.3.3: `paddub` moves, branch-likely, `sd $ra`, and 2.3.3's handling of points 29 and 30 (cwrt2, cwrt3; CI "Remaining differences"). Few (9 sampled, 8 exact with the reconstruction).
- The first file (`0x100000`-`0x102790`) was compiled with exceptions on: one-call functions keep their frame, `operator delete` has an exception-specification landing pad; the last two functions (`0x102790`, `0x1027A0`) with them off. The image's exception index range is empty and the linker script drops `.exceptix` (cwrt2; cflags). Many.
- Difference 29: a deleting destructor tests its hidden flag as 16-bit (`dsll32`/`dsra32` before `blez`); 2.3 tests an `int`. Spelling for game classes: `s32` parameter, `(s16)flags > 0` (MN 4). Difference 30: with `throw()` the original keeps the landing pad between the call and the epilogue; 2.3 puts it after the epilogue; 2.3.3 gives the original's layout (cwrt2, cwrt3). Many.
- Contents (cwrt1; GE 2): five double-compare wrappers (`0x100050`-`0x1000E0`, `dpcmp` then a boolean; no `==` wrapper), the static-destructor chain headed at `D_0046EB00` (`{next, destructor, object}`), `__register_global_object` at `0x100A90`, the initialiser-range walker `0x100AC0`, signed and unsigned varint decoders for exception tables (`0x100B20`, `0x100BC0`), `operator new`/`delete`, and one-word thrown classes (vtables `0x45BC20`, `0x45BC30`, `0x45BC40`). crt0 runs the `.ctor` table through `func_00134C70` and `func_001027A0`.

## 7. Other MWCC PS2 builds

### 2.3.3-000906

Source of five of the game compiler's rules (compares, multiply-add, padloop, dividefix, label alignment). It promotes narrow compares, applies dividefix/padloop/usefloatacc behind pragmas (flag `0x557BA1 + id`), and emits `p2alignl 3` from its label handler before binding the new block when the falling block's loop weight is at least 8 (`0x4957d0`), guarded off at `-O4,s` (kd33). It differs from 2.3 in the scheduler (`return get() * 3.0f;`: restores `$ra` before `lui`/`mtc1`) and in the HI/LO rule (cpatch2/3). DotR (Konami, 2002) matched with it (compid1). Many.

### 2.4-001213 (Engineering Build 0017)

Has `fast_fptosi`, `inline_bottom_up`, `inline_max_size`, `opt_unroll_count` (unroll by 2, by 8 with the pragma), `conditional_move` (on by default; off gains 93 exact on the game's C), the R5900 `nop` block (`0x43dff5`-`0x43f22a`), and the dividefix behaviour that gives `nop`s after `mtc1`. Its list scheduler moves the chain feeding a later use ahead of stores and register saves; it schedules `sd $ra` after argument moves; its if/else order differs (compid2, cbase24, gcevid1). `#pragma processor` changes the moves to `daddu` but not `$ra` or branch-likely. Same image as `Raikaru/mwccps2-debugger`'s profile. Many.

### 3.0-011126 (internal 2.4.5.0048)

The 3.0 marker set; base-plus-byte-offset loop induction (difference 3's family); unroller; its IR invariant motion never fires because `0x4c3d20` clears node bit 0x100 before the motion (cpatch8), so only the back-end pass hoists, and that pass hoists pointer loads with a pairwise alias test (cpatch9). Places the join `nop` as the join block's first instruction (cpatch11). Puts `lui $at` before `sd $ra` and constants ahead of loads (compid2). Many.

### 3.0.1-020123 and 3.0.1b44 to b103

Score like their neighbours; no function separates them for this game (compid1). Have the bottom-up pragma strings; whether bottom-up is on by default was not run (gcevid1). Few.

### 3.0.3-020716 (internal 2.4.5.0069), and `-bn`

Used for the PS2 layer: on 116 bodies it matched 100 against 90 for 3.0b52, every gain a scheduling `nop` or a filled slot (alch27, alch28). Quirks:
- Its nop-fill pass (`0x4b0f00`) pads every block that ends in a load with one `nop`; the game's PS2 layer has 89 block-end loads and none padded, so `blockend_nop` (hazard2) skips it when the interlock flag `0x57db4f` is set. Inside a block a load gets a `nop` only when the next instruction reads its register and the processor lacks interlocks (hazard1, hazard2). Many.
- Narrows an `int` load that feeds a `short` store to `lh` (`p2SetDisplayFrameCount`). Few.
- Holds back a function that assigns a struct by value (a `Ps2GifTag` or bit-field copy) until the next file-scope declaration or `INCLUDE_ASM` stub, and held functions come out in reverse (alch249). Many.
- Allocator matches 3.0b52 (`k` = 25, `$ra` reserved); `slti at; bnez at` is `x <= K - 1` (colour9); a mixed-type compound assignment (`start += n`, `int` and `unsigned`) makes a low-numbered conversion temp that declaration order can't move (colour9); front-end shared values are numbered below every ternary result (colour14); block-scoped locals number every site like the first (colour13); a global's signedness can move a shared conversion temp (colour11) (dump303; MN 4). Many.
- Takes GCC-style inline `asm("mfc0 %0, $12" : "=r"(x))` with the same code as `asm { }` (alch250). Its assembler can't spell a PC16 relocation to the function's own symbol (alch261). Few.

### 3.0b38-030307

Builds zlib and libpng exactly from the official sources with no source change, so it is deterministic from source (zlib1). Emits `addi` for a switch's case base (b50/b52 `addiu`), which ruled it out for Alchemy (alch1). Builds float constants with `lui`/`ori` (GR "Literals"). Default `explicit_zero_data` off. No mwdump profile. Many.

### 3.0b50-030527 and 3.0b52-030722

Every Alchemy file compiles to identical objects with both (unify1); b52 is the working choice. Facts from b52 (Alchemy lanes; MN 4, 5):
- Locals get virtual registers by declaration in one list; the first-declared local takes the higher saved register, the opposite of 2.3 (refs1, alch184). Unresolved: reread2 (MN 4) says first assignment decides, and colour9 (3.0.3) says the first declared is coloured first.
- FP numbering: named locals first, then an inline's by-value parameters per call in call order, then temporaries in evaluation order (right to left for call arguments) (reread3). Many.
- Commutative operands are ordered at code selection, lower-numbered first; a named local is always the lower operand (colour10, colour12). Many.
- `x == 0` keeps source block order where `!x` and ternaries become `x ? b : a` (colour3). Many.
- Six consecutive cases make a jump table, five a chain; a function's tables come last switch first; a small sparse switch is a compare chain in reverse case order (refs1, MH2 CC0). Many.
- Delay-slot filler (`0x4C7690`) pulls a fall-through head only when that block has exactly one predecessor edge; the post-allocation branch optimiser clears every predecessor list after any change and never rebuilds them, so one removed `b` or merged block anywhere turns off every fall-through pull in the function. Look for a `c ? p : NULL` ternary or `&&` value (dslot2, colour11). The filler tries the fall-through only when the join head is refused (flags `0x48000106`); a head it merely can't copy gives a `nop` (nulldef1, nulldef2). Many.
- A `lui $at` reaches a branch slot in the nop-fill stage (dslot1). Few.
- Static callees: a `static` function defined earlier in the file has its register use tracked, so callers keep `a0`-`a3` live across the `jal` (static1, from the MH2 decomp's `mwcc_cc.py`, CC0). Many.
- Template emission: members reached only through vtables go to a tail, template by template in reverse order of first declaration, instances in reverse order of instantiation, members in declaration order; a copy used in a written function follows that function; a virtual defined in its class is deferred like a template copy (order1, tmpl1, tmpl4, order3; MN 5). Many.
- The `p2alignl 3` directive aligns every label at `-O4,p` (no loop-weight test) and is off at `-O4,s` (kd33). No carried state (warm1).
- A CSE merges two loads only of the same type: a const accessor beside a plain read keeps two loads (refs1, DW4_Decomp CC0). Few.
- A member read straight into a bit test (`_m & (1 << i)`) gives the `and` the member load's register; the same read into a named local first (`int m = _m;` then `m & (1 << i)`) gives it the shift's, as the commutative-operand rule predicts (tagref2, `init__23igPsx2ControllerManagerFP8igWindow`). Few.
- Take-over tag bytes: an `igNewRef<T>` tag sits below the caller's call temporaries, a written-out `igTakeReference()` above them; a tagged `instantiate(pool, igTakeReference())` adds its own byte (and can be what a frame 16 bytes short is missing) (tagref2, `ig_resolve_opened_file_name`). Few.
- Frame: see 5.5.

## 8. Alchemy (Intrinsic Alchemy v3.0, built 2004-06-14)

- Build layout: a few large files, probably one per library; seven found, each one object (one `.ctor` word, one string pool, one `getMeta` tail). Don't cut them (units1, recut1; `docs/recut-study.md`). Many.
- Reflection: classes register at run time through `0x15E830` (from `0x15E780`), with arguments landing in `igMetaObject` fields; field setup through `0x15DB70` and `0x15DBF0` with parallel tables of factories, names, slots and offsets; enums through `0x15BF90`. 469 classes, 1,591 fields, 66 enums; getMeta at vtable offset 0x50 in every class (types1; GE 2.1, `docs/alchemy-classes.md` "Evidence"). Many.
- Per class: `registerClass`, `arkRegister`, `getClassMeta`, `getStaticMeta`, `arkRegisterFields`, `instantiateVtable` (`new (NULL) T`, read the vtable at `_vTablePointerOffset`, `delete`), `instantiateFromPool`; statics (`IG_DECLARE_META`) mangle without `S`. `tools/alchemy_twins.py` writes the twins (twins1). Many.
- `igObject`: `_refCount` at +4, freed when its low 23 bits reach zero (`0x15F5D0`); creating calls return a reference the caller takes over, getters and casts a borrowed one (igref1). In C: one `igRef<T>` (`include/alchemy/igObject.h`) with static `addRef`/`release` and `igRef(T*, igTakeReference())` for take-over; 3.0b52 stores the tag's zero byte, often in a call's delay slot (MN 6). Many.
- Inliner: `-inline level=8,bottomup` with `inline_max_size` 232 to 245 (240 used): parent and `igRef` destructors stay out of line in `instantiateVtable`; typed lists' constructor chains inline up to six deep (alch4, inline1, inline2). Many.
- Templates: typed lists and stacks derive from four invented templates (`igTDataList<T>`, `igTDataStack`, `igTObjectList`, `igTNonRefCountedObjectList`), one per vtable; the forward declarations in `igDataList.h` give the originals' tail order (tmpl1). Many.
- Memory pools: registered pools get a handle in `D_00470AB0`/`D_00470AB8`, 31 entries (alch469); `igNamedPoolTable` rebuilds its context info from the first 24 pool records (alch361); the `ALCHEMY.INI` pool pre-size is 27,839,744 bytes (GE 2). Few.
- Two-argument constructors `T(igMetaObject*, int)` build an instance before its meta object exists (alch13). Few.
- Warnings are `IG_REPORT_WARNING(flag, format, ...)` with a compiled-out debug break (MN 4). Many.
- Layouts: `tools/alchemy_meta.py` generates the headers; `--layout-test` writes 2,025 compile-time sizeof/offset checks. Hand-marked headers (`/* hand: LANE */`) are kept (CO "Repository rules"; `docs/alchemy-classes.md`). Many.
- Explicit zero data and value-initialisation: placement array value-initialisation `new (x) T[n]()` gives the in-place clear loop with the flag on; class value-initialisation clears nothing in 3.0b52; `S s = S();` clears a temporary and copies it (clear2). Few.
- Hand-written assembly in the original: VU0 matrix routines (`func_001D9B10`, `func_001D9B90`, `func_001D9D70`, `func_001D9F90`), an idle `bc0f` loop (`func_002468E0`); these are `asm` functions (alch261, alch271, alch293; CO). Many.

## 9. zlib 1.1.3 and libpng 1.0.8

- Matched by compiling the official releases whole, file by file, against minimal libc headers, with 3.0b38 at `-O4,p -sdatathreshold 0 -str readonly`: 23 zlib and 126 libpng functions with their data, byte-identical when linked. No other build or flag set reached 20 of 20 on zlib's inflate set; 3.0b50/b52 got 18 (zlib1; CI "zlib, libpng and the Alchemy build"). Many.
- Configure through struct offsets, missing functions and strings, never code edits (MN 2). libpng's configuration: `PNG_SETJMP_NOT_SUPPORTED` (no `jmp_buf`, `warning_fn` at offset 4), `PNG_USER_MEM_SUPPORTED`, `PNG_NO_READ_iCCP`/`WRITE_iCCP`, `PNG_NO_PROGRESSIVE_READ`, and in `pngconf.h` `png_uint_32`/`png_int_32` as `int` and no `PNG_READ_INTERLACING_SUPPORTED` (CI "libpng configuration"). Many.
- Link order: zlib `adler32`, `crc32`, `deflate`, `infblock`, `infcodes`, `inffast`, `inflate`, `inftrees`, `infutil`, `zutil`; libpng `png` ... `pngwrite`. Every data object at least 8-aligned (zlib1). Many.
- The attribution line and `CREDITS.md` entry are required for imported code (CO "Repository rules").

## 10. Sony ee-gcc, SDK 2.7 and newlib

Kept in assembly by owner decision; only what the project met. `sd` callee saves, 8-aligned functions (units; `docs/units.md`). The block runs from crt0 at the ELF entry `0x2790B8`: libgraph, libkernl (syscall stubs from `0x282840`, SIF/RPC, file I/O, IOP heap, module loading), libsdr ("sceSdRemoteInit", server `0x80000701`), newlib libm (`e_*`, `ef_*`, `k_*`, `s_*`, `w_*` in archive order) and newlib libc (`abort` to `__swsetup`, alphabetical), then Metrowerks' double routines at the end (`0x2A64A8`-`0x2A7270`). Names come from `tools/sdk_names.py`, which reads only clean evidence (banners, strings, calls). The ee-gcc version was not examined (compid1 "Open questions" 6). The game's RPC wait loop `while (sceSifCheckStatRpc(...) != 0) {}` compiles exactly with the current game compiler (rpc1).

## 11. EE (R5900) details that show up in matching

- 128-bit GPRs: MWCC saves callee-saved GPRs with `sq`/`lq` in 16-byte slots (the game keeps `sq` for `$s` registers, `sd` for `$ra`). `paddub rd, rs, $zero` is a move; `pcpyud`, `prot3w`, `qfsrv` with `mtsab` appear in hand-written VU0 and misaligned-matrix code (compid1, alch293).
- Branch-likely (`beql`, `bnel`, `beqzl`, `bnezl`): used by 2.x and the game code; never by 3.x, Alchemy, zlib or libpng (compid1). A branch-likely copy aims the branch 4 bytes past the label (2.3's encoder, flag `0x4000000`; cpatch13).
- Load delay: the R5900 interlocks loads, but MWCC 3.0.3's fill pass still pads block-end loads (section 7); at `-O4,s` the 2.x builds, 3.0-011126 and 3.0.1-020123 also pad a list walk's `p = p->next;` before the test, where 3.0b38, b50, b52 and 3.0.1b44-b103 do not (hazard1).
- HI/LO: two `nop` slots between `mult`/`div`/`mthi`/`mtlo` and a following `mfhi`/`mflo` in the game's rule (cpatch2).
- The short-loop erratum: loops of six instructions or fewer are padded (padloop; R3.03 notes "WB1-36042 Short loop of 6 step or less problem (Case 2)").
- FPU: `div.s`/`sqrt.s`/`rsqrt.s` kept out of delay slots and away from block ends (dividefix); `mula.s`/`madda.s`/`adda.s`/`madd.s`/`msub.s` accumulator forms (usefloatacc); `c.eq.s`/`bc1t`/`bc1f`; `cvt.w.s` truncates.
- Second pipeline: `mult1`, `div1`, `mflo1` (difference 22).
- VU0 macro mode and COP2: `lqc2`/`sqc2`, `qmfc2`/`qmtc2`, `vmulax`/`vmadda*`, `vcallms`. `tools/fix_asm.py` writes VU0 macro instructions as `.word` for mwccgap, and `expected.py` does the same for objdiff's targets. Allowed in C only as inline `asm` blocks of those instructions (owner, 2026-11-11; CO). m2c and the gates don't follow VU0 values (MN 1; GR "Blind spots").
- COP0: `mfc0 $12` (Status) for the interrupt test, one inline `asm` with its tied `srl $6`/`and` (alch253; CO).
- Scratchpad: `0x70000000`; igTraversal's `apply` switches `$sp` to the scratchpad stack top `0x70003FE0` and back, written as a small inline `asm` (alch459; CO 2026-11-20). The traversal reads a registry flag "useScratchPad" (alch84; GE 3).
- Memory-mapped registers: `*(volatile int*)0x10000800` (Timer 1) is accepted; `volatile` elsewhere is refused (alch26; CO). GIF/VIF/DMA access in the PS2 layer: GE 2 (alch261).
- EABI: arguments in `a0`-`a7` (`a4`-`a7` are `t0`-`t3`) and `$f12`-`$f19`; a 9th argument goes to `0($sp)` with `sd` (MN 4; GR).
- `va_list` is `char *`; `va_start` uses `__builtin_next_arg` and `__builtin_args_info(2)`; `va_arg` reads `*(type*)((ap += 8) - 8)` (rename4, alch264; MN 7).

## 12. Tools

| Tool | For | Traps |
|---|---|---|
| splat via `tools/split.py`, `configure.py --split` | splits the ELF into asm, data pieces and `INCLUDE_ASM` stubs; `config/symbol_addrs.txt` names, `size:` extents, `config/reloc_addrs.txt`, `config/ignored_addrs.txt` | invents relocations from address-like data words; labels every addressed data word unless a `size:` keeps one label over an object (split1); folded addresses get labels of their own (split2; `tools/split_scan.py --fold`); names with characters Windows forbids get address file names (BU); a `symbol_addrs.txt` name at an address `functions_seed.txt` also names leaves the seed's `func_X = 0xX;` in `undefined_funcs_auto.txt` (address order), and its C scan keeps a declaration's pointer `*` on the function name (`*layer2d_model_init`; tools6) |
| `tools/cc.py` | compiles through mwccgap; dead-strips; raises data alignment; places C data in assembly pieces (`place_data`, `data_place.py`); pairs data names for objdiff (`name_data_refs`); exports `static` functions under the original global name; warm-up and stable compiles | mwccgap's nop stubs change 2.3's scheduling of the next function, so `cc.py` copies C functions from the first compile (BU); the objdiff base object compiles without `INCLUDE_ASM` functions and differs from the linked object for 2.3 (fprcheck1): `try.sh` scores both; `config/warm_files.txt` units compile after `tools/warm_up.c` (carry1); every 2.3 compile starts at a fixed image base (`tools/fixedbase.py`) and runs once; `config/stable_units.txt` units of other compilers, and 2.3 when the launcher fails, rerun until one object leads by 3 (pathdep1, flake1, flake3); virus-scan holds are retried 5 s; mwccgap renames a symbol by appending its new name to `.strtab` and leaves the old string there unused, so a static initialiser named after its random temporary copy (`__sinit_tmpXXXX.c`) made the object differ between builds until `drop_temp_names` removed those strings (tools4); mwccgap's `Elf.pack` grows its output with `bytes +=` (quadratic: about 2.5 s per pack of alchemy_1169E0, packed 7 times), so `cc.py` replaces it with `pack_elf` (same bytes); long `nop` stubs compile in cubic time, so `cc.py` puts a label every 64 (section 4, buildspeed1); mwccgap compiles each unit twice, first the file as it is (to learn which `INCLUDE_ASM` names C defines; `cc.py` keeps this object's C code, `plain_c_codegen`) and then with a nop stub per remaining `INCLUDE_ASM` (the stub sizes the function's section and symbol, which mwccgap fills with the assembled words): about 5 s each for alchemy_1169E0. Neither can be dropped as things stand: without the first the C code takes the stubs' scheduling, and without the second `cc.py` would have to write the stub sections, symbols and relocations into the first object as MWCC orders them (tools6) |
| objdiff (`objdiff.json`, `functionRelocDiffs: name_address`) | per-function score against `build/expected/UNIT.o` | pairs by name, so 100% can link in the wrong order; masked pool fields hide wrong literals; a bare `INCLUDE_ASM` can score 100% from a weak copy (count2); a guarded body never counts (`tools/guarded.py`); a constructor scores 100% only with every virtual of its vtable named (MN 1, 3) |
| `tools/lane/try.sh UNIT BLOCKS` | tries `//== NAME` blocks, prints EXACT or N diff, restores the source; `--keep` guards the exact ones | EXACT only if the base and the full-build object both match; "in the full build (objdiff base exact)" means it doesn't link yet; `OUT OF ORDER` for held-back bodies; a new bare body can flip a neighbour's scheduler tie |
| `tools/mwdump.py`, `mwdump_read.py` | dumps PCode, scheduler and allocator state under GDB with a per-compiler profile; `--stage`, `--sched`, `--sim --k 25`, `--what renum:vA:vB --target` | needs a C body behind `NON_MATCHING`; does not apply the warm-up (pass `--src-override` with `warm_up.c` first, game104); profiles exist for the 2.3 builds, 3.0b52, 3.0.3 and `-bn`; none for 3.0b38 or 3.0-011126 (cpatch11) |
| gates: `equiv_check`, `behav_check`, `defuse_check`, `data_check` (`tools/lane/gates.sh`) | behaviour checks of non-exact functions over `tools/mipsfn.py`'s symbolic interpretation | blind spots: values (equiv), loop shape, merged values (`?`), access counts, VU0, args beyond `a3`/`f15`, jump-table contents (GR); `config/gate_known.txt` lists reviewed findings; `fptosi` calls, switch `jr` and `paddub` are normalised; `docs/soft-triage.md` lists read `SOFT` shapes |
| `tools/struct_diag.py` | classifies near-misses (known numbers, one-object candidates) | a diagnosis tool, never a gate; a row's number still needs the assembly read (structdiag1) |
| `tools/similar.py`, `tools/twins.py`, `tools/alchemy_twins.py` | finds a matched sibling (score 80% normalised instruction ratio, 20% callee/global overlap; `--window`), identical bodies (`--free`), Alchemy per-class twins | under 40 a match is rarely a sibling; `nop33` column flags difference 33; measure twins on the objdiff base; a linked non-exact twin shifts the image |
| `tools/declsweep.py UNIT FUNC BLOCKS [--split-init]` | tries declaration orders through try.sh (all up to 24, else hill climbing) | moves only declarations; initialised ones keep their place unless `--split-init`; one run per colour-only function (tools3, refit4) |
| `tools/hardkind.py` | sorts HF rows into kinds, writes `docs/hard-kinds.tsv` | a row's `kind:` tag wins; overrides kept at the top of the tsv |
| `tools/compiler_fp/fp.py` | compiles a file under every build and flag set and ranks per function (relocations masked, `--norm moves,ra`) | only builds in `build/tools-shared/mwcps2/`; never b119-040914 or later |
| `tools/mwcc_patch/patch.py`, `port_passes.py`, `tools/download_tools.py` | rebuild every patched compiler from public bases with SHA-256 checks | needs `capstone` in the venv; run a new exe once alone with a timeout |
| `tools/unguard.py`, `unguard_loop.sh`, `bytes_check.py`, `emit_order.py`, `split_scan.py`, `unit_ties.py` | drop guards of exact functions; check bytes outside relocations; function order; split candidates; unit cut tests | a data section with no proved address stops the build; `unguard_loop.sh` retries one at a time |
| `tools/emu/launch.ps1` (PCSX2 v2.8.2) | boots the game or a rebuilt ELF on a scratch user dir with in-app screenshots | the only way to run the emulator here; one instance; scratch dir per task; never the owner's install |
| `tools/clangast.py`, `tools/fieldref.py` (clang 18.1.8 from `$CLANG` or PATH) | parse the units with clang's front end: field uses, rename and nesting spans, record layouts (`docs/building.md`, "Field references from clang") | never a build step; see "Parsing CodeWarrior code with clang" below |

- `tools/cc.py` strips the C++ parameter suffix from game function names listed in `config/symbol_addrs.txt`, so the object names a game function by its plain name whatever the prototype's parameter types; a game prototype's parameters can be retyped freely, and only a type name that appears inside a mangled symbol (a constructor such as `__ct__11UnkLightSetFv`) needs a symbol row before the type is renamed (typename5).

### Parsing CodeWarrior code with clang

clang 18 parses every game and runtime unit as MWCC 2.3 sees it (C++, `-DNON_MATCHING`) with these settings (clangref1):
- `--target=mips64el-unknown-elf -mabi=n32` gives the PS2's sizes: 4-byte pointers and `long`, 8-byte aligned `long long`, and the 16-byte `__int128` the runtime uses (`mipsel` o32 refuses `__int128`). `sizeof` agrees with the header comments (CamNode 0x2D0, CamNodes 0x1C, StageEntry 0x18C, Actor 0x240).
- `-std=gnu++14`: C++98 refuses the unions with non-trivial members actor.h has (MWCC takes them), C++17 refuses the runtime's dynamic exception specifications.
- MWCC takes templates inside `extern "C" { }` (game_3D6B00 includes board.h there); clang refuses. `clangast.py` then includes the refused header first by `-include`, so its guard skips the later include.
- MWCC's `__abs` intrinsic (stdlib.h's inline `abs`) is declared by `tools/clang_shim.h`. CodeWarrior pragmas only warn.
- Left: game_300F70's block-scope `extern` redeclarations with another type (8 errors; MWCC allows them) and game_32B1C0's `__destroy_arr` call passing a function to `void *` (1). clang drops one member expression for them, game_300F70:459 (`g_snd_voice_song->status`, the redeclared variable); every other `->f`/`.f` in src/game, src/cw and include/game has its member expression (a text scan against the AST, clangref1).
- Layouts differ for polymorphic classes only: clang puts the vtable pointer at 0, MWCC after the members (Track's at 0xA4). Every other field offset comment in include/game and the unit views matches clang.
- `-fdump-record-layouts-complete` crashes clang 18 on a class template pattern (igRef<T>); `clangast.py` instead takes `sizeof` of every named record in a probe file and uses plain `-fdump-record-layouts`.
- The JSON AST writes a location's file and line only when they change, in output order: walk it in order. A MemberExpr has no `loc`; the member name is its range's end. A constructor's mem-initializer has no location at all (`fieldref.py` finds `name(` in the constructor's text).
- A decl's `mangledName` equals its name exactly when it has C linkage (or is a namespace-scope variable): `tools/protocheck.py` keys on that. A function's `type.qualType` keeps the typedef spellings (`u32 (s32)`); only a top-level typedef gets a `desugaredQualType`, so resolve typedefs inside pointers and parameter lists from the unit's own `TypedefDecl`s. `extern "C" T x;` without braces carries no `storageClass` but is not a definition: read the `LinkageSpecDecl`'s `hasBraces`.

### C linkage hides signature mismatches

An `extern "C"` symbol (and every symbol of a C unit) is named without its types, so MWCC 2.3 and the linker accept a unit that declares a function or global with another type than its definition (protocheck1: 461 mismatches across 56 units at the first run). What the declaration changes in the caller's code is only what the caller does with it:
- A return type the caller ignores changes nothing: `void f()` and `s32 f()` give the same call (69 prototype lines fixed in protocheck1, byte-identical). A used return value is read from `$v0` (int, pointer) or `$f0` (float), which is how `protocheck.py` tells a `void` function in asm (not yet checked: what a narrower declared return type adds to the caller).
- Integer arguments are converted by the caller to the declared parameter type, so a declared `u8` where the definition takes `s32` can add or drop a mask at the call. Seen in protocheck2: game_2E7D50 declares `flag_set`/`flag_clear` with `s32` where the definition takes `u16`; given the definition's `u16`, the build is no longer byte-identical (its calls pass constants and an `s32 flag`; which instruction changed was not looked at), so the game's own declaration in that unit took a wider argument. Widening is free when the argument already has the narrow type: `actor_resolve_code(u8 ...)` to the definition's `s32` in three units whose calls pass `op[1]` (a `u8`) changed nothing.
- Moving a prototype from a unit into a header the unit already includes changed no code (protocheck2: `actor_resolve_code` into actor.h, `flag_test` into layer2d.h, 28 unit copies deleted).
- Giving a prototype its definition's return type where every call drops the value changed nothing in 84 more lines (protocheck2, `protocheck.py --fix-returns`), among them `void` to `f32`, `u64` to `s64`, `s32` to `void` and one pointer type to another.
- Float arguments go in `$f12`, `$f13`.. and integer ones in `$a0`.., each counted separately, so a prototype that puts the float first or last is the same call.
- An object declared `u8` where it is `s8[]` or a struct gives the load the declared width and sign (`lbu` for `u8`, `lb` for `s8`); a declared array takes its address with `lui`/`addiu` and indexes, a scalar loads it.
- A `u16` return is masked again by the caller: most of the game's calls of `flag_get_number` (defined `u16`) are followed by an `andi ..., $v0, 0xFFFF`. So `s32 f()` with `(u16)f()` or `f() & 0xFFFF` at the call gives the same code as `u16 f()` with those casts kept (protocheck3: 11 units retyped to `u16`, byte-identical), except game_3AC190's `if ((u16)flag_get_number(0x445, 2))` in `script_op_exp_award`, where `u16` changed 1,270 bytes through the function (not looked at further), so that unit keeps `s32`.
- Widening a parameter is not free when the argument is wider than the old type: `msg_get`'s `n` as the definition's `s32` instead of `u16` changed calls in game_2E7D50, game_2F8650, game_300F70 and game_341B00 (arguments such as `script + 0xF0` and `(op[6] << 8) | op[5]`), and was byte-identical in four units; `xform_*`'s `u16 time` widened to `s32` changed calls in game_2B7750 and game_2BFB00. The `u16` copies match, so the game's own declarations in those units took a `u16` while the definition takes `s32`.
- An `f32` global stored as `= 0` is the same `sw $zero` as an `s32` one (game_2B2C00's `g_frame_time`).
- Moving `flag_test` from layer2d.h into its own header (flags.h, protocheck3) and including that header in 24 units changed no code.
- With `u16 flag_get_number` declared, dropping the `(u16)` casts and `& 0xFFFF` masks on its result changed no code in 11 units (decl1). Retyping a definition's parameter is not free: `msg_get(.., u16 n, ..)` in game_30A050 changed 62 bytes even with its `(u16)n` casts kept, and `xform_move_to(.., u16 time, ..)` in game_2AFC10 changed the size of the whole image, so both keep `s32` and the callers' `u16` copies stay (decl1).
- Where a prototype sits can matter: game_2E7D50 declared `flag_get_number`/`flag_set_number` both at the top and in an `extern "C" {}` block before `script_op_nop_415F10_19`; dropping the block and keeping the top lines changed 1,504 bytes from `script_op_board_stage_rebuild` (0x2F06E0) on, while dropping the top lines and keeping the block was byte-identical (decl1; why not looked at).
- Hoisting `func_0014F610` into alchemy/igMemoryPool.h (29 game copies) and `g_frame_time` into game/clock.h (12) changed no code (decl1). `protocheck.py --hoist --add-include` puts the include after the unit's last `#include`, which can come after a guarded draft's first use (game_33D360: `undefined identifier` in the objdiff object only), and it added a second copy of the line to a header that already held it (game/clock.h).
- An `s32` that holds a pointer can become `void *` in the struct, the definition and a caller's declaration without code change (game_2AFC10's `FileLoad.data` and `file_load_take`, decl1).

**Data words in splat 0.50.1 / spimdisasm 1.42.4 (lane relocscan1).** For a word in a data
section, spimdisasm's section analysis (`MipsSectionData.analyze`) makes a new label for any
value inside the program's address range that is not inside a function or a sized symbol, and
the output (`MipsSymbolBase.getNthWordAsWords`) writes any word equal to a known symbol's address
as `.word symbol` (with `+ addend` when the symbol allows addends). Neither step knows whether the
word is a number, so a table of numbers gets false references and false labels; and a pointer to
an object with no label of its own (one the code never names) stays a number. The controls:
- `can_reference:False` on the object's line in `config/symbol_addrs.txt` (splat's attribute,
  spimdisasm's `allowedToReferenceSymbols`) writes every word of that object as a number. It
  covers one label's extent only, and it does not stop the analysis from inventing labels from
  the object's words: those labels stay, unreferenced (data_3FE1E4's 0x800-step tables). A
  `size:` on the object does stop them (the analysis skips values inside a sized symbol), and
  the attribute then covers the whole size; but the size also lets any word elsewhere with a
  value inside it print as `object + offset` (relocscan2: an instruction word 0x0040282D became
  `D_004027B0 + 0x7D`). `ignore:true` on the invented address keeps such a word a number.
- `can_be_referenced:False` on a target symbol stops data words naming it (read in the data
  path's source; not tried here, and not checked for code).
- `ignore:true size:N` (`config/ignored_addrs.txt`) bans a range for both code and data: no
  label, no `%hi/%lo` symbol; a banned `lui/addiu` pair prints as `(0x20000001 & 0xFFFF)`.
- A `reloc:MIPS_NONE` line in `config/reloc_addrs.txt` keeps one word's raw value.
- A label line (`D_X = 0xX;`) for a pointer's target makes the pointer a symbol word.
- A `size:N` on an object's line folds the references inside it into `symbol + offset` only up to the next symbol `config/symbol_addrs.txt` names inside the extent: a named field label (`g_cursor_cell_x` at `g_board_marker + 0x10`) keeps its own references and ends the fold, so the split labels after it stay. Fold those with `MIPS_HI16`/`MIPS_LO16` lines in `config/reloc_addrs.txt` per reference (fold14; `build/fold14/relocgen.py` in that lane writes them from the asm).
`tools/reloc_scan.py` lists candidates in each direction and the split's out-of-section symbols.
- Without a symbol line, splat (spimdisasm 1.42.4) labels a data address that code references
  through `%hi`/`%lo` as `D_<address>`, so removing a plain `NAME = 0xA;` line only renames the
  label back (tools8: `g_bit_masks` removed, in-place rewrite byte-equal to a full split). A
  `size:N` makes spimdisasm start a pad symbol at A+N when nothing else labels it
  (`_addOwnedAutocreatedPad`), and a `type:` sets how the data prints, so those lines change
  more than a name when added or removed.
- (relocscan3) splat 0.50.1 writes `config/undefined_syms_auto.txt` from every referenced symbol
  it does not count as defined whose type is not `func`, `label`, `jtbl_label` or `alabel`
  (`write_undefined_syms_auto` in `scripts/split.py`). spimdisasm's in-function labels
  (`alabel`, a `%hi`/`%lo` target inside a function) and split labels at unaligned byte offsets
  count as undefined, so the link script assigns them absolute values that override the object's
  label. A symbol line with `type:label` prints a local `NAME:` (no `.global`) and stays out of
  the file; one with `type:alabel` (not a spimdisasm special type) starts a new function at that
  address (`glabel`, "Handwritten function" in hand-written code), and data words equal to it
  become references. `reloc:MIPS_NONE` on a `lui` prints the plain immediate; on an `addiu`
  whose pair stays analysed it prints `(0xVALUE & 0xFFFF)`.

### CodeWarrior C++ name mangling, as rename.py reads and writes it (tools8)

A member is `name__<len><Class><sig>`: the member name, two underscores, the class name's length
in decimal, the class name, then `F` and the parameter codes (`v` for none). `member_parts()`
splits a symbol this way and `param_sig()` spells the `F...` part from a declaration. One real
symbol per rule, from `config/symbol_addrs.txt`:

- Class-length prefix: `alloc__17igAliasMemoryPoolFUiUs` (`igAliasMemoryPool` is 17 characters).
- Built-in types: `i` int, `Ui` unsigned int, `Us` unsigned short, `c` char, `b` bool, `f` float
  (`wait__15igPsx2SemaphoreFb`, `getJoystick__16igPsx2ControllerFUsPfPf`).
- Pointer `P` and reference `R` come before the type and `C` (const) after them:
  `setName__12igPsx2WindowFPCc` (`const char*`), `vfunc34C__15igVisualContextFR11igMatrix44f`.
  A class parameter is its length and name, as for the owner
  (`instantiateFromPool__19ssBlendFunctionAttrFP12igMemoryPool`).
- A const member function has `CF` in place of `F` (`CFv`). No symbol in this game has one yet,
  so rename.py takes it from the declaration's trailing `const`.
- Constructors and destructors are `__ct` and `__dt`: `__ct__8igObjectFv`, `__dt__11igStringRefFv`.
- A template instance keeps `<...>` in the class name with each argument mangled, and the length
  counts the whole bracketed name: `__dt__15igRef<7igImage>Fv` (`igRef<7igImage>` is 15).
- A typedef is mangled as the type it names (`u32` as `Ui`), and a template parameter as the
  instance's argument: `T` in `igTDataList<T>` is `P8igObject` in `igTDataList<P8igObject>`.
  `param_sig()` follows the typedefs of the class's header and its includes, and takes the
  template's arguments from the row's instance name.

## 13. From the GameCube project *(GC)*

Kinds of rule to look for in MWCC PS2, from `.claude/playbooks/lessons.md`; none is checked here unless the line says so.
- Read-only pool order reveals the inline mode (`deferred` reverses it).
- Three or more objects of one section defined earlier share one base anchor.
- `.rodata` order: file-scope aggregates, local templates at parse time, literals in code order, the int-to-float constant last; `.bss` uninitialised globals in reverse definition order, zero-initialised scalars first.
- Swapped literal pairs around a call show a header declaring float parameters in another order.
- Stack: address-taken locals sort by size rounded up to a power of two (PS2 sorts by alignment: kdframe1).
- `int` copies propagated and `long` copies kept; constant CSE on temporaries only; scheduler ties by opcode class; blocks cut at 100 instructions; code moved out of conditional blocks only in loops of at most 25.
- Bit-fields fill from the most significant bit on big-endian targets (PS2 fills from bit 0; MN 4).
- A math header under one inline mode made a C++-mangled call; this project met the same trap with `sqrt` (game50).
- (cdraft4) 2.3 (game build) converts a float to `s64` with `cvt.w.s`/`mfc1` and no sign extension (`(s64)(s32)f` adds `dsll32`/`dsra32`); it folds `x * 1.0f` written in place but keeps the multiply when 1.0f arrives as an inline parameter; it expands a 64-bit multiply by 1000000000 into shifts both in place and through an inline parameter (so the game's `__muldi3` calls by that constant come from another source form, not yet found).
- (fold10) A function that starts calling through an `igRef` (here `g_stage->renderer->vfunc60` once game_32E630 took stage.h's `Stage`) can become a held-back body (game55/game81): MWCC 2.3 emits it after the next `INCLUDE_ASM` placeholder, so the next function's bytes sit at its address. A bindiff then shows a different prologue (fold8 read `clip_load_data`'s 0x60 frame against `func_00333900`'s 0x50 and blamed the `igResult` return); check `build/main.map` for the order first. The braced `extern "C" { prototype }` after the body releases it.
- (cdraft10) 2.3 (game build): a byte read through a cast pointer, `((u8 *)p->field)[i]`, colours the base and index registers the other way from the same read through a field declared `u8 *` (image2d_bank_find_free: 3 lines, exact once the field was typed); a boolean kept as `x ? 1 : 0` compiles to `li 1; movz` where `(x) != 0` gives `sltu`; igVec4f's `operator[]` (`(&x)[i]`) gives one pointer temporary per member (`&v.y`, `&v.z`, `&v.w` in registers) where `v.y` gives `sp` offsets, and 2.3 keeps `v * s` operands as `s * v` whichever way the product is written (script_op_actor_move_forward).
- (fold11) 2.3 (game build): an integer `0` assigned to an `f32` field (`entry->wait = 0`, script_op_image2d_set_script) compiles to the same `sw $zero` as the store to an `s32` field, so a view's `s32` member can take the owner's `f32` type without moving matched code. A view that drops a trailing marker member (`char anim[4]` at 0xA8 of a 0xA8-byte class) and passes `obj + 1` as the range end instead compiles the same.
- (fold12) 2.3 (game build): `p->a == NULL && p->b == NULL` compiles to two loads and two branches; the game's single `lw`, `lw`, `or` and one branch (func_0033AFB0, the entry light set's two light pointers) needs the two words ORed as integers, `((u32)p->a | (u32)p->b) == 0`. 2.3 does not merge two null tests into one `or`.
- (cdraft13) 2.3 (game build): an `int` global passed straight to an `unsigned short` parameter is loaded with `lhu` (the load narrowed to the parameter's type, also with the global declared `u32`), where the game's `debugfont_create_texture` loads `lw` for igImage slots 0x68/0x6C (`unsigned short`, the callee masks with `andi 0xFFFF`). In the same function ours hoists the constants `-1`, `1` and a global array's address out of a nested loop that the game rematerialises every pass. Both are open (hard-functions row).
- (fold15) 2.3 (game build): turning separately declared globals into fields of one struct object at the same addresses changes nothing (616 `%hi/%lo` references in 18 units, `g_board_marker`): each access keeps the `lui`/`%lo` pair it had, now written `%lo(object + offset)`. A 6-byte struct returned by value and copied (`CellPos`) compiles the same whether its halfwords are `s16` or `u16` when no field is read.
- (fold17) 2.3 (game build): an indexed field of a struct global, `g_battle_state.cards[i].exp` (field at a nonzero offset), folds the member array's offset plus the field's into the `lui/addiu` pair (`g_battle_state + 0x19B`), as the split label form did; but `&g_battle_state.cards[i].flags` (field at offset 0, address kept in a register for a load and a later store) comes out as `la g_battle_state` + `i * 10` and then `addiu 0x198`, where the target folded 0x198 into the `la` (battle_card_remove, 72 bytes differ). A pointer made with a cast to a view of the same element (`&((View *)&g_battle_state.cards[11])->word`) gives the address as base `cards[11]` with the field offset in the access (0x48FFE6 + 6) where the target had 0x48FFEC + 0.
- (fold18) A struct member's address plus a premultiplied index (`&g_battle_state.players[0].unk11 + who`, or `&g_battle_state.players[side].unk11`) compiles to `la g_battle_state`, `addu` the index, then the load with the member offset as its displacement (`lbu 0x8D9(t2)`); a separate symbol at that address gives `la sym`, `addu`, `lbu 0`. The target's `script_op_side_colour_name` (game_353BD0) and `board_tile_side_bonus` (game_3654B0, `g_side_bonus[side]`, `lb 0`) have the second shape, so those reads keep their own symbols. A constant-index field read (`players[0].gain`, `ai.params[i].needA` with `i` scaled) and a field passed by address (`g_battle_state.unk8A0`, `.items`, `.parts` to memcpy) fold into the `lui/%lo` pair like the label did.
- (cdraft16) 2.3 (game build): a whole-struct assignment of the 2-aligned 16-byte BoardCell compiles to a four-pass loop of two `lh`/`sh` pairs; the game's field-by-field `lhu`/`sh`, `lbu`/`sb`, `lb` copy (hit_grid_flood, board_grid_resize) comes from member assignments. The early-return forms `if (c) return;`, one `&&` chain and m2c's nested ifs all give the same inverted `bnez at` to the end; the game's `beqz at` + `b` to the epilogue (with a dead `li` left before the next block) has no C lever yet (hit_grid_flood row).
- (gatefp2) Tools: one data address has two spellings in MIPS objects, a `%lo(sym+off)` operand (2.3 folds a constant field offset off a global into the relocation addend) and `addiu base, %lo(sym)` with the offset in the load or store (`lhu 6(base)`, what a function that keeps the object's address in a register gives, as in six of the game's functions with a known gate entry). A checker that compares relocation symbols has to resolve the base register's address plus the access offset to see that both name the same bytes; `tools/mipsfn.py` (`refacc`, `basesyms`) does.
- (cdraft18) 2.3 (game build): three `f32` locals loaded one after another from a struct (`x = p->x; z = p->z; y = p->y;`) come out as the second and third loads first and the first one last (in a branch delay slot when one follows), so the game's load order fixes the source order: the game's `lwc1 8`, `lwc1 4`, then `lwc1 0` in the slot was `x`, `z`, `y` (script_op_actor_grow_slide_in). The FPRs follow declaration order as the s-registers do (`f32 x, z, y;` gave f20, f21, f22).
- (cdraft18) 2.3 (game build): a value read into a local before a run of stores to a stack array (`StageEntry *entry = g_stage->entries[actor->entry];` then four `vec[i] = constant` stores) is loaded before the stores; written straight into the call's argument list it is loaded after them. Separate `f32 v[4]` locals for each call's vector take stack slots in declaration order, lowest first, and 2.3 builds the float constants of those stores with `lui`/`ori` + `sw` (script_op_actor_grow_slide_in, 10 vectors at 0x60-0xD0).
- (cdraft18) 2.3 (game build): a `bool`, `u8` or `u16` local tested as `x != 0` after a call that does not change it is read after the call with an `andi` mask (`andi v0, s7, 0xff`, `sltu v0, zero, v0`); `result = found != 0;` before the call is sunk past it. The game's `sltu s0, zero, s7` before a destructor call (`func_0037C660`) looks like a C++ return value fixed before an automatic destructor runs; `s32 found` drops the mask but merges the two exits.
- (cdraft23) 2.3 (game build): struct assignments by size and alignment: a 0x40-byte word-aligned block is an 8-pass loop of two `lw`/`sw` pairs, a 16-byte `u8` block an 8-pass loop of two `lb`/`sb` pairs, and a 0x20-byte word block is unrolled through `$f0`-`$f3` (`lwc1`/`swc1`, four at a time). With the block reached as `((T *)&g_global)->member` 2.3 keeps `&g_global + off` in a saved register across the function; an `extern T D_ADDR;` for the sub-block gives the game's `lui`/`addiu` at each use (script_thread_run).
- (cdraft25) 2.3 (game build): a `u16 : 9` bit-field read with `(s16)field` drops the cast (the value fits, no extension), and `s16 id = field;` loads the container with `lh`; the game does `lhu`, the extract, then `dsll32`/`dsra32 16` (script_op_slot_row_first_half, no spelling found). Spelling every access as `g_battle_state.parts[part].field` instead of through a `BattlePart *p` makes 2.3 keep `base + 0xF08` and `base + 0xF09` in two saved registers as the game does (script_op_shop_buy_marked, frame 0x60 to the game's 0x70).
- (tools9) Tools: splat 0.50.1 writes a user symbol to `undefined_syms_auto.txt` (an absolute in the link) when no segment holds it, unless its symbol_addrs.txt line has `defined:True`; then nothing defines it, so the link script must (tools/split.py assigns such a symbol after its segment's `SEG_BSS_END = .;`, as GNU ld's default script assigns `_end` after .bss). `type:label` on a jump target inside a hand-written function makes spimdisasm print `name:` (a local label) instead of `alabel name`, and the name leaves `undefined_funcs_auto.txt`. A symbol line's place in symbol_addrs.txt does not change splat's output for distinct addresses (g_camera removed and put back in the middle: a full split rewrote no file).
- (kindscan1) Tools: splat's game assembly (spimdisasm) gives no label to a jump table's case blocks, so code after `jr $v1` or after a `b` and its slot can be reachable with no `.L` label before it; the addresses are the `.word 0x...` entries of the `jtbl_*` blocks in `asm/data/*.s`. A dead-code test has to read them (`tools/kindscan.py` `jtbl_targets`).
- (kindscan1) 2.3 (game build): the build's compiler also leaves a dead copy of a branch-likely slot's instruction just before the retargeted label (`script_resolve_ref`, exact: `b`, its slot, `addiu v0, zero, 0xFF`, the label), so difference 19's shape alone does not prove a function cannot be exact. It leaves a loop's back-branch slot `nop` when the target's head is a `lui` after a `b` (`snd_cmd_song`, `movie_read_pump`, `script_op_light_remove`, exact); only `hit_area_build`'s shape, with the branch's block at an 8-aligned label padded by a `nop`, is 33b. A loop that steps a counter by 1 over 8-byte records, eight `sb zero` a pass (`battle_script_begin`), is the source's, not an unroll; the game's unrolled loops step and compare a counter by 8. No exact function has an `ori r, zero, 0xFFFF` mask, a `mult1`/`div1`, a `swc1` of a register last set by `mtc1 zero` and compared, a `dsll32`/`dsrl32 0` of a value loaded by `lbu`/`lhu`/`lw` in the same block, or a byte parameter stored `sw` and read `lb`. Two shapes do appear in exact functions: four `lbu` at o+3..o from one base (`script_op_script_select`), and `mtc1`, `nop` before an instruction that does not read the register (7 functions).
