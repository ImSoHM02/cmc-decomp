# Contributing: goals and rules

## Goal

A matching decompilation of **Yu-Gi-Oh! Capsule Monster Coliseum** (PlayStation 2, USA, `SLUS-20940`, v1.00), split with splat and checked with objdiff. Build target: `SLUS_209.40`, SHA-1 `7e40ec73e5d6c3f7712c144f50c2f37a44166cce`.

**Scope in C:** the game's own code, the CodeWarrior C++ runtime, zlib 1.1.3 and libpng 1.0.8. The Intrinsic Alchemy middleware and the Sony SDK and libc stay in assembly for now; they still rebuild byte-identical. Alchemy is reconsidered once the game code is done. Regions and addresses: `docs/recon.md`.

**The game's compiler is reconstructed.** The game code and the CodeWarrior runtime were built with a CodeWarrior PS2 build that isn't public (probably 2.5, 2001). They are compiled with the public 2.3-991202 build plus one documented patch (`tools/mwcc_patch`, `ra_sd`), the closest reconstruction found (`docs/compiler-id.md`, "Patched build experiment"). Game functions it reproduces count as "matched with the reconstructed compiler" and are reported apart from the other regions. One build is used for the whole game region: no switching builds per function or file, and no further patches without the owner's decision. Functions that miss on one of the known compiler differences stay `NonMatching`, with a row naming the difference.

There is no PC port goal. The project is AI-assisted, and says so in its README.

## Matching rules

- **Read first:** `docs/matching-notes.md` (the digest) before matching work. Full per-unit lessons are in `docs/matching-log.md`.
- **Matched** means objdiff 100% plus correct relocations, and the full build confirming the executable byte-identical. The percentage alone is not trusted.
- **No inline asm and no `#pragma` hacks** to force a match of compiled code.
  - Functions that were hand-written assembly in the original (crt0, syscall stubs, VU code) may be written as `asm` functions.
  - Pragmas the original source really used are allowed when the code evidence supports them.
- **About three serious attempts per function.** Then mark it `NonMatching` and give it a row in `docs/hard-functions.md`: what was tried, what the diff showed, the next step.
- **`NonMatching` code must be functionally equivalent.** Check it with `tools/equiv_check.py`, `tools/behav_check.py` and `tools/defuse_check.py`, and against the emulator where behaviour is in doubt.
- **The handbook:** `docs/game-engine.md` is the one place that explains how the game works. Anything new about the game goes there in the same change.
- **Names:** proposals go into `docs/proposed-names.md` for a batch rename.

### The natural-C rule

Source must be code a programmer of the time would plausibly have written. Rulings belong to the project's orchestrator; each one is recorded with its reason, and every accepted-with-evidence use has a row in the Fakematches section of `docs/hard-functions.md`.

**Refused:**
- empty `if`s or blocks;
- no-op or same-type casts and masks, self-assignment (`x = (u8)x;` on a `u8`);
- widenings or masks whose only effect is the register numbering;
- signedness casts that only steer a compare;
- narrowing an operand the target uses unnarrowed;
- `volatile`, `goto` and comma tricks, invented wrapper functions, reference tricks;
- dead stores, including inside an argument (`f(i = x)` with `i` never read);
- weak-symbol tricks;
- new pragma kinds;
- permuter junk (`x + (a - a)` and the like).

**Accepted as ordinary C:**
- typed literals; clamp and boolean ternaries; if/else clamps;
- variable reuse for a second job, field re-reads, repeated real statements;
- assignment inside an expression; `x = x | 1`; chained assignments; `/ 4.0f` for `* 0.25f` where the code shows it;
- `(v >> 16) & 0xFF` before a byte store; a narrowing the target shows with an instruction;
- a narrowing cast inside a call argument on a wider value;
- declared types chosen from codegen evidence (`int` against `long`, or 64-bit and 128-bit types, when the compiler treats them differently);
- another spelling of the same address (`&s.a + 2` for `&s.c`);
- library code written for N items with N = 1;
- C99 compound literals.

**Accepted only with evidence (a listed fakematch each):**
- one-pass loops, where a compiler dump shows loop motion;
- module-local inline helpers that do real work, where there is a repeated block or inline-time temps;
- a helper's check written out at a call site (a second copy of the helper is refused);
- stand-ins for the pool literals of stripped functions, matching a sibling's literal run;
- compiled-out debug checks, where the binary shows debug remains;
- header views that differ from the definition, where callee or numbering evidence shows the original's prototype differed.

