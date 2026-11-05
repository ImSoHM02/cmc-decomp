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
- MWCC PS2 (3.0b38) `long` is 64 bits; 32-bit fields need `int`. A library `long` typedef that should be 32-bit means a config change (`png_uint_32`). (log: zlib1)
- `-str readonly` puts string literals in `.rodata` beside const and jump tables (zlib, libpng, `game_340C20`); check each file's strings. (log: zlib1, game2)
- Double-precision arithmetic calls Metrowerks runtime routines (`dpadd`, `dpmul`, `fptodp`...), named in `config/symbol_addrs.txt`. (log: zlib1)
- Alchemy's own code (`alchemy_18D5C0`, alch1) is `-O4,s -inline level=4 -flag explicit_zero_data` (level 3 in alch1; 4 since unify1, see section 5), not zlib's `-O4,p`: under `,p` an inlined destructor ending a function leaves an extra `nop` and the epilogue restores `s0` before `v0 = 0`; `-inline level=3` inlines a member's destructor inside an inlined destructor chain (the default leaves `__dt__` calls); `explicit_zero_data` puts `static int x = 0;` in `.data` (the original's zero enum defaults) while uninitialised statics stay in `.bss`. Expect the other Alchemy files to share them; check per file. **Build evidence:** its jump-table switches subtract the case base with `addiu` (`getPressureIndex`, 0x18FE60), which 3.0b38 never emits (always `addi`); 3.0b50-030527 and 3.0b52-030722 emit `addiu` and, with the same flags, make all 100 functions written in the file exact except `readPad` (the same 10 register words); the 3.0.1 builds give 41. So Alchemy is 3.0b50 or 3.0b52, zlib and libpng 3.0b38 (alch1). Ruled 2026-11-06: Alchemy's region builds with 3.0b52 (`configure.py`); with every Alchemy C file built by b50 and by b52 the objects' code is identical, so nothing tells the two apart yet (unify1).
- Imported library code: compile the official file whole; find its configuration from struct offsets, missing functions and the string set, never by editing code. (log: zlib1)

## 3. Data and pool layout
- *(GC)* Definition position decides addressing: three or more objects of one section defined earlier in the unit share one base anchor; others use their own symbol.
- *(GC)* `.bss`: uninitialised globals in reverse definition order; zero-initialised scalars first. (conflict: see log)
- Literals are the nearest float, not always the short decimal.
- One short `.rodata` shifts every later displacement and leaves everything at 99.9%: check the section sizes first.
- A stripped earlier function changes its unit's pools and codegen; a stand-in for its literals is a listed fakematch only.
- MWCC gives every function and data object its own section, in source order (strings and jump tables after their function). The original linker dead-stripped unreferenced ones; `tools/cc.py` does it from `config/symbol_addrs.txt`. (log: zlib1)
- Every data object is at least 8-aligned (16 for 16 bytes or more) and ends unpadded; the next unit's start shows the gap. Game data too. (log: zlib1, game2)
- C units' `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its image position, since the image has one merged section. (zlib1)
- Small data is per file, in `config/cflags.txt`: most game code is `$gp`-free, but `game_340C20` (`func_00340C60`) and `func_003D4F70` read byte statics through `$gp` (`-sdatathreshold 1`); every Alchemy file reads its module-init flag through `$gp` yet keeps 4-byte `_Meta` pointers in `.bss`. (log: alchinfra1, game1, game2)
- Moving game data to C needs `tools/cc.py` to raise the sections' alignment; an assembly piece after C data starts at the padding, and an assembly `.sbss` piece after C small data loses its 4-alignment. (log: game2)
- Small data: the game region shows no `$gp` use (so probably `-sdatathreshold 0`). Every Alchemy file addresses its module-init flag through `$gp` (`.sbss` items of 1, 2 and 4 bytes, 4 apart), so none of the seven was built with threshold 0, yet its 4-byte `_Meta` pointers sit in `.bss`: each file's threshold is still open; it goes in `config/cflags.txt`. (alchinfra1)

