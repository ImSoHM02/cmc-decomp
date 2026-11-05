# Matching notes (digest)

Rules and levers for matching work, one or two lines each, with a pointer to the full text in `docs/matching-log.md` ("log: <unit or lane>"). This digest wins over an old log section. **Keep it under about 25 KB.** When an entry grows, move its text to the log and leave the line.

Entries marked *(GC)* come from the owner's previous project, a GameCube game built with CodeWarrior for PowerPC. They are the kind of rule to look for here, not proven facts for MWCC PS2. Replace each with the PS2 finding (or delete it) once a lane checks it.

## 1. The gate and what to trust
- A unit is matched only when it is marked matching and the build itself prints the OK line (delete the marker first). A hash of a binary that may be stale proves nothing.
- objdiff pairs functions by name, so per-function 100% can still link in the wrong order: compare symbol order before linking.
- Masked pool and relocation fields hide wrong literals: compare the literal bytes too.
- The splitter can invent relocations from data words that look like addresses (`lui`/`addiu` pairs, `%hi`/`%lo` in data).
- Register-only diffs can hide behaviour differences: `a < b` and `b < a` can share instructions. Run all three checkers (section 7).
- m2c (`mipsee-mwcc-c++`) gets control flow right and types and expression grouping wrong; it has no VU0/COP2 or EE FPU extras (`madd.s`, `adda.s`, `min.s`). Read the disassembly.