**Original-code stand-ins** are not allowed unless the owner approves that policy later.

## Repository rules

- **No game data:** never commit game assets, disc images, extracted content, original assembly or binaries. Users supply their own disc image, verified by hash; it lives in ignored folders. Game content the code reads as data sits in data-only units with no source, taken from the user's files at build time.
- **Clean room:** never use leaked or copyrighted source code, including any leaked Sony SDK or Alchemy SDK material.
- **Imported code** keeps its attribution: its first line names the source project and path, and `CREDITS.md` lists every source and its licence. Don't prune unused functions from imported source; the linker dead-strips them.
- **Credit** the people whose research we use (modders, cheat authors, tool authors) in `CREDITS.md`.
- **Generated files:** the progress section of the README and `docs/progress/*.svg` are regenerated by the build and never edited by hand.

## Rulings

The orchestrator's rulings on constructs, flags and tooling, one dated line each. They bind every lane; a lane that wants one changed brings new evidence.

- (2026-11-06): one compiler build for the whole game region. No switching builds per function or file to win a match, and no further compiler patches without the owner. Per-file flags (e.g. `-sdatathreshold N`) are allowed only with evidence in that file's own code (`$gp` small-data use, as in 340C60 and 3D4F70), recorded in `config/cflags.txt`. A function that misses on one of compid2's known mechanisms (loops, narrow unsigned compares, mul/madd selection, short-loop padding, epilogue scheduling) goes NonMatching with its row naming the mechanism.
- (zlib1): libpng's two `pngconf.h` edits (`png_uint_32`/`png_int_32` as `int`; `PNG_READ_INTERLACING_SUPPORTED` commented out) are accepted: 1.0.8 tells integrators to edit that file, the evidence is struct offsets and absent functions, and each edit is marked as the licence requires. Build-side emulation of the original linker (dead-stripping unreferenced sections, 8-byte data alignment, 16-byte function padding) is accepted: it changes layout, not codegen, and the byte-identical build checks it.
- (game1, 2026-11-06): explicit `new`/`delete` sequences written as calls (`p = op_new(size); if (p) p = ctor(p);`) are accepted provisionally while classes are unnamed, each listed as a Fakematch row and rewritten as `new`/`delete` when the class is named. `(u32)` casts that match a callee comparing addresses as integers are accepted. References to splat-invented symbols inside one object (`D_004870E8` = `D_00486FD0+0x118`) are accepted until that unit's data is split, then rewritten as the object's field. `extern "C"` guards in `include/string.h` accepted.
- (sdknames1): SDK names use Sony's spelling where this binary's strings or a public source give it, otherwise ps2sdk's names as stand-ins (renamed if Sony's appear). `config/sdk_names.txt` stays as the evidence record; its names are in symbol_addrs (don't regenerate it: it skips names already there).
- (alchinfra1, 2026-11-06): Alchemy flags `-O4,p -str readonly -lang c++ -Cpp_exceptions off -RTTI off` (image evidence) and per-file `-sdatathreshold`; strict objdiff relocation scoring (`functionRelocDiffs: name_address` + `name_data_refs`) project-wide. Big-unit rule: functions without own data link from C; with own data, `NON_MATCHING` + `INCLUDE_ASM` until the whole unit is C. Alchemy function role names are not merged (lanes add mangled names as they prove them); mangled data names (`_Meta__`, `__vt__`) merge after units2.
- (game2/game4, 2026-11-06): game data alignment per file when its data moves to C (`DATA_ALIGN_DIRS`); module-local inline helpers with repeated-block evidence accepted; written-out smart-pointer release accepted; explicit empty case groups (`case 1: case 2: break;`) accepted when the jump table shows them; inline constructors as `extern "C"` functions returning their argument accepted provisionally (like new/delete). Two more known compiler differences: switch default block after the cases with a `nop` delay slot (2.4 does it, 2.3 can't), and inline `cvt.w.s` where 2.3 calls `fptosi`. `-inline level=4` for game_340C20 not adopted (contradicting evidence in 3411A0).
- (game3, 2026-11-06): two smart-pointer classes `igObjectRef` (destructor re-reads) and `igRef<T>` (caches) accepted on destructor-shape evidence; a `metaIsValid` inline helper accepted provisionally until `igMetaObject` declares it as an inline member; `volatile` accepted for hardware-register access only (GS/DMA/VIF registers). Known compiler differences also include: a compare kept in `$v0`/`$v1` where 2.3 uses `$at`, and `nop`s between `div` and `mfhi`.
- (alch1, 2026-11-06): Alchemy's own code (not zlib/libpng, which stay 3.0b38) is built with **3.0b52-030722**: 3.0b50 and 3.0b52 emit `addiu` for a switch's case base where b38 emits `addi`, and with either build all 100 written functions of `alchemy_18D5C0` are exact except a register-only miss; b50 and b52 have tied on everything so far, so b52 is the working choice until a function tells them apart. Per-file Alchemy flags with evidence are accepted: `-O4,s` (inlined `igRef` destructors leave no `nop`), `-inline level=3` (member destructors in inlined chains), `-flag explicit_zero_data` (zero-valued defaults in `.data`, uninitialised statics in `.bss`). Invented member names for Alchemy roles (`registerClass`, `arkRegister`, `getStaticMeta`, `getClassMeta`, `instantiateVtable`, `instantiateFromPool`) and types (`igStringRef`, `igResult`) are accepted; a copy constructor chosen from codegen evidence is accepted; class inlines written out of line and linked at their addresses are accepted provisionally until the unit's data moves. One `igRef<T>`/`igObjectRef` and one prototype per Alchemy routine serve the whole project: game files use the Alchemy headers, not private copies.
- (game6, 2026-11-06): a narrowing cast at a use (`(u16)f(...) == 2`, `(u16)id == 0x115`) is accepted where the game shows the mask as an instruction; a prototype that is wider than the callee's real return or parameter type is a header view, accepted until the callee is decompiled, when the shared prototype must agree with its definition. `s32` locals that keep the game's narrow loads (`s32 index = cursor->sindex;`) are ordinary C. Array views of split symbols (`extern u8 D_004906BC[][0x54]`) follow the game1 ruling: accepted until that data is split, then rewritten as the real object.
- (unify1, 2026-11-06): one `igRef<T>` in `include/alchemy/igObject.h` (count changed through static `addRef`/`release` helpers, destructor `if (_ptr) release(_ptr);`) reproduces both destructor shapes under 2.3 and 3.0b52; it replaces game3's two-class ruling, and game3's provisional `metaIsValid` is closed (`igMetaObject::isRegistered()`). `-inline level=4` for `alchemy_18D5C0` is accepted: with the helper form, the `instantiateVtable` chains inline four deep, as game2 found in the game's copies.
- (game5, 2026-11-06): explicit member destructor calls (`obj->ref.~igRef();`, once per member in reverse member order) inside a compiler-generated deleting destructor are accepted provisionally, like explicit `new`/`delete`: they become a real class destructor when the class is named. The module-local inline helpers of `game_32E630` (`UnkRefArray_free`) and `game_32B1C0` (`UnkSlotActor_ids`) are accepted on repeated-block evidence. Known compiler differences also include: constructors keeping `this` in a stack slot and reloading it before each member access (2.3 keeps it in `$s0`), and address-taken `s8` parameters stored with `sw` and read back with `lb`.
- (game5fix, 2026-11-06): `func_00331060`'s parameter as `u32 packed` (the game shifts it with `srl 8`) is a declared type chosen from codegen evidence; accepted. `game-structs.md` has two descriptions of the 0x240-byte records at `D_004FEA30` (`UnkRecord240`, `UnkSlotActor`): the next lane in those units unifies them into one type.
- (game7, 2026-11-06): a `void *` parameter cast into a typed local after an early return is a declared type from codegen evidence (the late `a1` copy); accepted. Explicit empty case labels that give the game's jump table follow the game2/game4 ruling. Separate `D_` globals that are one struct in the game stay separate until the unit's data moves (game1 ruling), then become the struct.
- (alch2, 2026-11-06): base-class calls written as `extern "C"` calls on `this` (`func_0015EEB0(this)` for `igController::vfunc28()`) are accepted provisionally, until igObject's slot functions have names. An empty tag argument on `igRef(T*)` (`igRef(T *object, igTakeReference = igTakeReference())`, from the zero byte every Alchemy call stores before initialising an `igRef` from a pointer) is accepted in principle: the lane that applies it to the shared header must show the full build byte-identical and every Alchemy and game file at or above its score.
- (game8, 2026-11-06): an element-wise copy followed by a change to one member (`func_002AEFE0`) is the natural reading of an inline copy then a member assignment, not a dead store; accepted. Eight explicit identical statements (`func_002AF270`) are repeated real statements; accepted. A constructed object that is never used (`UnkPose scratch` in `func_002AE5A0`) is real C++ when its constructor call shows; accepted. The unit's module-local inline helpers are accepted on repeated-block evidence.
- (twins1, 2026-11-06): the core classes' `getClassMeta` as a plain `return _Meta;` (the binary's 12-byte getter) is accepted; arkRegister setup functions passed as `extern "C"` `func_` names are accepted provisionally until named; the ~3,700 invented role and mangled data names in `config/symbol_addrs.txt` are accepted under the alch1 naming ruling. Invented template classes for Alchemy's unregistered typed-list bases are accepted in principle (the vtables show templates); they wait for template-name support in the tools. One shared prototype per routine applies to `func_001D9A20` (igMatrix44f's constructor) and to `func_0015E830`'s instance-function parameter: game files use the Alchemy types.
- (game9, 2026-11-06): the unit's inline helpers (`Stage_entry`, `Board_isValid`, `Board_free`, `Actor_cardId`) are accepted on repeated-block evidence; a callee's null check written out at its call site (`func_0035CD70`, like game7's `func_003D3380`) is accepted as a listed fakematch; `func_00363B20` declared `(UnkActor *, s32)` with unused parameters to fit the step table that calls it with `(actor, 0)` is accepted. A field the game loads with `lwu` should be typed unsigned (`func_0035CD70`, +0x4): the next lane in `game_35A270` fixes it.
- (alchfix1, 2026-11-06): `igMatrix44f`'s default constructor (identity through `func_001D9A20`), copy constructor and `operator=` (both `func_001D9F90`) are accepted: every matrix local is followed by the identity call, `func_002AF410` copies without one and `func_0036E510` assigns a by-value result; `func_00317CB0`'s by-value matrix return is a declared type from codegen evidence, accepted. The `igTakeReference` tag (alch2's provisional ruling) is now final, and the `extern "C"` base-class calls it covered are replaced by `igController::vfunc28()` and the like. igObject's slot functions keep slot-numbered names (`vfunc18`/`vfunc1C` `bool`, `vfunc30(bool reset)`) until a caller shows their role. A lane may refresh a `gate_known.txt` fingerprint only when it shows the finding is unchanged but for renumbered `@NNN` literal labels (as alchfix1 did for 4 entries); say so in the report.
- (game10, 2026-11-06): `UnkScene_psx2Context` (three repeats) and `UnkScene_takeVertices` (two uses) are accepted as module-local inline helpers; `UnkUnit_newBatch` (one use) is refused as an invented wrapper, to be folded into `func_0031DED0`. An `addRef` written out after the take-over constructor (`func_0031FDC0`) is accepted provisionally until igRef's counting constructor is settled. Local views of Alchemy classes with typed slots (`UnkRenderer`, `UnkVertexArray`) follow game6's header-view ruling; their slot signatures move into the shared headers later. Reversed byte order of 4-byte `u8` struct copies and a one-level recursive inline (`func_0031F830`, which `-inline level=1` reproduces) are candidate known differences, pending a flags probe. The behav HIT on `func_00322940` was a dropped parameter, not junk: its caller passes `f12` = 320.0f, so it now takes `f32 z` (orchestrator fix at merge). A lane's reading of a dead-register finding must name the callee's register use or the caller's setting of that register.
- (compid3, 2026-11-06): the game code keeps the compiler's default inline setting; `-inline level=4` is byte-identical today and is adopted only when a function needs it (for example `game_340C20`'s destructor chain) with no loss elsewhere. Two more known compiler differences with no C spelling: a recursion inlined exactly once without inlining into the out-of-line copy (`func_0031F830`; 2.3 inlines N times at `level=N`), and 4-byte `u8` struct copies that load bytes 3..0 (`func_0031F700`, `func_0031FA20`, `func_0031FC20`; no public build gives that order). Their rows retire as such.