### Working in a big unit (every Alchemy lane; alchinfra1)
A unit's data stays in assembly pieces until the whole unit is C; then the pieces are deleted and the C object supplies its sections (`docs/building.md` "C++ sections"). Until then, per function (log: alchinfra1):
- No data of its own: replace the `INCLUDE_ASM` line with the C and link it.
- Data of its own (literal, switch table, static, table, vtable, a `D_` symbol the C defines): C behind `#ifdef NON_MATCHING`, `#else` the `INCLUDE_ASM` line, `#endif`; linked, its data would shift the unit's assembly piece. It counts as matched when code and data both match. Game units too. (log: alchinfra1, game1)
- A vtable compares through its entries' names: a constructor scores 100% only when every virtual function in its vtable is in `config/symbol_addrs.txt` under the C's name.
- mwccgap's asm stubs no longer change the C functions' code (`tools/cc.py`); the build's check, not objdiff alone, is the gate. An out-of-line inline copy the original lacks is dead-stripped; one it has needs its name in `config/symbol_addrs.txt`. (log: alchinfra1, game1)
- When the last `INCLUDE_ASM` of a unit is gone, one lane moves the unit's data: drop `NON_MATCHING`, delete the assembly data pieces in the yaml, and get the build's OK line. Static initialisers and the module-init function belong to that step.

## 4. Register allocation and scheduling
- Dump the compiler's internals for register puzzles. For MWCC PS2 the base is `Raikaru/mwccps2-debugger` (frontend IR, backend passes, allocator priorities, scheduler decisions); a profile for our build is a Phase 1 tool.
- Dimensions that move registers: declaration order; declaration point and initialiser; block or function scope; reusing a variable or a fresh local; expression or named local; field re-read or cached; loop form; counter or derived index; operand order of commutative operations; store order in a run; callee prototypes; local types.
- *(GC)* `int` copies are propagated and `long` copies kept; constant CSE targets only temporaries; the scheduler breaks ties by opcode class; blocks are cut after 100 instructions; code leaves conditional blocks only in loops of at most 25 instructions.
- An apparent unused stack slot is the unused end of a real object. Map every original stack offset to an object before touching registers. Never-read stores are array elements or struct temps.
- *(GC)* Address-taken locals sorted ascending by size class, in reverse declaration order within a class. Check the PS2 rule before relying on it.

