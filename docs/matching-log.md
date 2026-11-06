# Matching log

The full per-unit and per-lane lessons behind `docs/matching-notes.md`. Append only; one section per unit or lane (`## <unit or lane>, <date>`). The digest points here as "log: <name>".

## zlib1, 2026-11-06

Entries moved word for word from the digest by docs1.

- MWCC PS2 (3.0b38) `long` is 64 bits (`ld`/`sd`, `__umoddi3`); 32-bit fields need `int`. A library typedef on `long` that should be 32-bit points to a config change (libpng's `png_uint_32`). (zlib1)
- `-str readonly` moves string literals from `.data` to `.rodata`; zlib and libpng used it, which the image shows as strings beside const tables and jump tables. Check Alchemy's strings the same way. (zlib1)
- Double-precision arithmetic calls Metrowerks runtime names (`dpadd`, `dpmul`, `dpdiv`, `fptodp`, `dptofp`, `dptoul`, `dptoli`, `litodp`, `_d_utod`, `_dpfgt`...); they are named in `config/symbol_addrs.txt`. (zlib1)
- Imported library code: compile the official file whole; find the configuration from struct offsets (`png_struct`, `png_info`), missing functions and the string set, never by editing code. (zlib1)
- MWCC gives every function and every data object its own section, in source order (strings and jump tables after the function that uses them, before the next one). The original linker dead-stripped unreferenced ones; `tools/cc.py` does it for `src/zlib/` and `src/libpng/` from `config/symbol_addrs.txt`. (zlib1)
- Every data object lands at least 8-aligned in the image (4- and 5-byte objects take 8 bytes); objects of 16 bytes or more are 16-aligned. An object's data ends unpadded: the next unit's start shows the gap. (zlib1)

## alchinfra1, 2026-11-06

Entries moved word for word from the digest by docs1 (section 3, "Working in a big unit", and small data).

- Small data: the game region shows no `$gp` use (so probably `-sdatathreshold 0`). Every Alchemy file addresses its module-init flag through `$gp` (`.sbss` items of 1, 2 and 4 bytes, 4 apart), so none of the seven was built with threshold 0, yet its 4-byte `_Meta` pointers sit in `.bss`: each file's threshold is still open; it goes in `config/cflags.txt`. (alchinfra1)
An Alchemy unit's data (`.data`, `.rodata`, `.init`, `.ctor`, `.vtables`, `.sbss`, `.bss`) stays in assembly pieces until the whole unit is C; then the pieces are deleted and the C object supplies its sections (`docs/building.md` "C++ sections"). Until then, per function:
- No data of its own (arguments, struct fields, calls, other functions' addresses, `extern "C"` data under its `D_` name): replace the `INCLUDE_ASM` line with the C and link it. Tested on `func_00102980` (a tail call passing a function pointer): build byte-identical, objdiff 100%, counted as linked.
- Data of its own (a string or float literal, a switch table, a static or local static, an initialised table, a vtable, a static object; also a `D_` symbol that the C defines): C behind `#ifdef NON_MATCHING`, then `#else`, the `INCLUDE_ASM` line, `#endif`. Linked from C, the data lands in front of the unit's assembly piece and shifts everything after it (tested on `func_001050A0`: 0x20 bytes of `.data` at `0x3EC720`, build check failed). Behind `NON_MATCHING` it counts as matched one by one when the code and the data both match: the report compares relocations by name and `tools/cc.py` names the object's data after the original where the bytes agree (`func_001141C0` with its string: 100%; one character changed: 99.44%; one string changed inside a pointer table: the table keeps its own name and the operands differ).
- A vtable compares through its entries' names: a constructor scores 100% only when every virtual function in its vtable has its address in `config/symbol_addrs.txt` under the name the C uses.
- mwccgap's asm stubs no longer change the C functions' code: `tools/cc.py` takes the C functions from a compile without the stubs (`func_002A8120` links now). An out-of-line inline copy that the original does not have in the unit is dead-stripped (`func_00315B30`'s `__dt__6UnkRefFv`); one it does have needs its name in `config/symbol_addrs.txt`, or the link fails with "defined in discarded section". (alchinfra1)

More entries moved word for word from the digest by docs2.

- Data of its own (literal, switch table, static, table, vtable, a `D_` symbol the C defines): C behind `#ifdef NON_MATCHING`, `#else` the `INCLUDE_ASM` line, `#endif`; linked, its data would shift the unit's assembly piece. It counts as matched when code and data both match. Game units too. (log: alchinfra1, game1)

## game1, 2026-11-06

Entries moved word for word from the digest by docs1 (the `func_002A8120` stub entry is shared with alchinfra1).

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
- mwccgap's `asm void f() { nop ... }` stubs used to change the scheduling of the next C function (`func_002A8120`). Fixed in `tools/cc.py` (alchinfra1): C functions and data now come from a compile without the stubs. The build's check, not objdiff alone, is still the gate. (game1, alchinfra1)
- The game is C++ but most functions keep `func_XXXXXXXX` names: declare them in an `extern "C" { }` block at the top of the unit; the definitions below inherit C linkage. Shared prototypes go in `include/game/*.h` with `__cplusplus` guards. (game1)
- A virtual call is `obj->vtbl[n]` with MWCC's 8-byte vtable header: the first virtual function is at 0x08, so offset 0x54 is the 20th. Declare the class with that many virtual functions (`UnkSystem`, `func_002A8E40`). (game1)
- Alchemy's inlined reference counting shows as `refCount--` on the word at 0x04 and a test of its low 23 bits (`dsll32 9; dsrl32 9`) before `func_0015F5D0`; the smart pointer's assignment is `func_002A8AA0`. A class with a destructor used as a local makes MWCC emit the destructor out of line too, so it needs dead-stripping (`func_00315B30`). (game1)
- `new`/`delete` of game classes appear as explicit calls (`func_0014F420` is operator new, a deleting destructor takes `(p, 1)`), written out with the `func_` names until the classes get real names (`func_00305A30`). Ruling pending. (game1)
- A struct returned by value comes back through a hidden pointer in `a0` and is copied field by field; `*out = func(...)` matches (`func_00377AD0`). (game1)
- Script step tables: `return table[D_0048FDA1]();` through a global array of handlers is a tail call `jr`, not a switch; a local array initialised from function names is copied from a template in data (`func_002C7AA0`). (game1)
- Functions using a jump table, a string literal or a local-array template can't link while the unit's data is assembly; keep their exact C behind `NON_MATCHING`. (game1)

## game2, 2026-11-06

Entries moved word for word from the digest by docs1.

- Game module files: `game_340C20` reads two 1-byte `.sbss` statics through `$gp` but keeps 4-byte arrays in `.data` and 4-byte `_Meta` pointers in `.bss`, so its threshold is 1 to 3 (`-sdatathreshold 1` in `config/cflags.txt`); its class and field names sit in `.rodata`, so it also has `-str readonly`. Game data objects are 8 apart like Alchemy's (4-byte arrays at `0x416B50`-`0x416B70`): a game data move needs `tools/cc.py` to raise game sections' alignment, and an assembly piece that follows the C data must start at the padding (`data_416BB4`, `bss_503354`); an assembly `.sbss` piece after C small data loses its 4-alignment. (game2)
- A global passed to a call and kept in a local: `T *meta = G; int n = f(G);` loads `G` into `a0` once and copies it to `s0` (the game's order); `f(meta)` loads into `s0` first (`func_00340E20`, `func_00341920`). (game2)
- Inline depth: the game inlines a member's destructor four levels deep in its instance functions (`delete` of an `ss*` object: class, base, `igRef` member, release). 2.3 does that only with `-inline level=4` (a model of the Alchemy chain, `func_00340E90`, `func_00341640`); the rest of `game_340C20` stays exact with it. Not applied: it needs the base classes, and a ruling. (game2)
- Float to int: the game converts inline (`cvt.w.s`); 2.3 calls `fptosi` for every cast tried. The game also puts two `nop`s between `div` and `mfhi` (`func_002AF500`). Both are compiler differences. (game2)
- Alchemy smart pointers (`include/game/igRef.h`): with the reference count changed through static inline helpers taking the object, MWCC re-reads the pointer of a temporary whose address escaped and keeps a local's in a register, as the game does; a body that reads `_ptr` directly re-reads both. A class registration `igMetaObjectRef ref(register(...)); return ref;` gives the game's temporary, copy and `v0 = 0`; `return register(...);` elides the copy. (game2)
- A bool test the game materialises (`li v0, 1; movz v0, zero, v1; bnez v0`) is a boolean ternary: `!((m->_validity & 4) ? 1 : 0)` (the getClassMeta functions). (game2)
- 2.3 initialises a function-local static at run time with a guard byte, even with a constant initialiser: `static bool initialized = false;` is the game's module init (`lb guard; sb 0, value; sb 1, guard`). (game2)
- A smart-pointer assignment whose release comes before the call that makes the new object is written out (`if (p._ptr) release(p._ptr); p._ptr = f(arg);`): an `operator=` evaluates the call first (`func_00341A20`). (game2)

More entries moved word for word from the digest by docs2.

- Inline depth: the game inlines a member's destructor four levels deep, which 2.3 does only with `-inline level=4`. Not applied: needs the base classes and a ruling. (log: game2)
- A materialised bool test (`li v0, 1; movz; bnez`) is a boolean ternary; lazy `getClassMeta` getter (now `igMetaObject::isRegistered()`)s are `inline bool` with `? true : false`. (log: game2, game3)
- Small data is per file, in `config/cflags.txt`: most game code is `$gp`-free, but `game_340C20` (`func_00340C60`) and `func_003D4F70` read byte statics through `$gp` (`-sdatathreshold 1`); every Alchemy file reads its module-init flag through `$gp` yet keeps 4-byte `_Meta` pointers in `.bss`. (log: alchinfra1, game1, game2)

## game3, 2026-11-06

Entries moved word for word from the digest by docs1.

- A global read once into a local and passed to the first call loads into `a0` and copies to the saved register only when the call reads the global again: `meta = _Meta; base = f(_Meta);` (field re-read); `meta = _Meta; base = f(meta);` loads into `s0` first (`func_003D51E0`). (game3)
- An argument expression's type can reorder the argument registers: passing `func_00103AC0` as its real type cast to the parameter's function-pointer type sets `a1` first, the plain name `a0` first (`func_003D69D0`). (game3)
- 64-bit values split into two words: `lo = v & 0xFFFFFFFF` gives the game's `dsll32`/`dsrl32` before `sw`, `hi = v >> 32` the `dsrl32`/`dsll32`/`dsra32`; OR chains keep their order (`a | b | c` emits `a|b` first), so write the GS/DMA/GIF fields in the game's order (`func_003D85F0`, `func_003D8530`). (game3)
- Seventh difference, probably the compiler: the game often computes a compare into `$v0`/`$v1` and branches on it where 2.3 uses `$at` (`func_0033EB10`, `func_003D69D0`, `func_003D7C20`, `func_003D7810`). No spelling found. (game3)
- Small data: 2.3 guards even a constant-initialised function-local static (`static bool initialized = false;` gives `lb` guard, `sb`, `lbu` flag); with `-sdatathreshold 1` both bytes are `$gp`-relative, as in module inits (`func_003D4F70`; the file's line in `config/cflags.txt`). (game3)
- Alchemy class registration (`arkRegister`, `func_003D5060`): `igMetaObjectRef meta = func_0015E830(...); return meta;` (v0 = 0). The register routine's temporary drops its reference re-reading the pointer, the local's destructor caches it: two smart-pointer classes (`igObjectRef`, `igRef<T>` in `game_3D4F40.c`), the same `igRef<T>` destructor as the adopted traversal in `func_003D5E40`. Their out-of-line destructors are dead-stripped. (game3)
- Lazy meta getters (`getClassMeta`) need `inline bool` with a ternary for the `movz`: `(meta->_validity & 4) ? true : false` (`func_003D5190`, the compid `3d54d0` miss). Mark the getter `inline` so `func_003D5E40` inlines it while its address still makes the out-of-line copy. (game3)

## game4, 2026-11-06

Entries moved word for word from the digest by docs1.

- A field read as `lhu` but written whole with `sw -1` is a union (`s32 all; u16 index;`); a handle used as an index without `andi` is a `u32` local loaded from the `u16` (`u32 h = s->handle.index;`, `func_00370970`). (game4)
- A `return 0` block that sits after the last case body comes from `break` plus one `return 0` after the switch, not a `return 0` inside the case (`func_00370970`). Two success paths sharing one `return 1` block are an if/else with the `return 1` after it (`func_00370B50`). (game4)
- A deleting destructor's flags test (`dsll32`/`dsra32` 16, `blez`) matches with an `s32` parameter and `(s16)flags > 0` (`func_003706C0`, `func_00370EF0`). (game4)
- A local that is uninitialised on some switch paths takes the parameter register it replaces (`func_0036F660`'s `index`/`data` in `a1`/`a2`); write the locals plainly, without inventing initialisers. (game4)
- A parameter that the body never reads but that sits in `a1` when the callees get it is passed on to them (`func_00371100`'s `arg1`; its handle then lands in `a2`, as in the game). (game4)
- A boolean built with `li 1; movz` plus `andi 0xFF` is a `u8` local set by a ternary (`u8 has = p->type ? 1 : 0;`); `!= 0` gives `sltu` (`func_00373660`). (game4)
- A callee whose body appears inlined in later functions of its file but is called out of line from earlier ones was `inline` and defined after its first use (`func_00370A90`, `func_00370C90` in `game_36EB00`). 2.3 reproduces it, but emits the out-of-line copy with ELF binding 13, which the link rejects; until `tools/cc.py` rebinds it, the callers stay `NON_MATCHING`. The game has no `-inline auto`: 2.3 with it inlines the 77-instruction key readers that the game calls. (game4)
- Not reachable in 2.3: the game leaves a switch compare-tree's delay slot `nop` and places a `default: return` block after the case bodies; the 2.4 build does both (probe on `func_00371100`, `func_00371580`). Seven functions of `game_36EB00` miss on this (`docs/hard-functions.md`). (game4)

More entries moved word for word from the digest by docs2.

- Compiler differences with no spelling (`docs/compiler-id.md`, `docs/hard-functions.md`): inline `cvt.w.s` (2.3 calls `fptosi`) and two `nop`s before `mfhi` (game2); compares in `$v0`/`$v1` where 2.3 uses `$at` (game3); a switch compare tree's delay-slot `nop` and a `default: return` block after the cases, which 2.4 gives (game4). (log: game2, game3, game4)
- A callee inlined in later functions of its file but called from earlier ones was `inline` and defined after its first use. 2.3's out-of-line copy has ELF binding 13, which the link rejects, so callers stay `NON_MATCHING` until `tools/cc.py` rebinds it. The game has no `-inline auto`. (log: game4)

## game6, 2026-11-06

Entries moved word for word from the digest by docs1.

- `new T(args)` of a game class matches as `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`: the game tests `v0` and copies to the saved register in the delay slot; `obj = op_new(); if (obj) obj = ctor(obj)` copies first (`func_00343F60`, `func_00349090`). (game6)
- `s32 side = x == 0 ? 0 : 1;` gives the game's `li 0; li 1; movn`; `x ? 1 : 0` gives `movz` and `x != 0` gives `sltu` (`func_00342AD0`). (game6)
- A narrow field or global the game loads with `lb`/`lhu` (or compares with `slti`/`blez`) before a byte store or a small-constant test goes through an `s32` local: `s32 v = cursor->sindex; data = v + 8;`, `s32 n = D_004934D6; if (n < 6)` (`func_00343C40`, `func_00343DB0`, `func_00344530`, `func_00341E40`). (game6)
- A callee result or parameter the game masks again (`andi 0xFFFF` after `jal`, or before a compare) is an `s32` with a `(u16)` narrowing at the use: `(u16)func_003189D0(0x445, 2) == 2`, `(u16)id == 0x115` (`func_00343E00`, `func_003453C0`). (game6)
- `daddiu reg, zero, imm` for a small constant comes from a constant assigned to a `u8`/`u16` local in an if/else chain (2.3 does the same; a ternary gives `li`), as in the game's rank chain of `func_00349300`. (game6)
- Register numbering of saved locals in long straight-line builders (`func_00349090`, `func_00349C20`, `func_00349E60`) comes out reversed against the game's (the game gives the first-defined local the top `s` register); no declaration order changes it (24 orders tried). Probably the allocator's coloring order. (game6)

## gates2, 2026-11-06

Gate descriptions and baselines moved word for word from the digest (section 7) by docs1.

- **Gates** (run after the build, from the repository root; a merge adds no `WARN` and no `HIT`). Baselines (gates2): every decompiled function is exact, so the function gates check none; data_check: 17 units, WARN 0. Run over all 154 decompiled functions as if non-exact (`--report` naming a missing file), behav HIT 0 and defuse WARN 0; equiv WARN 55, all zlib/libpng string and table references (our literal sections against the original's `D_` labels; see "Our local data" in `tools/README-gates.md`).
  - `tools/equiv_check.py`: compares each non-exact function's calls, data symbols, constants, memory accesses (offset, width, signedness), compares and branch polarity with the original's, ignoring registers and order. Read `WARN` lines; its blind spots are in `tools/README-gates.md`.
  - `tools/behav_check.py`: where each stored, compared, passed or returned value comes from (argument, constant, field, data, call result), evaluated on random inputs so equal expressions match. A `HIT` names the wrong field, argument or constant, or reversed compare operands. It catches swapped arguments and swapped stores that equiv_check passes as `OK`.
  - `tools/defuse_check.py`: for near-misses whose instructions match except for registers, checks every instruction reads the same definitions as the original's. A `WARN` there is never a register-allocation miss: the C computes something else (typically `a < b` written `b < a`, or two operands swapped).
  - `tools/data_check.py`: the zlib and libpng data sections (laid out as the build links them) against the original's bytes over the split's ranges. A `WARN` names the differing bytes by the original's label and our symbol, or a global placed in another order.

More entries moved word for word from the digest by docs2.

- **Known findings** (`config/gate_known.txt`): a gate prints a listed finding as `KNOWN` and does not fail on it; a changed C or finding fails again. A lane may propose an entry (the `[fp ...]` its gate printed, with the proof); the orchestrator accepts it at the merge. Format in `tools/README-gates.md`, "Known findings".

## alch2, 2026-11-06
- `alchemy_18D5C0`: 41 of the 46 remaining functions written (40 exact; `init` 187 words, see hard-functions). The five left are the template members and the two typed lists' `instantiateVtable` (tool blocker, hard-functions).
- `getButton`: `((_buttonState >> button) & 1) == 0` gives `srav`; the original's `srlv` needs `unsigned int state = _buttonState;` first.
- `update`: `bool wasConnected = _connected; ... if (!wasConnected && manager)` folds the test into a branch; the original materialises `!_connected` (`sltu`, `xori`, `andi 0xFF`), which `bool connecting = !_connected;` gives.
- `getButtonPressure`: the byte is converted as `unsigned int` (`bltz` / halve-and-double path): `unsigned int pressure = _pressure[index]; return pressure / 255.0f;`; the fallback `getButton(button) ? 1.0 : 0.0` is a double converted by `dptofp`.
- The zero byte: scratch `RA(void *o, E e = E())` with `struct E {}` stores `sb zero` in the call's delay slot with `move a0,zero` before the `jal`, as the original; an empty local in the constructor body stores nothing. In `init` it takes the diff from 183 to 12 words, the rest being the temporary's stack slot (below the `mtapman.irx` result in the original), one `lui` scheduled around a `bnez`, and the slot-count loop's registers.
- `readPad`: a pointer `unsigned char *p = &pad->_pressure[i];` read twice (compare and store) gives the original's `s4` for it: 10 to 8 words.

More entries moved word for word from the digest by docs2.

- A bit test of an `unsigned short` field with `srlv` (not `srav`) reads the field into an `unsigned int` local first (`getButton`). A bool kept as a value (`sltu`, `xori 1`, `andi 0xFF`) is a `bool x = !field;` local (`update`). (log: alch2)
- A small `switch` of `return`s confirms the reversed compare chain: `case NONE: return 2; case ALL: return 8; default: return 5;` gives the original's ALL-first chain (`getMaxControllers`). (alch2)
- Every Alchemy call whose result initialises an `igRef` from a pointer stores a zero byte to a stack temporary in its delay slot; an empty-class default argument of the `igRef(T*)` constructor reproduces it exactly (scratch and `init`), pending a ruling. (log: alch2)
- Counted-string assignment is `igStringRef::operator=(const char*)`: create the pool `D_00470A60` on first use (`0x14D240(0x10)`, `0x14D040`), take a copy (`0x14D190`), release the old string, store (`close`, `setName`, `open`). Base-class calls to igObject's unnamed virtual functions are `extern "C"` calls (`func_0015EEB0(this)`) until those are named. (alch2)

## alch1, 2026-11-06

Entries moved word for word from the digest by docs2.

- Alchemy's own code (`alchemy_18D5C0`, alch1) is `-O4,s -inline level=4 -flag explicit_zero_data` (level 3 in alch1; 4 since unify1, see section 5), not zlib's `-O4,p`: under `,p` an inlined destructor ending a function leaves an extra `nop` and the epilogue restores `s0` before `v0 = 0`; `-inline level=3` inlines a member's destructor inside an inlined destructor chain (the default leaves `__dt__` calls); `explicit_zero_data` puts `static int x = 0;` in `.data` (the original's zero enum defaults) while uninitialised statics stay in `.bss`. Expect the other Alchemy files to share them; check per file. **Build evidence:** its jump-table switches subtract the case base with `addiu` (`getPressureIndex`, 0x18FE60), which 3.0b38 never emits (always `addi`); 3.0b50-030527 and 3.0b52-030722 emit `addiu` and, with the same flags, make all 100 functions written in the file exact except `readPad` (the same 10 register words); the 3.0.1 builds give 41. So Alchemy is 3.0b50 or 3.0b52, zlib and libpng 3.0b38 (alch1). Ruled 2026-11-06: Alchemy's region builds with 3.0b52 (`configure.py`); with every Alchemy C file built by b50 and by b52 the objects' code is identical, so nothing tells the two apart yet (unify1).
- Calibration (alch1, `alchemy_18D5C0`): 98 of the 100 functions written are exact (registration, getters, field setup, enum getters, `instantiateVtable`, event dispatchers, controller methods, `getMeta` copies); 64 link from C, 34 exact ones wait behind `NON_MATCHING` for the unit's data (strings, `.data` tables, `.bss` statics, jump tables, emitted vtables). The misses: `readPad` (10 words of register numbering) and `getPressureIndex` (one `addi` that 3.0b50/b52 emit as `addiu`, section 2; exact since the switch to 3.0b52, behind `NON_MATCHING` for its jump table, unify1).
- Register numbering of function-scope locals follows declaration order in reverse: the later-declared variable gets the lower `s` register (`readPad`: `int i; unsigned int pressure; unsigned short changed;` gives `changed` `s2`, `i` `s3`). (alch1)
- A small sparse `switch` compiles to a compare chain in reverse order of the case labels, bodies in source order: the original's 1, 3, 6, 4, 2 chain is `case 2: case 4: case 6: ... case 3: break; case 1: ...` (`readPad`). (alch1)
- Two copies of the same code block need not be one inline helper: in `readPad` the analog path computes the changed-button mask before `if (manager)`, the digital path inside it; writing both out matches, one helper cannot. (alch1)
- A field-setup function reuses one `igMetaField *field` for every field it touches; separate typed locals cost a saved register, and storing `2` straight into `((T *)f(...))->_num` four times makes MWCC keep the constant in `s2` (`arkRegisterFields__16igPsx2ControllerFv`). (alch1)
- `getClassMeta`'s registered test is `(_validity & 4) ? true : false` in an inline `bool`: the `sltu` before `bnez` comes from the ternary; `!= 0` and the plain `& 4` drop it. (alch1)
- igRef's destructor must not test `_ptr` and then use it directly (that loads `v1` and then `a0`); the original's one `lw a0` comes from caching it in a local (alch1) or, as now, from the static `release(igObject *)` helper (unify1, section 5). (alch1)
- A call whose first argument is the header's first word and whose second is the header (`func_0016BEE0(owner, header)`) keeps the header in `a1`: the counted-string release is a two-argument call. (alch1)
- Per class (alch1): `registerClass` (`j 0x15E780` with `arkRegister`), `arkRegister` (calls the module init, returns the register routine's igRef by value), `getClassMeta` (72 bytes, registers when needed), `getStaticMeta` (12 bytes, parent getter passed to the register routine), `arkRegisterFields`, `instantiateVtable`, `instantiateFromPool`; the static members are declared by `IG_DECLARE_META(name)` in `include/alchemy/igObject.h`. Static member functions mangle without `S` (`getClassMeta__8igWindowFv`). (alch1)
- A class returned by value goes through a hidden pointer in `a0` and the function returns `v0 = 0`; `igObjectRef list = f(...); return list;` gives the original's copy then destroy. (alch1)
- `instantiateVtable` is `T *o = new (NULL) T; void *vt = *(void **)((char *)o + D_00470908->_vTablePointerOffset); delete o; return vt;` with igObject's class `operator new(size_t, igMemoryPool *)`, `operator delete` and out-of-line constructor; counted members (`igRef<T>`, `igStringRef`) give the inlined destructor chain. (alch1)
- Vtables: MWCC emits a class's vtable where the first virtual function the class declares (an override counts) is defined, and in every object that needs it when the class declares none; `IG_DECLARE_META` declares `getMeta` first, so the vtables stay external until `getMeta` is defined, and the `getMeta` copies wait behind `NON_MATCHING` with the unit's `.vtables`. Other virtual functions link (the 16 event dispatchers). A header change does not rebuild the unit (no depfile): touch the `.c`. (alch1)
- Zeros after `getMeta` in a vtable are pure virtual slots (`igEventProducer` 0x54-0x5C, `igWindow` 0x60-0xA4, `igInterfaceManager` 0x60-0x9C, `igController` 0x60-0x8C); declare them `= 0` in the class that introduces them, with the same names in the subclasses. (alch1) `tools/alchemy_meta.py` now emits them (`vfuncXX() = 0`), bounded by the smallest slot count among the class's concrete descendants so that a vtable's alignment padding is not taken for slots, and starts every registered subclass with `IG_DECLARE_META(name)`; the headers were regenerated with the hand-edited ones kept, and the build stayed byte-identical. A run rewrites every header: use `--out DIR` and merge the hand edits. (unify1)
- A 4-byte class returned by value is copied with `lwc1`/`swc1` unless it has a copy constructor; `igResult` needs `igResult(const igResult&)` for the original's `lw`/`sw` (`setActuator`). (alch1)
- `if (p) { ...; return true; } return false;` and `if (!p) return false; ...; return true;` give different block orders; the original uses the first in `setVisualContext`. (alch1)

## unify1, 2026-11-06

Entries moved word for word from the digest by docs2.

- Alchemy smart pointers (now `include/alchemy/igObject.h`, unify1): with the reference count changed through static inline helpers taking the object, MWCC re-reads the pointer of a temporary whose address escaped and keeps a local's in a register, as the game does; a body that reads `_ptr` directly re-reads both. A class registration `igMetaObjectRef ref(register(...)); return ref;` gives the game's temporary, copy and `v0 = 0`; `return register(...);` elides the copy. (game2)
- One smart pointer for Alchemy and the game (`include/alchemy/igObject.h`): `igRef<T>` changes the count through static `addRef(igObject *)`/`release(igObject *)` helpers and its destructor is `if (_ptr) release(_ptr);`. Under 2.3 and 3.0b52 alike this re-reads the pointer of a temporary whose address escaped (the register routine's result in every registration function, game and Alchemy) and keeps a local's in a register (`arkRegister`'s copy, `func_003D5E40`). A destructor that caches `_ptr` in a local caches both (game3's second class was for that); one that uses `_ptr` directly re-reads both. `igObjectRef` is `igRef<igObject>`; registration functions return it (`func_0015E780` takes `igObjectRef (*)()`), and 2.3 does not elide `igObjectRef meta = func_0015E830(...)`, so the game's temporary and copy stay. The helper is one more inline level: Alchemy's `instantiateVtable` chain (delete, class destructor, member `igRef`, `release`) needs `-inline level=4`; level 3 leaves `release__...` out of line. That matches game2's finding that the game's copies of these chains inline four deep. (unify1)

## game5, 2026-11-06

Entries moved word for word from the digest by docs2.

- An early return on a clear bit takes the game's `bnez` over `b exit; v0 = 0` only as `if ((x & m) == 0) return 0;`; `!(x & m)` (and every if/ternary form tried) lets 2.3 branch to the exit with the value in the delay slot (`func_0032B5F0`). (game5)
- The other way round, a game `beqz` straight to the exit with the return value in its delay slot comes from nested `if`s, not an early-return chain (`func_00333090`); a separate `b`/`nop` block before a shared `return 1` is an `if/else` whose `else` returns (`func_00337140`). (game5)
- Address arguments as integers (`func_002B6000((u32)obj, (u32)&obj->end)`) also move the second argument's setup into the delay slot of an earlier branch, as in the game (`func_00331570`, `func_00331D80`); the callees take address ranges. (game5)
- `!busy` returned as `bool` gives the game's `sltu; xori` without an `andi 0xFF` (`func_0032E3D0`). Locals whose stack order is "result temp, then the others in reverse" are declared in that order: the returned struct first (`func_0032B480`). (game5)
- A computed sub-expression the game keeps (`index + 1` reused as `+ 3` base) needs the assignment in the test: `array->count < (count = index + 1)` (`func_0032E8A0`). (game5)
- Not reachable in 2.3 (new, game5): every class constructor of `game_32E630` keeps `this` in a stack slot and reloads it for each member access; a probe constructor in 2.3 keeps it in `$s0`. The game also stores an address-taken `s8` parameter with `sw` and reads it with `lb` (2.3: `sb` at slot + 3, `lbu`), `func_00331060`.
- Compiler-generated deleting destructors: the inline member destructors show as `addiu v0, this, off; beqz v0` before each reference's release, in reverse member order. An explicit `obj->ref.~igRef();` per member reproduces them exactly (`func_00332AD0`, `func_00334D60`); kept behind `NON_MATCHING` until a ruling. `igRef` needs a declared constructor in every struct that holds one (`UnkClip();`), or 2.3 refuses to build the implicit one. (game5)
- `igRef::operator=(const igRef &)` adds the new reference before releasing the old one (`include/alchemy/igObject.h`, game5); `return obj->ref;` of a by-value `igRef` is the game's copy getter (`func_00331110`). (game5)
- Float constants are written as the game's short decimals: its pi is `3.141592f` (0x40490FD8), with `0.785398f`, `1.570796f`, `2.356194f` (`func_0032DAA0`). (game5)

## game7, 2026-11-06

Entries moved word for word from the digest by docs2.

- A parameter the game copies to its saved register only after an early `return` (`paddub s1,a1` in the second block, the other parameters at entry) is a local cast from a parameter of another type: `void *target` ... `item = (UnkKeyItem *)target;` after the test. A same-type copy is propagated away and changes nothing; the locals' declaration order then numbers the registers (`func_003722A0`, `func_00372D30`). (game7)
- `if (f)` on a float compares `c.eq.s f, 0`; `f != 0.0f` (or `0.0f != f`) gives `c.eq.s 0, f` (`func_00372D30`). (game7)
- An argument loaded ahead of tests it doesn't take part in (`lhu a2,14(s4)` in a delay slot before the voice checks) marks an inlined call; repeated in two functions it is a module-local inline helper (`UnkVoice_SetUnkBE`). (game7)
- Globals that are really one struct: the game keeps their stores in source order and reloads one after an indexed store into a neighbour (`func_003D4D00`, `func_003D3A70`, `func_003D3290`); as separate `D_` externs 2.3 reorders and caches them. A struct view gives the game's code but objdiff then scores `D_X+off` against splat's `D_Y` as a miss, so these wait for the unit's data move. (game7)
- `r != 0 ? -2 : 1` gives the game's `li -2; li 1; movz`; `r == 0 ? 1 : -2` gives `movn` with the constants swapped (`func_003D3A90`). `if (a == 0 || b == 1) return 1; return 0;` gives the game's `beqz`/`bne` pair with `li v0,1` after it (`func_003D4DA0`). (game7)
- 2.3 emits a jump table only with about 3/4 of the range labelled (16 labels over 0-20, not 15); the game's 21-entry table in `func_003D33C0` has 10 real cases. (game7)
## game8, 2026-11-06
Unit `game_2AB7A0` (the stage, 63 functions) turned to C: 27 exact and linked (the unit has no data of its own, so none waits behind `NON_MATCHING`), 35 written as `NON_MATCHING`, one (`func_002AD130`) left in assembly.
- **Member-wise copies.** The game copies vectors and transforms with one `lwc1`/`swc1` pair per member, the source address in a register. In 2.3 that comes from element-wise assignments read through a pointer (`row = &matrix.row[1]; axis.v[0] = row->v[0]; ...`); a struct assignment gives a 13-word copy loop (`UnkTransform`) or four loads then four stores (`UnkVec4`). With the inline `UnkTransform_copy` helper `func_002AE8D0` became exact (87 words). `func_002AEFE0` copies a `UnkVec4` member-wise and then overwrites `v[1]`: the game stores both values, so the C has the overwritten store (flagged for a ruling: probably the original's inline copy followed by a member change).
- **Inline `bool` stored in a `u8`.** The clip test `(flags & 2) && !(flags & 0x20)` appears six times (`func_002AC3B0`, the five entry creators) as `andi 2; sltu; beqzl ... andi 0xFF; andi 0x20; sltu; xori 1; andi 0xFF; beqz`. Probes: an inline `bool` helper used straight in the `if` gives the same without the `andi 0xFF`; a ternary or `!= 0`/`== 0` forms give branches; only `u8 shown = helper(); if (shown)` gives the `andi`s.
- **Accessor return types.** `func_002AE540` and `func_002AE570` return a `u16` field with `lhu`; the caller (`func_002AE340`) passes the result on without `andi 0xFFFF`, so their declared return type is `s32` (a `u16` return makes 2.3 mask in the caller; equiv_check caught it as a wrong constant). `func_002AC000` masks its id parameter itself (`andi a1, a1, 0xFFFF`): an `s32` parameter narrowed at its two uses.
- **Out-of-line inline members.** The entry's member constructors and assignments (`func_002AD170`, `func_002AD180`, `func_002AD030`, `func_002AD0B0`) and `igAABox`'s constructor (`func_002AD130`) are called, not inlined, from the inlined entry constructor; `func_002AD030`/`func_002AD0B0` are `*ref = object; return ref;` with `igRef<T>::operator=(T *)` (exact), the constructors `ref->_ptr = NULL; return ref;`. By-value `igRef` returns (`func_002AD8E0`, `func_002AD910`, `func_002AE880`) are exact as plain `return array->owner;` functions.
- **The game unrolls loops.** `func_002AB8F0` clears its two 256-pointer tables in a loop unrolled by 8; `func_002AF270` stores -1 into eight slots with eight `sw` (exact when written out as eight statements; probably a loop the game's compiler unrolled fully: flagged for a ruling).
- **Low-half masks.** `func_002AF070`, `func_002AF0F0`, `func_002AF190`, `func_002AEA30` and `func_002AEBA0` take the low 16 bits of a packed pair with `ori v0, zero, 0xFFFF; and`. Every 32-bit spelling probed (`& 0xFFFF` on `s32`, `u32`, `long`; `(u16)`; `0xFFFFu`; `~0xFFFF0000`; `% 0x10000`; bitfields in a union or passed by value) gives `andi` in 2.3; only a 64-bit constant (`0xFFFFFFFF0000FFFFLL`) gives `li`/`and`.
- **31-bit owner ids.** The packed-clip creators (`func_002ADF00`, `func_002AE180`) build an owner id from bytes and truncate it with `dsll32 1; dsrl32 1` (low 31 bits); the C writes `& 0x7FFFFFFF`.

## game9, 2026-11-06

- A materialised bool chain repeated in many functions (`slt v1,i,0; xori; beqz` → `slt v1,i,count; beqz` → `slt; xori` on `ids[i]`, then one `beqz`) is a `bool` inline helper: `Board_isValid(board, i)` returning `i >= 0 && i < board->idCount && board->ids[i] >= 0`. A plain `if (a && b && c)` branches per test instead. Ten functions of `game_35A270` use it; `func_0035EB20` and `func_0035EBB0` are exact with it.
- The address order of an indexed global array tells an inline accessor from the plain expression: `D_004869B0->entries[id]` written out gives `addu v1, stage, idx*4`, while `func_0035E0B0`, `func_0035E540` and their siblings have `addu v1, idx*4, stage`, which `static inline UnkStageEntry *Stage_entry(s32 id) { return D_004869B0->entries[id]; }` reproduces (`func_0035E0B0` 3 words to exact). Functions with the stage-first order (`func_0035DFA0`, `func_00360D70`) index directly.
- A 4-byte byte struct (`UnkColor`) passed by value and copied into a member is copied field by field in the game (`lbu v1,108(sp); sb v1,80(a1)` per byte, straight from the parameter's stack slot); a struct assignment loads all four bytes through an address register first (`func_00361A70`: 25 words to 2).
- A null reference copied into a hidden return slot (`sw zero,0(s1); lw a0,0(s1); if (a0) addRef`) and no `v0`: `func_0035ED20`; `return UnkObjRef();` gives the store without the dead re-read and sets `v0`, a local `UnkObjRef result; return result;` keeps a stack copy. Neither is the game's.
- Some game `for` loops whose bound is re-read each iteration (`board->idCount`) are emitted the 2.3 way (`b` to one bottom test) and differ only in the loop compare's register (`$v1` against 2.3's `$at`); loops over the grid (`w * h` re-read) are tested before entry and at the bottom in the game.
- A 16-byte struct copied member by member (`lhu/sh`, `lbu/sb` per field, the padding byte skipped) is written-out member assignments: 2.3 copies a struct assignment in a loop of halfword pairs, padding included (`func_00361920`). A byte of bit fields copied whole is a one-byte bit-field struct member assigned as a unit.

## previous project (GC), 2026-11-06

*(GC)* entries moved from the digest by docs1. The `.rodata` order entry is dropped from the digest: zlib1 found that MWCC PS2 gives every function and data object its own section in source order (log: zlib1). The `.bss` entry stays in the digest marked as a conflict: its reverse definition order contradicts zlib1's source order for every data object, and nobody has checked `.bss` on PS2 yet.

- *(GC)* `.rodata` order: file-scope constant aggregates, local templates at parse time, literals in code order, the int-to-float constant after a function's other literals.
- *(GC)* `.bss`: uninitialised globals in reverse definition order; zero-initialised scalars first.

## twins1, 2026-11-06

The per-class twins of alch1's bodies, written by `tools/alchemy_twins.py` into `alchemy_1027D0`, `1169E0`, `1911B0`, `1C9820`, `1DDC30` and `238790` (the old cuts from `0x23DC20` have none). 2,180 functions exact: `registerClass` 437, `getClassMeta` 439, `getStaticMeta` 93, `instantiateFromPool` 187, `instantiateVtable` 170 link from C; `getMeta` 435 and `arkRegister` 419 wait behind `NON_MATCHING` (the vtable, the class-name string, the dependency table).

- Classification. `arkRegister`, `getClassMeta`, `instantiateVtable`, `arkRegisterFields`, `getMeta` come from `alchemy_meta.py`'s model; `getStaticMeta` is the parent getter a subclass passes to `0x15E830` (one per parent class, never the same address as a `getMeta`); `registerClass` is the three words `lui a0; j 0x15E780; addiu a0` with a known `arkRegister`; `instantiateFromPool` is a 52-byte function calling a `registerClass` and `0x15D620`. The module init each `arkRegister` calls is its first `jal`; `alchemy_1169E0`'s `arkRegister`s call about a dozen different ones (`0x116C40`, `0x117320`...), a sign that the unit is several files.
- Naming. Static members mangle without `S`; the C references need `_Meta__`/`__vt__` names for every class it touches. A `func_`/`D_` name another file spells out (in code, not comments: the generated headers' comments name every function) is left alone, and the C reaches it through an `extern "C"` declaration; a class whose `_Meta` the game names `D_...` is skipped whole.
- Exactness is measured on the objdiff base object, then the generator's `SKIP` keeps the misses as `INCLUDE_ASM`. A linked function that is not exact shifts everything after it: the link then fails with "small-data section exceeds 64KB" and truncated `GPREL16` relocations (the `.sbss` symbols are 0x6C0 lower than `_gp` can reach). After moving functions between C and `INCLUDE_ASM`, the split must be redone (`rm build/split.stamp; python configure.py`): splat writes a function the C defines to `asm/matchings/`, and the next build's `INCLUDE_ASM` line then finds no file.
- Headers (all marked `hand: twins1`). 40 concrete classes declare an override of a slot their base leaves pure but their own vtable fills (`igVisualContextAttrDefaultManager::vfunc58`); five headers gain `IG_DECLARE_META` (`igLibrary`, `igLibraryLoader`, `igCustomState`, `igLineWidthExt`, `igMetaObject`); `igMatrix44f` needs a constructor that calls `0x1D9A20` (identity; no return value, so it is not the constructor itself): with it seven more `instantiateVtable`s are exact, but `game_2AB7A0` and `game_36DCC0` declare `func_001D9A20` with their own matrix type and include the Alchemy headers, so it is left out; counted members from the code (the constructors' zero stores, the destructors' releases: `igRef<T>` for an object reference, `igStringRef` for a string, including `igNamedObject::_name` and `igMetaField::_fieldName`); 17 out-of-line constructors (the meta-field classes, `igMetaField`, `igMetaObject`, `__internalObjectList`, `igVisualContext`, `igEnvironmentMapShader2`), named `__ct__...` at the address the factory calls. Each constructor's owner is the class whose vtable it stores last, not the class whose factory calls it (`0x120B90` is `igMetaField`'s, called by `igLongMetaField`'s factory).
- The core classes' `getClassMeta` (the meta-field types, `igMetaObject`, `igMemoryPool`, `__internalObjectList`) is a 12-byte `return _Meta;`: the ark core registers them at start-up.
- `arkRegister`s with a setup function pass it as `func_XXXXXXXX` through `extern "C"` (29); those with an instance function are not written (the shared prototype types it `void*`).
- Misses (`docs/hard-functions.md`, twins1 rows): 131 `instantiateVtable`s of classes with an unregistered (template) base, 48 whose member destructors the original calls out of line, 35 with other member differences, 17 `arkRegister`s, 7 that need the `igMatrix44f` constructor, and about 33 functions whose `func_` names other files use (main's `game_2AB7A0` and `game_32E630` added ten `instantiateFromPool`s and three `_Meta`s, so those classes stay `INCLUDE_ASM`).