## 2. Compiler and flags
Per-region and per-file flags: the box at the top of `docs/compiler-id.md`.
- Three toolchains in one ELF: the game and CW runtime (`paddub` moves, `sq` saves, `sd $ra`), Alchemy with zlib/libpng (`daddu` moves, `sq` saves), and Sony's ee-gcc block (`sd` saves). Recon: `docs/recon.md`.
- Expect flags to differ per file. *(GC)* The inline mode (`off`, `deferred`, `auto`) showed in the order of the read-only literal pools.
- Once the flags are proven, `docs/compiler-id.md` says "no flag or compiler change closes a game-code blocker", and lanes stop trying flags.
- Include traps *(GC)*: a math header under one inline mode turned a math call into a mangled C++ call; a missing prototype for a varargs function dropped an instruction. Declare prototypes before use.
- MWCC PS2 (3.0b38) `long` is 64 bits (`ld`/`sd`, `__umoddi3`); 32-bit fields need `int`. A library typedef on `long` that should be 32-bit points to a config change (libpng's `png_uint_32`). (zlib1)
- `-str readonly` moves string literals from `.data` to `.rodata`; zlib and libpng used it, which the image shows as strings beside const tables and jump tables. Check Alchemy's strings the same way. (zlib1)
- Double-precision arithmetic calls Metrowerks runtime names (`dpadd`, `dpmul`, `dpdiv`, `fptodp`, `dptofp`, `dptoul`, `dptoli`, `litodp`, `_d_utod`, `_dpfgt`...); they are named in `config/symbol_addrs.txt`. (zlib1)
- Imported library code: compile the official file whole; find the configuration from struct offsets (`png_struct`, `png_info`), missing functions and the string set, never by editing code. (zlib1)

## 3. Data and pool layout
- *(GC)* Definition position decides addressing: three or more objects of one section defined earlier in the unit share one base anchor; others use their own symbol.
- *(GC)* `.rodata` order: file-scope constant aggregates, local templates at parse time, literals in code order, the int-to-float constant after a function's other literals.
- *(GC)* `.bss`: uninitialised globals in reverse definition order; zero-initialised scalars first.
- Literals are the nearest float, not always the short decimal.
- One short `.rodata` shifts every later displacement and leaves everything at 99.9%: check the section sizes first.
- A stripped earlier function changes its unit's pools and codegen; a stand-in for its literals is a listed fakematch only.
- MWCC gives every function and every data object its own section, in source order (strings and jump tables after the function that uses them, before the next one). The original linker dead-stripped unreferenced ones; `tools/cc.py` does it for `src/zlib/` and `src/libpng/` from `config/symbol_addrs.txt`. (zlib1)
- Every data object lands at least 8-aligned in the image (4- and 5-byte objects take 8 bytes); objects of 16 bytes or more are 16-aligned. An object's data ends unpadded: the next unit's start shows the gap. (zlib1)
- C units' `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its image position, since the image has one merged section. (zlib1)
- Small data: the game region shows no `$gp` use (so probably `-sdatathreshold 0`). Every Alchemy file addresses its module-init flag through `$gp` (`.sbss` items of 1, 2 and 4 bytes, 4 apart), so none of the seven was built with threshold 0, yet its 4-byte `_Meta` pointers sit in `.bss`: each file's threshold is still open; it goes in `config/cflags.txt`. (alchinfra1)
- Game module files: `game_340C20` reads two 1-byte `.sbss` statics through `$gp` but keeps 4-byte arrays in `.data` and 4-byte `_Meta` pointers in `.bss`, so its threshold is 1 to 3 (`-sdatathreshold 1` in `config/cflags.txt`); its class and field names sit in `.rodata`, so it also has `-str readonly`. Game data objects are 8 apart like Alchemy's (4-byte arrays at `0x416B50`-`0x416B70`): a game data move needs `tools/cc.py` to raise game sections' alignment, and an assembly piece that follows the C data must start at the padding (`data_416BB4`, `bss_503354`); an assembly `.sbss` piece after C small data loses its 4-alignment. (game2)

### Working in a big unit (every Alchemy lane; alchinfra1)
An Alchemy unit's data (`.data`, `.rodata`, `.init`, `.ctor`, `.vtables`, `.sbss`, `.bss`) stays in assembly pieces until the whole unit is C; then the pieces are deleted and the C object supplies its sections (`docs/building.md` "C++ sections"). Until then, per function:
- No data of its own (arguments, struct fields, calls, other functions' addresses, `extern "C"` data under its `D_` name): replace the `INCLUDE_ASM` line with the C and link it. Tested on `func_00102980` (a tail call passing a function pointer): build byte-identical, objdiff 100%, counted as linked.
- Data of its own (a string or float literal, a switch table, a static or local static, an initialised table, a vtable, a static object; also a `D_` symbol that the C defines): C behind `#ifdef NON_MATCHING`, then `#else`, the `INCLUDE_ASM` line, `#endif`. Linked from C, the data lands in front of the unit's assembly piece and shifts everything after it (tested on `func_001050A0`: 0x20 bytes of `.data` at `0x3EC720`, build check failed). Behind `NON_MATCHING` it counts as matched one by one when the code and the data both match: the report compares relocations by name and `tools/cc.py` names the object's data after the original where the bytes agree (`func_001141C0` with its string: 100%; one character changed: 99.44%; one string changed inside a pointer table: the table keeps its own name and the operands differ).
- A vtable compares through its entries' names: a constructor scores 100% only when every virtual function in its vtable has its address in `config/symbol_addrs.txt` under the name the C uses.
- mwccgap's asm stubs no longer change the C functions' code: `tools/cc.py` takes the C functions from a compile without the stubs (`func_002A8120` links now). An out-of-line inline copy that the original does not have in the unit is dead-stripped (`func_00315B30`'s `__dt__6UnkRefFv`); one it does have needs its name in `config/symbol_addrs.txt`, or the link fails with "defined in discarded section". (alchinfra1)
- When the last `INCLUDE_ASM` of a unit is gone, one lane moves the unit's data: drop `NON_MATCHING`, delete the assembly data pieces in the yaml, and get the build's OK line. Static initialisers and the module-init function belong to that step.

## 4. Register allocation and scheduling
- Dump the compiler's internals for register puzzles. For MWCC PS2 the base is `Raikaru/mwccps2-debugger` (frontend IR, backend passes, allocator priorities, scheduler decisions); a profile for our build is a Phase 1 tool.
- Dimensions that move registers: declaration order; declaration point and initialiser; block or function scope; reusing a variable or a fresh local; expression or named local; field re-read or cached; loop form; counter or derived index; operand order of commutative operations; store order in a run; callee prototypes; local types.
- *(GC)* `int` copies are propagated and `long` copies kept; constant CSE targets only temporaries; the scheduler breaks ties by opcode class; blocks are cut after 100 instructions; code leaves conditional blocks only in loops of at most 25 instructions.
- An apparent unused stack slot is the unused end of a real object. Map every original stack offset to an object before touching registers. Never-read stores are array elements or struct temps.
- *(GC)* Address-taken locals sorted ascending by size class, in reverse declaration order within a class. Check the PS2 rule before relying on it.

### Game code, 2.3-991202-ra_sd
- Calibration (game1): of 114 new non-stub game functions tried, 105 were exact (about 90 on the first spelling, 15 after one lever below); the 19 candidate functions from compid1/compid2 were all exact. Every loop (3 of 3) and the one multiply-add function missed on the known compiler differences (`docs/compiler-id.md`, the six mechanisms); the other 5 misses are register or scheduling ties in straight-line code. Leaf setters and getters, tail calls, flag bitsets, script opcodes, virtual calls, smart pointers and new/delete sequences match.
- A pointer-typed cast in an argument reorders the argument registers: `func(&o->a, &o->b)` copies `a0` to `v0` first; `func((u32)&o->a, (u32)&o->b)` computes `a0 + 0x10` into `v0` first, as the game does when the callee takes addresses as integers (`func_002B13C0`). (game1)
- An indexed load from a `void *` member cast to the element type (`((T **)list->data)[i]`) numbers the base `v1` and the index `v0`; a typed `T **data` gives the reverse. Alchemy's lists keep `void *` data, so use the cast (`func_00316510`). (game1)
- A byte read-modify-write with a table mask matches with an `s32` local for the mask (`s32 mask = bits[i]; flags[j] |= mask;`); the direct `flags[j] |= bits[i]` loads the flag byte first (`func_003187D0`). (game1)
- An array element reached through a struct pointer (`D->records[i].field`, `m->records[i].index`) numbers base and offset the game's way only with a local pointer to the element first: `T *rec = &D->records[i]; return rec->field;` (`func_0033A760`, `func_0031C470`). (game1)
- A value used twice after a load keeps its register only if it is a local: `e = table[i]; ref->entry = e; ref->record = e->record;`, not `ref->entry->record` (`func_0033BC90`). (game1)
- A lookup that returns either the table value or the argument is two `return`s, with an `int` argument; `value = table[value]; return value;` adds a `paddub` in the delay slot (`func_0033A8F0`). (game1)
- A value stored and then passed on in the same register is an assignment inside the argument: `f(x, holder->callback = g)` (`func_003415C0`). (game1)
- Not all game code is `$gp`-free: `func_00340C60` and `func_003D4F70` use `%gp_rel` byte statics, so some files had a nonzero `-sdatathreshold` (`docs/hard-functions.md`). (game1)
- A constant loaded into `a3` before a virtual call is a fourth argument, not a leftover (`unk60(&req->active, 1)`, `func_0033BD10`). (game1)
- Chained stores: `a = b = x` stores `b` first; match the game's store order with the chain order (`func_002A8ED0`). (game1)
- `x ? p->count : 0` and `if (p) return p->count; return 0;` both give the game's `beqzl`; a local `n = 0; if (p) n = p->count;` gives `beqz` (`func_00317410`). (game1)
- A global passed to a call and kept in a local: `T *meta = G; int n = f(G);` loads `G` into `a0` once and copies it to `s0` (the game's order); `f(meta)` loads into `s0` first (`func_00340E20`, `func_00341920`). (game2)
- Inline depth: the game inlines a member's destructor four levels deep in its instance functions (`delete` of an `ss*` object: class, base, `igRef` member, release). 2.3 does that only with `-inline level=4` (a model of the Alchemy chain, `func_00340E90`, `func_00341640`); the rest of `game_340C20` stays exact with it. Not applied: it needs the base classes, and a ruling. (game2)
- Float to int: the game converts inline (`cvt.w.s`); 2.3 calls `fptosi` for every cast tried. The game also puts two `nop`s between `div` and `mfhi` (`func_002AF500`). Both are compiler differences. (game2)
- A global read once into a local and passed to the first call loads into `a0` and copies to the saved register only when the call reads the global again: `meta = _Meta; base = f(_Meta);` (field re-read); `meta = _Meta; base = f(meta);` loads into `s0` first (`func_003D51E0`). (game3)
- An argument expression's type can reorder the argument registers: passing `func_00103AC0` as its real type cast to the parameter's function-pointer type sets `a1` first, the plain name `a0` first (`func_003D69D0`). (game3)
- 64-bit values split into two words: `lo = v & 0xFFFFFFFF` gives the game's `dsll32`/`dsrl32` before `sw`, `hi = v >> 32` the `dsrl32`/`dsll32`/`dsra32`; OR chains keep their order (`a | b | c` emits `a|b` first), so write the GS/DMA/GIF fields in the game's order (`func_003D85F0`, `func_003D8530`). (game3)
- Seventh difference, probably the compiler: the game often computes a compare into `$v0`/`$v1` and branches on it where 2.3 uses `$at` (`func_0033EB10`, `func_003D69D0`, `func_003D7C20`, `func_003D7810`). No spelling found. (game3)
- mwccgap's `asm void f() { nop ... }` stubs used to change the scheduling of the next C function (`func_002A8120`). Fixed in `tools/cc.py` (alchinfra1): C functions and data now come from a compile without the stubs. The build's check, not objdiff alone, is still the gate. (game1, alchinfra1)
- A field read as `lhu` but written whole with `sw -1` is a union (`s32 all; u16 index;`); a handle used as an index without `andi` is a `u32` local loaded from the `u16` (`u32 h = s->handle.index;`, `func_00370970`). (game4)
- A `return 0` block that sits after the last case body comes from `break` plus one `return 0` after the switch, not a `return 0` inside the case (`func_00370970`). Two success paths sharing one `return 1` block are an if/else with the `return 1` after it (`func_00370B50`). (game4)
- A deleting destructor's flags test (`dsll32`/`dsra32` 16, `blez`) matches with an `s32` parameter and `(s16)flags > 0` (`func_003706C0`, `func_00370EF0`). (game4)
- A local that is uninitialised on some switch paths takes the parameter register it replaces (`func_0036F660`'s `index`/`data` in `a1`/`a2`); write the locals plainly, without inventing initialisers. (game4)
- A parameter that the body never reads but that sits in `a1` when the callees get it is passed on to them (`func_00371100`'s `arg1`; its handle then lands in `a2`, as in the game). (game4)
- A boolean built with `li 1; movz` plus `andi 0xFF` is a `u8` local set by a ternary (`u8 has = p->type ? 1 : 0;`); `!= 0` gives `sltu` (`func_00373660`). (game4)
- A callee whose body appears inlined in later functions of its file but is called out of line from earlier ones was `inline` and defined after its first use (`func_00370A90`, `func_00370C90` in `game_36EB00`). 2.3 reproduces it, but emits the out-of-line copy with ELF binding 13, which the link rejects; until `tools/cc.py` rebinds it, the callers stay `NON_MATCHING`. The game has no `-inline auto`: 2.3 with it inlines the 77-instruction key readers that the game calls. (game4)
- Not reachable in 2.3: the game leaves a switch compare-tree's delay slot `nop` and places a `default: return` block after the case bodies; the 2.4 build does both (probe on `func_00371100`, `func_00371580`). Seven functions of `game_36EB00` miss on this (`docs/hard-functions.md`). (game4)
- A parameter the game copies to its saved register only after an early `return` (`paddub s1,a1` in the second block, the other parameters at entry) is a local cast from a parameter of another type: `void *target` ... `item = (UnkKeyItem *)target;` after the test. A same-type copy is propagated away and changes nothing; the locals' declaration order then numbers the registers (`func_003722A0`, `func_00372D30`). (game7)
- `if (f)` on a float compares `c.eq.s f, 0`; `f != 0.0f` (or `0.0f != f`) gives `c.eq.s 0, f` (`func_00372D30`). (game7)
- An argument loaded ahead of tests it doesn't take part in (`lhu a2,14(s4)` in a delay slot before the voice checks) marks an inlined call; repeated in two functions it is a module-local inline helper (`UnkVoice_SetUnkBE`). (game7)
- Globals that are really one struct: the game keeps their stores in source order and reloads one after an indexed store into a neighbour (`func_003D4D00`, `func_003D3A70`, `func_003D3290`); as separate `D_` externs 2.3 reorders and caches them. A struct view gives the game's code but objdiff then scores `D_X+off` against splat's `D_Y` as a miss, so these wait for the unit's data move. (game7)
- `r != 0 ? -2 : 1` gives the game's `li -2; li 1; movz`; `r == 0 ? 1 : -2` gives `movn` with the constants swapped (`func_003D3A90`). `if (a == 0 || b == 1) return 1; return 0;` gives the game's `beqz`/`bne` pair with `li v0,1` after it (`func_003D4DA0`). (game7)
- A float tested for non-zero: see `if (f)` above. 2.3 emits a jump table only with about 3/4 of the range labelled (16 labels over 0-20, not 15); the game's 21-entry table in `func_003D33C0` has 10 real cases. (game7)

## 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`. A shared tail is a `goto` in the original. Probe shapes in a ten-line file.
- `switch`: a few cases give a compare tree, ranges a range tree, dense cases a jump table; bodies come in source order.
- Inline helpers show as repeated blocks, fresh address loads of a global mid-function, or temps numbered as a helper's locals. Write a module-local helper only with that evidence.
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one body and apply it to every twin.
- Compiled-out debug code leaves traces: empty loops, unread buffers, empty calls.

### Game code, 2.3-991202-ra_sd
- The game is C++ but most functions keep `func_XXXXXXXX` names: declare them in an `extern "C" { }` block at the top of the unit; the definitions below inherit C linkage. Shared prototypes go in `include/game/*.h` with `__cplusplus` guards. (game1)
- A virtual call is `obj->vtbl[n]` with MWCC's 8-byte vtable header: the first virtual function is at 0x08, so offset 0x54 is the 20th. Declare the class with that many virtual functions (`UnkSystem`, `func_002A8E40`). (game1)
- Alchemy's inlined reference counting shows as `refCount--` on the word at 0x04 and a test of its low 23 bits (`dsll32 9; dsrl32 9`) before `func_0015F5D0`; the smart pointer's assignment is `func_002A8AA0`. A class with a destructor used as a local makes MWCC emit the destructor out of line too, so it needs dead-stripping (`func_00315B30`). (game1)
- `new`/`delete` of game classes appear as explicit calls (`func_0014F420` is operator new, a deleting destructor takes `(p, 1)`), written out with the `func_` names until the classes get real names (`func_00305A30`). Ruling pending. (game1)
- A struct returned by value comes back through a hidden pointer in `a0` and is copied field by field; `*out = func(...)` matches (`func_00377AD0`). (game1)
- Script step tables: `return table[D_0048FDA1]();` through a global array of handlers is a tail call `jr`, not a switch; a local array initialised from function names is copied from a template in data (`func_002C7AA0`). (game1)
- Alchemy smart pointers (`include/game/igRef.h`): with the reference count changed through static inline helpers taking the object, MWCC re-reads the pointer of a temporary whose address escaped and keeps a local's in a register, as the game does; a body that reads `_ptr` directly re-reads both. A class registration `igMetaObjectRef ref(register(...)); return ref;` gives the game's temporary, copy and `v0 = 0`; `return register(...);` elides the copy. (game2)
- A bool test the game materialises (`li v0, 1; movz v0, zero, v1; bnez v0`) is a boolean ternary: `!((m->_validity & 4) ? 1 : 0)` (the getClassMeta functions). (game2)
- 2.3 initialises a function-local static at run time with a guard byte, even with a constant initialiser: `static bool initialized = false;` is the game's module init (`lb guard; sb 0, value; sb 1, guard`). (game2)
- A smart-pointer assignment whose release comes before the call that makes the new object is written out (`if (p._ptr) release(p._ptr); p._ptr = f(arg);`): an `operator=` evaluates the call first (`func_00341A20`). (game2)
- Small data: 2.3 guards even a constant-initialised function-local static (`static bool initialized = false;` gives `lb` guard, `sb`, `lbu` flag); with `-sdatathreshold 1` both bytes are `$gp`-relative, as in module inits (`func_003D4F70`; the file's line in `config/cflags.txt`). (game3)
- Alchemy class registration (`arkRegister`, `func_003D5060`): `igMetaObjectRef meta = func_0015E830(...); return meta;` (v0 = 0). The register routine's temporary drops its reference re-reading the pointer, the local's destructor caches it: two smart-pointer classes (`igObjectRef`, `igRef<T>` in `game_3D4F40.c`), the same `igRef<T>` destructor as the adopted traversal in `func_003D5E40`. Their out-of-line destructors are dead-stripped. (game3)
- Lazy meta getters (`getClassMeta`) need `inline bool` with a ternary for the `movz`: `(meta->_validity & 4) ? true : false` (`func_003D5190`, the compid `3d54d0` miss). Mark the getter `inline` so `func_003D5E40` inlines it while its address still makes the out-of-line copy. (game3)
- Functions using a jump table, a string literal or a local-array template can't link while the unit's data is assembly; keep their exact C behind `NON_MATCHING`. (game1)

## 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code. Change a shared prototype only with the orchestrator, and re-check the dependents.
- Use the array shapes the code shows. A value used both as an integer and as a struct is a union.
- Alchemy's reflection strings give class and field names (457 classes, about 1,260 fields); asserts and file names in data give original identifiers.

## 7. Tools and workspace
- **Gates** (run after the build, from the repository root; a merge adds no `WARN` and no `HIT`). Baselines (gates2): every decompiled function is exact, so the function gates check none; data_check: 17 units, WARN 0. Run over all 154 decompiled functions as if non-exact (`--report` naming a missing file), behav HIT 0 and defuse WARN 0; equiv WARN 55, all zlib/libpng string and table references (our literal sections against the original's `D_` labels; see "Our local data" in `tools/README-gates.md`).
  - `tools/equiv_check.py`: compares each non-exact function's calls, data symbols, constants, memory accesses (offset, width, signedness), compares and branch polarity with the original's, ignoring registers and order. Read `WARN` lines; its blind spots are in `tools/README-gates.md`.
  - `tools/behav_check.py`: where each stored, compared, passed or returned value comes from (argument, constant, field, data, call result), evaluated on random inputs so equal expressions match. A `HIT` names the wrong field, argument or constant, or reversed compare operands. It catches swapped arguments and swapped stores that equiv_check passes as `OK`.
  - `tools/defuse_check.py`: for near-misses whose instructions match except for registers, checks every instruction reads the same definitions as the original's. A `WARN` there is never a register-allocation miss: the C computes something else (typically `a < b` written `b < a`, or two operands swapped).
  - `tools/data_check.py`: the zlib and libpng data sections (laid out as the build links them) against the original's bytes over the split's ranges. A `WARN` names the differing bytes by the original's label and our symbol, or a global placed in another order.
- **Known findings** (`config/gate_known.txt`): a gate prints a listed finding as `KNOWN` and does not fail on it; a changed C or finding fails again. A lane may propose an entry (the `[fp ...]` its gate printed, with the proof); the orchestrator accepts it at the merge. Format in `tools/README-gates.md`, "Known findings".
- **Diagnosis tools** live in `build/tools-shared/worker_tools/`, each with a README.
- **Workspace:** copy tool folders into a worktree; never junction or symlink them (removing the worktree deletes the target). Write scripts to files (no `python -` heredocs: they hang on stdin in worktrees), and write sources with `newline=""` (Windows writes CRLF otherwise). Don't name scripts like stdlib modules. Keep work paths short and without spaces.
- **Agents stuck on a function try shortcuts:** forking the compiler, register pins, toolchain changes, junk statements. They are refused. Instrumentation that doesn't change the output is fine.