### Game code, 2.3-991202-ra_sd
- Calibration: 105 of 114 game functions exact; the misses were loops and multiply-add (known compiler differences) and register ties in straight-line code. (log: game1)
- Compiler differences with no spelling (`docs/compiler-id.md`, `docs/hard-functions.md`): inline `cvt.w.s` (2.3 calls `fptosi`) and two `nop`s before `mfhi` (game2); compares in `$v0`/`$v1` where 2.3 uses `$at` (game3); a switch compare tree's delay-slot `nop` and a `default: return` block after the cases, which 2.4 gives (game4). (log: game2, game3, game4)
- Saved-register numbering comes out reversed in long straight-line builders; no declaration order fixes it (24 tried). Probably the allocator's coloring order. (log: game6)
- An argument's type can reorder argument registers: addresses passed as integers (`(u32)&o->a`) compute the offset first; a function name cast to the parameter's pointer type sets `a1` first. (log: game1, game3)
- An indexed load from a `void *` member is `((T **)list->data)[i]` (base `v1`, index `v0`); Alchemy lists keep `void *`. (log: game1)
- A byte read-modify-write with a table mask takes an `s32` local for the mask. (log: game1)
- An array element through a struct pointer takes a local element pointer first: `T *rec = &D->records[i];`. (log: game1)
- A loaded value used twice keeps its register only as a local: `e = table[i]; ref->entry = e; ref->record = e->record;`. (log: game1)
- A lookup returning the table value or the argument is two `return`s with an `int` argument. (log: game1)
- A value stored and passed on in one register is an assignment in the argument: `f(x, holder->callback = g)`. (log: game1)
- A constant in `a3` before a virtual call is a fourth argument. (log: game1)
- Chained stores `a = b = x` store `b` first: match the game's store order with the chain order. (log: game1)
- `x ? p->count : 0` or two `return`s give `beqzl`; a local set in an `if` gives `beqz`. (log: game1)
- A global kept in a local and passed to the first call: `meta = G; f(G);` loads into `a0` and copies to `s0`, as the game does; `f(meta)` loads into `s0` first. (log: game2, game3)
- Inline depth: the game inlines a member's destructor four levels deep, which 2.3 does only with `-inline level=4`. Not applied: needs the base classes and a ruling. (log: game2)
- 64-bit values split into words: `lo = v & 0xFFFFFFFF`, `hi = v >> 32`; OR chains keep their order, so write GS/DMA/GIF fields in the game's order. (log: game3)
- A field read with `lhu` but written whole with `sw -1` is a union; a handle used as an index without `andi` is a `u32` local. (log: game4)
- Deleting destructor flags test (`dsll32`/`dsra32` 16, `blez`): `s32` parameter, `(s16)flags > 0`. (log: game4)
- A local uninitialised on some switch paths takes the parameter register it replaces; don't invent initialisers. An unread parameter sitting in `a1` is passed on to the callees. (log: game4)
- Booleans: `u8 has = p->type ? 1 : 0;` gives `li 1; movz` plus `andi 0xFF`; `x == 0 ? 0 : 1` gives `li 0; li 1; movn`; `x != 0` gives `sltu`. (log: game4, game6)
- `new T(args)`: `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`. (log: game6)
- A narrow field or global loaded with `lb`/`lhu` before a byte store or small-constant test goes through an `s32` local. (log: game6)
- A callee result or parameter masked again (`andi 0xFFFF`) is an `s32` narrowed at the use: `(u16)id == 0x115`. (log: game6)
- `daddiu reg, zero, imm` for a small constant is a constant assigned to a `u8`/`u16` local in an if/else chain; a ternary gives `li`. (log: game6)
- An early return on a clear bit takes the game's `bnez` over `b exit; v0 = 0` only as `if ((x & m) == 0) return 0;`; `!(x & m)` (and every if/ternary form tried) lets 2.3 branch to the exit with the value in the delay slot (`func_0032B5F0`). (game5)
- The other way round, a game `beqz` straight to the exit with the return value in its delay slot comes from nested `if`s, not an early-return chain (`func_00333090`); a separate `b`/`nop` block before a shared `return 1` is an `if/else` whose `else` returns (`func_00337140`). (game5)
- Address arguments as integers (`func_002B6000((u32)obj, (u32)&obj->end)`) also move the second argument's setup into the delay slot of an earlier branch, as in the game (`func_00331570`, `func_00331D80`); the callees take address ranges. (game5)
- `!busy` returned as `bool` gives the game's `sltu; xori` without an `andi 0xFF` (`func_0032E3D0`). Locals whose stack order is "result temp, then the others in reverse" are declared in that order: the returned struct first (`func_0032B480`). (game5)
- A computed sub-expression the game keeps (`index + 1` reused as `+ 3` base) needs the assignment in the test: `array->count < (count = index + 1)` (`func_0032E8A0`). (game5)
- Not reachable in 2.3 (new, game5): every class constructor of `game_32E630` keeps `this` in a stack slot and reloads it for each member access; a probe constructor in 2.3 keeps it in `$s0`. The game also stores an address-taken `s8` parameter with `sw` and reads it with `lb` (2.3: `sb` at slot + 3, `lbu`), `func_00331060`.

### Alchemy, 3.0b52
- Calibration (alch1, `alchemy_18D5C0`): 98 of the 100 functions written are exact (registration, getters, field setup, enum getters, `instantiateVtable`, event dispatchers, controller methods, `getMeta` copies); 64 link from C, 34 exact ones wait behind `NON_MATCHING` for the unit's data (strings, `.data` tables, `.bss` statics, jump tables, emitted vtables). The misses: `readPad` (10 words of register numbering) and `getPressureIndex` (one `addi` that 3.0b50/b52 emit as `addiu`, section 2; exact since the switch to 3.0b52, behind `NON_MATCHING` for its jump table, unify1).
- Register numbering of function-scope locals follows declaration order in reverse: the later-declared variable gets the lower `s` register (`readPad`: `int i; unsigned int pressure; unsigned short changed;` gives `changed` `s2`, `i` `s3`). (alch1)
- A small sparse `switch` compiles to a compare chain in reverse order of the case labels, bodies in source order: the original's 1, 3, 6, 4, 2 chain is `case 2: case 4: case 6: ... case 3: break; case 1: ...` (`readPad`). (alch1)
- Two copies of the same code block need not be one inline helper: in `readPad` the analog path computes the changed-button mask before `if (manager)`, the digital path inside it; writing both out matches, one helper cannot. (alch1)
- A field-setup function reuses one `igMetaField *field` for every field it touches; separate typed locals cost a saved register, and storing `2` straight into `((T *)f(...))->_num` four times makes MWCC keep the constant in `s2` (`arkRegisterFields__16igPsx2ControllerFv`). (alch1)
- `getClassMeta`'s registered test is `(_validity & 4) ? true : false` in an inline `bool`: the `sltu` before `bnez` comes from the ternary; `!= 0` and the plain `& 4` drop it. (alch1)
- igRef's destructor must not test `_ptr` and then use it directly (that loads `v1` and then `a0`); the original's one `lw a0` comes from caching it in a local (alch1) or, as now, from the static `release(igObject *)` helper (unify1, section 5). (alch1)
- A call whose first argument is the header's first word and whose second is the header (`func_0016BEE0(owner, header)`) keeps the header in `a1`: the counted-string release is a two-argument call. (alch1)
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
- 2.3 emits a jump table only with about 3/4 of the range labelled (16 labels over 0-20, not 15); the game's 21-entry table in `func_003D33C0` has 10 real cases. (game7)
- A bit test of an `unsigned short` field with `srlv` (not `srav`) reads the field into an `unsigned int` local first (`getButton`). A bool kept as a value (`sltu`, `xori 1`, `andi 0xFF`) is a `bool x = !field;` local (`update`). (log: alch2)
- A small `switch` of `return`s confirms the reversed compare chain: `case NONE: return 2; case ALL: return 8; default: return 5;` gives the original's ALL-first chain (`getMaxControllers`). (alch2)
- Every Alchemy call whose result initialises an `igRef` from a pointer stores a zero byte to a stack temporary in its delay slot; an empty-class default argument of the `igRef(T*)` constructor reproduces it exactly (scratch and `init`), pending a ruling. (log: alch2)

## 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`. A shared tail is a `goto` in the original. Probe shapes in a ten-line file.
- `switch`: a few cases give a compare tree, ranges a range tree, dense cases a jump table; bodies come in source order.
- Inline helpers show as repeated blocks, fresh address loads of a global mid-function, or temps numbered as a helper's locals. Write a module-local helper only with that evidence.
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one body and apply it to every twin.
- Compiled-out debug code leaves traces: empty loops, unread buffers, empty calls.

### Game code, 2.3-991202-ra_sd
- Keep `func_XXXXXXXX` names in an `extern "C" { }` block at the top of the unit; shared prototypes go in `include/game/*.h` with `__cplusplus` guards. (log: game1)
- A virtual call is `obj->vtbl[n]` with an 8-byte vtable header (first virtual at 0x08); declare the class with that many virtual functions. (log: game1)
- Alchemy's inlined reference counting: `refCount--` on the word at 0x04 and a low-23-bit test before `func_0015F5D0`. A class with a destructor used as a local gets an out-of-line destructor to dead-strip. (log: game1)
- Alchemy smart pointers (now `include/alchemy/igObject.h`, unify1): with the reference count changed through static inline helpers taking the object, MWCC re-reads the pointer of a temporary whose address escaped and keeps a local's in a register, as the game does; a body that reads `_ptr` directly re-reads both. A class registration `igMetaObjectRef ref(register(...)); return ref;` gives the game's temporary, copy and `v0 = 0`; `return register(...);` elides the copy. (game2)
- A smart-pointer assignment whose release comes before the call making the new object is written out; `operator=` evaluates the call first. (log: game2)
- `new`/`delete` of game classes are explicit calls with `func_` names (`func_0014F420` is operator new; a deleting destructor takes `(p, 1)`). Ruling pending. (log: game1)
- A struct returned by value: `*out = func(...)`. (log: game1)
- Script step tables: `return table[i]();` is a tail call; a local array of function names is copied from a data template. (log: game1)
- A materialised bool test (`li v0, 1; movz; bnez`) is a boolean ternary; lazy `getClassMeta` getter (now `igMetaObject::isRegistered()`)s are `inline bool` with `? true : false`. (log: game2, game3)
- 2.3 guards every function-local static at run time with a guard byte, even a constant-initialised one; that is the game's module init, and with `-sdatathreshold 1` both bytes are `$gp`-relative. (log: game2, game3)
- A callee inlined in later functions of its file but called from earlier ones was `inline` and defined after its first use. 2.3's out-of-line copy has ELF binding 13, which the link rejects, so callers stay `NON_MATCHING` until `tools/cc.py` rebinds it. The game has no `-inline auto`. (log: game4)
- A `return 0` block after the last case is `break` plus one `return 0` after the switch; two success paths sharing a `return 1` are an if/else with the `return 1` after it. (log: game4)
- Compiler-generated deleting destructors: the inline member destructors show as `addiu v0, this, off; beqz v0` before each reference's release, in reverse member order. An explicit `obj->ref.~igRef();` per member reproduces them exactly (`func_00332AD0`, `func_00334D60`); kept behind `NON_MATCHING` until a ruling. `igRef` needs a declared constructor in every struct that holds one (`UnkClip();`), or 2.3 refuses to build the implicit one. (game5)
- `igRef::operator=(const igRef &)` adds the new reference before releasing the old one (`include/alchemy/igObject.h`, game5); `return obj->ref;` of a by-value `igRef` is the game's copy getter (`func_00331110`). (game5)
- Float constants are written as the game's short decimals: its pi is `3.141592f` (0x40490FD8), with `0.785398f`, `1.570796f`, `2.356194f` (`func_0032DAA0`). (game5)

### Alchemy, 3.0b52
- Per class (alch1): `registerClass` (`j 0x15E780` with `arkRegister`), `arkRegister` (calls the module init, returns the register routine's igRef by value), `getClassMeta` (72 bytes, registers when needed), `getStaticMeta` (12 bytes, parent getter passed to the register routine), `arkRegisterFields`, `instantiateVtable`, `instantiateFromPool`; the static members are declared by `IG_DECLARE_META(name)` in `include/alchemy/igObject.h`. Static member functions mangle without `S` (`getClassMeta__8igWindowFv`). (alch1)
- A class returned by value goes through a hidden pointer in `a0` and the function returns `v0 = 0`; `igObjectRef list = f(...); return list;` gives the original's copy then destroy. (alch1)
- `instantiateVtable` is `T *o = new (NULL) T; void *vt = *(void **)((char *)o + D_00470908->_vTablePointerOffset); delete o; return vt;` with igObject's class `operator new(size_t, igMemoryPool *)`, `operator delete` and out-of-line constructor; counted members (`igRef<T>`, `igStringRef`) give the inlined destructor chain. (alch1)
- Vtables: MWCC emits a class's vtable where the first virtual function the class declares (an override counts) is defined, and in every object that needs it when the class declares none; `IG_DECLARE_META` declares `getMeta` first, so the vtables stay external until `getMeta` is defined, and the `getMeta` copies wait behind `NON_MATCHING` with the unit's `.vtables`. Other virtual functions link (the 16 event dispatchers). A header change does not rebuild the unit (no depfile): touch the `.c`. (alch1)
- Zeros after `getMeta` in a vtable are pure virtual slots (`igEventProducer` 0x54-0x5C, `igWindow` 0x60-0xA4, `igInterfaceManager` 0x60-0x9C, `igController` 0x60-0x8C); declare them `= 0` in the class that introduces them, with the same names in the subclasses. (alch1) `tools/alchemy_meta.py` now emits them (`vfuncXX() = 0`), bounded by the smallest slot count among the class's concrete descendants so that a vtable's alignment padding is not taken for slots, and starts every registered subclass with `IG_DECLARE_META(name)`; the headers were regenerated with the hand-edited ones kept, and the build stayed byte-identical. A run rewrites every header: use `--out DIR` and merge the hand edits. (unify1)
- A 4-byte class returned by value is copied with `lwc1`/`swc1` unless it has a copy constructor; `igResult` needs `igResult(const igResult&)` for the original's `lw`/`sw` (`setActuator`). (alch1)
- `if (p) { ...; return true; } return false;` and `if (!p) return false; ...; return true;` give different block orders; the original uses the first in `setVisualContext`. (alch1)
- One smart pointer for Alchemy and the game (`include/alchemy/igObject.h`): `igRef<T>` changes the count through static `addRef(igObject *)`/`release(igObject *)` helpers and its destructor is `if (_ptr) release(_ptr);`. Under 2.3 and 3.0b52 alike this re-reads the pointer of a temporary whose address escaped (the register routine's result in every registration function, game and Alchemy) and keeps a local's in a register (`arkRegister`'s copy, `func_003D5E40`). A destructor that caches `_ptr` in a local caches both (game3's second class was for that); one that uses `_ptr` directly re-reads both. `igObjectRef` is `igRef<igObject>`; registration functions return it (`func_0015E780` takes `igObjectRef (*)()`), and 2.3 does not elide `igObjectRef meta = func_0015E830(...)`, so the game's temporary and copy stay. The helper is one more inline level: Alchemy's `instantiateVtable` chain (delete, class destructor, member `igRef`, `release`) needs `-inline level=4`; level 3 leaves `release__...` out of line. That matches game2's finding that the game's copies of these chains inline four deep. (unify1)
- Counted-string assignment is `igStringRef::operator=(const char*)`: create the pool `D_00470A60` on first use (`0x14D240(0x10)`, `0x14D040`), take a copy (`0x14D190`), release the old string, store (`close`, `setName`, `open`). Base-class calls to igObject's unnamed virtual functions are `extern "C"` calls (`func_0015EEB0(this)`) until those are named. (alch2)

## 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code. Change a shared prototype only with the orchestrator, and re-check the dependents.
- Use the array shapes the code shows. A value used both as an integer and as a struct is a union.
- Alchemy's reflection strings give class and field names (457 classes, about 1,260 fields); asserts and file names in data give original identifiers.

## 7. Tools and workspace
- **Gates** (run after the build, from the repository root; a merge adds no `WARN` and no `HIT`; baselines in log: gates2):
  - `tools/equiv_check.py`: calls, data symbols, constants, memory accesses, compares and branch polarity against the original, ignoring registers and order. Blind spots in `tools/README-gates.md`.
  - `tools/behav_check.py`: where each stored, compared, passed or returned value comes from, on random inputs. A `HIT` is a wrong field, argument or constant, or swapped operands, arguments or stores.
  - `tools/defuse_check.py`: for register-only near-misses, checks each instruction reads the original's definitions. A `WARN` is never a register miss: the C computes something else.
  - `tools/data_check.py`: zlib and libpng data sections against the original's bytes; a `WARN` names the differing bytes or a global out of order.
- **Known findings** (`config/gate_known.txt`): a gate prints a listed finding as `KNOWN` and does not fail on it; a changed C or finding fails again. A lane may propose an entry (the `[fp ...]` its gate printed, with the proof); the orchestrator accepts it at the merge. Format in `tools/README-gates.md`, "Known findings".
- **Diagnosis tools** live in `build/tools-shared/worker_tools/`, each with a README.
- **Workspace:** copy tool folders into a worktree; never junction or symlink them (removing the worktree deletes the target). Write scripts to files (no `python -` heredocs: they hang on stdin in worktrees), and write sources with `newline=""` (Windows writes CRLF otherwise). Don't name scripts like stdlib modules. Keep work paths short and without spaces.
- **Agents stuck on a function try shortcuts:** forking the compiler, register pins, toolchain changes, junk statements. They are refused. Instrumentation that doesn't change the output is fine.
