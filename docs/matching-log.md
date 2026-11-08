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
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - MWCC PS2 (3.0b38) `long` is 64 bits; 32-bit fields need `int`. A library `long` typedef that should be 32-bit means a config change (`png_uint_32`). (log: zlib1)
  - `-str readonly` puts string literals in `.rodata` beside const and jump tables (zlib, libpng, `game_340C20`); check each file's strings. (log: zlib1, game2)
  - Double-precision arithmetic calls Metrowerks runtime routines (`dpadd`, `dpmul`, `fptodp`...), named in `config/symbol_addrs.txt`. (log: zlib1)
  - Imported library code: compile the official file whole; find its configuration from struct offsets, missing functions and the string set, never by editing code. (log: zlib1)
  - MWCC gives every function and data object its own section, in source order (strings and jump tables after their function). The original linker dead-stripped unreferenced ones; `tools/cc.py` does it from `config/symbol_addrs.txt`. (log: zlib1)
  - Every data object is at least 8-aligned (16 for 16 bytes or more) and ends unpadded; the next unit's start shows the gap. Game data too. (log: zlib1, game2)
  - C units' `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its image position, since the image has one merged section. (zlib1)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Double arithmetic calls Metrowerks routines (`dpadd`, `dpmul`, `fptodp`...), named in `config/symbol_addrs.txt`. (log: zlib1)
  - Library code: compile the official file whole; its configuration comes from struct offsets, missing functions and strings, never code edits. (log: zlib1)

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
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Small data is per file (`config/cflags.txt`): most game code is `$gp`-free, but `game_340C20` and `func_003D4F70` read byte statics through `$gp` (`-sdatathreshold 1`); Alchemy files read their module-init flag through `$gp` yet keep 4-byte `_Meta` pointers in `.bss`. (log: alchinfra1, game1, game2)
  - Data of its own (literal, switch table, static, table, vtable, a `D_` symbol the C defines): C behind `#ifdef NON_MATCHING`, `#else` the `INCLUDE_ASM` line; linked, its data would shift the unit's assembly piece. It counts as matched when code and data both match. Game units too. (log: alchinfra1, game1)
  - mwccgap's asm stubs no longer change the C functions' code (`tools/cc.py`); the build's check, not objdiff alone, is the gate. An out-of-line inline copy the original lacks is dead-stripped; one it has needs its name in `config/symbol_addrs.txt`. (log: alchinfra1, game1)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Small data per file (`config/cflags.txt`): game code is `$gp`-free but `game_340C20`, `func_003D4F70` (`-sdatathreshold 1`); Alchemy reads its init flag via `$gp`, keeps `_Meta` pointers in `.bss`. (log: alchinfra1, game2)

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
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Calibration: 105 of 114 game functions exact; the misses were loops and multiply-add (known compiler differences) and register ties in straight-line code. (log: game1)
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
  - Keep `func_XXXXXXXX` names in an `extern "C" { }` block at the top of the unit; shared prototypes go in `include/game/*.h` with `__cplusplus` guards. (log: game1)
  - A virtual call is `obj->vtbl[n]` with an 8-byte vtable header (first virtual at 0x08); declare the class with that many virtual functions. (log: game1)
  - Alchemy's inlined reference counting: `refCount--` on the word at 0x04 and a low-23-bit test before `func_0015F5D0`. A class with a destructor used as a local gets an out-of-line destructor to dead-strip. (log: game1)
  - `new`/`delete` of game classes are explicit calls with `func_` names (`func_0014F420` is operator new; a deleting destructor takes `(p, 1)`). Ruling pending. (log: game1)
  - A struct returned by value: `*out = func(...)`. (log: game1)
  - Script step tables: `return table[i]();` is a tail call; a local array of function names is copied from a data template. (log: game1)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Calibration: 105 of 114 exact; misses were known differences and register ties. (log: game1)
  - Integer address arguments (`(u32)&o->a`) compute the offset first and move the next argument's setup into an earlier slot; a function name cast to the parameter type sets `a1` first. (log: game1, game5)
  - Narrow values: a byte load before a byte store, small-constant test or mask RMW is an `s32` local; a value the game re-masks (`andi`) is an `s32` narrowed at the use (`(u16)id == 0x115`); `u16` returned with no caller `andi`: the accessor returns `s32`. (log: game1, game6, game8)
  - A loaded value used twice keeps its register only as a local; stored and passed in one register: `f(x, h->cb = g)`. (log: game1)
  - Lookup returning the table value or the argument: two `return`s, `int` argument. A constant in `a3` before a virtual call is a fourth argument. (log: game1)
  - Store order follows statements: `a = b = x` stores `b` first; put a statement where the game's store is (`func_0031B470`); operands in locals give loads-then-stores; one-store set-or-mask: `mask |= p->flags; p->flags = mask;`. (log: game1, game11, game13)
  - `func_` names in an `extern "C" { }` block atop the unit; shared prototypes in `include/game/*.h` with `__cplusplus` guards. (log: game1)
  - Inlined counting: `refCount--` at 0x04, a low-23-bit test before `func_0015F5D0`. A class with a destructor used as a local gets an out-of-line destructor to dead-strip. (log: game1)
  - `new`/`delete` of game classes: explicit `func_` calls (`func_0014F420`; deleting destructor `(p, 1)`). (log: game1)
  - A struct returned by value: `*out = func(...)`. (log: game1)
  - Step tables: `return table[i]();` is a tail call; a local array of function names is copied from a template. (log: game1)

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
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Moving game data to C needs `tools/cc.py` to raise the sections' alignment; an assembly piece after C data starts at the padding, and an assembly `.sbss` piece after C small data loses its 4-alignment. (log: game2)
  - Compiler differences with no spelling (`docs/compiler-id.md`, `docs/hard-functions.md`): inline `cvt.w.s` and two `nop`s before `mfhi` (game2); compares in `$v0`/`$v1` for 2.3's `$at` (game3); a switch tree's delay-slot `nop` and a trailing `default: return` block, which 2.4 gives (game4); a recursion inlined exactly once with nothing inlined into the out-of-line copy (`func_0031F830`) and 4-byte `u8` struct copies loading bytes 3..0 (compid3). (log: game2, game3, game4, compid3)
  - A global kept in a local and passed to the first call: `meta = G; f(G);` loads into `a0` and copies to `s0`, as the game does; `f(meta)` loads into `s0` first. (log: game2, game3)
  - One smart pointer for Alchemy and the game, `igRef<T>` in `include/alchemy/igObject.h`: the count changes through static `addRef`/`release(igObject *)` helpers and the destructor is `if (_ptr) release(_ptr);`. Under 2.3 and 3.0b52 it re-reads an escaped temporary's pointer and keeps a local's in a register, as the originals do. `igObjectRef` is `igRef<igObject>`; `igObjectRef ref = register(...); return ref;` keeps the original's temporary, copy and `v0 = 0`. (log: game2, game3, alch1, unify1)
  - Inline depth: the `release` helper is one more inline level, so Alchemy's `instantiateVtable` chain needs `-inline level=4` (level 8 since alch4: the typed lists). The game's chains also inline four deep (2.3 needs `-inline level=4`); not applied to game code: needs the base classes and a ruling. (log: game2, unify1)
  - A materialised bool test (`li v0, 1; movz; bnez`, or `sltu` before `bnez`) is a boolean ternary: lazy `getClassMeta` getters (now `igMetaObject::isRegistered()`) are `inline bool` with `(_validity & 4) ? true : false`; `!= 0` and plain `& 4` drop it. (log: game2, game3, alch1)
  - A smart-pointer assignment whose release comes before the call making the new object is written out; `operator=` evaluates the call first. (log: game2)
  - 2.3 guards every function-local static at run time with a guard byte, even a constant-initialised one; that is the game's module init, and with `-sdatathreshold 1` both bytes are `$gp`-relative. (log: game2, game3)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - A switch's default block after the cases with a `nop` slot, and a trailing `default: return` block (2.4 gives both). (game2/game4)
  - Game data in C needs `tools/cc.py` to raise alignment; asm after C data starts at the padding; an asm `.sbss` after C small data loses its 4-alignment. (log: game2)
  - A global kept and passed to the first call: `meta = G; f(G);` (load `a0`, copy `s0`). (log: game2)
  - A release before the call making the new object is written out (`operator=` calls first); `operator=` adds before releasing; `return obj->ref;` is the copy getter. (log: game2, game5)
  - 2.3 guards every function-local static with a guard byte (the game's module init); `-sdatathreshold 1` makes both `$gp`-relative. (log: game2)

## game3, 2026-11-06

Entries moved word for word from the digest by docs1.

- A global read once into a local and passed to the first call loads into `a0` and copies to the saved register only when the call reads the global again: `meta = _Meta; base = f(_Meta);` (field re-read); `meta = _Meta; base = f(meta);` loads into `s0` first (`func_003D51E0`). (game3)
- An argument expression's type can reorder the argument registers: passing `func_00103AC0` as its real type cast to the parameter's function-pointer type sets `a1` first, the plain name `a0` first (`func_003D69D0`). (game3)
- 64-bit values split into two words: `lo = v & 0xFFFFFFFF` gives the game's `dsll32`/`dsrl32` before `sw`, `hi = v >> 32` the `dsrl32`/`dsll32`/`dsra32`; OR chains keep their order (`a | b | c` emits `a|b` first), so write the GS/DMA/GIF fields in the game's order (`func_003D85F0`, `func_003D8530`). (game3)
- Seventh difference, probably the compiler: the game often computes a compare into `$v0`/`$v1` and branches on it where 2.3 uses `$at` (`func_0033EB10`, `func_003D69D0`, `func_003D7C20`, `func_003D7810`). No spelling found. (game3)
- Small data: 2.3 guards even a constant-initialised function-local static (`static bool initialized = false;` gives `lb` guard, `sb`, `lbu` flag); with `-sdatathreshold 1` both bytes are `$gp`-relative, as in module inits (`func_003D4F70`; the file's line in `config/cflags.txt`). (game3)
- Alchemy class registration (`arkRegister`, `func_003D5060`): `igMetaObjectRef meta = func_0015E830(...); return meta;` (v0 = 0). The register routine's temporary drops its reference re-reading the pointer, the local's destructor caches it: two smart-pointer classes (`igObjectRef`, `igRef<T>` in `game_3D4F40.c`), the same `igRef<T>` destructor as the adopted traversal in `func_003D5E40`. Their out-of-line destructors are dead-stripped. (game3)
- Lazy meta getters (`getClassMeta`) need `inline bool` with a ternary for the `movz`: `(meta->_validity & 4) ? true : false` (`func_003D5190`, the compid `3d54d0` miss). Mark the getter `inline` so `func_003D5E40` inlines it while its address still makes the out-of-line copy. (game3)
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - 64-bit values split into words: `lo = v & 0xFFFFFFFF`, `hi = v >> 32`; OR chains keep their order, so write GS/DMA/GIF fields in the game's order. (log: game3)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - 64-bit: `lo = v & 0xFFFFFFFF`, `hi = v >> 32`; OR chains keep their order (GS/DMA/GIF fields). To a 64-bit parameter, `dsrl32` is `(u32)(...)`, `dsra32` plain `int`. (log: game3, game13)
  - One `igRef<T>` (`include/alchemy/igObject.h`; `igObjectRef` = `igRef<igObject>`): static `addRef`/`release`, destructor `if (_ptr) release(_ptr);`, giving both compilers' destructor shapes. `igObjectRef ref = f(...); return ref;` keeps temporary, copy, `v0 = 0`. (log: game3, unify1)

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
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - A field read with `lhu` but written whole with `sw -1` is a union; a handle used as an index without `andi` is a `u32` local. (log: game4)
  - Deleting destructor flags test (`dsll32`/`dsra32` 16, `blez`): `s32` parameter, `(s16)flags > 0`. (log: game4)
  - A local uninitialised on some switch paths takes the parameter register it replaces; don't invent initialisers. An unread parameter sitting in `a1` is passed on to the callees. (log: game4)
  - Booleans: `u8 has = p->type ? 1 : 0;` gives `li 1; movz` plus `andi 0xFF`; `x == 0 ? 0 : 1` gives `li 0; li 1; movn`; `x != 0` gives `sltu`. (log: game4, game6)
  - A callee inlined in later functions of its file but called from earlier ones was `inline` and defined after its first use; 2.3's out-of-line copy has ELF binding 13, which the link rejects, so callers stay `NON_MATCHING` until `tools/cc.py` rebinds it. The game has no `-inline auto`. (log: game4)
  - A `return 0` block after the last case is `break` plus one `return 0` after the switch; two success paths sharing a `return 1` are an if/else with the `return 1` after it. (log: game4)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Branches: `x ? p->count : 0` or two `return`s give `beqzl`, a local set in an `if` `beqz`; `u8 has = p->type ? 1 : 0;` gives `li 1; movz; andi`; `x == 0 ? 0 : 1` `movn`; `x != 0` `sltu`; `r != 0 ? -2 : 1` `movz`. (log: game4, game6, game7)
  - A local unset on some switch paths takes the parameter register it replaces; an unread parameter in `a1` is passed on. No invented initialisers. (log: game4)
  - Inlined later, called earlier: `inline` defined after first use; its copy (ELF binding 13) keeps callers `NON_MATCHING` until `tools/cc.py` rebinds it. No `-inline auto`. (log: game4)
  - A `return 0` block after the last case: `break` and one `return 0` after; two paths sharing `return 1`: if/else, then the return. (log: game4)

## game6, 2026-11-06

Entries moved word for word from the digest by docs1.

- `new T(args)` of a game class matches as `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`: the game tests `v0` and copies to the saved register in the delay slot; `obj = op_new(); if (obj) obj = ctor(obj)` copies first (`func_00343F60`, `func_00349090`). (game6)
- `s32 side = x == 0 ? 0 : 1;` gives the game's `li 0; li 1; movn`; `x ? 1 : 0` gives `movz` and `x != 0` gives `sltu` (`func_00342AD0`). (game6)
- A narrow field or global the game loads with `lb`/`lhu` (or compares with `slti`/`blez`) before a byte store or a small-constant test goes through an `s32` local: `s32 v = cursor->sindex; data = v + 8;`, `s32 n = D_004934D6; if (n < 6)` (`func_00343C40`, `func_00343DB0`, `func_00344530`, `func_00341E40`). (game6)
- A callee result or parameter the game masks again (`andi 0xFFFF` after `jal`, or before a compare) is an `s32` with a `(u16)` narrowing at the use: `(u16)func_003189D0(0x445, 2) == 2`, `(u16)id == 0x115` (`func_00343E00`, `func_003453C0`). (game6)
- `daddiu reg, zero, imm` for a small constant comes from a constant assigned to a `u8`/`u16` local in an if/else chain (2.3 does the same; a ternary gives `li`), as in the game's rank chain of `func_00349300`. (game6)
- Register numbering of saved locals in long straight-line builders (`func_00349090`, `func_00349C20`, `func_00349E60`) comes out reversed against the game's (the game gives the first-defined local the top `s` register); no declaration order changes it (24 orders tried). Probably the allocator's coloring order. (game6)
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Saved-register numbering comes out reversed in long straight-line builders; no declaration order fixes it (24 tried). Probably the allocator's coloring order. (log: game6)
  - `new T(args)`: `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`. (log: game6)
  - A narrow field or global loaded with `lb`/`lhu` before a byte store or small-constant test goes through an `s32` local. (log: game6)
  - A callee result or parameter masked again (`andi 0xFFFF`) is an `s32` narrowed at the use: `(u16)id == 0x115`. (log: game6)
  - `daddiu reg, zero, imm` for a small constant is a constant assigned to a `u8`/`u16` local in an if/else chain; a ternary gives `li`. (log: game6)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - `daddiu reg, zero, imm`: a constant assigned to a `u8`/`u16` local in an if/else chain (a ternary gives `li`). (log: game6)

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
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - A bit test of an `unsigned short` field with `srlv` (not `srav`) reads it into an `unsigned int` local first (`getButton`). (log: alch2)
  - Every Alchemy call whose result initialises an `igRef` from a pointer stores a zero byte to a stack temporary in its delay slot; an empty-class default argument of `igRef(T*)` reproduces it: `igRef(T* object, igTakeReference = igTakeReference())` in `igObject.h`. (log: alch2, alchfix1)
  - Counted-string assignment is `igStringRef::operator=(const char*)` (pool on first use, copy, release, store); base calls to igObject's unnamed virtual functions are `extern "C"` `func_` calls until named. (log: alch2)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - `igStringRef::operator=(const char*)` is counted-string assignment; unnamed igObject slots are called as `extern "C"` `func_`s. (log: alch2)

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
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Alchemy's own code (`alchemy_18D5C0`) is `-O4,s -inline level=4 -flag explicit_zero_data`, not zlib's `-O4,p` (`explicit_zero_data` puts `static int x = 0;` in `.data`); check the other Alchemy files. Its switches subtract the case base with `addiu`, which 3.0b38 never emits: Alchemy builds with 3.0b52 (ruled 2026-11-06; b50 gives identical objects), zlib and libpng with 3.0b38. (log: alch1, unify1)
  - Calibration (alch1, `alchemy_18D5C0`): 98 of the 100 functions written exact; the misses were `readPad` (register numbering) and `getPressureIndex` (exact since 3.0b52). (log: alch1, unify1)
  - Function-scope locals number in reverse declaration order: the later-declared one gets the lower `s` register (`readPad`). (log: alch1)
  - A small sparse `switch` is a compare chain in reverse order of the case labels, bodies in source order (`readPad`, `getMaxControllers`). (log: alch1, alch2)
  - Two copies of one code block need not be one inline helper: write both out when they sit differently (`readPad`). (log: alch1)
  - A field-setup function reuses one `igMetaField *field` local; separate typed locals or direct casts cost saved registers. (log: alch1)
  - A call taking the header's first word and the header keeps the header in `a1`: the counted-string release is a two-argument call. (log: alch1)
  - Per class: `registerClass`, `arkRegister`, `getClassMeta`, `getStaticMeta`, `arkRegisterFields`, `instantiateVtable`, `instantiateFromPool`; the statics are declared by `IG_DECLARE_META(name)` in `include/alchemy/igObject.h`. Static member functions mangle without `S`. (log: alch1)
  - A class returned by value goes through a hidden pointer in `a0` and returns `v0 = 0`; `igObjectRef list = f(...); return list;` gives the original's copy then destroy. (log: alch1)
  - `instantiateVtable` is `new (NULL) T`, the vtable read at `_vTablePointerOffset`, `delete`; counted members give the inlined destructor chain. (log: alch1)
  - MWCC emits a vtable where the class's first declared virtual function is defined (everywhere needed if none); `getMeta` is first, so its copies wait behind `NON_MATCHING` with the unit's `.vtables`. A header change does not rebuild the unit: touch the `.c`. (log: alch1)
  - Zeros after `getMeta` in a vtable are pure virtual slots: declare them `= 0` in the class that introduces them. `tools/alchemy_meta.py` emits them and `IG_DECLARE_META`; a plain run keeps hand-marked headers (`/* hand: <lane> */`; `docs/building.md` "Alchemy headers"). (log: alch1, unify1)
  - A 4-byte class returned by value is copied with `lwc1`/`swc1` unless it has a copy constructor (`igResult`). (log: alch1)
  - `if (p) { ...; return true; } return false;` and `if (!p) return false; ...` give different block orders; `setVisualContext` uses the first. (log: alch1)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Alchemy: 3.0b52 (`addiu` case base, never in 3.0b38), `-O4,s -inline level=8 -flag explicit_zero_data` (`static int x = 0;` in `.data`); zlib, libpng: 3.0b38 `-O4,p`. (log: alch1, alch4)
  - Calibration: 98 of 100 exact in `alchemy_18D5C0` (`readPad`; `getPressureIndex` exact since b52). (log: alch1, unify1)
  - Function-scope locals number in reverse declaration order (`readPad`). (log: alch1)
  - Field setup reuses one `igMetaField *field`; several fixed-up fields take one typed local each. (log: alch1, alch3)
  - A call taking the header's first word and the header: counted-string release has two arguments. (log: alch1)
  - Per class: `registerClass`, `arkRegister`, `getClassMeta`, `getStaticMeta`, `arkRegisterFields`, `instantiateVtable`, `instantiateFromPool`; statics from `IG_DECLARE_META`. Static members mangle without `S`. (log: alch1)
  - By-value class return: hidden pointer in `a0`, `v0 = 0`; a 4-byte one copies via `lwc1`/`swc1` unless it has a copy constructor (`igResult`). (log: alch1)
  - A vtable goes where the first declared virtual is defined (everywhere if none): `getMeta` copies wait in `NON_MATCHING`. Header edits don't rebuild: touch the `.c`. (log: alch1)

## unify1, 2026-11-06

Entries moved word for word from the digest by docs2.

- Alchemy smart pointers (now `include/alchemy/igObject.h`, unify1): with the reference count changed through static inline helpers taking the object, MWCC re-reads the pointer of a temporary whose address escaped and keeps a local's in a register, as the game does; a body that reads `_ptr` directly re-reads both. A class registration `igMetaObjectRef ref(register(...)); return ref;` gives the game's temporary, copy and `v0 = 0`; `return register(...);` elides the copy. (game2)
- One smart pointer for Alchemy and the game (`include/alchemy/igObject.h`): `igRef<T>` changes the count through static `addRef(igObject *)`/`release(igObject *)` helpers and its destructor is `if (_ptr) release(_ptr);`. Under 2.3 and 3.0b52 alike this re-reads the pointer of a temporary whose address escaped (the register routine's result in every registration function, game and Alchemy) and keeps a local's in a register (`arkRegister`'s copy, `func_003D5E40`). A destructor that caches `_ptr` in a local caches both (game3's second class was for that); one that uses `_ptr` directly re-reads both. `igObjectRef` is `igRef<igObject>`; registration functions return it (`func_0015E780` takes `igObjectRef (*)()`), and 2.3 does not elide `igObjectRef meta = func_0015E830(...)`, so the game's temporary and copy stay. The helper is one more inline level: Alchemy's `instantiateVtable` chain (delete, class destructor, member `igRef`, `release`) needs `-inline level=4`; level 3 leaves `release__...` out of line. That matches game2's finding that the game's copies of these chains inline four deep. (unify1)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Zeros after `getMeta` are pure virtuals (`= 0`); `tools/alchemy_meta.py` keeps `/* hand: <lane> */` headers. (log: unify1)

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
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - `if ((x & m) == 0) return 0;` gives the game's `bnez` early return; `!(x & m)` and other forms branch to the exit with the value in the delay slot. A `beqz` to the exit with the value in its delay slot is nested `if`s; a `b`/`nop` block before a shared `return 1` is an if/else whose `else` returns. (log: game5)
  - Integer address arguments (`(u32)&obj->end`) also move the second argument's setup into an earlier branch's delay slot, as the game does. (log: game5)
  - `!busy` returned as `bool` gives `sltu; xori` without `andi 0xFF`; a `bool x = !field;` local kept as a value gives `sltu; xori 1; andi 0xFF` (Alchemy `update`). (log: game5, alch2)
  - Locals whose stack order is "result temp, then the others in reverse" are declared in that order, the returned struct first. (log: game5)
  - A computed sub-expression the game reuses needs the assignment in the test: `array->count < (count = index + 1)`. (log: game5)
  - Not reachable in 2.3: `game_32E630`'s constructors keep `this` in a stack slot; an address-taken `s8` parameter is stored `sw` and read `lb`. (log: game5)
  - Compiler-generated deleting destructors (`addiu v0, this, off; beqz v0` before each member's release, in reverse member order) match with an explicit `obj->ref.~igRef();` per member, behind `NON_MATCHING` until a ruling. A struct holding an `igRef` needs a declared constructor under 2.3. (log: game5)
  - `igRef::operator=(const igRef &)` adds the new reference before releasing the old one; `return obj->ref;` of a by-value `igRef` is the game's copy getter. (log: game5)
  - Float constants are the game's short decimals: its pi is `3.141592f` (0x40490FD8). (log: game5)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Constructors keeping `this` in a stack slot, reloaded per member access (`game_32E630`). (game5)
  - `bool`: returned `!busy` is `sltu; xori`, a `bool x = !field;` local adds `andi 0xFF`; `sltu/beqzl/andi` is an inline `bool` (`a && !b`) in a `u8` local (a direct test drops the `andi`); `!(p == NULL)` is `xor; sltiu; xori`. (log: game5, game8, game14)
  - Early returns: `if ((x & m) == 0) return 0;` gives `bnez`; `beqz` to the exit with the value in its slot: nested `if`s; `b`/`nop` before a shared `return 1`: if/else whose `else` returns; `if (!(f < 0.0f))`, `if (m != 2)` keep the game's order. (log: game5, game10, game13)
  - Stack order "result temp, then the rest in reverse": declare so, the returned struct first. (log: game5)
  - Generated deleting destructors (`addiu v0, this, off; beqz v0` per member, reverse order): `obj->ref.~igRef();` per member. A struct holding an `igRef` needs a declared constructor. (log: game5)

## game7, 2026-11-06

Entries moved word for word from the digest by docs2.

- A parameter the game copies to its saved register only after an early `return` (`paddub s1,a1` in the second block, the other parameters at entry) is a local cast from a parameter of another type: `void *target` ... `item = (UnkKeyItem *)target;` after the test. A same-type copy is propagated away and changes nothing; the locals' declaration order then numbers the registers (`func_003722A0`, `func_00372D30`). (game7)
- `if (f)` on a float compares `c.eq.s f, 0`; `f != 0.0f` (or `0.0f != f`) gives `c.eq.s 0, f` (`func_00372D30`). (game7)
- An argument loaded ahead of tests it doesn't take part in (`lhu a2,14(s4)` in a delay slot before the voice checks) marks an inlined call; repeated in two functions it is a module-local inline helper (`UnkVoice_SetUnkBE`). (game7)
- Globals that are really one struct: the game keeps their stores in source order and reloads one after an indexed store into a neighbour (`func_003D4D00`, `func_003D3A70`, `func_003D3290`); as separate `D_` externs 2.3 reorders and caches them. A struct view gives the game's code but objdiff then scores `D_X+off` against splat's `D_Y` as a miss, so these wait for the unit's data move. (game7)
- `r != 0 ? -2 : 1` gives the game's `li -2; li 1; movz`; `r == 0 ? 1 : -2` gives `movn` with the constants swapped (`func_003D3A90`). `if (a == 0 || b == 1) return 1; return 0;` gives the game's `beqz`/`bne` pair with `li v0,1` after it (`func_003D4DA0`). (game7)
- 2.3 emits a jump table only with about 3/4 of the range labelled (16 labels over 0-20, not 15); the game's 21-entry table in `func_003D33C0` has 10 real cases. (game7)
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - A parameter copied to its saved register only after an early `return` is a local cast from a parameter of another type (`item = (UnkKeyItem *)target;`); a same-type copy is propagated away. (log: game7)
  - `if (f)` on a float gives `c.eq.s f, 0`; `f != 0.0f` gives `c.eq.s 0, f`. (log: game7)
  - An argument loaded ahead of tests it takes no part in marks an inlined call; repeated in two functions, it is a module-local inline helper. (log: game7)
  - Globals that are really one struct (stores kept in source order, a reload after a neighbour's indexed store) need a struct view, which objdiff scores as a miss until the unit's data moves. (log: game7)
  - `r != 0 ? -2 : 1` gives `li -2; li 1; movz`, `r == 0 ? 1 : -2` gives `movn`; `if (a == 0 || b == 1) return 1; return 0;` gives `beqz`/`bne` then `li v0,1`. (log: game7)
  - 2.3 emits a jump table only with about 3/4 of the range labelled. (log: game7)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Floats: `if (f)` gives `c.eq.s f, 0`, `f != 0.0f` `c.eq.s 0, f`; decode integers, convert after (`s32 ox = ...; f32 x = ox;`). (log: game7, game13)
  - A parameter copied to its `$s` only after an early return: a local cast from another type (a same-type copy is propagated). (log: game7)
  - Inline evidence: an argument loaded ahead of tests it plays no part in; a repeated `slt; xori; beqz` chain (`Board_isValid`); `idx*4 + base` on a global table (`Stage_entry`). (log: game7, game9)
  - Globals that are one struct need a struct view; objdiff scores it a miss until the data moves. (log: game7)
## game8, 2026-11-06
Unit `game_2AB7A0` (the stage, 63 functions) turned to C: 27 exact and linked (the unit has no data of its own, so none waits behind `NON_MATCHING`), 35 written as `NON_MATCHING`, one (`func_002AD130`) left in assembly.
- **Member-wise copies.** The game copies vectors and transforms with one `lwc1`/`swc1` pair per member, the source address in a register. In 2.3 that comes from element-wise assignments read through a pointer (`row = &matrix.row[1]; axis.v[0] = row->v[0]; ...`); a struct assignment gives a 13-word copy loop (`UnkTransform`) or four loads then four stores (`UnkVec4`). With the inline `UnkTransform_copy` helper `func_002AE8D0` became exact (87 words). `func_002AEFE0` copies a `UnkVec4` member-wise and then overwrites `v[1]`: the game stores both values, so the C has the overwritten store (flagged for a ruling: probably the original's inline copy followed by a member change).
- **Inline `bool` stored in a `u8`.** The clip test `(flags & 2) && !(flags & 0x20)` appears six times (`func_002AC3B0`, the five entry creators) as `andi 2; sltu; beqzl ... andi 0xFF; andi 0x20; sltu; xori 1; andi 0xFF; beqz`. Probes: an inline `bool` helper used straight in the `if` gives the same without the `andi 0xFF`; a ternary or `!= 0`/`== 0` forms give branches; only `u8 shown = helper(); if (shown)` gives the `andi`s.
- **Accessor return types.** `func_002AE540` and `func_002AE570` return a `u16` field with `lhu`; the caller (`func_002AE340`) passes the result on without `andi 0xFFFF`, so their declared return type is `s32` (a `u16` return makes 2.3 mask in the caller; equiv_check caught it as a wrong constant). `func_002AC000` masks its id parameter itself (`andi a1, a1, 0xFFFF`): an `s32` parameter narrowed at its two uses.
- **Out-of-line inline members.** The entry's member constructors and assignments (`func_002AD170`, `func_002AD180`, `func_002AD030`, `func_002AD0B0`) and `igAABox`'s constructor (`func_002AD130`) are called, not inlined, from the inlined entry constructor; `func_002AD030`/`func_002AD0B0` are `*ref = object; return ref;` with `igRef<T>::operator=(T *)` (exact), the constructors `ref->_ptr = NULL; return ref;`. By-value `igRef` returns (`func_002AD8E0`, `func_002AD910`, `func_002AE880`) are exact as plain `return array->owner;` functions.
- **The game unrolls loops.** `func_002AB8F0` clears its two 256-pointer tables in a loop unrolled by 8; `func_002AF270` stores -1 into eight slots with eight `sw` (exact when written out as eight statements; probably a loop the game's compiler unrolled fully: flagged for a ruling).
- **Low-half masks.** `func_002AF070`, `func_002AF0F0`, `func_002AF190`, `func_002AEA30` and `func_002AEBA0` take the low 16 bits of a packed pair with `ori v0, zero, 0xFFFF; and`. Every 32-bit spelling probed (`& 0xFFFF` on `s32`, `u32`, `long`; `(u16)`; `0xFFFFu`; `~0xFFFF0000`; `% 0x10000`; bitfields in a union or passed by value) gives `andi` in 2.3; only a 64-bit constant (`0xFFFFFFFF0000FFFFLL`) gives `li`/`and`.
- **31-bit owner ids.** The packed-clip creators (`func_002ADF00`, `func_002AE180`) build an owner id from bytes and truncate it with `dsll32 1; dsrl32 1` (low 31 bits); the C writes `& 0x7FFFFFFF`.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Struct copies the game does member by member (`lwc1`/`swc1` pairs through one register, the source in a pointer) are element-wise assignments from a pointer; a struct assignment gives a word-copy loop or four loads then four stores (`func_002AEF30`, `func_002AEFE0`, `func_002AE8D0`). (game8)
  - An accessor's `u16` field returned without the caller's `andi 0xFFFF` means the accessor returns `s32` (`func_002AE540`, `func_002AE570`); a `u16` parameter the callee masks again is an `s32` narrowed at the uses (`func_002AC000`). (game8)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Unrolling: the game unrolls loops 2.3 keeps (by 8 in `func_002AB8F0`, `func_003C22A0`; `func_002AF270` written as 8 statements), 2.3 unrolls one the game keeps (`func_002F8C10`). (game8, game12, game13)
  - Struct copies: member by member (bytes from a stack slot, `lwc1`/`swc1` pairs, padding skipped) is written-out member assignments; a struct assignment is a halfword or word loop or loads then stores. `lbu` 1, 2, 3, 0, `or`s, one `sw`: `r | g << 8 | b << 16 | a << 24`. (log: game8, game9, game14)

## game9, 2026-11-06

- A materialised bool chain repeated in many functions (`slt v1,i,0; xori; beqz` → `slt v1,i,count; beqz` → `slt; xori` on `ids[i]`, then one `beqz`) is a `bool` inline helper: `Board_isValid(board, i)` returning `i >= 0 && i < board->idCount && board->ids[i] >= 0`. A plain `if (a && b && c)` branches per test instead. Ten functions of `game_35A270` use it; `func_0035EB20` and `func_0035EBB0` are exact with it.
- The address order of an indexed global array tells an inline accessor from the plain expression: `D_004869B0->entries[id]` written out gives `addu v1, stage, idx*4`, while `func_0035E0B0`, `func_0035E540` and their siblings have `addu v1, idx*4, stage`, which `static inline UnkStageEntry *Stage_entry(s32 id) { return D_004869B0->entries[id]; }` reproduces (`func_0035E0B0` 3 words to exact). Functions with the stage-first order (`func_0035DFA0`, `func_00360D70`) index directly.
- A 4-byte byte struct (`UnkColor`) passed by value and copied into a member is copied field by field in the game (`lbu v1,108(sp); sb v1,80(a1)` per byte, straight from the parameter's stack slot); a struct assignment loads all four bytes through an address register first (`func_00361A70`: 25 words to 2).
- A null reference copied into a hidden return slot (`sw zero,0(s1); lw a0,0(s1); if (a0) addRef`) and no `v0`: `func_0035ED20`; `return UnkObjRef();` gives the store without the dead re-read and sets `v0`, a local `UnkObjRef result; return result;` keeps a stack copy. Neither is the game's.
- Some game `for` loops whose bound is re-read each iteration (`board->idCount`) are emitted the 2.3 way (`b` to one bottom test) and differ only in the loop compare's register (`$v1` against 2.3's `$at`); loops over the grid (`w * h` re-read) are tested before entry and at the bottom in the game.
- A 16-byte struct copied member by member (`lhu/sh`, `lbu/sb` per field, the padding byte skipped) is written-out member assignments: 2.3 copies a struct assignment in a loop of halfword pairs, padding included (`func_00361920`). A byte of bit fields copied whole is a one-byte bit-field struct member assigned as a unit.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - A materialised `slt; xori; beqz` chain repeated across a file is a `bool` inline helper (`Board_isValid`); `idx*4 + base` (index first) for a global table is an inline accessor (`Stage_entry`), `base + idx*4` the written-out expression. (log: game9)
  - A by-value byte struct copied into a member byte by byte from its stack slot is a field-by-field copy; a struct assignment loads all bytes through an address first. (log: game9)
  - A struct copied member by member with its padding skipped is written-out member assignments; 2.3 copies a struct assignment in a halfword-pair loop, padding included. (log: game9)

## game11, 2026-11-06

`game_317E20` (78 functions): 13 were exact from game1; this lane made 21 more exact (20 linked, `func_00318DD0` behind `NON_MATCHING` for its strings) and wrote `NON_MATCHING` C for 41 (the model constructor `func_0031B730` keeps `this` in a stack slot like `func_00319510`); 2 stay assembly, the image loaders `func_00319B00` (844 words) and `func_0031A830` (732). Exact rate by shape: straight-line callbacks, setters, destructors and builders 21 of 32 written (`func_00318E30`, 437 words, misses by 4); the two recursive functions and every function with a loop (0 of 28, constructors included) missed on the known mechanisms.

- **Second local for a reused parameter.** `func_00319640`'s open row (the game copies `a2` to `a1` directly after the `andi`) and its twin `func_003196E0` became exact with `void *p; u32 n = size; p = alloc(size, align); memset(p, 0, n);`. Declaring `n` after `p` puts the result in `$s0` and `n` in `$s1`, as the game; `u32 n = size; void *p = ...` swaps them.
- **Inline setters give base+offset stores.** `func_00319760` assigns two counted pool references of the object at `D_00470910`. Through `igRef::operator=` 2.3 computes `&holder->ref` into a saved register and stores through it; the game keeps the holder in `$s0` and stores at `0x38($s0)`. Two inline member setters (`setPool38(p)`: add the new reference, release the old, store) reproduce the game's first branch exactly; only the else branch's numbering is left.
- **Traversal callbacks.** `func_00317E20` is an `igTraversal` node-select function (`_nodeSelectProcEnabled = true`, `_nodeSelectProc = func`, returns 2); `func_00317E90` makes the traversal with `igTraversal::instantiateFromPool(NULL)` into an `igRef` local, which 2.3 keeps in a stack slot and re-reads before each use, as the game does. The slot 0x5C call (`func_0022EB50`) takes only the node; the `a2 = 1` before it is the constant left from the bool store.
- **Node-walker callbacks** (`func_003170D0`'s, `game_312140`) take `(node, arg)` and return the node: `func_00318560`/`func_003186D0` (twins, `node->_bound = NULL`), `func_00318760`, `func_003185C0`, `func_00318350`. The cast pattern `if (o != NULL && func_00160B00(o, meta)) x = (T *)o; else x = NULL;` gives the game's `beqz`/`beql` pair.
- **Sprite records.** `func_0031B470` (exact) stores the four corners, the uv rectangle and the pivot of a 0x60-byte record; its `sh` of the id sits between the uv pairs only when the C statement does. The ninth integer argument comes from `0($sp)` of the caller (`sd zero, 0($sp)` there).
- **`func_0031C5A0`'s latches** are ternaries with one store (`bits = (bits & 1) ? bits | 2 : bits & 2;`); an `if/else` stores twice.
- **`||` as a value** (`func_0031C6E0`, `func_0031C9C0`): the game evaluates each operand to `sltu` and keeps it (`bnel ...; andi 0xFF`); 2.3 materialises 1, branches and stores 0, using a saved register. Tried `!= 0` operands and an inline `bool` helper (game8's `UnkStageClip_shown` form): no change.
- **Recursion inlined.** `func_0031C9C0` (a unit or a parent changed) and `func_0031C840` (a unit's matrix times its parents') are recursive; the game inlines the recursion 6 and 5 levels deep, and at the last level calls the out-of-line copies (`func_0031CBB0`, `func_0031C9C0`, `func_001999F0`, `func_0031C830`). `func_001999F0` is an Alchemy-built wrapper that calls `func_001D9A20` (identity) and returns its argument, so it is an inline `igMatrix44f` constructor's out-of-line copy; `func_0031C830(m, o)` is `func_001D9B90(m, m, o)`.
- **Inlined `func_0031D720`.** The model release is inlined in `func_0031D990` and `func_0031DAF0` and called from `func_0031C3F0` (earlier); `inline` on the definition reproduces that, with `tools/cc.py`'s binding-13 fix.
- **The pool setup** (`func_00318E30`, 437 words) is 4 words from exact: the release-then-create of each arena pool is a module-local inline taking the member's address (`UnkAllocator_create(&set->arena48)`: the game computes `&member` once, releases, calls `instantiateFromPool`, stores through it, while every later use re-reads `D_004FE0B8`); a separate `block` local per arena gives the game's registers (one shared local shifts blocks 2 and 3); the release reads the old pointer into a local (`UnkAllocator *old = *ref;`), or 2.3 reloads it. Left: the first arena's `lui/ori` size is scheduled before the `a0` move in the game, after it in 2.3.
- **After alchfix1's `igMatrix44f` constructors** (merge of main `37098ac`): every identity call that followed a matrix declaration became the declaration itself (`func_0031C6E0`, `func_0031C840`, `func_0031D2A0`). The game's `func_001999F0` for `func_0031C6E0`'s parent matrix is Alchemy's out-of-line copy of that same constructor (it calls `func_001D9A20` and returns the matrix), so the natural form is the declaration too; 2.3 inlines the constructor there.
- **Gates.** False alarms listed in `config/gate_known.txt` (accepted 2026-11-06): the loop mechanisms (`func_003182B0` `sll 2`, `func_003185C0` 0x80, `func_0031CE10` 0x10, `func_0031DD80` index counter), mechanism 1 (`func_003188D0`-`func_00318C00`), the unrolled clears (`func_0031D580`), the no-op zero-extension (`func_0031C4C0`), the `||` lowering (`func_0031C6E0`), the inlined recursion (`func_0031C840`, `func_0031C9C0`), and same-address re-reads (`func_0031D990`, `func_0031DAF0`, `func_0031DC70`).
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - A parameter passed on to a call and also used after it (`memset(p, 0, size)`) is a second local made before the call: `void *p; u32 n = size; p = f(size, align); memset(p, 0, n);` gives the game's `a1 = a2` straight copy (`func_00319640`, `func_003196E0`). (log: game11)
  - An inline setter on the owning class (`holder->setPool(p)`) gives the game's base+offset stores (`lw a0, 0x38(s0)`); `holder->ref = p` through `igRef::operator=` takes the member's address first. (log: game11)
  - A store the game schedules early in a run of member stores moves with its statement: put it where the game's store is (`rec->unk58` between the uv pairs, `func_0031B470`). (log: game11)
  - A counted member released before the call that makes its replacement, with `&member` kept across the call, is a module-local inline taking the member's address (`UnkAllocator_create(&set->arena48)`); read the old pointer into a local before the release, and give each repeated block its own locals (`func_00318E30`, 4 words from exact). (log: game11)
  - Not reachable in 2.3 (new, game11): `a || b` as a value lowered `sltu; bnel; andi 0xFF` per operand; recursion inlined 5-6 levels (`func_0031C840`, `func_0031C9C0`); the original instruction kept after a branch-likely delay-slot fill (`func_0031B560`). (log: game11)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Passed to a call and used after: a second local first, `u32 n = size; p = f(size, a); memset(p, 0, n);`. (log: game11)
  - An inline setter on the owner gives base+offset stores, `holder->ref = p` takes the address first; a counted member released before its replacement's call is a module-local inline on `&member` (`UnkAllocator_create`), own locals per repeat. (log: game11)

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
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Per-class twins come from `tools/alchemy_twins.py` (`--names`, then `--unit U`): the alch1 bodies with the class's names, 2,180 exact in six units under `alchemy_18D5C0`'s flags. Measure on the objdiff base before linking: a linked twin that is not exact shifts the whole image (the link then fails as "small-data section exceeds 64KB" on the `$gp` loads after it). (log: twins1)
  - Counted members follow the code, not the field type: an `instantiateVtable` constructor zeroes each `igRef<T>`/`igStringRef` member and its destructor releases it; members it leaves alone stay raw pointers (`igInfo::_directory`, `igObjectRefMetaField::_metaObject`). (log: twins1)
  - A constructor is declared out of line only when the class's own `instantiateVtable` calls it (or the class has none): `igTraversal`'s inlines its constructor while a subclass's calls a copy, and declaring it broke the exact one. (log: twins1)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Twins: `tools/alchemy_twins.py`; measure on the objdiff base first, a linked non-exact twin shifts the image ("small-data section exceeds 64KB"). (log: twins1)
  - Counted members follow the code: those an `instantiateVtable` constructor zeroes and the destructor releases; others stay raw pointers. (log: twins1)
  - A constructor is out of line only when the class's own `instantiateVtable` calls it (or it has none). (log: twins1)

## alch3, 2026-11-06

`alchemy_238790` (the data pumps, the value objects, the typed stacks and lists): of the 69 unwritten functions, 57 now exact (linked, or behind `NON_MATCHING` for their data; 5 of them the template members, compiled as weak copies), 5 near misses behind `NON_MATCHING` (`getValue` x2, `pushPreMultiply`, `pushPostMultiply`, `getKeys`), 2 left `INCLUDE_ASM` with their C below, 5 not written.

- Typed-list templates (twins1's "accepted in principle"). The constructors store one vtable per level, so each level is a class: `igTDataList<T>` (slots 0x44, 0x54; `igObjectList` and `igNonRefCountedObjectList` derive from `igTDataList<igObject*>`, vtable `0x45E210`), `igTDataStack<T>` (slot 0x44 only: `if (_count < _capacity) func_0013A370(this, _count, sizeof(T));`, the capacity trimmed to the count; `igLongStack` `<long>`, `igMatrixStack` `<igMatrix44f>`, `igNonRefCountedObjectStack` `<igObject*>` whose copy `0x191180` sits in alchemy_18D5C0), `igTObjectList<T>` and `igTNonRefCountedObjectList<T>` (slot 0x58 `return T::_Meta;`). MWCC 3.0b52 mangles them `vfunc44__15igTDataStack<l>Fv`, `__vt__23igTDataList<P8igObject>`, `vfunc58__44igTNonRefCountedObjectList<14igMatrixObject>Fv`; the names went into `config/symbol_addrs.txt` and the template members (`0x23DB90`-`0x23DBF0`) compile exact as weak copies. The tail order of those members (the object lists' before the stacks') is MWCC's; not checked against a linked object yet.
- `-inline level=5`: an `igMatrixObjectList` constructor chain is five inline constructors deep (class, `igTObjectList`, `igObjectList`, `igTDataList`, `igDataList`); with level 4 the last becomes a call to `__ct__10igDataListFv`. Level 5 keeps all 141 earlier exact functions exact. Levels 6-8 give the same code (no deeper chain here).
- `-sdatathreshold 2`: still unproven between 1 and 3. The unit's only small datum is the one-byte module flag (`$gp`); every other static is a 4-byte pointer or int in `.bss`/`.data`, so 1, 2 and 3 all fit.
- Field setups. A setup that fixes up several fields uses one typed local per field (`objectField`, `field`): reusing one `field` for all of them swaps `meta` and `first` (`igDataPump`, `igDataPumpSource`); declaration order changes nothing (six orders tried). The typed stacks' `_data` retyping reuses one variable: `field = func_0015DB50(meta, "_data"); index = meta->_metaFields->indexOf(field); field = func_00160A90(field, true);` (a separate `copy` local swaps `meta` and `index`). `indexOf` is an inline of `__internalObjectList` that caches `_data` and `_count`. The slot globals (`Class_k_field`) hold the field objects (`func_0015DBF0` stores them; the interfaces' `vfunc54` returns `k_tmp`), so `int` is the wrong type: `func_0015DBF0`'s `int** slots` should be `igMetaField*** slots` (igMetaObject.h, alchfix1's file); the four getters cast meanwhile.
- Interpolation. `float f = (float)(t - t0) / (float)(t1 - t0);` then `v0 + f * (v1 - v0)` gives the original's `mul.s f1, f0` order; the expression inline swaps the operands. The vector interfaces keep the two values in FP registers with `igVec3f v0; v0 = _source->getValue(i0);` (declaration, then assignment); `igVec3f v0 = ...` copies them to a stack temporary. The Bezier interface's six weights need `u3` declared before `v` for the FP numbering.
- `update` (left `INCLUDE_ASM`), closest C:
  `static igMetaField* sInvarianceField; bool igDataPump::update(long time) { igRef<igMetaField> field = _dpi->vfunc54(); if (field) igRef<igMetaField>::addRef(field); igMetaObject* destMeta = _destMeta->getMeta(); if (func_0015DE80(field->getMeta(), destMeta) == false) return false; _dpi->vfunc58(time); _destMeta->vfunc58(_destObj, (char*)(igDataPumpInterface*)_dpi + field->_offset); if (!sInvarianceField) sInvarianceField = func_0015DB50(igMetaField::_Meta, "_invarianceFunction"); void (*invariance)(igObject*) = *(void (**)(igObject*))((char*)(igMetaField*)_destMeta + sInvarianceField->_offset); if (invariance) invariance(_destObj); return true; }` with `igMetaField::vfunc58(igObject* object, void* value)` and `extern "C" bool func_0015DE80(igMetaObject*, igMetaObject*)`.
- `removeDataPump` (left `INCLUDE_ASM`): `int index = _dataPumpList->find(pump); if (index != -1) { _dataPumpList->removeAt(index); return true; } return false;` with `find(igObject* const& item)` (count cached, `_data` read per element) and `removeAt(index)` (release the element, `func_0013AA20(this, index)`, clear `_data[_count]`) in `igTObjectList<T>`.
- Gates: equiv_check `WARN` on `update` (a materialised `!` against a branch) and behav_check `HIT` on `removeDataPump` (`func_0015F5D0`'s stale `a2`/`a3` read as arguments) are false alarms in kind, but the brief wants a clean run, so both C bodies are out of the build.
- Follow-up after merging main (orchestrator rulings to alch3): `func_0015DBF0` takes `igMetaField*** slots` and every `Class_k_field` slot is `igMetaField*` (alchemy_18D5C0, alchemy_238790, game_340C20, game_3D4F40; same code and data), so the four `vfunc54` getters need no cast. `igVec3f`/`igVec4f` gained an empty default constructor and a member-wise copy constructor: both `getValue`s exact, 0 worse elsewhere. `update` and `removeDataPump` are back behind `NON_MATCHING` with their two gate findings in `config/gate_known.txt`; `update` now also differs by the `igTakeReference` zero byte. `igMatrixObject::instantiateVtable` is exact through main's `igMatrix44f` constructor. Unit: 170 of 179 exact.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Typed lists and stacks derive from invented templates (`igTDataList<T>`, `igTDataStack<T>`, `igTObjectList<T>`, `igTNonRefCountedObjectList<T>`), one per vtable their constructors store; the five-deep chains need `-inline level=5` (`alchemy_238790`). (log: alch3)
  - A field setup that fixes up several fields uses one typed local per field; one reused `field` swaps `meta` and `first`. The typed stacks' `_data` retyping reuses one variable for the lookup and its copy. (log: alch3)
  - Interpolation factors are named locals (`float f = ...; v0 + f * (v1 - v0)`); vector values returned by value stay in FP registers when declared, then assigned (`igVec3f v0; v0 = f();`). (log: alch3)
## alchfix1, 2026-11-06
- `igMatrix44f` (`include/alchemy/igTypes.h`, hand: alchfix1): default constructor `func_001D9A20(this)` (the identity; Alchemy's makeIdentity), copy constructor and `operator=` through `func_001D9F90` (copyMatrix: `lq`/`sq` when both are 16-byte aligned, else word copies). The 7 `instantiateVtable` twins with matrix members are exact. In the game files every matrix local was followed by an identity call: the calls became the declarations (C++ declarations sit where the call was, `game_32B1C0` `rot`, `game_36DCC0` `m`/`rel0`/`rel1`). `func_002AF410` has no identity call: `igMatrix44f matrix(target->object->m);` (copy constructor) gives the original's single `0x1D9F90` call back (99.57%). `func_0036E510` reads `m = func_00317CB0(...)` (by-value return into a temporary, then `operator=`): the two temporaries are the original's anim slots. `func_002AF190` keeps the row in four float locals (`f20`-`f23` in the original): 47% to 83%.
- Gate fingerprints hash relocations, including MWCC's anonymous literal labels (`@131`): a header that adds inline members renumbers them, so a byte-identical NON_MATCHING function shows as a changed finding. `func_0036E510` and `init__23igPsx2ControllerManagerFP8igWindow` were checked identical apart from the label numbers and their four entries in `config/gate_known.txt` refreshed.
- `func_0015E830`'s instance-function parameter is `igInstanceFunction` (`igObject* (*)(igMemoryPool* pool)`, in `igMetaObject.h`): the 14 instance functions allocate through `0x15F4A0(size, extra, pool)` (default pool when null) and call the class's out-of-line constructor. The core classes' `arkRegister`s make no module-init call before the register routine (the generator looked for one in the first 0x40 bytes and gave up: the other 3 of the 17). All 17 exact behind `NON_MATCHING`.
- `igTakeReference` applied to the shared `igRef(T*)` (alch2's proposal, ruled in principle): full build byte-identical, no Alchemy or game function lost score; `init__23igPsx2ControllerManagerFP8igWindow` 97.65% to 98.87% (12 words left: the tag temporary's stack slot, one `lui` around a `bnez`, the slot-count loop's registers).
- igObject's 18 slot functions (`0x15EE20`-`0x15EF30`) are members `igObject::vfuncXX` (slot-numbered placeholders, mangled in `config/symbol_addrs.txt`): all empty, `vfunc18`/`vfunc1C` return true, `vfunc30(bool reset)` (ParticleInfo's override passes its flag on). `vfunc08`, the first declared, emits igObject's vtable, so it is behind `NON_MATCHING`; the other 17 are linked. The base calls in `igPsx2Controller::vfunc28`/`vfunc2C` are now `igController::vfunc28()`/`vfunc2C()`, and ParticleInfo's `self->igSceneInfo::vfunc30(reset)`, all still exact.
- The list classes' small slots as members: `igDataList::vfunc54()` returns -1 (`0x13A360`), `igObjectList`/`igNonRefCountedObjectList::vfunc58()` return `igObject::_Meta` (`0x116440`, `0x116380`; the typed lists' template returns `T::_Meta`), their `vfunc34()` is `vfunc44();` (a tail jump through slot 0x44: `0x116330`, `0x116360`). All exact and linked. Left for the template lane: `0x10FC20` (the template base's 0x44, `if (_count < _capacity) func_0013A370(this, _count, 4);`) and `0x116480` (its 0x54, `return 4;`).
- Template probe (scratch `worker_tools/alchfix1/probe_t1.c`, 3.0b52 with `alchemy_18D5C0`'s flags): `template <class T> class igTDataList : public igDataList` with an in-class `void vfunc44() { if (_count < _capacity) func_0013A370(this, _count, sizeof(T)); }` compiles to `0x10FC20`'s 12 words exactly, as the weak `vfunc44__23igTDataList<P8igObject>Fv`; the vtables come out as `__vt__23igTDataList<P8igObject>` and `__vt__32igTObjectList<15igEventProducer>` (class names invented). `vfunc54() { return sizeof(T); }` is the template's `return 4;` (`0x116480`). Still to do for `alchemy_18D5C0`'s vtables: put igObjectList and igNonRefCountedObjectList on `igTDataList<igObject*>` (both constructors store `0x45E210`), the typed lists on a `T::_Meta` template over igObjectList (`0x191160`/`0x191170`), name the instantiations in `config/symbol_addrs.txt`, and write the two typed-list `instantiateVtable`s; the data move then still waits on `readPad` (99.86%) and `init` (98.87%).
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - `igMatrix44f` has a constructor (identity, `0x1D9A20`), a copy constructor and `operator=` (both `0x1D9F90`): a matrix local is declared where the original's identity call is, `m = f(...)` for a by-value return then copy (`func_0036E510`); a matrix local with no identity call is copy-constructed (`func_002AF410`). (log: alchfix1)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - `igMatrix44f`: identity constructor (`0x1D9A20`), copy constructor and `operator=` (`0x1D9F90`); declare a local where the identity call is, `m = f()` for a by-value return. (log: alchfix1)

## game10, 2026-11-06
Unit `game_31DE60` (the unit manager `D_004FE0D0`, the colour nodes, and the scene renderer `D_00486518` with its lights and draw lists; 69 functions) turned to C: 30 exact and linked (the unit has no data of its own; `func_00322340`'s jump table is the one exception, so it waits behind `NON_MATCHING`), 33 written as `NON_MATCHING`, six left in assembly (`docs/hard-functions.md`, game10 rows).
- **`func_002B4E30`'s parameters.** The animation starter takes (value, 0, base, target, type, count, mode, time). The game sets `a2` and `a3` before `a1`: base and target are addresses passed as integers (`(u32)&start`), the existing lever of game1/game5. Its `mode` is wider than 16 bits: every caller passes `mode | 0x8000` with `ori` and no `andi`, which 2.3 gives only for an `s32` parameter fed an `s32` local holding `(u16)(packed >> 8)`; `count` gets the game's `andi 0xFFFF` at the call from an `s32 count = (u16)((packed & 0xFF) + 1)` local (a `u16` local drops it, a `u16` mode local adds two). `func_0031F0F0`'s own `mode` parameter is therefore `s32` too. game_32E630 declares the same callee with `void *` and `u16`; one shared prototype should settle on `u32`/`s32` when `game_2B2C00` defines it.
- **Element-wise copies into a local.** `func_0031F700` keeps the addresses of a local `UnkRGBA`'s bytes 1-3 in `$s2`, `$s1`, `$s6` and stores through them; four element assignments (`target.r = color->r; ...`) reproduce that exactly, a struct assignment never does.
- **Byte-struct copies (not reachable).** A 4-byte `u8` struct assigned whole (`node->color = target`, `nodes[i].color = *color`) loads bytes 3, 2, 1, 0 and stores 0, 1, 2, 3 in the game (`func_0031F700`, `func_0031FA20`); 2.3 loads 0, 1, 2, 3 for every spelling tried (plain struct, `u8[4]` member, a class with a constructor, nested struct). A class with an inline `operator=` gives interleaved load/store pairs.
- **One-level recursive inlining (not reachable).** `func_0031F830` (a colour scaled by its parent's) has its recursive call inlined once, with only the inner copy calling the out-of-line empty constructor `func_0031FA10`, which sits right after it. With the function `inline` and an inline constructor, 2.3 inlines the recursion once and the constructor everywhere; a constructor defined after the function is called at both levels; `-inline level=1` reproduces the game's shape (one inner call, the out-of-line copy emitted after the function) apart from register numbering and the `mfhi` `nop`s. Not adopted (no per-file evidence of the `$gp` kind; game2's chains inline four deep).
- **Parameter reuse.** `func_00321C30` and `func_00321C90` load the attribute pointer, then the table value into the index's own register `a1`: `UnkAttr *attr = scene->attrs[index]; index = D_00441A00[index]; state = attr->state;` is exact (a fresh `mask` local takes `a2`). Their twin `func_00321D60` keeps the index in `a2` and stays a register miss with either spelling.
- **`andi` kept by a local.** `func_00322500`/`func_00322590` OR `(u16)(1 << index)` into a `u16` field with an `andi 0xFFFF` first; `field |= (u16)(1 << i)` and a `u16 bit` local both lose it, `s32 bit = (u16)(1 << index); field |= bit;` keeps it. The index is read once into a local for the `!= -1` test and the shift.
- **Block order.** `func_00321F60` (`mode == 2` special case of a blend table) is exact with `if (mode != 2) { table } else { special }`; the `== 2` form puts the blocks the other way.
- **Bool setters.** `func_00322760` builds an `igVertexFormat`-like word from four flag bits with `on = (flags & n) ? true : false; if (on) f |= bit; else f &= ~bit;` (`li 1; movz`), the last one as `f &= 0xFFF0FFFF; on = ...; f |= (u8)on << 16;` in that order (the mask before the bool). Exact; probably the original's inline setters written out.
- **Counting `igRef` from a pointer.** `func_0031FDC0` (and `func_00322FC0`, `func_003230F0`) stores the result of an inline type test into a reference's stack slot, reloads it and adds one, then releases it at the end. `igObjectRef ref = UnkScene_psx2Context(renderer); if (ref._ptr) igObjectRef::addRef(ref._ptr);` is exact; `igObjectRef ref; ref = p;` adds the old value's release (`operator=`). Ruling pending (it mirrors the accepted written-out release).
- **A function name passed to a function-pointer parameter** (`void (*dtor)(void)`, `func_00322A80`'s `__destroy_arr`) sets `a0` before `a1`; the `(void *)` cast of game_2AB7A0's prototype sets `a1` first.
- **Views of Alchemy classes.** The renderer at scene 0x94 is type-tested against `igPsx2VisualContext::_Meta`, but its header has no parameters for slots 0xE4-0x408, and `igVertexArray`'s slot 0x58 is a placeholder: the unit uses local views (`UnkRenderer`, `UnkVertexArray`) until the shared headers get signatures. After twins1, `func_001F56A0` and `func_001EE8B0` are `igAttrSet::instantiateFromPool` and `igFrustCullTraversal::instantiateFromPool`, `func_00193B10` is `igVertexArray::instantiateFromPool` and `D_00471620` is `igPsx2VisualContext::_Meta`.
- **Out-of-line `igRef` members.** The scene's destructor (`func_00321470`) destroys its 11 traversal references with `__destroy_arr(..., func_003213D0, 4, 11)` and the 11 attribute sets with `func_00227E90`: `func_003213D0` (exact as a deleting-destructor form: release, then `operator delete` when `flags > 0`) is the out-of-line `igRef<igFrustCullTraversal>` destructor, and `func_00321450`/`func_00321460` are out-of-line `igRef()` constructors (their twins `func_00319580`/`func_00319570` sit in game_317E20). They are written as `extern "C"` functions for now; their mangled names would go in `config/symbol_addrs.txt` once the template-instance names are ruled.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - A `u16` mode OR'd into a call without `andi` means an `s32` parameter; a table value landing in the index's register is the parameter reused (`index = table[index]`). (log: game10)
  - `s32 bit = (u16)(1 << i); field |= bit;` keeps the game's `andi` (2.3 drops a cast inside the OR). `if (m != 2)` first gave `func_00321F60`'s block order. (log: game10)
  - A counting `igRef` from a pointer (store, reload, add one) is `igObjectRef r = p; if (r._ptr) igObjectRef::addRef(r._ptr);` (ruling pending). (log: game10)
  - Not reachable in 2.3 (game10): byte-struct copies loading bytes 3..0; a recursion inlined once with only the inner constructor called. (log: game10)

## compid3, 2026-11-06
Inline-setting probe over every game C unit at `37098ac` (441 exact functions), results in `docs/compiler-id.md` "Inline settings (compid3)"; scripts in `build/tools-shared/worker_tools/compid3/`.
- **No flag change.** `-inline level=2` to `level=8`, `on`, `smart`, `noauto`, `level=0` and `-O3,p` give objects identical to the default's; `level=1` (-28), `auto`/`all` (-19), `deferred` (-3), `auto,deferred` (-45), `off` (-56) and `-O4,s` (-6) lose functions and gain none, in every unit.
- **The default is not a level.** In game2's model (`worker_tools/game2/l1.cpp`) the default, `level=2` and `level=3` leave different calls out of line; only `level=4` and up inline the chain the game inlines. Today's C has nothing deeper than two levels, so `level=4` is free; it waits for `game_340C20`'s chain functions as evidence.
- **`func_0031F830`.** `-inline level=1` alone gives the game's call shape from a natural `inline` recursive member (`p830.cpp`); every `level=N` inlines the recursion N times, the default inlines the constructor in the copy too, on 2.3, 2.4 and 3.0b52. `level=1` breaks `func_0031FDC0` and `func_00322760` in the same unit (an `igRef` destructor calling `release` is two levels), so it is a compiler difference: the game's compiler inlined the recursive call once and did not inline into the copy.
- **Byte-struct copy order.** Unchanged by every setting and by `-O1` to `-O4`, `,p` or `,s`: 2.3 and 2.3.3 load bytes 0..3 into `a2, a1, a0, v1`, the game 3..0 into the same registers; 2.4 and 3.0 copy byte by byte. A compiler difference.
- **`-inline auto` as a pointer.** It lifts `func_003330F0` (34.7 to 87.0) and `func_0032E310` (47.3 to 86.2) by inlining the callees their rows name; the inline-after-use route stays the fix.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Game inline setting: the default; on all 441 exact game functions `-inline level=2` to `level=8` give the same objects and every other inline or `-O4,s` setting loses functions, none gains. `-inline level=4` is free and is what game2's destructor chains need (`docs/compiler-id.md` "Inline settings (compid3)"). (log: compid3)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Game inline setting: the default; `level=2..8` give the same objects, every other setting loses functions; `level=4` is free and game2's chains need it. (log: compid3)

## game12: one actor type, the battle AI handlers

- **One actor type.** `include/game/actor.h` declares `UnkActor` (the 0x240-byte records at `D_004FEA30`), `UnkActorInfo` (the 0x28-byte card data at 0x130), `UnkTransform` (three `igVec4f` and a flag word) and `UnkBits8`. `game_32B1C0`, `game_341B00`, `game_35A270` and `game_3A63C0` use it; every exact function stayed exact (the vector members replace `f32 v[12]` with no code change). `game_35A270`'s `UnkVec4` is now `igVec4f` and its `UnkOptionBits` is `UnkBits8`. The fields at 0x13E and 0x144 are `u16` (the game loads them `lhu` in arithmetic); handlers that return them as halfwords cast to `s16` and the load becomes `lh`.
- **Units `game_3C1330`, `game_3C2C10` (128 functions, 91 exact).** Score handlers `s32 f(UnkAI *, UnkActor *, s32 rank, s32 value)`, value handlers `s32 f(UnkAI *, UnkActor *)`: with `s16` returns 2.3 drops the game's extension of `11 - rank` and adds one to `value ? 20 : 0`; the `s32` form with `(s16)` on the computed value gives both. A compare of an `s16` argument: `return ai->unk2FC4 == (s16)value ? 2 : 0;` (an `if` with a local puts the load in `a0`). `s32 v = (s16)value; if (v >= 4) return 15; return (s16)(v * 5);` is the game's single extension. Declaration order fixed `func_003C3410`'s saved registers (`total` last).
- **Not reachable (known mechanisms).** The game's two `nop`s between `multu`/`div` and `mfhi`/`mflo` cost every handler that tests the AI level (22 functions); `cvt.w.s` the cell lookups; loops unrolled by 8 the clears in `func_003C22A0`, `func_003C39D0`, `func_003C3C10`.
- **Original-compiler register clash.** In `func_003C2050` the game loads 0x115 into `v0` before the move loop, but the loop branch's delay slot (`paddub v0, zero, zero`, the return value 0) clears it before every test, so the original compares the target's card id with 0. Ruled at the merge: `NON_MATCHING` code behaves like the binary, so the C says `== 0` with a comment that the source very likely said 0x115.
- **Unit cut.** The handler tables interleave the two units (pairs `D_00424BD0[k]`, `D_00424CD0[k]`), and the first pairs are `func_003C12F0`-`func_003C1310` in `game_3B8680`: the file probably starts at or before `func_003C12F0` (perhaps at its caller `func_003C1000`) and runs through `func_003C3C10`, so the cut at `0x3C1330` and the one at `0x3C2C10` are guesses to revisit.
- **Nested inline helpers (level=4 test).** Written as the natural nested helper (`Terrain_bestElement` calling `Bonus_best` on the cell's bonus row), `Bonus_best` (a loop) stays an out-of-line call in `func_003C24C0` and `func_003C31E0` under `-inline level=4`, `level=8`, `all` and `deferred` alike, also with a parameter-only intermediate. Small probes (`worker_tools/game12/t3.cpp`) do inline the same shape from `level=2` up, and removing the neighbouring inlines (`Actor_level`, `Element_affinity`) or the direct use in `func_003C39D0` did not change the unit; the cause is not isolated. `configure.py` stays as it was; the call sites use the two one-level helpers `Bonus_best(Terrain_bonuses(...))`.
- **`func_0032B620`'s prototype.** It takes the result block first: `(UnkSlotState *state, UnkActor *actor, UnkActor *target, s32, s32, s16 x, s16 z)` (it writes bits at state+0x14 and reads `actor->info`; `func_003C1980` passes a stack block, the attacker and the target). `game_32B1C0` declared `(actor, pos, ...)`; its prototype and `func_0032C250` (which passes the attacker's own cell) now say the same as `game_3C1330`.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - A handler that returns a computed `s16` the game sign-extends (`dsll32`/`dsra32` 16) while constants go out plain returns `s32` with a cast on the computed value: `return (s16)(11 - rank);`; an `s16` argument the game re-extends at its use is an `s32` narrowed there (`(s16)value`). An unsigned pointer difference (`multu`, `srl`) is `((u32)p - (u32)base) / sizeof(T)`; `abs()` gives the game's inline `neg`/`movz` (`include/stdlib.h` defines it in C++ as MSL's inline over `__abs`). A loop helper called from another inline helper may stay out of line whatever the inline level (`Bonus_best`): call both from the function. (log: game12)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - `s16` sign-extended into fresh registers: `s32` parameters, `s16` locals; a computed `s16` return: `s32` with `return (s16)(...)`; `u8` masked then compared signed: `s32 id = (u8)arg;`. (log: game12, game14)
  - `multu`/`srl` pointer difference: `((u32)p - (u32)base) / sizeof(T)`; `abs()` from `stdlib.h` gives `neg`/`movz`; a ninth argument is `sd` at `0($sp)`. (log: game12, game13)
  - A loop helper called from another inline helper stays out of line (`Bonus_best`): call both from the function. (log: game12)
## alch4, 2026-11-06
- The typed lists' templates (alch3's `igTDataList<T>`, `igTDataStack<T>`, `igTObjectList<T>`, `igTNonRefCountedObjectList<T>`) now come from the generator: `template_base()` in `tools/alchemy_meta.py` picks the template from the parent and the instance's own slots, T from slot 0x58's `T::_Meta` (object lists) or, for data lists and stacks, by class name checked against slot 0x54's or 0x44's size (`DATA_LIST_ELEMENT`, `DATA_STACK_ELEMENT`; `igVec4fList` and `igQuaternionfList` share a meta-field type but not an instance, so `igQuaternionf` is a new type in `igTypes.h`). 81 generated headers moved onto the templates; `igTDataList<T>`'s members are defined in `igDataList.h` (`0x10FC20`, `0x116480` exact).
- `tools/alchemy_twins.py` reads `<>` names, names template vtables and their own-slot members (`vfuncXX__<instance>Fv`, 191 names), leaves their INCLUDE_ASM lines alone (the files keep `func_` names), and accepts template vtables in a constructor chain (adding T's header: MWCC instantiates at the end of the file, so a forward declaration in the list's header is enough). 97 typed-list `instantiateVtable`s linked and exact; `igCustomStateCollection` (93.3%) and `igDirectory` (0%, member destructors out of line) in SKIP. Members whose `T::_Meta` another file names `D_` (`igImage`, `igAnimationCombiner`) are left unnamed: their relocation could not match.
- Inline depth: `igPsx2CallStackTracer`'s chain is six inline constructors (89% at level 5, exact at 6); level 8 for every Alchemy unit, no function lower.
- Emission order: probes show MWCC puts template members after the file's functions in reverse order of first use (and asm stubs in source order before them), so `0x191160`/`0x191170` match the original's order only with `0x191180` from C as well, and `0x10FC20` (mid-unit in `alchemy_1027D0`) never in one file. They stay INCLUDE_ASM; their C copies (from the template) score in the objdiff base.
- `tools/cc.py` `dead_strip()`: (1) a weak data object (template vtable) is dropped while the unit's section of that kind is an assembly piece; (2) an INCLUDE_ASM stub of a template-named function takes the mangled name (other units' assembly uses it), and a weak C copy of it is dropped and made an undefined reference. Without (1) the image shifts; without (2) the link fails ("defined in discarded section" or a duplicate).
- igInfo's slots: `0x14C8A0` (0x58) takes a field name (`func_0015DB50(getMeta(), name)`) and returns the word at the field's offset; `0x14C7B0` (0x54) walks the meta's `igRefMetaField`s for one whose value is its second argument and passes it to `0x145B40` (first argument's type unknown). Not named: a slot name with unknown parameters would mangle wrongly.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Inline depth: Alchemy's constructor chains inline up to six constructors deep (`igPsx2CallStackTracer`: `igDataList`, `igTDataList<unsigned int>`, `igUnsignedIntList`, `igCallStackTracer`, own); every Alchemy unit is `-inline level=8`, the compiler's maximum (9 clips to 8), with no function lower than at 4. (log: alch4)
  - Emission order: MWCC emits template instances (vtables and members, weak) after all of a file's functions, in reverse order of first use. A member the original has mid-unit (`0x10FC20`, end of an original file) or in another order stays INCLUDE_ASM; `tools/cc.py` drops the C's weak copy and the template vtables the assembly supplies, and the member counts as matched through the objdiff base (ruling to alch4). (log: alch4)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Template instances come after a file's functions in reverse order of first use; one mid-unit in the original stays `INCLUDE_ASM` (`tools/cc.py` drops the C's weak copies). (log: alch4)

## igref1, 2026-11-06
- Survey (`build/tools-shared/worker_tools/igref1/survey_ref.py`, `survey_inst.py` over `asm/`): 57 calls store a zero byte to the stack in their delay slot; in Alchemy every one is a creating call whose result initialises an `igRef` without a count (25 of the 513 `instantiateFromPool` calls, 5 `0x11A840`); the game's 2.3 zero bytes are colour bytes, unrelated. 1,368 inline `+1`s; none follows a zero-byte call on the same object. Counted initialisations follow getters (virtual slots 0x50-0x60, `update`'s 0x54) and casts (`0x160B00`).
- 3.0b52 probes: `igRef(T*)` with `if (_ptr) addRef(_ptr);` gives `update`'s `sw v0; lw; beqz; +1` exactly; `igRef(T*, igTakeReference)` with the tag written out gives the zero byte as the default argument did; 2.3 emits nothing for the tag (`func_00317E90`, `func_003D5E40` exact either way).
- A third shape stays open: a member assigned from `instantiateFromPool` through a stack temporary that is neither counted nor tagged (`func_00110C20`, `func_00146750`: `sw v0, 0x3C(sp); lw s0, 0x3C(sp); +1; release old; store; release the temporary`). `member = igRef<T>(p, igTakeReference())` adds the zero byte; an inline function returning `igRef<T>` by value is not inlined under 3.0b52.
- Applied: the counting constructor and the explicit tag at the 7 take-over sites (found by compiling with the defaulted constructor removed); 6 written-out `addRef`s removed; `update__10igDataPumpFl` 96.98% to 97.92% (no zero byte; the test is left), its gate fingerprint refreshed (same finding). No other score changed.
- Headers: `igVisualContext` slots 0xD0-0x438 and `igMemoryPool` slots 0x64-0x16C from their vtables (the generator stopped early), signatures from game10 and game11 in both base and subclasses (`build/tools-shared/worker_tools/igref1/slots.py`, `slots_mem.py`). `alloc` takes an `unsigned short` align (`func_00319640`'s `andi 0xFFFF`). Views removed: `UnkRenderer`, `UnkVertexArray` (`game_31DE60`), `UnkApplyTraversal`, `UnkVisualContext`, `UnkDepthStateAttr`, `UnkAllocator`, `UnkRootPool`, `UnkTexture` (`game_317E20`; `igAttr` slot 0x58 takes the context, `slots_attr.py`); byte-identical, no score change.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - `igRef(T*)` adds a reference; `igRef(T*, igTakeReference())` takes one over and is written out where the original stores no count: a local set from a creating call (`instantiateFromPool`, `0x11A840`, `0x1F2690`) is never counted (3.0b52 stores the tag's zero byte in the call's delay slot; 2.3 nothing), one set from a getter or cast is counted with no zero byte. (log: igref1)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - `igRef(T*)` counts; `igRef(T*, igTakeReference())` takes over, for a local set from a creating call (`instantiateFromPool`; 3.0b52 stores the tag's zero byte, 2.3 nothing); getters and casts are counted. (log: igref1)

## game13, 2026-11-07
`game_2F8650` and `game_2F9AF0` (64 functions each, battle-screen script opcodes) turned to C. `game_2F8650`: 57 exact and linked (30 stubs), 7 `NON_MATCHING`. `game_2F9AF0`: 43 exact and linked, 2 exact behind `NON_MATCHING` for their handler-table templates (`func_002FA6D0`, `func_002FB070`), 17 `NON_MATCHING`, 2 left in assembly (`func_002FA910`, a 236-word input handler, and `func_002FB0C0`, a 180-word choice loop). Rows in `docs/hard-functions.md`.
- **Declaration order numbers the saved registers.** `func_002F93C0` was 13 words off with every order of its operand initialisers; declaring `s32 kind; s32 x, y, c, d; UnkBattleObj *obj;` and assigning `obj` first gives the game's `$s5` object and `$s1` kind. Initialiser order moves only the loads.
- **Operand types.** `s32 a = (u16)((op[2] << 8) | op[1]);` gives the `andi` at the definition and a second one at a `u16` parameter, as the game does (`func_002F8650`); a `u16` local loses the second. `func_0030A0A0` returns `s32` (its body returns words), so its callers' `andi 0xFF` before indexing is `objs[(u8)func_0030A0A0(op[0])]`; a `u8` return type drops the mask where the game has it, and also in `func_002F88F0`, where only the parameter masks.
- **Float operands.** `func_002F9020` matched only with the integers decoded first (`s32 ox = (s16)(...)`) and converted after (`f32 x = ox;`); initialising the `f32` locals from the expressions schedules the conversions early. Its z constant is 318.0 (0x439F0000), like game11's `func_0031CBC0`.
- **Stores after loads.** Where the game loads every operand before the first store (`func_002FA350`, `func_002FB000`), locals for the operands give it; with the expressions in the stores 2.3 stores each as soon as it is ready. `func_002FA2B0`'s single store after the branch is `mask |= flags` / `mask &= flags` then one store.
- **64-bit parameters.** `func_0030A320` takes a 64-bit value: the game zero-extends the 32-bit operand in `func_002F9EE0` (`(u32)(...)`) and sign-extends it in `func_002FB9F0` (plain `int`). A separate case is a byte zero-extended to 64 bits before it is masked or stored (`func_002F8A50`, `func_002FBDC0`): no spelling found (`(u64)`, `(unsigned long)`, `u32`/`u64` locals), as game11's `func_0031C4C0`.
- **Implicit assignment.** `func_002F8C10` is `*dst = *src` of a side record; the record holds eight 8-byte cells whose `operator=` is out of line at `0x2F8DE0` (now `__as__11UnkSideCellFRC11UnkSideCell`, exact as a member function defined after the opcode). The copy itself misses: 2.3 unrolls the eight calls and the `s16[5]` tail.
- **Bitfields.** `func_002F9890` reads a 9-bit card id with `dsll32 17; dsrl32 23` (bits 6-14): 2.3 allocates `u16 lo:6, id:9, hi:1` from bit 0. The option bytes at `D_00493370` are `u8` bitfields the same way (byte 1 bit 5 is `dsll32 26; dsrl32 31`); assigning a constant to one gives the game's `andi v0, zero, 1` form.
- **Get-or-create.** The side text buffers (`func_002FB870`, `func_002FB930`, `func_002FB9F0`) share an inline helper; its early-return form gives the game's block order (create block after a `b` over it). All three still keep `i` instead of the game's scaled `i * 4` across the call.
- **Bugs kept.** `func_002F8B90` advances `D_0048FD40` instead of `D_0048FD9C` (handbook section 7).
- **Tools.** `build/game13/gen.py` writes a unit's C from a header file and fragment files in address order (sections `//@ NAME [nm]`), so fragments stay editable; `vary.py` tries line-range variants of one function and `perm.py` declaration orders (keep it to 4 or 5 lines: 7 lines took over 3 minutes and had to be stopped). Copies in `build/tools-shared/worker_tools/game13/`.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - Saved registers follow declaration order: a local assigned first but declared last takes the highest `$s` register (`func_002F93C0`: declare `kind; x, y, c, d; obj;`, then assign `obj` first). (log: game13)
  - Script operands: an `s32` local holding `(u16)(...)` or `(s16)(...)` gives the game's mask or sign-extension at the definition and again at a narrow parameter (`func_002F8650`); a `(u8)` cast on an `s32` call result used as an index gives its `andi 0xFF` (`func_0030A0A0`). Decode to integers first and convert after (`s32 ox = (s16)...; f32 x = ox;`, `func_002F9020`). (log: game13)
  - Operands read into locals before a run of global or member stores keep the game's loads-then-stores order (`func_002FA350`, `func_002FB000`); a set-or-mask with one store is `mask |= p->flags; p->flags = mask;` (`func_002FA2B0`). (log: game13)
  - A get-or-create helper whose existing-object path branches over the creation is an inline with an early `return` (`UnkBattleMgr_text`). `if (!(f < 0.0f)) return g();` keeps the game's block order (`func_002FB440`). A ninth argument goes on the stack (`sd` at `0($sp)`, `func_00378140`). (log: game13)
  - A 32-bit value passed to a 64-bit parameter: `dsrl32` means an unsigned argument (`(u32)(...)`, `func_002F9EE0`), `dsra32` a plain `int` (`func_002FB9F0`). Bitfields fill from bit 0 (`u16 lo:6, id:9, hi:1` reads bits 6-14). (log: game13)
  - An out-of-line `operator=` that a class's implicit assignment calls is a member function defined after its first use, named in `config/symbol_addrs.txt` (`__as__11UnkSideCellFRC11UnkSideCell`, `func_002F8C10`). (log: game13)
  - Not reachable in 2.3 (new, game13): a loaded byte zero-extended to 64 bits (`dsll32/dsrl32 0`) before use (`func_002F8A50`, `func_002FBDC0`, as game11's `func_0031C4C0`); `nop`s after `mtc1` and between `div.s` and a call (`func_002F8950`, `func_002FB390`); `div1`/`mflo1` (`func_002F9210`). (log: game13)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Saved registers follow declaration order: assigned first, declared last takes the highest `$s` (`func_002F93C0`). Long straight-line builders still come out reversed. (log: game13, game6)
  - Bitfields fill from bit 0 (`u16 lo:6, id:9, hi:1`). Read `lhu`, written `sw -1`: a union; a handle used as an index without `andi`: a `u32` local. (log: game13, game4)
  - Script operands: an `s32` local holding `(u16)(...)` masks at the definition and again at a narrow parameter; `(u8)` on an `s32` index gives `andi 0xFF`. (log: game13)
  - Get-or-create with the create block branched over: an inline with an early `return` (`UnkBattleMgr_text`). (log: game13)
  - An out-of-line `operator=` called by an implicit assignment: a member defined after its first use, named in `config/symbol_addrs.txt`. (log: game13)

## game14, 2026-11-07
`game_309F50` turned into C (yaml `asm` to `c`, `configure.py --split`), and more of `game_312140`.
- **Units.** `game_309F50` (64 functions): 26 exact and linked, 26 `NON_MATCHING`, 12 not written (`func_0030AE40`, `func_0030B290`, `func_0030BBE0`, `func_0030BFD0`, `func_0030C750`, `func_0030CC60` (1,801 words), `func_0030EBA0`, `func_0030F040`, `func_0030FB00` (1,196 words), `func_00310DB0`, `func_003113E0`, `func_00311EB0`). `game_312140`: 21 exact and linked (7 before), 12 `NON_MATCHING`, 17 not written (the Alchemy scene and data-pump walks `0x312150`-`0x3147C0` but `0x312F30`/`0x3132A0`, `0x3161F0`, `0x316A20`, `0x3170D0`-`0x317B10`).
- **Local views.** The unit keeps its own view of the 2D layer `D_004FE0D0` (`UnkLayer`: `units` at 0x0000, `models` at 0x1400, the unit's position at 0x00, `parent` at 0x34, the channel values at 0x94/0xA0/0xAC/0xB8, `model` at 0xBC; the model's key at 0x04 as a 4-byte struct `UnkLayerKey`), modelled on `game_317E20`'s `UnkModelSet`/`UnkUnit`.
- **Levers.** By-value 4-byte class argument (`UnkMsgInfo`, the 5th argument spilled to its home and copied with `lw`/`sw`) with a member copy; `!(p == NULL)` as `bool`; `s32` parameters with `s16` locals; `s32 id = (u8)arg`; `u16 high = x << 8; value += high;` (the game's `andi`); `mem = op_new(); obj = mem; if (mem) obj = ctor(mem)` everywhere (game6's form); the vertex format setters as inline members taking a `bool` from a boolean ternary; one inline cast per class reading the meta after the null test; `UnkRef`'s copy constructor for smart pointers returned by value; an explicit byte-to-word pack for colours.
- **Failures.** `func_0030BBE0` (the message table's constructor) needs `UnkMsgInfo`'s empty constructor inlined into the array loop; 2.3 calls `__construct_array`. `memcpy` arguments come out source first (`func_0030B790`, `func_0030B830`). Loops miss on mechanisms 3/4 as expected; `func_00317CB0`'s `__divdi3` is hoisted out of its loop by 2.3. Struct copies of float vectors load last member first in the game (`func_003155B0`).
- **Gates.** Build OK; equiv WARNs on the template, loop-guard and addressing differences listed in the report as proposed known findings.
- **Digest wording before docs3 (2026-11-07)**, kept here when the digest was cut to one short line per lever:
  - A 5th argument spilled to its stack home and copied with `lw`/`sw` is a 4-byte class passed by value; a member copy (`infos[g].value = info.value`) keeps the word copy, a struct assignment copies through `f0` (`func_0030BE00`). `!(p == NULL)` returned as `bool` gives `xor; sltiu; xori` (same function). (log: game14)
  - `s16` parameters the game sign-extends into fresh registers before the first load are `s32` parameters with `s16` locals (`func_0030B8F0`); a `u8` parameter the game masks then compares signed (`andi; bltz; slti`) is `s32 id = (u8)arg;` (`func_0030A0A0`). (log: game14)
  - An Alchemy bit setter that materialises a bool (`li 1; movz; beqz`) and read-modify-writes a stack word is an inline `void set(bool on) { if (on) v |= m; else v &= ~m; }` called with `(flags & m) ? true : false`; a multi-bit field is two statements, `v &= mask; v |= n << 16;` (`func_00316540`). (log: game14)
  - A type test the game repeats inline reads the class's meta after the null test: one inline per class (`UnkGroup_cast`); a helper taking the meta as an argument loads it first. A smart pointer returned by value gets the game's hidden-pointer copy from a copy constructor `object(other.object) { if (object) object->refCount++; }` (`func_00315A60` and its twins). (log: game14)
  - Words packed from bytes (`lbu` 1, 2, 3, 0, then `or` chains and one `sw`) are an explicit `r | g << 8 | b << 16 | a << 24` into a `u32`, not a struct copy (`func_003155B0`). (log: game14)
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - A 5th argument spilled and copied `lw`/`sw`: a 4-byte class by value; a member copy keeps the word copy (`func_0030BE00`). (log: game14)
  - Inline type tests read the meta after the null test: one inline per class (`UnkGroup_cast`); a helper taking the meta loads it first. Smart pointer by value: copy constructor with `if (object) object->refCount++;`. (log: game14)

## types2, 2026-11-07
One header for the 2D layer, and `game_312140` on the shared `igRef`.
- **Header.** `include/game/layer2d.h` has `UnkLayer2D` (was game10's `UnkUnitMgr`, game11's `UnkModelSet`, game14's `UnkLayer`, game_36EB00's `UnkBank0`), `UnkUnit` (with game14's `UnkLayerUnit` and game_36EB00's `UnkBankEntry`), `UnkModel` (with `UnkBankRecord`), `UnkModelRecord`, `UnkChannel` (with game10's `UnkColorNode`), `UnkRGBA`, `UnkUnitBlock`, `UnkLayerVec4`/`UnkLayerVec2` (game11's `UnkVec4`/`UnkVec2`, renamed because eight other units define their own `UnkVec4`), and `extern UnkLayer2D *D_004FE0D0`. Four units use it: `game_31DE60`, `game_317E20`, `game_309F50`, `game_36EB00`. The build stayed byte-identical at every step; no score moved.
- **Field names.** game10's `unk38`/`flags48`/`unkBE`/`unkC0`/`unkD4`/model `id` are game11's `key`/`flags`/`record`/`layer`/`value`/`key`; game_36EB00's entry 0x30 is `dirty`, 0x38 the `key` (its address goes to `func_0031FDB0`), 0xC4/0xC8 the scroll, and its record 0x40/0x46/0x4E are the model's `bpp`, `widths[0]`, `heights[0]` (`func_00370970`: the first texture's size in bytes).
- **Channels.** A channel's word at 0x08 is the parent channel that `func_0031F830` scales by (game10's `UnkColorNode::parent`), not a value: `func_00311C20` now takes `UnkChannel *color`, and `func_003711D0` (which stores the same word into bank kinds 1 and 2 too) casts its `s32 value` for kind 0 until those banks have types. Bank kind 1 (`D_005032D0`) has four 12-byte channels at 0x50 by the same stride (its 0x58/0x64/0x70/0x7C).
- **Stays local.** The layer functions' prototypes: units disagree on argument types (`func_0031D990` takes `s32` in game11 and `u16` in game_36EB00; `func_0031D7E0`'s key and data pointers differ), so they are left in the units for a later pass. game14's `UnkLayerKey` stays as the type of `func_00311D40`'s two locals (a NonMatching struct-copy attempt).
- **igRef.** `game_312140`'s `UnkRef` is gone: `UnkRefObject` now derives from `igObject` (keeping only its slots from 0x54), and every holder is `igRef<UnkRefObject>`: creating calls with `igTakeReference()`, `texture(NULL)` as the default constructor, the counted `attr->material = material` through `operator=(T*)`, the hidden-pointer returns through igRef's copy constructor. Byte-identical; `func_00317000` (a discarded returned ref) went from 89.2% to 91.7% with igRef's destructor. igRef has no take-over assignment, so `func_00315820` and `func_00315BC0` still release the old object by hand (`igRef<UnkRefObject>::release(old)`) before storing a created one in `_ptr`.
- **Name.** `D_004FE0D0` should be `g_layer2d`, not `g_unitMgr`: it owns the models as well as the units, game11's unit (constructor, destructor, frame) treats it as the layer the renderer's layer lists draw, and the glyph sets and sounds put units on it.

## game15, 2026-11-07
`game_2DF9B0` and `game_2E1850` (64 functions each, battle opcodes on the actors, the turn and the attack) turned to C. `game_2DF9B0`: 48 exact and linked, 16 `NON_MATCHING`. `game_2E1850`: 58 exact and linked, 6 `NON_MATCHING`. Rows in `docs/hard-functions.md`; the opcodes in the handbook (3.1, and section 7 for four absolute jumps).
- **Returns per branch.** Nearly every jump handler has `li v0, 1` inside each branch: written with a `return 1` per branch they match, with an if/else and one `return 1` they miss by the whole tail.
- **Unfolded field offsets.** Where the game computes `&D_004FEA30[i]` and then loads `0x130(reg)`, a pointer local gives it; indexing the array and taking the member folds the member offset into the `%lo` relocation. `func_002E25E0` needs two such locals (`dst`, `src`) even though the branches after it index the array again.
- **Argument order around a 64-bit division.** `func_002DFB40` passes `frames * 1000000000 / 60` (an inline `Script_frameTime`, also in `func_002DFBE0`) between two byte operands; the game loads the first operand and the object's address into `$s0`/`$s1` before calling `__divdi3`. Only locals assigned before the call give that; in the call 2.3 evaluates the division first. Its 64-bit parameter is passed without truncation (`paddub a2, v0`), so `func_002AA7D0` takes an `s64`.
- **Operand types.** `s32 code = *op;` (not `u8`) avoids 2.3's extra `andi 0xFF` when the byte is tested with `& 0x80` and used as `& 0x7F` (`func_002E0CD0`). `s32 kind = code & 0x7F;` declared between the byte and the `u8 neg = (code & 0x80) ? 1 : 0;` local gives the game's schedule in `func_002E2710`/`func_002E2860`; `func_002E2710`'s single test is a one-case `switch` (`beq` then `b`), and so is `func_002E1A70`'s (`case 0x1E:` with its own `return`, the `+2` after the switch); an `if` in any order keeps the `+2` block in place.
- **Known mechanisms that remain.** `multu`/`mfhi` without `nop`s (`func_002E0390`, `func_002E0470`, `func_002E1680`, `func_002E1E80`; `div`/`mflo` in `func_002E1C80`), inline `cvt.w.s` (`func_002DFBE0`, `func_002E1860`), narrow unsigned compares and loops tested at the top with `slti` on a masked counter (`func_002E0110`, `func_002E0230`, `func_002E0540`, `func_002E0C80`, `func_002E1B00`, `func_002E2230`). New, with no spelling found: a case constant's register reused for `= 1` (`func_002E2440`, `func_002E0540`, `func_002E0DA0`), 0.0f stored from the live compare register (`func_002DFF50`, `func_002DFBE0`), and `D_0048FF30` reloaded after a word store to `D_004906C0` (`func_002E06D0`).
- **Prototype.** `func_0032C290` is called with five arguments (`a3` the attack id, `t0` 0) where `game_32B1C0` defines three; the units declare five locally. The behav HIT on `func_002E1080` is `$t1` at `func_0032C250`, a leftover of the bitfield stores (the callee reads only `$a1`).
- **Tools.** `build/game15/repl.py FRAG BLOCK` replaces whole `//@` sections of a fragment from a block file; `setnm.py FRAG UNIT` marks every non-exact section ` nm` after a build; `vary.py` now retries its restore when Windows holds the file. Copies in `build/tools-shared/worker_tools/game15/` with game13's `gen.py`, `fdiff.py`, `vary.py`.
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - A constant reused from the register of a case compare (`andi a0, v1, 1` for `= 1`, `func_002E2440`, `func_002E0540`, `func_002E0DA0`). (game15)
  - A float 0.0f stored from the live compare register (`swc1 $f0` where 2.3 stores `sw zero`, `func_002DFF50`). (game15)
  - A handler whose `li v0, 1` sits inside each branch returns in each branch (`if (c) { ...; return 1; } ...; return 1;`); an if/else with one `return 1` after it puts the `li` in the final delay slot. Most of `game_2DF9B0`'s jumps needed it. (log: game15)
  - A field read through an array element whose offset is not folded into the address (`addiu base` then `lw 0x130(reg)`) is a pointer local: `UnkActor *actor = &D_004FEA30[i]; actor->info->...` (`func_002E0630`, `func_002E2340`, `func_002E25E0`); `D_004FEA30[i].info` folds 0x130 into the `%lo`. (log: game15)
  - Arguments the game loads into saved registers before an inlined 64-bit division (`__divdi3`) are locals assigned first: `u8 a = D_0048FDA3; UnkFlagsObj *obj = &D_00486550; f(obj, a, Script_frameTime(x), b);` (`func_002DFB40`); written in the call, 2.3 evaluates the division first. (log: game15)
  - A byte tested with `& 0x80` and used as `& 0x7F` without `andi 0xFF` is an `s32` local (`s32 code = *op;`, `func_002E0CD0`); a switch on `code & 0x7F` scheduled before the other operand's test takes an `s32 kind = code & 0x7F;` declared before it (`func_002E2710`, `func_002E2860`). A `beq` to a block with a `b` over it to the rest is a one-case `switch` (`func_002E1A70`, `func_002E2710`; accepted, game15 ruling). (log: game15)

## igref2, 2026-11-07
The shared `igRef`'s open cases (short lane).
- **Release, then create.** The original releases the held object *before* the creating call and then stores the result uncounted (`func_00315BC0`: `lw a0, 0x48(sp)`, the release, then `jal instantiateFromPool__13igTextureAttr`, `sw v0, 0x48(sp)`). An assignment cannot give this order: its argument, the creating call, runs first (a probe `assign(T*, igTakeReference)` put the call first; `texture = NULL;` then a store of `_ptr` adds a `sw zero` in the call's delay slot). In Alchemy the pool argument is computed before the release (`func_001A92C0`: `func_00160E30`, release, `instantiateFromPool__12igVertexData(pool)`). `build/igref2/survey_rel.py` (copy in `build/tools-shared/worker_tools/igref2/`) counts the sites that release a slot, call a creator and store `v0` into that slot: 70 in Alchemy (`instantiateFromPool`), 23 in the game, 4 with `func_00341600` (the game's `ssBlendFunctionAttr` creator), 2 with `func_0011A840`.
- **Applied.** `igRef<T>::instantiate(igMemoryPool* pool) { if (_ptr) release(_ptr); _ptr = T::instantiateFromPool(pool); }` (`include/alchemy/igObject.h`). `func_00315BC0` now holds and returns an `igRef<igTextureAttr>` and calls `texture.instantiate(NULL)`; exact as before, its written-out release gone, game_312140's `UnkTextureAttr` view removed (`_texId` at 0x24). `func_00315820` keeps its written-out release: `instantiate` needs the class, and `func_00341600` is not yet named `instantiateFromPool__19ssBlendFunctionAttrFP12igMemoryPool`. With a stand-in class the form gives the same code as now (the same 10 saved-register words).
- **Third shape.** A member set through a counted assignment from an untagged take-over temporary (`func_00146750`, `func_00110C20`: `sw v0, T(sp); lw s0, T(sp); +1; release old; store; release T`) comes from a take-over temporary whose tag is *default-initialised*: `igTakeReference take; _file = igRef<igFile>(igFile::instantiateFromPool(pool), take);`. The zero byte of the other 25 Alchemy sites is the value-initialisation of `igTakeReference()`. A named static tag also gives no byte at the call (and adds a static initialiser); a by-value inline return (`makeRef`) is not inlined under 3.0b52. A probe of all of `func_00146750` (`p2.c`, a stand-in owner with `igRef<F>` at 0x64 and the pool at 0x114, the unit's flags) equals the original, 147 of 147 words (`cmpasm.py`). Not applied: it needs a ruling and `igIGBFile::_file` as an `igRef` in the generated header.
- **`func_00110C20`** (in `alchemy_1027D0`, alch5's, not touched): it releases `_member` at 0x30 without clearing it, then computes the pool (`func_00160E30(this)`), creates an `igPrimLengthArray`, and assigns it through the third shape, which releases the same old object again (a double release of the old array, if the counts are as read).
- **`update__10igDataPumpFl`**: the ruled `bool mismatch = !func_0015DE80(...); if (mismatch) return false;`, 99.06%; known entry refreshed (`f48fa1f2715d`).
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - "Release the held object, then call the creator, then store" (no count, pool argument computed first) is `ref.instantiate(pool)` on an `igRef<T>` of the created class: 70 Alchemy sites, 27 game ones. A counted member assignment from an untagged temporary (`sw; lw s0; +1; release; store; release temp`) is a take-over temporary with a default-initialised tag (`igTakeReference take;`, no zero byte), pending a ruling. (log: igref2)

## types3, 2026-11-07
One `include/game/battle.h` for the battle's shared state replaces the local views of eight units (`game_2DF9B0`, `game_2E1850`, `game_2F9AF0`, `game_32B1C0`, `game_341B00`, `game_35A270`, `game_35A5E0`, `game_3BC880`). Every exact function stayed exact (score 0 worse).
- **Types.** `UnkSlotState` (0x1C, the side states `D_004FE10C`/`D_004FE128`; 0x06 is `damage` as game12 named it), `UnkAttackFlags` (`D_004FE148`), `UnkPlayer`, `UnkBattleState` (`D_0048FDE0`: card records at 0x3A0, players at 0x8C8, AI settings at 0x948, the 400 records at 0x19F8), and the manager `UnkBattleMgr` with `UnkBattleSide`, `UnkBattleCursor`, `UnkBattleObj`, `UnkBattleMsgs`, `UnkBattlePanel` and `UnkPanelText`. The split-named members (`D_004FE112`, `D_004FE11E`, `D_004FE120`, `D_004FE13A`, `D_004FE13C`, `D_004FE149`, `D_004FE14A`) stay their own externs in the header, so relocations keep their symbols.
- **Overlap.** The second player record (0x91C-0x96F) and the AI settings from 0x948 share bytes. Both layouts come from exact code, so the header puts them in an anonymous union (`D_0048FDE0.players[i]`, `D_0048FDE0.ai.params[i]`); one of the two readings is probably wrong.
- **Manager.** game6's `ids[84]` are game13's `objs[84]`: `func_00305E80(mgr, obj)` returns the `UnkBattlePanel` (game6's `UnkBattleUnit`, whose 0x1A2C/0x1A2E are the window size). The side's 0x0C is a `u16` (game_341B00 `lhu`); `func_002FACC0` loads only its low byte (`lbu`), written `(u8)side->base` (provisional, for a ruling).
- **Prototype.** `func_0032C290(state, actor, other, attack, arg4)` is defined with the five parameters its callers pass and still matches (the unused `a3`/`t0` don't change the tail call).
- **Left.** `game_2F8650`, `game_309F50` and `game_317E20` (protos1) keep local views of the manager, the side record or `D_004FE0E0`; `ai.h` keeps `UnkBattle`, no longer used by game_3BC880. `UnkPanelText` and the `UnkPacket`s of game_341B00, game_35A270 and game_35A5E0 are one type (game_309F50's `UnkTextBuf`), for a message header.

## protos1, 2026-11-07
Shared prototypes for the 2D layer's functions; `func_0031D7E0`, `func_0031D990` and `func_002B4E30` stay declared in their units, and the out-of-line `igRef` members keep their `func_` names.
- **Shared.** `include/game/layer2d.h` now declares the 20 layer functions that two or more units declared (`func_0031C4C0`-`func_0031D490` on units, `func_0031D580`, `func_0031D610`, `func_0031DC70`, `func_0031EAB0`, `func_0031F010`, the four channel functions and `func_0031FDB0`), with the defining unit's types. game_2F8650 dropped its `UnkModelSet` view for `UnkLayer2D`; `func_0031DC70`'s unused first parameter is the layer (`UnkLayer2D *`, as game_31DE60 calls it); `func_0031FDB0` stores an `s32` (`*slot = value`, a unit key or a channel word; game_36EB00's kind-1 channel word at 0x78 is now `s32 unk78[4]`); game_36EB00's kind-0 colour local is an `UnkRGBA`, and its 14-float buffer goes to `func_0031D1F0`/`func_0031D2A0` as `(UnkLayerVec4 *)values` (bank kind 1 shares the buffer). Byte-identical, 0 worse. game_2F9AF0 (not in this lane) still declares `func_003200A0` with `UnkColor *`.
- **`func_0031D990`'s index (not settled).** The definition scales the index with no mask (`sll a1, 2`), and so do the callers in game_2F8650 (`u8 + 0x34`), game_309F50 and game_317E20 (loop index); game_36EB00 passes `u16` handles straight from `lhu`. 2.3 matches game_36EB00 only with a `u16` parameter (with `s32` it re-masks the `u16` local or field: `func_003722A0` and `func_00372D30` drop from 100% to 98.4%/98.1%, six more lose 1-7 points, even with an `s32 handle` local in `func_00370A90`), and the other units only with `s32` (with `u16` the callee gets an `andi` on entry, a behav_check HIT in `func_0031D990`, and `func_002F9890`, `func_00311D40`, `func_0031D610`, `func_0031DAF0` lose 0.5-1.3 points). One prototype costs gates either way, so the units keep their own declarations.
- **`func_0031D7E0`'s data (not settled).** The definition's `u8 *data` (it goes to `func_0031B730`) makes game_36EB00's `func_00371350`, which passes a null data pointer, schedule `a1`/`a3` differently (95.4% to 93.9%; `0` and `NULL` give the same); its old `s32 arg3` matches. game_36EB00 would also need `(s32 *)` casts for its `u32` sound ids, which bank kinds 1 and 2 share.
- **`func_002B4E30`'s count (not settled).** `u32 base, u32 target, s32 mode` hold for every caller. `count` does not: game_31DE60's six callers and game_32E630's `func_00331060` mask a `u16` local again at the call (`andi t1, s2, 0xFFFF`), which 2.3 gives only for a `u16` parameter (with `s32`, seven functions lose 2-4 points); game_317E20's `func_0031D0B0` passes `(packed & 0xFF) + 1` with no mask, which 2.3 gives only for `s32` (with `u16`, 82.6% to 78.6% and an equiv WARN, also with a `u16` local). The game's compiler probably drops masks of values with a known range and 2.3 does not. A shared `u16` prototype in `include/game/anim.h` costs one function (`func_0031D0B0`) and one equiv WARN, the smallest cost; left for a ruling.
- **Out-of-line `igRef` members (blocked).** The scene constructor `func_00320A10` (assembly) passes `func_00321460` with `func_00227E90` to `__construct_array` for `attrSets` (`igRef<igAttrSet>`), and `func_00321450` with `func_003213D0` for `attrs` (game10's `igRef<igFrustCullTraversal>`; the unit still types it `igRef<UnkAttr>`). Naming them needs the C to emit `__ct__17igRef<9igAttrSet>Fv` and the like, and nothing in the unit does: 2.3 rejects an explicit member instantiation (`template igRef<igAttrSet>::igRef();`: declaration syntax error), and `template class igRef<igAttrSet>;` emits no constructor (igRef's members are inline in the class), so the link fails on the renamed symbol. The ways in are the scene constructor and destructor in C with member arrays (the compiler then emits the members itself, perhaps at the file's end: alch4's rule), or out-of-class member definitions in `include/alchemy/igObject.h` (igref2's file). game_317E20's twins `func_00319570`/`func_00319580` construct and release `UnkSlotSet::slots` (pools made by `igArenaMemoryPool::instantiateFromPool`); their `T` (`igMemoryPool` or `igArenaMemoryPool`) is not proven.

## alch5, 2026-11-07
`alchemy_1027D0` (the visual attributes): 150 small non-twin functions exact, 124 of them linked (the attribute slot functions in `0x10F180`-`0x115950`, igGeometryAttr's `setIndexArray`/`getPrimLength`, igTextureAttr::getImage, igGeometrySetAttr::setVc), 26 behind `NON_MATCHING` for their data (21 field setups, the module-init flag `func_001027D0`, and igBlendFunctionAttr's and igTextureFunctionAttr's 0x2C/0x60 with their cached context extensions).
- Slots. The attribute classes override igAttr's placeholders, so a slot's signature is set in igAttr and in every subclass that redeclares the placeholder (else the old `vfuncXX()` becomes a new virtual and shifts the vtable): `build/alch5/t/sig.py SPEC` does that over the class tree, marking lines `/* hand: alch5 */`; the context's getters got return types in igVisualContext and igPsx2VisualContext (return types do not change the mangled names). A setter of one field is named `set<Field>` (igref1's `setEnabled`); other slots keep `vfuncXX` with their signature. A first run of sig.py replaced igref1's named `freeTexture` (slot 0x200) and broke `game_317E20`; sig.py now keeps named declarations.
- Base calls. `igBlendFunctionAttr::vfunc5C` and the texture attributes' 0x40/0x5C are `igAttr::vfunc5C(...)` and `igAttr::vfunc40()` direct calls; `_unitID` (int) passes to the short parameter with `lh`, `_blendMatID` (unsigned short) too.
- Matrices. `igMatrix44f m; context->vfunc334(index, m); setM(m);` gives the identity call, the virtual read and the virtual setter in order; `setM` is `_m = m` through igMatrix44f's `operator=` (`0x1D9F90`).
- Counted members. `_vc = NULL;` (igRef `operator=(T*)`) gives igLightAttr/igRenderListAttr/igTextureAttr's release then clear; `_vc = vc;` gives setVc's count, release, store.
- Field setups. `build/alch5/t/genfields.py` reads the four tables from the data pieces (the splitter shows some pointers and ints as `.asciz`; the script decodes the raw words); the enum ones take a `static int` default, `func_0013F9F0` and `_getMetaEnumFunction`, the bool ones `func_001375E0(field, true)`, igTimeAttr's `func_0014DDE0(field, 0)` (long), igGeometryMaskAttr's `func_0016DF50(field, 0xFFFFFFFF)`; igTimeAttr's factory is `igLongMetaField::instantiateFromPool` cast to `igMetaFieldFactory` (alch3's accepted cast).
- Splits. `0x114230`, `0x114F20` and `0x115010` each hold two functions: the second (`0x114250`, `0x114F40`, `0x115030`, all `_cachedUnitID = _unitID`) is a field callback that the field setups store at field + 0x30, named `D_` in the asm. `D_0011B460`, the factory in igAttr's field setup, has no function symbol either. They need function entries before their setups and the three 0x74 slots can be written.
- Apply slots: see hard-functions (qualified-call probe). The igMetaObject `_id` at 0x08 is the attribute index igAttr caches.
- Left in the unit: about 210 small functions, mostly the apply family, out-of-line inline copies, the func_-named role copies the game files call (`0x103AC0`, `0x103FF0`, `0x104280`, `0x104510`, `0x108CB0`), thunks (`0x105090`, `0x105D40`, `0x108430`, `0x108440`, `0x10E2C0`, `0x10E2D0`) and field callbacks.
- Out-parameters. Context getters that fill several values take pointers to locals declared in one line in argument order (`bool red, green, blue, alpha;`, `int x, y, w, h; float nearZ, farZ;`): the stack slots then fall in the original's descending order. An in-out value is a local initialised from the field (`IG_GFX_TEXTURE_COORD_SOURCE mode = _mode;`). Two getters stored in the reverse order of their calls need a local for the first (igFogAttr's far value); a vector getter takes `igVec4f&` to a declared local, copied member-wise.
- Apply probe: an `extern "C"` call `func_001BD1D0(context, _enabled)` reproduces igAlphaStateAttr's apply exactly, a qualified member call does not (it reads the field before moving the context); not committed, waiting for a ruling.
- Context extensions. igBlendFunctionAttr and igTextureFunctionAttr keep a file-static `igContextExt*` (`"igBlendEquationExt"`, `"igMultiTextureExt"`) looked up by name through igContext slot 0x60 on the first read-back (0x60) and cleared in 0x2C once `func_0015D920(getMeta(), true)` (the live instances of the class and its subclasses) is 0. Statics named in the C need no symbol entry: objdiff matched them as it did `func_0018D5C0`'s flag.

## msgs1, 2026-11-07
One header for the messages, byte streams, text windows and glyph sets (`include/game/message.h`), and the last local views of `battle.h` gone; every exact function stays exact.
- **Types.** `UnkTextBuf` (was battle.h's `UnkPanelText` and the `UnkPacket` of game_341B00, game_35A270 and game_35A5E0), `UnkTextLine`, `UnkGlyphSet`, `UnkTextWindow` (was `UnkBattlePanel` in battle.h and game_2F8650), `UnkMsgInfo` and `UnkMsgTable` (was `UnkBattleMsgs`) now live in `message.h`. The window's names merge both views: 0x1A20/0x1A22 `x`/`y`, 0x1A2C/0x1A2E `width`/`height`, 0x1A30/0x1A32 `scaleX`/`scaleY`, 0x1A3C `timer`, 0x1A4C `speed`. `battle.h` includes `message.h`; the manager's 0x3884 is `UnkMsgTable *` and its two buffer tables are `UnkTextBuf *`.
- **Prototypes.** `message.h` declares game_309F50's functions with game_309F50's types, except the ones whose callers need another view (protos1 ruling, mechanism 1). `func_0030A2E0`: the definition takes an `s32`, the callers in game_2F9AF0, game_341B00, game_35A270 and game_35A5E0 a `u16` (they mask with `andi 0xFFFF`; with the `s32` prototype 12 functions of game_341B00 and `func_0035A270` lose 1-17%). `func_0030BEF0` (`msg_get`): the definition's `n` is `s32` (a `u16` loses `func_0030BEF0` itself, 100% to 85%), game_2F8650's exact `func_002F8650` needs `u16` (97.6% with `s32`); game_341B00 and game_35A270 keep `s32` (their NonMatching functions get worse with `u16`), all with the `UnkMsgTable *` table now, none with `void *`. `func_0030A050`/`func_0030A0A0`/`func_0030A170` stay in game_2F8650 (`func_002F9020` and `func_002F9360` exact only with `u8 ref`, `s32` return, `u8` slot) and in game_309F50. `func_0030BE00` stays a view in game_2F9AF0, whose NonMatching `func_002F9B30` passes a 4-byte union `UnkMsgKey` (94.1% against 90.0% with `UnkMsgInfo`).
- **`func_0030B830` takes four arguments.** Its callers in game_35A270 set `a3 = 0`; the body (NonMatching) never reads `a3`, so the prototype and the definition have an unused fourth `s32`.
- **battle.h's objects and sides.** `UnkBattleObj` has game_2F8650's and game_309F50's fields (x, y, 0x30 change bits, 0x34 base, 0x38 flags, 0x40 the layer-unit parent of game_317E20's `func_0031D4C0`, 0x13B0 kind); `UnkBattleSide` takes game_2F8650's full layout, so 0x02 and 0x04 are `u16` (its exact copy `*dst = *src` needs them; the 2-byte `memcpy` of `func_002FAE70` agrees). `UnkBattleState` gains the flags at 0x04 (game_317E20's `D_0048FDE0[(first >> 3) + 4]` is now `D_0048FDE0.flags[first >> 3]`, same code) and 32 `UnkBattleCard` at 0x198 (game_2F8650's `UnkGameState`). game_309F50's `UnkTextObj` and its manager view are gone; `func_00309F50`/`func_0030A030` take `UnkBattleObj *`.
- **Fingerprints refreshed (finding text unchanged, checked against a build with the old `u8` side fields):** `func_002FAE70` equiv `08e5d29cca80` to `6fcaad72d7ed`, behav `f931c4326ded` to `867ad7ed859a`. The function went from 91.32% to 91.51%.
- **One NonMatching function lost 0.12% (open; the gate's only worse line).** `func_002F9210` (92.23% to 92.11%): with the typed `D_004FDFD0->msgs->windows[func_00305E40(D_004FDFD0, obj)]` the index shift comes before the two table loads, where the game and the old code (`((UnkBattleMsgs *)D_004FDFD0->unk3884)->panels[...]`, a cast of a `void *` member) load the manager first. A `(void *)` cast round trip brings the old code back, which is not natural C. An index local (`s32 i = func_00305E40(...)`) gives the game's four lookup instructions exactly but scores 89.8%, because the pre-existing register and `div1` differences (hard-functions row) shift objdiff's alignment. Ruling wanted: accept the 0.12%, or take the index local (closer code, lower score).
- **Not done.** game_309F50's `UnkGlyphNode`/`UnkGlyphList` are game_341B00's `UnkIntNode`/`UnkIntList` (`func_00341C30`-`func_00341CB0`); one type for them is a later step. The glyph-unit functions `func_00311C20`/`func_00311EB0` stay declared in game_309F50 (they take layer2d types).

## alch6, 2026-11-07
`alchemy_1C9820` (volumes, math helpers, math meta-fields): 148 small non-twin functions exact (193 -> 341 of 510), 136 linked and 12 behind `NON_MATCHING` for their data (the module-init flag `func_001CF120`, the `IG_MATH_SPATIAL_REGION` meta-enum `func_001CF0C0`, the six meta-field instance creators `0x1CFA90`-`0x1D1270`, and the field setups of igVec4fArrayMetaField, igSphere, igRay and igPlane). Gate: 0 worse, 3727 -> 3875 matched in the lane's report.
- Meta-field slots. The math meta-fields' 0x54/0x5C/0x64/0xC8/0xD8 are set in igMetaField with return types from the code (`igMetaField* vfunc54()`, `unsigned short vfunc5C()`, because igVec4fArrayMetaField's is `andi 0xFFFF`; `int vfunc64()`, because the base returns -1; `void vfunc84(const void*)`; `void vfuncC8(void*, int)`; `int vfuncD8(void*, const char*)` from igFloatMetaField's `sscanf`) and added as overrides to the six classes with `sig.py` (`/* hand: alch6 */`); no subclass redeclared them, and the vtables stay in the asm because `getMeta` is the first declared virtual. Their symbols went into `config/symbol_addrs.txt` with `applysyms.py` (27 renames, a full re-split).
- `_size / sizeof(float)` gives the `srl` of the unsigned short field; a plain `>> 2` of the promoted int also would, but the division says what it counts.
- Field setups with a vector default: `field = func_0015DB30(meta, first);` before the default's member-wise stores, then `func_001D7C70(field, &value)` (the default setter is `field->vfunc84(value)`); calling the setter with `func_0015DB30(...)` as its argument puts the stores first. Separate statements per component; `a.x = a.y = a.z = v` stores z first.
- Results computed into locals before any store (`float x = ..., y = ..., z = ...; out->x = x; ...`) give the cross products' load-everything-first shape; input locals (`float x = v->x, ...`) give the matrix products' (`0x1DC620`, `0x1DD370`, `0x1DD3F0`, `0x1DD4B0`); a scalar read once (`float offset = plane->_offset;`) stops the re-read after each store (`0x1D6A10`).
- Early returns: `if (box->_min.x > box->_max.x) return false;` gives the original's empty-box exit (`c.le.s; bc1t` past a `b end` with `v0 = 0` in its slot); the positive `if (min <= max) { ... } return false;` does not.
- `float twoNear = 2.0f * nearZ;` declared after the first reciprocal gives the frustum's register order (`0x1DAAB0`); written twice inline, CSE swaps it with `y`.
- Interpolation takes `t` before the points: `func_001DC5D0(out, t, a, b)`. The Bezier `0x1DC7C0` matches only with that order, because MWCC evaluates the float argument in source order between the pointers (the callee's code does not change).
- The volume tables are cast from `igDataList::_data` to typed function-pointer arrays (`((igIntersectionFunction*)list->_data)[index]`), with typedefs in the C file; once the generator puts the function lists on `igTDataList<T>`, the casts go.
- Literals: two float literals in one function fail `tools/equiv_check.py` (WARN) because our object has two sections named `.lit4` and the checker pairs literals by section name; igAABox's field setup is exact but for that and stays `INCLUDE_ASM` (C in `build/tools-shared/worker_tools/alch6/aabox_fields.c`).
- FP register numbering decided most misses (hard-functions rows): the weighted adds, the sphere tests and the quaternion matrix; declaration order and vector locals did not move it.

## alch7, 2026-11-07
`alchemy_1027D0`, the rest of alch5's attribute rows: 69 functions exact, 63 linked (41 apply slots, two 0x60 read-backs, nine 0x74 slots, 12 field callbacks, the path helper), 6 behind `NON_MATCHING` for data (igBlendFunctionAttr's and igTextureFunctionAttr's applies with their extension statics, four field setups).
- Apply slots as `extern "C"` calls on the context (alch5's ruling), the prototypes in the unit's `extern "C"` block (`func_001B2BC0`...`func_001C86D0`; nothing else declares them). The order of a tail call's moves is set by the parameter's type: a field of the parameter's own type (or an enum passed to `int`) is loaded after `move v0, a0; move a0, a1` from `v0`; a converted one (enum to `unsigned int`, `short` to `int`, int to enum) is loaded into a temporary first, from `a0`. Six setters take `unsigned int` for an enum field on that evidence, which also gives igAlphaFunctionAttr's and igFogAttr's `lw a1, 0xC(a0)` (alch5's base-register miss). The probe is `build/tools-shared/worker_tools/alch7/probe.cpp` (`probe.sh` there compiles one file with the unit's flags).
- Argument order from the schedule: igMaterialAttr's setter takes the four colours, then the shininess (`addiu a2` before `addiu a1` only with the float last); the stencil operations go in field order (fail, z-pass, z-fail).
- igTextureFunctionAttr's apply: `TEXTURE_FUNCTION_TYPE functionType = _functionType;` declared before the `_call_state == 2` test (the load fills that branch's delay slot) and `unsigned int` for the stage type of igMultiTextureExt's slot 0x70.
- Slot 0x74 is `bool vfunc74(igVisualContext*)`, `return context->vfunc54(cap);` with igContext's 0x54 as `bool vfunc54(int capability)` (no caller found in the code; `bool` fits igAttr's `return true`).
- Field callbacks are static members taking their class pointer (no cast), named after the field; they must stay global while the asm field setups reach them by name (`unitIDInvariance__17igTextureBindAttrFP17igTextureBindAttr`...). The path helper is global `getFileName(const char*)` for the same reason.
- Field setups: a store into the result of `func_0015DB30` is written through a local (`field = func_0015DB30(meta, first + 1); field->_invarianceFunction = ...;`); written straight into the call's result, the callback's address is loaded into a saved register before the call.
- Renaming a `NON_MATCHING` function's symbol needs its `#else INCLUDE_ASM` line renamed too, and a re-split (`touch config/symbol_addrs.txt`) before the build finds the new `.s`.
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - A tail call's argument loaded into a temporary before `move a0, a1` (from `a0`) is a converted argument: the parameter's type differs from the field's (enum to `unsigned int`, `short` to `int`); a same-type one is loaded last from the copied `this`. Register order of address arguments follows the parameter list (a float parameter's position moves them). (log: alch7)

## game16, 2026-11-07
`game_2F5850` and `game_2CF6A0` (64 functions each) turned to C. `game_2F5850` (script variables, event windows, songs and sounds): 31 exact and linked, 1 exact behind `NON_MATCHING` for its handler-table template (`func_002F6640`, a local copy of `D_00416040`), 31 `NON_MATCHING`, 1 left in assembly (`func_002F7830`). `game_2CF6A0` (the actors' models): 39 exact and linked, 19 `NON_MATCHING`, 6 left in assembly. Rows in `docs/hard-functions.md`; the opcodes in the handbook (3.1, and section 7).
- **Offset-first loads.** Where the game loads `D_0048FD9C` before `D_0048FD40` and adds base to offset, an `op` pointer (in any spelling, `D_0048FD9C + D_0048FD40` included) loads the base first; indexing the script directly (`D_0048FD40[D_0048FD9C + 1]`) gives the game's order (`func_002F79D0`, `func_002F75E0`; with `s32 id = (u16)(...)` the `id << 1` loses its extra `andi`).
- **Operand locals before calls.** `func_002CFB30` keeps the second actor code in `$s0` across the first `func_0032E310`, loaded after the first byte: `s32 first = op[0]; s32 code = op[1];` then the calls. With only `code` as a local, the loads come out in the other order. Its pose copy uses game15's `UnkActor_copyPose` through two pointer locals (index locals first); the helper written over `&D_004FEA30[i]` arguments repeats the address per member (139 words against 67).
- **Call result against a global.** `func_002D1200` compares `func_00377CD0(...)` with `D_00493670` loading the global after the call: only `u8 now = f(...); if (D_00493670 != now)` gives it; written in the condition (either side, with or without a `(u8)` cast) 2.3 loads the global before the call and keeps it in a saved register.
- **Masks and signs.** `func_002F8020` passes a 23-bit sound id (`dsll32 9; dsrl32 9`): `((id << 8) | 0xFF) & 0x7FFFFF` matches, and the operand's `lb` is an `s8` local. `func_002D1A60` converts a `u16` frame with the unsigned pattern (`bltz`, `srl`/`or`, `add.s`): `f32 frame = (u16)(...)` matches, a `u32` local does not.
- **Early return first.** `func_002D1C60`'s `bnezl` to the call path is `if (!(actor->flags & 1)) { D_0048FD9C += 1; return 1; }` before the call.
- **Pointer locals (game15).** `func_002D1530`/`func_002D1B50` needed `UnkActor *actor = &D_004FEA30[...]` for the unfolded 0x130; both still miss on one register (`v1` against `a0`).
- **Known mechanisms that remain.** `divu`/`mflo` `nop`s (`func_002F59A0`), `mult`/`mfhi` (`func_002D1620`), `mtc1`/`div.s` `nop`s (`func_002F7B00`, `func_002F7C10`, `func_002D1800`), narrow compares with `sltiu` (`func_002F6FB0`, `func_002F7050`, `func_002F70C0`, `func_002F8190`, `func_002D03E0`, `func_002D2170`), a byte zero-extended to 64 bits (`func_002CF6A0`, `func_002CF820`), loops (the actor-code loop of `game_2CF6A0`, the channel and list loops of `game_2F5850`). New, with no spelling found: 2.3 stores `D_0049D6AC = 0` before `D_0049D6A8 = 1` in either statement order (`func_002F77D0`). The 0.1f literals of `func_002CF970`/`func_002CFC50` are the unit's `.data` (`D_00415740`, `D_00415748`), so those two stay `NON_MATCHING` until the data moves.
- **Headers.** `script.h` gains `D_0048FDA6`-`D_0048FDAB` and `D_004935B0` (`s32 *`, as game_2F9AF0 declares it); `actor.h` the byte 0x1F6 (`unk1F6`). Local views: the option bits (as game_2F9AF0's `UnkOptions`), the sound state `D_0049BB80` (channels at 0x4AA), the stage `D_004869B0` with its entries (as game_32B1C0's), and a second copy of game15's `UnkActor_copyPose`, which cannot move to `actor.h` without editing game_2E1850.
- **Tools.** game15's set in `build/tools-shared/worker_tools/game16/` with `fps.py` (lists every HIT/WARN with its fingerprint) and `insdoc.py` (inserts a file after a bullet run of a doc).
- **Digest wording before docs4 (2026-11-07)**, kept here when the digest was trimmed under 22 KB:
  - Script operands with `D_0048FD9C` loaded before `D_0048FD40` (`addu off, base`): index the script directly, `D_0048FD40[D_0048FD9C + n]`, not through an `op` pointer (`func_002F79D0`, `func_002F75E0`); operand bytes loaded in the game's order before a call: one local each in that order (`s32 first = op[0]; s32 code = op[1];`, `func_002CFB30`). (log: game16)
  - A global compared with a call result and loaded after the call: the result in a local, the global on the left (`u8 now = f(...); if (D_00493670 != now)`, `func_002D1200`). `dsll32 9; dsrl32 9` is `& 0x7FFFFF`; an `lb` operand byte is an `s8` local (`func_002F8020`); the unsigned-to-float pattern on a halfword is an `f32` local from `(u16)(...)` (`func_002D1A60`). (log: game16)

## docs4, 2026-11-07
Digest trim (docs only). Digest lines shortened or merged whose lane has no log section, kept verbatim:
- Matched only when the unit is marked matching and the build prints the OK line from a fresh marker. A possibly stale hash proves nothing.
- objdiff pairs functions by name: per-function 100% can still link in the wrong order. Compare symbol order first.
- Masked pool and relocation fields hide wrong literals: compare the literal bytes too.
- Register-only diffs can hide behaviour differences (`a < b` and `b < a` can share instructions): run the checkers (section 7).
- m2c (`mipsee-mwcc-c++`) gets control flow right, types and grouping wrong, and lacks VU0/COP2 and EE FPU extras (`madd.s`, `adda.s`, `min.s`). Read the disassembly.
- Three toolchains: game and CW runtime (`paddub` moves, `sq` saves, `sd $ra`), Alchemy and zlib/libpng (`daddu` moves, `sq` saves), Sony's ee-gcc (`sd` saves). (`docs/recon.md`)
- Flags differ per file; *(GC)* the inline mode showed in the order of read-only literal pools. Once proven, stop trying flags: none closes a game-code blocker.
- *(GC)* Include traps: a math header made a call mangled C++; a missing varargs prototype dropped an instruction. Declare prototypes before use.
- Narrow unsigned compares: 2.3 `sltu`/`sltiu` on a zero-extended `u8`/`u16` plus an `andi`, the game `slt`/`slti` with one extension (and re-masks `u8`/`s8` parameters); a switch bias as two `addi` against `lui`/`ori`/`add`. (compid2)
- Loop induction: 2.3 walks a pointer (or starts an offset with `sll r, zero, 2`); the game adds the base to a byte offset inside the loop. (compid2)
- Short-loop padding: the game pads short loops with `nop`s and leaves the loop branch's slot empty; loop guards differ with it. (compid2)
- No own data: replace the `INCLUDE_ASM` line with the C and link it.
- Own data (literal, switch table, static, vtable, a `D_` the C defines): C in `#ifdef NON_MATCHING`, `#else` the `INCLUDE_ASM`; matched when code and data match. Game units too.
- A constructor scores 100% only when every virtual in its vtable is in `config/symbol_addrs.txt` under the C's name.
- The build's check is the gate. An inline's out-of-line copy the original lacks is dead-stripped; one it has needs its name in `config/symbol_addrs.txt`.
- With the last `INCLUDE_ASM` gone, one lane moves the data: drop `NON_MATCHING`, delete the yaml's data pieces, get the OK line; static initialisers and module init go with it.
- Dump the compiler's internals for register puzzles (`Raikaru/mwccps2-debugger`).
- What moves registers: declaration order, point, initialiser and scope; reused or fresh local; named local or expression; field re-read or cached; loop form; counter or derived index; operand order; store order; callee prototypes; local types.
- An unused stack slot is the unused end of a real object: map every offset to an object first. Never-read stores are array elements or struct temps.
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`; a shared tail is a `goto`. Probe shapes in a ten-line file.
- Inline helpers show as repeated blocks, fresh global address loads mid-function, or temps numbered as a helper's. Write a module-local helper only with that evidence.
- A prototype's types change callers' code: change a shared one only with the orchestrator, and re-check dependents.
- **Gates** (after the build, from the repository root; a merge adds no `WARN` or `HIT`; log: gates2; blind spots `tools/README-gates.md`): `tools/equiv_check.py` (calls, data, constants, accesses, compares, ignoring registers and order); `tools/behav_check.py` (value sources on random inputs: wrong field, argument, constant or swapped operands); `tools/defuse_check.py` (register near-misses: a `WARN` computes something else); `tools/data_check.py` (zlib/libpng data bytes).
- **Known findings** (`config/gate_known.txt`) print `KNOWN`; a changed C or finding fails again. A lane proposes its `[fp ...]` with proof and a section 2 number; the orchestrator accepts it at merge. `@NNN` label numbers don't count (toolsfix3). Each `.lit4`/`.lit8` literal pairs by its own label, not the section name (toolsfix5); so does each `.data`/`.rodata` table or string (`@185`, `@207+0x10`; gatesfix3).
- **Diagnosis tools:** `build/tools-shared/worker_tools/`, each with a README; `toolsfix4/vslots.py` checks Alchemy header slots. (log: toolsfix4)
- **Alchemy slot signatures:** give a base slot its signature in the base header and rerun `tools/alchemy_meta.py`: overrides below it follow (no `sig.py`); then `worker_tools/toolsfix6/merge_overrides.py` for the kept headers (docs/building.md "Alchemy headers"). (toolsfix6)
- **Workspace:** copy tool folders, never junction or symlink them. Scripts in files (`python -` hangs on stdin), sources with `newline=""`, no stdlib-like script names, short paths.
- Intro paragraphs before docs4:
  - Levers for matching work, one line each, pointing to `docs/matching-log.md` ("log: <lane>"). The digest wins over an old log section. **Keep it under about 22 KB:** a short line here, the detail in the log.
  - *(GC)*: a rule from the owner's GameCube project (CodeWarrior PowerPC), unproven for MWCC PS2. Replace or delete it once checked.
  - No C spelling gives these: a function missing only on them goes `NonMatching`, its row and any `gate_known.txt` entry citing the number. 1-6 are `docs/compiler-id.md` "Remaining differences"; rulings in `docs/contributing.md` "Rulings" under the lane named.
  - A unit's data stays in assembly pieces until the whole unit is C, then the C supplies its sections (`docs/building.md` "C++ sections"). Until then (log: alchinfra1):

## alch8, 2026-11-07
`alchemy_1911B0` (graphics: visual context, images, index and vertex arrays, context extensions): 172 small non-twin functions exact across `0x1911B0`-`0x1C9560` (294 -> 466 of 1,178), 125 linked and 47 behind `NON_MATCHING` for their data (34 meta-enum getters, the module init, 11 field setups, the tracked-element instance creator); two misses with rows (`0x1A3680`, `0x1A4030`). Gate: 0 worse, 3980 -> 4152 matched. Scripts in `build/tools-shared/worker_tools/alch8/` (README).
- Meta-enum getters. The 34 `func_0015BF90` callers (`0x1911B0`-`0x191870` and nine later ones) come out of `genenum.py`, which decodes the name, member-name and value tables from the data pieces' raw bytes (the split shows some pointer tables as `.asciz`) and spells the values with the header's enumerators (`igTextureFunctionAttr::` for its nested ones, plain numbers for `CONTEXT_TRACKABLE`, which no header declares). Each sits behind `NON_MATCHING` with a file static and the two tables as function statics, like alch6's `func_001CF0C0`. `igTextureFunctionAttr.h` is included by hand for its enums.
- Proxy setters: `_Meta->_abstractProxy = igPsx2X::getClassMeta;` in the abstract classes' field setups, `_Meta->_writeProxy = igX::getClassMeta;` in four PS2 ones (handbook 2.7). Setup callbacks that only call another function (`0x193B00`, `0x196850`, `0x19AF70`) are `extern "C"` one-liners.
- Slot signatures: set in the base class (`sigbase.py`: `sig.py` limited to the named class), then `tools/alchemy_meta.py` and `toolsfix6/merge_overrides.py`. The generator did not carry them into two kinds of kept lines, set by hand with `sethand.py` (`/* hand: alch8 */`): twins1's `virtual void vfuncXX(); /* 0xXX hand: twins1, the class's vtable fills this slot */` lines (merge_overrides does not treat them as placeholders: igPsx2Image 0xAC, igVisualContextCapabilityManager 0x54, igGenericCapabilityManager 0x54, igFileImagePng 0xAC, igPsx2ScissorExt 0x74/0x78/0x7C, igPsx2DecalExt 0x70), and igPsx2VisualContext slots past the generated vtable (0x2DC-0x2EC, 0x30C, 0x348/0x34C, 0x40C, 0x414/0x418).
- `genslots.py` writes the one-instruction slots (field getters with the field's type, constants as `int`, empty voids, one-field setters) owned by one class; zero returners of an unknown or `void` slot are skipped. Four `int` enum fields of igPsx2VisualContext became their enum types (`_alphaFunc`, `_cullFaceMode`, `_fogMode`, `_shadingMode`) so the alch5 getter types return them without a cast.
- igIndexArray: the 16-bit accessors take an `unsigned int` index and the dispatchers cast it, `vfunc6C((unsigned short)index, value)`: with an `unsigned short` parameter the callee masks the index itself (`andi` before the `sll`), where the original's callee does not and its caller does. A `switch` lists its cases in reverse compare order: the original tests 0 then 1 and lays out case 1's body first, so the source has `case IG_GFX_INDEX_SIZE_32_BIT` first.
- 3.0b52 never compiles a `switch` to a bit test or a range test: the range test of `0x1A33F0` is written as `(unsigned int)(format - IG_GFX_TEXTURE_FORMAT_X_8) < 3` (exact); `0x1A3680` stays asm (hard-functions row).
- Empty slots: a `jr ra` function has no instruction left once the padding `nop`s are stripped, so alch5-7's one-line views and the first genslots run skipped them; genslots now writes them as empty `void` overrides with the slot's existing signature. A slot function several vtables list is written in the class the others derive from. An override the class's header does not declare (igPrimLengthArray1_1's 0x4C, igObject's slot) stays asm.
- Names called from other C files keep their `func_` names and stay asm when they are members: `0x1B3400` (igPsx2VisualContext 0x2D0) and the stencil slots `0x1BDA90`/`0x1BDAB0`/`0x1BDAD0` (0x288/0x290/0x298), which `alchemy_1027D0`'s applies call directly (alch5's ruling). `tools/alchemy_meta.py` or the twins tool could emit such members under their `func_` name with an `extern "C"` alias, if a ruling allows it.
- Object-reference field setups follow igPsx2Window's (alch1): the lazy `func_00120590` meta creation, `_metaObject`, then `_persistent = false` where the code clears byte 0x26; igCustomStateField's sets `igMetaField::_Meta` without the lazy step. The `_k_` slot globals go into `config/symbol_addrs.txt` (genfields prints them).

## types4, 2026-11-07
Shared headers for the stage, the camera nodes and two option bytes; no function changed its score except `func_002B4B50` (82.86% -> 83.57%, `NON_MATCHING`). The linked build stayed byte-identical after each step.
- **`include/game/stage.h`** (C++ only, like the game code): `UnkPose` (actor.h's `UnkTransform` and a matrix), `UnkCamNode` (0x2D0; was game_36DCC0's `UnkCam`, game_2B2C00's and game_32B1C0's `UnkNode`), `UnkCamSlots` (`D_004877F0`, 0x1C; was game_2B2C00's `UnkSlots6`/`UnkRecord`, game_36DCC0's `UnkCamOwner`), the stage `UnkStage` with `UnkStageClip`, `UnkStageEntry`, `UnkStageLink`, `UnkFader`, `UnkRefArray`, the entry and stage object classes, and `UnkMemFile`; the externs `D_004869B0`, `D_004869D0`, `D_004877F0`, `D_004877F8`. Units on it: game_2AB7A0, game_2B2C00, game_2C3500, game_2CF6A0, game_32B1C0, game_337FF0, game_35A5E0, game_36DCC0, game_373860.
- game_2AB7A0's transform was `f32 v[12]`; it now uses actor.h's `UnkTransform` (`pos`, `rot`, `scale`), with the same code. `&target->pose.t.v[8]` is `&target->pose.t.scale.x`.
- Entry 0x12C is the leader of a following entry (game_2AB7A0) and the actor's number for an actor's entry (`func_0032D420`, game_32B1C0's `slot`): an anonymous union `leader`/`actor`, provisional. Entry 0xCC is `UnkEntryTrack *track` (forward-declared; game_35A5E0 declares its part), 0x124 `prev` (was `unk124`), 0x170 `UnkIntList *` (forward-declared, game_341B00's list).
- The renderer's virtual 0x60 is `vfunc60(void *request, s32 arg)` as game_337FF0's `func_0033BD10` calls it (2AB7A0 never calls it).
- game_2B2C00's `func_002B7480` takes an `igObject *` (it is `igRef::release` written out); the local `UnkRefObject` and its `func_0015F5D0` prototype clashed with igObject.h's.
- game_373860's `UnkActor` view mixed two objects: `func_00373860` sets bit 1 at 0x38 of a key item (game_36EB00 passes `D_00503A40->items[handle]`), so it takes a local `UnkKeyItem` view; the rest use actor.h's `UnkActor` (`entry`, `flags`).
- game_36DCC0's `UnkVec3` is now `igVec3f` (the camera's position type).
- **`include/game/options.h`**: `UnkOptions` (`D_00493370`, game_2DF9B0, game_2F5850, game_2F9AF0) and `UnkSettings` (`D_00492640`, eight one-bit fields; game_2F5850's `unk0_0`/`unk0_1` are `bit0`/`bit1`, game_35A5E0's `UnkOptionBits` was `UnkBits8`).
- `UnkActor_copyPose` moved to `actor.h` (game_2E1850, game_2CF6A0).
- **Left local.** The sound state `D_0049BB80` (only game_2F5850 uses it). game_32E630 (the clip and entry definer: its `UnkClip` holds eight references at 0x00-0x1C, its `UnkScene` entry view references at 0xA8-0xE8, and its `UnkRefArray` has `UnkObjRef` members where stage.h has `void *`/`igRef<UnkObjList>`), game_337FF0's `UnkActor2` (the stage entry seen by its methods, with `remap` 0x100 and a counter at 0x10C). game_2B7750 and game_2BFB00 (game17's) for a later switch.

## alch17, 2026-11-08
`alchemy_1169E0`, 17 exact, no misses in the source, so no rows. Gate: 17 better, 0 worse, 5451 -> 5468 matched, byte-identical. Scripts in `build/alch17/`: `patchgen.py` and `patchgen2.py` (turn `gen15.py` into `gen17.py`), `cyc.sh BLOCKS DECL` (restore, place, compile, score), `survey.py` (what is left by masked body), `sh1.sh NAME...` (print assembly from both folders).
- **Renames.** `registerClass__14igIntMetaFieldFv` (`0x1254C0`), `_Meta__12igMemoryFile` (`0x46FAF8`), `_Meta__6igFile` (`0x46FF58`). `alchemy_1DDC30.c` calls the first as well, not only `alchemy_18D5C0.c`; both now include `igIntMetaField.h`. `game_2AB7A0.c` declares the two metas by mangled name.
- **Field setups (10, `NON_MATCHING` for their tables):** igThreadManager, igProgramFile, igElfFile, igObjectDirEntry, igMemoryRefMetaField, igExternalDirEntry, igMetaField, igArenaMemoryPool, igMemoryFile, igFile. The generator now writes these shapes:
  - A byte store before the setup: `_Meta->_volatile = true;` or `_Meta->_persistent = false;` as the first statement, then `igMetaObject* meta = _Meta;`, which reloads the global as the assembly does. `igMetaObject` already names 0x18 and 0x19.
  - A new field replacing an inherited one: `list = meta->_metaFields; index = list->indexOf(func_0015DB50(meta, "_name")); field = (T*)FACTORY(func_001523F0()); func_0015C3A0(field, "_name", &slot, OFFSET, meta);`, then the usual stores, `field->_externalEnumStorage = &slot;` and `func_0015DAA0(meta, index, field);`. The `__internalObjectList* list` local is what puts the list in `s3` before the call; `meta->_metaFields->indexOf(...)` loads it after the call. `FACTORY` gives the field's class. `func_0015C3A0` takes five arguments, the fifth in `t0`.
  - A default read from a global: `value1 = D_00470B40; func_0013F9F0(field, &value1);` with `int value1;` and `int value2;` declared in that order, which gives `0x4C(sp)` then `0x48(sp)` (igArenaMemoryPool).
  - Names split across data labels: `_typeIndex` starts at `D_00426FF8` and runs into the next label, and the default `func_0016A420(field2, "")` in igExternalDirEntry is `D_00427ED0`, a zero-filled label; `string()` now reads the words.
- **igFile:** the usual `meta`/`first`/field register swap. A block scope with its own `igEnumMetaField* field` for each of the two enum fields made it exact.
- **Thunks (5, linked):** `func_0014F420` is the global allocate (slot 0xC4 of `D_00470AA0`), `func_0014F610` the global free (slot 0xF4 of `func_00152580()`'s result), `func_0014F4F0` the global reallocate. `void* func_0014D240(size_t size)`, `void func_0014D250(void* block)`, `void* func_0014F600(void* block, size_t size)`, `void func_0014F660(void* block)`, `void func_0014F780(void* block)` pass their arguments on. `func_0016BD00` and `func_0016C2A0` now take `void* block` too, because they jump to `func_0014F660`.
- **igObject (2, linked):** `0x15ED30` is `igObject::igObject(igMetaObject* meta)`: vtable, then `func_0015EF40(this, _Meta)`; it ignores its argument, and its caller still loads `a1`. The symbol is `__ct__8igObjectFP12igMetaObject`. `func_0015F540`: `if (igObject::_Meta->isRegistered()) { return new (igObject::_Meta->_runTimeSize, pool) igObject(igObject::_Meta); } else { return new (0, pool) igObject(igObject::_Meta, 1); }`. igObject has no null test on `_Meta`, unlike its subclasses.
- **Not written.** `func_00164E40` (igQueue's slot 0x2C jumps to `func_00164CA0`, the signature is not read). `func_0018AC00`: parent `func_00185920`, a one-store constructor with vtable `D_0045E850`; `D_0045E430` starts with two zero words and no class lists it, so it is a plain C++ class with no metadata. The two-argument constructors at `0x14CB60`, `0x15C280`, `0x15D470`, `0x15ED70` were not tried.

## alch15, 2026-11-08
`alchemy_1169E0`, 74 exact, no misses left in the source, so no rows. Scripts in `build/alch15/` (`gen15.py`, `thunks.py`, `app15.py`, `keep15.py`, `var.py`), with alch13's set in `build/alch15/t/`.
- **Field setups (45, `NON_MATCHING` for their tables):** `gen15.py` walks the assembly with delay slots first, keeps a value per register, and writes statements in store order. Members come from the `*MetaField.h` comments by offset, and each field's class from its factory in the table. 40 of 45 were exact on the first run. It covers every setter (`func_0014CB20`, `func_0016DF50`, `func_0016E2D0`, `func_0016E130`, `func_00138B10`, `func_00169EA0`, `func_001375E0`, `func_0016A420`, `func_0013F9F0`, `func_00163120`), lazy `if (!X) { ...; }` blocks, prototype copies, and the proxies. `func_0016E130(field, -1)` takes `unsigned long` and gives `pcpyld a1, zero, v0`. `func_0013F9F0` takes the address of a static local default, read from the data.
- **Register swaps (the other 5: igThread, igMetaEnum, igDriverDatabase, igDirEntry, igContext):** `meta`, `first` and `field` in another order, nothing else different. Declaring `first` before `meta` did not help; other orders were not tried. A block scope and a local per field did, all five exact: `{ T* field = (T*)func_0015DB30(meta, first + k); ...; }`. This form needs a ruling; alch14's three misses in alchemy_1DDC30 have the same diff and it was not tried on them.
- **Linked (29):** `_Meta->_writeProxy = igThreadManager::getClassMeta;` and the igCallStackTracer twin; `extern "C" void func_001254C0() { func_0015E780(igIntMetaField::arkRegister); }`, which is `igIntMetaField::registerClass` but keeps its `func_` name because `alchemy_18D5C0.c` calls it; 26 one-jump functions `void f() { g(); }` (`thunks.py`), including `func_00128E20` and `func_00123E80`. Their empty argument lists are a guess: a `j` passes registers through, and six whose name or target is declared with arguments were left out.
- **Data facts.** `D_0046FAF8` is igMemoryFile's `_Meta` and `D_0046FF58` is igFile's. `game_2AB7A0.c` uses both, so their renames wait with the seven in `handoff/alch14.md`.

## alch13, 2026-11-08
`alchemy_1169E0`, six generated families, 63 exact, no misses, so no hard-functions rows. Scripts in `build/alch13/t/` (`gen106.py`, `ct3.py`, `gen107b.py`, `gentyped.py`, `gen2.py`, `app3.py`, `app4.py`, plus `sh.py NAME` and `ctq.py CALLEE`, which print a function and its callers from both asm folders).
- **Default constructors** (17, linked, all `T::T() {\n}`): every vtable slot was already named, so all scored at once, against the warning in matching-notes. The set is wider than M0106: `igMetaField`, `igMetaObject`, `igObjectRefMetaField`, `igMemoryRefMetaField` have the same empty body. `igMemoryRefMetaField` needs `_memTypeRef` as `igRef<igMetaField>` and `_poolName` as `igStringRef`: its body is also empty, those two members clear themselves. `func_0011D2C0` and `func_001225B0` are `igRefMetaField()` and `igMemoryPool()`; their headers had no constructor line.
- **Two-argument constructors** (13, linked): `T::T(igMetaObject* meta, int flag) : Parent(meta, flag) { ... }`. Assembly store order is statement order, except that a member's own constructor (`igRef`, `igStringRef`) stores first. The arguments are never moved: each level passes `a1` and `a2` through, down to `igObject(igMetaObject*, int)` at `0x15ED70`, which ignores them. Named by this lane: `igMetaField` `0x15C280`, `igObject` `0x15ED70`, `igRefMetaField` `0x1657B0`, `igEnumMetaField` `0x13FB10`, `igRawRefMetaField` `0x1650B0`, `igObjectRefMetaField` `0x163860`, `igStringMetaField` `0x16ABF0`, `igMemoryRefMetaField` `0x15BCE0`, `__internalObjectList` `0x14CB60`, `igMetaObject` `0x15D470`. Four bodies are not written: `0x15C280` and `0x15D470` have a counted string and `D_00470A60`, `0x15ED70` has bitfield clears and a virtual call, and `0x14CB60` needs a signature for `igMemoryPool::vfuncC4`.
- **More of M0107** (7, linked): the same form as alch11; `igStringMetaField`, `igRawRefMetaField`, `igObjectRefMetaField`, `igMetaObject`, `igMemoryRefMetaField`, `__internalObjectList`, `igEnumMetaField`. Their masked group differs, so `gen107b.py` finds them by two `__nw__8igObjectFUiiP12igMemoryPool` calls. `func_0015F540` (igObject itself) has 4 calls and is not written.
- **Typed lists** (12, `NON_MATCHING` for string and global): alchemy_238790's stack form as it stands (`func_0015DB50`, `indexOf`, `func_00160A90`, prototype test, `func_0015DAA0`). igNonRefCountedObjectList adds `field->_refCounted = false;` after `_memSize`.
- **Proxy-only setups** (5 linked plus igErrorHandler): `_Meta->_abstractProxy = T::getClassMeta;`, and `func_0015E080(func_00128E20);` for igErrorHandler; igMedia has both.
- **Tables** (8, `NON_MATCHING`): `genfields.py` as it stands: `igRefMetaField`, `igMemoryPoolInfo`, `igMemoryFileEntry`, `igPsx2IopRpcConnection`, `igLibrary`, then with one extra statement `igFolder` (proxy after), `igNamedObject` (`func_0016A420(func_0015DB30(meta, first), 0);`), `igLongTimer` (`func_001375E0(func_0015DB30(meta, first + 3), true);` then the proxy). Its `D_001xxxxx` factories mean `(igMetaFieldFactory)func_001xxxxx`, and a factory named `instantiateFromPool__...` is written `(igMetaFieldFactory)igLongMetaField::instantiateFromPool`.

## ivt2, 2026-11-08
`alchemy_1DDC30`: 8 `instantiateVtable` bodies in the standard form (igTransientShaderData, igTransformSequence1_5, igTransform, igTimeTransform1_5, igSimpleShader, igShaderData, igShader, igSceneInfo) and 6 copies from C (`igRef<igNodeListList>` 0x1DE470, `igRef<igDataPumpInfo>` 0x1DE4F0, `__dt__12igShaderDataFv` 0x1DE570, `__dt__19igTransformSequenceFv` 0x1DED80, `__dt__15igTimeTransformFv` 0x1E0710, `__dt__9igShader2Fv` 0x1E3E60). Two batches, each byte-identical; gate after the first: 12 better, 0 worse, 6121 -> 6133, 0 WARN/HIT. Scripts in `build/ivt2/`: ivt1's set plus `b.sh` and `mapcmp.py`.
- **Copies come out callees first.** The two `igRef` copies that `~igShaderData` calls sit before it (0x1DE470, 0x1DE4F0, then 0x1DE570), so their `INCLUDE_ASM` lines go too; with them kept, `~igShaderData` landed at 0x1DE470.
- **Why all 34 failed: duplicate copies.** A copy kept as asm (its original first user is asm or elsewhere) and also called from a C body gets a second weak copy from MWCC after that body: an unnamed 0xC0 section after igOverrideAttrSet's body for `__dt__9igAttrSetFv` (0x1E7C60, first user igPlanarShadowShader, asm). Same risk for 0x1E3C80 `__dt__10igUserInfoFv` (it sits far from its only caller igHashedUserInfo, probably with igUserInfo's vtable) and 0x1ED220. Likely the cause of ivt1's GPREL16 overflow; not bisected.

## ivt1, 2026-11-08
`alchemy_1DDC30`: igTransformRecorder's `instantiateVtable` in the standard form plus its three destructor copies from C (`__dt__19igRef<10igNodeList>Fv` 0x1DF8B0, `__dt__6igNodeFv` 0x1DF930, `__dt__7igGroupFv` 0x1DFA50, the last two named here). Gate: 3 better, 0 worse, 6106 -> 6109, byte-identical, 0 WARN/HIT. Scripts in `build/ivt1/`: `conv.py UNIT CLASS... rm=NAME` (standard form, drops copy INCLUDE_ASMs), `syms.py NAME=ADDR`, `jmap2.py UNIT` (maps our `jal` targets to the original's per exact body), `fd.sh`.
- **How the copies link.** The weak copy MWCC emits after its first C user takes the original's place when the copy's INCLUDE_ASM is removed and the address carries the mangled name in `symbol_addrs`; the asm callers pick up the name at configure. A weak copy with no original address goes to `.dead`.
- **All 35 at once fails.** With jal masked, 34 of 35 bodies were exact in the objdiff object, mapping 15 copies with no conflict. But igMorphBase and igIniShaderFactory call copies in `alchemy_1027D0` (`igRef<igPrimLengthArray>` 0x10A3D0, `igRef<igVertexArray>` 0x106D50, `igStringRef` 0x103040): the original linker kept the first unit's copy. Without those two, the full build lost `__dt__15igShaderFactoryFv` (its first user is igIniShaderFactory) and overflowed GPREL16 relocations. Row in `hard-functions.md`.

## inline2, 2026-11-08
Settings adopted, no source change. Every 3.0b52 Alchemy unit in `config/cflags.txt` (`alchemy_18D5C0`, `1027D0`, `1169E0`, `1911B0`, `1C9820`, `1DDC30`, `238790`) now builds with `-inline level=8,bottomup -prefix config/alchemy_prefix.h`; the prefix file holds only `#pragma inline_max_size(240)`. The PS2 layer units, zlib and libpng are unchanged. Gate: 0 better, 0 worse, 6085 -> 6085, byte-identical, 0 WARN/HIT. Scripts in `build/inline2/`: `prefix_test.py UNIT N`, `ivtsweep.py UNIT SETTINGS...` (inline1's `allivt.py` for any unit, with per-class compile probing; `LIST=1` names the bodies).
- **`-prefix` works through `tools/cc.py` and mwccgap.** A prefix holding only the pragma gives objects byte-identical to the pragma at the top of the unit (full and objdiff base objects); a prefix with only a comment gives different ones. MWCC's `-M` lists the prefix, so ninja rebuilds when it changes.
- **Window 232 to 245.** `alchemy_1169E0`'s `igMemoryPoolInfo` needs 232 (it also matches with no limit), `igObjectRefArrayMetaField` 220; `igExternalIndexedEntry` goes at 246 and five more at 247. `alchemy_1DDC30` keeps 35 bodies and both destructor copies from 220 to 245 (`igCamera` goes at 246). `alchemy_1027D0`'s `igTextureAttr` needs a limit; `alchemy_1911B0`'s `igFileImagePng` goes at 248.
- **Bodies in the standard form under the new settings** (`jal` targets masked; before in brackets): `1DDC30` 35 of 58 plus 2 copies (0), `1169E0` 21 of 27 (4), `1027D0` 4 of 5 (2), `1911B0` 7 of 18 (1; 9 don't compile in the form, igContext's `igRef<igContextExtInfoList>`), `238790` 7 of 7 (6). Class lists in `handoff/inline1.md`.

## inline1, 2026-11-08
Investigation, no source change. Scripts in `build/inline1/`: `allivt.py [PRAGMAS]` (writes all 58 `INCLUDE_ASM` `instantiateVtable` of `alchemy_1DDC30` in the standard form, builds, scores with `jal` targets masked, restores the unit), `pragall.py UNIT PRAGMAS` (every function of a unit with and without the lines), `sweep.sh`, `units.sh`, `cc.sh`/`lv.sh`/`ms.sh` (standalone probes `t1.cpp`..`t7`).
- **Cause: the bottom-up inliner.** With `-inline level=8` as configured, 0 of 58 bodies match. With `inline_bottom_up` on (pragma, or `-inline level=8,bottomup` on the command line, same output), 31 match: the parent destructor and member `igRef` destructors are called out of line, and the copies come out in the original's order (callees first: `igRef<igNodeList>`, `igNode`, `igGroup`). Our out-of-line `~igGroup` and `~igNode` are identical to `0x1DFA50` and `0x1DF930` but for call targets (hypothesis 2: our class source is right; only the inliner differs). Definition order (hypothesis 1) plays no part: igCamera alone in a file gives the same.
- **Size limit.** `#pragma inline_max_size(N)` with bottom-up on: 48/64 give 0, 96 6, 128 20, 160 27, 192 32, 200 34, 212/216 36, **220 to 244 give 35 of 58 plus both copies**, 248/250 33, default (256) 31. 224 adds igCamera, igShaderData, igBoundingBoxesMaker and igCompressedTransformSequence1_5Data to the default's set and loses none. No single `-inline level=N` works: with bottom-up, igTransformRecorder's constructor chain needs level 5 and igCamera's out-of-line `~igNode` level 3 or less.
- **No loss elsewhere.** Bottom-up on, with and without `inline_max_size(224)`: every function of `alchemy_1DDC30` (970 exact), `alchemy_18D5C0` (144), `alchemy_1027D0` (682) and `alchemy_1169E0` (1420) compiles to the same code.
- **Still missing (23):** 15 template-base bodies (12 pools, igTransformStack, igAttrStack, igTraversalFunctionList: unchanged reason) and igSorter, igCommonTraversal, igCompiledGraph, igMorphInstance, igPlanarShadowShader, igPsx2EnvironmentMapShader (ours smaller: more is inlined in the original), igFrustCullTraversal, igCompileTraversal (not read).

## alch48, 2026-11-08

Unit `alchemy_1C9820` (chain alch12), 20 minutes. Gate: 9 better (8 now 100%), 0 worse, 6429 -> 6437, byte-identical; one WARN on `func_001D66B0` (`andi 0xFF` on a 0/1 value), proposed in `handoff/alch48-gate-proposals.txt`.
- Exact (8): `func_001D9A70` (transpose), `func_001DA430`, `func_001DA4B0`, `func_001DA890` (rotation from axis-angle, three angles, quaternion: the 3x3 helper, then the last row from `D_00437430` and the last column from `D_004372C8`), `func_001DA810`, `func_001DA850` (multiply by an axis rotation, `0x1D9D70` and `0x1D9B90` orders), `func_001D8170`, `func_001D83D0` (store two routines in function pointers). Lever for the matrix ones: matrix1's raw `float t[4][4]` local passed as `(igMatrix44f*)t`, which skips the identity constructor; the rotation makers take the matrix pointer first. The constants are `extern const float D_00437430[4]`/`D_004372C8[3]` (unit rodata, still asm): objdiff resolves `D_00437430+4` to `D_00437434`.
- Behind `NON_MATCHING`: `func_001D66B0` (plane contains sphere; the last `return 1; return 0;` folds into a bool). Not kept: an inline squared-distance helper on `igVec3f` (swaps x and y), int locals and ternaries for `0x1D4A20`/`0x1D71A0`. Rows updated.
- Scripts: `build/alch48/` (alch35's set re-pointed, `try2.sh` + `ung.py` to retry a guarded body, `docs48.py`).

## alch35, 2026-11-08

Unit `alchemy_1C9820` (chain alch12), 20 minutes.
- Exact (4): `func_001D46C0` (box against sphere), `func_001D6EF0` (sphere against box), `func_001D4DD0` (box extended by a ray), `func_001D77B0` (sphere extended by a ray). Lever: the volume function-table callbacks written with their table signature (`bool (igVolume* a, igVolume* b)`, `void (igVolume*, igRay*)`) and downcast locals, the alch23 ruling's form; the typed parameters had swapped `s0`/`s1`. The two intersection tests also need `if (box->_min.x > box->_max.x || sphere->_radius < 0.0f) return false;`, which gives the shared `b end` block; a local for `ray->_len` fixes the ray functions' loads.
- Behind `NON_MATCHING`: `arkRegisterFields__7igAABoxFv` and `func_001D5060` (code exact; their shared `.lit4` literals are discarded at the link when unguarded), `func_001D7010`, `func_001D7310`, `func_001D74A0` (FP registers only). Rows in `hard-functions.md`.
- Matched functions 6190 -> 6194. Scripts: `build/alch35/` (alch31's set re-pointed), `docs35.py`.

## alch55, 2026-11-08
`alchemy_1DDC30`: 4 exact, all linked, none guarded. Gate: 4 better (4 now 100%), 0 worse, 6488 -> 6492, byte-identical, 0 WARN/HIT. Scripts in `build/alch55/`: alch47's set re-pointed (`cp47.py`), `ed1.py` (header and symbol edits), `b1.txt`, `b2.txt`, `docs55.py`.
- **Counted-reference setters typed from the field they store:** igShader2's pure slots 0xA8/0xAC are `vfuncA8(igShaderData*)`/`vfuncAC(igShaderProcessor*)`; igSimpleShader's overrides are `_shaderData = shaderData;` and `_processor = processor;` (igRef assignment), exact. igAttrSet slot 0x8C is `vfunc8C(igAttrList*)`, `_attributes = attributes;`, exact. Renamed in `symbol_addrs.txt` and re-split.
- **`vfunc6C__19igTransformSequenceFv`** (center of rotation is zero): `return !(x != Z[0] || y != Z[1] || z != Z[2]);` with `extern const float D_004372C8[3]` (the zero vector, as alchemy_1C9820 declares it), exact. The 1_5 override adds three null tests and stays asm (row).
- **Not done:** `vfunc6C__17igCommonTraversalFv` is the same counted setter on `_sorter` (0x44), but the header has `igSorter*`, not `igRef`: retyping would give the class an igRef member, which changes what the compiler emits for it. `igNode::vfunc7C` is the push puzzle (row). `vfunc58__18igCompileTraversalFv` needs igTraversal slot 0x58's argument (every override passes `a1` on). The hand-off's type list is untouched.

## alch47, 2026-11-08
`alchemy_1DDC30`: 10 exact, all linked, none guarded. Gate: 10 better (10 now 100%), 0 worse, 6429 -> 6439, byte-identical, 0 WARN/HIT. Scripts in `build/alch47/`: alch44's set re-pointed, `b1.txt`..`b5.txt` (the bodies), `docs47.py`.
- **igSorter 0x08 is `_dlist` (`igDisplayListAttr*`, from `arkRegisterFields`' first field); `_pad08` became `_pad0C[0x78]`.** `0x2281D0` is `func_00200C80(manager, sorter->_dlist->_contents)`, exact. `func_00200C80`/`func_00200E70` now take `igNonRefCountedAttrList*` (the other caller passes igCommonTraversal's `_flushedAttrs`); `0x200E70` stays exact.
- **First pass:** `0x208110` (name sort callback over `igNamedObject**`, `const char* name = (*a)->_name._string; if (!name) name = D_003F0408;` twice, then `strcmp`), `0x204BB0`/`0x204B50` (bit `index` of the byte at 0x40, `char* object` like `0x204BE0`; get `if (index >= 8) return 0;`, set `(unsigned char)(1 << index)` / `(unsigned char)~(1 << index)`), `0x21FD90` (igMorphInstance: `_morphSeq` then `_morphVa`), `0x2264F0` (`igLightAttr` meta 1, `igLightStateAttr` meta `func_00226460()`), `0x213830`/`0x213880` (igFrustCullTraversal scale setters), `0x212E70` (igFrustCullTraversal `_compMat = mv * proj`, stores both).
- **`0x227E60` (igSkin, traverse `_skinnedGraph`):** exact only with `int result = 0; if (...) result = call; return result;`. A plain `if`-return and a ternary both give `v0` for the field and an extra `b` (14 lines against 11).
- **Not done:** `0x21CE00` (owner still unknown; igInterpretedShader is only 0x34 bytes), the sret `igRef` getters (owners unknown; `0x202C60`, the user of `0x202E40`, is a bounds helper calling `func_001A8930`), `vfunc58__15igShaderFactoryFv` (return type unknown), `0x220BB0` (a node class with a coefficient list at 0x2C and a morph sequence at 0x34, not in the headers), `vfunc58__11igSceneInfoFv` (needs `igInfo::vfunc58`'s signature, in `alchemy_1169E0`), `0x1FF4A0` (7-argument `func_001FEC30`).

## alch44, 2026-11-08
`alchemy_1DDC30`: 11 exact, all linked, none guarded. Gate: 11 better (11 now 100%), 0 worse, 6396 -> 6407, byte-identical, 0 WARN/HIT. Scripts in `build/alch44/`: alch40's `cmp.py`, `lssm.py`, `putm.py`, `fin.py`, `t/chk.py`, `t/targets.py` re-pointed; `b1.txt`..`b4.txt` (the bodies).
- **Module functions, class as typed first parameter, all exact first pass:** `0x2001D0`/`0x2001E0` (igAnimationDatabase skeleton list: `func_00161B00` add, `func_00161DD0(list, item, 0) > 0`), `0x214070` (igGraphPath), `0x214920` (sort callback `int (igProperty**, igProperty**)`: `(*a)->_key->vfunc58((*b)->_key)`), `0x218DC0` (igIniShaderFactory, unused `name` parameter), `0x200E70` (igAttrStackManager, `list->_count = 0;` then the call), `0x220ED0` (igMorphSequence + igMorphInstance, `long time`), `0x207D50` (igCommonTraversal).
- **Retyped slots, renamed in `symbol_addrs.txt` and re-split with `configure.py`:** `vfunc8C__7igActorFP17igCommonTraversal` (returns int; body still asm), so the traversal apply `0x2091E0` is `return ((igActor*)object)->vfunc8C((igCommonTraversal*)traversal);`; `vfunc58__11igMorphBaseFUiUi` and `vfunc5C__11igMorphBaseFUi` forward to `_stripLengths` 0x60/0x64, exact.
- **Not done:** `0x21CE00` (`obj->_74->_data[i]`; owner class unknown: the caller `0x2098A0` reads it from the elements of a node's 0x1C list), `0x2281D0` (igSorter's field 0x8 is still `_pad08`; it is `func_00200C80(manager, sorter->_8->_C)`), the sret `igRef` getters `0x202E40`, `0x21E160`, `0x21B260`, `vfunc58__15igShaderFactoryFv` (signature from `0x2158F0`, igIniShaderFactory's override: sret, a1, a2), `0x204BB0`, `0x227E60`, `0x208110` (strcmp callback). The `1FEF00`/`1FEF10` vector setters look like out-of-line inline copies.

## alch40, 2026-11-08
`alchemy_1DDC30`: 9 exact, all linked. Gate: 9 better (9 now 100%), 0 worse, 6303 -> 6312, byte-identical, 0 WARN/HIT. Scripts in `build/alch40/`: alch38's set re-pointed, `tmpl.py` (the template test), `docs40.py`.
- **`igNode::vfunc30`** and **`igShaderData::vfunc40`** in, exact, as alch38 wrote them (`func_00161BB0(igDataList*, int)` and `func_00161A50(igDataList*)` declared in the unit).
- **igGraphPath helpers (`0x213E60`, `0x213EF0`, `0x213F20`) and igShader pass accessors (`0x226590`..`0x226600`):** `extern "C"` with the class as a typed first parameter. The last-node getter needs `int index = list->_count - 1;` as a local: in one expression MWCC folds the `-1` into the load offset (`lw v0,-4(v0)`).
- **Template `_Meta` getters (`0x238360`..`0x238550`): order test failed.** MWCC 3.0b52 refuses an explicit member instantiation (`template igMetaObject* igTObjectList<igActor>::vfunc58();`: "illegal explicit template specialization"). Dropping the 30 `INCLUDE_ASM` lines lets the compiler's own instantiations (from the vtables the C already emits) stand in, but it places them after every file function, after the `igRef` destructor copies at `0x238590`..`0x238710`, and in another order: nonref RenderPackage, Transform, Node, AttrStackManager, then the igTObjectList ones roughly reverse-alphabetical (Skin, Skeleton, SkeletonBoneInfo, ShaderFactory, Property, NodeList, Node, MorphSequenceData, ModelViewMatrixBoneSelect, GraphPath, Geometry, EnvironmentMapShader2, CompiledTransform, BlendListRecord, AttrStack, Appearance, the Animation* ones, Actor). The original's order is RenderPackage, AttrStackManager, Transform, Node (nonref), igTraversalFunctionList's 0x54, then Actor, AnimationCombiner (`0x2383C0`, unnamed), AnimationState ... Node, roughly class order. 1008 bytes differed; reverted.

## alch38, 2026-11-08
`alchemy_1DDC30`: 3 exact, all linked. Gate: 3 better, 0 worse, 6282 -> 6285, byte-identical, 0 WARN/HIT. Scripts in `build/alch38/`: alch32's set, `genmeta.py` (blocks for the bare `_Meta` getters).
- **igStringKey 54/58 exact** with `igPropertyKey`'s pure slots typed `bool vfunc54(igPropertyKey* other)` and `int vfunc58(igPropertyKey* other)`. 54: `igMetaObject* meta; bool same = false; if (other != NULL) { meta = getMeta(); if (meta == other->getMeta()) same = true; } return same;` (declaring `meta` first gives `s1`; without the local MWCC folds the test into `sltiu`). 58: `if (other && func_00160B00(other, _Meta)) key = (igStringKey*)other; else key = NULL; return strcmp(...)`; the ternary gives `bnez` and no `b`.
- **`igTimeTransform1_5::vfunc9C` exact:** `float scaled = (unsigned int)(time >> 18); scaled *= _scaleFloat; return ((long)scaled << 18) + _biasLong;`. One expression puts the conversion in `f1`.
- **Exact but not kept:** `igNode::vfunc30` (`0x222A90`, `igObject::vfunc30(reset); _handle = getMeta()->_id;`) and `igShaderData::vfunc40` (`0x226D90`, `igObject::vfunc40(); if (_attrPushLists->_count != _childLists->_count) { func_00161BB0(_childLists, ...); func_00161A50(_childLists); }`). Naming `0x222A90` moved `func_003D5E40` in `game_3D4F40` to 99.88%, because that file calls it as `func_00222A90`; the rename needs that call renamed in the same commit.
- **The bare `_Meta` getters `0x238360`..`0x238550` (31)** are `igTObjectList<T>::vfunc58` and `igTNonRefCountedObjectList<T>::vfunc58`, already named in `symbol_addrs.txt`; an `extern "C"` body is wrong for them. They need the template instantiated in the unit.
- **Misses:** `0x22DD10`, `0x2375B0` (row). `0x200350` not tried.

## alch32, 2026-11-08
`alchemy_1DDC30`: 13 exact, all linked, 1 `NON_MATCHING`. Gate: 14 better (13 now 100%), 0 worse, 6126 -> 6139, byte-identical, 0 WARN/HIT. Scripts in `build/alch32/`: `addv20.py` (declares the slot-0x20 override in a header), `putm.py` (several bodies from one `NAME|` file), `nm1.py` (wraps a body in `NON_MATCHING` under its mangled name), with alch25's `cmp.py`/`fin.py` and alch22's `t/` set.
- **Slot 0x20 (`vfunc20(int arg)`): exact on the first pass.** igNode (`igObject::vfunc20(arg); if (!arg) vfunc68(vfunc70(), true);`), igShader (`func_00202750(_passMask)`), igShader2 (calls igGroup's then `vfunc74()` with no test), igLightSet and igTransform (`vfunc68(1 or 2, true)`), igTraversal, igIntersectTraversal, igCompileTraversal, igFrustCullTraversal and igCommonTraversal (`_travProcs = D_...` through `igRef::operator=`, then `setEnabled(false)` and field stores). The `j` thunks (igLightStateSet, igEnvironmentMapShader2 to igNode's; igPsx2EnvironmentMapShader to igEnvironmentMapShader2's) are one-line parent calls, `igGroup::vfunc20(arg);`: MWCC emits the tail jump itself.
- **Miss:** igAttrStackManager's (`0x200350`), the `_count` re-read of the push rows. igSorter's not written.

## alch25, 2026-11-08
`alchemy_1DDC30`: 3 exact, all linked. Gate: 3 better, 0 worse, 5943 -> 5946, byte-identical, 0 WARN/HIT. Scripts in `build/alch25/`: `ivt.py` (sorts the `instantiateVtable` bodies by their calls and vtables), `cmp.py` (one-function diff against the expected object), `put1.py`, `putall.sh`, `fin.py`.
- **Traversal applies with `s0`/`s1` swapped (`0x20AC60`, `0x20ACC0`, `0x20B110`): exact as callbacks** `extern "C" int f(igTraversal* t, igObject* o)` with `igCommonTraversal* traversal = (igCommonTraversal*)t; igNode* node = (igNode*)o;` first. Typed parameters give the swap; the cast locals give the original's registers. Needs a ruling (proposed natural: the traversal function signature).
- **`instantiateVtable` (58), sorted by `ivt.py`.** (a) 20 over a typed template base whose vtable has no name: 14 pools over `igObjectPool` (igRenderPackagePool, `D_0046D230`), igTransformStack and igAttrStack (`D_0046D5D0`, `D_0046B380`), igTraversalFunctionList (`D_0046C570`); they wait on those template classes (hard-functions row "unregistered base"). (b) About 38 that call destructors out of line: the parent's (`func_001DF930` = igNode's destructor, `func_001DFA50` = igGroup's, `func_001E7C60`, `func_001E0710`...) and `igRef<T>::~igRef` copies. Test: with `~igNode();` declared (not defined inline) in `igNode.h` and `func_001DF930` named `__dt__6igNodeFv`, igCamera's body in the standard form is exact; an inline definition (`inline igNode::~igNode() {}` in the unit) inlines it all again (113 lines). The copies sit right after igTransformRecorder's `instantiateVtable`, the first user, in the order `igRef<igNodeList>` dtor, igNode dtor, igGroup dtor, and each copy inlines everything below it: the original compiler stopped inlining destructors one level down. Not kept (a header change for a compiler difference; needs a ruling).
- **Misses, not kept:** `0x22DD10` vfunc74, three forms (`(c ? f : 0) + off`, an `if` local, a ternary local); the ternary forms leave a `b` and a second `ld` (23 lines against 21), the `if` local takes `s1`. Not tried for time: `0x22AE40`, `0x22AEC0`, `0x2375B0`, `0x22B500`.

## alch22, 2026-11-08
`alchemy_1DDC30`: 71 exact (the 10 matrix stanzas stay exact in their 4 field setups; 67 new slot and module functions plus 4 field setups re-scored). Gate: 71 better, 1 worse (`func_002D4DB0` 80.66 -> 80.44, accepted by the alch18 ruling; new fingerprint proposed), 5619 -> 5690, byte-identical. Scripts in `build/alch22/`: alch18's and alch19's set adapted to this unit, `fixh1.py`, `h1.c`, `h2.c` with `.decl`/`.sig`, `ed1.py`..`ed9.py`.
- **Four-row matrix default in.** `igVec4f(float, float, float, float)` in `igTypes.h`, `func_00103A30` returning `igMatrix44f` by value and `func_001D5D70` taking `const igMatrix44f&`, through `matrow.py`, `matrow2.py`, `matrow3.py`: igTransform, igFrustCullTraversal, igCommonTraversal, igActor exact.
- **Hand-written by size (`lssm.py`).** Parent-call slots (`igCompileTraversal::vfunc24`, `igCompiledGraph` 24/74, `igFrustCullTraversal` 58/74, `igIntersectTraversal` 54/58, `igNode::vfunc40` = `_handle = getMeta()->_id`, `igMorphInstance::vfunc40`), getters and `return 0` slots, igTransformSequence1_5's bounded setters (`if (list->_count && index >= 0 && index < list->_count) list->_data[index] = value;`, a `count` local misses by 5 registers) and its channel switch (cases in ascending source order give the descending compare chain), `igSkeleton::vfunc70` (`do { r = vfunc6C(index, &it); if (r != -1) count++; } while (r != -1);`), igAttrSet/igLightSet/igLightStateSet `vfunc74` loops with an `unsigned int` counter, igSimpleShader 8C/94/98 and igShaderProcessor 54/58, igIniShaderFactory 40/44/60, igShaderFactory 5C, igShaderData 58 and igPlanarShadowShader 94 (three appends), module functions under `func_` names (M0335/M0337 forms from the hand-off, traversal applies returning 0 or 2, `func_00200510` release-and-clear).
- **Facts.** igNode@20 passes its argument to igObject's slot 0x20, so `igObject::vfunc20` takes one (its body is in `alchemy_1169E0.c`). `vfuncA8`/`vfuncB0` of the traversal applies at `0x20B700`.. are igEnvironmentMapShader2's (`vfuncB0(int mode)`, `vfuncA8(igTraversal*)`). `igTraversal::vfunc60` returns the time (`long`) that `igDataPumpManager::update` takes. `0x2077A0`, `0x208000` are igCommonTraversal's 74 and 58, `0x213A40` igGeometry's 40 (named, bodies still asm).
- **Misses, not kept** (asm stands): `0x22DD10` (offset load hoisted), `0x20AC60`/`0x20ACC0`/`0x20B110` (saved registers swapped), `0x22AE40`/`0x22AEC0` igStringKey, `0x2375B0`, `0x22B500`. One edit made after scoring broke the SHA-1 until reverted: score every change before the gates.
- **Not started:** `instantiateVtable` (58), M0339/M0342 beyond the four in the hand-off's list, the thunk overrides of slot 0x20 (they wait on `igObject::vfunc20`).

## alch18, 2026-11-08
`alchemy_1DDC30`: 45 more exact, the last 5 field setups plus 40 new. Gate: 46 better (45 now 100%), 0 worse, 5451 -> 5496 matched, byte-identical. Scripts in `build/alch18/`: `gen2.py` (patched), `autofix.py`, `shapes.py`, `enums.py`, `matrow.py`..`matrow5.py`.
- **Four-row matrix default: exact form found, not committed.** `func_00103A30` returns a matrix by value through the hidden pointer: `extern "C" igMatrix44f func_00103A30(const igVec4f& row0, const igVec4f& row1, const igVec4f& row2, const igVec4f& row3);`, with `func_001D5D70(field, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(...), igVec4f(...), igVec4f(...)));`, where the setter takes `const igMatrix44f&`. All four classes (10 stanzas) are exact, including the stack order. The steps: a local `igMatrix44f m(...)` gets the right stores but the wrong stack in the multi-stanza functions (93 and 47 lines); a temporary `igMatrix44f(...)` fixes the stack and differs only by `move a1,v0` against `addiu a1,sp,N`, because a constructor returns `this` and `func_00103A30` writes no `v0`. So it is no constructor.
- **Why it isn't in.** It needs `igVec4f(float, float, float, float)`. Any spelling of that constructor moves `func_002D4DB0` in `game_2D2310` from 80.66% to 80.44% (six spellings, inside and outside the class). Without it the object returns to the same hash, so the cause is this header line, not the flake names2 noted. Named rows with a temporary matrix need no constructor but put the rows above the matrix (22 to 110 lines). `float matrix[16]` stays; needs a ruling.
- **Field setups (5, `NON_MATCHING`):** igCamera and igAnimationCombiner as generated; igSceneInfo with `GENVAR=scope`; igAttrStackManager once `string()` joins `D_004397F8` (`.word`s "_numAttr") to `D_00439800` ("Stacks"), a split artefact of one string, "_numAttrStacks"; igTransformSequence1_5, whose field at `first + 5` is an `igUnsignedCharArrayMetaField` (factory `func_00118480`) with `_num` = 3 at 0x34. That store takes a scoped local; a cast on the call misses by 5 lines.
- **Meta-enum getters (10, `NON_MATCHING`):** `t/genenum.py` as it stands, with `func_0015BF90`'s prototype in the unit.
- **One-instruction slot bodies (30, linked):** `t/genslots.py`, `t/sigbase.py`, then `autofix.py` for overrides missing in a class or left `void`. `igTransformSequence::vfuncC4` returned `igRef<igVec3fList>` by value in the generator's first try, 9 lines against 2; declared `igVec3fList*` with `return _scaleList;` it is exact.
- **Not started:** M0335, M0337, M0339, M0342 (forms in `handoff/alch14.md`) and the `instantiateVtable` diffs, for time. The header matter above took the rest of the clock.

## names2, 2026-11-08
22 names game files used, then 68 exact. Gate: 68 better, 0 worse, 5273 -> 5341 matched, byte-identical. Scripts in `build/names2/`: `ren.py`, `gen7.py`, `dropnm.py`, `fieldk.py`, `patch_f.py`, `patch_f2.py`, with alch14's `gen_f.py`, `keep.py`, `insdecl.py` and names1's `chk.py`.
- **Renames.** Seven `_Meta` symbols, `_Meta__14igMaterialAttr` (`D_0046EEA0`), `_Meta__19igBlendFunctionAttr` (`D_0046F1D8`), and 13 functions read from their assembly: `getStaticMeta__7igGroupFv` (`0x1DDF70`), `arkRegister__7igGroupFv` (`0x1EDBD0`), `arkRegister__11igSceneInfoFv` (`0x1E7040`), `arkRegister__19igAnimationCombinerFv` (`0x1F8AF0`), `getClassMeta__19igAnimationCombinerFv` (`0x1F8BE0`), `arkRegister__19igBlendFunctionAttrFv` (`0x10D690`), `registerClass__14igMaterialAttrFv` (`0x108A50`), and the `instantiateFromPool` of igAnimationCombiner (`0x1F87E0`), igTimeAttr (`0x103AC0`), igTextureStateAttr (`0x103FF0`), igTextureMatrixStateAttr (`0x104280`), igTextureMatrixAttr (`0x104510`), igLightingStateAttr (`0x108CB0`). Game files declare the mangled name inside their `extern "C"` block and keep their declared types; `alchemy_1DDC30.c` now writes `igGroup::arkRegister` and `igGroup::getStaticMeta`, not thunks by address.
- **Class families (52 exact).** `gen7.py UNIT THUNK CLASS...` writes registerClass, getClassMeta, getStaticMeta, getMeta, instantiateFromPool and instantiateVtable from fixed forms and parses arkRegister's arguments from the assembly (dependencies from the data, `a1` as the bool). The seven classes give 35 in `alchemy_1DDC30`, alch12's attrs 17 in `alchemy_1027D0`, including the `instantiateVtable` of igMaterialAttr and igBlendFunctionAttr.
- **`instantiateVtable` of the seven classes: all miss, by 64-99 lines** (ours 93-132 lines, the original's 43-57). It calls destructors out of line where we inline them, alch14's reading. Their `INCLUDE_ASM` lines stand, so no rows.
- **Field setups (16 exact, `NON_MATCHING`).** `gen_f.py` now writes the byte stores `_resetMethod` (0x24), `_persistent` (0x26), `_shallowCopyMethod` (0x27), `_deepCopyMethod` (0x28), `_refCounted` (0x3C) and `_construct` (0x34) in the assembly's order, and the setters `func_001375E0`, `func_0016A420`, `func_0016E2D0`. Source order is what picks the registers for the values: igGroup needs `_resetMethod = 3` before `_construct = true`.
- **Two object references only (igSkin, igProperty, igInterpretedShaderData, igBlendListRecord): one local per field.** A reused `field` puts `meta` in `s0` and `first` in `s1`; `field` and `field2` give the original's `s1` and `s0`. All four exact, alch14's open puzzle. A fifth class of this shape would take it too: try it before reading a diff.
- **`igPsx2EnvironmentMapShader`:** its tail store is at 0x40, `_writeProxy`, where `gen_f.py` assumes `_abstractProxy` (0x3C). The generator still writes `_abstractProxy` for every `getClassMeta` tail: read the offset.
- **Three misses, dropped:** igNode (35 lines) and igAnimationCombinerBoneInfo (25): one field takes `func_0014CB20` and a byte store, and the store falls in the next call's delay slot. It wants `igMetaField* f = func_0015DB30(...)`, `func_0014CB20(f, v)`, then the store, which `gen_f.py` doesn't write. igGeometry (48 lines against 84): not read.
- **Compiler output can differ for one source.** The first gate run gave `func_002D4DB0` 80.44% with `mtc1`/`mov.s` pairs swapped; three rebuilds of the same file and every later run gave the 80.66% object, the same as the main checkout's. So a single unexplained 0.2% drop on an untouched file is worth one more build before reading it.

## alch14, 2026-11-08
`alchemy_1DDC30`: 57 exact, no misses in the source. Gate: 57 better, 0 worse, 5128 -> 5185 matched, byte-identical. Scripts: `build/alch14/gen_a.py`, `gen_f.py`, `keep.py`, `insdecl.py`, `inc2.py`, with the alch11 set in `build/alch14/t/`.
- **Module functions (36, linked), all `extern "C"` under their `func_` names, signatures read from the code.** M0005 thunks `void f() { g(); }` (those not in any vtable). M0062 `g(); func_0015E090(h);`. M0208 `D_x = igTraversalFunctionList::instantiateFromPool(func_001523F0());`. M0202 `void f(igMetaObject* meta) { g(D_x, meta); }`. M0333 `if (D_x) { igObjectRef::release(D_x); }`. M0007 under `func_` names that game files use, `{ T::registerClass(); return (T*)func_0015D620(T::_Meta, pool); }`. M0013 `func_001E9670`. In this unit `func_0015E090` takes `void (*)(igMetaObject*)`: `func_00207370` hands its argument to `func_0015DE80`. `D_00473CB0`, `CB8`, `D_00473D70`, `DA0` and `FF8` are raw `igTraversalFunctionList*` here. Each is really a global `igRef` created and released by hand (a plain store, and a release with no store); the raw pointer is the form with no destructor call. That form needs a ruling.
- **Field setups (21, `NON_MATCHING` for their tables):** `gen_f.py` parses the asm between `func_0015DB70` and `func_0015DBF0`. Object references: `field = (igObjectRefMetaField*)func_0015DB30(meta, first + k); if (!T::_Meta) { T::_Meta = func_00120590(D_00470908->_metaObjectPool); } field->_metaObject = T::_Meta;`, plus `field->_construct = true` when `sb 1, 0x34` is there, often in the next call's delay slot. Setters: `func_0014CB20(func_0015DB30(meta, first + k), v)`. Tail: `func_0015E080(thunk)`. Factories named `instantiateFromPool__...` are `(igMetaFieldFactory)T::instantiateFromPool`. Slot globals get `Class_kname` lines in `config/symbol_addrs.txt`. 21 of 24 generated were exact.
- **Three misses, not kept:** igSkin, igProperty, igInterpretedShaderData, two object references only. The original has `first` in `s0` and `meta` in `s1`, ours the other way, 10 lines; everything else is equal. Their `INCLUDE_ASM` lines stand, so no rows.
- **`instantiateVtable` (58) tried and dropped, 0 exact.** Only two diffs were read. igGroup: the prefix through the constructor matches, then the original calls `igRef<T>::~igRef()` (`func_001DF8B0`) and the parent destructor (`func_001DF930`, M0319) out of line where we inline them, so it waits for lane names1. igRenderPackagePool: it needs the template base whose vtable is `D_0046D230`, row 16's typed-list twins, and the other 11 of M0322 have the same shape. The rest are assumed to fail the same way as igGroup, from their sizes, unread (ours is larger in most, smaller in igSorter and igCommonTraversal).
- **Facts.** `func_00238360`..`func_00238550` are `vfunc58` of `igTObjectList<T>` and `igTNonRefCountedObjectList<T>`, template members at the end of the unit, already named in `config/symbol_addrs.txt`; `targets.py` lists them by the file name. Seven classes' `_Meta` still have `D_` names because game files use them (`handoff/alch14.md`), which blocks about 30 generated functions.
- **Families left.** Field setups with `func_001375E0`, `func_0016A420`, `func_0016E2D0`, `func_0013F9F0` (forms in 1027D0 and 18D5C0), then `func_001465F0`, `func_001D7C70`, `func_001D7E90`, `func_0014DDE0`, `func_001254C0`, and stores at 0x3C and 0x24..0x28: extend `gen_f.py`'s segment loop.

## alch20, 2026-11-08
`alchemy_1169E0`, hand-written by size with `ls2.py` (owner, resolved slot declaration, body; skips template members). First batches: 151 and 44 blocks, all exact at the first clean compile. Gate: 195 better, 0 worse, 5619 -> 5814, byte-identical. All linked, none behind `NON_MATCHING`. Scripts in `build/alch20/`: `ls2.py`, `gen1.py`, `gen2.py`, `h1.c`, `h2.c`, `ren2.py`, `drop.py`, plus alch19's `try1.sh`, `t/sig.py`, `t/applysyms.py`.
- **Meta-field slots.** 0x54 of each field class is `igMetaField* vfunc54() { return D_x; }`, the type instance its `func_00116C40`-style creator fills. 0x5C of an array field is `unsigned short vfunc5C() { return _num * N; }`, with no multiply for a byte element, which gives the target's `lhu`.
- **Memory pools.** 0x58, 0x80, 0x84, 0x9C, 0xA4, 0xE8, 0x15C return `igResult` through the hidden pointer, so `this` is in `a1`: `return D_0042B278;` is failure, setters store and `return D_0042B270;`. 0x84 and 0x9C take `unsigned long` (`sd a2`, into `_size` and `_maxSize`). 0xC4 is `void* vfuncC4(unsigned int size)`, 0xC8 `alloc(size, align)`, 0xD4 `(block, size)`, 0xF4 `vfuncF4(block)`: all jump to the class's own `vfunc180` (alias) or `vfunc184` (arena) `(block, size, alignment)`, and 0xD8 passes all three on. 0xC0 is `vfuncC4(_elementSize)`. 0xB0 and 0xBC are `_maxSize - _allocedBytes`, or `- _allocedBytesWithOverhead` on arena and malloc.
- **Meta-field copies.** 0x58, 0x68, 0x70, 0x88, 0x8C, 0x90 of `igMetaField` are `memcpy`s of `_size` bytes at `_offset`, from the value, `_default` or a second object. `igObjectRefMetaField` turns the same slots into `func_00163050(this, object, value)`, the counted store.
- **Headers.** Most classes do not declare the slots their vtable overrides, so `t/sig.py` needs an `add` line for each (`Class|SLOT|decl|add`).
- **Small forms.** `_semaID != -1` gives `not; sltu`. `_data != 0` on a pointer gives `sltu`. An out-of-line `_symbols->_count / 4` gives the usual `bgez`, `sra`, `addiu 3`. `unsigned long size = _size; if (size) { return size; } return _systemAllocated;` gives the `beqz; nop; b; nop` shape with no second load.
- **Template members** (`igTDataList<T>` 0x44, 0x54, `igTObjectList<T>` 0x58) are bare `INCLUDE_ASM`s under `func_` file names, named with `<` in `config/symbol_addrs.txt`. They come with the instantiations, so leave them for the data move. They are the 0x18D160-0x18D550 block the old hand-off called "global getters".
- **Not written.** `igContext::vfunc54` is an empty body under a `bool` declaration. `igMetaField::vfuncCC` needs `igStringMetaField::vfuncCC` changed with it. `igArenaMemoryPool`'s `_arenaState` at 0xC is really a pointer (reads at 0x7EC, 0x7F0, 0x808); it is typed `unsigned char[4]`.

## alch50, 2026-11-08
`alchemy_1911B0`, 1 linked (igPsx2VertexArray1_1 0xA8 out of its guard), 1 miss closer (gate 6465 -> 6465). Scripts in `build/alch50/`: alch45's `ts.sh`, `t/chk.py`, `t/put.py` copied, `a0.txt` (the two blocks), `perm.py`/`perm2.py`/`perm3.py` (declaration-order searches for 0xA0, 24 builds each).
- **0xA8 links with its `.sdata` floats.** `tools/unguard_loop.sh alchemy/alchemy_1911B0 build/alch50/report.json` took it out of the guard and the executable stayed byte-identical: data placement now handles its `$gp` literals.
- **igPsx2VertexArray1_1 0xA0** (`0x1C5D90`) went from 91 to 2 of 97 words off. The fix for the shared `255.0f`: one `unsigned int` local per channel (`alpha = (unsigned int)(scale * a)`, then blue, green, red), packed in one expression `(alpha << 24) | (blue << 16) | (green << 8) | red`; MWCC then loads `255.0f` again for each channel, as the target does, and the `or` order matches. The float registers follow the reverse of the definition order: `float scale = 128.0f;` first, then `b`, `g`, `a`/`r` gives the target's `f5`, `f4`, `f3`, `f2`/`f1`. Left: the target loads `color->z` before `color->x`, ours the other way (two swapped `lwc1`); no order of the four loads, with or without separate declarations or a moved `scale`, gives both.

## alch45, 2026-11-08
`alchemy_1911B0`, 10 more exact (gate 6396 -> 6406), 1 miss. Scripts in `build/alch45/`: `ts.sh BLOCKS [-v]` (builds the objdiff object and prints every block's score; `-v` writes the diffs to `build/alch45/diff.txt`), `b1.txt`..`b4.txt` (the blocks), and alch42's `t/put.py`, `t/chk.py` copied file by file.
- **Point-sprite slot 0xA0 is `(int corner, int index, const igVec2f* value)`** in igPointSpriteExt and igPsx2PointSpriteExt (`vfuncA0__16igPointSpriteExtFiiPC7igVec2f`, `vfuncA0__20igPsx2PointSpriteExtFiiPC7igVec2f`). The parent writes `value` at vertex `index * 6` (corner 0) or `+ 3`, then reads vertices `+ 1` and `+ 2` into a temporary, replaces component `corner` (then `!corner`) and writes them back to `+ 1`/`+ 5` and `+ 2`/`+ 4`. Exact with `coord[corner] = (*value)[corner];`, which needs an `operator[]` on igVec2f (added to `igTypes.h` like igVec3f's, alch6). The PS2 override reads both texture units into two temporaries and is exact only with the two `vfuncC0` calls written in each branch of `if (corner == 0)` and the `y` store first.
- **igPsx2VertexArray1_1 0xA8** (packed colour to floats, behind `NON_MATCHING` for its `.sdata` floats) is exact: alpha scale `((packed >> 24) > 128) ? 1/127.5 : 1/128`, the other channels `0.003921568f * (float)((packed >> N) & 0xFF)`. **0xC4** calls slot 0x5C twice and drops both results (alch34's ruling on dropped virtual results), then reads the texcoord as 0xC8 does: exact and linked.
- **igVertexData helpers.** The list loops search an `igVertexDataList` (count 0x8, data 0x10); the elements are `igVertexData` (`_componentType` 0x10, `_componentIndex` 0x14, `_userID` 0x1C). `0x1A87E0`/`0x1A8810` are the compares, `0x1A8850` `(list, type, index)` and `0x1A88C0` `(list, type, userID, index)` the loops; `0x1A8850` passes 0 as the unused fourth argument of `0x1A87E0`. The loops keep `t0`..`t2` across the call only when the compares have internal linkage: with `extern "C"` globals the loops save `s0`..`s5`. Written as `static` functions inside an `extern "C" { }` block (local `t` symbols named `func_001A87E0`/`func_001A8810`), all four are exact. New construct, proposed for a ruling: the original's compares were file-local.
- **Point-sprite size helpers.** `0x1A6F80` and `0x1A6FA0` are in no vtable; igParticleArray 0x68 and `func_001C9A30` call them on the extension at igParticleArray 0x30. They forward to the vertex array's 0xCC `(index, float)` and 0xD4 `(index, const igVec2f*)`, the second through a member-wise local copy of the vec2. Both exact as `extern "C"` module functions with an `igPointSpriteExt*` first parameter (the provisional ruling); their member names are unknown.
- **Miss.** igPsx2VertexArray1_1 0xA0 (`0x1C5D90`), 91 of 97: ours shares one `255.0f`, the target rematerialises it per channel. Row in `hard-functions.md`.

## alch42, 2026-11-08
`alchemy_1911B0`, 22 more exact and linked, no misses (gate 6313 -> 6335). Scripts in `build/alch42/`: `sigs.py` (slot signatures into the four headers), `ren.py` (renames in `symbol_addrs.txt` and `INCLUDE_ASM`, plus bodies), `va.py`, `va2.py`, `docs42.py`; alch34's `t434.sh`, `t/chk.py` and friends copied file by file.
- **PNG read callback** (`0x1B03B0`): `((igFile*)png_get_io_ptr(png))->vfunc64(data, 1, length);`, with `png_get_io_ptr` declared `extern "C"` in the unit. Exact on the first try.
- **Slot signatures from the bodies.** igVertexArray and igPsx2VertexArray1_1: 0x6C `(int index, const igVec3f* value)`, 0x70 `(int index, igVec3f* value)`, 0x9C `(int index, unsigned int color)`, 0xA0 `(int index, const igVec4f* color)`, 0xA4 `unsigned int (int index)`, 0xA8 `(int index, igVec4f* color)`, 0xC0 `(int unit, int index, const igVec2f* value)`, 0xC4 `(int unit, int index, igVec2f* value)`. igPointSpriteExt and igPsx2PointSpriteExt: 0x88..0x9C the same shapes as the vertex-array slots they call, 0xA4 `(int corner, int index, igVec2f* value)`, 0xA8 `igVec2f* (int corner, int index)`. Const on the setters follows the header's existing 0x84/0x90/0xD4 lines; pointer against reference can't be told from the code. 0xA0 of the point sprites keeps its `()` placeholder.
- **Exact:** igPointSpriteExt and igPsx2PointSpriteExt 0x88, 0x8C, 0x90, 0x94, 0x98, 0x9C, 0xA4, 0xA8 (16; the PS2 forms are `if (_vertexArray->_usageFlags & 0x10) { [return] _vertexArray->vfuncXX(...); } else { [return] igPointSpriteExt::vfuncYY(...); }`, the parents' loops `for (int i = 0; i < 6; i++) _vertexArray->vfunc9C(index * 6 + i, color);`, and 0xA4/0xA8 an if/else on `corner == 0`). igPsx2VertexArray1_1 0x6C, 0x70, 0xC0 (`int slot = unit + 11;` as in 0xC8), 0x9C and 0xA4 (colour packing, below).
- **Colour packing.** 0x9C is exact as `(color & 0xFFFFFF) | (((color >> 1) & 0x7F000000) + (color & 0x1000000))`; 0xA4 as `unsigned int high = (color & 0x80000000) >> 7; return (color & 0xFFFFFF) | (high + (((color & 0xFF000000) - high) << 1));` (both first tries).
- **Not done.** igPointSpriteExt 0xA0 (`0x1A6D20`, a corner flag, an index and a float pair, six texcoord writes through 0xC0/0xC4) and igPsx2PointSpriteExt 0xA0 (`0x1BF5F0`); igPsx2VertexArray1_1 0xA0 and 0xA8 (float colour conversions with unsigned float-to-int) and 0xC4 (calls slot 0x5C twice before the read, so likely an inlined accessor). The search helpers `0x1A87E0`/`0x1A8810` and their list loops `0x1A8850`/`0x1A88C0`: callers keep `t0`..`t2` across the call, so they are same-unit leaves; the list has its count at 0x8 and data at 0x10 and the elements compare fields 0x10, 0x14 (and 0x1C); callers are igPsx2VertexStream 0x58/0x60 and five `func_001Cxxxx`. Owner class not found yet.

## alch34, 2026-11-08
`alchemy_1911B0`, 2 more exact and linked, no misses (gate 6177 -> 6179). Scripts in `build/alch34/` (copies of alch31's, repointed): `docs34.py`, `b54.c`.
- **`igContext::vfunc54`** (`0x139D60`) is named `vfunc54__9igContextFi` (its `INCLUDE_ASM` in `alchemy_1169E0.c` renamed, body still asm). igVisualContext's override (`0x1C9420`, formerly `func_001C9420` calling `func_00139D60()`) is now `bool igVisualContext::vfunc54(int capability) { return igContext::vfunc54(capability); }`, `vfunc54__15igVisualContextFi`, still exact.
- **igImage slot 0x54 is `void vfunc54(igImage* other, bool flag)`** (`vfunc54__7igImageFP7igImageb`, body still asm). igFileImagePng 0x54 (`0x1B0440`) and igPsx2Image 0x54 (`0x1B7080`) are exact as `igFileImage::vfunc54(other, flag); other->getMeta();` (igMemoryImage for igPsx2Image): the target calls slot 0x50 of `other` and drops the result. The `bool` flag passes through `a2` untouched.
- **Not done: igPsx2PointSpriteExt 0x88..0xA8.** Bodies read: `if (_vertexArray->_usageFlags & 0x10) _vertexArray->vfuncXX(...); else igPointSpriteExt::vfuncYY(...);` with 0x88 -> vertex array 0x6C, 0x8C -> 0x70, 0x90 -> 0x9C, 0x94 -> 0xA0, 0x98 -> 0xA4, 0x9C -> 0xA8. The parents (`0x1A6B60`..`0x1A6F10`, still asm under `...16igPointSpriteExtFv` names) take `(int index, ptr)`: 0x88 copies an `igVec3f` from `a2` into 12-byte entry `index` of the array at `_vertexArray->(0x8)->(0x40)`, 0x8C copies it out to `a2`; 0x90/0x94 loop `i < 6` calling the vertex array's 0x9C/0xA0 with `(index * 6 + i, a2)`; 0x98/0x9C tail-call 0xA4/0xA8 with `(index * 6, a2)`. igVertexArray's 0x6C, 0x70, 0x9C..0xA8, 0xC4 are pure `()` placeholders, overridden in igPsx2VertexArray1_1 (also `()`), so the slot signatures change in igVertexArray, igPsx2VertexArray1_1 and igPointSpriteExt together, with their new mangled names.

## alch31, 2026-11-08
`alchemy_1911B0`, 11 more exact and linked, no misses (gate 6121 -> 6132); two forwarders already in C were renamed. Scripts in `build/alch31/` (copies of alch24's, repointed): `t434.sh BLOCKS` (build the objdiff object and score blocks already in the unit, for guarded functions), `docs31.py`.
- **Extension context setters.** Slot 0x6C of igPointSpriteExt, igPsx2DisableExt, igPsx2DecalExt, igPsx2MultiTextureExt, igPsx2ScissorExt, igPsx2BlendEquationExt (sets only when the context is non-null and none is set yet) and igPsx2PointSpriteExt (parent call, then its own `_context` at 0x188) are exact with `_context = (igPsx2VisualContext*)context;`.
- **`_vertexFormat` is `unsigned int`.** igVertexArray1_1's member changed type with the same name; slot 0x5C returns `&_vertexFormat` and the six blend tests read `_vertexFormat & 0x400000` (0x800000) without casts. All stay exact.
- **`igVisualContext::vfunc434`** is exact as `if (field >= 47) { return ...; } return -1;`. The flag form (`int handle = -1; if (...) handle = ...;`) put the compare in `v1` and an if/else gave branch-and-jump; its `hard-functions.md` row is removed.
- **igImage slot 0x2C** (`0x1A2750`): releases `_pName` through `func_00160D80(this, _pName)` and frees `_pImage` when `_localImage`. igFileImagePng 0x2C (`0x1B0430`) and igPsx2Image 0x2C (`0x1B7070`), which called it as `func_001A2750()`, are now `igFileImage::vfunc2C()` and `igMemoryImage::vfunc2C()` overrides (new `vfunc2C__*` names).
- **igPsx2Image 0x48/0x4C** call the non-virtual igImage helpers `func_001A37D0`/`func_001A3B40` (declared `extern "C"` with an `igImage*`), with slot 0x80 when `_order` is 0x66 (0x48), or 0 or 0x64 (0x4C, which sets 0x64 first).
- **Not done.** The PNG read callback `0x1B03B0` calls `igFile` slot 0x64 as `(io, buffer, 1, length)`. Giving that slot parameters changes the signature of the existing `vfunc64()` in igFile, igMemoryFile and igProgramFile (alch30's unit), so it is more than adding a declaration. Adding a second, overloaded virtual would add a vtable slot. Left for a ruling.

## alch24, 2026-11-08
`alchemy_1911B0`, 18 more exact, 1 miss (gate 5943 -> 5961). `igImage::arkRegisterFields` from `gen2.py` unchanged (behind `NON_MATCHING` for its tables; its 21 `igImage_k_*` slots are named). The two stencil-mask slots 0x290 and 0x298 are now `vfunc290(unsigned int readMask)` and `vfunc298(unsigned int writeMask)` in igVisualContext and igPsx2VisualContext, and `alchemy_1027D0.c` calls them by their mangled `extern "C"` names. igPsx2VertexArray1_1 slots 0x5C, 0xAC, 0xB0, 0xB8, 0xBC, 0xD8, 0xE8, 0xEC, igPrimLengthArray1_1 0x4C and six module functions (`0x1A7590` bit count, `0x1A0310` scaled index clamp, the libpng allocator and free callbacks `0x1B0390`/`0x1B03A0`, two empty callbacks) are linked. Scripts in `build/alch24/` (copies of alch21's, repointed): `docs24.py`.
- **Field captured before a virtual call.** The blend-weight slots load `_blendWeights` (or `_blendIndices`) into a saved register before calling slot 0x5C: `float* weights = _blendWeights;` and then `weights[weight + vertex * count]` is exact; indexing the member directly loads it after the call.
- **Reference to a member.** igPsx2VertexArray1_1 0xE8 and 0xEC keep `&_vdata` in `s0` (`addiu s0,a0,8`) and reload `_vdata` from it after each free. `void**& vdata = _vdata;` is exact on the first try; the member alone keeps `this` and reloads `8(s0)`. New construct, proposed for a ruling.
- **Miss.** `igVisualContext::vfunc434` (`0x19FB90`): the flag-return form `int handle = -1; if (field >= 47) handle = ...;` matches except the condition register (`v1` against the target's `v0`); `return` early and a ternary give a branch-and-jump shape. Row in `hard-functions.md`.
- **Gate note.** `game_2D2310:func_002D2730` read 91.17% in this lane's start report and 89.16% after the first gate. Its object is byte-identical with and without this lane's header changes (rebuilt with the old igVisualContext headers and compared), and 89% is the score its `hard-functions.md` row gives, so the start report looks like the odd one. Proposed in `handoff/alch24-gate-proposals.txt`.

## alch21, 2026-11-08
`alchemy_1911B0`, 58 more exact (gate 5619 -> 5677): the nine bodies alch19 left for the rename (callers in `game_3D4F40.c` and `alchemy_1027D0.c` now declare the mangled `extern "C"` names), igImage's meta functions (`D_00471418` is now `_Meta__7igImage`), the light getters at `_pLightList`, texture-list slots, igImage, igVertexStream, igVertexArray2Helper, igPsx2VertexStream and igParticleArray slots. Scripts in `build/alch21/`: `lsown.py MIN MAX [CLASS|-] [LO HI]` (owned bodies not used by name in other C files), `hdr.py CLASS...`, `repl.py`, `lsnames.py`.
- **getMeta emits the vtable.** Defining a class's `getMeta` in C makes MWCC emit `__vt__` into `.vtables`, which clashes with the asm vtable (`multiple definition`). Keep every `getMeta` behind `NON_MATCHING`, as the unit already does. Once any slot of igImage is defined, its placeholder slots need mangled names (`vfunc54__7igImageFv` and nine more were added).
- **Reversed vec3 copy.** Loads z, y, x into f1, f2, f0 and then stores x, y, z: an inline `igVec3f::set(a, b, c)` (arguments are evaluated right to left) is exact; locals in any order are not. Added to `igTypes.h`, proposed for a ruling.
- **Flag returns.** `int result = 0; if (...) result = 1; return result;` gives `addiu v0,zero,1` with a `move v0,zero` in a delay slot; a `bool` gives `daddiu`.
- **Entry views.** `igPsx2LightEntry` now has `_0C` vec3, `_1C`/`_2C`/`_3C` vec4, `_4C` vec3, `_58` float, `_60` vec3; `igPsx2TexEntry` has `_0C`, `_10`, `_50` (dirty flag) and `_74`..`_80`. `_videoMode` is viewed as `igPsx2VideoMode` (bytes 0 and 1, ints at 4, 8, 0x10, 0x14, float at 0xC).
- **Blocked.** `0x1BDAB0`, `0x1BDAD0` (empty slots 0x290 and 0x298) are exact but called by name from `alchemy_1027D0.c`: back to `INCLUDE_ASM`. The `vfunc6C(igVisualContext*)` setters of the extensions (`0x1A5D70`, `0x1B5B30`, `0x1B6F90`, `0x1B8B20`, `0x1B8E10`, `0x1B6EB0`) need `igContext`'s slot 0x6C to take the context, but `igContextExt::vfunc6C()` is defined without one in `alchemy_1169E0.c`.

## alch19, 2026-11-08
`alchemy_1911B0`, 106 exact (466 -> 572 of 1,178): 20 field setups behind `NON_MATCHING` for their tables, 86 hand-written slot and module functions linked. Gate: 106 better, 0 worse, 5451 -> 5557. Scripts in `build/alch19/`: `gen2.py`, `try1.sh`, `lssm.py MIN MAX` (a size range with owner class and compact body, the best survey tool here), `sv2.py` (masked groups), `h1.c`, `h2.c`, `h1.sig`, `h2.sig`, `revert_skipped.py`.
- **The unit's shape.** Of the 712 unwritten only about 110 are twins; `sv2.py` finds 573 distinct bodies. Most are igPsx2VisualContext's own slots, so generators give little after field setups and the fast way is `lssm.py`, reading bodies by hand in batches. 70 of the first 70 and 26 of the next 28 ended exact.
- **Field setups.** `gen2.py` gains `func_0016DF50`, `func_00138B10`, `func_00169EA0`, `sw int, 0x34` as an array field's `_num` (type from the factory), `sh 0x14` as `_size`, and `_alignmentType` at 0x44 of igMemoryRefMetaField. A typed field with one store needs a local: `((T*)func_0015DB30(meta, k))->_metaObject = X` evaluates X first and keeps it across the call in a saved register. `igPsx2VertexStream`, `igVertexStream`, `igPsx2UserUCodeExt` need `GENVAR=scope`.
- **List views.** `_pBufList`, `_pLightList` and `_pTexList` are raw refs to lists with their array at 0xC and elements of 0x30, 0x90 and 0x88 bytes. `lw a0, 0x364(a0)` (the list in `a0`) comes from an inlined member, `list->at(index)->_field`, in all 14 accessors; a local misses by three registers. The `at` member is a new construct, proposed for a ruling. `_currentMaterial` is a material with five `igVec4f`s at 0x04, 0x14, 0x24, 0x34, 0x50 and a mode at 0x4C.
- **Redundant-state counters.** `D_00471F80` and neighbours count sets that change nothing: `if (_x == v) { D_x++; } _x = v; apply();`. The state is stored either way.
- **Small forms.** `bool` passed on to an `int` parameter gives the `andi ...,0xFF` the target has; to an `unsigned char` parameter it gives a plain `move`. `return _dlistErrors == false` gives `xor v0,v0,zero; sltiu`, where `!_dlistErrors` gives `sltu; xori`. `_vdata[unit + 11]` folds the index into the load's offset; `int slot = unit + 11;` keeps the `addiu`. `index * _particleDataSize` orders `mult` as the target does. The clamp `unitID = unitID < 15 ? unitID : 15;` is exact.
- **Blocked, exact but left asm** (their `func_` names are used by C files, and `applysyms.py` prints `SKIP`, so read its whole output, and a skipped block must go back to `INCLUDE_ASM`; `revert_skipped.py` does it): `0x1A5B30` (game_3D4F40.c), `0x1B5EB0`, `0x1BD260`, `0x1BD2A0`, `0x1BD860`, `0x1BD990`, `0x1BD480`, `0x1B2BC0`, `0x1B32A0` (alchemy_1027D0.c). Their bodies are in `build/alch19/h1.c` and `h2.c`; the rename pass unblocks them.
- **Families left.** Slots read by hand, by size, with `lssm.py`: light getters at `_pLightList` (0x1BA0A0-0x1BA1A0, vec3/vec4 copies, same `at` form), `igPointSpriteExt`, the stat-counter setters with a call to `func_0024xxxx`, `igImage`'s members (its `_Meta` is `D_00471418`, used by game_3D4F40.c, so `igImage`'s meta functions and setup are blocked). Field setups: `igVisualContext` (should generate now with `_alignmentType`, it has `func_00120590` into `_memType`; retry), `igPrimLengthArray1_1` (`func_0015AEA0`), `igPsx2VisualContext` (`func_0014C990`), `igPsx2VertexArray1_1` (name table). Copy constructors of `igVec2f`, `igVec3f`, `igVec4f` out of line (`0x1A4CD0`, `0x1A4CF0`, `0x1A4D20`, `0x1BE960`, `0x1BE980`, `0x1BE9B0`) are weak-copy position questions: leave them.

## alch16, 2026-11-08
`alchemy_1DDC30`: 47 field setups exact, all behind `NON_MATCHING` for their tables or strings, none missing in the source. Scripts in `build/alch16/`: `gen2.py` (replaces `gen_f.py`), `try.sh`, `varr.sh`, `showdiff.py`, `addsyms.py`, `inc2.py`.
- **Generator.** `gen2.py` walks the asm in execution order (a delay slot before its call), follows constants and addresses through registers, and writes statements in the order of the stores. Every store stays where the assembly has it, so a field's `_metaObject`, `_resetMethod`, `_construct`, `_persistent` come out in asm order without a search.
- **Field store names.** `igMetaField`: 0x24 `_resetMethod`, 0x26 `_persistent`, 0x27 `_shallowCopyMethod`, 0x28 `_deepCopyMethod`, 0x29 `_constructCopyMethod`, 0x1C `_externalEnumStorage`. `igObjectRefMetaField`: 0x34 `_construct`, 0x38 `_metaObject`, 0x3C `_refCounted`. `igMemoryRefMetaField`: 0x35 `_destruct`, 0x38 `_memSize`, 0x3C `_memType`, 0x40 `_releaseOnCopy`, 0x41 `_releaseOnReset`. `igEnumMetaField`: 0x34 `_getMetaEnumFunction`.
- **Register-only misses solved.** igSkin, igProperty, igInterpretedShaderData, igBlendListRecord, igNode and igPlanarShadowShader differed only in which of `s0`..`s2` held `meta`, `first` and the field. igActor, igCommonTraversal and igTransformSequence got the same treatment unread: the first two had many diffs before their matrix rows were reversed at the same time, so their need for a scope is unproved. A scope per field (`{ igObjectRefMetaField* field = ...; ... }`) and one local per field (`field1`, `field2`) are both exact. A single shared `field` local is what misses. The other 38 are exact with a shared local; whether they are exact with a scope too is untested. The scope form is what is committed for these nine.
- **Setters.** `func_0014CB20(field, int)`, `func_001375E0(field, bool)`, `func_0016A420(field, NULL)`, `func_0016E2D0(field, unsigned short)`, `func_0014DDE0(field, long)`, `func_001465F0(field, float)`, `func_0013C700(field, double)` (the value travels in `a1`; `-1.0` arrives through `pcpyld`), `func_0016DD70(field, unsigned char)`, `func_00163120(field, const char*)`. A setter whose result register is used once is written `func(func_0015DB30(meta, k), v)`.
- **Defaults by address.** `func_0013F9F0(field, &value)`: a data address in `a1` is `static int defaultValueN = V;`. `func_001D7C70` and `func_001D7E90`: a stack `igVec3f` or `igVec4f` filled by member, with `field` in a local of type `igMetaField*`, set before the members (it stays in `a0`). Zero or nonzero floats both appear as plain `sw`.
- **Four-row matrix default.** `func_00103A30(out, row0, row1, row2, row3)` copies four `igVec4f` rows into a 64-byte matrix; it is out of line in 1027D0. The stores are row 3 first, row 0 last, which is what right-to-left evaluation of temporaries as call arguments gives, so the real source is probably `igMatrix44f m(igVec4f(...), ...)`. Committed form for a ruling: `float matrix[16]; igVec4f row0..row3;` filled from row 3 down, `func_001D5D70(field, (const igMatrix44f*)matrix)`, in a scope. `igMatrix44f` can't be the local until its header constructor stops calling `func_001D9A20`.
- **Typed-list stanza inside a table setup.** `{ T* field = (T*)func_0015DB50(meta, "_name"); int index = meta->_metaFields->indexOf(field); field = (T*)func_00160A90(field, true); ...; func_0015DAA0(meta, index, field); }`, with `field->_externalEnumStorage = &slot;` among the stores. igInterpretedShader has only this stanza, with no tables.
- **Not written.** igAttrStackManager (`string()` fails on its name table), igTransformSequence1_5 (an integer `sw 3, 0x34` on the field at `first + 5`: read that factory's class), seven classes with `D_` `_Meta` names (lane names2). No function was tried and left missing, so no hard-functions rows.

## alch11, 2026-11-08
`alchemy_1169E0`, four generated families, 75 exact, no misses. Gate: 75 better, 0 worse, 4994 -> 5069 matched. Scripts in `build/alch11/t/` (the orchestrator keeps them in `worker_tools/alch11/` if it wants them): `fam.py GROUP...` lists a twins group's bare functions by address (twins.tsv's unit and function columns are out of date, so it pairs by address), `gi.py`, `gen105.py`, `re107.py`, `fseq.py`.
- **M0104** (38, `NON_MATCHING` for their global): `gi.py M0104 FILE` parses FUNC:CLASS:GLOBAL, `gen_inst.py FILE` writes the blocks. Exact without a change.
- **M0046** (16, `NON_MATCHING` for their tables): `genfields.py` plus the one setter call `func_0014CB20(func_0015DB30(meta, first), 1)`. The factory `func_001252B0` is defined in this unit and takes a pool, so its table entry is `(igMetaFieldFactory)func_001252B0`.
- **M0105** (14, linked): `if (T::_Meta && T::_Meta->isRegistered()) { return func_0015D620(T::_Meta, pool); } else { return FALLBACK(pool); }`. These are really each class's `instantiateFromPool`; they stay `extern "C"` under `func_` names because other units name them so. `func_00120590` returns `igMetaObject*`, as `igArkCore.h` declares it.
- **M0107** (7, linked): `T* object;` then `object = new (T::_Meta->_runTimeSize, pool) T; func_0015EF40(object, T::_Meta);`, else `object = new (0, pool) T(T::_Meta, 1);`, one `return object;`. An `igObject*` local gives `move a0,s0` at `func_0015EF40`. Two facts from the assembly: `0x15F4A0` is a third `igObject::operator new(size_t, int extra, igMemoryPool*)` (the third argument `a2` is the pool, and it allocates `size + extra` and returns past the extra bytes); and `func_0016E300` and its twins are two-argument constructors `T(igMetaObject*, int)`, not functions, found because the second path needed the same new-expression shape as the first.
- **Not written.**
  - M0106 (13 plus `func_0018AC00`), out-of-line default constructors: `T::T() {}`, parent constructor then vtable store. M0191 and its like (`T(igMetaObject* meta, int flag)`, parent `func_0015C280` then vtable and `_size` at 0x14 set to a per-class constant, 0x4 for igIntMetaField): the seven named by this lane are in `config/symbol_addrs.txt` and the headers, bodies still assembly. `func_0015C280` is probably `igMetaField(igMetaObject*, int)`.
  - M0009 (31): read as out-of-line copies of `igRef<T>::~igRef()`, not of a one-member struct. `instantiateVtable__13igSymbolTableFv` calls `func_00119790`, `func_00119710` and `func_00119690` for its four members, with `a1 = -1`, in place of the inlined release. The field types give each T (0x1C igUnsignedIntListNoClean, 0x20 igIntListNoClean, 0x24/0x28 igStringTable). A real template instance can't land mid-unit, and a holder struct or free function would be invented code, so they need a ruling (`handoff/alch11.md`). The `instantiateVtable` callers depend on the same answer.
  - Field setups beyond M0046 (83 left): `fseq.py` prints each one's call sequence. 6 have nothing between the two table calls (112 and 144 bytes), 8 are 16 or 32 bytes with no tables (read them first), 5 are `func_0015DB30, func_00120590` twice, 12 are typed lists with a `registerClass` call. `func_00120590` here is the igMetaObject factory: read its uses before generating.

## alch10, 2026-11-08
`alchemy_1169E0`, stopped early by the usage limit after one batch: 128 one-instruction slot functions exact and linked across `0x12B150`-`0x18CE00` (all from `genslots.py` over the whole unit, so not in strict address order), none behind `NON_MATCHING`, no misses. Gate: 128 better, 0 worse, 4223 -> 4351 matched. Scripts in `build/tools-shared/worker_tools/alch10/` (README).
- Slot signatures were set in the base classes (igMemoryPool, igFile, igThread, igContext, igMetaField, igMedia, igQueue, igSemaphore, igTimer, igDirEntry, igAliasMemoryPool) and carried down with `tools/alchemy_meta.py` and `merge_overrides.py`. They are read from one-instruction bodies, so a constant's `int` is the working guess; no C caller needed a change.
- `genslots.py` wrote `igRef<T>` as the return type of a getter on a counted field, which would return by hidden pointer; the binary's body is one `lw v0`. The batch uses `T*` (`igMemoryPool* vfunc170()`, `igEventTracker* vfunc14C()`), `return _field;` through `igRef`'s conversion. `igMemoryPool.h` gains a forward `class igEventTracker;`.
- Three kinds of header line the generator did not carry, set by hand: twins1's `virtual void vfuncXX();` "vtable fills this slot" lines and other kept placeholders in subclasses (`fixkept.py`, which sets them from the base spec; a wider form of alch8's `sethand.py`; 29 lines), an override of a pure slot (`igContextExt` 0x6C), and overrides of void placeholders a class sets but does not declare (`igStringMetaField` 0x74/0xCC, `igMemoryDirEntry` 0x80).
- The unit does not include `igMemoryFile.h` from the twins block; it is included by hand after the end marker.
- A rerun of `put.py` with the same blocks prints `missing` for each block already placed; that is harmless. After the first build fails on `undefined reference` to a slot's `func_` name in the vtables' data, run `syms2.py` and `applysyms.py`, then `touch config/symbol_addrs.txt`.
- **Not written; the families surveyed for the next lane.** Forms are from reading the assembly and are not compiled yet, except the first, which alch6 and alch8 proved in other units. Groups are `twins.tsv` masked groups among targets of 200 bytes or less (1,480 at the start, 1,352 now).
  - M0104, 38 at 144 bytes (`0x116C40`...): meta-field instance creators, `gen_inst.py`, `NON_MATCHING` for their global. Next batch; parse FUNC:CLASS:GLOBAL from the assembly.
  - M0105, 14 at 96 bytes (`0x116CD0`...): `if (_Meta && _Meta->isRegistered()) return func_0015D620(_Meta, pool);` else the class's instance function. Data tables name them, so `extern "C"` under their `func_` names.
  - M0106, 14 at 64 bytes (`0x116D30`...): out-of-line constructors, parent constructor then vtable store. Every virtual of the vtable must be named before they score (matching-notes section 3).
  - M0107, 7 at 176 bytes (`0x116D70`...): the instance function passed to `func_0015E830`. Registered path: `func_0015F4A0(size, _Meta->[0x20])`, constructor, `func_0015EF40(object, _Meta)`; other path: `func_0015F4A0(size, 0)`, then `func_0016E300(object, _Meta, 1)`. `a2` holds the incoming `a0` across the first `func_0015F4A0`, so that function may take a third argument; check it first.
  - M0046, 16 at 144 bytes (`0x117290`...): field setups, `genfields.py`.
  - M0009, 31 at 128 bytes (`0x119690`...): one member's release, then `func_001004F0` if a signed 16-bit `a1` is positive (scalar deleting destructors of a one-`igRef` struct).
  - M0005, 39 at 16 bytes (`0x118D00`...), M0013's global getters (`0x122A80`...), M0066's empty `jr ra` functions (`0x12F220`...) and `genslots`' 48 `skip owners` lines: no class lists them in a vtable, so callers or the data must give the owner first.
  - `genslots`' other skips: 24 `pattern`, 11 `zero-unknown`, 7 `nofield`, 3 `typed`, 3 `nodecl`, 1 `void-typed`; `build/alch10/gs.log` is regenerated by running it.

## alch9, 2026-11-08
`alchemy_1DDC30` (scene graph, traversals, animation): small slot functions, stopped early by the usage limit. All linked; five misses behind `NON_MATCHING` (hard-functions rows). Not strictly in address order: the lane took slot functions by class, because the signatures come from the class tree, between `0x1FC7B0` and `0x237E90`. Role functions (twins and SKIP rows), constructors and destructors were left alone. Four non-role names that `twins.tsv` lists were written because their class was known (`0x207770`, `0x21CEC0`, `0x2228D0`, `0x214910`).
- **Checking before a rename.** objdiff and `fdiff.py` pair by name, so a new `func_` block can't be scored until it is renamed. `build/tools-shared/worker_tools/alch9/chk.py BLOCKS.c` compares each block's mangled function in the base object with the expected `func_ADDR`, and writes the symbol lines. A call to a function renamed later shows as one false diff (`igGroup::vfunc24`).
- **Slots.** `who.py Class@SLOT` shows which ancestors declare a slot. `stale.py [--fix]` finds a subclass's placeholder that disagrees with a base signature. Three headers hit it: `merge_overrides.py` leaves a kept placeholder alone when the generated version has no override, which happens when the subclass's vtable entry is the parent's function (igPsx2LongTimer 0x60, igSimpleShader 0xA0/0xA4, igTransformSequence1_5 0x70). The compile error is "differs from virtual base function in return type only", and it can surface in another unit (`alchemy_1169E0`).
- **Placeholder overrides.** The generator writes an override only for a base slot with a known signature, so overrides of igObject's still-placeholder 0x24 were added by hand (`addslot.py`): igAnimationCombiner, igNode, igGroup, igCommonTraversal, igIntersectTraversal. Marking igObject's 0x24 as known would add one to every class setting it.
- **Base tail calls.** `igNode::vfunc24() { igNamedObject::vfunc24(); }` and the like give `j vfunc24__8igObjectFv`: a qualified call resolves to the nearest class that defines the slot. `igTraversal::vfunc60()` called from igCommonTraversal stays a call, though the original has that body inline.
- **Counted members.** igEnvironmentMapShader2's 14 object references became `igRef<T>` (`counted.py`): its destructor `0x1FBCC0` releases them, and the setters `0x211690`/`0x211720` are exactly `_x = x` through `operator=`. Its constructor and `instantiateVtable` are still assembly, so this is not yet checked against them.
- **List insert.** igGroup's slot 0x84 stores the child to the stack, counts it from there and passes its address to `func_0013A800`: a by-value inline parameter. `igObjectList::insert(int, igObject*)` gives it exactly (41/41).
- **Early exit around a loop.** `igAttrStackManager::vfunc54` wraps the whole body in `if (_numAttrStacks > 0)`; the `blez` goes to the epilogue.
- **Identity on a branch.** `igTransform::vfunc74` calls `func_001D9A20(&_m)` only when it has a transform source: the branch target is past the call.
- **Signatures are read from code, parameter names and some types are guesses.** `igNode::vfunc64` and `igTransformSource::vfunc70` as `const igMatrix44f*` rest on `0x22B640` passing the argument to `func_001D9B90`; `vfuncB8` as `igQuaternionf*` on its 16-byte stride; slot 0xB8 tests channel bit 4 yet reads `_quatList` as slot 0xAC does (bit 2), as read, not explained.
- **Open.** The next lane's easiest targets: the rest of igTransformSequence1_5 (`0x22DD10`, `0x22DD70`, `0x22DDD0`, `0x22E2B0`, `0x2373B0`-`0x237520`), igSimpleShader (`0x227610`-`0x2377D0`), igShaderFactory, igSkeleton (`0x227C20`-`0x227DF0`; `0x237760` needs the `""` at `D_0042F108`), igStringKey, `0x1FEF00`/`0x1FEF10` (vector setters).

## game17, 2026-11-08
`game_2B7750` and `game_2BFB00` (64 functions each) turned to C; the lane was cut short by the usage limit. `game_2B7750`: 21 exact and linked, 26 `NON_MATCHING`, 17 left in assembly. It is not only opcodes: it starts with a block heap, and its opcodes work the 2D layer and the bank `D_005032D0`. `game_2BFB00` (camera opcodes): 35 exact and linked, 22 `NON_MATCHING`, 7 left in assembly. Rows in `docs/hard-functions.md`; several say "first pass only" because those functions had one build and no iteration. Gate proposals: `build/tools-shared/worker_tools/game17/gate_known_proposals.txt`.
- **Base-first loads.** Both units load `D_0048FD40` before `D_0048FD9C`, the opposite of game16's units: `u8 *op = D_0048FD40 + D_0048FD9C;` as the first local gives it. Indexing directly (`D_0048FD40[D_0048FD9C + n]`) loads the offset first.
- **A `u16` field passed on.** `func_002C07A0`/`func_002C0880`: `s32 current = D_004877F0->current;` passes the `lhu` value unmasked; a `u16` local adds `andi 0xFFFF` with an `s32` parameter. The call in `func_002BFDC0` needs that parameter to be `s32`, because the game passes a whole `lw`.
- **Slot index outside the cast.** `func_002B9EC0`, `func_002B9F60`, `func_002BA010`: `s32 slot = (u16)(lo | hi << 8) + 0x20;` then `units[slot]` keeps the unfolded `+ 0x20`. Written inside the subscript, 2.3 folds it into `+ 0x80`.
- **Pointer local for a field (game15).** `func_002C1730` went exact with `UnkActor *actor = &D_004FEA30[...]`.
- **A signed operand byte.** An `lb` among `lbu`s is `(s8)op[n]` at the argument (`func_002BA4A0`, `func_002BFD50`).
- **The flag test, unsolved.** `li 1; movz; beqz` is `if (unit != NULL ? true : false)`, but 2.3 gives the flag `v0` and the game `a1`/`a2`. Six handlers and `func_002C2990` miss mainly on that. It is not listed as a known difference: no dump was taken. Whether the ternary itself is natural C needs a ruling.
- **Local views.** Script registers `UnkScriptReg` (`D_0048FDB4`, `D_0048FDB8`: a union, as the game reads them by byte, halfword and word), the bank `UnkBank`/`UnkBankEntry`, the camera nodes `UnkCamSlots`, `UnkCam`, `UnkCamState`, `UnkCamEntry`, `UnkCamPreset`, the board `UnkBoard`. `func_002BFC30`, `func_002BFC80`, `func_002BFCB0`, `func_002C26B0` are written as `extern "C"` functions; they look like out-of-line assignment or copy members. Both are for types4's `stage.h` and a ruling.
- **Tools.** game16's set in `build/tools-shared/worker_tools/game17/`, plus `order.py` (which of the two script globals each function loads first), `toop.py` (rewrites direct indexing to `op[n]`), `sub.py` (exact replacements), `review.py` (full findings, callee reads, known-difference patterns in the asm).

## docs5, 2026-11-08: the digest before the trim

`docs/matching-notes.md` as of `0941e54`, verbatim, one level of headings down, with its lane pointers and the long wording the digest no longer carries (the digest is 25 KB from here on). Corrections made since are in the digest.

## Matching notes (digest)

Levers, one line each, pointing to `docs/matching-log.md` ("log: <lane>"); the digest wins over an old log section.

**Size:** kept under about 22 KB. A lane adds one short line per lever with its evidence pointer; the detail goes in the log.

*(GC)*: from the owner's GameCube project (CodeWarrior PowerPC), unproven for MWCC PS2; replace or delete once checked.

### 1. The gate and what to trust
- Matched only when the unit is marked matching and the build prints the OK line from a fresh marker; a possibly stale hash proves nothing.
- objdiff pairs functions by name: 100% each can still link in the wrong order; compare symbol order first.
- Masked pool and relocation fields hide wrong literals: compare the bytes too.
- The splitter can invent relocations from data words that look like addresses (`lui`/`addiu` pairs, `%hi`/`%lo` in data).
- Register-only diffs can hide behaviour (`a < b` and `b < a` can share instructions): run the gates (section 7).
- m2c (`mipsee-mwcc-c++`) gets control flow right, types and grouping wrong, and lacks VU0/COP2 and EE FPU extras (`madd.s`, `min.s`): read the disassembly.

### 2. Compiler and flags
Flags per region and file: the box at the top of `docs/compiler-id.md`; flag rulings: `docs/contributing.md` "Rulings".
- Three toolchains: game and CW runtime (`paddub` moves, `sq` saves, `sd $ra`), Alchemy and zlib/libpng (`daddu` moves, `sq` saves), Sony ee-gcc (`sd` saves). (`docs/recon.md`)
- Flags differ per file; *(GC)* the inline mode showed in the order of read-only pools. Once proven, stop trying flags: none closes a game-code blocker.
- *(GC)* Include traps: a math header made a call mangled C++; a missing varargs prototype dropped an instruction. Prototype before use.
- 3.0b38 `long` is 64 bits: 32-bit fields need `int`; a library typedef is a config change (`png_uint_32`). (log: zlib1)
- `-str readonly` puts strings in `.rodata` beside const data and jump tables (zlib, libpng, `game_340C20`). (log: zlib1, game2)
- Double arithmetic calls Metrowerks routines (`dpadd`, `dpmul`, `fptodp`...) named in `config/symbol_addrs.txt`. (log: zlib1)
- Alchemy: 3.0b52 (`addiu` case base), `-O4,s -inline level=8 -flag explicit_zero_data` (`static int x = 0;` in `.data`); zlib, libpng: 3.0b38 `-O4,p`. (log: alch1, alch4)
- Library code: compile the official file whole; configure through struct offsets, missing functions and strings, never code edits. (log: zlib1)
- Game inline setting: the default; `level=2..8` give the same objects, others lose functions; `level=4` is free and game2's chains need it. (log: compid3)

#### Known compiler differences, 2.3-991202-ra_sd
No C spelling gives these: a function missing only on them goes `NonMatching`, its row and `gate_known.txt` entry citing the number. 1-6: `docs/compiler-id.md`. 2, 4, 7 and 8 are MIPS backend switches that only 2.4 and later have (`usefloatacc`, `padloop`, `fast_fptosi`, `dividefix`). (gcevid1)
1. Narrow unsigned compares: 2.3 `sltu`/`sltiu` on a zero-extended `u8`/`u16` plus `andi`, the game `slt`/`slti`, one extension (re-masks `u8`/`s8` parameters); a switch bias as two `addi`. (compid2)
2. Float multiply-add: 2.3 `mula.s`/`madda.s`, the game `mul.s`, `mul.s`, `adda.s`, `madd.s`. (compid2)
3. Loop induction: 2.3 walks a pointer (or starts an offset with `sll r, zero, 2`); the game adds base to a byte offset in the loop. (compid2)
4. Short-loop padding: the game pads short loops with `nop`s, the loop branch's slot empty; loop guards differ with it. (compid2)
5. Epilogue: 2.3 moves `ld $ra` into the gap after `mtc1`, the game leaves `nop`s. (compid2)
6. Forward branch-likely: 2.3 `bnel` where the game has `beqz`, `nop`, `b` (`func_002B1F30`; open, may be C). (compid2)
7. Inline `cvt.w.s` where 2.3 calls `fptosi`. (game2)
8. `nop`s between `div`/`multu` and `mfhi`/`mflo`. (game2, game3)
9. A compare in `$v0`/`$v1` where 2.3 uses `$at`: 2.3-991202 always compares through `$at`; from 2.3.3 on, `x >= K` uses a general register and `x > K-1` uses `$at`. The game has the later rule (before `bnez`, 1,038 general, 169 `$at`). A named compare local reaches `$v0` on 2.3 and is refused for game code (`contributing.md`). (game3, levers1)
10. A switch's default block after the cases with a `nop` slot, and a trailing `default: return` (2.4 gives both). (game2/game4)
11. Constructors keeping `this` in a stack slot, reloaded per member (`game_32E630`). (game5)
12. An address-taken `s8` parameter stored `sw`, read `lb`. (game5)
13. A recursion inlined exactly once, nothing inlined into the out-of-line copy (`func_0031F830`). (compid3) The bottom-up inliner, which 2.3 lacks. (gcevid1)
14. 4-byte `u8` struct copies loading bytes 3..0 (`func_0031F700`, `func_0031FA20`). (compid3, game10)
15. A low-half mask as `ori 0xFFFF; and` (2.3 `andi`). (game8)
16. Unrolling: the game unrolls loops 2.3 keeps (by 8: `func_002AB8F0`, `func_003C22A0`; `func_002AF270`), and keeps one 2.3 unrolls (`func_002F8C10`). (game8, game12, game13) 2.3 has no loop unroller; the game's limits are 3.0-011126's. (gcevid1)
17. Recursion inlined 5-6 levels (`func_0031C840`, `func_0031C9C0`). (game11) The bottom-up inliner too. `func_0031C840` can match with `-inline level=5`; `func_0031C9C0` can't, 2.3 won't inline it at any depth. (gcevid1)
18. `a || b` as a value: `sltu; bnel; andi 0xFF` per operand. (game11) The shape appears when the operands are variables; with calls as operands 2.3 gives `li 1`, in 8 spellings. (levers1)
19. The original instruction kept after a branch-likely slot fill (`func_0031B560`). (game11)
20. A loaded byte zero-extended to 64 bits (`dsll32`/`dsrl32 0`) before use (`func_002F8A50`, `func_0031C4C0`). (game13)
21. `nop`s after `mtc1` and between `div.s` and a call (`func_002F8950`). (game13) `func_002FB390`'s `nop` wasn't this: it comes out by itself under a one-object view, so recheck `func_002F8950`. (levers1)
22. `div1`/`mflo1` (`func_002F9210`). (game13) Also `mult1` (`func_0036A820`, `func_0036A8B0`). (game23)
23. **Not a compiler difference:** `D_0048FD98` and `D_0048FD9C` are one object; a real struct gives the order (`func_002FB390`). (game13, levers1)
24. A constant reused from a case compare's register (`andi a0, v1, 1`, `func_002E2440`). (game15) Tried without success: `bool`, a named `1`, the switch value, an `if` chain. (levers1)
25. 0.0f stored from the live compare register (`swc1 $f0`, 2.3 `sw zero`, `func_002DFF50`). (game15) Tried without success: a named zero, `0.0`, `0`, a cast, swapped operands, a ternary, assignment in the test, a temporary. (levers1)
26. **Not a compiler difference:** `D_0048FF30` and `D_004906C0` are one object, and a load after a store into an object is repeated (`func_002E06D0`, which still misses on its loop). (game15, levers1)
27. **Not a compiler difference:** `D_0049D6A8` and `D_0049D6AC` are one object; a real struct gives the order (`func_002F77D0`). (game16, levers1)
28. Colouring that fits `ra` reserved (`k` = 25; 2.3 has 26): `func_002F5BE0`, `func_00311C20`, `func_00315820`, `func_00319760`, `func_00322FC0`, `func_0032E6F0`, `func_0032E8A0`, `func_0031D0B0`, `func_0035ED20`, `func_0035E3E0`. `docs/compiler-id.md`, "Allocator facts". (dumps1)

### 3. Data and pool layout
- *(GC)* Three or more objects of one section defined earlier share one base anchor; others use their own symbol.
- *(GC)* `.bss`: uninitialised globals in reverse definition order, zero-initialised scalars first. (conflict: see log)
- Literals are the nearest float; the game's own are short decimals (pi `3.141592f`). (log: game5)
- One short `.rodata` shifts every later displacement (all at 99.9%): check section sizes first.
- A stripped earlier function changes its unit's pools and codegen; a stand-in for its literals is a listed fakematch only.
- Each function and data object has its own section in source order (strings, jump tables after their function); `tools/cc.py` dead-strips unreferenced ones. (log: zlib1)
- Data objects are 8-aligned (16 from 16 bytes) and end unpadded; the next unit's start shows the gap. (log: zlib1, game2)
- C `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its image position. (log: zlib1)
- Small data (`config/cflags.txt`): game code `$gp`-free but `game_340C20`, `func_003D4F70` (`-sdatathreshold 1`); Alchemy: init flag via `$gp`, `_Meta` pointers in `.bss`. (log: alchinfra1, game2)
- Game data in C needs `tools/cc.py` to raise alignment; asm after C data starts at the padding; an asm `.sbss` after C small data loses 4-alignment. (log: game2)

- **One-object views** (views0; ruling in `contributing.md`, "levers1"). Declare one `extern` struct at the object's first symbol in a shared header (`game/cardman.h`, `game/script.h`), with members at the offsets of the `D_` labels and padding for the gaps, and take the separate externs out of every unit that uses the words. The asm data keeps its labels and the link doesn't change. A function that takes the object's address shows where it starts: `func_003D3A90` adds +0x30 to `%lo(D_0050A250)`, so the card manager starts there and not at `D_0050A240`. Put statements back in source order where they were reordered to please 2.3 (`func_003D3A70`). To check for lost functions, run `bash build/LANE/gates.sh` and `tools/score.py build/LANE/report_start.json build/LANE/report.json`: an exact function that breaks means a wrong boundary. `tools/cc.py` (`name_data_refs`) names relocations on extern symbols by address in the objdiff objects, so `D_0050A250+0x24` shows as `D_0050A274`; without it objdiff scores a miss (`func_002F77D0` 99.55%). That naming also moves the fingerprint of a known finding that covers the name; say so in the proposal. A view function needs the same gates as any other: objdiff 100%, the build's byte-identical line, and linked from C unless it has its own data (`func_003D3290` stays behind `NON_MATCHING` for its strings).

#### Working in a big unit (every Alchemy lane; alchinfra1)
A unit's data stays in assembly pieces until the whole unit is C (`docs/building.md` "C++ sections"). Until then (log: alchinfra1):
- No own data: the C replaces the `INCLUDE_ASM` line. Own data (literal, switch table, static, vtable, a `D_` it defines): C in `#ifdef NON_MATCHING`, `#else` the `INCLUDE_ASM`; matched when code and data match. Game units too.
- A constructor scores 100% only with every virtual of its vtable in `config/symbol_addrs.txt` under the C's name; so does an inline's out-of-line copy the original has (one it lacks is dead-stripped).
- With the last `INCLUDE_ASM` gone, one lane moves the data: drop `NON_MATCHING` and the yaml's data pieces, get the OK line; static initialisers and module init too.

### 4. Register allocation and scheduling
- Register puzzles: dump the compiler's internals (`Raikaru/mwccps2-debugger`).
- What moves registers: declaration order, point, initialiser, scope; reused or fresh local; named local or expression; field re-read or cached; loop form; counter or derived index; operand order; store order; callee prototypes; local types.
- *(GC)* `int` copies propagated, `long` kept; constant CSE on temporaries only; scheduler ties by opcode class; blocks cut at 100 instructions; conditional code leaves loops of at most 25.
- An unused stack slot is the unused end of a real object: map every offset first. Never-read stores are array elements or struct temps.
- *(GC)* Address-taken locals ascending by size class, reverse declaration order within one.

- **Globals that are one object** (levers1): stores to different symbols may swap (a zero store goes first); within one symbol they keep statement order, and a load after a store into the symbol is repeated. A store order or a reload that no statement order gives means one struct. An exact function that breaks under a view means a wrong boundary. Under a view, `base + off++` loads `off` first: write `base + off; off++;` (`func_002E0CD0`). Not one object: `D_004869B0`/`B8`/`D0`, `D_0049BB58`/`60`/`68`, `D_004FE966` with `D_004FEA30`, `D_005033A0` with `B0`, `D_004FE0B8` with `D0`.
- Commutative weight, both compilers: for `+` and `|`, a multiply, call, `?:` or nested group goes right in any source order; a shift keeps source order; name a product to get it left. (levers1)
- `s32 *q = &p->q->v;` loads the base into a volatile and adds into the saved register; a pointer to offset 0 doesn't. Sums keep the source's grouping: `x + 8 + i * 12` and `x + (i * 12 + 8)` differ. (levers1)
- 2.3 and 3.0b52 stack: larger objects lower; within a size class 2.3 ascends in declaration order, 3.0b52 descends. `long` is 64-bit on both, so the `(GC)` `int`-against-`long` lever doesn't apply. (levers1)
- A narrow value both tested raw and widened: `u8 raw = ...; s16 index = raw; u16 slot = index + 0x20; if (raw != 0xFF)` (`func_002B8680`). (levers1)
- A `void` function keeps `$v0` live back to its last call (`.end r2` in a dump). A leaf using `$v0` as a temporary returns something: `func_0032E000` returns the old value (`s32 owner = actor->owner; ...; return owner;`). `build/tools-shared/worker_tools/regs1/voidscan.py` lists such functions. (regs1)
- `or a1, a1, v0` into an argument, the field load in the argument register: `u32 bits = unit->flags; bits |= x; f(unit, bits);` (`func_002B85F0`). A first operand numbered after the second (`or a0, a0, a1`, second is a shift): reuse the local, `u32 s = p[3] << 8; s = p[2] | s; s = (s << 8) | p[4];` (`func_002F7D10`). (regs1)
- Scheduler ties (order1): the second pass picks by deadline, then in the order the first pass left; with nothing delayed that is the `--stage before-preallocation-scheduling` order, so read that stage first. A swap of two same-deadline argument setups needs that order to change; a local, an inline or a result copy that gets propagated doesn't (`func_0030B790`). Check a register-only miss with `--sim --k 25` first (difference 28). (order1)
- Failed here, don't retry without new evidence: a store-order search alone, `x -= 4` against `x = x - 4`, a `u8` local before a compare, testing a field and re-reading it, unrolling by trip count, `func_002D1B50` and `func_00373660` by compare or grouping spellings. (levers1)

#### Game code, 2.3-991202-ra_sd
- `if (f)` on a float gives `c.eq.s f,0`; `f != 0.0f` and `f == 0.0f` give `c.eq.s 0,f`. A cast repeated at each read is forwarded like a same-type copy. A parameter crossing a call copies late only through a local cast from another type, before the first test (`func_00372060`). (fix2)
- Saved registers follow declaration order: assigned first, declared last takes the highest `$s`; long straight-line builders come out reversed. (log: game13, game6)
- Integer address arguments (`(u32)&o->a`): offset first, the next argument's setup earlier; a function name cast to the parameter type sets `a1` first. (log: game1, game5)
- `void *` member indexed: `((T **)list->data)[i]` (Alchemy lists stay `void *`). Element via a struct pointer: `T *rec = &D->records[i];` first. (log: game1)
- Narrow values: a byte loaded before a byte store, small-constant test or mask RMW: `s32` local; re-masked by the game: `s32` narrowed at the use (`(u16)id == 0x115`); `u16` return no caller masks: `s32`. (log: game1, game8)
- A table value in the index's register is the parameter reused (`index = table[index]`); `s32 bit = (u16)(1 << i); field |= bit;` keeps the `andi`. (log: game10)
- `s16` sign-extended into fresh registers: `s32` parameters, `s16` locals; computed `s16` return: `s32`, `return (s16)(...)`; `u8` compared signed: `s32 id = (u8)arg;`. (log: game12, game14)
- A value used twice keeps its register only as a local; stored and passed in one register: `f(x, h->cb = g)`; a global kept and passed to the first call: `meta = G; f(G);`. (log: game1, game2)
- Lookup returning the table value or the argument: two `return`s, `int` argument; a constant in `a3` before a virtual call: a 4th argument. (log: game1)
- Store order follows statements (`a = b = x` stores `b` first); operands in locals: loads, then stores; one-store set-or-mask: `mask |= p->flags; p->flags = mask;`. (log: game1, game11, game13)
- Branches: `x ? p->count : 0` or two `return`s: `beqzl`; a local set in an `if`: `beqz`; `u8 has = p->type ? 1 : 0;`: `li 1; movz; andi`; `x == 0 ? 0 : 1`: `movn`; `x != 0`: `sltu`; `r != 0 ? -2 : 1`: `movz`. (log: game4, game6, game7)
- `bool`: returned `!busy`: `sltu; xori`, a `bool x = !field;` local adds `andi 0xFF`; `sltu/beqzl/andi`: inline `bool` (`a && !b`) in a `u8` local; `!(p == NULL)`: `xor; sltiu; xori`. (log: game5, game8, game14)
- Early returns: `if ((x & m) == 0) return 0;`: `bnez`; `beqz` to the exit, value in its slot: nested `if`s; `b`/`nop` before a shared `return 1`: if/else whose `else` returns; keep the game's test order. (log: game5, game10, game13)
- Floats: `if (f)`: `c.eq.s f, 0`, `f != 0.0f`: `c.eq.s 0, f`; decode integers, convert after (`s32 ox = ...; f32 x = ox;`). (log: game7, game13)
- 64-bit: `lo = v & 0xFFFFFFFF`, `hi = v >> 32`; OR chains keep their order. To a 64-bit parameter, `dsrl32` is `(u32)(...)`, `dsra32` plain `int`. (log: game3, game13)
- Bitfields fill from bit 0 (`u16 lo:6, id:9, hi:1`); read `lhu`, written `sw -1`: a union; a handle used as an index without `andi`: `u32` local. (log: game13, game4)
- Deleting destructor flags (`dsll32`/`dsra32` 16, `blez`): `s32` parameter, `(s16)flags > 0`. (log: game4)
- A local unset on some switch paths takes the replaced parameter's register; an unread parameter in `a1` is passed on. No invented initialisers. (log: game4)
- `daddiu reg, zero, imm`: a constant set on a `u8`/`u16` local in an if/else chain (a ternary gives `li`). (log: game6)
- `new T(args)`: `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`. (log: game6)
- Stack order "result temp, then the rest in reverse": declare so, returned struct first. (log: game5)
- A reused sub-expression: the assignment in the test, `count < (n = index + 1)`. (log: game5)
- A parameter copied to its `$s` after an early return: a local cast from another type (same-type copies propagate). (log: game7)
- Passed to a call and used after: a second local first (`u32 n = size; p = f(size, a); memset(p, 0, n);`). (log: game11)
- Inline evidence: an argument loaded ahead of tests it has no part in; a repeated `slt; xori; beqz` chain (`Board_isValid`); `idx*4 + base` on a global table. (log: game7, game9)
- Globals that are one struct need a struct view: see section 3. (log: game7, views0)
- 2.3 emits a jump table only with about 3/4 of the range labelled. (log: game7)
- Struct copies member by member (stack bytes, `lwc1`/`swc1` pairs, no padding): member assignments; struct assignment: word loop or loads then stores; `lbu` 1, 2, 3, 0, `or`s, `sw`: `r | g << 8 | b << 16 | a << 24`. (log: game8, game14)
- A 5th argument spilled, copied `lw`/`sw`: a 4-byte class by value; a member copy keeps the word copy. (log: game14)
- `multu`/`srl` pointer difference: `((u32)p - (u32)base) / sizeof(T)`; `abs()` (`stdlib.h`): `neg`/`movz`; a 9th argument: `sd` at `0($sp)`. (log: game12, game13)
- A loop helper called from an inline helper stays out of line (`Bonus_best`): call both; get-or-create branching over the create block: an inline with an early `return`. (log: game12, game13)
- An inline setter: base+offset stores (`holder->ref = p`: address first); a counted member released before its replacement's call: module-local inline on `&member`. (log: game11)
- Script operands: an `s32` local of `(u16)(...)` masks at the definition and at a narrow parameter; `(u8)` on an `s32` index: `andi 0xFF`; `D_0048FD9C` loaded before `D_0048FD40`: `D_0048FD40[D_0048FD9C + n]`, no `op` pointer; bytes loaded before a call: one local each, in order. (log: game13, game16)
- An out-of-line `operator=` from an implicit assignment: a member defined after first use, named in `config/symbol_addrs.txt`. (log: game13)
- Inline type tests reading the meta after the null test: one inline per class (`UnkGroup_cast`); smart pointer by value: copy constructor `if (object) object->refCount++;`. (log: game14)
- Bit setter (`li 1; movz; beqz`, stack word RMW): inline `set(bool on)` called with `(f & m) ? true : false`; multi-bit: `v &= mask; v |= n << 16;`. (log: game14)
- `li v0, 1` in each branch: a `return 1` per branch (one after an if/else fills the last slot). (log: game15)
- Member offset not folded into `%lo` (`addiu base`, `lw 0x130(reg)`): a pointer local, `UnkActor *actor = &D_004FEA30[i];`. (log: game15)
- Arguments in saved registers before an inlined `__divdi3`: locals assigned first. (log: game15)
- A byte tested `& 0x80`, used `& 0x7F`, no `andi 0xFF`: `s32 code = *op;`; a switch on it scheduled early: `s32 kind = code & 0x7F;` first; a `beq` to a block a `b` skips: one-case `switch`. (log: game15)
- A global loaded after the call it is compared with: `u8 now = f(); if (G != now)`; `dsll32 9; dsrl32 9`: `& 0x7FFFFF`; an `lb` operand: `s8`; halfword to float: `f32` of `(u16)`. (log: game16)
- `D_0048FD40` loaded before `D_0048FD9C`: `u8 *op = D_0048FD40 + D_0048FD9C;` first; a `u16` field passed on unmasked: `s32` local; unfolded `+ 0x20`: `s32 slot = (u16)(...) + 0x20;`. (log: game17)
- A handler that adds to `D_0048FD9C` with no local `off`: `u8 *op = D_0048FD40 + D_0048FD9C;` then `D_0048FD9C += n;` reuses the loaded offset in the branch slot (`func_002E43B0`); bytes loaded in an order: the first declared operand comes last (slot of the test), so declare `i, z, kind, x` for the load order `i, kind, x, z`; bit set from an operand: if/else with `= 1`/`= 0` gives `daddiu` and `andi zero` (`func_002CE160`). (game19)

#### Alchemy, 3.0b52
- `bnez a0` around `b end`, `li v0, 1` in the slot: `if (p == NULL) { return true; } else { return p->f(); }`; other spellings give `beqz` (`vfunc60__11igTransformFv`). (regs1)
- Compare register: `x >= K` is `slti v0,v0,K; bnez v0`; `x > K-1` and `if (x < K) { }` use `$at` (`vfunc60__7igGroupFv`). (levers1)
- Function-scope locals number in reverse declaration order. (log: alch1)
- A small sparse `switch` is a compare chain in reverse case order, bodies in source order. (log: alch1, alch2)
- Two copies of a block need not be one helper: write both out when they sit differently. (log: alch1)
- Field setup reuses one `igMetaField *field`; several fixed-up fields: one typed local each. (log: alch1, alch3)
- A call taking a header's first word and the header: counted-string release (two arguments). (log: alch1)
- `srlv` test of an `unsigned short` field: read it into an `unsigned int` local. (log: alch2)
- A zero byte stored in a call's delay slot is the `igTakeReference` tag (section 6). (log: alch2, igref1)
- Interpolation factors are named locals; by-value vector results stay in FP registers when declared, then assigned. (log: alch3)

#### Reading a dump (dumps1)

`tools/mwdump_read.py` shows the colouring order, first coloured first. The allocator (the same code in `2.3-991202-ra_sd` and `3.0b52-030722`; `--sim` reproduced every order and register on the functions tried):
- Simplify sweeps the virtual registers upward and pushes each with fewer than `k` neighbours left; a stuck sweep pushes the cheapest (weight / degree). The last pushed is coloured first, so in one sweep **the higher number is coloured first and gets the lower register.**
- A register with `k` or more neighbours waits for a later sweep and so is coloured before everything the first sweep pushed. **One neighbour more or less can swap two registers** (`func_0032E6F0`).
- Select takes the lowest free volatile register. With none free it opens the next saved one (`s0`, `s1`, ...), so saved registers go out in colouring order.
- `k` is 26 in `2.3-991202-ra_sd` (`ra` allocatable) and 25 in `3.0b52-030722` (`ra` reserved); the game's own compiler looks like 25 (`docs/compiler-id.md`, "Allocator facts"), so try `--sim --k 25` on a game function. Neighbours count physical registers (argument and call clobbers).
- Numbers, as seen in `readPad`: arguments, then named locals in declaration order, inner blocks later, then the frontend's temporaries and split webs. Copy propagation removes a plain `T *p = arg;` before the backend (object unchanged), so it is no lever.

### 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`; a shared tail a `goto`. Probe shapes in a ten-line file.
- `switch`: few cases a compare tree, ranges a range tree, dense cases a jump table; bodies in source order.
- Inline helpers show as repeated blocks, fresh global address loads mid-function, or a helper's temp numbering; write a module-local helper only with that evidence.
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one, apply to every twin.
- Compiled-out debug code leaves empty loops, unread buffers, empty calls.
- One `igRef<T>` (`include/alchemy/igObject.h`): static `addRef`/`release`, destructor `if (_ptr) release(_ptr);`. `igObjectRef ref = f(); return ref;`: temporary, copy, `v0 = 0`. (log: game3, unify1)
- Inline depth: `release` is one level; game chains are four deep (`level=4`, not applied yet), Alchemy's up to six. (log: game2, alch4)
- A materialised bool test (`li v0, 1; movz; bnez`) is a boolean ternary: `inline bool` with `(_validity & 4) ? true : false`. (log: game2, alch1)

#### Game code, 2.3-991202-ra_sd
- `func_` names in an `extern "C" { }` block atop the unit; shared prototypes in `include/game/*.h`, `__cplusplus` guards. (log: game1)
- A virtual call is `obj->vtbl[n]`, 8-byte vtable header (first virtual at 0x08). (log: game1)
- Inlined counting: `refCount--` at 0x04, a low-23-bit test before `func_0015F5D0`; a class with a destructor used as a local: out-of-line destructor, dead-stripped. (log: game1)
- A release before the creating call is written out (`operator=` calls first); `operator=` adds before releasing; `return obj->ref;` is the copy getter. (log: game2, game5)
- A struct returned by value: `*out = func(...)`; `new`/`delete` of game classes: explicit `func_` calls (`func_0014F420`; deleting destructor `(p, 1)`). (log: game1)
- Step tables: `return table[i]();` is a tail call; a local array of function names copies a template. (log: game1)
- 2.3 guards each function-local static with a byte (the game's module init); `-sdatathreshold 1` makes both `$gp`-relative. (log: game2)
- Inlined later, called earlier: `inline` defined after first use; its copy (binding 13) keeps callers `NON_MATCHING` until `tools/cc.py` rebinds it; no `-inline auto`. (log: game4)
- A `return 0` block after the last case: `break`, one `return 0` after. (log: game4)
- Generated deleting destructors (`addiu v0, this, off; beqz v0` per member, reverse order): `obj->ref.~igRef();` each; a struct with an `igRef` declares a constructor. (log: game5)

#### Alchemy, 3.0b52
- Per class: `registerClass`, `arkRegister`, `getClassMeta`, `getStaticMeta`, `arkRegisterFields`, `instantiateVtable`, `instantiateFromPool`; statics (`IG_DECLARE_META`) mangle without `S`. (log: alch1)
- By-value class return: hidden pointer in `a0`, `v0 = 0`; a 4-byte one copies via `lwc1`/`swc1` without a copy constructor (`igResult`). (log: alch1)
- `instantiateVtable`: `new (NULL) T`, vtable read at `_vTablePointerOffset`, `delete`. (log: alch1)
- A vtable goes where the first declared virtual is defined (everywhere if none). (log: alch1)
- Zeros after `getMeta` are pure virtuals; `tools/alchemy_meta.py` keeps `/* hand: <lane> */` headers. (log: unify1)
- `if (p) { ...; return true; } return false;` and `if (!p) return false; ...` give different block orders. (log: alch1)
- `igStringRef::operator=(const char*)`: counted-string assignment; unnamed igObject slots are `extern "C"` `func_` calls. (log: alch2)
- Twins: `tools/alchemy_twins.py`; measure on the objdiff base; a linked non-exact twin shifts the image ("small-data section exceeds 64KB"). (log: twins1)
- Counted members: those an `instantiateVtable` constructor zeroes and the destructor releases; others are raw pointers. (log: twins1)
- A constructor is out of line only if its class's `instantiateVtable` calls it (or there is none). (log: twins1)
- Typed lists and stacks derive from invented templates (`igTDataList<T>` and three more), one per vtable. (log: alch3)
- Template instances follow a file's functions in reverse order of first use; one mid-unit stays `INCLUDE_ASM` (`tools/cc.py` drops the weak copies). (log: alch4)
- A tail-call argument in a temp before `move a0, a1`: the parameter's type differs from the field's (enum, `unsigned int`); address-argument registers follow the parameter list. (log: alch7)

### 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code: change a shared one only with the orchestrator; re-check dependents.
- Use the array shapes the code shows; a value used as integer and struct is a union.
- `igMatrix44f`: identity constructor (`0x1D9A20`), copy constructor and `operator=` (`0x1D9F90`); declare a local at the identity call; `m = f()` for a by-value return. (log: alchfix1) `func_001999F0` is that constructor out of line (matrix1). A local with no identity call is raw storage, `float m[4][4]` with a cast (the igTransformSource getters); a stack actor calls the actor's own out-of-line constructor (`func_002D77C0`).
- `igRef(T*)` counts; `igRef(T*, igTakeReference())` takes over (a local from a creating call; 3.0b52 stores the tag's zero byte); getters and casts count. (log: igref1)
- Release, create, store uncounted: `ref.instantiate(pool)`; counted assignment from an untagged temporary: `igTakeReference take;` (ruling pending). (log: igref2)
- Reflection strings give class and field names (457 classes, ~1,260 fields); asserts and file names give identifiers.

### 7. Tools and workspace
- **Gates:** `tools/equiv_check.py`, `behav_check.py`, `defuse_check.py`, `data_check.py` after the build, from the repository root; a merge adds no `WARN` or `HIT` (`tools/README-gates.md`). (log: gates2)
- **Known findings** (`config/gate_known.txt`) print `KNOWN`; a changed C or finding fails again. A lane proposes `[fp ...]` with proof and a section 2 number. Literals, tables, strings pair by label, not `@NNN`. (log: toolsfix5)
- **Diagnosis tools:** `build/tools-shared/worker_tools/`, each with a README; `toolsfix4/vslots.py` checks Alchemy header slots.
- **Near-miss diagnosis:** `build/tools-shared/venv/Scripts/python.exe tools/struct_diag.py --out build/diag` (`--function NAME`, `--selftest`): `index.md` gives each function's class, known numbers (section 2) and levers. Skip functions in the `known` classes (no C spelling fixes them); start from `register only` and `structural`. Its detectors read the assembly, not `hard-functions.md`; `check_rows.tsv` compares the two. Never a gate.
- **Alchemy slot signatures:** in the base header, rerun `tools/alchemy_meta.py`, then `worker_tools/toolsfix6/merge_overrides.py` (`docs/building.md`). (log: toolsfix6)
- **Allocator and scheduler dumps:** `python tools/mwdump.py SRC FUNC [--src-override FILE]` (from a worktree root; about 3 s for a unit; it checks the object is the same as a direct compile), then `python tools/mwdump_read.py DUMP` for each virtual register's register, neighbours and colouring order, `--stage before-register` for PCode, `--sched` for scheduler picks, `--sim --what renum:v32:v33 --target v32=s0,v33=s1` for what-ifs. How to read them: section 4 "Reading a dump". A dump holds the C body behind `NON_MATCHING`, so a function needs one (a scratch file with `--src-override` is enough). Builds with a profile: `3.0b52-030722`, `2.3-991202-ra_sd`. (log: dumps1)
- **Workspace:** copy tool folders, never link them. Scripts in files (`python -` hangs on stdin), sources with `newline=""`, no stdlib-like script names, short paths.
- **Refused shortcuts:** compiler forks, register pins, toolchain changes, junk statements. Output-neutral instrumentation is fine.

## alch12, 2026-11-08
`alchemy_1027D0`: 55 functions exact and linked, gate 4994 -> 5049 matched, 0 worse, byte-identical. `alchemy_1C9820` not started. The batch is slot functions, one-field setters, thunks with `extern "C"` names, and two releases of a global `igRef`.
- Weak copies of `igRef<T>::~igRef()` come out right after the `instantiateVtable` that first uses them, and for eight functions that position matches the original (`build/alch12/t/dtorder.py` compares the orders). They can't link yet: they call the global `operator delete`, `__dl__FPv`, which is `func_001004F0`, and game files call that by address. Applying the names failed at the link on that undefined reference, so they are reverted and the link past it is unproven. List and next step: `handoff/alch12.md`.
- `igGeometryAttr1_5`'s 0xA4 returns `igRef<igPrimLengthArray>` by value through the hidden slot, and 0x9C forwards `index` to `_stripLengths->vfunc64`, both exact. `igColorAttr::setColor` ends in `colorInvariance(this)`, the field callback, as a tail call.
- `igTextureCubeAttr`'s `_cubeImage` is an array of six `igRef<T>` in the asm (`func_00100270`/`func_00100200` with an element constructor and destructor). The header still has plain pointers; `game_317E20` names the element functions, so it waits with the destructor copies.
- Not tried: the by-value matrix returns of the `alchemy_1C9820` row and igAABox's field setup.

## names1 (2026-11-08)
- `func_001004F0` is now `__dl__FPv`, the global `operator delete`. Game files are C, so they declare and call the mangled name as a plain function (`void __dl__FPv(void *p);`), like `__ct__11igMatrix44fFv`.
- The weak-copy link holds: alch12's eight copies of `alchemy_1027D0` plus five in other units (`func_0011A070`, `func_0011C9E0`, `func_0011EAE0`, `func_001E2F50`, `func_001E2FD0`) dropped their `INCLUDE_ASM`, and the build stays byte-identical.
- The original linker stripped copies nothing referenced, so a spot where the base object emits two copies may hold only one in the original: after `igStringTable`'s `instantiateVtable` the base has `igIntListNoClean` then `igCharListNoClean`, and only the second is real. The position alone gives the wrong name there. Read T from the callers instead.
- `build/names1/dtsolve.py` does that: each copy's call sites in other classes' `instantiateVtable` give an offset, the class header gives the member and so T. It named 130 copies with no duplicate name across units, which is the check that the method works. 125 stay `INCLUDE_ASM` under a mangled name with the file still `func_XXXXXXXX.s`; 11 of those score exact in objdiff through their C copy, but they link from the assembly stub.
- `func_00103040` is igStringRef's destructor by its callers, but it stays unnamed. `tools/cc.py`'s stub alias only works when the file stem differs from the symbol; with `__dt__11igStringRefFv` (no `<`) the C copy is kept too, at 0x104B10, and the build grew by 128 bytes.
- `func_00105460` (`igRef<igImage>`), `func_00106D50` (`igRef<igVertexArray>`) and `func_0010A3D0` (`igRef<igPrimLengthArray>`) are used by game C files, which cannot spell a name with `<`. They stay `func_`.
- `vfunc44__21igTDataList<7igVec3f>Fv` with `INCLUDE_ASM(..., func_001165C0)` is right and not a conflict: `tools/split.py` keeps the address as the file name when the symbol has `<`, and the file's `glabel` carries the mangled name.

## alch23, 2026-11-08
`alchemy_1169E0`. alch20's batch 3 applied without its three `vfunc28` overrides (igCompoundMetaField, igDependencyMetaField, igMemoryDescriptorMetaField) and without `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`: defining a `getMeta` makes the compiler write that class's vtable (multiple definition of `__vt__6igFile`, `__vt__12igMemoryFile`), so those two stay `INCLUDE_ASM` until the data move. 44 exact, all linked. Then the ruled slot signatures and `igMetaField::vfuncCC`: 45 better, 0 worse, 5943 -> 5988, byte-identical, 0 WARN/HIT, no score move outside the unit.
- **Slots changed.** `igObject::vfunc20(int arg)` (`igObject.h`, body in this unit, symbol `vfunc20__8igObjectFi`); no class declares an override yet, so `alchemy_1DDC30`'s lane adds them. igContext 0x6C is `vfunc6C(igVisualContext* context)` in `igContext.h`, `igContextExt.h`, `igVisualContext.h` and the eight extension headers that declare it; `igVisualContext::vfunc6C` in `alchemy_1911B0.c` changed in signature only (symbols `...FP15igVisualContext`). `igMetaField::vfuncCC(igObject* object)` and `igStringMetaField`'s, symbols `vfuncCC__11igMetaFieldFP8igObject` (new, 0x15D270) and `vfuncCC__17igStringMetaFieldFP8igObject`.
- **Header.** igArenaMemoryPool's `_arenaState` is `struct igArenaState*`, an incomplete type for now. The arena getters `func_0017C180` (0x88, `lwu` 0x808), `func_0017C340` (0x7F0), `func_0017C320` (0x7EC / 2) need the struct's members; not written.
- **Not written.** `igContext::vfunc54` (`func_00139D60`): the body is only `jr ra`, but igVisualContext overrides it as `bool vfunc54(int capability)` and callers use the result, so the base would be a `bool` function with no `return`. Needs a ruling.
- Scripts: `build/alch23/` (alch20's copied with paths changed), `doc.py`.

## data1 (2026-11-08): linking exact functions that own data
Before: an exact function owning data (string, switch table, static, field table, vtable, `.bss`)
stayed behind `NON_MATCHING` until its whole unit was C, because the C object's data section
would land in front of the unit's assembly piece and shift the image.
What the guarded exact functions own (`build/data1/classify.py`, objdiff base objects, the
hardest kind each function's relocations reach in its own object; functions/bytes):
| Unit | Guarded exact | No data | Only externs | Strings | Jump tables | Statics (tables) | Local `.bss` | Global data |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `alchemy_1169E0` | 452 / 65,160 | 12 / 96 | 173 / 3,516 | 53 / 11,328 | 0 | 148 / 35,820 | 0 | 66 / 14,400 |
| `alchemy_1DDC30` | 377 / 65,012 | 0 | 162 / 2,292 | 21 / 4,424 | 0 | 180 / 55,380 | 10 / 840 | 4 / 2,076 |
| `alchemy_1027D0` | 186 / 20,292 | 2 / 16 | 85 / 1,408 | 40 / 8,616 | 0 | 52 / 9,496 | 7 / 756 | 0 |
| `alchemy_1911B0` | 183 / 24,272 | 0 | 60 / 720 | 32 / 6,720 | 0 | 54 / 13,528 | 35 / 2,956 | 2 / 348 |
| `alchemy_1C9820` | 116 / 10,240 | 17 / 136 | 53 / 1,248 | 25 / 5,328 | 0 | 13 / 2,592 | 2 / 144 | 6 / 792 |
| `alchemy_238790` | 75 / 10,020 | 0 | 32 / 1,224 | 9 / 2,212 | 0 | 29 / 5,824 | 2 / 108 | 3 / 652 |
| `alchemy_18D5C0` | 41 / 6,788 | 0 | 15 / 216 | 6 / 1,796 | 2 / 348 | 14 / 4,212 | 4 / 216 | 0 |
No float literals (Alchemy loads them through `$gp` or `lui`, none own `.rodata`). "Only externs"
are mostly `getMeta` (one per class): the function owns nothing, but defining it makes MWCC emit
the class's vtable (it is the key function). The counts include template members (weak, emitted
after the file's functions), which stay guarded for their order. Game units: 18 such functions,
4,248 bytes (not done: their data pieces are shared `data_XXXXXX` pieces, not per unit).
Route taken, data placement (`docs/building.md` "Data placement"): `tools/cc.py` `place_data()`
renames each kept data section of a kind the unit still has as an assembly piece
`.cplace.KIND.VRAM`, the address `name_data_refs()` proves by bytes; `tools/link.py` runs
`tools/data_place.py`, which cuts those ranges out of the piece objects (`build/carve/`) and
lists chunks and C sections in address order; labels inside a cut become `PROVIDE`. No source
form changes: the C as written produces the data. `tools/unguard.py UNIT REPORT` drops the
guards of exact functions; `--log` keeps the users of a section that has no address guarded,
and for a vtable its class's `getMeta`.
Results (each built byte-identical; only `alchemy_18D5C0` committed, the others measured and
reverted, `build/data1/unguard_loop.sh UNIT`):
| Unit | Linked | Bytes | Kept guarded |
|---|---:|---:|---|
| `alchemy_18D5C0` | 38 | 6,716 | `readPad`, `init` (not exact); `sControllersInitialised` moved out of `init`'s guard |
| `alchemy_1027D0` | 147 | 19,444 | 24 vtables differ: their `getMeta` and users (26) |
| `alchemy_1C9820` | 73 | 9,180 | 6 meta-field vtables differ (6) |
| `alchemy_238790` | 69 | 9,876 | `getMeta__14igDataPumpInfoFv`: its vtable names `vfunc54__6igInfoFv`/`vfunc58__6igInfoFv` where the original has `func_0014C7B0`/`func_0014C8A0` |
| `alchemy_1911B0` | 134 | 23,684 | 45 vtables differ (45) |
| `alchemy_1DDC30` | 288 | 63,596 | 56 vtables differ (56), 3 not exact |
| `alchemy_1169E0` | 309 | 62,048 | 92 vtables differ (92) |
| all seven | 1,058 | 194,544 | gates clean with all seven unguarded at once |
With all six measured units unguarded together the build stayed byte-identical. One link
error on the way: splat labels an address inside a data piece only while some assembly uses
it, so when `alchemy_1911B0`'s last asm user of `D_0046FF58` linked from C, the label vanished
and the C's extern was undefined; `tools/data_place.py` now gives every `D_XXXXXXXX` a C object
names a `PROVIDE` at its address.
Vtables are what is left (`build/data1/vtdiag.py`, `vtsum.py`): of 455 non-template vtables in
the seven base objects, 228 differ from the assembly's. Most slots differ because the class's
header lacks an override (the C names a base class's member, the original another function:
2,034 slots); 902 slots only lack a name (the C names the class's own member, the assembly
`func_`: a `config/symbol_addrs.txt` line once proved); 329 others. 29 vtables differ by naming
only. Each fixed vtable frees that class's `getMeta`.
Order: in `alchemy_18D5C0`'s object the 12 vtables come in reverse address order and one
string is out of order (`0x42F6D0` before `0x42F120`; `build/data1/order_check.py`), so moving a
whole kind by object order (the zlib route) would not give the image even with every function
exact. Placement does not depend on it.
Not adopted, for a ruling only: dropping C data whose bytes match the assembly's and pointing
the code at the original's label (what `name_data_refs` does for objdiff, done to the linked
object). It would link the vtable-blocked `getMeta`s too (about 12 bytes each), but the data
would stay assembly; placement makes it unnecessary elsewhere.

## alch26, 2026-11-08

First pass on the PS2 layer (`alchemy_23DC20` to `alchemy_261EF0`, 330 functions, all plain C). Written by hand
smallest first: 88 bodies, 73 exact under the configured 3.0b52-030722; 12 more behind `NON_MATCHING` with rows,
3 loops back to `INCLUDE_ASM` (equiv_check flagged the rotated loop). Scoring the same sources under other builds
(`build/alch26/alt.sh`): 3.0.3-020716 75 exact, 3.0-011126 and 3.0.1-020123 61, 3.0b38 73, 2.3.3/2.4 46. The
two b52-only misses (`func_0023DC20`, `func_0024D240`) differ by one `nop` after a delay-slot store; 3.0.3 matches them
but loses nothing b52 had. Tools: `build/alch26/surv.py`, `show.py`, `put.py`, `chk.sh`, `score.py`, `alt.sh`, `cc1.sh`, `wrap.py`, `unwrap.py`.

## alch27, 2026-11-08

Second pass on the PS2 layer. The brief asked for the project's ee-gcc: the project has none (no gcc in
`build/tools-shared`, `docs/compiler-id.md` lists the Sony block's compiler as "not examined"), so the GCC question is
open. Instead the six MWCC builds alch26 had not tried were scored on the same sources (`build/alch27/altall.sh`):
3.0b50 equals 3.0b52 (73 of 85), the 3.0.1 builds b44, b51, b74, b95, b103 give 19-20. After this lane's bodies (116
written) 3.0b52 gives 89 exact and 3.0.3-020716 100; 3.0.3 loses only `func_00241250` (89.5%), and wins 12, every one
a single-`nop` or delay-slot difference. 32 bodies written, 18 exact under b52, 14 behind `NON_MATCHING` with rows.
Levers: computing a return value into a local before an unrelated store (`func_00241A80`); `++x` inside the store
(`func_0025BC90`, also cleared a behav_check HIT); `printf(fmt, mode)` where the switch copies `mode` into `a1`; `D_0047D778` declared `u64` (`func_00260E70` reads it with `ld`; `func_00260E50` stays exact with `(int)D_0047D778`).
Tools: `build/alch27/redo.py` (replace written bodies), `hoist.py` (move a struct to the top of a unit), `altall.sh`.

## alch28, 2026-11-08

The PS2 layer's six units moved to 3.0.3-020716 (ruling after alch27), with their own lines in `config/cflags.txt`.
Under -O4,p the switch made twelve wrapped bodies exact (`func_0023DC20`, `0023FD90`, `00244CB0`, `00245E80`,
`0024D240`, `0024E510`, `0024E6D0`, `0024E780`, `00258D40`, `0025BE10`, `0025BE80`, `0025C1C0`; unwrapped with
`build/alch28/keep.py`, which keeps the C) and lost `func_00241250` (100 -> 89.5, behind `NON_MATCHING` with a row;
only a byte-offset spelling matches, held for a ruling). Also up, still wrapped: `func_00242000` 83.4 -> 97.3,
`0024A060` 68.4 -> 96.2, `0024E590` 80.5 -> 99.2, `00259550` 64.1 -> 85.6, `00257CF0` 49.3 -> 69.3.
`func_00242000` now has an equiv_check WARN: 3.0.3 loads the `int` with `lh` where the game has `lw`, to feed an `sh`
(equivalent on little-endian; proposed in `handoff/alch28-gate-proposals.txt`).
Loops: on one counted loop (`func_002418C0`) 3.0.3 -O4,p strength-reduces the 64-byte index to `addiu 64` and pads a
`nop`; `-O4,s` gives the game's shape (`b` to the bottom test, `sll` in its delay slot). `-opt nostrength`, `noloop`,
`nounroll`, `noloopinvariants`, `nolifetimes` are not accepted spellings for this build (usage warning, no change);
-O3,p is the same as -O4,p and -O2,p adds `nop`s. Under -O4,s all six units keep the same 102 exact bodies and
`func_0024A0A0` goes 65.3 -> 83.9, so the units now use `-O4,s`. `func_002418C0` is written at 98.2% (`t0`/`t1` swapped).
Tools: `build/alch28/keep.py`, `moved.py` (score moves between two reports), `alt2.sh COMPILER OPT`, `lpall.sh`, `ins.py`.
## alch29, 2026-11-08

Lever for the PS2 layer's loops under 3.0.3 -O4,s: **declaration order picks the register order.** The game's
`t0`/`t1` and `s0`/`s1` swaps in the 64-byte record loops went away by declaring the pointer local before the index
(`Ps2Slot64q* slot; int i;`, `char** p; int i;`) or the result before the index (`int found = -1; int i;`).
- Exact: `func_00241840` (strcmp over the record names at +0x2C, `break` with `found`), `func_002418C0`
  (98.2 -> 100, also `id == slot->_00` for the `bne` operand order), `func_002419A0` (frees the names),
  `func_00246040` (moves a channel's links to the free list `D_0047A860`, locals declared `next`, `l`, `c`),
  `func_0024E590` (99.2 -> 100, `int* used;` declared before `Ps2Res** slot;`).
- Types: `Ps2Slot64q` (in `alchemy_241750`) names the record's `char* _2C`; `Ps2Item` is
  `{ s64 _00; int _08; Ps2Item* _0C; int (*_10)(s64); }`; `D_0047A860` is `Ps2Link*`.
- Wrapped with rows: `func_00241930` 93.9, `func_00245ED0` 96.9. Both miss one `nop` 3.0.3 puts after a load
  that sits just before a loop-head label; the game has none.
- `func_00241250`: the game's relocations name `D_00474438`, `D_0047443C`, `D_00474448` separately, so a single
  struct over 0x474420 would change them; it stays at 89.5.

## alch43, 2026-11-08
Cut short by a session restart: one batch of eight 27-34 instruction bodies.
- Exact: `func_0023DFE0` (two counted loops as `do { } while (i < 16)` / `(j < 28)`; `for` gives a top test),
  `func_00244120` (pops a `Ps2Node18` from `D_0047A4D8`; new bit-field `_1Cb2`).
- Wrapped with rows: `func_00261340` 98.8, `func_00261B10` 93.3, `func_00241AD0` 86.7.
- Back to `INCLUDE_ASM` (attempts in the hand-off): `func_00240E00` 47.2 (the game reads `D_0047A420` once
  before the loop), `func_002532B0` / `func_002536A0` 76.4 (a `switch` on `_0C` with one case).
- `alchemy_23DC20`'s `Ps2Slot64` now names `_08`, `_0C`, `_28`; `alchemy_251940` declares `Ps2Attr`.
## views2 (2026-11-08): the script state as one object everywhere
`game/scriptstate.h`'s `UnkScriptState` moved into `game/script.h`; `scriptstate.h` now only
includes it. One mechanical rewrite (`build/views2/fold.py`, comments skipped) put the 23 units
that included `script.h` on the object: `D_0048FD40` -> `.code`, `D_0048FD9C` -> `.pos`,
`D_0048FD90` -> `.step`, `D_0048FD94` -> `.timer2`, `D_0048FD98` -> `.timer`, `D_0048FDA1`..`AB`
-> `.args[0..10]`. Then `regs[4]` + `pad84` became `regs[8]` and nine units' `extern s32`
`D_0048FDB4`..`D_0048FDD0` became `regs[n]` (`fold2.py`); the stack labels `D_0048FD4C`/`D_0048FD8C`
became `.stack[.depth++]` in `game_2E2C60`, `game_39B9F0`, `game_3AC190`.
- Exact: `func_002FB390` (75.28), `func_002D6200` (92.54), `func_003AE470` (74.70, the reload of
  the depth that no statement order gave). The fold lost two exact functions to `base[off++]` and
  won them back with `base[off]; off++;` (`func_002E0CD0`, `func_0039D8A0`), the levers1 lever.
- Up: `func_002D8550` 73.33 -> 95.23, `func_002E3300` 62.99 -> 84.89, `func_0039DAE0` 73.75 ->
  91.38, `func_002E0310` 48.67 -> 70.00, `func_002F7C10` 25.20 -> 43.28, `func_002FB520` -> 98.78,
  and small gains in `game_2F5850`, `game_2CB350`, `game_378090`.
- Down: `func_002D57F0` 98.06 -> 97.87, register colouring only (it was register-only already).
- Left on separate labels: the narrow register views (`u8`/`u16 D_0048FDB4`, `UnkScriptReg`) in
  `game_2B7750`, `2BB7A0`, `2BFB00`, `2CB350`, `2F5850`, `35A270`, `35A5E0`, and `D_0048FDB1`;
  `game_2D9980` moved to `.stack[.depth++]` too, with no score change; no unit uses the label `D_0048FD4C` now.

## views3 (2026-11-08): the script registers as unions, player and turn labels on the battle state
`UnkScriptReg` (`w`/`h`/`hu`/`b`) moved from three units into `game/script.h`, and `regs` became
`UnkScriptReg regs[8]`: every `.regs[n]` is `.regs[n].w` (`build/views3/regfold.py`), and the narrow
labels (`u8`/`u16 D_0048FDB4`, `u16 D_0048FDB8`, `u8 D_0048FDBC`, `UnkScriptReg D_0048FDB4/B8`)
are `.regs[n].b/.hu/.h` in `game_2B7750`, `2BB7A0`, `2BFB00`, `2F5850`, `35A270`, `35A5E0`;
`D_0048FDB1` is `.unk71`. The unused `D_0048FD4C` extern left `script.h` (no score moved).
- Exact: `func_002BE520` (84.48) and `func_002BFDC0` (90.56) with the register read into a local
  before the call (`s32 index = D_0048FD40.regs[0].w; func_002B4B90(D_004877F0, index);`: the game
  loads the second argument first), and `(s32)D_0048FD40.step <= 0` in `func_002BFDC0` as in
  `game_2BB7A0`. `func_002F6D40` 70.43 -> 100 in objdiff, but it stays behind `NON_MATCHING`:
  its switch table `jtbl_00441450` is assembly data (unwrapped, the image is not byte-identical).
- Up: `func_002BE5A0` 84.65 -> 89.02.
- Reverted: `game_2CB350` stays on its own labels: `func_002CE5B0` went 93.68 -> 92.63 under the
  union (the game re-masks `id` and `arg` with `andi` before the compares; ours keeps them masked).
- Neutral, kept: `UnkPlayer` gained `unk04`, `unk0C`, `unk0E`, `unk0F`, `unk10`, `unk14`, `unk2C[0x28]`
  (a string), and the labels `D_004906A8`..`D_0049070D` are `D_0048FDE0.players[n].field` in ten
  units (`plfold.py`; `game_353BD0` keeps `D_004906B9` for its pointer arithmetic). `u8`
  `D_0048FF29`/`2E`/`2F` are `vars.unk149`/`unk14E`/`round` in nine units (`scfold.py`).
- Tool note: `sc.sh` scores stale objects when a unit fails to compile; grep its log for `FAILED`.

## unguard1 (2026-11-08): data placement across the big Alchemy units, vtable slot names
Applied data1's placement to six units, one commit each (`bash tools/unguard_loop.sh UNIT
REPORT`, each built byte-identical with clean gates), then named vtable slot functions and
unguarded again, which linked 38 `getMeta`s whose vtables now match. Against `d36a410`, by real
name (`build/unguard1/measure2.py`):
| Unit | Linked | Bytes | Still guarded |
| `alchemy_1027D0` | 155 | 19,540 | 18: vtables differ (the `getMeta` and users of 16 sections) |
| `alchemy_1C9820` | 73 | 9,180 | 6: meta-field vtables differ |
| `alchemy_238790` | 70 | 9,888 | 5, not exact (`update`, `removeDataPump`, `getKeys`, `pushPreMultiply`, `pushPostMultiply`) |
| `alchemy_1911B0` | 148 | 24,536 | 35: 34 vtables or sections without an address, 1 not exact |
| `alchemy_1DDC30` | 295 | 63,680 | 52: 49 vtables or sections without an address, 3 not exact |
| `alchemy_1169E0` | 325 | 62,240 | 76: vtables or sections without an address |
| all six | 1,066 | 189,064 | progress.py's linked figure 18.89% (12.40% before, on the corrected count) |
Main's "about 390 more exact functions" did not show: the guarded exact counts were data1's.
Vtables (`build/unguard1/vtfix.py`, from data1's `vtdiag.py`): 682 `config/symbol_addrs.txt`
lines ("Vtable slot names") and their `INCLUDE_ASM` renames, where every differing slot holding
a `func_` has the C name the same member of the vtable's own class, or of the base class of all
the classes naming it (a function in a class's vtable and its subclasses' is the base's), the
`func_` is an `INCLUDE_ASM` of these units and no C names it. Same vtables: 233 of 456 before,
275 after. data1's classifier read the class with `__\d+(\w+?)F`, which cuts `igMetaField` to
`igMeta`, so most meta-field slots counted as overrides; the class is read by its mangled length
now. A split `D_` label inside a vtable (code using a slot's address) cut the assembly's vtable
short in the diagnosis: it continues across them now. The 181 left are in `handoff/vtables.md`
by class: 631 slots need an override the header lacks, 197 an override taken out, 64 a name
this lane could not give (called as `func_` from C, in a PS2-layer unit, or a pure base), 34
pure against defined, 30 other.
Tools that read placed units:
- `tools/mipsfn.py` `section_addrs()` (behav, defuse, equiv, struct_diag with map locals) gave
  no address to any `.cplace` section: ld wraps the long names onto their own map line and the
  map lists them in address order. It reads them from the linked object now, pairing each base
  section by a shared name, else size and bytes (relocated words masked); a `.bss` section with
  neither only when one candidate is left. Checked by `build/unguard1/secaddr_check.py`: all
  placed sections hold the original's bytes. It also passed `src/X.c.o` to `kept_sections()`,
  so `dead_strip()` looked for the unit `X.c` and kept the wrong set for every unit; fixed.
  Gate summaries did not move.
- `tools/progress.py` counted a template member still included as `func_XXXXXXXX.s` as linked
  (the report names it by its mangled name): 146 functions, 4,212 bytes too many. It reads the
  file's `glabel` now.
- objdiff's report (base objects, no placement) and `tools/data_check.py` (C-data units only)
  are not affected; struct_diag ran on `alchemy_1DDC30` and its selftest passed.
`tools/unguard_loop.sh` is data1's loop as a tracked tool; each round restores the source from a
copy taken at the start, not from git. `game/game_2D2310` `func_002D2730` showed 89.16% to
91.17% in one gate run after a naming pass and 0 better in the next ones, with no source change
in that unit: not traced.

## views4 (2026-11-08): the two views3 checks, battle-state fields
- Argument load order (`build/views4/argorder.py`): for calls whose `a0` and `a1` are both loads,
  the game's exact functions load `a0` first 15 times and `a1` first 31 times; over all game
  functions, with both arguments plain globals, `a0` first 17 and `a1` first 18 (the 18 include
  `func_002BE520`/`func_002BFDC0`). The order varies, so it is not one compiler rule: the views3
  locals (`s32 index = ...regs[0].w;`) stay as ordinary C, for a ruling.
- `step` (0x50): all 814 game accesses are `lhu`/`sh`, no `lh`, so the field stays `u16`. Plain
  `step < 1` and `step <= 0` both give `bnez` (the game `bgtz`, 100 -> 98.89 in `func_002BFDC0`);
  `!step` and `step == 0` are the same expression. The `(s32)` cast stays.
- Up: `func_002BE5A0` 89.02 -> 93.88 (two returns for the `0x80`/`1` end).
- Reverted: `func_002CE5B0` under the union 93.68 -> 92.54 (row updated); folding `D_0048FF78`
  into `cards` in `game_38C400` breaks exact `func_0039B130` (the game addresses
  `&D_0048FF78[i].flags` from its own `%lo`, ours `D_0048FDE0` plus `addiu 408`).
- Neutral, kept: `vars` gained `unk144`, `unk146`, `unk14A`, `unk14C`, `unk160`, `unk182`..`unk187`;
  `unk190` is `s16[2]` (every read `lh`); `UnkBattleCard` gained `unk2`..`unk4`. Labels folded in
  12 units (`build/views4/bfold.py`) plus `D_0048FF70/72` in `game_2D9980` and the `memcpy`
  users of `D_0048FF78`. Still on labels: `D_0048FF28` (5 `lb`, 15 `lbu`: `s8 stage` and `u8`
  readers), `D_0048FF2E[]` (a `u16` store indexed from 0x14E in `game_2F9AF0`, over `unk14E` and
  `round`), the card labels in `game_38C400`/`game_39B9F0`.
- Exact: `func_002E63E0` (96.62 -> 100, unwrapped): the 0x2E-stride labels `D_00490728`..`D_00490755`
  are `D_0048FDE0.ai.params[i]` fields in `game_2E2C60` and `game_3BC880` (`build/views4/aifold.py`).
  `func_002E77A0` keeps its labels (`build/views4/keepfunc.py`): folded it drops 63.18 -> 57.60,
  since the game addresses each field from its own label there. One unit with both spellings is
  open for a ruling.

## vtab1 (2026-11-08): header overrides against the original vtables
From unguard1's `handoff/vtables.md`. Same vtables 275 -> 302 of 456 (`vtfix.py diag`), each
batch built byte-identical with clean gates and no score moves anywhere.
- Taken out: 74 placeholder overrides (`vfunc5C`..`vfunc74` of ten `igAttr` subclasses,
  24 slots of `igMallocMemoryPool`, `vfunc58` of the two capability managers). Nothing defined
  or named them; the class comments' "slots this class sets" had counted igAttr's shared
  functions as the subclass's. 14 vtables (with `igTextureCubeAttr`, which inherits them).
- Declared: 13 overrides whose `func_` sits only in that class's vtable, with the base's
  signature (`igTraversal`, `igIntersectTraversal`, `igSorter` `vfunc20(int)`; `igObject`
  `vfunc24`/`28`/`2C`/`40` in six classes; `igSemaphore`, `igVertexArray2`, `igShaderProcessor`,
  `igInfo` slots), plus their `symbol_addrs` names and `INCLUDE_ASM` renames.
- `tools/unguard_loop.sh` then linked 27 functions, 324 bytes (`build/vtab1/measure2.py`
  against `89daeae`): `alchemy_1027D0` 11, `1169E0` 6, `1911B0` 4, `1DDC30` 6.

## vtab7 (2026-11-08): base-class slots in 1911B0 and 1DDC30
Same vtables 441 -> 446 of 456 (`build/vtab7/vtfix.py diag`); both batches byte-identical, gates
clean, no score move.
- igVisualContext, igVertexArray1_1, igTransformSequence: functions config named after the Psx2
  or 1_5 subclass sat at the same slot of the base's own vtable; the bodies only use base fields.
  The qualifier, `INCLUDE_ASM` and config names moved to the base and the subclass declarations
  went. `func_001AED90` (empty, `extern "C"`) is `igVisualContext::vfunc84`; the subclass calls
  it qualified (`j` with `this` in `$a0`, as vtab4's igMemoryPool). `func_001A7E90` and
  `func_001A8120` are `igVertexArray1_1::vfuncB4`/`vfuncE0` (placeholders `()`; E0's body takes
  four more arguments it hands to `vfunc58`, signature open). igTransformSequence declares 0x5C
  and 0x64 pure again (0 in its vtable).
- Placeholder overrides nothing defined: igPsx2VisualContext 0x114, 0x410, 0x41C-0x434;
  igPsx2VertexArray1_1 0xF0/0xF4; igSimpleShader 0x9C/0xA0/0xA4; igTransformSequence1_5 0x70.
- Open (other lanes' files): igVisualContext 0x2F0 and igVertexArray 0x60 (bodies in
  `alchemy_1027D0.c` under the subclass qualifier), igPsx2VisualContext's 37 `func_` slots
  (called by name from 1027D0). See `handoff/vtables.md`.
- `tools/unguard_loop.sh` linked 13 `getMeta`: 9 in 1911B0 (igPsx2VertexArray1_1, igPointSpriteExt
  and the seven Psx2 context extensions vtab6 fixed), 4 in 1DDC30 (igTransformSequence,
  igTransformSequence1_5, igSimpleShader, igInterpretedShader); executable byte-identical.

## vtab6 (2026-11-08): the last alchemy_1169E0 blockers, context extensions
Same vtables 431 -> 441 of 456 (`build/vtab6/vtfix.py diag`); every batch byte-identical, gates
clean, no score move.
- `igMemoryPool` 0x14C/0x154/0x158: the exact `extern "C"` bodies `func_00152B20`,
  `func_001526E0`, `func_001526F0` became `vfunc14C` (returns `NULL`), `vfunc154`
  (`return func_00152700(this);`, a tail call; `func_00152700` takes the pool and returns an int)
  and `vfunc158(int)` (empty), named in `config/symbol_addrs.txt`.
- `igPsx2LongTimer`: the 13 placeholder overrides (0x54, 0x5C..0x88) went; igLongTimer already
  declared them non-pure with real signatures, and the original's vtable holds igLongTimer's.
- igCallStackTracer and igPsx2CallStackTracer 0x5C return `bool` (ruled); the override is
  `return igCallStackTracer::vfunc5C();`, still exact.
- `tools/unguard_loop.sh` linked `igMemoryPool::getMeta` and `igPsx2LongTimer::getMeta`.
  The other four of vtab5's "six" were never exact (74.0, 82.5, 99.3, 88.7 in the start report);
  all four have hard-function rows already.
- The seven context extensions (`igPointSpriteExt`, `igPsx2DisableExt`, `igPsx2BlendEquationExt`,
  `igPsx2DecalExt`, `igPsx2MultiTextureExt`, `igPsx2ScissorExt`, `igPsx2UserUCodeExt`) lost a
  0x68 placeholder nothing defined; the original's vtables hold `igContextExt::vfunc68`.

## vtab5 (2026-11-08): the alchemy_1169E0 blocker vtables
Same vtables 424 -> 431 of 456 (`build/vtab5/vtfix.py diag`); every batch byte-identical, gates
clean.
- `igDirectory` (and so `igIGBFile`) now derives from `igTObjectList<igDirEntry>`: slot 0x58 of
  both is `vfunc58__27igTObjectList<10igDirEntry>Fv` (0x18D2C0) and the constructor goes through
  the template's vtable 0x463BE0. Header-only score move: that template `vfunc58` 0 -> 100.
- `igAliasMemoryPool` (28), `igArenaMemoryPool` (19), `igStackMemoryPool` (30), `igPsx2Thread`
  (11): placeholder overrides nothing defines or names went (`rmextra.py`); the original's
  vtables hold the base's functions there.
- `func_001380A0` is `igCallStackTracer::vfunc5C` (0x5C; it returns 0/1, kept `void` like the
  subclass override); `igPsx2CallStackTracer::vfunc5C` calls it qualified.
- `tools/unguard_loop.sh` linked 17 functions, 836 bytes (`measure2.py` against `6289d60`).
  6 stay guarded; the loop's blockers now are `__vt__12igMemoryPool` (0x14C/0x154/0x158 naming)
  and `__vt__15igPsx2LongTimer` (13 slots).

## vtab4 (2026-11-08): last shared slots, igMemoryPool and igFile 0x98
Same vtables 405 -> 422 of 456 (`build/vtab4/vtfix.py diag`); every batch byte-identical, gates
clean, no score move.
- `shared.py` rounds: `igRefMetaField` 0x80/0xC0/0xC4, `igExternalDirEntry` then `igDirEntry` 0x28,
  `igThread` 0x28, `igVertexArray1_1` 0x4C, `igVisualContext` 0x20/0x24.
- Exact `extern "C"` bodies `func_00152150`/`func_00152160` are now `igMemoryPool::vfunc28/2C`;
  their callers `igMallocMemoryPool::vfunc28/2C` call them qualified (`igMemoryPool::vfunc28()`),
  the same code (`j` with `this` still in `$a0`). `func_001AE1B0` is `igVisualContext::vfunc08`
  (still `INCLUDE_ASM`); `igPsx2VisualContext::vfunc08` calls it qualified.
- `func_00145F30` is `igFile::vfunc98` (0x98 of `igFile`, `igMediaFile`, `igMemoryFile`,
  `igPsx2File`); the three subclass placeholders, defined and called nowhere, went.
- `tools/unguard_loop.sh` then linked 17 functions, 204 bytes in `alchemy_1169E0` (`measure2.py`;
  2 of them the `igMediaFile`, `igPsx2File` getMetas).

## vtab3 (2026-11-08): shared slots named in the holders' common base
Same vtables 358 -> 405 of 456 (`build/vtab3/vtfix.py diag`); every batch byte-identical, gates
clean, no score move anywhere.
- `build/vtab3/shared.py` finds, for each original `func_` slot, the deepest common ancestor of
  every vtable holding it and declares the override there (`addover.py`), when no other
  descendant would inherit it. Two rounds: 172 overrides, among them the meta fields
  (`igObjectRef*`, `igString*`, `igMemoryRef*`, `igRawRef*`, `igRefMetaField` 0x7C/0xE0/0xE4),
  `igGroup` 0x40 (23 vtables), `igImage` 0x40, `igShaderData` 0x40, `igPsx2VisualContext`,
  `igPsx2PointSpriteExt`, `igPsx2EnvironmentMapShader`.
- `func_00222A90` is `igNode::vfunc30` (28 vtables); `game_3D4F40.c` calls it by that name.
- Exact `extern "C"` bodies called by nobody became the members (vtab2 ruling):
  `igPsx2CallStackTracer::vfunc5C`, `igTraversalFunctionList::vfunc54`,
  `igPsx2VisualContext::vfunc08` (the last one is outside the brief's list, same pattern).
- `tools/unguard_loop.sh` then linked 47 functions, 564 bytes (`measure2.py` against `c81791f`):
  `1169E0` 8, `1911B0` 7, `1DDC30` 32, `1027D0` 0.

## vtab2 (2026-11-08): more header overrides against the original vtables
Same vtables 310 -> 358 of 456 (`build/vtab2/vtfix.py diag`); every batch byte-identical, gates
clean, no score move anywhere.
- Declared with the base's signature (`addover.py`, arguments from `genargs.py`): 54 overrides
  in 18 classes whose `func_` sits only in that class's vtable (`igTextureInfo`, `igMetaObject`,
  `igStandardQueue`, `igDriverDatabase`, `igElfFile` 9, `igPsx2ParticleArray` 9, ...).
- Shared slots named in the common base: `igMetaField::vfunc3C` (`func_0015D290`, 46 vtables) and
  `igMetaField::vfunc94` (`func_0015CAC0`: its exact `extern "C"` body, called by nobody, is now
  the member, for a ruling); 0xDC overrides of 20 meta-field classes, inherited by the Array ones.
- `tools/unguard_loop.sh` then linked 56 functions, 672 bytes (`measure2.py`): `alchemy_1027D0`
  1, `1169E0` 35, `1911B0` 9, `1DDC30` 5, `1C9820` 6.

## views5 (2026-11-08): label types unified, more labels folded
- `D_0048FF28` is `D_0048FDE0.vars.stage`, now `u8`: the game reads it 15 times with `lbu` and 5
  with `lb` (`func_0037C9F0`, `func_0037CDC0`, `func_0037CFF0`, `func_0037D170`, `func_0037F1B0`),
  so the `lb` readers get `(s8)`. Folded in `game_2F5850`, `game_341B00`, `game_378090`,
  `game_37E970` (`build/views5/stagefold.py`); neutral.
- Shop: `UnkShopCounts` (`game_385700`) is `UnkShopStats`; it, `UnkShopEntry` and the externs
  `D_004934B4`/`B8`/`BC` moved to `shop.h` (`build/views5/shopfold.py`). `D_004934C8` is `s64` in
  every unit (all accesses `ld`/`sd`; `game_3AC190` passed it as `u8[]`, `game_38B320` as `s32`).
  `D_004934ED` is one `UnkBoardMode` in `shop.h` (`game_34A070`'s `kind` is `value`). Neutral.
- Options: `D_00493371.bit4`/`bit5` are `D_00493370.unk1_4`/`skipText` (`game_2BB7A0`,
  `game_309F50`); `D_00493372` is `UnkOptions` byte 2, new fields `unk2_0 : 5`, `unk2_5 : 3`
  (`game_378090`). Neutral.
- Left on labels: `D_0048FF2E[]` (the game indexes it from its own `%lo` in `func_002F9B30`, base
  0x14E inside `vars`), `D_004906B9` (exact `func_00357000` adds `side * 0x54` to the label's
  own `addiu`), `D_0048FFEC`/`F6` in `game_39B9F0` (pointer bases from their own label; folding
  needs a level/bit view of `UnkBattleCard` 0x6). `D_004900B8`/`D_00490680` no longer occur in
  `game_353BD0`. `func_002BE740` not started (64-bit row words; see the hand-off).

## alch30, 2026-11-08
`alchemy_1169E0`. 17 exact, all bare (no guard): 6121 -> 6138, byte-identical, 0 WARN/HIT, no score move outside the unit. `tools/unguard_loop.sh` freed nothing new (70 guarded functions still own sections with no address).
- **igArenaState** (ruled view) in `igArenaMemoryPool.h`: `_count7EC` (int, halved by `func_0017C320`), `_value7F0` (`func_0017C340`), `_size808` (unsigned int; `igArenaMemoryPool::vfunc88` returns it as `unsigned long`, hence the `lwu`). The two non-virtual getters are written as `extern "C"` functions taking the pool; their member names are open.
- **igContext::vfunc54** (`func_00139D60`) compiles exact as the ruled empty `bool` body, but is not applied: `alchemy_1911B0.c` (`func_001C9420`, igVisualContext's override calling the base) uses the name `func_00139D60`, so the symbol cannot take its mangled name until alch31's unit writes `igContext::vfunc54(capability)` there. Then the body is `bool igContext::vfunc54(int capability) {}` with symbol `vfunc54__9igContextFi`.
- Factories by address that other units call by `func_` name (`func_00118480`, `func_0011A840`, `func_0011DC00`, `func_00127010`, `func_001272E0`) written as `extern "C"` with `registerClass()` then `func_0015D620(_Meta, pool)`; `igFile`/`igMemoryFile::instantiateFromPool` the same.
- `func_00152580` and `func_0014F6B0` now return `igMemoryPool*` (were `void`; `func_0014F6B0` stays exact with `return`), which gives `func_0014F3E0`/`func_0014F790` (`->vfuncF4(block)`).
- Module functions with guessed pointer types: `func_00134C90`, `func_00151AD0`, `func_0015E2B0`, `func_00144F60` (clear a 0x90 block, return it), `func_00144F90` (copy 0x90 bytes).
- Scripts: `build/alch30/` (alch23's set re-pathed), `doc30.py`.

## alch33, 2026-11-08
`alchemy_1169E0`. 7 exact, all bare: 6177 -> 6184, byte-identical, 0 WARN/HIT, no score move outside the unit.
- **igFile slot 0x64** is `int vfunc64(void* buffer, int size, int count)` (ruled): a read returning items read, -1 when closed. igFile, igMemoryFile, igMediaFile and igPsx2File return `int` (igMemoryFile's body returns the count in `$v0` with `this` in `$a0`, so not the class `igResult`). igProgramFile (derived from igObject, not igFile) keeps `igResult` and takes the new parameters. Symbols: `vfunc64__12igMemoryFileFPvii` (was `func_00151EC0`, now exact), `vfunc64__11igMediaFileFPvii`, `vfunc64__10igPsx2FileFPvii`, `vfunc64__13igProgramFileFPvii`.
- **igMemoryPool slots 0xCC/0xD0** are `void* vfuncCC(unsigned int count, unsigned int size)` and `void* vfuncD0(unsigned int count, unsigned int size, unsigned short alignment)`: zeroed array allocations (igAliasMemoryPool's bodies call its slot 0x180 with `NULL`, the product and `_alignment` or the given alignment, then `memset`). Overrides renamed `FUiUi`/`FUiUiUs` in all four pool classes; the igAliasMemoryPool pair is exact.
- `func_0014F460`/`490`/`4C0` (alloc, CC, D0 on `D_00470AA0`) are exact as `extern "C"` wrappers; game units call them by those names.
- `igLocationTable::vfunc54` returns `int` (`_locations->_count / 5`, five words per location); the mangled name is unchanged.
- Not done: slot 0x13C (`(void* block)`, returns a size read from the block header; return type open), 0x74/0x78/0xAC/0xEC; `igAliasMemoryPool::vfunc13C` (0x134600) and `vfunc74` (0x133EB0) have symbols but no `INCLUDE_ASM` in the unit (check the split).
- Scripts: `build/alch33/` (alch30's set re-pathed), `s64.py`, `scc.py`, `slotfns.py SLOT...` (each pool class's function at a slot and whether it is ASM or a body), `doc33.py`.

## alch64, 2026-11-08
`alchemy_1169E0`. 20 exact, all written bare (no `NON_MATCHING`); gate line in the lane report.
- Slot return types from the bodies (mangled names unchanged): igSemaphore/igPsx2Semaphore 0x70 `unsigned int`; igThread/igPsx2Thread 0x74 and 0xA8 `igResult`; igIGBFile 0x64 `char*`.
- Exact: igPsx2Semaphore 0x70 (status block `igPsx2SemaStatus` declared in the unit), 0x2C (`if (vfunc5C()) vfunc58(); igObject::vfunc2C();`, the call goes to igObject's, not igSemaphore's); igPsx2Thread 0x74, 0x78 (`bool running = false; if (...) running = true; return running;`); `func_0018BAB0`; igStackMemoryPool 0x70, 0x74; igIGBFile 0x64; slot 0xD8 of the int, double, float, char, long, short, unsigned int/long/short/char, virtual C function and bool meta fields.
- 0xD8 scanners: `int count = 0; sscanf(string, FORMAT, value, &count); return count;`. The char-sized ones declare `int count` before `int number` (the other order swaps the two stack slots).
- Declared in the unit: `sscanf`, `strncasecmp` (the project's `stdio.h`/`string.h` lack them), the scan formats `D_004299D0`, `D_00429A50`, `D_00429EA8`, `D_00429FB0`, `D_0042B280`, `D_0042B2A0`, `D_0042B2B0`, the bool words `D_004299D8`/`D_004299E0`, `ReferSemaStatus`, `ReferThreadStatus`, `D_00470B30` (`igThreadManager*`), `func_0018BB50`.
- Left: igProgramFile 0x6C (takes arguments: igElfFile's override reads `a2`, `a3`, `t0`), igStackMemoryPool 0x144 (four arguments to `func_0014F7D0`), igArenaMemoryPool 0x190 (passes `a1`), igPsx2Thread 0x5C (64-bit microseconds in `a2`): all need a slot rename.
- Scripts: `build/alch64/` (alch63's `tr.sh`, `chk.py`, `put.py`, `rep.py`, `ls2.py`, `targets.py` re-pathed; `b1.c`..`b7.c`; `doc64.py`).

## alch63, 2026-11-08
`alchemy_1169E0`. 30 exact, all written bare (no `NON_MATCHING`): 6588 -> 6618, byte-identical, 0 WARN/HIT, no score move outside the unit.
- Slot signatures from the bodies (hidden `igResult` pointer in `a0`, `this` in `a1`): igSemaphore/igPsx2Semaphore 0x58, 0x74, 0x78, 0x80, 0x84 and igThread/igPsx2Thread 0x64, 0x68, 0x6C, 0xB0..0xBC return `igResult` (mangled names unchanged). Renamed from their argument use (`symbol_addrs.txt`, script `s63.py`): igSemaphore 0x60/0x68 `igResult (unsigned int)` (`FUi`, set `_initCount`/`_maxCount` while `_semaID == -1`), igThread 0x60 `void (void* result)` (`FPv`), 0xD8 `igResult (int deferred)` (`Fi`, `_isDeferred = deferred == 1`). igArenaMemoryPool 0x198/0x19C return `void*`; `igArenaState` gains `_start80C`/`_end810`.
- Exact: igArenaMemoryPool 0x30, 0x158 (`if (_poolIndex >= 0x40) ... = 0x18; else ... = 0x10;`), 0x198, 0x19C; igStackMemoryPool 0x78, 0xB0, 0xBC (`long remaining = (long)_nextInt - (long)_stackPtr;` gives `lwu; dsubu; blez`); igMallocMemoryPool 0x70; igAliasMemoryPool 0xE8; igPsx2Semaphore 0x58, 0x60, 0x68, 0x74..0x84; igPsx2Thread 0x60, 0x64, 0x68, 0x6C, 0xB0..0xBC, 0xD4, 0xD8, 0xDC; igStandardQueue 0x54, 0x58; `func_0018BAA0(igPsx2Thread*)`.
- Kernel wrappers: `return Call(id) < 0 ? D_0042B278 : D_0042B270;` (threads) and `return Call(id) >= 0 ? D_0042B270 : D_0042B278;` (semaphores, after `if (_semaID == -1) return D_0042B278;`) give the original's address select then one `lw`; the two classes use opposite polarities.
- Declared `extern "C"` in the unit: the EE kernel calls used, `D_003F0428` (`int`, igArenaMemoryPool's default `_poolOptionFlags`), `func_0018BAB0(igPsx2Thread*, void*)`, `func_00160BA0(igObject*, unsigned int)` (allocate) and `func_00160D80(igObject*, void*)` (free).
- Scripts: `build/alch63/tr.sh` (put blocks, compile, score), `hdr2.py` (slot return types), `s63.py`, `b1.c`..`b4.c`, `doc63.py`; alch56's `t/put.py`, `t/chk.py`, `t/targets.py`, alch57's `ls2.py`, `od.py`, `dis.py`, `rep.py` re-pathed.

## alch57, 2026-11-08
`alchemy_1169E0` (and the 0xDC lines of `alchemy_1C9820`). 3 exact, all linked bare: 6560 -> 6563, byte-identical, 1 WARN (proposed), no score move outside the unit.
- **Slot 0xDC** renamed `igStringRef vfuncDC(void* value, int arg)` (`FPvi`) in 23 meta-field classes, both units, headers and `symbol_addrs.txt` (script `build/alch57/s57.py`). igRefMetaField's stays exact as `return igStringRef();`.
- `igStringRef(const char* string)` added to `igObject.h`: `char* copy;` set to null or to the pool copy, then one store `_string = copy;` (storing in each arm gives two `sw`).
- Exact: igMetaField 0xDC `return igStringRef(_fieldName._string);`; igMetaField 0x9C (local `igStringRef value = vfuncDC(object + _offset, 0)`, `indent = &D_0046E83C` when null, `func_00164010(D_0042AD90, indent, name, value._string)`, `func_00164260()`); igObjectRefMetaField 0x9C (then `func_001602C0(child, recurse, indent)` when `recurse` and the child are set).
- `D_0046E83C` is 4 zero bytes in this unit's `.sbss` used as an empty string: `extern "C" char D_0046E83C;` gives the `gp` address, `char D_0046E83C[4]` and `[]` give `lui/addiu`.
- Guarded: igIntMetaField 0xDC (74.0, the original keeps the null test on the stack buffer), igRawRefMetaField 0x9C (82.5, one load order). Rows in `hard-functions.md`.
- Scripts: `build/alch57/s57.py` (slot 0xDC), `ed1.py`..`ed3.py` (bodies), `doc57.py`; alch56's `od.py`, `dis.py`, `ls2.py`, `rep.py`.

## alch56, 2026-11-08
`alchemy_1169E0`. 3 exact, all linked bare: 6554 -> 6557, byte-identical, 0 WARN/HIT, no score move outside the unit.
- **Slot 0xA4** is `int (igObject* object, igDirectory* directory)`: it adds the field's data to a directory and returns an index or -1. Renamed `FP8igObjectP11igDirectory` in igMetaField, igCompoundMetaField, igMemoryRefMetaField, igRawRefMetaField (`class igDirectory;` forward-declared in `igMetaField.h`).
- Exact: igMetaField's `return _persistent == false ? -1 : 0;` (the original's `xor; sltiu; negu`; `_persistent ? 0 : -1` gives `sltu; xori; andi`), igCompoundMetaField's sum over `_fieldList` (plain `int` loop), igRawRefMetaField's `if (_persistent == true) return func_0013C170(directory, *(void**)(object + _offset), 0, 0); return -1;` (the original compares with 1).
- Guarded: igMemoryRefMetaField's (99.27, one delay slot; row in `hard-functions.md`).
- `func_0013C170` and `func_0013BF90` declared `extern "C"` next to their callers (directory add for an object and for a memory block).
- **Slot 0xDC** (not renamed): `igStringRef vfuncDC(void* value, int arg)`, hidden return in `a0`. The rename touches `alchemy_1C9820.c` (five vector and matrix meta fields), outside this lane's files, and needs an `igStringRef(const char*)` constructor in `igObject.h` (igMetaField's body is `if (!_fieldName) null; else pool copy`).
- Scripts: `build/alch56/s56.py` (slot 0xA4), `b1.c`..`b4.c` (blocks), `dis.py SYMBOL` (side-by-side disassembly), `doc56.py`; alch53's `od.py`, `ls2.py`, `rep.py`, `tr.sh`, `t/*.py` re-pathed.

## alch53, 2026-11-08
`alchemy_1169E0`. 3 exact, all linked bare: 6488 -> 6491, byte-identical, 0 WARN/HIT, no score move outside the unit.
- **Slot 0xB8** is `bool (igObject* object1, igObject* object2)`, the fourth equality depth: igMetaField's `return 1;` and igCompoundMetaField's loop over `_fieldList` (the 0xAC loop calling 0xB8) are exact. Renamed `FP8igObjectP8igObject` in both.
- **Slot 0x9C** is `void (igObject* object, int recurse, const char* indent)` (prints a field; the flag is tested with `beqz` only, so `int` or `bool` is open) and **slot 0xA0** `void (igObject* object, igMetaFieldVisitFunction function, void* userData)` with `typedef int (*igMetaFieldVisitFunction)(igObject*, igMetaField*, void*)` in `igMetaField.h` (`func_00160930` calls it and compares the result with 1). Renamed in igMetaField, igCompoundMetaField, igMemoryRefMetaField, igObjectRefMetaField, igRawRefMetaField (0x9C) and igMemoryRefArrayMetaField, igObjectRefArrayMetaField (0xA0). igMetaField's empty 0xA0 stays exact under the new name.
- igCompoundMetaField 0x9C caches the count before the loop and compares unsigned (`sltu`): `unsigned int count = _fieldList->_count; for (unsigned int i = 0; i < count; i++)`. Its 0xA0 is the plain `int` loop that re-reads `_count`. Both exact at once.
- Not done: igCompoundMetaField 0xA4 (sums `child->vfuncA4(a1, a2)`; the second argument goes to `func_0013C170` in igRawRefMetaField's override, type unknown), Arena `vfuncAC`, pool slot 0xEC.
- Scripts: `build/alch53/s53.py` (slot 0xB8), `s53b.py` (slots 0x9C/0xA0), `od.py SYMBOL...` (objdiff percent of one symbol; rebuild `build/expected/alchemy/alchemy_1169E0.o` with ninja after a rename), `doc53.py`.

## alch51, 2026-11-08
`alchemy_1169E0`. 12 exact, all linked bare: 6465 -> 6477, byte-identical, 0 WARN/HIT, no score move outside the unit.
- **Slots 0xAC/0xB0/0xB4 return `bool`**, not `int`. The direct callers of `func_00160650`/`750`/`850` mask the result with `andi 0xFF` before testing it, while igObjectRefMetaField returns the same result unmasked; an `int` slot returning a `bool` call adds the mask, and a `!strcmp(...)` in an `int` slot adds it too. With `bool` slots and `bool` helpers every override matches, and alch49's nine (igMetaField, igCompoundMetaField) stay exact. Changed in igMetaField, igCompoundMetaField, igMemoryRefMetaField, igObjectRefArrayMetaField, igObjectRefMetaField, igStringMetaField (the mangled names do not change).
- igObjectRefMetaField and igStringMetaField: `if (field1 == field2) return 1; if (!field1 || !field2) return 0; return call;` with `call` `func_00160850(...)` (0xAC), `func_00160650` (0xB0), `func_00160750` (0xB4), or `!strcmp(...)`. A result local or a nested `if (field1 != field2)` gives a different branch layout.
- igObjectRefArrayMetaField: the same per entry over `_num`, with `if (func_0016xx50(field1, field2) == false) return false;`: `== false` (or a `bool` local) gives the target's `andi 0xFF` before the test, `!call` does not.
- igMemoryRefMetaField 0xB0/0xB4: the size local declared before the two field pointers (`int count;` first, assigned after the null checks) gives the target's register order.
- Scripts: `build/alch51/b1.c`..`b7.c` (blocks), `nm1.py`, `ung.py` (drop a guard), `mvdecl.py`, `doc51.py`; alch49's `ls2.py`, `rep.py`, `tr.sh`, `t/*.py` re-pathed.

## alch49, 2026-11-08
`alchemy_1169E0`. 9 exact, all linked bare: 6429 -> 6438, byte-identical, 0 WARN/HIT, no score move outside the unit.
- **`igMetaField::vfunc60`** is `int` returning an `unsigned short` local set from `vfunc5C()`: the `andi 0xFFFF` after the call is the local's conversion. igCompoundMetaField's override (`return _size;`) changed to `int` with it, same code.
- **Slot 0x98** is `void (igObject* object, void* source)` like 0x88..0x94 (igCompoundMetaField's override passes both on; `func_0015C970` dispatches it with the same arguments). Renamed `FP8igObjectPv` in igMetaField and igCompoundMetaField.
- **Slots 0xAC/0xB0/0xB4** are `int (igObject* object1, igObject* object2)`, 1 when the field is equal in both objects: igMetaField's 0xAC compares `_size` bytes at `_offset` (0xB0/0xB4 forward to it), igCompoundMetaField's return 0 at the first child that differs, igObjectRefMetaField's and igStringMetaField's compare the stored pointers and call `func_00160850` for two non-null ones. Renamed `FP8igObjectP8igObject` in igMetaField, igCompoundMetaField, igMemoryRefMetaField, igObjectRefArrayMetaField, igObjectRefMetaField, igStringMetaField.
- Exact: `igMetaField::vfunc60`, `vfuncAC`; igCompoundMetaField `vfunc88`, `vfunc8C`, `vfunc94`, `vfunc98`, `vfuncAC`, `vfuncB0`, `vfuncB4` (one loop over `_fieldList`).
- Scripts: `build/alch49/s49.py` (slot 0x98), `s49b.py` (slots 0xAC..0xB4), `c4.py`, `c5.py`, `c6.py` (bodies), `doc49.py`; alch46's `ls2.py`, `rep.py`, `tr.sh`, `t/*.py` re-pathed.

## alch46, 2026-11-08
`alchemy_1169E0`. 12 exact, all linked: 6396 -> 6408, byte-identical, 0 WARN/HIT, no score move outside the unit.
- **Default setters.** Ten `extern "C"` wrappers (`func_001375E0` bool, `00138B10` char, `0013C700` double, `001465F0` float, `0014CB20` int, `0014DDE0` long, `0015AEA0` int, `00169EA0` short, `0016DD70` unsigned char, `0016DF50` unsigned int) are `field->vfunc84(&value);` with the value spilled to the stack; exact bare at once, with the types the `arkRegisterFields` callers in `alchemy_1027D0` already declared.
- **igMetaField slot 0x94** is `void vfunc94(igObject* object, void* source)`: `func_0015C970` dispatches 0x88..0x98 with the same two arguments, igCompoundMetaField's override passes both on to its children. Renamed `FP8igObjectPv` in igMetaField, igCompoundMetaField, igObjectRefArrayMetaField, igObjectRefMetaField (header, `INCLUDE_ASM`, `symbol_addrs.txt`). igObjectRefMetaField's override is the same body as its `vfunc68` (exact, linked by `unguard_loop`).
- **`igMetaField::vfuncA8`** is `return !func_0015CFF0(this, object1, object2);` with `func_0015CFF0` declared `bool`: the original normalises the call result (`sltu`), negates (`xori 1`) and masks (`andi 0xFF`). An `int` declaration with `== 0`, or a `bool` local, gives `xor; sltiu` without the mask. Declared type from codegen evidence; the declaration sits next to the body.
- Not done: `igMetaField::vfunc60` (all 0x5C overrides really return a 16-bit value: `lhu` of an int field, `andi 0xFFFF` after a shift; the extra mask in 0x60 is still unexplained), Arena `vfuncAC`, slot 0xEC.
- Scripts: `build/alch46/s46.py` (slot 0x94 signature), `b1.c`..`b3.c` (blocks), `doc46.py`; alch41's `ls2.py`, `rep.py`, `tr.sh`, `t/*.py` re-pathed.

## alch41, 2026-11-08
`alchemy_1169E0`. 3 exact, all linked: 6313 -> 6316, byte-identical, 0 WARN/HIT, no score move outside the unit.
- **Pool slot 0xAC** is `igResult vfuncAC(igMemoryPoolInfo* info)`: the overrides read `info` at 0x20 (`_maxSize`, passed to slot 0x9C when non-zero), 0x3C/0x44/0x4C (`_releaseOptions`, `_releaseChecking`, `_releaseMessages`, parsed with `strstr` into the pool's option flags, heap check level and message level). Renamed `FP16igMemoryPoolInfo` in the five pool classes.
- Exact: `igMemoryPool::vfuncAC`, and the alias and stack overrides as `igResult result = igMemoryPool::vfuncAC(info); return result;` (a plain `return call;` becomes a tail jump; the original copies through a temporary).
- Guarded: igMallocMemoryPool's (row in `hard-functions.md`). Arena's (0x17BAB0) not written.
- `include/string.h` gained `strstr`.
- After renaming an `INCLUDE_ASM` that sits behind `NON_MATCHING`, run `configure.py --split`: the split stamp does not see source edits, and the build stops on a missing `.s`.
- Scripts: `build/alch41/s41.py` (signature change), `rep.py` + `tr.sh BLOCKS.c` (replace written bodies, compile, score), `doc41.py`.

## alch39, 2026-11-08
`alchemy_1169E0`. 10 exact, all linked: 6300 -> 6310, byte-identical, 0 WARN/HIT, no score move outside the unit.
- **igMemoryPool slot 0x13C** is `unsigned int vfunc13C(void* block)`: the size of a block, read from bitfields of its header (Malloc/Stack bodies, `dsll32/dsrl32`); `func_0014F670` returns it unextended. Overrides renamed `FPv` in the four pool classes; `func_0014F670` is exact as an `extern "C"` wrapper over `func_00152580()`.
- **Split check:** `igAliasMemoryPool::vfunc13C` (0x134600) and `vfunc74` (0x133EB0) were already C bodies (exact, in `asm/matchings`); `slotfns.py` only finds `INCLUDE_ASM` lines by mangled name and printed `?` for them. No split or symbol error.
- Slot 0x74 resets the pool statistics, 0x78 calls 0x74 and clears `_isActive` (alias body exact). Slot 0xAC returns `igResult` and takes a third argument with an int at 0x20 passed to slot 0x9C (`igMemoryPool::vfuncAC` at 0x152800); slot 0xEC takes (count, block array): both left for a lane that finds the argument types.
- `igLocationTable::vfunc70` / `igMemoryDictionary::vfunc7C` are `unsigned int (unsigned int key)`: `key % capacity`, 0 when the capacity is 0 (`FUi`).
- `igArkCore` byte 0x00 is `bool _poolsReady`: `func_00159510`/`func_00159550` use igObject's operator new/delete when set, else `malloc`/`free`.
- `igMetaField::vfunc3C`, `igObjectRefMetaField::vfunc68` (releases the referenced object through `func_0015F840`) and `vfunc2C`, `igStringMetaField::vfunc2C` (overrides added to the headers). They broke the link bare (GPREL16 overflow from unplaced vtable data); put behind `NON_MATCHING`, `tools/unguard_loop.sh` linked all four.
- `igMetaField::vfunc60` (`return vfunc5C();`) left as assembly: the original masks the result with `0xFFFF`, so slot 0x5C probably does not return `unsigned short` in the original.
- Scripts: `build/alch39/s39.py`, `ark.py`, `b1h.py` + `b1.c` (blocks for `t/put.py`), `undo60.py`, alch33's tools re-pathed.

## alch36, 2026-11-08
`alchemy_1027D0` field setups. alch18's `gen2.py`, adapted to this unit (`build/alch36/gen2.py`, targets from the unit's `INCLUDE_ASM` lines), wrote 12 `arkRegisterFields`; `build/alch36/put.py` put them behind `NON_MATCHING`, rewrote the two identity-matrix defaults into the ruled by-value form (`func_001D5D70(field, func_00103A30(igVec4f(...), ...))`) and added 34 field-slot names to `symbol_addrs.txt`. igMaterialAttr's was dropped (its `_Meta` is still `D_0046EEA0`, blocked on game-file names). 10 were exact at once; igBlendMatrixPaletteAttr's (98.75, `meta` and the field swapped between `s1` and `s2`) became exact with one scoped local per field instead of one reused local, as gen2's `scope` variant does in `1DDC30`. `tools/unguard_loop.sh` then linked all 11 with their data. Matched 6192 -> 6203, executable byte-identical, gates clean.
Still assembly: 17 `arkRegisterFields` that gen2 refuses (`store0x2c`/`store0x30`/`store0x44`: a field store gen2 has no name for; `call func_0016DF50`/`func_00169EA0`: setters it does not know; igLightAttr: a `lwc1` default) and igMaterialAttr's.

## deadcopy1, 2026-11-08
`tools/cc.py` change (the ivt1/ivt2 rulings) and 26 `instantiateVtable` bodies in `alchemy_1DDC30`, byte-identical at every commit. Gate at the end: 66 better, 0 worse, 6177 -> 6243; 2 equiv WARNs are known entries whose fingerprint changed with the naming (proposals in `handoff/deadcopy1-gate-proposals.txt`). Scripts in `build/deadcopy1/`: ivt1/ivt2's `conv.py`, `syms.py`, `mapcmp.py`, `b.sh`, plus `jmap.py UNIT FUNC...` (pairs a C function's `jal` relocations with the original's, to name copies) and `bdiff.py` (first differing words of the image).
- **The tool change.** A weak function (binding WEAK, or 13 as 3.0b52 binds destructor copies) whose name a GLOBAL `INCLUDE_ASM` stub of the same object defines joins the stub-duplicate set: its section goes `.dead` and its symbol becomes an undefined reference, so the C callers reach the assembly copy. mwccgap skipped such an `INCLUDE_ASM` file outright, because its first compile already defines the name (it left the stub as zeros); `cc.py` now hides weak functions from that check. Every dropped weak copy with an original address is compared with the image, relocated fields masked; a difference stops the build. Game units' copies of library inlines are exempt: game_317E20's `__ct__11igMatrix44fFv` (2.3) differs from Alchemy's at 0x1999F0 at +0x10, and the linker kept Alchemy's.
- **Bodies.** First users still asm, copies kept as named assembly: igOverrideAttrSet, igGeometry, igBlendMatrixSelect, igAttrSet (`__dt__9igAttrSetFv` 0x1E7C60), igHashedUserInfo (`__dt__10igUserInfoFv` 0x1E3C80). Safe ones: igMultiTextureShader, igModelViewMatrixBoneSelect, igLightStateSet, igLightSet, igIntersectTraversal, igInterpretedShaderData, igInterpretedShader, igGroup, igCamera, igBillboard, igAttrStackManager, igAppearance, igAnimationDatabase, igAnimationCombiner, igAnimation, igActorInfo, igActor, igCompressedTransformSequence1_5Data, igBoundingBoxesMaker. Copies from C: `__dt__8igShaderFv` 0x1E9150, `__dt__11igTraversalFv` 0x1EBC50, `__dt__21igTransientShaderDataFv` 0x1EC8B0, `__dt__14igSimpleShaderFv` 0x1ECD20, `__dt__17igAnimationSystemFv` 0x1F8900, `__dt__15igShaderFactoryFv` 0x1ED220.
- **Shared copies.** igIniShaderFactory and igMorphBase are in C. `alchemy_1027D0`'s copies are named: `__dt__11igStringRefFv` 0x103040 (its `INCLUDE_ASM` renamed), `__dt__26igRef<17igPrimLengthArray>Fv` 0x10A3D0, `__dt__22igRef<13igVertexArray>Fv` 0x106D50. The two template stubs keep their `func_` file names as a second symbol, so game_31DE60's `func_0010A3D0`/`func_00106D50` callers link unchanged.
- **GPREL16.** No overflow in any batch. ivt1's overflow came from the lost `__dt__15igShaderFactoryFv` and the duplicate copies; with both handled, all 26 bodies link.
- Resolved hard-functions row `alchemy_1DDC30 | 32 instantiateVtable bodies` (removed): all 34 bodies are in C now.

## place2 (2026-11-08): `$gp` literals and game data placed, the guards left classified
Exact functions still guarded at the start (`build/place2/classify.sh`, `units.sh`, `summary.py`; functions/bytes):
| Unit | Linkable as they stood | Vtable differs | No proved address | Other |
|---|---:|---:|---:|---:|
| `alchemy_1027D0` | 0 | 7 / 400 | 0 | 0 |
| `alchemy_1169E0` | 1 / 12 | 69 / 828 | 0 | 0 |
| `alchemy_1911B0` | 7 / 84 | 23 / 276 | 0 | 0 |
| `alchemy_1C9820` | 0 | 6 / 72 | `.lit4` 2 / 228 | 0 |
| `alchemy_1DDC30` | 0 | 43 / 516 | 0 | 0 |
| game (16 units) | 0 | 0 | shared pieces 17 / 2,176 | 2 / 2,212 |
In Alchemy every section without an address left is a vtable (146 of 146 in the logs); the guarded functions are their
`getMeta`s and the users of `__vt__16igVec4fMetaField`. No string, table or `.bss` section is unplaced. unguard1's
"vtables or sections without an address" were vtables only.
- **`.lit4`:** MWCC gives each `$gp` float literal its own section and marks the load `R_MIPS_LITERAL`; the disassembly
  writes `%gp_rel`, so `name_data_refs` never paired them and `arkRegisterFields__7igAABoxFv` / `func_001D5060` scored
  99.79 / 98.89 (their objdiff relocation types differed). Paired now (`asm_kind`), and a literal section is placed in
  the program's literal pool (`data_46E620`, shared by all units) at its proved address; `align_data` keeps it 4-aligned
  (the pool's spacing). Both functions linked, 2 better in the gates.
- **Game:** their data sits in shared pieces (`data_XXXXXX`, `bss_XXXXXX`); `place_data` places a game unit's data there
  when the unit has no pieces of its own. The first build was off by 3 bytes from `0x43DB21`: carved chunks were all
  1-aligned, and `data_43DB24` follows zlib's `inftrees.c` data, which ends unaligned. The first chunk keeps the piece's
  alignment now. Linked: `func_002B27F0`, `002B4DA0`, `002C7AA0`, `002E7D50`, `002F6640`, `002F6D40`, `002F8020`,
  `002FA6D0`, `002FB070`, `00318DD0`, `00340C60`, `0035E0B0`, `0036DCC0`, `00371F40`, `003D3290`, `003D4F70`, `003D8720`.
- **Other:** `func_003722A0` and `func_00372D30` (`game_36EB00`) are exact in objdiff but link shorter (0x420 against
  0x4B0, 0x380 against 0x400): the objdiff base compiles with `NON_MATCHING`, where the `inline` `func_00370A90` they
  inline is defined; in the linked compile it is still assembly (its own guard), so they call it. Kept guarded.
- Linked by this lane: 27 functions, 2,500 bytes (`alchemy_1C9820` 2 / 228, `alchemy_1911B0` 7 / 84 and `alchemy_1169E0`
  1 / 12 `getMeta`s already free after vtab1, game 17 / 2,176). Left: 148 / 2,092 behind vtables (lane vtab2).
- Not met yet: two C units using the same pooled literal both claim its address and `data_place` stops with "overlaps";
  the CodeWarrior linker pooled them, so the second copy will need to resolve to the first.
- Scripts: `build/place2/classify.sh`, `units.sh`, `summary.py`, `dry.sh`, `secs.py`, `rels.py`, `sizes.py`.

## alch37, 2026-11-08
`alchemy_1027D0` field setups, the 18 gen2 refused. `build/alch37/gen2.py` now knows `_isAlikeExactlyMethod`/`_isAlikeDeepMethod`/`_isAlikeShallowMethod` (0x2A-0x2C), `_invarianceFunction` (0x30, written `(void*)name` for the class's static callback, as the unit already did), igMemoryRefMetaField's `_alignmentType` (0x44), an igObjectRefArrayMetaField kind (an object field with a store at 0x44, `_num`), the setters `func_0016DF50` (igUnsignedIntMetaField's set-default, `unsigned int`) and `func_00169EA0` (igShortMetaField's, `short`), and gp-relative `lwc1` defaults from `asm/data/*.s`; floats print in their shortest exact spelling. Members already existed in the headers; no header changed. igMaterialAttr's `_Meta` had its name by now, so it was generated too. Variants: 5 exact as generated; a local for every field (`local`) made 6 more exact (the inline `func_0015DB30(...)->_invarianceFunction = ...` form let the compiler hoist the callback address into a saved register before the call); one scoped local per field for every field (`scopelocal`) made the last 7 exact except igLightAttr. `tools/unguard_loop.sh` linked 17; igLightAttr's stays guarded on one relocation: its 0.6f default is the compiler's literal where the original loads `D_0046E6D0`, which `alchemy_1911B0`'s `func_001B8F40` also loads (row in `hard-functions.md`). Matched 6214 -> 6231 (igLightAttr one relocation short of 100%), executable byte-identical.

## ivt3, 2026-11-08
No bodies linked; two blockers, written up in `handoff/inline1.md`.
- **238790.** Only `instantiateVtable__10igDataPumpFv` is left. It compiles, but the original calls 0x109260 (named `__dt__20igRef<11igLightAttr>Fv` by names1) for `_destObj`, an `igRef<igObject>`; igVertexArray2 (1911B0) does the same for `_internalBuffer`. Two igRef<igObject> users reaching one copy, with no code folding in the original link, point to 0x109260 being `__dt__16igRef<8igObject>Fv`; 1027D0's C currently emits igRef<igLightAttr>'s copy there (after igLightStateAttr::instantiateVtable) and an igRef<igObject> copy earlier, which goes `.dead`.
- **1027D0.** igBlendFunctionAttr, igGeometryAttr1_5, igMaterialAttr and igTextureAttr compile; jmap names 0x10A6A0 `__dt__14igGeometryAttrFv` (first user in C) and 0x105460 `__dt__15igRef<7igImage>Fv` (first user igTextureCubeAttr, asm). With the bodies in C, the link fails on `func_00106D50`/`func_0010A3D0` in game_31DE60: mwccgap stops giving the template stubs their `func_` second symbol once the C has its own weak copies. The planned cleanup cannot be written in C (the mangled names hold `<`); those game calls are MWCC's array destroy/construct helpers for an `igRef<...>[2]` member array. Needs a `cc.py` alias that is always made, or a game-unit rewrite.

## ivt4, 2026-11-08
Two tool changes (the ivt3 and alch37 rulings) and 21 `instantiateVtable` bodies, byte-identical at every commit. Gates at the end: 47 better, 0 worse, 6300 -> 6347, 0 WARN/HIT. Scripts in `build/ivt4/`: ivt3's `conv.py`, `syms.py`, `mapcmp.py`, `b.sh`, `jmap.py`, `bdiff.py`, `rep.py`, plus `fscore.py REPORT NAME...` and `swap.py UNIT FUNC BODYFILE` (scratch tests).
- **Template stub aliases.** `dead_strip()` no longer renames a template stub to its mangled name; it defines the mangled name at the stub (the dropped weak copy's symbol, or a new one), so `func_00106D50`, `func_0010A3D0` and `func_00105460` link from game C.
- **Pooled literals.** `place_data` gives each placed `.lit4`/`.lit8` section a weak global named after its pool address and points its loads at it; `data_place.pool_literals()` keeps the first copy in link order and drops later ones after a byte check. Tested by putting `alchemy_1911B0`'s `func_001B8F40` in C as a scratch (pointer stores, not committed): both units' 0.6f reached `D_0046E6D0`, the image stayed byte-identical; without the `data_place` part the link stopped with "overlaps". That scratch also matched exactly; the function needs a typed struct (stores up to +0x88) to be written properly.
- **igLightAttr.** Its field setup already scored 100% and links: guard removed, `hard-functions.md` row removed.
- **1027D0:** igBlendFunctionAttr, igGeometryAttr1_5, igMaterialAttr, igTextureAttr. igGeometryAttr1_5's C emits `__dt__20igRef<11igVec3fList>Fv` (0x10A620) and `__dt__14igGeometryAttrFv` (0x10A6A0) in that order, so both `INCLUDE_ASM`s went. `__dt__15igRef<7igImage>Fv` (0x105460) is named and stays assembly.
- **1911B0:** igExternalImageEntry, igFileImagePng, igParticleArray, igPsx2Image, igPsx2ParticleArray, igPsx2VertexArray2. Copies from C, each right after its only user: `__dt__18igExternalDirEntryFv`, `__dt__11igFileImageFv`, `__dt__14igVertexArray2Fv`, `__dt__15igParticleArrayFv`.
- **1169E0:** igSymbolTable, igStringArrayMetaField, igResource, igRawRefArrayMetaField, igPluginHelper, igObjectRefArrayMetaField, igObjectDirEntry, igMemoryRefMetaField, igMemoryRefArrayMetaField, igMemoryPoolInfo, igMemoryFile. Copies from C: `__dt__10igDirEntryFv` 0x11FA10, `__dt__20igMemoryRefMetaFieldFv` 0x121960, `__dt__6igFileFv` 0x122840; `__dt__14igRefMetaFieldFv` 0x11AB90 is named and stays assembly (it sits well before its user).
- **0x109260 test.** Renaming it `__dt__16igRef<8igObject>Fv` alone breaks the image: 1027D0's C then keeps its igRef<igObject> copy where it first emits it, at 0x102A70 right after `arkRegister__33igVisualContextAttrDefaultManagerFv` (whose three calls match the original's, so the copy is emitted for something other than a call, probably the exception-action table of its `igObjectRef` local). The original has no copy there. Reverted; igDataPump and igVertexArray2 stay asm.

## cpatch1, 2026-11-08

Byte patches to the reconstructed compiler (owner approval 2026-11-08). `docs/compiler-id.md` "Patches (cpatch1)" has the locations and counts.
- **`ra_reserved` adopted.** `$ra` reserved in 2.3-991202's register setup, as 3.0 does. The build now uses `2.3-991202-ra_sd-k25`; matched functions 6,396 to 6,405, none lost, full build byte-identical. 19 functions that were not exact scored lower, none by more than 3.4 points. 25 `gate_known.txt` fingerprints moved and one entry passes now (`handoff/cpatch1-gate-proposals.txt`).
- **`ge_vreg` written, not adopted.** 2.3.3's general-register rule for `x >= y` (difference 9): 23 gained, 5 exact lost. The five spell `>=` where the game has `$at`; respelling each (`count > 3` for `count >= 4`, `array->count <= index` for `index >= array->count`) brings them back under the patch.
- **Difference 8 located, not patched.** The two slots between `mult`/`div` and `mfhi`/`mflo` come from a hazard rule 2.3.3 added, not from 2.4's `dividefix`.
- Scripts: `build/cpatch1/` (`pe.py`, `trace.sh` for GDB call traces, `cmp.sh` and `cmp2.sh` for compiler comparisons, `trial.sh` for scratch source trials, `report.sh`, `refingerprint.py`).

## alch52, 2026-11-08

alchemy_1027D0, bodies by size: 11 exact, all bare C (no guard). `igGeometrySetAttr::vfunc58` (draws through the render list, else each geometry attr's slot 0x58) made `func_00112170` and `func_001B5880` (igPsx2VisualContext 0x304) return `bool` (`andi 0xFF` on the result).
- **Exact:** `igVisualContext::vfuncB4` (empty), `func_00114520` (sets `igTextureFunctionAttr_k_mode`'s getMetaEnum to `func_0019CB40`, igPsx2MultiTextureExt's TEXTURE_FUNCTION_PSX2), `func_001141C0` (reads the registry flag "enableIgTextureAttrFastApply" into a `bool` local, passes it to `func_00114110`), `igGeometrySetAttr::vfunc6C` (calls `func_00112170(this, context)` when `_renderListState` is set and `_renderListHandle == -1`), `igTexGenMatrixAttr::vfunc60` (`func_001BCAC0(context, 0xE, &matrix)` then `m = matrix`), `igTextureMatrixAttr::vfunc60` (`context->vfunc334(_unitID + 2, matrix)`, `setM`, `_isProjective = func_001C4FA0(context, _unitID)`), getMetaEnum `func_001050A0` (igTextureCubeAttr::ApplyType) and `func_00109CE0` (igGeometrySetAttr::ATTR_FLAGS) in 1911B0's `static igMetaEnum*` pattern, and the lazy singletons `func_0010FB20` (`D_0046F2B8`, igAttrPool) and `func_00113160` (`D_0046F308`, igModelViewMatrixAttr) through `igRef::instantiate(func_001523F0())`.
- **Left, need a signature change (mangled-name rename and re-split):** `igGeometryAttr::vfunc84` (four arguments; calls slot 0x88 with `&first`, `&count` (both -1), the fourth argument and `false`), the igRef setters (`igTextureAttr` 0x88, `igTextureBindAttr` 0x7C, `igRenderListAttr` 0x78, `igLightAttr` 0x98: `_field = arg`), `igThread` 0x7C/0x84 (`igResult` return, `vfunc78()` a bool, then `_function`/`_arg = arg`).
- **Left, needs a type:** `igGeometryMaskAttr::vfunc60` reads slot 0x10C's result through a hidden return pointer: 0x10C returns a 4-byte class by value whose constructor zeroes it (igPsx2VisualContext 0x10C stores 0, then `_vMask`).
- Skipped: weak igRef destructor copies and template members at 0x116460-0x116960 and 0x10FC20/0x10FC50, `func_00114110` (pointer-to-member tables).
- Scripts: `build/alch52/` (`lsown.py`, `ts.sh`, `t/put.py`, `t/chk.py`, `t/targets.py`, adapted from alch45 to this unit).

## cpatch2, 2026-11-08
Two more byte patches to the reconstructed compiler, adopted; the build now uses `2.3-991202-ra_sd-k25-ge-hl`. `docs/compiler-id.md` "Patches" has the locations and counts. Matched functions 6,438 to 6,490, none lost, full build byte-identical after every step.
- **`ge_vreg` adopted** (difference 9), with the five respellings the ruling names: `func_00326CB0` `x > w - 1`, `func_0032E8A0` `array->count <= index`, `func_0034FF70` `count > 3`, `func_00393A00` `level > 9`, `func_003C18D0` `v > 3`. All five stay exact. 23 gained. The inline `UnkGridBoard_index` got the same `x > w - 1`: the game's copy inlined in `func_00326E30` has `slt at` too.
- **`hilo_nops` written and adopted** (difference 8). The opcode flags read under GDB show that 2.3.3 renumbered the HI/LO bits and turned 2.3's hazard rule round; swapping the two masks in 2.3's four tests gives 2.3.3's slots. 29 gained.
- **`ra_reserved` value 1 against 2:** every game unit compiles to the same bytes and the report is identical; the build keeps 2.
- **61 exact functions linked** (`tools/unguard_loop.sh` on 26 game units). `game_36EB00`'s two (`func_003722A0`, `func_00372D30`) stay guarded: unguarding either one makes the link fail with "small-data section exceeds 64KB", which `tools/cc.py` notes usually follows an undefined reference to an inline function's out-of-line copy. Not looked into further.
- 102 `gate_known.txt` fingerprints moved and none passes now (`handoff/cpatch2-gate-proposals.txt`, reasons kept); with them applied, equiv, behav and defuse pass. Whether each finding is still the one its reason describes was not checked entry by entry.
- Scripts: `build/cpatch2/` (`dumptab.sh` dumps compiler memory under GDB, `optab.py` lists the opcode table, `cmp.sh` compares compiler builds on one file, `objcmp.sh` compares two builds over every game unit, `rav1.py`, `dry.sh`, `unguard_all.sh`, `basegates.sh`, `findiff.py`, `refingerprint.py`).

## alch54, 2026-11-08
alchemy_1027D0, slot signatures: 7 exact, all bare C. Headers changed (with the overrides' mangled names in `config/symbol_addrs.txt` and a re-split):
- `igGeometryAttr` and `igGeometryAttr1_5` 0x84/0x88: `bool vfunc84(void*, igVec3f*, igVec3f*, void*)`, `bool vfunc88(void*, igVec3f*, igVec3f*, int* first, int* count, void*, bool)` (0x88 is a ray test over the prims, one `func_001D5100` call per triangle, and returns a `bool` local). `0x111030` renamed to `vfunc88__17igGeometryAttr1_5FPvP7igVec3fP7igVec3fPiPiPvb`. The first and last pointers' types are still unknown (`void*`).
- igRef setters `_field = arg`: igTextureAttr 0x88, igRenderListAttr 0x78, igLightAttr 0x98 (`igVisualContext*`), igTextureBindAttr 0x7C (`igTextureAttr*`).
- igThread (and igPsx2Thread's redeclarations): 0x78 `bool`, 0x7C/0x84 `igResult f(void*)`. The bodies need `if (!vfunc78()) { _field = arg; return D_0042B270; } return D_0042B278;`: the early-failure form inverts the branch. The unit now includes `igThread.h`.
- **Exact:** `igGeometryAttr::vfunc84`, the four setters, `igThread::vfunc7C`/`vfunc84`. Gates: 7 better, 0 worse, 0 WARN/HIT.
- **Tried, reverted:** `_cubeImage` as `igRef<igImage>[6]` for `func_00114410`: the inlined `operator=` reloads `_ptr` after the test, the target tests one load twice (row in `hard-functions.md`).
- Scripts: `build/alch54/` (alch52's set, plus `sig.py` header edits, `ren.py` symbol and INCLUDE_ASM renames).

## cbase24, 2026-11-08
Experiment: 2.4-001213 as the base for the game's compiler. Not adopted; the build and `config/` are unchanged. `docs/compiler-id.md` "2.4 base (cbase24)" has the table.
- Every game unit built on 2.4 + `ra_sd`, with and without `ra_reserved` and the pragmas gcevid1 named (`conditional_move off`, `fast_fptosi on`, `inline_bottom_up on`, `opt_unroll_count 8`, given through `-prefix`). Best: 1,228 exact of 2,219 written game functions against the build's 1,517; 45 gained, 334 lost. Loop functions: 18 exact on both (11 gained, 11 lost). No 2.4 build links byte-identical.
- **`ra_reserved` ported to 2.4** (`tools/mwcc_patch`, cave at `0x505360`, table at `0x5629b8`): 3 gained, none lost on 2.4. `ge_vreg` and `hilo_nops` aren't needed on 2.4.
- The main blocker is 2.4's scheduler: 234 of the lost functions differ only in order inside blocks (2.4 moves the chain feeding a delay slot or a call argument ahead of stores and saves), 101 of them with another delay-slot fill. 37 more differ in block order.
- 2.4's gains are mostly known differences 1, 4, 5 and 21. 4, 5 and 21 are `nop` slot rules; whether they come down to opcode flags, as `hilo_nops` did, is the next check, on 2.3.
- Scripts: `build/cbase24/` (`try.sh`, `cmp.py`, `tally.py`, `schedkind.py`, `cc1.sh`; `pe.py`, `find.py`, `peek.py`, `relocs.py` copied from cpatch1 with the path changed).

## game28, 2026-11-08
Game units `game_2A7270`..`game_31DE60` under `2.3-991202-ra_sd-k25-ge-hl`, from `tools/struct_diag.py`'s near-miss map.
- **Exact:** `func_002C3390` (the colour as a union's `u32` word, as game_2CB350; the 4-byte class by value gave a 0x30 frame), `func_002F67F0` (`u8 b = op[1]; u8 a = op[0];` as `func_002F6790`).
- **Rows closed:** cpatch2's 14 gains in these units (`func_002BCBB0`, `func_002BCD30`, `func_002C32F0`, `func_002CF1B0`, `func_002CF360`, `func_002D8550`, `func_002DE600`, `func_002DE720`, `func_002DEC90`, `func_002E4530`, `func_002F59A0`, `func_002FAD90`, `func_0030A0A0`, `func_0030A170`) moved to `hard-functions-done.md`.
- **Tried, left:** `func_002E0A80` (strict compare between two variables still `$v0`; the game `bnez $at`), `func_0030F5A0`/`func_0030F600` (one `addu` operand order, the `mflo` `nop` gone), `func_002CE980` (73 against 72 words; `on` and the `func_0032D660` prototype), `func_002F6B20` (one argument load order). Rows updated.
- Scripts: `build/game28/` (`fdiff.py` and `q.py` from game27, `rows.py` row mover, `exact.py`, `guarded.py`).

## game29, 2026-11-08
Game units `game_32*`..`game_3D*` after cpatch2 (`2.3-991202-ra_sd-k25-ge-hl`). `tools/struct_diag.py` near-miss map: `build/game29/diag/` (local). Every exact function of these units was already out of its guard except `func_003722A0` and `func_00372D30`.
- **Exact and linked:** `func_00354F90` (`s32 value = (s8)D_004934D0.values[1];` before the store, the accepted `func_00353BD0` form; the game's `lb`).
- **Rows closed (moved to `hard-functions-done.md`):** 12 that cpatch2 made exact (known differences 8 and 9: `func_00378140`, `func_0033EB10`, `func_003D69D0`, `func_003427C0`/`func_00342890`, `func_00344110`, `func_003D4D00`/`func_003D37F0`, `func_003C1330` family, `func_003C2B40`, `func_003C2C10` family, `func_003C3410`, `func_00351C50`, `func_00357D80`), and 8 stale rows of functions already exact and linked (`func_00340C60` family x2, `func_003D4F70`, `func_003D8720`, `func_0032E6F0`, `func_0032E8A0`, `func_003260A0`, `func_00326970`).
- **`func_003722A0`, `func_00372D30`:** exact, but they inline `func_00370A90`, whose own out-of-line copy is not exact (known difference 10, switch default after the cases). Out of the guard they leave no inline definition, so the call is undefined and the link reports "small-data section exceeds 64KB". They wait for `func_00370A90`.
- **Tried, reverted** (rows updated): `func_00326C60` (board local, index local), `func_003252B0` (struct copy, `igVec4f` temporary, member stores), `func_00378090` (default arguments), `func_0037AEF0` (`code[pos++]` inside the store, `s32 op`).
- **Candidates for known differences:** (a) the game materialises `-1.0f` (`$f13`) before `0.0f` (`$f12`) and copies `$f15` before `$f14` at every `func_00377E30(..., 0.0f, -1.0f, 0.0f, -1.0f)` call (`func_00378090`, `func_002D4DB0`, `func_002DB0F0`, `func_002D2730`); (b) `cells[x + z * w]` with `u16` index loads: the game adds base first (`addu v1, cells, idx`), 2.3 index first (`func_00326C60`, `func_0037EDB0`), while `func_0036A610` with `s32` parameters is exact base-first.
- Scripts: `build/game29/` (`fdiff.py` from game25, `dry.sh` unguard dry runs, `openrows.py` rows of exact functions, `guarded.py`, `rows.py`/`closerows.py`/`close2.py`/`close3.py` doc edits).

## alch58, 2026-11-08

- **Exact (21, `alchemy_1911B0`):** igVisualContext `vfunc238`/`vfunc23C`/`vfunc240`; igPsx2MultiTextureExt `vfunc74`; module functions of igPsx2VisualContext taking it as a typed first parameter (provisional ruling): `func_001B2B80`, `func_001B5990`, `func_001B5A50`, `func_001B5B10`, `func_001B6AF0`, `func_001BD440`, `func_001BDB80`, `func_001BDFA0` (returns `bool` from `func_0023F310`), `func_001BE0D0`, `func_001BE130`, `func_001BE160`; pixel converters `func_001B8690`, `func_001B86F0`, `func_001B88B0`, `func_001B8960`, `func_001B8A30`, `func_001B8A90` as `extern "C"` `(dst, src, count)` functions.
- **Lever, converters:** right shifts of a promoted `unsigned char`/`unsigned short` come out `sra`; the target has `srl`. An `unsigned int` pixel local or a `u` mask (`(src[0] & 0xF8u) >> 3`) gives `srl`. That was a second build of five converters, a typed-literal fix, not a new form.
- **Missed after one attempt, back to `INCLUDE_ASM` (no rows):** `func_001B8900`, `func_001B8460`, `func_001B8840` (register numbering in the loops, 12-15 lines); `vfuncAC__11igPsx2ImageFv` (two early `return 1` give a different layout; the target sets `v0 = 1` in the first branch's delay slot and `v0 = 0` only on the fall-through, so try one `int result = 1;` with `else result = 0;`); `func_001BD2E0` (3 lines: `128.0f * _alphaVal` loads into swapped `$f0`/`$f1`; try `_alphaVal * 128.0f`).
- **Skipped:** `vfunc54__32igVisualContextCapabilityManagerFv` needs igVisualContext slot 0x8C to return `int` (now `void`, pure); `func_001BABC0` needs a type for `_currentMaterial` (0x540, `void*`, first word compared and stored).
- Gates: `build OK, gates 4/4 passed, 0 WARN/HIT, 21 better, 0 worse; matched functions 6560 -> 6581`. Scripts: `build/alch58/` (`lsown.py`, `ts.sh`, `t/` from alch50 repointed, plus `t/unput.py` to put `INCLUDE_ASM` back for a blocks file).

## alch59, 2026-11-08
PS2 layer (`alchemy_23DC20` to `alchemy_261EF0`), 27-40 instruction bodies.
- Exact: `func_00258290` (declare `slot`, `next`, `o`, `i` in that order for the game's registers),
  `func_00261F30` (`if (old > 2)`: `>= 3` gives `slti v1` where the game has `slti at`; a 48-byte
  `Ps2ThreadParam` copy gives the `lq`/`sq` loop), `func_0025BF70` (`Ps2Thread` gains `_2C`, `_48`),
  `func_0025AF60` (`d = (unsigned int)(now - D_0047D5B0)` into an `s64`).
- Behind `NON_MATCHING` with rows: `func_0024E660`, `func_0024E480`, `func_002462E0` (they differ
  only in `$gp` access to `D_0046EA90`..`98`: the layer's `.sdata` block needs a placement decision),
  `func_00244DA0` 97.9 (parameter registers), `func_0025BED0` 86.9, `func_00252510` 99.0 (registers
  in one branch).
- Skipped: `func_0024D430` (`$gp`), `func_00241EB0` (switch table in assembly data),
  `func_0023FC10` (VU0 macro code, likely hand-written).

## cpatch3, 2026-11-08
Looked for byte patches for known differences 1, 4, 5 and 21 on the build's compiler. None was found, and nothing changed in the build, `config/` or `tools/mwcc_patch/patch.py`. `docs/compiler-id.md` "Differences 1, 4, 5 and 21" has the details.
- `optab.py`'s name lookup is fixed: the mnemonic pointer is 26 bytes before the flag word. 2.3 and 2.3.3 flag words differ only in the HI/LO bits and `sqrt.s`. Over whole entries, `mtc1`'s registration dword also differs (`0x89000000` against `0x89004000`); a trial patch of that immediate changed no output.
- Differences 5 and most of 21 are 2.3.3's `dividefix` pass (`0x4A8E60`/`0x4A8D50`), and difference 4 is its `padloop` pass (`0x4A8FC0`/`0x4A8EA0`). 2.3 has neither: its pass sequence has no call for them and its pragma table no such names. With both pragmas off, 2.3.3 gives 2.3's code on the test file except for one scheduler choice (`$ra` restore against `mtc1`/`mul.s`). Porting both is about 0x270 bytes of new code against 0x4E bytes of free cave space, so it is not a byte patch. Tried as an experiment (`tools/mwcc_patch/port_passes.py`: both routines copied from the user's 2.3.3 into a new section, retargeted to 2.3's twins): dividefix gains 7, dividefix + padloop 11 (6,554 to 6,565 exact), none lost, full build byte-identical. Not adopted; the owner decides.
- Difference 1 is the front end applying the integer promotions to narrow compare operands in 2.3.3; the site wasn't found.
- Not every function `struct_diag` puts under difference 4 is short-loop padding: `func_0035E540`'s `nop` in a 30-instruction loop is given by neither 2.3.3 nor 2.4. `func_0036E010`'s `nop` after `mtc1` (difference 21) is given by 2.4 and not by 2.3.3.
- Scripts: `build/cpatch3/` (`optab.py` fixed; `ent.py`, `entdiff.py`, `entdiff2.py` compare whole opcode entries; `flaguse.py`, `fielduse.py` list opcode-table reads; `dref.py`, `pragmas.py` read pragma tables; `xdis.py` disassembles from an exact address; `c3.sh` compiles a test file with several builds; `unit.sh` compiles a game unit with any build and puts one function beside the original; `mk.sh` builds a patched compiler and runs it once; `known.py`, `subset.py` tally `struct_diag` output; `try.sh` from cbase24 with the lane path; `alllost.py` lists exact functions lost over every unit; `port_df.py`, the first dividefix-only version of `port.py`, which became `tools/mwcc_patch/port_passes.py`).

## alch62, 2026-11-08

- **Exact (7, `alchemy_1DDC30`):** igTransformSequence1_5 `vfunc5C`, `vfunc64`, `vfuncCC`, `vfuncD0`; igTransformSequence `vfuncCC`, `vfuncD0`, `vfunc60`. The first six are one-line forwards once igTransformSource's slots 0x5C-0x68 were typed from the module functions that fill them in the base vtable (`func_001FDE50`, `func_001FDF20`, `func_001FDDE0`, `func_001FDEA0`): `bool vfunc5C(igQuaternionf* q, long time)`, `vfunc60(q, time, int* extra, int extra2)`, `vfunc64(q, igVec3f* t, time)`, `vfunc68(q, t, time, int* extra, int extra2)`. igTransformSequence's `vfunc60` is `func_001FDF20`'s body as a member (raw `float m[4][4]` temporary, as ruled).
- **Signature change from evidence:** slot 0x58's `extra` is `int*` (was `int`): 1_5's 0x5C passes `this + 0x28` (`&_lastTime`) in `a3` to 0x60, which hands it on to 0x58 unchanged. Renamed in `symbol_addrs.txt` (`...flii` to `...flPii` for both 0x58 bodies, plus the eleven slot names); both 0x58 bodies and `func_001FDF20`/`func_001FDEA0` stay exact.
- **Skipped, signature unknown:** `vfunc64__19igVertexArrayHelperFv` (five arguments reordered into `func_001A7020`, alchemy_1911B0), `0x213800` (tail call through `D_00473CB0->_data[node->_18]`, owner unknown).
- No misses. Scripts: `build/alch62/` (alch55's tools repointed, `ren.py` for the renames, `b1.txt`/`b2.txt` the bodies).

## alch65, 2026-11-08
Write-by-size in `alchemy_1911B0` (chain alch19): 21 exact, no `NON_MATCHING` added. 6642 -> 6663.
- Exact: igVisualContext pool getters `func_001AEDA0`..`func_001AEDF0` (typed `igVisualContext*` parameter), `func_001AED90` (empty), `func_001ADEF0`, `func_001C86C0`, `func_001C5090`, `func_001C1050`, `func_001C2A60`, `func_001B6E70`, `igPsx2Image::vfuncAC`, `igPsx2MultiTextureExt::vfunc70`, `igExternalImageEntry::vfunc28`, `igPsx2VertexStream::vfunc38`, igVertexArray2Helper 0x70/0x7C/0x88/0x94.
- Levers: igPsx2Image 0xAC is a `bool result = true` local set false in the last `else` (the `daddiu` 1 before the compare); a dynamic cast through `func_00160B00` written as `if (data && cast) list = data; else list = NULL;` (the ternary inverts the branch); `long value = sequence;` before the field reads in `func_001B6E70` (the target sign-extends first).
- Signatures from evidence: igImage/igPsx2Image/igFileImagePng 0xAC `bool` (igFileImagePng stays exact); igVisualContext/igPsx2VisualContext 0x244 `(int unitID, int function)` (`func_001C4FB0` reads two); igVertexArray2Helper 0x70/0x7C/0x88/0x94 `igVec3f* (int index)` (renamed `...Fi` in `symbol_addrs.txt`); igPsx2VisualContext `int _unknown610` (was `_pad610[8]`).
- Miss, back to `INCLUDE_ASM`: `func_001BD2E0` (a `float` local changes nothing; `$f0`/`$f1` still swapped).
- Scripts: `build/alch65/` (alch61's `lsown.py`, `ts.sh`, `t/` with the lane path; `ren4.py` renames the four helper slots; blocks `b1.c`..`b7.c`).

## alch61, 2026-11-08
Write-by-size in `alchemy_1911B0` (chain alch19): 14 exact, no `NON_MATCHING` added.
- Exact: `func_001BE280`, `func_001BABC0`, `func_001BAE20` (igPsx2VisualContext setters; `_currentMaterial` read as `igPsx2Material*`), igPsx2ParticleArray 0x58 and 0x2C, igVisualContextCapabilityManager 0x54, igTrackedElementMetaField 0x28 and 0x54, igVisualContext 0x114 and 0x404, igPsx2VertexArray1_1 0x78 and 0x7C, igPrimLengthArray 0x54, igPsx2PointSpriteExt 0x74.
- Signatures from evidence (headers and `symbol_addrs.txt`): igVisualContext/igPsx2VisualContext 0x8C `int` (0x54 returns it), 0x114 `(int, unsigned short, unsigned short)`, 0x404 `int`; igVertexArray/igPsx2VertexArray1_1 0x78 `(int, const igVec3f*)`, 0x7C `(int, igVec3f*)`; igPrimLengthArray 0x54 `unsigned int (unsigned int, unsigned int)`.
- Misses, back to `INCLUDE_ASM`: `vfuncAC__11igPsx2ImageFv` (`daddiu` for the 1; an `unsigned char` local adds `andi 0xFF` with an `int` return), `func_001BD2E0` (`$f0`/`$f1` swapped in either operand order). Next tries are in `handoff/alch19.md`.
- Scripts: `build/alch61/` (`lsown.py`, `ts.sh`, `t/` from alch58 with the lane path; `b1.c`..`b4.c` blocks).

## alch60, 2026-11-08
PS2 layer (`alchemy_23DC20` to `alchemy_261EF0`): small-data threshold.
- `-sdatathreshold 1` for the six units. The layer reaches only 1-byte variables through `$gp` (`lb`/`lbu`/`sb` on `0x46E7B0`, `0x46E7B4`, `0x46EA8C`-`0x46EA98`) plus literals it only loads (`lwc1` on `0x46E6B4`..`0x46E6D4`, `ld` on `0x46E680`/`688`); its shorts at `0x47A490`-`0x47A4A0`, ints, pointers, floats and `s64`s go through `lui`. 2 shrinks the text by 0x20 (the shorts move to `$gp`), 8 also moves every int extern; 1 is byte-identical with no function lost.
- Linked exact: `func_0024E480`, `func_002462E0` (alch59's C), `func_0024E660` (`D_0047C5A0++` and `D_0046EA94 = 0` before the `D_0047CA58` and `D_003F92E0` stores). 6588 -> 6591.
- Scripts: `build/alch60/` (`gprel.sh` lists `$gp` relocations in the six objects, `secs.sh` their data sections, `shift.py` the first map symbol linked off its name address, `fscore.py` scores named functions).

## alch66, 2026-11-08
`alchemy_1C9820` (chain alch12), new bodies by size.
- Exact and linked (9): the six math lists' `arkRegisterFields` (`igMatrix44fList`, `igQuaternionfList`, `igVec4ucList`, `igVec4fList`, `igVec3fList`, `igVec2fList`) in igIntList's form, with `<Class>_k_data` storage at `0x4726B8`/`6C8`/`6D8`/`6E8`/`708`/`718` (new symbol names); `func_001DA290` (rows 0-2 scaled by a vector) and `func_001DA360` (columns 0-2); `func_001D4A70` (box contains box: `if (intersects) { ...return 2; return 1; } return 0;`). 6642 -> 6651.
- Back to `INCLUDE_ASM`: `func_001DBE00` (quaternion to matrix, 24 words: the `zz` product scheduled first), `func_001D4B70` (box contains sphere: the target does all six subtractions, then the squares, before the compares), `func_001D4C60` (box contains ray: only `s1`/`s2` swapped in both the typed and callback forms).
- A symbol change re-splits on the next ninja: a function that was C at that moment stays in `asm/matchings` after it goes back to `INCLUDE_ASM`. Run `python configure.py --split` after such a try.
- Scripts: `build/alch66/` (alch48's `try1.sh`, `inc2.py`, `insdecl.py`, `lsown.py`, `t/` with the lane path; `gen1.py` writes the list blocks; `b1.c`..`b3c.c` blocks).

## alch67, 2026-11-08
PS2 layer (`alchemy_23DC20` to `alchemy_261EF0`): 9 exact and linked, no `NON_MATCHING` added. 6642 -> 6651.
- Exact: `func_0024E610` (`D_0046EA94 != 1` guard, the `$gp` byte), and eight `Ps2Attr` vertex-attribute accessors in `alchemy_251940`: `func_002532B0`/`func_002536A0` (UV set/get), `func_00252F40`/`func_00253320` (three `vec3` slots), `func_00253000`/`func_002533E0` (colours, `* 255.0f`/`* 128.0f` and `* (1.0f / 255.0f)`/`* (1.0f / 128.0f)`), `func_00253140`/`func_00253530` (weights, `* 0.5f`/`* 2.0f`, one or two floats by `_18`).
- Lever for the accessors: `char* p = a->_10 + 12;` then `int row = i / a->_24; int col = i % a->_24;` as locals (order picks `mflo`/`mfhi` first) and one `p += ...;` per term; a single expression folds the `+ 12` to the end, and without the locals the `mult` operands swap. Copies are `switch (count)` with falling-through cases 3, 2, 1.
- Miss, back to `INCLUDE_ASM`: `func_0024D430` 95.3 (details in `handoff/ps2layer.md`); its `NON_MATCHING` C drew an `equiv_check` WARN on the `0x1000E010` read, so it was dropped.
- Scripts: `build/alch67/` (alch59's `unw.py`, `put.py`, `chk.sh`, `dis.sh`, `score.py` and alch60's `gprel.sh` with the lane path; `b1.c`..`b6.c` blocks).

## alch68, 2026-11-08
`alchemy_1169E0`. 23 exact, all written bare (no `NON_MATCHING`); gates: build OK, 4/4, 0 WARN/HIT, 6662 -> 6685.
- Slot signatures from the bodies, renamed in headers, `symbol_addrs.txt` and the unit: igThread/igPsx2Thread 0x5C `igResult (unsigned long long usec)` (`FUx`); igProgramFile/igElfFile 0x6C `igResult (const char* name, char* buffer, int bufferSize)` (`FPCcPci`); igMemoryPool 0x144 and its Alias/Arena/Malloc/Stack overrides `void (unsigned int, int, int, const char* fileName)` (`FUiiiPCc`; the first argument is clamped to 8 with `sltiu` in `func_0014F7D0`); igCallStackTable 0x54 `int ()`, 0x5C `unsigned int* (int index)` (`Fi`), 0x74 `void (int hashCapacity)` (`Fi`).
- Exact: igPsx2Thread 0x5C (`func_00260F10((int)(usec / 1000000))` behind the `$gp` byte `D_0046E9C8`), igProgramFile 0x6C, igStackMemoryPool 0x144 (tail call, the size argument is `unsigned long long`: `dsll32`/`dsrl32`).
- Exact: the 16 lazy enum-meta getters (`func_00118D20` .. `func_00134EA0`): `if (!S) S = func_0015BF90(name, names, values, count); return S;` with the strings and tables declared `extern "C"` from the asm (`build/alch68/genenum.py` writes them).
- Exact: igCallStackTable helpers `func_00137620`/`func_00137630` (set `_capacity`/`_hashCapacity`, owner as a typed first parameter), `func_00137640` (needs `int capacity` loaded first), 0x54 (pointer walk; `data++, i++` in that order).
- Left: igCallStackTable 0x5C (nested `index >= 0 && index < count` forms give `slt v0` and an extra branch; the original has `slt at`/`beqz`); back to `INCLUDE_ASM`.

## alch70, 2026-11-08
- Exact and linked (1): `func_001D80B0` (one-matrix point transform: per point, the matrix its index byte names; results into `rx`/`ry`/`rz` locals, then the three stores; the weights argument is not read). 6701 -> 6702.
- Arguments read, declarations and pointer types updated: `func_001D7F90` (blended twin: `src, count, weights, indices, influences, matrices, dst, dstStride`), `func_001D81A0` (blend of 3-float points: `base, targets, weights, count, targetCount, dst, dstStride`), and the pointers `D_00472738`, `D_00472740`, `D_00472748`.
- Back to `INCLUDE_ASM` (details in `handoff/alch12.md`): `func_001D81A0` (FP registers only), `func_001D41C0` (box corners: `f1`/`f2` swapped for y/z in each `set`; an `igVec3f(float, float, float)` constructor gives the same), `func_001D73B0` (sphere contains ray: `s1`/`s2` swapped as in `0x1D4C60`, typed or with both parameters downcast), `func_001D7F90` (scheduling and registers; the `0.0001f` literal does reference `D_0046E6A8`).
- Not tried: `sqrt.s` users (`0x1D7510`, `0x1D7830`, `0x1DA910`, `0x1DC2B0`, `0x1D70A0`; nothing in `include/` declares `sqrtf`), the sign-bit bitfield `fabs` pattern (`0x1D62A0`, `0x1DB2E0`), the jump-table switch `0x1D4290`, `0x1DB640` (4x4 determinant).
- Scripts: `build/alch70/` (alch66's `try1.sh`, `inc2.py`, `insdecl.py`, `lsown.py`, `t/` with the lane path; `b1.c`..`b4.c` blocks).

## alch69, 2026-11-08
`alchemy_1911B0`: 16 exact and linked, no `NON_MATCHING` added. 6701 -> 6717.
- Exact: igVertexArray2Helper slots 0x68/0x6C, 0x74/0x78, 0x80/0x84, 0x8C/0x90 (set and copy out an `igVec3fList` element of vertex data kinds 1, 3, 7, 8), 0xB8/0xBC/0xC0 (`igVec2fList` of kind 4, with the unit as `func_001A8930`'s third argument), 0xC4/0xC8 (`igFloatList` of kind 9), 0xCC/0xD0 (`igVec2fList` of kind 9), 0xA0 (kind 2 colour from an `igUnsignedIntList` or `igVec4ucList`, else 0). Signatures changed in `igVertexArray2Helper.h`, `symbol_addrs.txt` and the `INCLUDE_ASM` names (`build/alch69/ren5.py`).
- Levers: the setters check `list->_count != 0 && index >= 0 && index < list->_count` and copy per component (`dst->x = value->x;`); 0xA0 compares `igUnsignedIntList::_Meta == data->getMeta()` with the meta first (it is loaded into `$s0` before the virtual call). The alch65 dynamic-cast form (`if (data && func_00160B00(...)) list = ...; else list = NULL;`) holds for all of them.
- Miss, back to `INCLUDE_ASM`: igPsx2VertexArray1_1 0xD4 (`0x1A8090`, now named `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`): `x`/`y` locals then `0.5f * x` give 13 of 14 lines off; the target loads `_vdata` first, both components, then the constant, and multiplies `x * 0.5f`. `func_001BD2E0` got its `hard-functions.md` row.
- Scripts: `build/alch69/` (alch65's `lsown.py`, `ts.sh`, `t/` with the lane path; `gen1.py` writes `b1.c`; `ren5.py`, `ren6.py`, `addrow.py`, `docs69.py`).

## alch71, 2026-11-08
PS2 layer (`alchemy_23DC20` to `alchemy_261EF0`): 1 exact and linked, no `NON_MATCHING` added. 6701 -> 6702.
- Exact: `func_0025BBC0`, the alarm enqueue (`D_0047D570++`, pool refill through `func_00258E80(9, &D_0047D520)`, pop the free node under `DIntr`/`EIntr`, stamp it with `func_00246390()`, append to the `D_0047D518`/`D_0047D510` queue), with a `Ps2Alarm { _00; Ps2Alarm* _04; s64 _08; callback _10; int _14; }`.
- `func_0024D430`: a `volatile unsigned short*` local for D_STAT changes nothing (still `lui a0; ori; lhu 0(a0)` in the then-branch); back to `INCLUDE_ASM`.
- `func_002621D0` (watchdog thread) is exact only with the four globals it shares with other threads (`D_003FCC40`, `D_0047EC40`, `D_0047EC48`, `D_0047EC50`) declared `volatile`; plain `int` gives 86.4 (the game re-reads `D_0047EC48` for the `printf` argument and keeps the loads and stores in source order). Held back for a ruling; C in `build/alch71/b4.c`.
- Misses, back to `INCLUDE_ASM`: `func_00251FD0` 97.0 and `func_00260FB0` 96.4 (register swap of counter and offset, plus the known extra `nop` after a load at a block end), `func_00252090` 91.2 (constant hoisting matched with `for (i = start; ...)` and a `result` with `break`; registers and the bit-10 scheduling left), `func_00261A50` 94.4 (stack slots of the two `Ps2SemaParam` copies swapped and `&D_0047DC00` loaded once instead of twice).
- Scripts: `build/alch71/` (alch67's `unw.py`, `put.py`, `chk.sh`, `dis.sh`, `score.py`, `gprel.sh` with the lane path; `cmp.py` side-by-side of game asm against `build/alch71/d.txt`; `b1.c`..`b6.c` blocks).

## alch72, 2026-11-08
- 26 exact (score 6724 -> 6750), all linked; gates 4/4, 0 WARN/HIT.
- igTimer slot signatures from igLongTimer's bodies: 0x58 `long` (0x54 passes its result straight to `__moddi3`; `int` adds `dsll32`/`dsra32`), 0x54/0x5C/0x80 `double`, 0x78 `(double seconds)`; igPsx2LongTimer's redeclarations follow. igLongTimer 0x54/0x5C/0x80: `long ticks = vfuncNN(); return (double)(ticks / 1000000000) + (double)(ticks % 1000000000) / 1000000000;` (the compiler emits the `%` half first). 0x78: `vfunc7C(1000000000 * seconds);`. 0x60/0x64/0x68/0x6C/0x74 plain field code in source order.
- `igContext::vfunc54` written as the ruled empty `bool` body.
- igArkCore: fields 0x40, 0x394, 0x398 added as `void*` (types unknown); getters `func_001691E0`, `func_00135570`, `func_00135580`.
- igLocationTable helpers `func_0014D260`/`func_0014D270` (set `_capacity`/`_hashCapacity`) and `func_0014D3E0` (`_capacity != 0`), owner as a typed first parameter like igCallStackTable's.
- Module functions: `func_00158180` (qsort comparator, `strcmp(*a, *b)`), `func_0016B5B0` (`strcasecmp`, declared `extern "C"` in the unit), `func_00152B70`/`func_0014DFB0` (setters of `D_003F02B8` (int mask) and `D_00470A68`), `func_00185E70`/`func_00185EB0` (`D_003F06A0`, -1 read as 0), `func_00186A60` (2-bit field array), `func_00188EC0`, `func_00189550` (`iSignalSema`), `func_00189590`.

## alch74, 2026-11-08
- Exact: `func_002621D0` (the watchdog, alch71's C with the four thread-shared globals `volatile`, ruled), `func_0023F1C0` (`switch (mode)` with cases 0, 1/2, 3), `func_0023FCC0` (`switch` with every case ending in `break`; a `return p` in case 1 also fills the next case's delay slot), `func_002613E0` (`do`/`while` over the name/value table; `int pos = 0;` declared before `int result = -1;`), `func_00241B60` (`size == 0 ? 12 : size * 3`; `size ? ... : ...` flips the branches), `func_002614B0`.
- Misses, back to `INCLUDE_ASM` (forms in `handoff/ps2layer.md`): `func_00261A50` 99.9, `func_00240E00` 97.6, `func_00251EF0` 94.8, `func_00251FD0` 96.4, `func_00260FB0` 95.8, `func_0024A260` 90.9.
- Skipped: `func_00245F70` (an `mfc0 $12` interrupt-status read, hand-written in the original), `func_00259480` (jump table `jtbl_0043B560` in assembly data), `func_0024CF30` (GS packet template: a halfword store into a word that is then copied; needs a union, not tried).
- Scripts: `build/alch74/` (alch71's `put.py`, `chk.sh`, `cmp.py`, `dis.sh`, `score.py`, `unw.py`, `wrap.py` with the lane path; alch71's `b2.c`, `b3.c`, `b4.c`, `b6.c`).

## alch129, 2026-11-08
alchemy_1911B0: 7 new exact, all linked (`func_00199980`, `func_001A4720`, `vfuncB4__16igVertexArray1_1Fv`, `vfuncF0__16igVertexArray1_1Fv`, `func_001A8A10`, `func_001AFDC0`, `func_001B3D90`); `func_001A40D0` (12) and `func_001A5B90` (5) guarded. `tools/unguard_loop.sh`: 7 taken out of the guard, OK byte-identical. GATES alch129: build OK, gates 4/4 passed, 0 WARN/HIT, 9 better (7 now 100%), 0 worse, 0 new; matched functions 7194 -> 7201.
- Header (igVertexArray1_1.h, tagged alch129): `vfuncF0` returns `int` (the bytes it allocated); the mangled name is unchanged.
- `func_00199980` (igPsx2VideoMode clear, returns the pointer): exact with `_14` stored first, then `_00`, `_01`, `_0C`, `_10` (in field order `_14` lands last).
- `func_001A4720` (a 0x7C-byte particle record cleared, 1.0f at 0x74/0x78): new unit struct `igPsx2Particle`; exact first try.
- `vfuncB4` (last blend weight = max(0, 1 - the others)): exact with `unsigned int count = (unsigned char)(...)` (an `unsigned char` local re-masks), the inner loop `for (unsigned int w = 0; w + 1 < count; w++)`.
- `vfuncF0`: exact only with `void*& buffer = _vdata[15]; buffer = _memPool->vfuncC4(bytes);` (the game takes the slot's address before the call; a plain `_vdata[15] = ...` gives 40), `unsigned char words` (re-masked in the game) and `int size = 0` after it. Same reference-local style as `vfuncE8`'s `void**& vdata`.
- `func_001A8A10` (vertex data of the array's `_objList` that `func_001ADF00` accepts, appended to an `igRef<igObjectList>&`): the kind test as an `if`/`else` setting `data` (the `&&` ternary gives `bnez`, the nested ternary `movz`).
- `func_001AFDC0` (first igVisualContext in `D_00471DC8`, declared `igObjectList*`) and `func_001B3D90` (CLUT copy, `switch (mode)`, 256-entry swizzle `src[(i & 0xE7) | (((i >> 1) & 0x8) | ((i & 0x8) << 1))]`): exact first try.
- `func_001A5B90` (5) and `func_001A40D0` (12): rows in hard-functions.md. `func_001A5B90` copies the update table with a struct assignment of the extern `D_003F30A0` (a construct for a ruling). `func_001B6840` (25) not kept: equiv_check WARNs on the folded `+ 11`.
- Blocks in `build/alch129/` (`e3` the seven, `e6` 40D0, `e9`/`e11` 5B90/6840).

## alch127, 2026-11-08
alchemy_1911B0: 6 new exact, all linked (`func_001B01B0`, `func_001B37A0`, `func_001A3A70`, `func_001A3B40`, `vfunc5C__14igVertexArray2Fi`, `func_001AC0D0`). GATES alch127: build OK, gates 4/4 passed, 0 WARN/HIT, 6 better (6 now 100%), 0 worse, 0 new; matched functions 7150 -> 7156. `tools/unguard_loop.sh`: 6 taken out of the guard over two runs, OK byte-identical.
- Retype (`config/symbol_addrs.txt`, igVertexArray2.h, `configure.py --split`): `vfunc5C__14igVertexArray2Fv` -> `Fi` (`int vfunc5C(int index)`: the count of data set `index` of kind 1 when it is an igVec3fList or igVec4fList, else 0). Exact first try with `T::_Meta == data->_data->getMeta()` twice.
- `func_001B01B0`: `extern "C" igRef<igObject> func_001B01B0(igVertexArray2* array) { return array->_internalBuffer; }` (the hidden result pointer in a0, the copy constructor's re-read). Exact first try; a member getter of igVertexArray2 when its name is known.
- `func_001B37A0`: new unit struct `igPsx2ClutEntry` (0x18 bytes, `igRef<igObject> _04`; the table at `_pClutList` + 0x0C, from `func_001B3BE0`); `entry->_04 = NULL; entry->_08 = 0; entry->_14 = 0;` (igRef's `operator=(T*)` folds to the release). Exact first try.
- `func_001A3A70` (image setter: `vfunc68(x)`, `vfunc6C(y)`, `func_001A19A0`, `vfunc70(format)`, then copy the pixels with `vfunc74()` + `memcpy(_pImage, pixels, _imageSize)` unless they are `_pImage`, which sets `_localImage` and calls `func_001A19B0`). Exact first try, x and y `unsigned short`.
- `func_001A3B40`: the twin of `func_001A37D0` (func_001A36D0, func_0019E650); its prototype now returns `bool`. Exact first try.
- `func_001AC0D0` (component byte count of a colour data set: `_componentSize` for igUnsignedCharList, 3 for `D_004726F8`'s list class, 4 for igVec4ucList, else 0): `void* entry` kept for the existing prototype, cast to `igVertexData*` in a local. Exact first try. `D_004726F8` is declared `igMetaObject*` in the unit (a meta, class unknown: proposal below).
- `func_001B59A0`: four more forms, all 23 diffs (hard-functions row, blocks `c1`..`c4`). `vfunc318` not tried (waits on the same re-read).
- Blocks in `build/alch127/` (`d1` 1B01B0/1B37A0, `d2` 1A3A70/1A3B40, `d3` vfunc5C, `d4` 1AC0D0).

## alch124, 2026-11-08
alchemy_1911B0: 4 new exact, all linked (`vfunc304`, `vfunc31C`, `vfuncB4` of igPsx2VisualContext, `func_001B53F0`). GATES alch124: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better (4 now 100%), 0 worse, 0 new; matched functions 7105 -> 7109. `tools/unguard_loop.sh`: 4 taken out of the guard over two runs, OK byte-identical.
- Retypes (`config/symbol_addrs.txt`, both headers, `configure.py --split`): `vfuncB4__19igPsx2VisualContextFi` and its base `vfuncB4__15igVisualContextFi` (`void (int id)`; the base's empty body in alchemy_1027D0.c takes the parameter), `vfunc318__19igPsx2VisualContextFi`, `vfunc31C__19igPsx2VisualContextFi` (`void (int matrix)`).
- `vfunc304` (run a display list): exact on the third try. The unit declares `func_00244690` (a packet's short at 0x30) as returning `int`: with `short` the callers sign-extend and the target does not (alchemy_241750.c defines it `short`; its body compiles the same with `int`). `func_001BF7D0` takes five arguments (the handle in `$t0`). New unit structs `Ps2DList` (an igDataList of packet pointers, `packets()`), `Ps2DListEntry`, `Ps2DListTable` (`unsigned short` count at 0, `_08`, entries at 0x0C).
- `vfunc31C` (pop): exact first try with a new `T pop() { _count--; return ((T*)_data)[_count]; }` in `igTDataStack` (igDataList.h, tagged alch124); the copies at sp+0x20..0x120 are the unused results. Cases 0 and 1 are `stack->_count--;` then `func_002515F0(kind, stack->getTop())` (no copy in the target); case 2 is `pop()` then the same call.
- `vfuncB4` (free a buffer entry): exact with `if (entry->_24 > -1)` (`slti`/`bnez`; `>= 0` gives `bltz`) and vfunc12C's active-list append with no pointer test. `igPsx2BufList` gets the light list's header, `igPsx2BufEntry` gets `_20`/`_24`.
- `func_001B53F0` (release the display lists): exact first try, `for (int i = count - 1; i > -1; i--) vfunc2F8(i);` then the three frees and the clear when `keep` is 0 (`int`, the unit's existing prototype).
- `vfunc318` (push a copy of the top for 0, 1, 2, 10..13): 176 diffs with `stack->pushTop()`; the same re-read problem as `pushPreMultiply` (hard-functions row). Not kept.
- `vfunc12C`: no accessor fits (the light list's other users test the pointer once and the target tests no id); left as it was.
- `func_001B59A0` (append a packet to the compiling list): 23 diffs, the `_count` re-read for `++` (block `b4`). Not kept.
- Blocks in `build/alch124/` (`b1` 304, `b2` 318/31C/B4, `b3` 53F0, `b4` 59A0).

## alch122, 2026-11-08
alchemy_1911B0: 8 new exact, all linked (`vfunc13C`, `vfunc144`, `vfunc14C`, `vfunc130`, `vfunc1FC`, `vfunc24C`, `vfunc334`, `vfunc310`); `vfunc12C` guarded at 1 diff. GATES alch122: build OK, gates 4/4 passed, 0 WARN/HIT, 9 better (8 now 100%), 0 worse, 0 new; matched functions 7057 -> 7065. `tools/unguard_loop.sh`: 8 taken out of the guard over two runs, OK byte-identical.
- Retypes (`config/symbol_addrs.txt`, both headers, `configure.py --split`): `vfunc13C`/`vfunc144`/`vfunc14C__19igPsx2VisualContextFiRC7igVec4f` (`void (int lightId, const igVec4f& color)`, setters of the colours that 0x140/0x148/0x150 read), `vfunc310__19igPsx2VisualContextFii` (`void (int matrix, int depth)`). `vfunc130` now returns `bool` (headers only; the mangled name is unchanged).
- Unit structs: `igPsx2LightList` gets its header (`unsigned short _count, _activeCapacity, _activeCount; unsigned short* _active;`); `igPsx2TexEntry` gets `unsigned int* _48` (was `int`), `unsigned int _4C`, `_64`, `_68`, `_6C`, `_70`.
- All exact first try: the colour setters as vfunc154 (`if (light->_2C == color) D_...++;` then four stores, `func_001BA250`); 0x14C adds alch114's flag form (`int flags = light->_88;` after the stores, `if (0.0f != color.x || 0.0f != color.y || 0.0f != color.z) |= 1; else &= ~1;`, `|= 8` on a change). `vfunc130`: `if (!light) return false;`, the counter test and the "already" test as two `if`s, then a `for` over the hardware slots returning from inside. `vfunc24C` as vfunc244 plus a `switch` with the bodies in the target's order (0, 2, 1, 3, 5). `vfunc334`/`vfunc310`: the switch of 0x314 with `matrix = *_projMat->getTop();` and `if (depth >= stack->_count) func_0013A370(stack, depth, sizeof(igMatrix44f));`.
- `vfunc12C`: exact only with `if (light)` written twice (block `b3.txt`); kept guarded with `if (light && light->_enabled)` (1 diff). Row in hard-functions.md; needs a ruling.
- Not done: `vfuncB4` (texture twin of 0x12C on `_pBufList` 0x364, no null test, calls slot 0x200 when `entry->_24 >= 0`): its base `igVisualContext::vfuncB4()` has a body in alchemy_1027D0.c (0x113450), so the retype touches that unit too. `vfunc304`, `vfunc318`, `vfunc31C` (31C pops and reloads the GS matrix with a 0x120-byte frame) untouched.
- Blocks in `build/alch122/` (`b1` 13C/144/14C, `b3` 12C exact form, `b4` 130, `b5` 1FC, `b6` 24C, `b7` 334, `b8` 310).

## alch118, 2026-11-08
alchemy_1911B0: 6 new exact (`vfunc314`, `vfunc2D8`, `vfunc1C8`, `vfunc244`, `vfunc2C8`, `vfunc184`). GATES alch118: build OK, gates 4/4 passed, 0 WARN/HIT, 6 better (6 now 100%), 0 worse, 0 new; matched functions 6984 -> 6990.
- Retype in `config/symbol_addrs.txt`, both headers and `configure.py --split`: `vfunc314__19igPsx2VisualContextFi` (`int vfunc314(int matrix)`, was a `Fv` placeholder). Exact first try: a `switch` returning `_projMat->_capacity` .. `_blendMat3->_capacity` for 0, 1, 2, 10..13, `return 0;` after.
- `vfunc2D8` (viewport), `vfunc2C8` (clear depth: `(unsigned int)(2147483648.0f * x)` in both arms of an `if` on `_depthTestFunc & 4`) and `vfunc184` (material mode, a `switch` of six cases with `break`; the compiler's jump table links in place of `jtbl_00435770`) exact first try.
- `vfunc1C8`/`vfunc244` (per-unit texture setters): `unitID = unitID < 15 ? unitID : 15;`, the counter inside `if (unitID < 8)`, then `int stage = unitID > 1 ? unitID - 1 : 0;` before `D_0047A9D0 = unitID; D_0047C420 = &D_0047A9E0[stage];`. The ternary written inline in the index (either sense) moves the `D_0047A9D0` store above it: 31 diffs. The local is a plain local (no new construct).
- New declarations in the unit's `@head`: `struct Ps2UnitState` (0x1C0 bytes; alchemy_23DC20.c calls it `Ps2DrawCtx`), `D_0047A9D0`, `D_0047A9E0[]`, `D_0047C420`, counters `D_00472078[]`/`D_004720CC[]`/`D_00471F84`, `D_003F39B0[]`, `func_00261710`, `func_0025CD00`, `func_00250B00`.
- Blocks in `build/alch118/` (`b1` 314, `b2`..`b4` 2D8/1C8/244, `b5` 2C8, `b6` 184).

## alch115, 2026-11-08
alchemy_1911B0: 4 new exact, all linked (`vfunc154`, `vfuncFC`, `vfunc2D0`, `vfunc288`). GATES alch115: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better (4 now 100%), 0 worse, 0 new; matched functions 6976 -> 6980. `tools/unguard_loop.sh`: 4 taken out of the guard, 3 kept, OK byte-identical.
- `vfunc154__19igPsx2VisualContextFiRC7igVec3f` (light position setter, 0x1B9D20) exact with the alch114 block and the two rulings applied: `igVec3f::operator==` (new in igTypes.h, as igVec4f's; tagged alch115) for the "unchanged" counter, and the matrix local as `float matrix[4][4]` passed to `vfunc334(1, *(igMatrix44f*)matrix)` and `func_001DC690(&light->_7C, &position, (igMatrix44f*)matrix)`.
- `vfuncFC__19igPsx2VisualContextFUi` (0x1B5CF0, packed colour setter) exact with no locals: `if (_currentColor == (color & 0xFFFFFF) | ((color >> 1) & 0x7F000000) + (color & 0x1000000))` (the game's `==` binds before `|`), then the same expression stored to `_currentColor`. With `alpha`/`rgb` locals (as vfuncF8) the `or` operands swap (1 diff); an `rgb` local alone 13 diffs; an `alpha` local alone 1 diff.
- `vfunc2D0` (`_clearStencil = arg;`) and `vfunc288` (empty body, three stencil operations) exact first try.
- `vfuncF8` with the written-out form on `packed`: still the 1 diff (row updated).
- `vfunc174`: `x != 1.0f` first, all `x != const`, and a struct assignment for the stores: all 9 diffs (new row in hard-functions.md).
- Blocks in `build/alch115/b/` (`a1` vfunc154, `c1`..`c4` vfuncFC, `f1` vfuncF8, `a2`..`a5` vfunc174, `s1` 2D0/288).

## alch114, 2026-11-08
alchemy_1911B0: 2 new exact (`vfunc3E8`, `vfunc3F8`, both linked); `vfunc3F4` retyped and still exact. GATES alch114: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (2 now 100%), 0 worse, 0 new; matched functions 6969 -> 6971. `tools/unguard_loop.sh`: 2 taken out of the guard, 3 kept, OK byte-identical.
- `igPsx2VideoMode` moved from the unit's source into `include/alchemy/igPsx2VisualContext.h` (tagged alch114). Retypes in `config/symbol_addrs.txt` and both headers, then `configure.py --split`: `vfunc3E8__19igPsx2VisualContextFPC15igPsx2VideoMode` (`igResult vfunc3E8(const igPsx2VideoMode* mode)`), `vfunc3F4__19igPsx2VisualContextFi` and `vfunc3F8__19igPsx2VisualContextFi` (`bool (int format)`), `vfunc154__19igPsx2VisualContextFiRC7igVec3f` and `vfunc174__...FiRC7igVec3f` (`void (int lightId, const igVec3f&)`, the setters of 0x158/0x178).
- `vfunc3E8` exact first try: `if (_iContextOpen == true) return D_0042B278; if (mode == NULL) return D_0042B278;` then the field-by-field copy as in vfunc3EC, `return D_0042B270;`.
- `vfunc3F8` exact on the second try: `bool result = false; switch (format) { case ...: result = true; break; } return result;` with the 174 true cases listed (generated by `build/alch114/gen3f8.py`). `return true;` in the case and `return false;` after gives 11 diffs (a `b` to a shared `jr ra` and the default re-zeroing `v0`). The compiler's own jump table links in place of `jtbl_004357F0`.
- `vfunc154`: 23 diffs, all from `igMatrix44f`'s constructor (`func_001D9A20`) that the target does not call on the local at sp+0x40; the rest matches with an `igVec3f::operator==` (like igVec4f's) (reverted, not committed) and the entry's 0x7C split out as `igVec3f _7C` (committed). Needs a ruling on a ctor-less matrix local (a plain struct or a `float[16]`). Block `build/alch114/b/l1.txt`.
- `vfunc174`: 9 diffs with `int flags = light->_88;` after the stores and `if (1.0f != a.x || 0.0f != a.y || 0.0f != a.z) |= 2; else &= ~2;` (block `b/l2.txt`); first try (flags read first, `==` chain) 41 diffs. Not kept.
- `vfuncF8`: `int same` temp and `int alpha`: same 1 diff; row updated.
- Scripts and blocks: `build/alch114/` (`gen3f8.py`; blocks `b/f1.txt`, `f2.txt`, `v1.txt`, `v2.txt`, `l1.txt`, `l2.txt`).

## alch117, 2026-11-08
`alchemy_1C9820` (chain alch12). No new exact functions; the source is unchanged. Rows updated in `hard-functions.md` for `0x1D7830` and `0x1D6E20`.
- `func_001D7830`: alch112's split declaration lever on `dx`/`dy`/`dz` (36 orders) gives 35 at best (`float dz, dy, dx;` assigned y, x, z); with the far point split too, 34; with `r` and `len` in the same list, 32. The instruction count stays 61 against 60: our far point chain comes out in reverse source order and leaves a `nop` after `mtc1` of `0.5f`, where the target computes x first and interleaves z and y. Centre locals (`cx`/`cy`/`cz`) with the midpoint in one expression or updated in place: 37-41.
- `func_001D6E20`: the nine elements as Graphics Gems style locals (one list, assigned after) are worse than the written-out sums: 19-23 against 13 for every declaration order tried. Splitting only `s0`/`s1`/`s2` (all 6 orders, `genf.py`): 13, unchanged.
- Scripts: `build/alch117/` (`runv.sh PREFIX` scores `b/PREFIX*.c`; `gen7830.py`, `genb.py`, `genc.py`, `gend.py` for 0x1D7830; `gene.py` for 0x1D6E20).

## alch112, 2026-11-08
`alchemy_1C9820` (chain alch12). Exact and guarded (2): `func_001DC2B0` (quaternion nlerp), `func_001DB640` (4x4 determinant). Gates 4/4, 0 WARN/HIT, 0 worse; 6957 -> 6959.
- `func_001DC2B0`: an `if`/`else` that loads `b` in each arm (`bx = -1.0f * b->x` ... else `bx = b->x` ...) with the dot product read straight from `a`/`b`, and the length through the new `igQuaternionf::length()` member. The single-load form with a conditional negation keeps the `bc1f` delay slot and the `mul` operand order wrong whatever the spelling (`-1.0f * bx`, `bx * -1.0f`, a `neg` local, a test inline: all 52).
- `func_001DB640` is Graphics Gems I's `det4x4`: `float a1, a2, a3, a4, b1, ..., d4;` declared in one list, assigned row by row (`a1 = m[0][0]; b1 = m[0][1]; ...`), then `a1 * det3x3(b2, b3, b4, c2, c3, c4, d2, d3, d4) - b1 * ... + c1 * ... - d1 * ...` with `det3x3`/`det2x2` (`a * d - b * c`) as inlines (`igDet3x3`/`igDet2x2` in `igMath.h`). Minors as locals: 42; the inlines with initialised locals: 49 (instructions right, colours wrong); locals declared column by column with initialisers: 2 (two loads swapped); split declaration and assignment: exact. The register colouring follows the declaration list, the load order the assignments.
- Not matched: `func_001D7830` (38), `func_001D6E20` (13): rows in `hard-functions.md`.
- Headers: `igQuaternionf::length()` (igTypes.h now includes `<math.h>`), `igSphere::isEmpty()`, `igDet2x2`/`igDet3x3` (free inlines next to `igFabs`; need a ruling).
- Scripts: `build/alch112/` (`runv.sh PREFIX` scores every `b/PREFIX*.c` block, ends `RUNV END`; `gen7830.py`, `gen6e20.py`, `genk*.py` block generators).

## alch109, 2026-11-08
`alchemy_1C9820` (chain alch12). No new exact functions (6932 -> 6932); gates 4/4, 0 WARN/HIT. Rows in `hard-functions.md` for `0x1D6E20`, `0x1D7830`, `0x1DC2B0`, `0x1D6A40`.
- Inline boundaries stop MWCC reusing an earlier load. With the empty test through a test-only inline (`return s->_radius < 0.0f;`), `0x1D7830` reloads `_radius` after the centre loads as the target does (42 -> 38 diffs). Taking `0x1DC2B0`'s length through a test-only inline makes it reload `out->x` after the sum, which matches the target's normalise part. Both inlines are unruled, so the C stays out.
- `0x1D6E20`: y-first locals per row (15) and a `const float* row` (13, the same) did not change the row 1-2 colouring.
- `0x1D6A40`: `(float)5e-07` pools with `5e-07f` in one `.lit4` (MWCC merges literals by value in a unit), and `extern float D_0046E714` loads through `lui`/`lo`. The original has two `5e-07f` pool copies, each with users in other units.
- `0x1DC2B0` is a quaternion nlerp along the shorter arc: `(out, a, b, t)`, `b` negated when `dot(a, b) < 0`, then `out = (1 - t) a + t b` normalised. The branch-delay slot is the only part left: the target fills it from the fall-through (`-1.0f` `lui`) and ours from the join block.
- Scripts: `build/alch109/perm.py` (writes `p_*.c`, one block per order of the `dx`/`dy`/`dz` declarations) and `perm.sh` (scores them with `try.sh`; ends with `PERM END`). Blocks `c2.c`-`c4.c` (0x1D6E20), `d1.c`-`d4.c` (0x1D7830), `e1.c`/`e2.c` (0x1D6A40), `f1.c`-`f4.c` (0x1DC2B0).

## alch95, 2026-11-08
`alchemy_1C9820` (chain alch12). Exact and linked (2): `func_001D7510` (sphere extend by box), `func_001D70A0` (sphere against ray). 6893 -> 6895.
- `func_001D7510`: written-out differences with `dy` declared before `dx` (then `dz`) and `sqrtf(dx * dx + dy * dy + dz * dz)`; the target's register colouring follows the declaration order (dx-first and `igVec3f d` + `dot` both swap the x/y registers).
- `func_001D70A0`: `disc = sqrtf(disc);` (the variable reused for the root), one `t` for `b - disc` then `b + disc`, `igVec3f d` with `d.dot(ray->_dir)` for `b`. A separate `s` or `s = b + s` keeps the colours swapped.
- Not matched: `func_001D6E20` (colouring of rows 1-2, four forms), `func_001D7830` (the else branch reuses the first `_radius` load; the target reloads it): rows in `hard-functions.md`.

## alch75, 2026-11-08
`alchemy_1C9820` (chain alch12), the two math helpers. Exact and linked (3): `func_001D62A0` (plane against sphere), `func_001DB2E0` (matrix inverse returning `igResult`), `func_001DA910` (rotation from a normalised quaternion). 6742 -> 6745.
- `fabs`: `igFabs` in the new `include/alchemy/igMath.h`, a `union igFloatBits { float f; struct { unsigned mantissa : 23, exponent : 8, sign : 1; } bits; }` with `u.bits.sign = 0` gives the target's stack byte 3 `and -0x81` / `or (0 & 1) << 7` exactly (MWCC allocates bitfields from bit 0 here).
- `sqrt.s`: `extern "C" float sqrtf(float x);` (added to `include/math.h` under `__cplusplus`; the unit includes `<math.h>`) emits `sqrt.s` inline.
- `func_001D62A0` needs the dot product through an inline (`igVec3f::dot`, added to `igTypes.h`): written out, MWCC reuses the centre's `x` load for the later scaled point. Construct for a ruling.
- `func_001DB2E0`: the adjoint local is `float adj[4][4]` (an `igMatrix44f` local calls the identity constructor); `func_001DB3E0(self, src, adj)` does not read its first argument.
- `func_001D6A40` (ray from two points, C in `build/alch75/b3.c`): only the `5e-07f` literal differs: once `func_001D62A0` links, the literal pools with its `D_0046E6A4` instead of `D_0046E714` (equiv_check WARN), so back to `INCLUDE_ASM`. The test is `5e-07f < ray->_len` (`>` gives `c.le`/`bc1t`).
- Back to `INCLUDE_ASM` (C in `build/alch75/b2.c`, `b3miss.c`): `func_001D7510` (x/y difference registers swapped; `igVec3f d` and reused locals the same), `func_001D6E20` (row 1/2 load registers), `func_001D70A0` (`sqrt` result and `b - s` registers swapped; one `t` or `t1`/`t2` the same).
- Scripts: `build/alch75/` (alch70's `try1.sh`, `inc2.py`, `insdecl.py`, `t/`; `guard.py` wraps bare C in `NON_MATCHING`, `unput.py` restores `INCLUDE_ASM`, `bdiff.py` finds differing bytes of two files).

## alch73, 2026-11-08
- alchemy_1911B0, write-by-size: 10 exact, one attempt each. `func_001B1420`/`1480`/`14A0` (igTgaLoader's buffered reader: refill through `_file->vfunc64(_tempRow, 1, 0x400)`, `_nextChar >= _limitChar`, next byte or 0xFF), `func_001B89B0` (2-bit packer), `vfunc6C__18igPsx2ImageConvertFPUci` (565 red/blue swap in place; `pixel = data[0]; pixel |= data[1] << 8;` gives the target's register order, the one-expression forms swap `a0`/`v1`), `func_0019E750` (igClut resize through `func_00160CD0`), `func_0019FC00` (igImage `_pNameString` counted-string assign: add the new reference, release the old, store), `func_001A0350` (`image->_pClut = clut`), `func_001C2F50` (frees `_frameBufferTexture[0..2]` unless `keep`), `vfunc60__7igImageFP7igImage` (`vfunc90(source or this, func_001A33F0(format))`).
- Signatures: igImageConvert/igPsx2ImageConvert 0x6C `(unsigned char* data, int count)`; igImage 0x60 `(igImage* source)`, 0x90 `(igImage* source, bool flag)` (bool is a guess: the callee spills `a2` as a word). Externs `func_00160CD0(owner, data, size, align)`, `func_00260590(unsigned int texture)`.
- Missed, back to `INCLUDE_ASM`: `func_0019E3E0`/`func_0019E6A0` (igClut alpha scale; the target tests `_fmt == 7`, else `_fmt == 5` with both arms returning 0, an empty-if shape; a `switch` gives a compare tree), `func_001A3680` (bool of 12 formats; the target tests `1 << (x - 1) & 0x1900DE7`, a `switch` gave a jump table), `func_001A4030` (nibble packer: 2 diffs, the `or` result in `v1` instead of `t0`; next try `int value = src[0] & 0xF; value |= src[1] << 4;`).
- Incident: `tools/unguard_loop.sh` run while some `INCLUDE_ASM` lines named asm files the last `configure.py --split` had not written (they were C at that split) stopped at round 1 on the missing file and left 14 vtable users unguarded. Restored from `build/unguard/alchemy_1911B0.c.orig`. Run `configure.py --split` before the loop whenever `INCLUDE_ASM` lines were put back.
- Scripts: `build/alch73/` (alch69's `lsown.py`, `ts.sh`, `t/` with the lane name; `b1.c`..`b3.c` blocks).

## alch76, 2026-11-08
17 exact in `alchemy_1169E0` (matched 6768 -> 6785), one honest attempt each, no NON_MATCHING added.
- igArkCore: field 0x30 added as `igMemoryPool* _unknown30` (an igArenaMemoryPool made by `func_00155C00`); `func_0015AB70`/`func_0015AB90` allocate and free through its slots 0xC4/0xF4.
- `D_00470C70` typed `unsigned int` (readers compare it with `sltu`); `func_00185EC0` returns it.
- `func_00135F80` is `igMediaFile::getStaticMeta` (symbol added; `func_00135790` takes its address).
- Owner as a typed first parameter: igMemoryPoolContextInfo `func_001596C0` (count), `func_001596D0` (element), `func_00159750` (append through `func_00161B00`), `func_00159760` (`func_00161CD0(list, item, 0)`, igResult discarded); igDirectory `func_0013C590` (info count), `func_0013B8E0` (append info, set `_directory`); igDriverDatabase `func_0013DA40` (`func_0016AD40(_rawDatabase)`), `func_0013C8F0`, `func_0013C910` (`_buffer` or `D_003F0408`, written `if (!s) s = D; return s;`); igStringObj `func_0016AD40` (free `_buffer`, zero both fields); igIGBFile `func_0014B490`, `func_001484C0` (`igResult`, `_autoOpened` test then `func_001469A0`); igObject `func_00160BA0` (`func_00160E30(object)->vfuncC4(size)`).
- Miss, back to INCLUDE_ASM: `func_0013B940` (igDirectory info by index with bounds): both `if (index < 0) return 0; if (index < count) ...` (bgez + b) and `if (index >= 0 && index < count)` (one instruction short) differ; the target tests `slti at,a1,0` and has the zero return last. Next: a result variable (`igInfo* info = 0; if (...) info = ...; return info;`).
- Not done: `D_00470B60`'s class (vtable `0x45E430`, a full class of about 36 slots: see the handbook line), so `func_00186C60`/`func_00186C90` and igArenaMemoryPool 0x190 stay; `D_00470A80` (object built in `__sinit`, destructor `0x18D540`) for `func_0014DF40`.

## alch81, 2026-11-08

Unit `alchemy_1DDC30`, chain alch14. Owner hunt with alch78's `owners.py`/`targets.py` (copied to `build/alch81/`, pointed at this unit): 584 bare `INCLUDE_ASM` functions; groups `?` 139, igCommonTraversal 44, igVertexArrayHelper 30, igTraversalFunctionList 29, igFrustCullTraversal 26, igTransformSequence1_5 23, igSorter 23 (`build/alch81/owners.tsv`). Nearly all 16-byte "caller" members are `igRef<T>` constructors called from `instantiateVtable` (`sw zero,0(a0); jr ra; move v0,a0`): template copies, skipped.
- Owner of the hand-off's list lookups: igAnimation. `func_001FEC30` passes its second argument and `this->_animHierarchy` (igAnimationSystem 0x0C); the callee reads its receiver's 0x10 as a list whose elements hold the hierarchy at 0x8 and `_bindCount` at 0x10 (igAnimationBinding), and `0x1FC4F0` reads 0x14 as a list of named objects (igAnimationTrack). `0x1FC5A0` makes an igAnimationBinding (`instantiateFromPool__18igAnimationBinding`) and fills `_boneTrackIdxArray` from `0x1FC4F0`. Four non-virtual members declared in `igAnimation.h`, mangled names in symbol_addrs: `getTrackIndex` (0x1FC4F0), `createBinding` (0x1FC5A0, asm), `getBinding` (0x1FC6D0), `findBinding` (0x1FC740, asm).
- Exact: `getTrackIndex` (`strcmp(trackName ? trackName : D_0042F108, name)`: the `if (!s) s = D;` form puts the default load first, the ternary gives the target's two argument setups), `getBinding` (local `found = NULL`, `findBinding`, else `createBinding`).
- Miss, INCLUDE_ASM under its mangled name: `findBinding`. Both `!entry->_reflectTrack && ...` and a `bool` local give `bnez` on the field and keep `_bindingList` in a register; the target re-reads `this->_bindingList` each pass and tests `sltu v1,zero,v1` before `bnez`. Next: an inline bool test of the binding's 0x18 field, or the element fetched through an inline list getter.
- Tooling: `tools/unguard_loop.sh` needs a report of the current source; with the setup baseline it keeps new exact functions guarded ("not exact"). Run the gates first, then the loop with `build/LANE/report.json`.

## alch79, 2026-11-08

Unit `alchemy_1DDC30`, chain alch14. Two new exact, both one attempt; four bodies renamed.
- `vfunc64__19igVertexArrayHelperFP13igVertexArrayP13igVertexArrayiiPUi` (`0x22EEF0`): slot 0x64 typed from `func_001A7020` (1911B0, still asm): `func_001A7020(dst, dstIndex, src, srcIndex, unsigned int* format)` reads `*format` bits 1/2/4.. and copies each vertex component with the arrays' slots 0x6C/0x70, 0x78/0x7C. The slot takes `(src, dst, srcIndex, dstIndex, format)` and forwards in the reordered form; one line, exact.
- `func_00213800`: igFrustCullTraversal's function for igPlanarShadowShader (`func_00212D80` registers it). `return ((igTraversalFunction*)D_00473CB0->_data)[shader->_handle](traversal, shader);` with a local typedef `int (*)(igTraversal*, igNode*)`; exact.
- igTransformSource 0x5C/0x60/0x64/0x68 (`0x1FDE50`, `0x1FDF20`, `0x1FDDE0`, `0x1FDEA0`): the alch62 module bodies became members (vtab2 ruling; nothing calls the `func_` names, only the vtables at `0x46D790` and `0x469058` hold them). Code unchanged, still exact.
- Looked at, not written: `0x1FC740`/`0x1FC6D0` (a lookup in a list at 0x10 whose elements have a key at 0x8 and a flag at 0x18, called from `func_001FEC30`; owner class unknown), igTransformStack/igTraversalFunctionList `instantiateVtable` (need the unregistered template base between them and their registered base).
- Gates: build OK, 4/4, 0 WARN/HIT, 6804 -> 6806.

## alch78, 2026-11-08
- Owner grouping of the unit's 1,193 unwritten functions: `build/alch78/owners.py` (named class callers first, else the nearest named members before and after) writes `owners.tsv`. Top groups: unknown 251, igMemoryPool 74, igIGBFile 64, igEventTracker 53, igArenaMemoryPool 50, igMallocMemoryPool 27, igMetaField 26, igElfFile 25, igPsx2File 25, igObjectDirEntry 23. "caller" means the caller's class, not proof of ownership.
- igMetaField copy and compare dispatch, exact: `func_0015C970` (switch on the method 0..4 to slots 0x88..0x98), `func_0015CA30`/`40`/`50` (shallow, deep, construct-copy method bytes 0x27..0x29), `func_0015CF50` (switch 0..3 to 0xAC..0xB8, default false), `func_0015CFF0`/`D000`/`D010` (bytes 0x2A..0x2C).
- igArkCore fields 0x18 (`_metaObjectList`), 0x24, 0x28 (`__internalObjectList*`), exact: `func_00136F70`/`FC0`/`FD0` (append), `func_00136F80` (find a meta by name through `func_0014CD10`, 0 before the pools are ready), and the `D_00470908` wrappers `func_0015E060`/`E080`/`E090`. `func_00136FD0` appends function pointers: `(igObject*)function` cast for a ruling.
- igMetaObject, exact: `func_0015DB50` (field by name), `func_0015DE80` (walk `_parent` for a base).
- Miss, back to INCLUDE_ASM: `func_0015DEB0` (`_children` count or 0): both `if (!c) return 0;` and `if (c) return c->_count;` put the load before the zero; the target puts the zero path first (b + delay slot).

## toolsfix8, 2026-11-08
- `tools/unguard_loop.sh`: before round 1 it checks that every `INCLUDE_ASM` line of the unit names a `.s` file under `asm/nonmatchings/`. One missing (a function that was C at the last split, its file in `asm/matchings/`, or a name changed in `config/symbol_addrs.txt`) runs `configure.py --split` (log `build/unguard/UNIT_split.log`); if one is still missing, it stops with a `FAIL:` line naming the files and leaves the source alone. Splitting rather than stopping: the split only rewrites the worktree's generated `asm/` and `linker/`, it is what lanes did by hand (alch66, alch73), and it costs about a minute plus a rebuild. A round whose unit build fails for a reason other than data placement now puts the source back from `build/unguard/UNIT.c.orig`, so no function is left outside its guard. Output otherwise unchanged.
- `tools/lane/try.sh` and `tools/lane/try.py`: the try-one-block loop (from alch72's `tr.sh`/`put.py`/`chk.py` and alch75's `try1.sh`) as a tracked tool for any unit. An EXIT trap restores the source; `--keep` keeps the exact blocks, guarded; an `@head` block holds declarations; a `func_ADDR` block whose asm label is a mangled name is scored under that name; of several overloads the closest is scored.
- Tested on `alchemy_1C9820`, the C reverted after each test: two `extern "C"` functions put back to `INCLUDE_ASM` (a stale split); `try.sh --keep` scored `func_001C9F20` EXACT and kept it guarded; the loop split, took it out and built OK. A bogus `INCLUDE_ASM` name gave the FAIL line with the source untouched; a guarded body that does not compile was restored after round 1.

## alch77, 2026-11-08
7 exact in `alchemy_1911B0` (matched 6804 -> 6811), one honest attempt each, no NON_MATCHING added.
- igRef fields from setter evidence (addRef before release, then store): `igPsx2VisualContext::_pVertexArray` (now `igRef<igVertexArray>`, the 0xE4 setter's argument type), `_pIndexArray`, `_pStripLengthArray`, and `igVisualContext::_vertexArray2[16]` (`igRef<igVertexArray2>`). Setters written as `if (_field == x) D_00471F30[n]++; _field = x;`.
- Signatures: `vfuncE8(igIndexArray*)`, `vfunc408(igVertexArray2*, int)`, `vfunc350(igMatrix44f&)`, `vfunc118(int, unsigned short, unsigned short)` (base and symbols renamed). igPsx2VisualContext's own `vfunc350()`/`vfunc118()` placeholder declarations removed: its vtable holds the base functions in those slots.
- Exact: `func_001A4030` (hand-off form), igPsx2VisualContext 0xE4/0xE8/0xF4/0x408, igVisualContext 0x350 (`m = _viewMatrixInverse;` through igMatrix44f's operator=), 0x118.
- Miss, back to INCLUDE_ASM: `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`. Both `entry->x = value->x * 0.5f` and loading x/y into locals first give the 0.5f constant early; the target loads both components, then the table pointer, then builds 0.5f late (`lui; mtc1; nop`). Next: an igVec2f scale helper or `igVec2f v = *value;` copy then scale.

## alch80

10 exact in `alchemy_1169E0` (matched 6830 -> 6840), all still under `#ifdef NON_MATCHING`: `tools/unguard_loop.sh` put them back because the unguarded unit emits vtables with no address in the original (`__vt__9igIGBFile`, `__vt__17igAliasMemoryPool`, `__vt__11igDirectory`, `__vt__17igArenaMemoryPool`, `__vt__17igCallStackTracer`, from the 14 guarded functions earlier lanes left too).
- igEventTracker: `vfuncA0` (`for (i = 0; i != -1; i = vfunc80(i)) vfunc9C(i);`), `vfuncB8(unsigned int hash)` (hash modulo `_hashIndex->_count`, 0 when empty), and the five name getters `func_00144400`..`func_00144540` (`if (i >= 0 && i < N) { int offset = tracker->_xOffsets[i]; if (offset != -1) return func_0016C770(tracker->_names, offset); } return 0;`; the early-return spelling missed).
- igIGBFile: `vfunc78()` (`if (!_concreteState) func_0013C390(this); return D_0042B270;`), `func_0014A960` (frees `_basePath` through `_temporaryMemoryPool` slot 0xF4), `func_0014BC00` (returns -1).
- Signatures from evidence, symbols renamed: igEventTracker `vfunc68(int, int*)` returning igResult, `vfunc80(int)` returning int, `vfunc9C(int)`, `vfuncB8(unsigned int)`; igIGBFile `vfunc78()` returning igResult.
- Miss: `vfunc68__14igEventTrackerFiPi` (7-bit packed read from `_eventRecords`): three loop spellings give `sltu/xori` for the continue test where the target branches on `c & 0x80` directly, and an extra pointer register.

## alch83, 2026-11-08
PS2 layer (`alchemy_23DC20` to `alchemy_261EF0`), 3.0.3-020716 `-O4,s -sdatathreshold 1`.
- Exact and linked: `func_00240E90` (`int i;` declared before `int result = 1;` swaps `s0`/`s1`).
- Exact in objdiff, behind `NON_MATCHING`: `func_00251E10` (six 8-byte struct copies through `D_0047C420`, then
  `D_003F94D8 |= 0x40; D_0047C4E8 |= 0xA90200040000LL;`). Unguarded, the linked executable places its code after
  `func_00251EF0` (the jal in `alchemy_23DC20` then points 0xE0 bytes later); cause not found. `Ps2DrawFrame` in
  `alchemy_251940` now spells out the copied fields.
- Misses, back to `INCLUDE_ASM` (forms in `handoff/ps2layer.md`): `func_00261A50` (a block scope for `done` puts it at
  sp+0x30, the game has `lock` there), `func_00240E00`, `func_0024A260`, `func_00240D00`, `func_0024CF30`,
  `func_00260450`, `func_0025BAB0`.

## alch82, 2026-11-08
10 exact in `alchemy_1911B0` (matched 6830 -> 6840), one honest attempt each, no NON_MATCHING added.
- Signatures: igVertexArray's pure slot 0x54 is `(unsigned int flags, int count, int access, igVisualContext* context)`, set by igVertexArray1_1 (`func_001A76A0` renamed `vfunc54__16igVertexArray1_1FUiiiP15igVisualContext`; igPsx2VertexArray1_1's placeholder dropped, its vtable inherits the slot). `igParticleArray::vfunc70(igPrimLengthArray*, int, int)`, `igScissorExt`/`igPsx2ScissorExt::vfunc70(bool)`, and igVisualContext slots 0x18C/0x194/0x19C/0x1A4 `(const igVec4f& color)`; symbols renamed.
- `igVec4f::operator==` added to `igTypes.h` (member-wise `&&`): the material colour setters keep a 0/1 bool per compare, the shape of an inlined bool function. For a ruling.
- Exact: igVertexArray1_1 0x30/0x54, igParticleArray 0x2C/0x70, igPointSpriteExt 0x74, igPsx2ScissorExt 0x70 (`x, y, w, h` locals for the viewport fallback), igPsx2VisualContext 0x24 (module calls taking the context first), 0x18C/0x194/0x19C.
- Misses, back to INCLUDE_ASM: `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f` (`igVec2f v = *value;` goes through the stack, 20 vs 14; float locals give 13 vs 14 with 0.5f built first and the products swapped). `vfunc1A4__19igPsx2VisualContextFRC7igVec4f` (28 diff): the target keeps `int* p = &material->_48` and puts the `|= 1` branch first; see the hand-off.

## alch85, 2026-11-08
7 exact in `alchemy_1911B0` (matched 6854 -> 6861), one honest attempt each (a second for two), no NON_MATCHING added.
- Exact: igPsx2VisualContext 0x1A4 (`int* flags = &material->_48` taken twice, the `|= 1` branch first) and 0x1C0 (kept `void* arg`: `game_31DE60.c` passes a `char[16]`; a `const igVec4f&` view of it); igImage 0x40 (name moved into `_pNameString`); igClut 0x54 retyped `bool (const char* name)` and renamed `vfunc54__6igClutFPCc` (loads when the extension matches one of two strings); `func_001A36D0` (switch, case 7 first, the five other alpha formats `break`); `func_001A37D0` (now `bool`; `&&` for the CLUT test); `func_001A3580` (row repack; `int x; unsigned int y;` then the two pointers declared at the block top give the target's registers).
- Misses: `func_001A3750` (only `andi 0xFF` before the `nor` is missing with `~pixels[3] << 1`).

## alch86
5 exact in `alchemy_1027D0` (matched 6854 -> 6859), all linked, no NON_MATCHING added.
- Signatures: igAttrDefaultManager's pure slot 0x58 is `igRef<igAttr> vfunc58(igMetaObject* meta, short unitID)` (generic and visual-context managers renamed `...FP12igMetaObjects`; 0x1159D0 sign-extends the short). igVisualContext's slot 0x10C returns `igVisualMask` (new 4-byte class in `igVisualContext.h`, name provisional) by value; igPsx2VisualContext redeclares it (symbol unchanged).
- Exact: igGenericAttrDefaultManager 0x58, igGeometryMaskAttr 0x60 (`_mask = context->vfunc10C()._mask`), igGeometrySetAttr 0x68 (`_renderListHandle = -1` after the `if`, not inside), `func_00114410` (raw `igImage*` with a repeated `if (image)` around the release: for a ruling), `func_0010F340` (getClassMeta written out: the out-of-line `igAttr::getClassMeta` is not inlined; `short id = D_0046E804++;` local gives the single load: for a ruling).
- Missed and left as INCLUDE_ASM: `vfunc30__10igAttrPoolFb` (a `igMetaObject* metas[4] = {...getClassMeta()...}` initialiser: the target zeroes 16 bytes with a byte loop and inlines getClassMeta; ours copies a constant block with `lq` and calls the getters).
- Skipped: igMaterialAttr 0x7C-0x88 (colour setters clamping to two shared igVec4f constants at `D_004373E0`/`D_004373F0`, whose symbols are per-float).

## alch84, 2026-11-08
8 exact in `alchemy_1DDC30` (matched 6854 -> 6862), no NON_MATCHING added.
- igAnimationCombiner: `0x1FEF00` (three floats into an `igVec3f*`) and `0x1FEF10` (four into an `igQuaternionf*`), out-of-line setters its update calls at 0x24/0x14 of the state; written as module functions with a typed first parameter.
- igCommonTraversal's registration `0x2076C0` (function list `D_00473CB0`, then seven attribute classes' `registerClass`; the unit now includes `igVertexBlendStateAttr.h`), igTraversal's `0x22E9B0` (list `D_00473FF8`, then the registry flag "useScratchPadForTraversal" at `D_0046EA80`, its own value as the default).
- igTransformSequence1_5 `0x22C600`: `_interpolationMethod` field defaults through `func_00138980(field, index, value)` (1, 3, 1).
- igGroup `0x214250` (called by game code as a C function, so a module function): appends a child at the end through slot 0x84, returns the new count or -1.
- igSorter's qsort comparators `0x227F90` (by `_distance`, far first: `d > 0.0f ? 1 : -1`, the `<= ? -1 : 1` spelling flips the branch) and `0x227FF0` (by `_sortingCache`, `(char*)` difference / 12) over `D_00473FB8`, the igRenderPackageList that `vfunc54__8igSorter` sorts.
- Miss: `findBinding` (three forms, hard-functions row). Not started: `0x1FEC30`/`0x1FF4A0` (`func_001FE720` takes 8 arguments, t3 included, and a `bool` in t2; `0x1FEC30` passes only 7), `0x231760` (igVertexArrayHelper comparator: needs `func_00231080`'s types).
- For a ruling: `(char*)` casts on a `void*` raw-ref field to get the 12-byte element division; the flipped float ternary.

## alch88, 2026-11-08
4 exact in `alchemy_1911B0` (matched 6875 -> 6879), one honest attempt each (a second for two), no NON_MATCHING added.
- Signatures: igImageConvert's pure slot 0x58 is `bool vfunc58(unsigned int order, IG_GFX_TEXTURE_FORMAT from, IG_GFX_TEXTURE_FORMAT to, unsigned int width, unsigned int height)` (igPsx2ImageConvert's override `0x1B7F70` renamed `...FUi21IG_GFX_TEXTURE_FORMAT21IG_GFX_TEXTURE_FORMATUiUi`); igImage's slot 0x70 is `void vfunc70(IG_GFX_TEXTURE_FORMAT)` (renamed `vfunc70__7igImageF21IG_GFX_TEXTURE_FORMAT`). Unit-local prototypes for `func_001A2F10` (format to seven bit counts) and `func_001A27B0` (image, format, width, height, then bytes per row, depth, image size).
- Exact: `func_001A3750` (alpha doubler: `~(pixels[3] & 0xFF) << 1` gives the target's `andi 0xFF` before `nor`); `func_001A0890` (can-convert test: CLUT_INDEX8 to CLUT_INDEX4 needs a clut of at most 16 entries, compared signed: `(int)_numEntries > 16`); igImage 0x70 (locals declared in falling stack order: first declared sits highest); `func_001A4270` (forwards its last seven arguments to `func_001A27B0`; its one caller is igTgaLoader 0x54 passing `this`, so a module function with an `igImageLoader*` first parameter).
- For a ruling: the `& 0xFF` mask on an `unsigned char` read in `func_001A3750`; the `(int)` cast on an unsigned field in `func_001A0890`.

## alch87, 2026-11-08
1 exact in `alchemy_1DDC30` (matched 6875 -> 6876), 1 NON_MATCHING added.
- igVertexArrayHelper's qsort/bsearch comparator `0x231760`: keys mapped through `D_00474020` (an `igIntList*`, `_data` cast to `int*`); the two key reads are declared b first, as the target loads them.
- `func_00231080(const int*, const int*)` typed and written in full (NON_MATCHING, 31 of 439 words: format word and loop counter swap s0/s1; hard-functions row). Globals `D_00474018`/`D_0047401C` are `igVertexArray*`.
- Not started: `func_001FE720` and its igAnimationCombiner callers, the owner groups.

## alch89, 2026-11-08
alchemy_1027D0: 5 exact (gates: build OK, 0 WARN/HIT, 5 better, 0 worse; 6875 -> 6880).
- igMaterialAttr 0x7C/0x80/0x84/0x88 `void (const igVec4f& color)` (renamed `...FRC7igVec4f`): set `_diffuse`/`_emission`/`_ambient`/`_specular`, then clamp each component to `D_004373E0[4]` (`<`) and `D_004373F0[4]` (`>`), declared `extern const float [4]` (provisional ruling). Still guarded: unguard next lane.
- `igAttrDefaultManager::vfunc54` `igRef<igAttr> (igMetaObject* meta, short unitID)` (renamed `...FP12igMetaObjects`): named locals `attr = vfunc58(meta, unitID)` and `result = func_0010F4F0(func_0010FB20(), attr)`; `func_0010F4F0` declared `extern "C" igRef<igAttr> (igAttrPool*, igRef<igAttr>)`. Unguarded.
- Miss: `igAttrPool::vfunc30` (`= {0}` is dropped, `memset` is a call; the target's byte loop behind a null test is unexplained).
- Tooling: after a mangled-name rename, `configure.py --split` with the source final; splat moves any function with a C body (guarded too) to `asm/matchings/`.
- Scripts: `build/alch89/ren.py`, `genmat.py`.

## alch90, 2026-11-08
alchemy_1027D0: no new bodies; 6 exact functions unguarded and linked (gates: build OK, 0 WARN/HIT, 0 worse; 6885 -> 6885).
- Unguarded igMaterialAttr 0x7C/0x80/0x84/0x88: the full-build byte check passes with the per-float relocations (`D_004373E4` ... against `D_004373E0[1]`).
- Vtable rows (headers only, checked against the original's tables with `build/alch90/vtdump.py`): 0x110A60 is `igGeometryAttr::vfunc68` (renamed from `vfunc68__17igGeometryAttr1_5Fv`; igGeometryAttr1_5 inherits it); igVisualAttribute declares 0x58/0x60 pure (0 in its vtable and in igGeometryAttr's); igGeometryAttr1_5's undefined placeholder overrides 0x5C/0x64/0x6C/0x70/0x74/0x84 removed (its vtable holds igAttr's and igGeometryAttr's). After that, `getMeta` of igVisualAttribute and igGeometryAttr1_5 unguarded and linked.
- Left: `__vt__14igGeometryAttr` differs only at 0x9C: the original holds `getPrimLength__14igGeometryAttrFi` (0x110AD0, non-virtual in C) where C has the undefined `vfunc9C(unsigned int)`, so igGeometryAttr1_5's 0x9C override is `getPrimLength` too. Needs a member rename (orchestrator); then `igGeometryAttr::getMeta` unguards. `igImageMipMapList` (template) untouched.
- Scripts: `build/alch90/vtdump.py` (original vtable by address, with names), `hdr.py`, `log_append.py`.

## alch94, 2026-11-08
PS2 layer, 3.0.3-020716 `-O4,s -sdatathreshold 1`. No new matches (6889 stays).
- `-lang c` test (ruled): all six PS2-layer units converted mechanically (`extern "C"` dropped, the `extern "C" { }`
  block removed, `typedef struct X X;` for every struct; script `build/alch94/toc.py`). Everything compiled, but the
  build was not byte-identical: one run of 154 bytes, all inside `func_00251E10`. In C mode 3.0.3 copies the 8-byte
  `Ps2RegPair`/`Ps2RegShort4` structs through FPU registers (`lwc1`/`swc1`), the game (and C++ mode) through `lw`/`sw`
  and `lh`/`sh`. No other linked function moved. Switch reverted; the units stay `-lang c++`. So the per-declaration
  `extern "C"` and the `extern "C" { }` block around `func_00251E10` are the matching form for now.
- `func_0025BAB0` (alarm handler) left as asm after three attempts; row in `hard-functions.md`. `Ps2Alarm* volatile
  D_0047D518` (the global itself volatile, not `volatile Ps2Alarm*`) takes it from 55 to 31 diffs: only the loop test is
  left (the game materialises `a == NULL` with `sltu`/`xori` before branching).

## alch92, 2026-11-08
PS2 layer (`alchemy_23DC20` to `alchemy_261EF0`), 3.0.3-020716 `-O4,s -sdatathreshold 1`. Matched 6885 -> 6889, five functions newly linked.
- `func_00251E10` linked. Cause of the misplacement: in C++ mode, 3.0.3 defers a function defined with a per-declaration
  `extern "C"` that contains a struct assignment (one `Ps2RegPair` copy is enough; the 64-bit constant is not involved).
  It is emitted after the next `asm` function (mwccgap's nop placeholder), or at the end of the file in a test with C
  neighbours only. `-lang c`, C++ linkage, and the same definition inside an `extern "C" { ... }` block all keep source
  order (test file `build/alch92/ordtest.c`). The unit now wraps `func_00251E10` in an `extern "C" { }` block: for a ruling.
  The handbook calls this layer plain C, so `-lang c` for the PS2 layer is worth a test (needs the per-function
  `extern "C"` removed or put behind `#ifdef __cplusplus`).
- `func_00260450` (wake-up pass) exact and linked: `volatile signed char _state : 7;` on `Ps2Thread` (alch80-83 ruling)
  plus re-reading `D_0047D6D0[i]` in the loop condition (field re-read; a local `p` gives 2 diffs: the game takes
  `&p->_state` once). The `volatile` also made `func_0025C230`, `func_002603A0` and `func_002603E0` exact; all four unguarded.
- Script: `build/alch92/order.sh UNIT [pattern]` prints a unit object's functions in emit order.

## alch91, 2026-11-08
alchemy_1169E0: 4 exact, unguarded (gates: build OK, 0 WARN/HIT, 4 better, 0 worse; 6885 -> 6889).
- `igPsx2Media::vfunc20(int)`: `igObject::vfunc20(arg); func_0014DFB0(this);`.
- `func_001466F0(igIGBFile*, int* header)`: reads `header[1]` into a local, byte-swaps it through `D_0046FCC8->vfuncC8(&value, 1)` when `_endianSwap`.
- `func_00148600(igIGBFile*)` returning igResult: `_infoListPlace = func_0013BBF0(file, file->_infoList, NULL, 0)` when the info list is not empty. `func_0013BBF0` declared `int (igDirectory*, igObject*, const char* name, int)`: both callers pass a 4th argument 0 that the body never reads.
- `func_001808C0(int value, igElfName* names)`: scan of `{value, name}` pairs ending at a null name, default `D_00427ED0`. `igElfName` is a unit-local struct (name for a ruling).
- igElfFile: `_sectionHeaderStringTable`/`_sectionHeaders`/`_symbolStringTable`/`_symbols` retyped from `unsigned char[4]` to `unsigned char*` (the getters load them as pointers).
- Misses (left as asm): `func_0017FB50`/`func_0017FC20` (igElfFile section/symbol getters, `index <= count`): nested ifs leave 2-3 diffs (the target's out-of-range path has its own `v0 = 0` after a `bltz` with a nop slot); early returns and a ternary were worse. `vfunc68__14igEventTrackerFiPi`: `int c` with `(c & 0x80) == 0` and `if (*value >= 32) return D_0042B278;` fixes the loop shape and the tail; 8 diffs left, register allocation only (target keeps the pointer in `offset`'s a2).
- Blocked by placeholder slots: igDirEntry 0x7C/0x84/0x88/0x8C take the directory (igIGBFile) as an argument (`func_00146D80`, `func_00146E10`, `vfunc7C__9igIGBFileFv`, `func_0014BCF0`, so `vfunc70`); igMedia 0x74 takes the file handle and returns int (`vfunc94__11igMediaFileFv`). Each needs renames of the overrides' mangled names.
- Scripts: `build/alch91/asm.py` (compact asm of unit functions), alch80's tools re-pathed.

## vtab8 (2026-11-08, written at the merge; the lane left no section)
- igGeometryAttr 0x9C is `virtual unsigned int getPrimLength(int)` (declared between vfunc98 and vfuncA0, since declaration order sets the slot); igGeometryAttr1_5 overrides it (`getPrimLength__17igGeometryAttr1_5Fi`, 0x116150).
- `igVisualContext::vfunc2F0` (0x113560) and `igVertexArray::vfunc60` (0x1132C0) moved to their base classes.
- 36 of igPsx2VisualContext's 37 `func_` slots are members now; 1027D0 calls them qualified (`((igPsx2VisualContext*)context)->igPsx2VisualContext::vfuncNN(...)`), matching the target's direct `jal`s. Five parameters had to be `bool` (0x120, 0x1C8, 0x254, 0x340, 0x358): with `int`, five callers lost byte identity. igVisualContext's 0x23C and 0x308 took the real signatures. Left: 0x1D0 (`func_001C30F0`, not called from 1027D0) and `func_00112170`.
- Not run: `unguard_loop.sh` on 1027D0 and 1911B0 (first item of `handoff/vtables.md`).

## alch93, 2026-11-08
alchemy_1169E0: 6 exact (gates: build OK, 0 WARN/HIT, 6 better, 0 worse; 6893 -> 6899).
- igDirEntry 0x7C/0x84/0x88/0x8C retyped `void (igIGBFile* file)`, overrides renamed `...FP9igIGBFile`; igMedia 0x74 `int (void* handle)` (`vfunc74__11igPsx2MediaFPv`); `func_0013B450`/`func_0013B310` `igDirEntry* (igDirectory*, int)`.
- Exact: `func_00146D80`, `func_00146E10`, `func_0014BCF0`, `igIGBFile::vfunc70`, `igIGBFile::vfunc7C` (`int count;` declared before `int i;`), `igPsx2File::vfunc94` (`fioLseek(handle, 0, 1)`).
- Miss: `igMediaFile::vfunc94` (14 diffs, hard-functions row).
- Scripts: `build/alch93/ren1.py` (the slot renames), alch91 tools re-pathed.

## alch97, 2026-11-08
PS2 layer, 3.0.3-020716 `-O4,s -sdatathreshold 1`. Exact and linked (1): `func_00240D00` (layer reset). 6901 -> 6902.
- `func_00240D00`: the 0x180-record clear loop is `i = 0; do { D_00474420[i]._08 = -1; i++; } while (i < 0x180);`.
  A `for` loop gets an entry branch and loads `-1` again for `D_0047A420`; the game has neither. The alch83 form also
  had the last two calls outside the `if`: all three calls are inside `if (a && func_00261340(b, ...))`. Do-while for a ruling.
- `func_0024CF30` (22): `if (!(cur < lim))` is the packet-full test the game compiles to `sltu`/`bnez`; `cur >= lim`
  gives `sltu`/`xori`/`beqz`. 27 functions end with this test and the `D_0047A4D0 ? func_00244560(1) : func_00244ED0(1)`
  flush. Left: the `p + 8` scheduling and the shared `li a0,1`.
- `func_00240E00` (13): the bound `D_0047A420` goes in a local (read once); only the colouring is left.
- `func_0024A260` (43): an extra `nop` between `c.eq.s` and `bc1t` in all three spellings.
- Blocks in `build/alch97/` (`dd_b.txt` exact, `cf_d.txt`, `ee_b.txt`, `ee_e.txt`, `ab_c.txt`).

## vtab9 (2026-11-08)
Same vtables 452 -> 453 of 456 (`build/vtab9/vtfix.py diag`); the 3 left are the template vtables (igImageMipMapList, igCustomStateCollection, igAnimationCombinerList). GATES (before the last unguard): build OK, 4/4, 0 WARN/HIT, 1 better, 0 worse; 6901 -> 6902.
- `unguard_loop.sh` linked 5 getMetas: igGeometryAttr (1027D0); igVisualContext, igVertexArray, igVertexArray1_1, and after the 0x1D0 fix igPsx2VisualContext (1911B0).
- igPsx2VisualContext 0x1D0 (`func_001C30F0`) is `int vfunc1D0(unsigned int, unsigned int, int, int, int, int)` (createTexture with the last argument passed through); igVisualContext's pure slot took the same signature. 0x2F4 returns `int` (render-list handle) in both classes. Build stayed byte-identical.
- `func_00112170` exact in C. Levers: `bool ok;` declared before `int handle` (otherwise handle and ok swap s1/s2); 0x300's result stored in a `bool closed` local before `if (closed && ok)` gives the target's `andi v0,v0,0xff` (testing the call directly drops it; `== true` adds a compare).
- Scripts: `build/vtab9/s1d0.py`, `f112170.py` (the edits), `odiff2.sh UNIT SYMBOL START STOP` (object vs original disassembly), `vtfix.py` (vtab7's, re-pathed).

## alch98 (2026-11-08, written at the merge; the lane left no section)
- igAnimationCombiner add-animation family in `alchemy_1DDC30`: `func_001FEC30` (gets the binding through `animation->getBinding(combiner->_animHierarchy, &binding)`, returns `false` without one, else forwards to `func_001FE720` with the binding as the 8th argument), `func_001FF4A0` (passes a pointer to a local copy of `animation->_priority`, then `false`) and `func_001FF3B0` (7 arguments plus `long blendDuration`, `float startRatio, endRatio`, `long startTime` on the stack; sets the last state of `_animationStateList`) are exact and linked. Lever in `func_001FF3B0`: `int last = list->_count - 1;` then `_data[last]`; a plain `_data[_count - 1]` folds the `-1` into the load offset.
- `func_001FE720` is typed in full and NON_MATCHING (213 of 323 words differ, register allocation only: the target reuses dead argument registers for the pools). `int` for the first branch's translation flag (`bool` adds an `andi` that equiv_check flags). Next step in its row: the pool get as an inline `igObjectPool` member.
- Open: `func_001FF3B0` stores the long 1 at state+0x48, which the header calls `_blendStartTime`; the name may be wrong. `game_32E630.c` declares `func_001FF4A0` as `void` with `s32` arguments.

## alch96, 2026-11-08
alchemy_1169E0: 5 exact (gates: build OK, 4/4, 0 WARN/HIT, 5 better, 0 worse; 6901 -> 6906; unguarded, byte-identical).
- Types: `igMetaObject::_writeProxy` is `igMetaObject* (*)()` (game_340C20's `func_003415C0` drops its `(void *)` cast, its local `func_0015E080` declaration takes that type); igElfFile `_header` is a new `igElfHeader` struct (ELF32 field names).
- Exact: `igMemoryDirEntry::vfunc8C`, `igMemoryDirEntry::vfunc7C` (min as `n = n < remaining ? n : remaining;`; tail `remaining -= place - old; if (place < old) remaining = 0;`), `igObjectDirEntry::vfunc88`, `igObjectDirEntry::vfunc8C` (`int bufferSize = file->_objectBufferSize;` read before the call), `igEventTracker::vfunc68` (`int result; int shift = 0; result = 0;` gives t0/t1 and the init order).
- Misses: `func_0017FB50`/`func_0017FC20` (2 diffs each, `bltz` delay slot; new row), `igMediaFile::vfunc94` (row updated).

## vtab10 (2026-11-08)
Vtables 453 -> 456 of 456 (`build/vtab10/vtfix.py diag`). GATES (item 1): build OK, 4/4, 0 WARN/HIT, 3 better (3 now 100%), 0 worse; 6911 -> 6914.
- The three template vtables were naming and base problems, no new overrides. 0x116590 and 0x2383C0 are the same one-load body as every other `igTObjectList<T>::vfunc58` (they return `igImage::_Meta` and `igAnimationCombiner::_Meta`), so they are the template's member: named `vfunc58__23igTObjectList<7igImage>Fv` and `vfunc58__36igTObjectList<19igAnimationCombiner>Fv` in `config/symbol_addrs.txt` (INCLUDE_ASM lines unchanged; the file name stays `func_ADDR`).
- igCustomStateCollection's original vtable holds `igTObjectList<igCustomState>::vfunc58`, and its constructor's intermediate vtable 0x466FC0 is `__vt__30igTObjectList<13igCustomState>`: its base is `igTObjectList<igCustomState>`, not igObjectList (toolsfix9 correction: `tools/alchemy_meta.py` already derives this base from slot 0x58 of the intermediate vtable; the tracked header was stale because twins1's hand mark (`_name` as `igStringRef`) makes regeneration keep it. The header now has the generator's text plus that one hand line, with `class igCustomState;` instead of the include). The build stayed byte-identical; no template member moved.
- 1027D0's `extern "C"` calls by mangled name: nine (igPsx2VisualContext 0x108, 0x278, 0x290, 0x298, 0x2B4, 0x2BC, 0x368, 0x378, 0x3A8) are qualified member calls now (`build/vtab10/item2.py`). 0x360 stays by mangled name: as a member call its `IG_GFX_ALPHA_FUNCTION` argument is loaded after the context moves to a0 (`lw a1,12(s1)`), the target loads it first (`lw a1,12(a0)`), which the `unsigned int` parameter of the extern declaration gives (igAlphaFunctionAttr::vfunc58, the only byte that broke). Left in that extern block: six non-virtual `func_` functions of igPsx2VisualContext (0x1BD000, 0x1BD340, 0x1BD3B0, 0x1BC9C0, 0x1BE2B0, 0x1C4F20), in no vtable.
- Not done: alch1027 targets 2 and 4-6, `unguard_loop.sh` (no time left after setup).
- Scripts: `build/vtab10/item1.py`, `item2.py`, `vtfix.py` (vtab9's, re-pathed).

## alch99, 2026-11-08
alchemy_1169E0: 2 exact (gates: build OK, 4/4, 0 WARN/HIT, 2 better, 0 worse; 6911 -> 6913; unguarded, byte-identical).
- Exact: `func_0017FB50`/`func_0017FC20` (igElfFile section and symbol getters) as one `&&` condition (`headers != NULL && index >= 0 && index <= count`); nested ifs leave the `bltz` slot filled, the single condition gives the `nop` and the stolen `v0 = 0` in the `beqz` slot.
- Not started: `igPsx2Media::vfunc74` needs `igSemaphore::vfunc7C` as `igResult vfunc7C(bool wait)` (symbol rename `vfunc7C__15igPsx2SemaphoreFv` -> `...Fb`) and `func_00189270` declared returning `igResult`; facts in `docs/game-engine.md`.

## alch100, 2026-11-08
alchemy_1911B0: 2 exact (`func_0019FBC0`, `func_001A7470`), guarded, gates passed (6911 -> 6913).
- `func_0019FBC0`/`func_001A7470` (setup callbacks of igImage and igVertexArray1_1): `func_001681D0(D_00470910, name, alignment)` registers a named alignment in igResource's `_alignmentStrings`/`_alignmentValues` ("ImageData" 0x80, "VertexArrayData" 0x10), `func_0015B730(field, name)` gives the memory-ref field (`k_pImage`, `k_blendWeights`) that alignment (stored at field 0x44, -1 for a null name). `D_00470910` is the `igResource*`. Both callees are in alchemy_1169E0, declared in this unit's head only.
- Slot 0x404 retyped `int vfunc404(int texture, unsigned char* image)` in igVisualContext and igPsx2VisualContext (renamed `...FiPUc` in `symbol_addrs.txt`; `configure.py --split`). igPsx2TexEntry gains `_14` (state), `_20`/`_24` (width/height), `igImage* _34`, `_48`, `bool _51` (data loaded). The igPsx2 body (13 diffs) is left as asm: behav_check reports a false HIT on it (the original's `a3` still holds `D_003F3930` at the 3-argument `vfunc64` call); the C is in the hard-functions row's blocks file. Proposal: a `config/gate_known.txt` entry so the body can go in under NON_MATCHING.
- Scripts: `build/alch100/ren404.py` (the 0x404 retype), blocks in `build/alch100/b/`.

## alch101 (2026-11-08)
alchemy_1DDC30: 1 exact, unguarded and linked (gates: build OK, 4/4, 0 WARN/HIT, 1 better, 0 worse; 6911 -> 6912).
- `func_00208730(igTraversal*, igMorphInstance*)`: igMorphInstance traversal callback. Returns 0 when `_flags & 0x20`, else `func_0021FD90(instance, traversal->vfunc60())` (the time) and `return func_00209FF0(traversal, instance)`. `func_00209FF0` declared `int (igTraversal*, igGeometry*)` after the includes (it tests 0x24 and `_flags & 0x20` first, then walks the attrs).
- `func_001FE720`: the pool get as an inline `igObjectPool::get` member did not move it (213 diffs); reverted.
- `func_00209740` (7 diffs, registers): body `igObject* result = func_00208A10(b, a); func_001D9F90((igMatrix44f*)((char*)b + D_00473030->_offset), (const igMatrix44f*)result); func_00209080(result, b, a);` with `extern igMetaField* D_00473030;`. Left as asm: defuse_check WARNs on the swapped argument moves. Row.
- Scripts: `build/alch101/unguard1.py UNIT NAME OUT` (moves a NON_MATCHING body into a blocks file and leaves the bare INCLUDE_ASM, so `try.sh` can score a guarded function again).

## toolsfix9 (2026-11-08, written at the merge; nothing committed by the lane)
- igCustomStateCollection.h brought to the generator's text (base `igTObjectList<igCustomState>`, forward declaration), keeping twins1's `igStringRef _name`; build byte-identical. `build/toolsfix9/probe_tobjlist.py` (worker_tools) shows all 60 typed object lists resolve.
- Found: a full `tools/alchemy_meta.py` run rewrites 23 headers whose virtuals earlier lanes annotated as `/* C4: func_... (vtabN) */`; that form is not a `HAND_MARK`, so the annotations and some lane signatures would be lost. Do not regenerate headers until that is fixed (queued).

## alch111, 2026-11-08
alchemy_1911B0: 3 new exact, all linked. GATES alch111: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better (3 now 100%), 0 worse, 0 new; matched functions 6957 -> 6960. `tools/unguard_loop.sh`: 3 taken out of the guard, 3 kept (`func_001A2F10`, `igPsx2VertexArray1_1::vfuncA0`, `vfuncF8`), OK byte-identical.
- Exact on the first try: `vfunc214__19igPsx2VisualContextFiii` (texture entry `_0C`/`_10` setter, through `igPsx2TexList::at`), `vfunc280__19igPsx2VisualContextF23IG_GFX_STENCIL_FUNCTION` (a switch with cases NEVER..GEQUAL grouped and ALWAYS apart; its jump table `jtbl_00435790` comes out of the compiler and links in place, no data move needed), `vfunc164__19igPsx2VisualContextFif` (spot cutoff setter; `igPsx2LightEntry` gets `int _88` flags, the padding split).
- `vfuncF8`: typed `void vfuncF8(const igVec4f* color)` and written; 1 diff (operand order of an `or`), row in hard-functions.md. The game's test is `_currentColor == rgb | alpha` (`==` binds first); the C keeps that precedence on purpose. Ruling wanted: is the game's precedence written without parentheses accepted as natural C?
- Retypes (config renames + `configure.py --split`, hand edits tagged alch111 in igVisualContext.h/igPsx2VisualContext.h): `vfuncF8__19igPsx2VisualContextFv` -> `...FPC7igVec4f`, `vfunc164__19igPsx2VisualContextFv` -> `...Fif`. The pointer for slot 0xF8 follows `0x1DC8D0`'s argument; no caller was found to say pointer or reference.
- Not reached: `vfunc3E8` (it is `igResult vfunc3E8(const igPsx2VideoMode* mode)`: returns `D_0042B278` when `_iContextOpen` is 1 or mode is null, else copies the 24 bytes into `_videoMode` and returns `D_0042B270`; igPsx2VideoMode lives in the unit's source, so the retype needs the struct in a header first), `vfunc3F8` (`bool vfunc3F8(int)` over a 191-entry jump table; vfunc3F4 calls it and needs the same parameter), `vfunc154`/`vfunc174` (light position and attenuation setters, larger).
- Scripts and blocks: `build/alch111/` (`docs.py`; blocks `b/a1.txt`, `b/l1.txt`, `b/f2.txt`, `b/f3.txt`).

## alch108, 2026-11-08
alchemy_1911B0: 21 new exact. GATES: build OK, gates 4/4 passed, 0 WARN/HIT, 21 better (21 now 100%), 0 worse, 0 new; matched functions 6932 -> 6953. `tools/unguard_loop.sh`: 21 taken out of the guard (all linked), 2 kept (`func_001A2F10`, `igPsx2VertexArray1_1::vfuncA0`), OK byte-identical.
- `vfunc404__19igPsx2VisualContextFiPUc` exact with alch103's `v1` body (`_20 * _24 * D_003F3930[_00]`) once igPsx2TexEntry's `_20`/`_24` are `unsigned int` (the struct is in the unit's source; 0x1C3100 takes them as unsigned width/height). Its hard-functions row is removed.
- 20 igPsx2VisualContext state setters, all on the first or second try: `vfunc120`, `vfunc1B8`, `vfunc23C`, `vfunc254`, `vfunc270`, `vfunc308`, `vfunc338`, `vfunc340`, `vfunc358`, `vfunc370`, `vfunc380`, `vfunc388`, `vfunc390`, `vfunc398`, `vfunc3B8`, `vfunc3C0`, `vfunc3C8`, `vfunc3D0`, `vfunc3D8`, `vfunc3E0`. Shape: an optional `if (D_0046EAxx) enabled = false;` (an `extern "C" bool` in `.sbss`, read through `$gp`), `if (_field == value) D_counter++;`, the store, then `func_0023DC20`/`func_0023DC70`. Counters read with `ld`/`sd` are `extern long`. vfunc23C: `_bMultiPassNum > 1` gives the game's `slti at`, `>= 2` gives `slti v0` (2 diffs). vfunc398 tests `_depthTestEnable != enabled` again before the store. `vfunc380`/`vfunc3C8` cast the `unsigned` parameter to the field's enum on the store (C++ needs it). The facts are in game-engine.md 2.7.
- `func_001A2F10`: seven more shapes (`build/alch108/var.py` v1..v7), all the same 2 diffs; row updated.
- New externs in the unit (as `@head` blocks): `D_0046EA18`..`D_0046EA3C` flags, counters, `D_003F31F0`, `D_003F31F8`, `D_003F3220`, `func_0023F1C0`, `func_0023EF80`, `func_0023DCD0`.
- Scripts and blocks: `build/alch108/` (`var.py`, `runv.sh`, `docs.py`, `lsown.py`, `t/`; blocks `b/s1.txt`..`s5.txt`, `b/w1.txt`).

## alch105, 2026-11-08
alchemy_1911B0: 1 new exact, `func_001A27B0` (image size calculator, 465 words). Gates: build OK, 4/4, 0 WARN/HIT, 1 better, 6920 -> 6921; `tools/unguard_loop.sh`: 1 taken out of the guard (func_001A27B0, linked), 2 kept, OK byte-identical.
- Levers: the block-size clamps as `bw = bw > 1 ? bw : 1;` (the `if (bw < 2) bw = 1;` form gives 427 diffs: MWCC lays the if out the other way and then merges identical case bodies, 408 words against 465); in the 32/64-byte block cases `bh = height >> n;` comes right after `bw = width >> 2;` and before the clamp, in the 8/16-byte ones after it; the tail is `height * *bytesPerRow` (operand order shows in `mult`). Cases in the reverse of the compare order, block cases end in `return *imageSize;`, plain ones in `break` to the shared tail, `default: return *imageSize;` inside the switch.
- Retype: `igImage::vfuncA4(int* bytesPerRow)` (was a placeholder; `vfuncA4__7igImageFPi` in `symbol_addrs.txt`, then `configure.py --split`). The prototype's last three parameters are imageSize, depth, bytesPerRow; the names in vfunc70 and `func_001A4270` follow.
- Not reached: `func_001A2F10` (still 2 diffs, guarded), vfunc404.

## alch104, 2026-11-08
alchemy_1027D0: no new exact functions. GATES: build OK, 4/4, 0 WARN/HIT, 1 better (0 now 100%), 0 worse; 6919 -> 6919.
- `igVertexArrayLock` (new, in `include/alchemy/igVertexArray.h`): the 0x1C-byte lock request that `func_001A6FF0` zeroes (it returns the struct, a constructor), 0x00 access, 0x04 component, 0x08 first, 0x0C count, 0x10 data, 0x14 stride. igVertexArray slots 0x64/0x68 typed `(igVertexArrayLock* lock, int arg)` (lock/unlock), and igPsx2VertexArray1_1's overrides with them: renamed `vfunc64__20igPsx2VertexArray1_1FP17igVertexArrayLocki` (0x1C6180, asm) and `vfunc68__...FP17igVertexArrayLocki` (0x1C63F0, empty body) in `config/symbol_addrs.txt`.
- `func_00111640` written under NON_MATCHING (14 of 72 words): the length is `sqrtf(v->dot(*v))` against the literal `5e-07f` (it is the gp-relative `D_0046E6A4`); MWCC fuses the sum into `adda.s`/`madd.s`, the target does not. Row in hard-functions.md.
- `igAttrPool::vfunc30`: the aggregate initialiser with the four `getClassMeta()` calls does not inline them and copies a zero block with `lq` (78 diffs). Row in hard-functions.md.
- game_312140's `UnkLock` is the same struct (its `func_001A6FF0` and the device's 0x64/0x68 calls); not merged here.
- Scripts: `build/alch104/hdr.py` (the header and symbol edits), `ins.py`, `rows.py`, `docs.py`, blocks `b1.txt` (vfunc30), `b2.txt` (func_00111640).

## alch102 (2026-11-08)
alchemy_1169E0: 1 exact (`func_00146270`).
- Rename (ruled): `igSemaphore`/`igPsx2Semaphore` slot 0x7C declared `igResult vfunc7C(bool wait)`; `vfunc7C__15igPsx2SemaphoreFv` -> `...Fb` in `config/symbol_addrs.txt`, `configure.py --split`, build byte-identical (gates 4/4, 0 WARN/HIT).
- Exact: `func_00146270` (igPsx2File/igMediaFile helper) `return **func_00145DC0();` with `extern "C" int** func_00145DC0();` (0x145DC0 is a no-argument singleton getter: a 4-byte object at `D_00470958` created on first use).
- `vfunc74__11igPsx2MediaFPv`: 4 diffs (register choice of the handle-pool pointer), left as asm; row in `hard-functions.md`. The C (all forms give the same 4 diffs):
  `_sema->vfunc7C(true); unsigned int* command = (unsigned int*)_commandBuffer; int* receive = (int*)(_commandBuffer + 16); command[0] = ((igPsx2MediaHandlePool*)_handlePool)->_handles[(int)handle]._fd; command[1] = 0; command[2] = 1; func_00189270(_connection, 4, command, 16, receive, 16, 1); int result = *receive; _sema->vfunc74(); return result;` with `struct igPsx2MediaHandle { int _0, _4, _fd; }`, `struct igPsx2MediaHandlePool { int _0, _4, _8; igPsx2MediaHandle* _handles; }` and `extern "C" igResult func_00189270(igPsx2IopRpcConnection*, int, void*, int, void*, int, int);` placed in the function's own block (as an `@head` block it failed with "illegal storage class": `igResult` is not declared yet at the head position).
- `vfunc94__11igMediaFileFv`: no new attempt (time).

## alch128 (2026-11-08)
alchemy_1169E0: 8 new exact, all unguarded and linked (GATES alch128: build OK, gates 4/4 passed, 0 WARN/HIT, 8 better (8 now 100%), 0 worse, 0 new; matched functions 7194 -> 7202; `tools/unguard_loop.sh` twice: 3 then 5 taken out of the guard, 5 kept, OK byte-identical).
- `igNamedPoolTable` is now a unit-local class (`: public igObject`) with its slots 0x54..0xD0 declared from the vtable at 0x460A00 (placeholders except the ones written). The class's vtable is not emitted by our C, so its members link.
- First try: `vfunc0C` (igObject's, then slot 0xC8 for i = 39..0, then `memset` of the records), `vfunc30(bool)`, `vfunc44` (0xBC, 0xD0, the 0xC8 loop, `memset`, 0xAC), `vfunc68(int, const char*)` (`strncpy` 0x7F, terminator, then `func_0015EC00(record->_object84, name)`), `vfunc6C(const char*)` (index by name, -1 for null or empty), `vfunc90(int)` (sets `_flags` at 0xC).
- `vfunc94`/`vfunc9C` (loops over the 40 pools calling their slot 0x70, or 0x74 when the pool's `_refCount & 0x7FFFFF` is 1): exact with an `igNamedPoolRecord* record = _records;` pointer stepped in the `for` header; indexing `_records[i]` gave 26-32 diffs (index multiply instead of the walking pointer).
- vtab2 ruling: alch125's `func_001542E0`, `func_00154320`, `func_00154590` are now `vfunc60`, `vfunc64(igMemoryPool*)`, `vfunc74(igMemoryPool*)` (nothing called the `func_` names). Records are `{ igMemoryPool* _key; char _name[0x80]; void* _object84; 8 bytes }`.
- Renames (`symbol_addrs.txt`, `configure.py --split`): 0x154370, 0x1543F0, 0x1542E0, 0x154320, 0x154590, 0x1558C0, 0x1558D0, 0x155A40, 0x155AB0, 0x155B40, 0x155BA0 to `vfuncNN__16igNamedPoolTable...`.
- Scripts `build/alch128/`: `ed1.py`..`ed3.py` (one-off edits), `ren.py SYMS` (appends try.sh's symbol lines and renames the INCLUDE_ASM names), `docs128.py`; blocks `b/v1..v3`, `b/k1`.

## alch125 (2026-11-08)
alchemy_1169E0: 4 new exact, all unguarded and linked (GATES alch125: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better (4 now 100%), 0 worse, 0 new; matched functions 7150 -> 7154; `tools/unguard_loop.sh`: 4 taken out of the guard, 5 kept, OK byte-identical).
- First try: `igObjectDirEntry::vfunc90(igIGBFile* file)` (`place = file->vfunc64(); size = func_0015FBB0(_ref, place, file, file->_metaObjectListInFile, file->_endianSwap); file->vfunc60(place + size);`), and `func_001542E0`, `func_00154320`, `func_00154590` as `extern "C"` free functions on a unit-local `igNamedPoolTable` (40 `igNamedPoolRecord`s of 0x90 bytes at 0x14: a key word, then a 0x8C name; the lookups return `D_00427ED0` or -1 when not found).
- Renames (`symbol_addrs.txt`, `configure.py --split`): `vfunc90__10igDirEntryFP9igIGBFile`, `vfunc90__16igObjectDirEntryFP9igIGBFile`, `vfunc60__9igIGBFileFPc` (igIGBFile slot 0x60 sets the read place from a `char*`; its body stores it at 0xF8). Header hand edits marked alch125.
- `vfunc160` twins with the ruled inline member of igMemoryPool (`static`, both indices as parameters): `bool` returning the `||` (18 diffs, folds to `slti`/`xori`), `int` returning the `||` (18), `bool` with `if (a >= 64 || b < 64) return true; return false;` (17: both 0/1 stages appear, but ours fills the first delay slot with `slti at` and loads 1 with `daddiu`). Not kept; row updated.
- Not done: `igArenaMemoryPool::vfunc18C` needs `D_00470B60`'s class (slot 0x2C, on the Leave list); `func_00155B40`/`func_00155BA0` are slots 0x30/0x0C of the vtable at 0x460A00 and need that class declared with its virtuals.
- Blocks `build/alch125/b/` (v1..v3); scripts from alch123 (`asm.py`, `owners.py`, `callers.py`, `dis.py`, `targets.py`, `ins.py`), `ed1.py`, `docs125.py`.

## alch123 (2026-11-08)
alchemy_1169E0: 5 new exact, all unguarded and linked (GATES alch123: build OK, gates 4/4 passed, 0 WARN/HIT, 5 better (5 now 100%), 0 worse, 0 new; matched functions 7105 -> 7110; `tools/unguard_loop.sh`: 5 taken out of the guard, 5 kept, OK byte-identical).
- First try: `igMediaFile::vfunc80`, `igPsx2File::vfunc80` (ungetc), `igObjectDirEntry::vfunc80(bool)` (two calls in `if`/`else`).
- `igSymbolTable::vfunc58(int count)` (returns `igResult`): exact with the in-capacity arm first (`if (size <= symbols->_capacity) count = size; else func_0013A480(...)`); the grow arm first puts the blocks the other way round.
- `igSymbolTable::vfunc70(unsigned int address)`: exact with `int capacity = _hashCapacity;` read first, `unsigned int increment` read inside its `if`, and one `index = 0` result; the fields-only form swaps two registers (6 diffs), an `||` early return gives 17.
- `igArenaMemoryPool::vfunc160`/`igMallocMemoryPool::vfunc160(igMemoryPool* other)`: 9 to 18 diffs in four spellings, not kept (row).
- Renames (`symbol_addrs.txt`, `configure.py --split`): igFile slot 0x80 is `int vfunc80(int c)` in igFile, igMediaFile, igPsx2File, igMemoryFile (`...Fi`); igSymbolTable `vfunc58__13igSymbolTableFi`, `vfunc70__13igSymbolTableFUi`; igDirEntry slot 0x80 is `void vfunc80(bool useTypeMeta)` in igDirEntry, igMemoryDirEntry, igObjectDirEntry (`...Fb`); igMemoryPool slot 0x160 is `int vfunc160(igMemoryPool* other)` in igMemoryPool, igArenaMemoryPool, igMallocMemoryPool. Header hand edits marked alch123.
- Blocks `build/alch123/b/` (v1..v6, k1, k2); scripts copied from alch120 (`asm.py`, `owners.py`, `callers.py`, `dis.py`, `targets.py`, `docs.py`).

## alch120 (2026-11-08)
alchemy_1169E0: 12 new exact, all unguarded and linked (GATES alch120: build OK, gates 4/4 passed, 0 WARN/HIT, 12 better (12 now 100%), 0 worse, 0 new; 7057 -> 7069; `tools/unguard_loop.sh`: 12 taken out of the guard, 5 kept, OK byte-identical).
- First try: igArenaMemoryPool `vfunc0C`, `vfunc74`, `vfunc78`, `vfunc9C`, `vfunc17C`, `vfunc180`, `func_0017BA70`; `igPsx2File::vfunc78`, `vfunc7C`; `igElfFile::vfunc54`.
- igMallocMemoryPool `vfuncCC`/`vfuncD0`: a `total = count * size` local gives 8 register diffs; writing `count * size` twice (or declaring `block` before `total`) is exact. Kept the twice-written form.
- Type changes: `igArenaMemoryPool::vfunc17C`/`vfunc180` return `igResult`; `vfunc7C` returns `int` in igFile, igMediaFile, igPsx2File, igMemoryFile (hand edits marked alch120). No renames needed (return types only).
- Skipped, need a symbol rename for new parameters: `igPsx2File::vfunc80`/`igMediaFile::vfunc80` (ungetc(c)), `igArenaMemoryPool::vfunc160`(pool)/`vfunc18C`, `igObjectDirEntry::vfunc80`/`vfunc90`, `igSymbolTable::vfunc58`/`vfunc70`.
- Blocks `build/alch120/b/` (v1..v8, k1); scripts `owners.py`, `asm.py`, `targets.py` (from alch113/alch119), `docs.py`.

## alch126 (2026-11-08)
alchemy_1DDC30: 6 new exact, all unguarded and linked (final GATES alch126: build OK, gates 4/4 passed, 0 WARN/HIT, 6 better (6 now 100%), 0 worse, 0 new; 7150 -> 7156; `tools/unguard_loop.sh` after each gates run, OK byte-identical).
- First try: `func_00202E40`/`func_0021E160` (`extern "C" igRef<igVertexArray> f(igGeometryAttr*)` returning `_vertexArray`, and `_indexArray`: the hidden return pointer and igRef's copy constructor give the target), `func_0021B260` (`igStringRef f(igStringRefList*)` returning `((igStringRef*)list->_data)[0]`; the unit now includes `igStringRefList.h`), `func_0020DB70` (igCompileTraversal's function for igCompiledGraph: `if (graph->_compiledList->_count > 0) graph->vfunc74(); if (func_0022ED40(traversal, graph) == 2) return 2; return 0;`), `vfuncA4__19igVertexArrayHelperFP14igGeometryAttr`.
- `func_002039C0` (igBoundingBoxesMaker): exact with the `x = y = z = 3.4028235e+38f` chains of `func_001D5060` and an `igAABox* skinnedBox` local for the second box (without it MWCC reloads `_skinnedBox` for the max chain, 14 diffs). `func_00203960`'s parameters are now `(igBoundingBoxesMaker*, igObject*)`.
- Signature changes (hand edits marked alch126): igGeometryAttr/igGeometryAttr1_5 slot 0x94 `void vfunc94(IG_GFX_DRAW primType, unsigned int numPrims, unsigned int offset)`, igVertexArrayHelper `vfuncA4(igGeometryAttr*)` and `vfuncB0(igIndexArray*)`; `symbol_addrs.txt` renames for 0x110EF0, 0x234ED0, 0x234F60, `configure.py --split`.
- `vfunc94__10igGeometryFv`: three more loop forms, all 34 diffs (row updated); not kept.
- Not written: `func_0021CE00` (owner of the 0x74 list unknown), `func_00220BB0` (owner unknown: 0x34 igMorphSequence*, 0x2C igFloatList*), `vfunc58__15igShaderFactoryFv` (needs the override's return type).
- Scripts `build/alch126/`: `own.py`, `sa.py` (from alch121), `docs.py`; blocks `b1.c`..`b4.c`.

## alch121 (2026-11-08)
alchemy_1DDC30: 8 new exact, all unguarded and linked (final GATES alch121: build OK, gates 4/4 passed, 0 WARN/HIT, 8 better (8 now 100%), 0 worse, 0 new; matched functions 7057 -> 7065; the first run had 1 equiv_check WARN on `igGeometry::vfunc94`, whose body was then taken out; `tools/unguard_loop.sh`: 9 taken out of the guard (also alch-era `getMeta__23igAnimationCombinerListFv`), 8 kept, OK byte-identical).
- First try: `func_001DDC30` (the unit's module-init flag, `static bool sModuleInitialised;` lands at 0x46EA64, the first word of the unit's `.sbss`, and links byte-identical), `func_00207860` (`(igCommonTraversal*, const igMatrix44f*)`: copies the view matrix to `_viewMat` with `0x1D9F90` and its inverse to `_viewMatInv` with `0x1DB2E0`; the game calls it from `0x2A9CD0`), `func_00203960` (`igAABox::instantiateFromPool(NULL)`, then `0x2039C0(a, b, box)`, returns the box), `func_00224700` (owner unknown, `(char*, char*)`), `igSkeleton::vfunc60` (bone name or `""`), `igSkeleton::vfunc74`, `igCommonTraversal::vfunc6C` (sets `_sorter`, counted).
- `igTransformSequence1_5::vfuncB4(int index, const igVec3f& value)`: exact with the three components read into locals declared `z`, `y`, `x` (the game loads z first); a direct copy gave 9 diffs, locals in x/y/z order 4 (register swap). Ruling asked: is the z-first declaration order acceptable (it is the declaration lever), or should it be an inline `set(x, y, z, w)` on igQuaternionf (MWCC evaluates arguments right to left; not tried)?
- `igGeometry::vfunc94` (triangle count over `_attributes`: `_numPrims` for triangles, `_numVerts - 2 * _numPrims` for strips): 34 diffs in three spellings (for loop, `n` local, `switch`), the game has a `0 < count` guard before a rotated loop with the constants hoisted into it; equiv_check WARNs on that guard, so the body is not kept (row).
- Type changes (hand edits marked alch121): `igAnimationHierarchy::vfunc60`/`vfunc74` and igSkeleton's (`const char* vfunc60(int index)`, `int vfunc74(int index, int n)`), `igTransformSequence::vfuncB4`/igTransformSequence1_5's, `igCommonTraversal::vfunc6C(igSorter*)` with `_sorter` now `igRef<igSorter>`, `igGeometry::vfunc94` returns `unsigned int`. `symbol_addrs.txt` renames for 0x2374D0, 0x237760, 0x227D60, 0x237C10; `configure.py --split`. The unit now includes `igGeometryAttr.h`.
- Most of the unit's 16- and 128-byte targets are `igRef<T>` constructors/destructors (`sw zero; return a0` and release-then-delete) and the 0x2383xx run is template members; the pool `instantiateVtable`s (176 bytes) are hard-functions row 59.
- Scripts `build/alch121/`: `own.py` (bare INCLUDE_ASM <= 200 bytes with an owner guess, sorted by size, writes `owners.tsv`), `sa.py` (compact asm), `docs.py`; blocks `b1.c`..`b5.c`, `k1.c`, `k2.c`, `nm1.c`.

## alch119 (2026-11-08)
alchemy_1169E0: 19 new exact, all unguarded and linked (GATES alch119: build OK, gates 4/4 passed, 0 WARN/HIT, 19 better (19 now 100%), 0 worse, 0 new; 6984 -> 7003; `tools/unguard_loop.sh`: 19 taken out of the guard, 5 kept, OK byte-identical).
- First try: the igSymbolTable/igStringTable/igEventTracker capacity setters (`func_0016CE90`, `0016CEA0`, `0016C4C0`, `0016C4D0`, `0013FDF0`), the pool lock/unlock helpers (`func_0017C3A0`, `0017C3E0`, `0017C410`, `001814F0`, `00181530`, `00181570`, `001815A0`), `func_0016C5F0`, `func_00145FA0`, `func_0016C8A0`, `func_0017F610`, `func_00187EB0`. All are `extern "C"` free functions with a typed first parameter.
- `func_00146000`: exact with `if (strchr(path, '/') == NULL && strchr(path, '\\') == NULL) return false; return true;` (two `if`s returning true, or one `||` return, put the blocks the other way round).
- `func_0017F5E0`: exact with a plain `unsigned short` temporary written through `((unsigned char*)&swapped)[i]`; a 2-byte union sits at sp+12 instead of sp+14.
- `func_0017F750`: 24 diffs, not kept (row): the target keeps a1/a2 live across calls to the leaf swaps.
- Blocks `build/alch119/b/` (v1..v4, k2); scripts copied from alch113 (`owners.py`, `asm.py`, `callers.py`, `dis.py`).

## alch116 (2026-11-08)
alchemy_1169E0: 4 new exact, 6 unguarded and linked (gates: build OK, 4/4, 0 WARN/HIT, 4 better, 6976 -> 6980; `tools/unguard_loop.sh`: 6 taken out of the guard, 5 kept, OK byte-identical).
- `vfunc08__11igPsx2MediaFv`, `vfunc0C__11igPsx2MediaFv`, `func_0018A3B0` (read RPC, now `int`): exact on the first try. The pool structs moved before `vfunc08` (`movepool.py`).
- `vfunc30__11igPsx2MediaFb`: exact with `if (D_00470C80 == 0) { ... } else { ... }` (the `!= 0` order puts the blocks the other way round). Needed `igSemaphore`/`igPsx2Semaphore::vfunc54` as `igResult` (hand edits marked alch116).
- alch113's `vfunc68`/`vfunc6C` unguarded and linked.
- `func_00189B90`: 169 diffs, not kept (row). The handle entry's `_path` is now `igStringRef`.
- Not tried: vfunc5C's last attempt, `vfunc94__11igMediaFileFv`, owner groups. Scripts `build/alch116/` (`movepool.py`, `docs.py`, blocks `b/v1`, `v2`, `v4`).

## alch113 (2026-11-08)
alchemy_1169E0: 2 exact, still guarded (the unguard loop was not run: out of time). GATES alch113: build OK, gates 3/4 passed (failed: defuse_check, 1 WARN, the vfunc5C register permutation), 3 better (2 now 100%), 0 worse; 6964 -> 6966.
- `vfunc68__11igPsx2MediaFPvPvi` (`int vfunc68(void* handle, void* buffer, int size)`, blocking read: `func_0018A3B0(this, handle, buffer, size, NULL, 3, GetThreadId(), &result)` then `SleepThread()`) and `vfunc6C__11igPsx2MediaFPvPviPvi` (`void vfunc6C(handle, buffer, size, void* callback, int data)`, the same call with the caller's callback/data and no result): exact on the first try. Headers igMedia.h/igPsx2Media.h (alch113 tags), `symbol_addrs.txt` renamed, `configure.py --split`.
- `vfunc5C`: 19 -> 14 diffs with all locals declared at the top in reverse order (row updated).
- Blocks `build/alch113/b/v10..v30.txt`; `mk5c.py` makes the vfunc5C variants.

## alch110 (2026-11-08)
alchemy_1169E0: 4 exact, all unguarded and linked (gates: build OK, 3/4, 1 WARN in `game/game_2D2310` `func_002D4DB0` 91.64% -> 91.50%, a unit this lane did not touch; 5 better, 6936 -> 6940; `tools/unguard_loop.sh`: 4 taken out of the guard, 5 kept, OK byte-identical).
- `vfunc54__11igPsx2MediaFv` (now `int vfunc54()`), `vfunc58__11igPsx2MediaFi` (`void vfunc58(int index)`), `vfunc64__11igPsx2MediaFPvPCvi` (`int vfunc64(void* handle, const void* buffer, int size)`), `vfunc70__11igPsx2MediaFPvii` (`int vfunc70(void* handle, int offset, int whence)`), all with the pool struct and its `get(index)`. Lever for 54/58: the free count changes in its own statement (`index = _free[_freeCount - 1]; _freeCount--;` and `_free[_freeCount] = index; _freeCount++;`); `--`/`++` inside the subscript reorders the store.
- `vfunc5C__11igPsx2MediaFiRC11igStringRefi` (`igResult vfunc5C(int index, const igStringRef& name, int mode)`): 19 diffs under NON_MATCHING, a register permutation (name/mode params in s0/s1 swapped, so entry/path/send land in other registers). Needed `igStringRef`'s copy constructor (new in `igObject.h`, counts the reference): the name is passed by value to `0x189B90`. The send size must be two statements (`size = strlen(path) + 5; size = (size + 15) & ~15;`), one expression folds 5 + 15.
- Type changes: igMedia/igPsx2Media slots 0x54, 0x58, 0x5C, 0x64, 0x70 (hand edits marked alch110); `symbol_addrs.txt` renames for 58/5C/64/70; `configure.py --split`. The pool struct moved before `vfunc54`; entry words are `_path` (char*), `_mode`, `_fd`.
- Blocks `build/alch110/b/v1.txt`..`v6.txt`; `mv.py`, `put5c.py`, `docs.py`.

## alch107 (2026-11-08)
alchemy_1169E0: 2 exact, both unguarded and linked (gates: build OK, 4/4, 0 WARN/HIT, 2 better, 6931 -> 6933; `tools/unguard_loop.sh`: 2 taken out of the guard, 4 kept, OK byte-identical).
- `vfunc74__11igPsx2MediaFPv` (alch102's 4 register diffs): the lever was an inline accessor on the handle pool, `igPsx2MediaHandle* get(int index) { return &_handles[index]; }`, called as `((igPsx2MediaHandlePool*)_handlePool)->get((int)handle)->_fd`. The pool pointer becomes the inline's argument, so it lands in `a1` as in the target. Reading the fd into a local first, or the entry into a local, or the pool into a local, all match too once the accessor is used.
- `vfunc60__11igPsx2MediaFPv` (new, exact on the first try): `int receive; _sema->vfunc7C(true); func_001893F0(_connection, 3, pool->get((int)handle)->_fd, &receive, 1); _sema->vfunc74();` with `extern "C" igResult func_001893F0(igPsx2IopRpcConnection*, int command, int value, int* receive, int wait);` in its block.
- Type change: `igMedia::vfunc60` and `igPsx2Media::vfunc60` are `void vfunc60(void* handle)` (hand edits marked alch107); `vfunc60__11igPsx2MediaFv` -> `...FPv` in `config/symbol_addrs.txt`, `configure.py --split`. igMedia has no other subclass in `include/`.
- The pool structs `igPsx2MediaHandle`/`igPsx2MediaHandlePool` are now unguarded file-scope types placed before `vfunc60` (layout from `vfunc58`, see `game-engine.md`). The `hard-functions.md` row of `vfunc74` is removed.

## alch103, 2026-11-08
alchemy_1911B0: 0 new exact; 3 unguarded and linked (gates before the loop: build OK, 4/4, 0 WARN/HIT, 6919 -> 6919; `tools/unguard_loop.sh`: 3 taken out of the guard, 1 kept, OK byte-identical).
- Unguarded: `func_0019FBC0`, `func_001A7470` (alch100) and `getMeta__23igCustomStateCollectionFv`. Still guarded: `igPsx2VertexArray1_1::vfuncA0` (data).
- `vfunc404__19igPsx2VisualContextFiPUc`: four more spellings of the size product (`_20 * _24 * D[_00]`, width/height locals, `size = _20 * _24; size *= D[_00];`, a `static inline` bytes-per-pixel helper) all give the same 13 diffs; ours always loads `_00` and the table first. Row updated; still asm.
- `func_001A2F10` (format to bit counts): 2 diffs, kept under NON_MATCHING (gates after: build OK, 4/4, 0 WARN/HIT, 1 better). The lever was `return` at the end of every case instead of `break` (230 -> 2 diffs: with `break` MWCC merges case bodies and fills compare delay slots). Left: the default branch to the epilogue. Row updated; the bit-count table is in `game-engine.md`.
- Blocks: `build/tools-shared/worker_tools/alch103/b/` (`v1.txt`..`v4.txt` vfunc404, `f2f10.txt`).

## cpatch4, 2026-11-08
The game and the runtime build with `2.3-991202-ra_sd-k25-ge-hl-df-pl` (cpatch3's port of 2.3.3's `dividefix` and `padloop`, made by `tools/download_tools.py`; `config/cflags.txt`'s three game lines too): byte-identical, 6,919 to 6,930 exact, 11 gained and linked, none lost, 63 better and 30 worse; 27 gate fingerprints moved, `func_0038FBE0` got a defuse entry. Scripts: `build/cpatch4/` (`ug_all.sh` runs the unguard loop over units, `edit_hf.py`, `refingerprint.py` from cpatch3).

## toolsfix10 (2026-11-08)
- `tools/alchemy_meta.py`: `HAND_MARK` also takes a lowercase lane tag in parentheses inside a one-line comment (`/\*[^*\n]*\((?-i:[a-z]{3,}\d+)[;,)]`, as in `/* C4: func_00169F50 (vtab2) */`, `(vtab5; returns 0/1)`, `(game3)`). A full `--out` run before the change wrote no comment matching it. After the change a plain run keeps all 23 headers toolsfix9 listed (311 kept, generated versions in `build/alchemy_meta/include/alchemy/`); `git status -s` showed only the tool itself changed, and the fresh build printed the OK line. Headers may be regenerated again.

## alch106 (2026-11-08)
alchemy_1DDC30: 0 new exact. GATES (after func_00209740 went in): build OK, 3/4 (defuse_check: 1 WARN, func_00209740), 0 HIT, 1 better, 0 worse; 6920 -> 6920.
- `func_00209740`: alch101's body back under NON_MATCHING (7 diffs, a consistent s1/s2 swap of the two parameters). Also tried a `node = b` copy and the matrix in a `static inline` helper: same 7 diffs. The defuse_check WARN is a false positive (every call reads the same values); gate_known proposal in `handoff/alch106-gate-proposals.txt`. It is a callback in the `{func, 0}` pair table at 0x3F6784.
- `func_00203180`: its node class is the one whose meta is the unnamed bss pointer `D_00473000` (tested with `func_00160B00` in `func_00203400` before both calls; also read by `func_00207370`, `func_0020C020`, `func_0020C600`, `func_0021E930`). No registration in this unit, so the class is still unknown; not written.
- Blocks: `build/alch106/v1.c` (the kept body), `v2.c` (inline helper), `v3.c` (local copy); `docs.py` (these doc edits).
- `func_00204FC0`: written under NON_MATCHING (10 diffs, light and type temporaries in a1/a2 swapped); the owner is still unknown, so `(char* object)` like its neighbour `func_00204BE0`. The light at 0x88 is an `igLightAttr` (`_lightType` 0x0C, `_cachedPosition` 0x74, `_cachedDirection` 0x80). GATES after: build OK, 3/4 (only the func_00209740 WARN), 2 better. Blocks `v4.c` (kept), `v5.c`, `v6.c`.

## game30, 2026-11-08
First game lane on cpatch4 (`2.3-991202-ra_sd-k25-ge-hl-df-pl`). Near-miss map: 110 written game functions at 97% or more. Functions the switch left register-only that rows had down as known difference 21 or loop padding: `func_002C1690`, `func_003255E0`, `func_0038FBE0`, `func_00367350`, `func_00341CB0`.
- `func_002C1690` exact and out of its guard (byte-identical build): `f32 value = (s16)((op[1] << 8) | op[0]); value /= 10.0f;`. The one-expression form converted straight into `$f12`; the game converts into `$f1` and divides into `$f12` (variable reuse, accepted).
- `func_002C21E0` exact with the same lever: `f32 angle = preset->angle; angle = 3.141592f * angle / 180.0f;` puts the loaded angle and the product in one register (`$f1`, pi in `$f2`), where `3.141592f * preset->angle / 180.0f` swapped them. Worth trying on every float near miss whose only difference is an `$fN` pair around a load and its first operation.
- `func_003255E0`, `func_0038FBE0`, `func_00367350`, `func_00341CB0`: one to three spellings each, no change; rows updated with what is left.
- `build/game30/fdiff.py` (game25's) scores a body in place; `tools/lane/try.sh` reports "missing" for a function already under `NON_MATCHING`.
- GATES game30: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (2 now 100%), 0 worse, 0 new; matched functions 6931 -> 6933.

## game31, 2026-11-08
Second lane on the `game_2BFB00` float rows and four other register near misses.
- `func_002C0920`, `func_002C2B50` exact and linked: the two `u16` call operands read into locals (`u16 time = (op[7] << 8) | op[6]; u16 mode = ...;`) before the vector is built. With the operands inline in the call, ours loaded them after the floats; the game loads them right after the first pair of bytes and schedules the `cvt.s.w` without a `nop`. Same shape as `func_002BFB00`'s locals.
- `func_002C1B50` exact and linked: the same locals, then per component `f32 x = (s16)(...); pos.x = x + actor->cur.pos.x;` (the conversion as the left operand of `add.s`; written inline, both operand orders gave `actor + conv`), and `pos.y = 0.4f + pos.y;` (puts the constant in `$f1`, as the game has it). The three locals declared together were hoisted and scheduled differently (60 diff).
- `func_002C1840`: 73 -> 3 with the locals; only the `pos.x += cam x` registers are left.
- `func_002C1410`, `func_002C1340`, `func_002DCDD0`, `func_0031C5A0`, `func_00367350`: two or three spellings each, no change; rows updated. `func_002C1A30` is known difference 7 (inline `trunc.w.s` where 2.3 calls `fptosi`).
- Ruling asked: `pos.y = 0.4f + pos.y;` (constant-first sum where `+=` swaps the registers).
- GATES game31: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better (3 now 100%), 0 worse, 0 new; matched functions 6936 -> 6939. `tools/unguard_loop.sh game/game_2BFB00`: 3 out of the guard, byte-identical.

## game41, 2026-11-09
The 2.3 register rule (reread4) on the guarded game bodies `callidx.py` lists and on bare `INCLUDE_ASM` handlers that look up an actor from `func_0032E310` (`build/game41/bareidx.py` lists them by size).
- `func_003B7950` (9 diff): `s32 index = func_0032E310(op[0], 0);`, `u8 flag = op[1];`, then `actor`: exact. With `u8 index` the `andi` the game lacks comes back.
- `func_003A60C0` (15): an `op` pointer and `s32 index = func_0032E310(op[1], 0);` before the `func_002B03F0` call (the call result inline in the argument list put the chain before the `D_005033A0` load): exact.
- New C in `game_3A63C0`, all exact and linked: `func_003A8F70` (jump when `func_00393150` holds; a `return 1` in each arm), `func_003A9BC0` (script call when `func_0039A4C0` holds, the return address pushed on `D_0048FD40.stack`), `func_003A63C0` (stage entry `op[0]`, 0xFF for `D_004FE910`, attached to the actor and moved to 2 below its height). In `func_003A63C0` the operand local had to come after `actor` (the opposite case of the rule: our load in `$a0`, the game's in `$v1`, so the game's load came after the chain).
- `func_003AA0C0`: 1 diff, known difference 1 (`slti` on the `u16` `D_004934D0.unk12`); NonMatching, gate WARN to be listed. `UnkMenuState` gets `u16 unk12` at 0x12.
- `func_003A9260`: best 6 diff (`andi 0xFF` before `blez`); the body gave a gate WARN, so it stays assembly with a row.
- The other `callidx.py` bodies (`func_002D2310`, `func_002D62F0`, `func_002E0DA0`, `func_002F8760`, `func_002F9210`, `func_003429F0`, `func_00349300`, ...) are loop, `div1` or structure diffs, not this rule.
- GATES game41: build OK, gates 3/4 passed (failed: equiv_check), 1 WARN/HIT (`func_003AA0C0`, known difference 1), 6 better (5 now 100%), 0 worse, 0 new; matched functions 7376 -> 7381. `tools/unguard_loop.sh` on `game/game_3A63C0` (3 out), `game/game_3B1960` (1), `game/game_39B9F0` (1): byte-identical.

## game45, 2026-11-09
game43's leftovers (chain game43).
- `game_2BFB00`: the unit's `UnkBoard` has `cells` at 0x30 (a local `UnkCamCell` view, 16 bytes, `s8 height` at 0x0C; including `board.h` clashes with its `UnkBoardView *D_005033A0`). `func_002C26B0`, `func_002C2630` and `func_002C25C0` take `igVec4f *`: the copy in `func_002C25C0` is igVec4f's member-wise copy constructor (a `UnkCamVec` struct copy batches the four `lwc1` first, 24 diff). `func_002C26B0` unchanged in code.
- `func_002C25C0` NonMatching, 1 diff: the `addu` takes `index*16, cells` (game `cells, index*16`) in every pointer spelling (call inline, `s32`/`u32 cell` local, `cell[board->cells]`, `board->cells + cell`, a `cells` local after the call). A by-value return (`igVec4f func_002C26B0(igVec4f)` with `const igVec4f &` for 2630/25C0) gives the game's `addu` order but passes `&ret` (game `$v0`) and swaps the slots, 8 diff. Row updated.
- `func_002C24B0`: by-value return 20 diff, by-value argument with an `out` local 19 diff (the argument copy highest); stays assembly.
- `func_003A7EF0` (game_3A63C0) NonMatching, 3 diff, all known difference 1 (`slti` on the `u8` level for 3, 6, 8): the tier mapping needs its own `u16 card` with an `else card = id;` arm (without it the `id` register carries the result, 11 diff); `D_0041AB90` viewed as `UnkCardDef` (`u16 unk00 : 12; u16 kind : 3;`, as game_35A5E0); the jump adds `(s16)(op[2k + 1] << 8 | 2k + op[2k])`. The equivalence gates pass it without a WARN.
- Not done: `func_003AA1D0` (the same tier mapping, then the record's halfword bits 4-11 compared with 5 and the owner byte picking `D_004FEA30` or `D_00500E30` into `D_00503234`; it reads `D_0041AB90` as an 8-bit field at bits 4-11, which needs a second view or a field split).
- GATES game45: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (0 now 100%), 0 worse, 0 new; matched functions 7408 -> 7408.
- Scripts in `build/game45/`: `t3.sh` (several try blocks, one score line each), `putnm.py` (a blocks file in as NON_MATCHING bodies), `row.py`, `docs45.py`; blocks `a1`-`a6`, `b1`, `c1`, `d1`-`d3`.

## game43, 2026-11-09
Bare call-index handlers from `bareidx.py`, with the battle card record worked out.
- `UnkBattleCard` (10 bytes at `D_0048FDE0 + 0x198`): the halfword at 6 starts with `level : 4` and `flag4 : 1` (the old `unk6_0 : 6`; written with `lbu`/`sb` and masks 0xF/-0x10 and 0x10/-0x11, the narrowed access MWCC gives a `u16` bit-field that fits a byte); the byte at 3 is `exp`. `func_002D7320` reads `.level` now (was `unk6_0 & 0xF`).
- Exact and linked (`game_3B1960`): `func_003B7860` (`s32 index` call local, then `cards[index]` used directly, `actor` local assigned after the card writes), `func_003B3080` and `func_003B4BE0` (an `UnkActor *actor;` local: without it `0x130` folds into the `D_004FEA30` address, 2 diff). `func_003B4BE0` tests `index < 16` twice, as the game does.
- `func_003B43A0`: 1 diff, known difference 1 (`slti` on the `u8` index); NonMatching, gate WARN fp `ca139c306d5e` to be listed.
- `func_002C24B0`/`func_002C25C0`: the `func_002C26B0` copies are pointer calls (the game hands `$v0` on); best 9 and 1 diff, not committed; row in `hard-functions.md`.
- Not tried: `func_002D0BF0` (igRef and `func_00160B00` cast, Alchemy refcount), `func_003A7EF0` (the id 0x115 tier mapping as in `game_34A070`, then a 3-bit field of `D_0041AB90` byte 1 bits 4-6 indexing a 2-byte jump table whose low byte gets `2 * kind` added before the `or`).
- GATES game43: build OK, gates 3/4 passed (failed: equiv_check), 2 WARN/HIT, 5 better (3 now 100%), 0 worse, 0 new; matched functions 7396 -> 7399. WARNs: `func_003B43A0` (known difference 1) and `func_002D7320` (its listed finding unchanged, new fp `89a931324c45` from the `.level` spelling). `tools/unguard_loop.sh game/game_3B1960`: 3 out of the guard, byte-identical.

## game42, 2026-11-09
Allocator dumps of the reread4 open register swaps (`build/game42/dd.sh`, reread4's script with the lane's paths).
- `func_002E61A0` exact and linked: `s32 z = (s8)op[3];` declared after `x`. `op` here is a temporary (`v40`), coloured after the operand loads; with `z` loaded second its load overlaps `op`'s later uses, so `op` cannot take `v0`. Loaded last, `z` ends `op`'s life and both share `v0`, as in the game. game19's three load orders predate cpatch4.
- Numbering, from the dumps: user locals are numbered in reverse declaration order (first declared highest, so coloured first); compiler-made variables (a propagated initialiser re-created by CSE, a loop-invariant load, a shared constant) are numbered below them and coloured after. Temporaries are numbered above all of them in code-selection order.
- `func_00389CB0`: the three saved values are `op` `v33`, `side`, `target` (reverse declaration). `op` is always the lowest, whatever its declaration place or with no `kind` local: propagated and re-created. The game needs it in `$s0` (highest). Row updated.
- `func_003842E0` (and `func_00384200`): the address `addu` (`v44`) is already numbered and coloured before the sum (`v43`); it is after the sum's `sw` in the pre-allocation order, so they do not interfere and the sum takes `v1`. Five spellings (no `side` local, `op += side` after the store, `u8 side` with `* 2` at each use, the bytes read first, the bytes in the other order) leave the order. Reading the bytes first keeps the loads before the store in the final code, so the game's loads really follow it. Row updated.
- `func_002B5E80`: the hoisted `D_0048F82C` is a CSE variable `v34`, below `slot` `v36` and `i` `v35`; the game colours it first. `while`, `D_0048F82C >= i`, a `node` local: same; a `count` local adds an entry test. Row updated.
- `func_00367350` (FPR): the shared 128.0f is temporary `v38`, coloured before `left` (`v35`), so it takes `$f1`; an `f32 scale` local is propagated, `right` declared first only swaps the two locals' numbers. Row updated.
- `func_0030F5A0`: `start + data` spelling, same 1 diff (known). `func_002E09D0` looked at: as its row.
- GATES game42: build OK, gates 4/4 passed, 0 WARN/HIT, 1 better (1 now 100%), 0 worse, 0 new; matched functions 7376 -> 7377. `tools/unguard_loop.sh game/game_2E2C60`: 1 out of the guard, byte-identical.

## game44, 2026-11-09
Guarded near misses with the 2.3 register dumps (chain game42). No function exact.
- `func_002B5E80`: `D_0048F810` and `D_0048F82C` are one 0x30-byte block-heap object (address passed to `func_002B78D0`, which fills 0x0-0x28); declared `UnkTrackHeap` (`slots`, `last` at 0x1C). Relocations still resolve to `D_0048F82C`. Codegen unchanged (10 diff), also with a `heap` pointer local.
- `func_00389CB0`: 7 -> 2 words. `u8 *op = D_0048FD40.code;`, then `op += D_0048FD40.pos;` ahead of the `side`/`target` assignments keeps `op` a user variable in `$s0`; left: the `code` load lands in `$s0` directly (game `$v1`). Single-definition forms are propagated again.
- `func_00367350`, `func_003255E0`: FPR dumps show colouring by highest number first; the game colours the variable (`left`, the first u32 conversion) before the constant temporary. A float constant local is propagated in both. Rows corrected (00367350: game constant `$f2`, `left` `$f1`).
- `func_002E0A80`: the game's `slt $at; bnez` is the `blt` pseudo; every `if` form branches on the negated compare and `ge_vreg` gives `$v0`. `!(p < m)` folds to `>=` as well; the patch keeps `$at` only for a lowered `<`/`<=`, so a C shape is still possible (row).
- GATES game44: build OK, gates 4/4 passed, 0 WARN/HIT, 1 better (0 now 100%), 0 worse, 0 new; matched functions 7396 -> 7396.
- Scripts in `build/game44/`: `dd.sh`, `sub.py`, `fdiff.py` (game42's, lane paths), `docs44.py`, try blocks `c1.c`-`c7.c`, `m0.c`, `m5.c`, `p0.c`, `p1.c`, `q0.c`, `t1.c`, `t2.c`.

## reread4, 2026-11-09
Allocator dumps of the game compiler's register-swap near misses.
- `tools/mwdump.py` had no profile for `2.3-991202-ra_sd-k25-ge-hl-df-pl`. The patches are in place or in caves and touch none of the profile's hook addresses, so a copy of the `ra_sd` profile with the patched binary's SHA-256 works (`build/reread4/mkprof.py`); every dump passed "object identity: OK" and "registers against the object: OK". Committed as `tools/mwdump_profiles/mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl.json`.
- `func_002D1B50` (2 diff): before pre-allocation scheduling, `lbu op[1]` sits after the index chain and the `lw` of `info`; nothing it overlaps is in `$v1`, so it takes `$v1` (game `$a0`). With `u8 index = func_0032E310(op[0], 0); UnkActor *actor = &D_004FEA30[index];` the load follows the `zext` of the index, overlaps the chain's `$v1`/`$v0` temporaries and takes `$a0`; the post-allocation scheduler moves it back down. Without the actor local (`D_004FEA30[index].info->id`) the registers are right but `0x130` is added before the `lw`. Exact; `func_002D1530` the same way, exact (the `owner` local dropped).
- `func_002DCDD0` (5 diff): with the index local and `slot`, `id` declared before `actor`, the operand loads precede the chain; `op[3]` holds `$v1`, the chain takes `$a0`. Exact. The index local alone (actor declared before `slot`) changes nothing.
- `func_002E2D50` (6): `s32 index = func_0032E310(op[0], 0);`, the `id` local, then `actor`: exact.
- `func_00384200` (4): the game needs `op + side` coloured before the sum and live across the sum's store. `p = op + side;` and `op += side;` before `pos += side` put the `addu` first, but as named locals they are coloured last; open, row updated.
- `func_002D2310`, `func_002D62F0` (operand handlers with an inline call index) differ in scheduling, not registers: left.
- Rule in `matching-notes.md` section 4 ("2.3 register rule").
- GATES reread4: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better (4 now 100%), 0 worse, 0 new; matched functions 7368 -> 7372. `tools/unguard_loop.sh` on `game/game_2CF6A0` (2 out), `game/game_2D9980` (1 out) and `game/game_2E2C60` (1 out): byte-identical.

## game33, 2026-11-08
Sweep of the 99%+ game register swaps with the declaration lever (game32). No new exact function.
- `func_002D1B50` (2 diff): `u8 arg = op[0]` reused for `op[1]` and a `u16 id` local for the field change nothing; `func_002D1530` (6): `u8 jump;` declared first changes nothing. The operand still takes `$v1` (game `$a0`).
- `func_002E0A80` (2): `p >= m` is 52 diff (`slt; xori; beqz`, other loads), `p < m` with the bodies swapped 15 (`slt v0; beqz`); only `!(m > p)` keeps the loads, with `$v0` for the game's `$at`.
- `func_0035F250` (26): the lever on `kind` changes nothing; the register it trades with is the compiler temporary for a stack reference, not a named local.
- `func_002DE5B0` (1, `addu` operand order): `entry` declared first, a `code` local with `pos + code`, an `s32` pos with the `(s16)` cast: no change.
- `func_0038FBE0` (2, parameter copy order): the callers' `UnkActor *` signature (`actor->cur.pos.x`/`.z`) kept in the source as the better type; same 2 diff.
- `func_003D7EB0`, `func_00343AF0`, `func_003255E0`, `func_002CD190` were looked at and left: parked, an invented-wrapper next step, or past the cap.
- The lever is not general: it moves two named locals; where one side is a compiler temporary or a parameter copy it does nothing.

## game32, 2026-11-08
Third lane on the opcode-handler family, then a sweep of the 99%+ game near misses with byte-assembled operands (`build/game32/nmops.py` lists the guarded bodies that have them).
- `func_002DADA0` exact and linked: `s32 id;` declared before `s32 i = op[0];` and assigned after it. In the other order the two saved registers swapped (`i` in `$s0`, the game `$s1`); declaring and assigning `id` first gave the registers but moved the loads.
- `func_002E1C80` exact and linked: `s32 left;` declared first, before `op`. Under cpatch4 the `nop` before `mflo` that the row blamed is gone; only the `actor`/`left` swap (`$a0`/`$a1`) was left.
- Lever: on a register swap between two locals, declare the one the game puts in the other register first, without an initialiser, and assign it where it was. It did not move `func_00389CB0` or `func_002E61A0` (rows updated).
- `func_002C1840`: three more spellings of the x sum (an `f32` local for the scaled x, a copy of `pos.x`, the cam x in a local), all 3 diff; `cam.x + pos.x` with the x local is 2 diff. Past the cap.
- `func_003B1780`: now 1 diff (`sltiu` against `slti`, known difference 1). An `s32 exp` local or `(s32)` on the field makes it exact; not committed (it copies known difference 1 into the source, as game19b's ruling refuses for the cast pair). Ruling asked.
- The other operand handlers at 99%+ (`func_002E0A80`, `func_002D1B50`, `func_002D1530`, `func_0037EDB0`, `func_00384200`, `func_003842E0`, `func_00373660`, `func_002DFF50`, `func_0033BB80`, `func_002F6B20`) are compare-register, `addu`/`or` operand-order or argument-load ties already past the cap; `func_002CF970`/`func_002CFC50` wait on the `0.1f` data move.
- GATES game32: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (2 now 100%), 0 worse, 0 new; matched functions 6964 -> 6966. `tools/unguard_loop.sh` on `game/game_2D9980` and `game/game_2E1850`: 1 out of the guard each, byte-identical.

## units5, 2026-11-08
Unit-boundary lane on `alchemy_1C9820`, asked to cut it where the two `5e-07f` copies in the `$gp` pool (`D_0046E6A4`, `D_0046E714`) put a file boundary. No cut: the evidence does not give one.
- The pool `0x46E680`-`0x46E728` is the linker's: its order is not link order and most entries serve several files (`0x46E6EC`: `0x1D3EE0` and `0x203220`; `0x46E6D0`: `0x109950`, `0x1B8F40`, `0x2239D0`). The `5e-07f` copies' users interleave inside the unit (`0x46E6A4`: `0x1D4890`-`0x1D62A0`, `0x1D7600`, `0x1DC690`; `0x46E714`: `0x1D6A40`, `0x1DA530`), and each copy also serves another file (`0x111640`, `0x2209F0`). Another value sits twice too (`0x46E6CC`, `0x46E710`), and one double twice for a single function (`0x24EF10`). `build/units5/lit_users.py` lists each pool word's users (value hashes only).
- `tools/file_bounds.py --region alchemy`: 2,704 possible cuts, 0 certain, 79 duplicate-literal pairs needing at least 6 cuts. It never counted pool copies (all closer than its 0x100 filter); it now leaves the pool out by name, same output. Of the counted pairs 84 come from strings and 2 from `.rodata` floats (`build/units5/pair_kinds.py`).
- `tools/cc.py` `split_literal_copies`: a literal section whose loads name different pool addresses in the original's assembly gets one copy per address (weak `D_XXXXXXXX`, as `pool_literal_symbols` names them), only where the image holds the same bytes there. It runs before `name_data_refs` on the objdiff base object and at the start of `place_data`.
- `func_001D6A40` with alch75's `b3.c` unchanged: 1 diff before, EXACT after; `tools/unguard_loop.sh alchemy/alchemy_1C9820`: 1 out of the guard, byte-identical.
- GATES units5: build OK, gates 4/4 passed, 0 WARN/HIT, 1 better (1 now 100%), 0 worse, 0 new; matched functions 6969 -> 6970.

## cwrt1

- The CodeWarrior runtime (`0x100000`-`0x1027D0`) is a C unit, `src/cw/runtime.c` (yaml `[0x80, c, cw/runtime]`, all 45 functions `INCLUDE_ASM` first); the fresh build is byte-identical and `cw/runtime` is in `build/report.json`.
- 12 exact and linked, under the unit's default flags: the five `dpcmp` compare wrappers (`_dpfne`, `_dpflt`, `_dpfle`, `_dpfgt`, `func_001000E0` = `>= 0`), the destructor chain pair (`func_00100A40`, `func_00100A90`, a `{next, destructor, object}` entry), the initialiser-range loop `func_00100AC0` (its `nop` before `bnez` comes from the `padloop` pass), `func_00102300`, `func_00102450`, and the tail calls `func_00102790`, `func_001027A0`.
- Left: four one-call functions (`0x100990`, `0x1009C0`, `0x1009F0`, `0x100A20`) where the unit's flags give a tail jump; `-Cpp_exceptions on` reproduces them exactly in a direct compile (`build/cwrt1/t1.c`). Row in `docs/hard-functions.md`.
- Hand-written, staying `INCLUDE_ASM`: `func_00102310` (restores `$s0`-`$s7`, `$fp`, `$f20`-`$f31` and `$sp` from a context block and jumps to `$a2`; spimdisasm marks it handwritten, it uses `sub`) and `func_00102380` (saves the same registers into a 0x2C0 frame and calls `func_00100CA0` with it; never returns).
- Then `_d_utod` (zero-extend, `(long long)v > 0`, else halve keeping the low bit and add the double to itself) and the two exception-table number decoders `func_00100B20`/`func_00100BC0` (bytes read into locals between the tests, one return per case; an if/else chain with one return gives 9 diffs). `func_00100C60` (`{object, _4, destructor}` record, both non-null, then `destructor(object, -1)`). 16 linked in all.
- GATES cwrt1: build OK, gates 4/4 passed, 0 WARN/HIT, 16 better (16 now 100%), 0 worse, 0 new; matched functions 6984 -> 7000.

## game34, 2026-11-08
New C for the small `INCLUDE_ASM` functions of `game_2E7D50` and `game_373860`, smallest first, from the m2c drafts. 32 new exact functions, all linked (unguarded).
- `game_2E7D50` (20): eleven handlers that only return 1 or 0x80, three that call one function and return 0x81, two more step dispatchers (`jtbl_00415F10`, `jtbl_00415F80`, as `func_002E8AE0`), `func_002E8B10` (step 0 of `func_002E8AE0`: returns 1, so `s32`), `func_002F0010` (twelve float copies and a word), `func_002F2380`, `func_002F53A0` (the round in `D_0048FDE0.vars`).
- `game_373860` (12): one-line accessors, two tail calls to `func_0031FDB0` and two to `func_0014F780`, the voice-bank wrappers `func_00376EA0`/`func_00376F00`, `func_00377690` (`!= 0` of `func_003B8680`), the empty `func_003777A0`. `UnkKeyItem` gains `unk98`.
- Try-tool note: `@head` lines are put in once each and dropped when the unit already has the same line (`extern "C" {`, `}`, `char pad00[0x38];`); give every `@head` declaration its own `extern "C"` and unique pad names.
- NonMatching with rows: `func_00377530`, `func_003776C0` (known difference 3), `func_00377180` (registers and a delay slot), `func_00377D50` (1 diff, `addu` operand order).
- Left: `func_002F4250` passes an unset `$a0` to `func_003D4D00` after `func_003D4DD0(1)` (it would need an uninitialised argument; not written). `func_002F57F0` copies a 13-entry handler table from `D_00416000` (the `func_002E7D50` case: data in assembly).
- GATES game34: build OK, gates 4/4 passed, 0 WARN/HIT, 36 better (32 now 100%), 0 worse, 0 new; matched functions 6984 -> 7016.

## game35, 2026-11-08
New C for small `INCLUDE_ASM` game functions, from the m2c drafts. 20 new exact, all linked (unguarded); `func_003746D0` NonMatching (1 diff).
- `game_373860` (4): `func_00375870` (sort the key item's voices while flags bit 11 is set; the game's `li 1; movz` test is `if (item->flags & 0x800 ? 1 : 0)`, a boolean ternary), `func_003774C0` (free item i: the nested null test is a C++ delete's), `func_00377940` (pos.y read once into a local), `func_003760D0` (`unk30 = (f & 3) ? f | 8 : f & ~8` with `f` a local; an if/else gives two stores). `UnkKeyItem` gains `unk30`, `voices`, `voiceCount`, `unkB0`, `keyDC`, `recs`; `UnkKeyMgr` gains `count` (0x80).
- `game_2E7D50` (3): `func_002F5190` (the `lbu` of `D_0048FF26` is the u8 store of the u16 `vars.unk146`: every other access is `lhu`/`sh`, so the field stays `u16`), `func_002F2300`, `func_002F23E0`: the flag setters `func_003187D0`/`00318810`/`00318850` and `func_00318A60`/`00318C00` are declared with an `s32` flag here (`slt` and no re-truncation), and a `u8` count fed from an `s32` local (the game's `andi 0xff`). Other units declare them with `u16`.
- `game_300F70` (8): four `return 1`, `func_00309B40`, `func_00309B50`, `func_00309AE0` (RGBA bytes), `func_00309B00` (scale vec4 with w = 1 for `func_002AFF50`). Not written: `func_00303F10` (dot product, `adda.s`/`madd.s`: known difference 2), `func_003779B0`, `func_00377B20`, `func_00377CD0` (float to int: known difference 7).
- `game_33D360` (5): `func_0033F5C0` (tail call to `func_0014F780`), `func_0033FA90`, `func_00340680`, `func_00340C10`, `func_0033FF40`. Not written: `func_00340690` (tail jump to `igObject::vfunc30`: a class method).
- Ruled `i + owner->slots`: no change on `func_00377D50` or `func_003746D0` (rows updated); the other addu-family functions were not tried in this lane.
- @head declarations moved into each unit's `extern "C" {` block.
- GATES game35: build OK, gates 4/4 passed, 0 WARN/HIT, 21 better (20 now 100%), 0 worse, 0 new; matched functions 7057 -> 7077.

## game36, 2026-11-08
New C for small `INCLUDE_ASM` game functions. 26 new exact, all linked (unguarded).
- `game_300F70` (4): `func_00300F70` (`s32 mode = D_0049D6BA; if (mode < 0x80)`: the direct `u8` compare gives `sltiu`, the game `slti`), `func_00309C40` (flags set, or, clear by the sign of an `s8` mode), `func_00303F40` (vec4 difference; the locals declared w, z, y, x give the game's register order, x..w gives y and w swapped), `func_00309BE0` (scale vec4 `{x, y, 1, 1}` to `func_002AFF50` at 0x78, then `func_002B6360` at 0x98 with `func_0030A030`). `UnkObj306310` gains `scale` (0x78) and `anim098`. Loops `func_00304970`/`func_003049C0` (find a free / used entry of `D_004FDBD0`) keep base + byte offset in the game: known difference 3, not written.
- `game_33D360` (4): `func_00340610` (sets `_Meta__19igBlendFunctionAttr->_abstractProxy`), `func_0033E690` (returns `bool`: `flags & 1` then `func_002B5EE0(entry, entry + 1) ? 1 : 0`; an `s32` return misses the final `sltu`), `func_0033D7B0` and `func_0033E630` (deleting destructors written as `game_2AB7A0`'s: `if (obj) { dtor(obj); if ((s16)flags > 0) func_0014F780(obj); }`). New `UnkBankEntry33D` (0xA8 bytes).
- `game_2B2C00` (4): `func_002B2DC0`, `func_002B3000`, `func_002B3030` (as `func_002B2D90`), `func_002B3060` (projection matrix, see `game-engine.md` 3.6). `UnkCamNode` (`include/game/stage.h`) gains `projection` (0x88), `unk150`, `unk15C`, `unk164`-`unk16C`. `func_002B4C50` NonMatching row (not in source).
- `game_2C3500` (14): eight `return 1`, `func_002C4400`/`func_002C4410` (fields 0 and 8 of the stage entry member at 0x120, new `UnkLink2C`), three opcodes that only advance `D_0048FD40.pos` (`D_0048FD9C` in the asm), `func_002CB310` (`func_0032A620(&D_004FEA30[D_004FE966])`).
- `game_2FC0B0`: none. The three `D_0049D6BA` dispatchers give `sltiu` with the same C that is exact in `game_300F70`; `func_002FF9E0` misses the compare sense. Rows in `hard-functions.md`.
- GATES game36: build OK, gates 4/4 passed, 0 WARN/HIT, 26 better (26 now 100%), 0 worse, 0 new; matched functions 7105 -> 7131.

## cwrt2, 2026-11-08
The runtime is cut in two (ruled after cwrt1), and 9 more functions are linked from C.
- Cut at `0x102790`: `src/cw/runtime.c` (`0x100000`-`0x102790`, `-Cpp_exceptions on`, its own `config/cflags.txt` line) and `src/cw/runtime2.c` (`func_00102790`, `func_001027A0`, region default: exceptions off). Evidence: frames kept around the last call (`0x100990`-`0x100A20`) and the landing pad in `__dl__FPv` need exceptions on; the two tail jumps need it off. The 16 functions already linked compile to the same words with exceptions on. The compiler then emits `.exceptix` entries, which `linker/main.ld` drops; the image's exception index range is empty (start and end both `0x46E620`). Fresh build OK, `tools/split_check.py` unchanged.
- Exact and linked (9): `func_00100990`, `func_001009C0`, `func_001009F0` (call a handler pointer, `D_003EC718` / `D_003EC710`), `func_00100A20` (`abort()`), `func_00100530` (base destructor: vtable `D_0045BC20`, `operator delete` when `(short)flags > 0`; the original re-extends the 16-bit flag, so `int flags` with a `(short)` cast), `func_00100580`, `func_00100650` (return a string), `func_00102400` (skips two or three numbers of an exception-table entry), `func_00102470` (reads an entry's header byte and numbers into the throw context; its `lq` of the saved register at 0x200 is an `__int128` field).
- Exact but guarded, waiting for a ruling: `func_001005F0`, `func_00101370` (derived destructors with the base body written out, inner null test included). Calling `func_00100530` does not inline.
- NonMatching: `func_00100110`, `func_00100200` (array destroy loops; one extra post-loop `nop` in the original). Not written: `__dl__FPv`, `func_00100590`, `func_00100660` (landing-pad layout; rows in `docs/hard-functions.md`).
- New constructs for a ruling: the `(short)flags` narrowing of an `int` parameter, `__int128` for a saved 128-bit register slot, `(unsigned long long)` widening in `func_00100110` (NonMatching only).
- GATES cwrt2: build OK, gates 4/4 passed, 0 WARN/HIT, 13 better (11 now 100%), 0 worse, 0 new; matched functions 7105 -> 7116.

## game37, 2026-11-08
New C for small `INCLUDE_ASM` game functions. 28 new exact, all linked (unguarded).
- `game_2A7270` (6): `func_002A76A0` (two calls), `func_002A8B20` (returns its argument), `func_002A8D30` (`func_001D9F90(dst, src)` matrix copy, returns `dst`; `igMatrix44f` from `game/actor.h`'s includes), `func_002A9B80` (`bool` return of `!(flags & 0x10000)`: `sltu; xori 1`, an `s32` return of `== 0` gives `xor; sltiu`), `func_002AA7D0` (`s32` index and value: `u8` parameters add `andi 0xFF`), `func_002AB2E0` (`return 0`). New `UnkTimedSlot`/`UnkTimedObj` (`D_00486550`, `D_004866A8`), `UnkBig.flags185D8`. `func_002AA810` row (constant address propagated into each store).
- `game_337FF0` (5): `func_00338600` (tail call `func_00330E70(actor->unkCC)`), `func_00339010`, `func_00339020` (field reads), `func_0033BCC0` (deleting destructor with nothing to destroy: `if (obj) { if ((s16)flags > 0) func_0014F780(obj); }`), `func_0033C370` (empty virtual). `UnkActor2` gains `unk000`, `unkCC`, `unkFE`.
- `game_3A63C0` (7): five `return 1` opcodes, `func_003A7460` (`func_00364D50(D_00503230.current)` then `func_00397640(&D_004FEA30[current], D_004934C0)`), `func_003AA800` (16-bit operand into `D_005055C0->values[op[0]]`, new `UnkValueTable`).
- `game_3BC880` (6): `func_003BC920`, `func_003BC960` (`memset(ai->moves, 0, sizeof(ai->moves))`; `<string.h>` added), `func_003BC9A0` (deleting destructor with `__dl__FPv`), `func_003C12F0`, `func_003C1300`, `func_003C1310`. `include/game/ai.h`: `UnkAI.unk2FC2` replaces its pad.
- `game_2E7D50` (1): `func_002F4250`. `game_39B9F0` (1): `func_003A5010` (deleting destructor; prototype fixed from `s32 (void)`). `game_2AFC10` (2): `func_002B13B0` (`func_002B5EE0(arg0, arg0 + 0x34)` tail call, as `func_002B13A0`), `func_002B2810` (vec3 to vec4 with w = 1: locals declared x, y, z and assigned z, y, x give the game's `$f2`/`$f1`/`$f0`; assigning in declaration order swaps `$f1`/`$f2`). `func_002B1F30` row.
- Not written: `func_002F15C0` (handler-table template in assembly data, like `func_002E7D50`), `func_0033C050` (vcalls on an undeclared class), `func_0033CB00` (`this` in a stack slot), `func_0038C420`/`470`/`4C0`, `func_003915E0`, `func_0039BA60` (rows), the loops in `game_2AB7A0`, `game_31DE60`, `game_2B2C00`.
- GATES game37: build OK, gates 4/4 passed, 0 WARN/HIT, 28 better (28 now 100%), 0 worse, 0 new; matched functions 7150 -> 7178.

## game38, 2026-11-08
New C for small `INCLUDE_ASM` game functions (units with open functions and no rows: `game_33D360`, `game_373860`, `game_2B2C00`, `game_2A7270`, `game_39B9F0`, `game_3B8680`). 6 new exact, all linked (unguarded).
- `game_33D360` (3): `func_00340690` (`ssExBlendFunctionAttr`'s 0x30 slot: `self->igObject::vfunc30(reset)`, a `j`), `func_0033DB70` (new view `UnkSlot33D`: flags bit 0, `unk68` released through `func_0033CFC0`/`func_0033CB50`, then `func_0033D810`; `func_0033D7B0` now takes `UnkSlot33D *`), `func_0033E5C0` (`UnkLight` gains `slots[4]` of `UnkLightColor` at 0x44: the game's `bne` on an end pointer with no entry test is a `do`/`while` over `c` with a local `end = light->slots + 4`; `for` gives an entry test, `do`/`while (c != light->slots + 4)` swaps the registers).
- `game_373860` (1): `func_00377B90` (`igMatrix44f` local, `func_002AFEB0`, `func_001DD370(&v, &D_00437420, &m)`, member-wise copy into `actor->unkE8`; the struct assignment gives four loads then four stores). `include/game/actor.h`: `UnkActor.unkE8` (`igVec4f`) replaces half of `pad0E8`.
- `game_2B2C00` (1): `func_002B7700` (2D vector divided by another's length; `sqrtf` declared in the unit, the game's `mula.s`/`madd.s` is 2.3's own). New `UnkVec2f`.
- `game_2A7270` (1): `func_002A8E60` (`UnkCursor` constructor; `func_002A8F20(cursor, cursor->unk08, zero, zero, zero, zero)` with a local `f32 zero = 0.0f`: four `0.0f` literals put the constant in `$f13`; ruling asked). `UnkCursor.pad08` renamed `unk08`.
- NON_MATCHING (rows): `func_00340630` (scheduling of the `this` copy), `func_003BC850` (kd4; prototype now `char *(char *)`), `func_00377B20` (kd7), `func_002B76D0` (return copy). Not written: `func_003A4E30`/`func_003A4EA0` (kd3, and an `andi 0xFF` the `u8` parameter loses: equiv_check WARN; row; the prototypes and `UnkPanelList39` stay), `func_002B7870` (tail call to the hand-written MMI `func_002B7880`, 128-bit arguments).
- GATES game38: build OK, gates 4/4 passed, 0 WARN/HIT, 10 better (6 now 100%), 0 worse, 0 new; matched functions 7194 -> 7200.

## reread1, 2026-11-08
Investigation of the appends' `_count` re-read (`func_001B59A0`, `vfunc318`, `pushPreMultiply`, `vfunc78__17igCommonTraversalFl`, `vfunc20__18igAttrStackManagerFi`). The mechanism is found, one header change kept, and `func_001B59A0` (alchemy_1911B0) exact and linked first try with it (alch127's block with `getCount()`/`getCapacity()`). GATES reread1: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (1 now 100%), 0 worse, 0 new; matched functions 7194 -> 7195. `tools/unguard_loop.sh` alchemy_1911B0: 1 taken out of the guard, OK byte-identical.
- **Mechanism.** MWCC 3.0b52 does not merge a read of a field through a `const` member function (`int getCount() const { return _count; }`, inlined) with a direct read of the same field: the inlined `this` is a `const igDataList*`, a different expression to its CSE. So `int index = stack->getCount(); if (index < stack->getCapacity()) stack->_count++; else func_0013A480(stack, index + 1, sizeof(long));` re-reads `_count` for the `++` (`lw v1,8(s1)` in the then-branch), as the target does. A free inline taking `const igDataList*` does not do it; only the member. Every all-direct or all-accessor spelling keeps one read (standalone tests, `build/reread1/t2.cpp`, `t3.cpp`).
- **Side finding.** 3.0.1b44 and later re-read `_count` for any `_count++` but lay the blocks out differently (tail-duplicated store); 3.0b38, 3.0b52, 3.0-011126 and 2.4 never do without the accessor. No reason to change the Alchemy compiler.
- **Trap.** `tools/lane/try.sh` scores the `#ifdef NON_MATCHING` body when the target already has one (put says "missing NAME" and the objdiff base object is built with NON_MATCHING): blocks for a guarded function are not compiled. alch124/alch127's "every form gives 23 diffs" for `vfunc78` style tries may be this; edit the guarded body instead.
- Header: `igDataList` gets `int getCount() const` and `int getCapacity() const` (hand: reread1).
- `vfunc78__17igCommonTraversalFl`: guarded body now the accessor form: 23 -> 10 diffs, all the s1/s2 swap (target: stack in s1, index in s2; ours the reverse). Tried for the swap: no `stack` local (30 words), all reads through accessors, index from `getCount() - 1` after the append (28 words).
- `vfunc20__18igAttrStackManagerFi`: guarded body's append in the accessor form; the append matches, 7 diffs left in the `func_001668A0` call's argument loads (`D_00470908` before the `_simpleLightMgr` byte, `move t1,zero` first). Final GATES reread1: build OK, gates 4/4 passed, 0 WARN/HIT, 3 better (1 now 100%), 0 worse, 0 new; matched functions 7194 -> 7195.
- Scripts in `build/reread1/`: `cc2.sh` (compile a standalone C++ file with any listed compiler and print each function), `regs.sh` (the unit's headers and flags plus one body), `sweep.sh` (compilers x flags), `mk6.py`, `fn.py`.

## toolsfix11, 2026-11-09
`tools/lane/try.sh` and `tools/lane/try.py` are fixed for the two traps lanes hit (reread1, game30; cwrt2, game34, alch109).
- A block for a function that already has a guarded body now replaces its whole `#ifdef NON_MATCHING` / body / `#else` / `INCLUDE_ASM` / `#endif` region (put prints "replacing its NON_MATCHING body"). Comments inside the region go with it, so a block meant for `--keep` carries its own. `--keep` writes the region back guarded, with the same `INCLUDE_ASM` line.
- A block whose function has neither a bare `INCLUDE_ASM` line nor such a region gives a `FAIL` line: put leaves the source untouched and exits 1, and try.sh stops with `TRY FAILED` before building or scoring. Before, it printed "missing NAME" and scored whatever body was already there.
- An `@head` block goes in as one piece and is skipped only when its whole text is already in the source. Before, each line already present anywhere in the unit was dropped, which broke struct heads (lone `}`, repeated field lines) and `extern "C" {` / `}` pairs.
- Tested in `alchemy_1911B0` on `func_001A40D0` (guarded, 12 diffs): a changed block scored 12 diff with the old tool ("missing func_001A40D0", the old body) and 29 diff (11 vs 30 instructions) with the new one; the guarded body itself as a block still gives 12. An `INCLUDE_ASM` function (`func_001A4150`) gives the same line before and after. A head with a two-field struct, an `extern "C" { }` pair and an inline reading the fields failed to compile with the old tool (`declaration syntax error` at the lone `}`) and compiles with the new one. A bogus name gives `FAIL` and `TRY FAILED` (exit 1). `--keep` on `cw/runtime` `func_001005F0` (exact, guarded) scored EXACT and kept the block guarded in place of the old region. The source's SHA-1 was unchanged after every run without `--keep`.
- Scripts: `build/toolsfix11/scan.py SRC` (counts `NON_MATCHING` region shapes: 748 plain, 2 in `alchemy_1027D0` with C in both branches and no `INCLUDE_ASM`); blocks `g0.txt`, `g1.txt`, `g2.txt`, `a1.txt`, `x1.txt`, `k1.txt`, `k2.txt`.

## alch130, 2026-11-09
alchemy_1DDC30's `func_0013A480` callers (59 asm files), with reread1's `getCount()`/`getCapacity()` append.
- `vfunc20__18igAttrStackManagerFi` exact and linked: the 7 call-argument diffs go with `igRegistry* registry = D_00470908->_registry;` before `bool simple = _simpleLightMgr;` (the `D_00470908` load comes first, the scheduler fills its latency with the `lbu`).
- `vfunc78__17igCommonTraversalFl`: still 10 diffs, the s1/s2 swap. Tried an inline `igTDataStack<T>::push(T)` (and `const T&`) member and `int index;` declared first: same swap. Header change not kept.
- `vfunc7C__6igNodeFP6igNode` (append to `_parentList` when set, return true): guarded, 11 of 31 words, the same swap (list s2 / index s1, target the reverse); the null test on the field with the local inside the `if` gives the same.
- The swap is now in two functions and is the one thing between the append form and an exact match in the small callers; vfunc20 (list from a global, `this` live in s0) colours it right.
- GATES alch130: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (1 now 100%), 0 worse, 0 new; matched functions 7216 -> 7217. unguard_loop: 1 taken out of the guard, byte-identical.
- Scripts in `build/alch130/`: `strip.py NAME` (move a guarded body to `g_NAME.c` so try.sh compiles a block for it), `guard.py BLOCKFILE` (put a block back guarded), `rows.py`, `docs.py`.

## alch137, 2026-11-09
alchemy_1911B0: `vfunc318__19igPsx2VisualContextFi` and `func_001C8800` (both guarded). No new exact function, no source change; rows updated. GATES alch137: build OK, gates 4/4 passed, 0 WARN/HIT, 0 better (0 now 100%), 0 worse, 0 new; matched functions 7247 -> 7247.
- `vfunc318`: mwdump shows case 0's `stack` keeps the variable's number (v34, the first web) and is coloured last (s1); the other cases' webs are renumbered after the inline indexes and get s0. Probes: `_projMat->pushTop()` in case 0 (the swap moves to case 1), a dead `stack = 0` (removed before the webs), case 0 last in the source (cases are laid out in source order). Row has the numbers.
- `func_001C8800`: the dump has only `matrices`/`matrixCount` spilled, so the target's extra 16 bytes are not spill slots. A `const T&` `append` inline left the code and frame unchanged (reverted). `vfunc60__18igPsx2VertexStreamFv` has the same 0xC0 frame with struct temporaries in memory before null tests: the likely source of both the `_vdata` null tests and the frame.
- Scripts in `build/alch137/`: `t.sh` (reread2's dump script, paths changed), `sub.py`; probes `a.txt`, `c.txt`, `d.txt` (vfunc318), `e.txt` (append), `vb.txt`/`vc.txt`/`v8800.txt` (dump bodies).

## alch134, 2026-11-09
alchemy_1911B0's `func_0013A480` callers, smallest first. No new exact function; two guarded drafts. GATES alch134: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (0 now 100%), 0 worse, 0 new; matched functions 7239 -> 7239.
- `func_001C8800` (igPsx2VertexArray1_1 blending, 7 diffs, frame size only): `return` after the first case, `found > -1`, the locals' declaration order (`int i; int found; int count; unsigned int* format;`) fixed the s-registers, `_vdata[n] ? _vdata[n] : 0` gives the null tests. The target's frame is 16 bytes larger (row in hard-functions.md).
- `func_001C8C30` (normal and texture-coordinate igVertexData find-or-create, 261 diffs, one attempt): row in hard-functions.md (registers, a second take-over zero byte before `instantiate`, field assignment order).
- New prototypes in the unit: `func_0013A690` (list remove with element size), `func_002466C0` (sync check on a sequence), `func_0023F750`/`func_0023FCC0` (blend VU helpers), `func_001C8700`, `func_001C9140`; `D_003F39C0` (`long`, the current sequence).
- Scripts in `build/alch134/`: blocks `b1.txt` (func_001C8800), `b2.txt` (func_001C8C30), `ops.py` (lines of a try.sh `.chk` whose opcodes differ, registers ignored).

## alch132, 2026-11-09
alchemy_1911B0's `func_0013A480` callers with reread1's lever. 7 exact, all linked: `pushPreMultiply__13igMatrixStackFPC11igMatrix44f`, `pushPostMultiply__13igMatrixStackFPC11igMatrix44f` (alchemy_238790), `vfunc20__15igVisualContextFi`, `func_001BC9C0`, `vfunc320__19igPsx2VisualContextFiP11igMatrix44f`, `vfunc324__19igPsx2VisualContextFiP11igMatrix44f`, `vfunc328__19igPsx2VisualContextFiP11igMatrix44f`. GATES alch132: build OK, gates 4/4 passed, 0 WARN/HIT, 9 better (7 now 100%), 0 worse, 0 new; matched functions 7216 -> 7223. `tools/unguard_loop.sh`: alchemy_1911B0 5 taken out of the guard, alchemy_238790 2; OK byte-identical.
- **Lever.** igMatrixStack's `push` and `pushTop` (igMatrixStack.h) now read the count once through `getCount()` and compare with `getCapacity()`; `pushTop`'s empty test and the `_count++` read `_count` directly (the target's second read). With the callers testing `getCount() == 0`, pushPre/PostMultiply matched by editing only the test. The "load the top" sites (empty stack: push m; else copy m over the top) are written out as `if (stack->getCount() == 0) stack->push(m); else func_001D9F90(stack->getTop(), m);` in func_001BC9C0, vfunc320, vfunc324, vfunc328 (no new inline).
- `func_001BC9C0`: a one-case `switch` with `default:` (the target branches to the case and jumps to the default at the end; an `if/else` gives `bne`).
- vfunc324/vfunc328 retyped `Fv` -> `FiP11igMatrix44f` (config, both headers, `configure.py --split`). The blend cases declare `igMatrix44f invTrans;` in a case block (its constructor runs first).
- `D_00471DC8` retyped to `igVisualContextList*` (vfunc20 assigns `instantiateFromPool`'s result to it). igArkCore 0x3C is `igDriverDatabase* _driverDatabase` (vfunc74).
- `vfunc318`: 11 diffs, guarded (shared `stack` local; case 0's registers swapped). `vfunc74__15igVisualContextFv`: 102 diffs, guarded (take-over tag stores a zero byte the target lacks). Rows in hard-functions.md.
- Scripts in `build/alch132/`: `guard.py` (wrap an INCLUDE_ASM in a NON_MATCHING body from a blocks file), `v1.py`/`v2.py`/`v3.py` (generators for the vfunc318/324+328/320 switch bodies), `docs.py`, `ins74.py`.

## alch131, 2026-11-09
The unit's `func_0013A480` callers (alchemy_1169E0, 40 at the start). 15 exact and linked (unguard_loop: 15 taken out of the guard, byte-identical). GATES alch131: build OK, gates 4/4 passed, 0 WARN/HIT, 15 better (15 now 100%), 0 worse, 0 new; matched functions 7216 -> 7231.
- Header: `igDataList` gets `setCount(int count, int elementSize)` and `setCapacity(int capacity, int elementSize)` inlines (hand: alch131); `func_0013A370`/`func_0013A480` declared before the class. The set-count/set-capacity pairs in the clear functions and the `vfunc58` resizes matched first try with them.
- Exact: `func_0013A710`, `func_0013A5F0`, `func_0013A8E0`, `vfunc58__15igLocationTableFi`, igMemoryDictionary `vfunc5C`/`vfunc60`, igPsx2CallStackTracer `vfunc74`/`vfunc58`, `func_0014D320`, `func_0016C540`, `vfunc58__15igThreadManagerFP8igThread`, `func_001376A0`, `func_00161BB0`, `vfunc58__16igCallStackTableFi`, `func_0016C670`. The appends use reread1's `getCount()`/`getCapacity()` lever.
- `vfunc58__16igCallStackTableFi`/`func_0016C670`: the original reads `*data` in the loop (no index); with `int i; int found;` declared first the registers match (declared after the list locals they come out in reverse order). Declaration order only; flag for a ruling if needed.
- Renames (config + `configure.py --split`): `vfunc58__15igLocationTableFi`, `vfunc58__15igThreadManagerFP8igThread`, `vfunc58__19igPsx2ThreadManagerFP8igThread`, `vfunc5C__13igStringTableFi`, `vfunc58__16igCallStackTableFi`. Header signatures: igLocationTable/igCallStackTable 0x58 `igResult (int)`, igStringTable 0x5C `void (int)`, igThreadManager 0x58 `void (igThread*)`, igCallStackTracer 0x58 and igPsx2CallStackTracer 0x58/0x74 `unsigned int* ()`.
- Left: `func_0013A500`/`func_0013A800` and igPsx2ThreadManager 0x58 (rows), `vfunc58__17igCallStackTracerFv` (after set-count 1 it tests `_count != 0` and `0 < _count` on one load before storing `D_003F0000` to element 0; not tried).
- Scripts: `build/alch131/grow.py` (the unit's INCLUDE_ASM functions calling `func_0013A480`, by size), blocks `b1.txt`..`b5.txt`, `docs131.py`.

## cwrt3, 2026-11-09
CodeWarrior runtime: the exception classes, `operator new`/`delete`, the array construct loop. No new exact function; the main finding is that the runtime's remaining misses are compiler differences.
- **Classes.** The image's type strings name the thrown classes `std::exception` (vtable `0x45BC20`) and `std::bad_alloc` (`0x45BC30`); `0x45BC40`'s class name is at `0x4253F0` (not read yet). Declared in `src/cw/runtime.c` as C++ classes (inline constructors, inline virtual destructors, `what()` declared); nothing in the matching build emits their vtables.
- **Class destructors don't match on 2.3.** With the ruled form (`~bad_alloc() {}` over an inline `~exception() {}`), 2.3 passes the hidden destructor flag as an `int` (`blez a1`); the original re-extends a 16-bit flag (`dsll32`/`dsra32`). 2.3.3-000906 does re-extend. `func_001005F0`/`func_00101370` stay guarded in cwrt2's written-out form.
- **Landing pads.** 2.3.3-000906 lays out the exception-specification pad exactly as the original (`b` over it, pad, second `move sp,fp`); the project's 2.3 build puts it after the epilogue under `-O4,p` and `-O4,s`. `__dl__FPv`, `func_00100590`, `func_00100660` are NonMatching C (equivalent; gates clean). 2.3.3 saves `$ra` with `sq`, so the runtime's compiler is neither build as is.
- `func_00100660` is `operator new(unsigned int)`: `-O4,s` gives its loop entry jump but breaks the exact `func_00100AC0`; not a unit flag. A `while ((p = malloc(size)) == 0)` form had two `malloc` sites (equiv_check WARN); the `for (;;)` form has one.
- `func_00100270` NonMatching, 52 -> 23 diffs (row). cwrt2's "not found (base)" was try.py reading the block's `ArrayConstructCleanup::~ArrayConstructCleanup()` line as the block's own name; inline bodies for a class go in the `@head`.
- Named `__unexpected` (`0x1011A0`): MWCC emits that call for an exception specification, with `fp + 0x20` as the argument, as the original does. `configure.py --split`, fresh build byte-identical.
- GATES cwrt3: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better (0 now 100%), 0 worse, 0 new; matched functions 7216 -> 7216.
- Scripts in `build/cwrt3/`: `cc.sh SRC [COMPILER] [OPT]` (a standalone C++ file with the runtime's flags, to `out.txt`/`out.nm`), `t1.cpp` (classes, `operator delete`, the throw helper), `t2.cpp` (`operator new`), `t3.cpp` (exact loop functions, for flag checks); blocks `b7.txt`-`b10.txt`.

## reread2, 2026-11-09
Investigation of the s1/s2 swap in the append callers (`vfunc78__17igCommonTraversalFl`, `vfunc7C__6igNodeFP6igNode`, against `vfunc20__18igAttrStackManagerFi`). Mechanism found with `tools/mwdump.py`; both guarded functions exact and linked. GATES reread2: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (2 now 100%), 0 worse, 0 new; matched functions 7239 -> 7241. `tools/unguard_loop.sh` alchemy_1DDC30: 2 taken out of the guard, OK byte-identical.
- **Colouring order.** The dump's colouring order for vfunc78 is v33 (`time`, degree 26 >= k = 25), then the temporaries from the highest number down, then v35 (index) and v34 (stack). Simplify removes the nodes below k in ascending vreg order, so the lower-numbered local is coloured last and takes the next saved register after the others: stack (v34) got s2. A node at degree >= k is coloured first (probe with a call after the append: stack at degree 25 got s0). vfunc20's list is v36, index v35, so the list is coloured first and gets s1.
- **Numbering.** Parameters take r32.. in order, then the locals, by the order of their first assignment in the code: declaration order, a nested block, `int index;` declared first, renaming, and an inline `igTDataStack<T>::push(T)` member returning the index all left stack r34 / index r35. Only assigning the index first (`int index = _timeStack->getCount(); igLongStack* stack = _timeStack;`) gave index r34 / stack r35, and the target's registers. The two `_timeStack` loads are one load (no call between). vfunc20's order (registry r34, index r35, list r36, list assigned first) does not fit this and is not explained; its locals are all in an `if` block after a branch merge.
- `vfunc78__17igCommonTraversalFl`: exact with that order. `vfunc7C__6igNodeFP6igNode`: exact with `if (_parentList) { int index = _parentList->getCount(); igNonRefCountedNodeList* list = _parentList; ... }`.
- Not tried (time): `vfunc318__19igPsx2VisualContextFi` case 0, `func_0013A800` and `vfunc58__19igPsx2ThreadManagerFP8igThread` (alchemy_1169E0); rows point at the rule.
- Scripts in `build/reread2/`: `t.sh UNIT SIG MANGLED BODY` (put a body in place of a guarded one, dump the allocator, print the colouring order and the first code-selection lines), `m78.sh NAME...` (t.sh for vfunc78 bodies in `v/NAME.txt`), `sub.py`, `rows.py`; probes `v/a.txt`..`v/q.txt` (q is the exact form), blocks `b78.txt`, `b7c.txt`.

## alch133, 2026-11-09
- `func_0013DD80` now has the four parameters its `alchemy_1911B0.c` caller passes (igDriverDatabase*, igRegistry*, int, int; unused, as the `func_0013BBF0` ruling); still exact.
- Exact and linked (unguard_loop: 4 out): `vfunc58__17igCallStackTracerFv`, `func_0013DA50`, `vfunc58__14igEventTrackerFv`, `func_0014A3B0`. The unit's `func_0013A480` callers left: 21 (grow.py; was 25).
- `vfunc58__17igCallStackTracerFv`: written out (`int count = _count; if (count != 0 && 0 < count) ...`) it is exact too; committed with a new `igTDataList<T>::set(int index, const T& value)` inline (count through `getCount()`, `count != 0 && index < count`). A `T value` parameter loads `D_003F0000` before the test (8 diffs); `const T&` matches. Needs a ruling (new inline).
- `func_0013DA50`: `void* item;` declared before the list local gives the target's s0/s1; `_dbIndex` set through a `const char*` local with the `D_003F0408` fallback (as `func_0013C910`).
- `vfunc58__14igEventTrackerFv`: new `igEventTracker::isFlagSet(int mask) const { return (_flags & mask) ? true : false; }`. `!= 0` or a plain `return _flags & mask;` lose the `sltu` (54 diffs); the ternary keeps it. Needs a ruling (new inline; boolean ternary).
- `func_0014A3B0`: `_refList.instantiate(pool)` then `setCount(count, 4)`, loop calling slot 0x6C. igDirEntry slot 0x6C renamed to take the igIGBFile (config + `configure.py --split`): `vfunc6C__10igDirEntryFP9igIGBFile` and the four overrides (igExternalDirEntry, igExternalInfoEntry, igMemoryDirEntry, igObjectDirEntry; igMemoryDirEntry's reads file fields 0xB8/0xF0 from a1).
- Looked at, not tried: `func_0016C390` (igStringRefList-style resize: releases counted strings at -4 and fills with the string pool's empty string from `D_00470A60`, made on first use by `func_0014D240`/`func_0014D040`; needs the string-pool inline first).
- GATES alch133: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better, matched functions 7239 -> 7243.

## alch140, 2026-11-09
- Volume lane, smallest bare INCLUDE_ASM first. The bottom of `lsown.py 0 240` is mostly leftovers with known reasons: weak copy constructors and `igRef` destructors (position questions), `_Meta` getters (`0x1C97D0`..), function-local statics (`0x1ADB90`..). The plain C ones are the pixel converters at `0x1B8370`..`0x1B8900` and igClut's `0x19E3E0`/`0x19E6A0`.
- Exact and linked: `func_001B83E0` (1555 to 8888, backwards; `d` declared before `s`), `func_001B8610` (RGB to 1555; `alpha = (*a & 0x80) << 8; alpha &= 0x8000;` gives the target's registers, and `0xF8u` for the last term gives `srl`), `func_001B8840` (4/4 to 16-bit, backwards; `d`/`s` declared before being assigned, `lo` declared before `hi`, then `hi |= hi >> 4; lo |= lo << 4; *d = hi << 8 | lo`).
- Near misses (rows): `0x1B8460`, `0x1B8740`, `0x1B87C0`, `0x1B8900`, `0x19E3E0`, `0x19E6A0`. `0x1B8370` is an 8-bit indexed to 32-bit expansion through an `igClut` (sets `_clutDirty`, clamps the index to `_numEntries`, reads `_pData` as `unsigned int`): 4 diffs with the locals declared first (table, max, s, d) and assigned in target order; a clamp ternary is worse (`movz`).
- GATES alch140: build OK, gates 4/4 passed, 0 WARN/HIT, 3 better (3 now 100%), 0 worse, 0 new; matched functions 7250 -> 7253.

## alch136, 2026-11-09
- No new exact functions. `alchemy_1911B0.c` now declares `func_0013DD80` as returning `int`, like its definition.
- `vfunc58__19igPsx2ThreadManagerFP8igThread`: the mwdump shows the locals numbered in first-assignment order (id, priority, list, index) and coloured in descending vreg order, so id gets s3. The target colours id first (s0), which needs id's vreg after the list and index. An assignment inside the argument (`ChangeThreadPriority(id = GetThreadId(), 1)`, 18 diffs) and a trial `igTDataList<T>::append` inline (17 diffs, same colouring, so an inline's locals do not get later vregs) change nothing. Declaring the four locals at the top without initialisers (priority, list, id, index) gives 10 diffs: declaration order does move priority and list to the target's s3/s2, but id/index stay swapped in every order tried. Committed under NON_MATCHING; row updated.
- `func_0013A500`/`func_0013A800`: the tests as four separate `return` statements give the same 41/43 diffs as alch131's forms. Row updated.
- `vfuncC0__14igEventTrackerFv` takes a size (a1): `func_0013FDF0(this, size)`, then `_hashIndex` setCapacity/setCount(size, 4), filled with `D_003F0280`, then the `_eventRecords` walk calls slot 0x6C as `igResult vfunc6C(int offset, int* value)` (sret at sp+0x78) and, on `D_0042B270`, slot 0xBC as `vfuncBC(value, offset)`. It needs those three slots renamed first (config + `configure.py --split`); not started.
- GATES alch136: build OK, gates 4/4 passed, 0 WARN/HIT, 1 better (0 now 100%), 0 worse, 0 new; matched functions 7247 -> 7247.

## game39, 2026-11-09
New C for small `INCLUDE_ASM` game functions in units earlier lanes had not worked (`game_3D6B00`, `game_32E630`, `game_3AC190`, `game_2C3500`) and the game38 open targets. 2 new exact, both linked (unguarded).
- `game_3AC190` (1): `func_003AD670` (opcode: 0x80 while any of the 32 entries of `D_005053B0` has bit 0 set and bit 1 clear, else clear `D_005055B0` and 0x81). The entry pointer walked beside the index (`UnkWaitEntry *e = D_005053B0; for (i = 0; i < 32; i++, e++)`) gives the game's registers; `D_005053B0[i]` swaps the pointer and the index.
- `game_2C3500` (1): `func_002C7A50` (`func_002AE340(D_004869B0, i)` for the 256 slots, returns 0x81).
- NON_MATCHING with rows: `func_003D7310`, `func_003D7370` (kd4 `nop`), `func_003324D0`, `func_00332570` (`nop`s, registers; `UnkAnim.states` and `UnkAnimStateList` added), `func_002AA8E0`, `func_002AA950` (kd3; `UnkTimedObj.unk116`/`unk118`, `D_00415130`; prototypes now `(s32 arg0, s32 key)` with `func_002A72C0` passing its two arguments, as `func_002A7290` does), `func_002B5E80` (registers; `D_0048F810` retyped from `char[0x30]` to `UnkTrackSlot *`, `D_0048F82C` declared).
- Loops in game code nearly all carry the game's `nop`s (kd4); the small open loop functions are poor targets for 2.3.
- GATES game39: build OK, gates 4/4 passed, 0 WARN/HIT, 9 better (2 now 100%), 0 worse, 0 new; matched functions 7239 -> 7241.

## alch135, 2026-11-09
alchemy_1DDC30's `func_0013A480` callers, smallest first. 3 exact, all linked (unguard_loop: 3 taken out of the guard, byte-identical). GATES alch135: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better (3 now 100%), 0 worse, 0 new; matched functions 7247 -> 7250.
- `vfunc74__19igInterpretedShaderFv`: the pool from `func_00160E30(this)`, the old `_processor` released, then `_processor._ptr = igInterpretedShaderProcessor::instantiateFromPool(pool)` (igref2's order written out; `igRef<T>::instantiate` would call the base class's `instantiateFromPool`); then `igShader2::vfunc74()` and `igBitMask* mask = _passMask; mask->_bitCount = 0; mask->setCount(0, 4);` (reading `_passMask` twice reloads it after the store: 16 diffs). `setCount(0, ...)` folds to the target's `cap < 0` test.
- `func_0022EC60` (register a traversal function for a meta): `setCount(index + 1, 4)` when `index >= _count`, then the store written out as `count != 0 && index >= 0 && index < count` on one `getCount()`. igTraversalFunctionList derives from igDataList in our headers, so `igTDataList<T>::set` is not available; `set`'s missing `index >= 0` only folds away for a constant index.
- `func_00229AA0` (igSorter: append `_lightAttrs`, then `_firstAttrs`, to `_dlist->_contents`): the attribute local first, then reread2's order: `igAttr* attr = sorter->_lightAttrs; int index = sorter->_dlist->_contents->getCount(); igNonRefCountedAttrList* list = sorter->_dlist->_contents;` (without the attribute local: 52 diffs). igSorter.h now has typed fields 0x0C-0x28 from its arkRegisterFields.
- `func_00231A20` (append, `func_002317C0` places the new last index, remove the last when it moved): guarded, 9 diffs, registers only (row).
- `func_00201D50` (attr push with `_cachedOverride`): an inline `igTDataStack<T>::push(const T&)`, also through an `igTDataStack<igMatrixOptStateAttr*>` cast, does not spill `attr` (48 diffs, `attr` in a fifth saved register); not kept (row).
- Scripts in `build/alch135/`: blocks `b1.txt`-`b7.txt`, `g231.c`.

## cwrt4, 2026-11-09
CodeWarrior runtime: the two ruled names, the compiler-id entries, the throw dispatch. No new exact function.
- Named `__nw__FUi` (`0x100660`) and `__throw` (`0x102380`) in `config/symbol_addrs.txt`; the four game callers of `operator new` and the runtime's uses renamed; `configure.py --split`, fresh build byte-identical.
- **Class form of `func_001005F0`/`func_00101370` not swapped in.** A guarded block `std::bad_alloc::~bad_alloc() {}` defines `__dt__Q23std9bad_allocFv`, so try.py finds no `func_001005F0` in the base object ("not found (base)") and a NON_MATCHING build would leave `func_001005F0` undefined. The swap needs the addresses renamed first: `__dt__Q23std9bad_allocFv` (`0x1005F0`), `__dt__Q23std13bad_exceptionFv` (`0x101370`), and for the inlined base `__dt__Q23std9exceptionFv` (`0x100530`, now exact as `extern "C"`). cwrt2's written-out bodies stay.
- The third class is `std::bad_exception` (type record `0x4253F0`, `what()` = `func_00102300`).
- `docs/compiler-id.md`: differences 29 (short destructor flag) and 30 (exception-spec pad placement; numbered 7 and 8 by the lane, renumbered at the merge so they don't clash with the matching-notes list).
- `func_00100CA0` (throw dispatch) NonMatching, 70 diffs (95 vs 100 instructions). Apart from register order it misses on two points (row): the handler record's type offset is stored through a computed address and then null-checked into the same slot, and the 8-byte adjustment is read with `ld` before the pointer-type branch. A `long long` copy (`offset = adjust`) gives the `dsll32`/`dsra32` that equiv_check wants; an 8-byte struct copy adds a stack slot (144-byte frame).
- `func_00102140` (index lookup) written (95 diffs, 106 vs 110) but **not committed**: equiv_check WARN (constants differ: original `sll 32`, `sra 32`). The original converts the pc to `int` twice (around `& ~1`); `void*`, `unsigned int` and a `long long` parameter all give no extension. The body is in `build/cwrt4/d1.txt` in the lane's worktree. The original also jumps to the found-entry code from inside the search loop, where a `break` costs a move.
- Types added to the unit: `IndexEntry`, `ExceptionRange` (24 bytes), `HandlerRecord`, `CatchInfo`, named fields of `ThrowContext`; `func_00102450` takes `(range, pc)` (the pc is in `a1` at the call; still exact).
- GATES cwrt4: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (0 now 100%), 0 worse, 0 new; matched functions 7247 -> 7247.
- Blocks in `build/cwrt4/`: `c2.txt`-`c7.txt` (`func_00100CA0` variants), `d1.txt`, `d2.txt` (`func_00102140`).

## game40, 2026-11-09
- Medium functions (50-150 words) in `game_3BC880`, `game_317E20`, `game_32E630` with no row: `game_317E20` has none left; `game_32E630`'s `func_003322F0`/`func_003323E0` carry `cvt.w.s` (kd7), `func_00335150`/`func_00335580` were not tried.
- No new exact functions. `func_003BE560` (`game_3BC880`) put in as NON_MATCHING (loop form, kd1, kd4); its declaration now returns `u16`.
- `func_003C5880`/`func_003C5980`: kd7 plus a return narrowing 2.3 drops even for `return (s16)(...)`; kept as assembly (equiv_check WARN); the row describes the body.
- `func_003BC9F0` reads a 0x6C-byte record per side at `D_0048FDE0` + 0x8C8 (`lhu` at 0, compared with the actor's 0x140); no type has that stride yet. Its control flow carries kd4 `nop`s.

## alch138, 2026-11-09
Volume lane on alchemy_1169E0: bare functions of 16-64 bytes, smallest first, extern "C" bodies with the owner type as the first parameter. 24 exact, all linked (unguard_loop: 24 taken out of the guard, byte-identical). GATES alch138: build OK, gates 4/4 passed, 0 WARN/HIT, 24 better (24 now 100%), 0 worse, 0 new; matched functions 7250 -> 7274.
- Exact: `func_0013F9F0`, `func_0016E130` (slot 0x84 with the value's address), `func_0013B920`, `func_0013C380`, `func_0013B7C0`, `func_0013C2E0`, `func_0013B320` (directory lookups through `func_00161F90`), `func_001681C0` (igResource `_directoryList` append), `func_00145F90` (igFile `_openMode`), `func_0015DEB0` (meta `_children` count: a local and `if (!children) return 0;`; the ternary missed by 3), `func_0015D1E0` (slot 0x58 at `data + source->_offset`), `func_001670A0`/`func_00167080` (igRegistry `_valueTable` count/element), `func_0013DF00`/`DF30`/`DF60` (set a string obj, return 1), `func_0016AEE0` (strlwr), `func_0016AF10` (sscanf `" %i "` == 1), `func_0013D210` (igStringRef by value from a string list), `func_00160B60`, `func_0018BA60`, `func_0018BD60`/`BD90`/`BDD0`.
- Left bare after two tries: `func_0013B940` (directory info by index: the original tests `index < 0` with `slti`+`bnez` and keeps a separate `return 0` after the inner then-branch; early returns give `bgez`/`bltz` and one shared zero; next: an inline bounds helper whose lower bound is a constant 0), `func_0015C740` (align up: the original keeps `mask` in `v0`; a `mask` local and an `alignment` local both put it in `v1`).
- Owners still unknown for most other 16-48 byte targets (`func_00145200` family with an array at 0x50 and two-bit flags at 0x4C, `func_00163A30`/`A40`, `func_00186A40`/`A50`/`A90`, `func_001372D0` with a char[128] at 0x30C, `func_0016B000`).
- Blocks in `build/alch138/`: `b1.txt`-`b5.txt`.

## alch139
Volume lane on `alchemy_1DDC30` (from `5d8fc04`).
- Exact and linked: `vfunc44__23igTraversalFunctionListFv` (plain `_count < _capacity` trim), `igSceneInfo::vfunc58`, `igShaderInfo::vfunc58`, `vfunc24__26igPsx2EnvironmentMapShaderFv`, `vfunc28__15igCompiledGraphFv`.
- igInfo slot 0x58 is `igObject* vfunc58(const char* name)` (igInfo's own body at 0x14C8A0 returns the object field of that name through the meta). Renamed `Fv` -> `FPCc` for igInfo, igSceneInfo, igShaderInfo, igTextureInfo and igAnimationDatabase (symbol_addrs, INCLUDE_ASM lines, headers). Every igInfo subclass that declares slot 0x58 has to change with it, or its vtable gets a new slot (igAnimationDatabase's did: the build failed on `__vt__19igAnimationDatabase`).
- `vfunc28__15igCompiledGraphFv`: the registry pointer is loaded before the flag, as in `igVisualContext` (alchemy_1911B0): `igRegistry* registry = D_00470908->_registry; bool value = D_0046E7A0;` (7 diffs the other way round).
- Not written: `vfunc58__18igCompileTraversalFv` passes its argument on to `igTraversal::vfunc58`, so igTraversal slot 0x58 takes one (probably `apply`'s `igNode*`): a rename of the five `vfunc58__..TraversalFv` symbols first. igGeometry `vfunc40`/`vfunc68`/`vfunc6C` store 0/1/2 into 0x18 of the object at `this + D_00473D78->_offset` (an unidentified meta field). `vfunc4C__18igTimeTransform1_5Fv` needs igObject slot 0x4C's argument (compared with `igTimeTransform::_Meta`).
- GATES alch139: build OK, gates 4/4 passed, 0 WARN/HIT, 5 better (5 now 100%), 0 worse, 0 new; matched functions 7250 -> 7255.
- Scripts: `build/alch139/own.py` (alch126's, output path changed), `build/alch139/lst.py` (owners.tsv with a compact asm fingerprint, skipping the `sw zero; jr` igRef stubs).

## alch141, 2026-11-09
PS2 layer, 3.0.3-020716. Exact and linked (6): `func_00257D30`, `func_00259A70`, `func_0025B1F0` (alchemy_251940), `func_00246400`, `func_00246520` (alchemy_246400), `func_00241F60` (alchemy_241750). GATES: build OK, 4/4, 0 WARN/HIT, 10 better (6 now 100%), 0 worse; 7250 -> 7256; unguarded, byte-identical.
- Types: `func_00244690` returns `int` (alch124 ruling). `func_0025AF60` takes `(Ps2Alarm*, int)` (it is queued with `func_0025BBC0`; parameters unused, code unchanged).
- `func_00259A70`: the 256-word clear is a `do { } while (i < 0x100);` (the `for` adds an entry branch), as alch97's `func_00240D00`.
- `func_00257D30`: locals `bit, i, r` in that order (the reverse order rotates three registers); returns `s64` from `(int)~r`.
- `func_00246400`: `while (i < 10 && D_0047A870[i]._00 != 0) i++;` (a `for` with `break` puts the load before the bound test); `D_0047A874` resolves as `D_0047A870[i]._04`.
- `func_00246520`: read `s->_00` into a local before the bit-2 write (the game loads it first).
- `func_0025B1F0`: plain; `D_0047D580` is re-read after its store without `volatile`.
- NON_MATCHING drafts in src (rows): `func_00251EF0`, `func_00251FD0`, `func_00260FB0` (a `nop` after a load at a block end that the game lacks), `func_00246DA0` (bitfield VIF/GIF templates; inline packet helpers for a ruling). Row only: `func_0024D430`.
- Scripts: `build/alch141/guard.py UNIT BLOCKS` (puts non-exact blocks in as NON_MATCHING), `unw.py`.

## alch142 (2026-11-09, salvaged at the merge: the lane ended on an API timeout before reporting)
- `func_001B8740` and `func_001B87C0` (RGBA32 to RGBA5551 / RGBA4444 with the PS2 alpha conversion) are exact with `i++, src++, dst++` in the `for` header (alch140's next step); linked by the orchestrator's `unguard_loop` run on main.
- Uncommitted work at the timeout: a draft of the function-local static meta table `func_001ADB90` (`static char initialized; static igMetaObject* table[5];` filled on first call, with three list headers included). Not tested; saved as `build/tools-shared/worker_tools/alch142/uncommitted_static_table.diff`.

## alch145, 2026-11-09
PS2 layer, 3.0.3-020716. Exact and linked (1): `func_00251D90` (alchemy_251940), the 3x3 determinant of nine float arguments (the ninth on the stack), written as the plain cofactor sum `a*(e*i - f*h) - d*(b*i - c*h) + g*(b*f - c*e)`. GATES: build OK, 4/4, 0 WARN/HIT, 3 better (1 now 100%), 0 worse; 7288 -> 7289; unguarded, byte-identical.
- NON_MATCHING drafts in src (rows): `func_00252090` (6 diffs, colouring), `func_00252140` (30 diffs, a re-read of `D_0047D600[i]`).
- Levers: a loop that starts at a parameter needs `for (i = start; ...)` with a separate local to hoist the base addresses (`for (; i <= n; ...)` on the parameter does not). `n = bit ? x : 0` as `if`/`else` gives `b`+`lw`; as ternary or `n = 0; if` a fall-through with an extra `nop` after the `lw`. Two bit tests read into locals first give the early `srl` of the second.
- `n = 0; if (...) n = ...` on `func_00251EF0`/`func_00251FD0`: same `nop` (row updated).
- No bare `INCLUDE_ASM` function left under 40 instructions in the six units except the Skip list; `func_0024A260`, `func_0024CF30` are the next unworked ones.

## alch147
Volume lane on `alchemy_1DDC30` (from `96ba30c`).
- igTransformSequence slot 0x88 is `void vfunc88(int index)` (igTransformSequence1_5 removes key frame `index` from the time list and each driven channel's list with `func_0013A690(list, index, elementSize)`); igAnimationHierarchy slot 0x64 is `int vfunc64(const char* name)` (igSkeleton: the bone index by `strcasecmp` of the name, -1 if none). Renamed `vfunc88__22igTransformSequence1_5Fv` -> `Fi` and `vfunc64__10igSkeletonFv` -> `FPCc` (config, INCLUDE_ASM lines, headers including the pure base slots), then `configure.py --split`.
- Exact and linked: `vfunc88__22igTransformSequence1_5Fi` (plain; `_drivenChannels & 2 || _drivenChannels & 4` for the quaternion list), `vfunc64__10igSkeletonFPCc` (`for (i = 0; i < _boneInfoList->_count; i++)`, the bone name or `D_0042F108`).
- GATES alch147: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (2 now 100%), 0 worse, 0 new; matched functions 7294 -> 7296. Unguarded, byte-identical.
- Left bare after two tries (no body kept):
  - `vfunc40__22igTransformSequence1_5Fv` (duration = last time - first time when it is -1): `int last = _timeListLong->getCount() - 1; long* times = ...` leaves 7 register diffs (the game keeps the list in a1 and overwrites it with the data, the count in v1); a direct `[_count - 1]` folds to `ld -8`. Next: one list local read with `getCount()`, then the data.
  - `vfunc74__22igTransformSequence1_5Fv` (`_keyframeTimeOffset + first time if vfunc94()`): a local set before the call goes to s0; a ternary or if/else gives a `b` over a second `ld 0x50` (11 diffs). The game sets `v1 = 0` in the `beqz` slot and `move v1, v0` after the call. Next: `int n = vfunc94(); long first = 0; if (n) first = vfuncD8(0);`.
  - `findBinding__11igAnimation...` (24 diffs): the game re-reads `_bindingList` each iteration and tests `_reflectTrack` with `sltu; bnez` (a bool made from the pointer), which points to an inline accessor; not found.
  - `vfunc80__6igNodeFP6igNode` (removes a parent: find, `func_0013AA20`, returns `result == D_0042B270`): the game spills `parent` to 0x1C(sp) before re-reading `_parentList`, so the inlined find takes a reference bound to the parameter itself. Inline `find(igObject* const&)` + `igResult remove(...)` on igNonRefCountedObjectList give no spill (39 diffs; header reverted). Next: the inlines on `igTNonRefCountedObjectList<T>` taking `T* const&` (no conversion temporary).
- Not for a volume lane: the 13 igXxxAttrPool-style `instantiateVtable` functions (176 bytes) inline a constructor chain through an unregistered template base with its own vtable (0x0046C7B0 for igTimeAttrPool); that template class comes first. `func_0021CE00`, `func_00220BB0`, `func_00225D90` have unknown owners.
- Scripts: `build/alch147/own.py`, `lst.py` (alch139's, output paths changed).

## sig7, 2026-11-09
Signature lane on alchemy_1169E0 (from `4df3251`), working down sig5's `scan.txt`. Renames in `config/symbol_addrs.txt` and the `INCLUDE_ASM` lines, headers tagged `hand: sig7`, `configure.py --split` after the source edits, fresh build byte-identical after each.
- igMemoryPool `char* vfuncDC(const char* string)` and `char* vfuncE0(const char* string, unsigned short alignment)` (strdup through 0xC4 / `alloc`; the alignment goes on in `a2` untouched). `vfuncDC__12igMemoryPoolFv` -> `...FPCc`, `vfuncE0__12igMemoryPoolFv` -> `...FPCcUs`. Both bodies exact first try: `char* copy = (char*)vfuncC4(strlen(string) + 1); strcpy(copy, string); return copy;`.
- igFile `igResult vfunc54(OpenMode mode)` (sret in `a0`, this in `a1`, the mode in `a2`; slot 0x5C calls it with constants 0-7 from fopen strings). `vfunc54__11igMediaFileFv`, `vfunc54__10igPsx2FileFv` -> `...FQ26igFile8OpenMode`; `func_00151CD0` -> `vfunc54__12igMemoryFileFQ26igFile8OpenMode` (new line). objdiff confirms the nested-enum mangling.
- Exact: `vfunc54__12igMemoryFileFQ26igFile8OpenMode` first try: `if (_bIsOpen) return D_0042B270; if (mode == kDefaultOpenMode) mode = _openMode;` then a switch whose write modes (1, 2, 3, 5, 6) `return D_0042B278;`, then `default: return D_0042B278;`, then `case kRead: case kReadBinary:` with `void* buffer; int size; func_00151C10(_fileName._string, &buffer, &size);` and the member stores in address order. The game has two separate failure blocks (jump-table target and out-of-range), hence the listed write cases before `default` (ruling asked).
- Not retyped: slot 0x5C. igMediaFile/igPsx2File return `this` or NULL (`(name, mode string)`, name passed on to `func_00145E90` in `a1`), igMemoryFile returns `result == D_0042B270` (0/1). One return type has to cover both; undecided.
- igMemoryPool 0xF8-0x134 (the tracked allocation family) not retyped: 0xFC-0x134 take the plain slot's arguments plus four or more tracking arguments (some on the stack, `0x150($sp)`), and 0xF8 `(record*, flags, depth)` needs igEventTracker slot 0x60 typed first.
- GATES sig7: build OK, gates 4/4 passed, 0 WARN/HIT, 3 better (3 now 100%), 0 worse, 0 new; matched functions 7364 -> 7367. All three linked (unguard_loop, byte-identical).
- Scripts in `build/sig7/`: `hdr1.py`, `hdr2.py` (the two header/config edits), blocks `b1.txt` (DC/E0), `b2.txt` (igMemoryFile 0x54), pairs `p1.txt`.

## sig5, 2026-11-09
Signature and body lane on alchemy_1169E0 (from `5e04d04`). 6 exact, all linked (unguard_loop twice, build byte-identical).
- Exact: `vfuncC0__19igCompoundMetaFieldFPvPvP11igDirectoryb`, `vfuncC4__19igCompoundMetaFieldFPvPvP11igDirectoryb` (first try: `int size = 0; int count = _fieldList->_count; int base = _offset;` then `size += field->vfuncC0((char*)data + field->_offset - base, (char*)memory + field->_offset - base, directory, swap);`), `vfuncC4__20igMemoryRefMetaFieldFPvPvP11igDirectoryb` (igRef C4's form plus `if (_memType == NULL && this != D_0046F9E0) _memType = ((igMemoryDirEntry*)entry)->_memType;`), `vfuncC0__17igStringMetaFieldFPvPvP11igDirectoryb` (second try: `char** string = (char**)data; char* cur = (char*)memory;` declared in that order and `return cur - (char*)memory;`; a separate `start` local or no `string` local gives 7-10 register diffs; `int length = strlen(*string) + 1; length = (length + 3) & ~3;` keeps the two `addiu`), `vfunc70__12igMemoryFileFPCce`, `vfunc74__12igMemoryFileFPCce` (`return -1;`).
- Rename: igFile slots 0x70/0x74 are `int (const char* format, ...)`. igMediaFile and igPsx2File store `a1` as a word and `a2`-`t3` as doublewords (0x2D0 frame for 0x70, a 0x4000-byte buffer for 0x74); igMemoryFile's stubs store `a2`-`t3`. `vfunc70/74__11igMediaFileFv` and `__10igPsx2FileFv` -> `...FPCce`; `func_00151F70` -> `vfunc70__12igMemoryFileFPCce`, `func_00151FA0` -> `vfunc74__12igMemoryFileFPCce` (new lines in `config/symbol_addrs.txt`). Headers tagged `hand: sig5`.
- `vfuncC0__14igRefMetaFieldFPvPvP11igDirectoryb`: two tries, 156 then 90 diffs (row). `vfuncBC__19igCompoundMetaFieldFP8igObject`: the 0xBC caller `func_0015FAE0` adds the result with no `addu v0,v0,zero`, so slot 0xBC returns a 32-bit int; the extension in the compound loop has another cause (not tried this lane).
- igString C4 (168 lines) inlines the string pool (`D_00470A60`, `func_0014D190`, `func_0016BEE0` release) three times; it needs the pool inline first (as `func_0016C390`, "## alch133").
- Placeholder scan: `build/sig5/scan.py asm/nonmatchings/alchemy/alchemy_1169E0` lists 169 `vfunc*Fv` bodies that read `a1`-`a3` before writing them (heuristic: straight-line, no delay-slot handling). Not retyped yet.
- GATES sig5: build OK, gates 4/4 passed, 0 WARN/HIT, 6 better (6 now 100%), 0 worse, 0 new; matched functions 7354 -> 7360.
- Scripts in `build/sig5/`: `hv.py` (the header retype), `scan.py`, `docs.py`; blocks `b3.txt` (exact C0/C4 set), `b4.txt` (stubs), `b5.txt` (igRef C0, 90 diffs); pairs `p1.txt`.

## sig2, 2026-11-09
Bodies for the igMetaField slots sig1 retyped, on alchemy_1169E0 (from `b328ebe`). No renames this lane.
- Exact and linked (11; unguard_loop twice, build byte-identical): the array overrides `vfuncC4`/`vfuncC0` of igRawRefArrayMetaField, igStringArrayMetaField, igMemoryRefArrayMetaField, igObjectRefArrayMetaField (8), `vfuncC4__20igObjectRefMetaFieldFPvPvP11igDirectoryb`, `vfuncBC__11igMetaFieldFP8igObject`, `vfuncC4__14igRefMetaFieldFPvPvP11igDirectoryb`.
- Array overrides: `char* item = (char*)data; char* cur = (char*)memory; char* start = cur;` declared in that order (item s3, cur s2, start s1), loop `cur += Base::vfuncC4(item, cur, directory, swap); item += 4;`, `return cur - start;` (C0: `(cur - start + 3) & ~3`). The base is the direct parent, qualified; where it does not override the slot the call binds to igRefMetaField's. Advancing the parameters in place gives 10 diffs (parameters take the high registers).
- `igMetaField::vfuncBC`: `int size; if (!_persistent || _isRunTime) { size = 0; } else { size = (_size + 3) & ~3; } return size;` (the `?:` return gives 10 diffs).
- `igRefMetaField::vfuncC4`: `void** slot = (void**)data;` first (puts directory in s1, the slot in s0), one `if (directory != NULL && *(int*)memory != -1)` test, then `int index = *(int*)memory;` (nested ifs with the index read first store and reload it, 36 diffs); the swap is `if (!D_0046FCC8) igIntMetaField::registerClass(); D_0046FCC8->vfuncC8(&index, 1);`.
- Left bare (row updated): `func_0015C780`, `vfuncBC__17igStringMetaFieldFP8igObject` (block layout), `vfuncBC__19igCompoundMetaFieldFP8igObject` (one sign-extension `addu`).
- Not started: igCompound C0/C4, igString C0/C4, igMemoryRef C4, igRef C0, the varargs slots 0x70/0x74 (the rename touches igFile, igMediaFile, igMemoryFile, igPsx2File; check every override's body first), task 3 (placeholder scan).
- GATES sig2: build OK, gates 4/4 passed, 0 WARN/HIT, 11 better (11 now 100%), 0 worse, 0 new; matched functions 7316 -> 7327.
- Blocks in `build/sig2/b1.txt`-`b5.txt` (b3 and b5 are the exact ones).

## sig3, 2026-11-09
Signature lane on alchemy_1911B0 (from `b328ebe`): three slot retypes, each renamed in `config/symbol_addrs.txt` and the `INCLUDE_ASM`/definition lines (`build/sig3/rn.py PAIRS`), headers tagged `hand: sig3`, `configure.py --split` after the source edits, gates with a fresh build byte-identical after each. Then 5 exact, all linked (unguard_loop, byte-identical).
- igCapabilityManager `int vfunc54(int capability)` and igVisualContext `int vfunc8C(int capability)`: `vfunc54__26igGenericCapabilityManagerFi`, `vfunc54__32igVisualContextCapabilityManagerFi` (passes `capability` through; still exact), `vfunc8C__19igPsx2VisualContextFi`.
- igPointSpriteExt `void vfunc78(unsigned short count, unsigned short offset)` (the PS2 override hands both to `igVisualContext::vfunc110`, whose last two arguments are `unsigned short`; no zero-extension in the override), `void vfunc84(igVertexArray*, unsigned int* format, int count, int access)` (passed on to `igVertexArray::vfunc58`), `bool vfuncAC(unsigned int* format)` (vfunc84 calls it with the format in `a1`; both existing bodies ignore it and stay exact). Six renames `Fv` -> `FUsUs` / `FP13igVertexArrayPUiii` / `FPUi`.
- igObject `void vfunc4C(igMetaObject* meta)`: 8 renames `Fv` -> `FP12igMetaObject` (igObject, igPrimLengthArray1_1, igPsx2Image, igGeometryAttr1_5, igPsx2VertexArray1_1, igTimeTransform1_5, igTransformSequence1_5, igVertexArray1_1); the three C definitions stay exact.
- Exact: `vfunc8C__19igPsx2VisualContextFi` (cases written in body address order 0-6, 8, 22, 7, 9-17, 23, 21, then `case 18: ... case 28: break;` and `return 0` after the switch: the table runs to 28 and those entries point at the post-switch `return 0`; without them the bound is `sltiu 24`), `vfunc78__20igPsx2PointSpriteExtFUsUs` and `vfunc84__20igPsx2PointSpriteExtFP13igVertexArrayPUiii` (first try; vfunc84's local format copy is modified in two statements `&= 0xFFF0FFFF; |= 0x20000;`, the test re-reads `*format`), `func_001A3980` (sibling of `func_001A3A70` with order 100 and a final `image->vfunc4C(igImage::_Meta)`), `vfunc4C__18igTimeTransform1_5FP12igMetaObject` (`if (igTimeTransform::_Meta == meta)`: `meta == _Meta` swaps the `bne` operands; `_biasLong = 1000000000 * _bias;` gives the `litodp`/`dpmul` order).
- `case N: break;` labels sharing the post-switch return may need a ruling (they are what extends the jump table).
- GATES sig3: build OK, gates 4/4 passed, 0 WARN/HIT, 5 better (5 now 100%), 0 worse, 0 new; matched functions 7316 -> 7321.
- Scripts in `build/sig3/`: `rn.py`, pairs `p1.txt`-`p3.txt`, blocks `b1.txt`, `b2b.txt`, `b3.txt`, `b4.txt`.

## sig1, 2026-11-09
Signature sweep on alchemy_1169E0: three slot retypes, each renamed in `config/symbol_addrs.txt` and the `INCLUDE_ASM`/definition lines (`build/sig1/rn.py PAIRS`), `configure.py --split`, fresh build byte-identical after each. Then 7 exact, all linked (unguard_loop: 7 taken out of the guard, byte-identical).
- igMetaField (10 headers, tagged `hand: sig1`): `int vfuncBC(igObject*)`, `int vfuncC0(void* data, void* memory, igDirectory*, bool swap)`, `int vfuncC4(same)`, `int vfuncD0(igObject*, const char*)`. Renamed 22 overrides `...Fv` -> `...FP8igObject` (BC: igMetaField, igCompound, igString), `...FPvPvP11igDirectoryb` (C0/C4 of igMetaField, igCompound, igMemoryRefArray, igMemoryRef (C4), igObjectRefArray, igObjectRef (C4), igRawRefArray, igRef, igStringArray, igString), `vfuncD0__11igMetaFieldFP8igObjectPCc`. `bool` for the last argument is a choice: every body tests it with a plain `beqz` and every caller passes a register through, so `int` would compile the same.
- igEventTracker: `vfunc6C__14igEventTrackerFiPi`, `vfuncBC__14igEventTrackerFii`, `vfuncC0__14igEventTrackerFi` (no subclass overrides them).
- igMemoryPool `init(void* block, unsigned long size, bool arg)`: `init__17igAliasMemoryPoolFPvUlb`, `init__18igMallocMemoryPoolFPvUlb`, `init__17igArenaMemoryPoolFPvUlb`, `init__17igStackMemoryPoolFPvUlb` (the game's three constant-argument calls in `game_317E20.c` compile the same).
- Exact: `igMetaField::vfuncC0`/`vfuncC4` (memcpy one way or the other, then `vfuncC8(ptr, 1)` when swapping, `return _size`), `igMetaField::vfuncD0` (`void* data = (char*)object + _offset; if (data != NULL) return vfuncD8(data, string); return 0;`), `func_0015C810` (`(vfuncC4(object + _offset, memory, ...) + 3) & ~3`), `func_0015C7D0` (`int size = vfuncC4(..., (char*)memory + 4, ...) + 4; return (size + 3) & ~3;`; written in one expression the `+ 4 + 3` folds to `+ 7`), `igEventTracker::vfuncC0` (end declared before the walk pointer and the record length before the offset: the other order swaps s2/s3 and s0/s1), `igStackMemoryPool::init` (`if (!_isActive) { ...; return D_0042B270; } return D_0042B278;`). `D_003F0280` declared `extern "C" int` (the fill loop reloads it after each store).
- Left bare after two tries (row): `vfuncBC__11igMetaFieldFP8igObject`, `func_0015C780`.
- Not started: the varargs `func_00151F70`/`func_00151FA0` (slots 0x70/0x74).
- GATES sig1: build OK, gates 4/4 passed, 0 WARN/HIT, 7 better (7 now 100%), 0 worse, 0 new; matched functions 7294 -> 7301.
- Scripts in `build/sig1/`: `rn.py` (rename pairs in config and src), `hd.py` (retype placeholder slots), `ins.py`, blocks `b1.txt`-`b5.txt`, `k1.txt`, pairs `p1.txt`-`p3.txt`.

## alch144
Volume lane on `alchemy_1DDC30` (from `9565c0f`); short run (setup and the rename took most of the clock).
- igTraversal slot 0x58 is `void vfunc58(igNode* node)`: `apply__11igTraversalFP6igNode` calls it with its node in `a1`, and igCommonTraversal/igCompileTraversal keep `a1` across their calls and pass it on to `igTraversal::vfunc58`. Renamed `Fv` -> `FP6igNode` for igTraversal, igCommonTraversal, igCompileTraversal, igFrustCullTraversal and igIntersectTraversal (symbol_addrs, INCLUDE_ASM lines, headers, the three C bodies), then `configure.py --split`. The already-exact tail calls stay exact.
- Exact and linked: `vfunc58__18igCompileTraversalFP6igNode` (plain body: `func_00207D50(this); func_002281D0(_sorter, _attrStack); if (_userTimeState) vfunc7C(); igTraversal::vfunc58(node);`).
- GATES alch144: build OK, gates 4/4 passed, 0 WARN/HIT, 1 better (1 now 100%), 0 worse, 0 new; matched functions 7288 -> 7289. Unguarded, byte-identical.
- Not started: `vfunc58__17igCommonTraversalFP6igNode` (reads lists through the object at 0x150 and calls `func_00201EF0`, one of the open near misses).

## alch143, 2026-11-09
Volume lane on alchemy_1169E0 (64-200 byte bodies). Exact and linked (2): `func_00161B00` (igObjectList append with addRef: `getCount()`/`getCapacity()`, else `func_0013A710`), `vfunc7C__12igMemoryFileFv` (was `func_00151FE0`, igMemoryFile getc; renamed in config + `configure.py --split`; `_iSeekPosition` read into a local first, the byte read before the store). GATES alch143: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (2 now 100%), 0 worse, 0 new; 7288 -> 7290; unguarded, byte-identical.
- `alchemy_241750.c`: `func_0018BDD0` declared `(void* block, int tag)` (callers pass `*p` and `(void*)node->_0C`).
- Left bare after two tries: `init__17igStackMemoryPoolFPvUii` (the game stores `size` with a plain `sd` and `arg` with a plain `sb`, so the slot is probably `init(void*, unsigned long, bool)`, a rename of every igMemoryPool `init`; its order is `if (!_isActive) { ...; return D_0042B270; } return D_0042B278;`), `func_0013AE30` (int-list find from `start`: the game sets the loop variable to -1 and returns it; `return -1` and `i = -1; return i;` both give `li v0,-1`), `vfunc5C__16igCallStackTableFi` (12 diffs with nested ifs; the game shares one `v0 = 0; b end` block for the index < 0 and count tests).
- Skipped: igMetaField `vfuncBC`/`vfuncC0`/`vfuncC4`/`vfuncD0` and their callers (`func_0015C780`/`C7D0`/`C810`) need slot signatures in about 15 headers first; `func_00151F70`/`FA0` are varargs (-1) slots 0x70/0x74 (`FPCce`, a rename); `func_00145220`/`290`/`300`, `func_0015AA70`, `func_00165FC0` have unknown owners.
- Script: `build/alch143/fp.py MIN MAX` (one-line opcode fingerprint per owners.tsv row).

## alch146 (2026-11-09)
- Exact and linked (unguard_loop, build byte-identical): `func_001B8460`, `func_001B8900`, `func_0019E3E0`, `func_0019E6A0`, `func_001ADB90`, `func_001ADC00`, `func_001ADC40`, `func_001ADCB0` (8; matched 7290 -> 7298).
- `0x1B8460`: `d = dst + count * 3 - 3;` assigned before `s = src + count - 1;` (d declared first too); plain body `s--; d -= 3;`. `(count - 1) * 3`, `&src[...]` and header increments are worse.
- `0x1B8900`: the `or` operand order follows locals: `a = pixel & 0xFF00; alpha = (a >> 9) + ((a >> 8) & 1); *dst = alpha << 24 | l << 16 | l << 8 | l;`. With alpha inline the inner `or` is reversed whatever the source order; an `out |=` chain gives the right order with the wrong destination register.
- igClut pair: `bool result = false;` (the `daddiu v0,zero,1` of a u8 local set in an if/else chain), `unsigned int i; unsigned char* data;` declared first (data a1, i a2), `result = true` after the loop, `else if (_fmt != 5) return false;` keeps the target's `beq fmt,5 -> exit`. `else if (_fmt == 5) return result;` or `return false;` give `bne` (1 diff); an empty arm, `result = false` in the arm and an empty inline helper are all folded away. The `!= 5` early return needs a ruling.
- Function-local static meta tables: alch142's draft was exact as written; `tools/cc.py`'s data placement already puts the guard byte at its `$gp` address and the array at its `D_00471Cxx` bss address, so unguard_loop links them with the build byte-identical; no tool change needed. `0x1ADC00`/`0x1ADC40`/`0x1ADCB0` the same way. `0x1ADD20` (8 entries) 4 diff, registers; `0x1ADDC0` needs a name for `D_004726F8`.
- `0x1B8370` 2 diff: `for (int i = 0; i < count; i++, s--, d--) { int index = *s; if (index >= max) index = max; *d = table[index]; }` with alch140's declarations; MWCC fills the clamp branch's delay slot from the join (`sll`), the target has `nop`.
- Gates: GATES alch146: build OK, gates 4/4 passed, 0 WARN/HIT.

## alch148, 2026-11-09
Volume lane on alchemy_1C9820 and alchemy_1027D0 (from `96ba30c`).
- Exact and linked (2, alchemy_1027D0): `vfunc60__14igMaterialAttrFP15igVisualContext` (one `igVec4f color` local passed to the context's getters 0x1A0/0x190/0x1A8/0x198 and this class's setters 0x84/0x7C/0x88/0x80, then `setShininess(context->vfunc180())`); `getMeta__17igImageMipMapListFv` was already exact and `unguard_loop` linked it.
- NON_MATCHING drafts in alchemy_1C9820 (rows): `func_001D41C0` (box corners, FP colours), `func_001DBE00` (quaternion to matrix), `func_001D4B70` (box contains sphere), `func_001D73B0` (sphere contains ray: s1/s2 swap only; defuse WARN proposed as known in `handoff/alch148-gate-proposals.txt`). `func_001D4C60` (box contains ray) gives the same 13-word swap and stays bare.
- Lever seen: `float len = ray->_len;` before the end point takes 0x1D73B0 from 46 to 13 diffs (the game loads the length once).
- Skipped as blocked: the 16-48 byte template members at 0x1DD7C0+ and 0x116460+, igRef destructor copies, `vfuncDC` sprintf bodies (1169E0 null-test row), VU0 transforms 0x1DB710/0x1DB7E0, `func_00103A30` (by-value matrix; the constructor calls 0x1D9A20).
- Scripts: `build/alch148/fresh.py UNIT MIN MAX` (bare INCLUDE_ASM functions by size with no hard-functions row), `guard.py UNIT BLOCKS NAME=comment...` (puts non-exact blocks in as NON_MATCHING).

## alch149 (2026-11-09)
- Exact and linked (unguard_loop, build byte-identical): `vfunc8C__7igImageFPUc21IG_GFX_TEXTURE_FORMATUiUsUs` (`0x1A3870`), `vfunc8C__11igPsx2ImageFPUc21IG_GFX_TEXTURE_FORMATUiUsUs` (`0x1B7B80`), `vfunc70__20igPsx2PointSpriteExtFv`, `func_001BE000` (4; matched 7302 -> 7306).
- igImage slot 0x8C retyped from its code: `vfunc8C(unsigned char* pixels, IG_GFX_TEXTURE_FORMAT format, unsigned int order, unsigned short x, unsigned short y)`, the sibling of `func_001A3A70` (format, x, y, order through slots 0x70/0x68/0x6C/0x78, then copy or adopt the pixels); igPsx2Image's override always calls slot 0x74 and copies. Config rename, then `configure.py --split` after the INCLUDE_ASM names are edited (a split run before that leaves no .s file for the new name).
- `igPsx2PointSpriteExt::vfunc70` mirrors the exact vfunc74: `_vertexArray = _context->vfuncEC();` then the `_usageFlags & 0x10` test with qualified base calls, `_inSpriteMode = true`.
- `func_001BE000`: the colour scaler value setter, `igVec4f::operator==` then member stores and `return func_0023F310(...)`; with a `bool` return MWCC adds `sltu` and a frame (58 vs 52), `int` is exact (tail `j`).
- Gates: GATES alch149: build OK, gates 4/4 passed, 0 WARN/HIT.

## alch150, 2026-11-09
PS2 layer, 3.0.3-020716, medium functions. Exact and linked (8): `func_0023EB10`, `func_0023EE60`, `func_0023EC80` (alchemy_23DC20), `func_0025CD00`, `func_0025CE20`, `func_0025D250`, `func_0025D3E0` (alchemy_25BE10), `func_0025BD00` (alchemy_251940). GATES alch150: build OK, gates 4/4 passed, 0 WARN/HIT, 11 better (8 now 100%), 0 worse, 0 new; matched functions 7316 -> 7324; unguard_loop on the three units, byte-identical.
- The GS-register setters are plain bodies once the context struct has the right bitfields: `Ps2DrawCtx` (23DC20) gains `unsigned short` bitfields for TEST at 0x138/0x140 (the in-byte fields still come out `lbu`/`sb`, the 8-bit AREF `lhu`/`sh`), ALPHA 2-bit fields at 0x110/0x118 with FIX bytes, bytes 0xE0-0xE2, bit 0 at 0x150/0x158. `Ps2DrawMode` (25BE10) gains bits at 0x34/0x3C, `unsigned short` bitfields at 0x68/0x70, 12-bit fields at 0x6C/0x74. Each context-0 branch is written out again for context 1 (the game duplicates the code).
- `func_0025BD00`: `volatile` on the semaphore id `D_0047D550` (loaded twice around the `D_0047A550` store) and on the interrupt mask words `D_0047EC40`/`D_0047EC48` (thread-shared state, ruled); the wait counter `D_0047D590` and the parameter are unsigned (`sltu`).
- 8-byte register copies (`ld`/`sd`) need a 64-bit member in the type: a `union Ps2GsReg { s64 _v; int _w[2]; short _h[4]; }` gives them; `{int, int}` structs copy as two words. A local pointer for a run of copies keeps the base in one register as the game does.
- NON_MATCHING drafts in src (rows): `func_0023EF80` (the `c.le.s`/`bc1t` `nop`, as `func_0024A260`), `func_0023E920` (a re-read of `D_0047A9D0` after a u16 table store), `func_0025EDC0` (pointer/value load order at the 0xB0 store).
- Looked at, not started: `func_00261070` (Timer 0 setup through stack shorts), `func_0024DA70`, `func_0024E050` (packets, `AddIntcHandler` with a byte-clear loop), `func_0025CFA0` (64-bit bitfields).
- Scripts: `build/alch150/fresh.sh MAX MIN` (unw.py rows with no hard-functions row), `docs_edit.py`, blocks `b1.txt`-`b10.txt`.

## sig4
Template lane on `alchemy_1DDC30` (from `b328ebe`).
- The pools' unregistered base is `template <class T> class igTObjectPool : public igObjectPool {};` in `igObjectPool.h` (`hand: sig4`). Its 12 instance vtables (`0x46AEA0`, `0x46B1A0`, `0x46C630`..`0x46CC30`, `0x46D230`) equal `igObjectPool`'s slot for slot (vtdump), so the template declares nothing; T is the element class each pool's `arkRegister` lists as its dependency (a naming choice: nothing in the code depends on it). The 12 pool headers derive from `igTObjectPool<T>` (forward `class T;`), hand-edited with `build/sig4/hdr.py`; the generator (`tools/alchemy_meta.py`) does not know the template yet.
- Linking needs the instance vtables named: without names ld fails with "`__vt__27igTObjectPool<10igTimeAttr>` defined in discarded section `.dead`". Added 12 `__vt__NNigTObjectPool<..> = ADDR; // type:u32` lines after the igTObjectList block in `config/symbol_addrs.txt` (`build/sig4/syms.py`), then `configure.py --split`.
- Exact and linked (13): the 12 `instantiateVtable` (`igTimeAttrPool`, `igMatrixObjectPool`, `igRenderPackagePool`, `igAnimationStatePool`, `igLightStateAttrPool`, `igBlendMatricesAttrPool`, `igTextureMatrixAttrPool`, `igModelViewMatrixAttrPool`, `igProjectionMatrixAttrPool`, `igVertexBlendMatrixAttrPool`, `igAnimationCombinerBoneInfoPool`, `igVertexBlendMatrixListAttrPool`), the same body as `igObjectPool::instantiateVtable`; and `vfunc74__22igTransformSequence1_5Fv` (`int count = vfunc94(); long first = 0; if (count) first = vfuncD8(0); return _keyframeTimeOffset + first;`, alch147's next step).
- Then the same recipe for `instantiateVtable__16igTransformStackFv` (exact, linked): `template <class T> class igTNonRefCountedObjectStack : public igNonRefCountedObjectStack {};` (`hand: sig4`, vtable `0x46D5D0` equal to the base's), T `igTransform` from the dependencies, `__vt__42igTNonRefCountedObjectStack<11igTransform>` named. Final GATES sig4: build OK, gates 4/4 passed, 0 WARN/HIT, 14 better (14 now 100%), 0 worse, 0 new; matched functions 7316 -> 7330.
- vtfix diag before and after: vtables 456, same 456, differ 0 (the instance vtables are weak and labelled in the assembly, so it does not compare them).
- `vfunc40__22igTransformSequence1_5Fv`: 7 register diffs with a `list` local and with `_timeListLong->` twice (row updated). The brief's 13th pool is not in this unit (`igAttrPool` derives from igObject directly).
- GATES sig4: build OK, gates 4/4 passed, 0 WARN/HIT, 13 better (13 now 100%), 0 worse, 0 new; matched functions 7316 -> 7329. Unguarded, byte-identical.
- Scripts in `build/sig4/`: `pools.py` (template vtable and element class per pool), `hdr.py`, `syms.py`, `mk.py` (blocks), `vtdump.py`/`vtfix.py` (copies, output path changed).

## toolsfix12
- `tools/alchemy_meta.py` now generates sig4's template bases (`TYPED_BASE`): a class over `igObjectPool` or `igNonRefCountedObjectStack` whose intermediate vtable equals the base's slot for slot and whose registration lists exactly one dependency (each entry's `registerClass` is `lui a0 / j 0x15E780 / addiu a0`, read directly since the tracker skips `j` tail calls) derives from `igTObjectPool<T>` / `igTNonRefCountedObjectStack<T>` with T that class, and the base header declares the template. The 13 class headers and `igObjectPool.h` generate equal to the tracked ones apart from the `hand: sig4` markers; `igNonRefCountedObjectStack.h` too, apart from its older alch1/alch3 marks. `igAttrStack` (same intermediate, three dependencies) keeps its plain base. A run changes no tracked file; fresh build byte-identical. Scripts: `build/toolsfix12/probe.py`, `probe2.py`, `cmp.sh`.

## alch151, 2026-11-09
PS2 layer, 3.0.3-020716, medium functions (from `5e04d04`).
- Exact and linked (1): `func_0023F310` (alchemy_23DC20), a 0x30-byte packet writer. Levers: the flush `func_00244560` takes no arguments (its body never reads a0; with `(1)` our compile repeats `li a0,1` in the `jal` slot), `if (!(cur < limit))` for the flush test (`>=` gives an `xori`), and `return 1` (the `li v0,1` at the end). A local `Ps2Sched` view in 23DC20 with the limit at 0x28 and the cursor at 0x30 as `unsigned int`.
- NON_MATCHING drafts kept: `func_0025C070` (2 diffs: the `lw` pair narrowed to `lhu` for a short store; gate flags it, value-equivalent, proposal in `handoff/alch151-gate-proposals.txt`), `func_00244560` (8 diffs, s0/s2 swap between the old and new list node).
- Bodies taken out after gate WARN/HIT (rows): `func_002412A0` (the game re-reads `D_0047A420` after storing it), `func_002525C0` (the game keeps each pointer step as its own `addiu`).
- Type changes: `Ps2Thread` (25BE10) gains `int _34; int _38; unsigned short _40;` in place of padding; `func_0025D510`'s first two params are `unsigned char` (a caller passes 0x80 as `li a1,128`; the body is the same `sb`); a `Ps2DmaTagHi` union (`addr : 31; spr : 1`) for the DMA tag word at `D_003F8D54` (gives the `dsll32`/`dsrl32` field insert).
- Scripts: `build/alch151/` blocks `b1.txt`-`b5.txt`, `fresh.sh`, `unw.py`, `guard.py` (copies of alch150's).

## sig6
Slot 0x4C bodies and a template base (from `5e04d04`), units `alchemy_1911B0`, `alchemy_1DDC30`.
- Exact: `vfunc4C__20igPsx2VertexArray1_1FP12igMetaObject` (`func_001A74B0(this); if (igVertexArray::_Meta == meta) igVertexArray1_1::vfunc4C(meta); func_001C5980(this);` then the colour loop of slot 0x9C over `_vdata[2]`; the loop walks a pointer, `*colors++ = ...`, and `unsigned int i;` must be declared before `colors` (else i and the pointer swap t1/t2); both helpers declared `extern "C"` in the unit). `vfunc4C__22igTransformSequence1_5FP12igMetaObject` (the igLongList append inline written as in `igCommonTraversal::vfunc78`, `int index = _timeListLong->getCount();` before `igLongList* list = _timeListLong;`; `if (_startTime >= 0.0)` calls the runtime's `>=` helper).
- Rename: `func_001000E0` -> `_dpfge` (config and `src/cw/runtime.c`): MWCC emits `_dpfge` for a double `>=`, like its named siblings `_dpfgt`/`_dpfle`.
- `instantiateVtable__11igAttrStackFv` over sig4's `igTNonRefCountedObjectStack<igAttr>` (T from the dependencies; vtable `0x46B380` equals igTransformStack's instance vtable slot for slot, `build/sig6/vtdump.py`), `__vt__36igTNonRefCountedObjectStack<6igAttr> = 0x0046B380` named. The inlined `igRef` destructor of `_default` comes out by itself.
- Not done: `vfunc4C__17igGeometryAttr1_5FP12igMetaObject` needs `igGeometryAttr::vfunc98` retyped (`(int index, unsigned int length)`, called with `jal`, so a qualified `igGeometryAttr1_5::vfunc98`) and `igPrimLengthArray::vfunc54` called with a third argument 0 (body ignores it). `vfunc84__16igPointSpriteExtFP13igVertexArrayPUiii` takes a fifth argument (`t0`, passed to `igVertexArray::vfunc58` as its fourth) and returns the summed byte size (`v0`): a retype of slot 0x84 and its PS2 override first. `vfunc4C__16igVertexArray1_1` ignores `meta` (136 words, uses `func_001A75C0`).
- vtfix diag after: vtables 456, same 456, differ 0. All three linked by `tools/unguard_loop.sh` (byte-identical).
- Then two renames for igGeometryAttr1_5's slot 0x4C: `vfunc98__17igGeometryAttr1_5Fv` -> `vfunc98__17igGeometryAttr1_5FiUi` (pure base retyped too) and `vfunc54__17igPrimLengthArrayFUiUi` -> `vfunc54__17igPrimLengthArrayFUiUii` (exact body unchanged). The vfunc4C body is 50 diffs (igRef temporary; row added).
- Placeholder scan for the next lane: `build/sig6/argscan.py UNIT...` (110 in the two units; struct returns are false positives).
- GATES sig6: build OK, gates 4/4 passed, 0 WARN/HIT, 3 better (3 now 100%), 0 worse, 0 new; matched functions 7354 -> 7357.
- Scripts in `build/sig6/`: blocks `b1.txt`-`b3.txt`, `vtdump.py`, `vtfix.py` (sig4's copies, output path changed).

## reread3, 2026-11-09
How 3.0b52 numbers float virtual registers (unit `alchemy_1C9820`, dumps with `tools/mwdump.py`; scripts `build/reread3/run.sh`, `sub.py`, `cmp.py`).
- `0x1D41C0` (`corners[i].set(min.x, min.y, max.z)`): after code selection the arguments are loaded z, y, x into temporaries; z and y are copied into `set`'s parameter variables (v33, v32 for the first call: parameter order, all twelve made before any temporary), x is substituted directly (v49). Colouring goes from the highest number down, so x gets f0, then z (higher of the pair) f1, y f2. The original has y f1, z f2.
- `0x1D6E20` written out: each element is used twice, so the loads become CSE variables, numbered in evaluation order `m01, m00, m02` per row (v36-v44), after the named `s0..s2` (v32-v34). Swapping a row's terms renumbers the pair but also swaps the `adda` operands. Elements as declared locals: numbered in declaration order (v32-v40), before `s0..s2`.
- Through `igLengthSquared(float x, float y, float z)`: all three become parameter variables in parameter order (row 0 v33-v35, row 1 v36-v38, row 2 v39-v41) and the function is exact. The same lever made the morph weighted adds `0x1C9F40` (igVec3f::set) and `0x1CA770` (new igVec4f::set) exact; `0x1C9EF0` through an igVec2f::set was 12 bytes off and is back to asm.
- Tried without result: `0x1DBE00` with the components in named locals (`float x = q->x, ...`): the early `zz` multiply goes away (24 -> 23 lines by `build/reread3/cmp.py`), registers still off; the sphere functions `0x1D7010`, `0x1D7310`, `0x1D74A0` through `igLengthSquared(c.x - o.x, ...)`: worse (12-21 lines).
- Rule in `matching-notes.md` section 4 ("FP register numbers"). Gates: 4/4, 0 WARN/HIT, 7354 -> 7357.

## alch152, 2026-11-09
PS2 layer, 3.0.3-020716, packet writers (from `4df3251`).
- Exact and linked (1): `func_0023F0C0` (alchemy_23DC20), a 0x30-byte packet writer with the alch151 flush tail: plain stores, `void`, nothing beyond alch151's levers (no-argument `func_00244560()`, `if (!(cur < limit))`).
- NON_MATCHING drafts in src (rows): `func_0023FE30` (132 diffs: the game leaves the condition branches' delay slots as `nop` and gives the `D_004743C0 == 0` return its own epilogue jump; the body is otherwise in the game's shape), `func_00241C40` (27 diffs, register-only: s0-s4 assigned in the opposite order).
- Type changes: `Ps2Sched` (23DC20) gains `unsigned int _24` (a reserve limit, checked before `func_0025BE80()`); `Ps2Sched` (241750) gains `unsigned int _28`. New in 23DC20: `union Ps2VifWord { int _w; short _h; }` for the VIF tag words `D_003F6CF0`/`D_003F6D00`; in 241750: `Ps2FracLo`/`Ps2FracHi` (the two halves of a `Ps2Frac` at their own symbols `D_0047A434`/`D_0047A436`), `Ps2VifCmd { cmd : 7; irq : 1; }`, `union Ps2VifCode`.
- One-byte globals the game addresses with `lui`/`%lo` (`D_003F6D02`, `D_003F8C7A`, `D_003F8C7B`) are declared as arrays: a scalar `unsigned char` falls under `-sdatathreshold 1` and comes out gp-relative. Needs a ruling (array spelling of a byte global).
- `__int128` gives the `lq`/`sq` qword copies.
- `func_00240FA0` looked at, not started: it calls `func_00244ED0` with nothing set in a0 (no `li a0,1`); the cursor is read through `D_0047A5A0[i]`.
- GATES alch152: build OK, gates 4/4 passed, 0 WARN/HIT, 3 better (1 now 100%), 0 worse, 0 new; matched functions 7364 -> 7365. unguard_loop on alchemy_23DC20, byte-identical.
- Scripts in `build/alch152/`: blocks `b1.txt` (FE30), `b2.txt` (F0C0), `b3.txt` (1C40), `guard.py`, `unw.py`, `fresh.sh` (alch151 copies).

## sig8
Signature lane on alchemy_1911B0 and alchemy_1027D0 (from `4df3251`).
- Slot 0x84 of igPointSpriteExt had no missing argument: `t0` is the fourth after `this` (`access`), already in sig3's signature. What was missing is the result: igVertexArray slot 0x58 returns the bytes it allocated (igPsx2VertexArray1_1's sums them in s1) and igPointSpriteExt 0x84 returns its total. Both slots (igVertexArray, igPsx2VertexArray1_1, igPointSpriteExt, igPsx2PointSpriteExt) now return `int`; no rename (the return type is not mangled). `igPsx2PointSpriteExt::vfunc84` returns both calls and stays exact.
- `vfunc84__16igPointSpriteExtFP13igVertexArrayPUiii` is in the source as NON_MATCHING, 6 diffs (block `build/sig8/b3.txt`, row): `void* positions = D_00470AA0->vfuncC4(bytes); _vertexArray->_vdata[16] = positions;` (the member is read after the call), `unsigned int i; int size; unsigned int bytes;` declared first; only the `units` multiply's registers differ. `int units` is worse (91).
- `vfunc4C__17igGeometryAttr1_5FP12igMetaObject`: the target's temporary is the counting `igRef(T*)` (no 3.0b52 tag byte); an explicit `~igRef()` plus the taking constructor is 83 diffs (row updated).
- Rename: `vfunc78__17igGeometryAttr1_5Fv` -> `vfunc78__17igGeometryAttr1_5FPUiiiP15igVisualContext` (base `igGeometryAttr::vfunc78` pure, retyped): creates `_vertexArray` from the pool when null and passes its four arguments to `igVertexArray::vfunc58`, returning its result. Exact and linked on the first try (`build/sig8/c2.txt`): `if (_vertexArray == NULL) { _vertexArray = igVertexArray::instantiateFromPool(func_00160E30(this)); igRef<igVertexArray>::release(_vertexArray); } return _vertexArray->vfunc58(format, count, access, context);` (the target counts the new array in the assignment, then releases it once with no null test: the creating call's reference handed over; the explicit `igRef<T>::release` has precedents in alchemy_1027D0 and alchemy_1DDC30, but this use may need a ruling).
- GATES sig8: build OK, gates 4/4 passed, 0 WARN/HIT, 2 better (1 now 100%), 0 worse, 0 new; matched functions 7364 -> 7365. unguard_loop on alchemy_1027D0: 1 taken out of the guard, byte-identical. vtfix diag: vtables 456, same 456, differ 0.
- Scripts in `build/sig8/`: blocks `b1.txt`-`b5.txt` (igPointSpriteExt 0x84; b3 is the kept one), `c1.txt` (vfunc4C), `c2.txt` (vfunc78), pairs `p1.txt`, `argscan.py`, `vtfix.py`.
- Placeholder scan of alchemy_1027D0 (`build/sig8/argscan.py`, sig6's with the asm path relative to the worktree): `build/sig8/argscan_1027D0.txt`, 8 candidates (igGeometryAttr1_5 0x78/0x80/0x8C/0x90, igTextureAttr 0x8C/0x90, igTextureInfo 0x54/0x5C). igGeometryAttr1_5 0x8C/0x90 are twins (format bit 0x800000 / 0x400000, then vertex-array slot 0x90 / 0x84 for each element of a list passed in a2).

## alch153, 2026-11-09
Weighted adds in `alchemy_1C9820` (scripts `build/alch153/dump.sh FUNC NAME...` over `run.sh`, `sub.py`, `cmp.py` from reread3; `guard_adds.py`). No exact functions.
- `0x1C9EF0`, `0x1CA4D0` (2 floats) as `out->set(...)` through a new `igVec2f::set`: FP registers only, 8 lines. The numbering after code selection is the same for every spelling tried (set, plain stores, `b * t + a`, named `a` locals, named product locals, a struct temporary): a.x < b.x < product. `mwdump_read --sim --what renum:v38:v40` (and `v34:v36` for y) shows the original has each `a` load numbered above its product; neither swap alone reaches the target.
- adda/madd fusion (3.0b52, R5900): it is done at macro expansion over the code-selection order, and the first eligible `a + m1` then `+ m2` pair takes the single ACC until its `madd`; any pair that starts while ACC is held stays `add.s`/`mul.s`. Dump of locals x, y, z then stores z, y, x: x fused, y and z plain (the original's mix), but the stores interleave with the loads. A variable written twice (`x += c->x * u`) is not fused at all; single-use locals feeding one `set` call are forwarded into it and all pairs fuse.
- `0x1CC640`, `0x1CAB20` (3, 4 floats) guarded as `out->set(a + b * t + c * u, ...)`: every pair fuses (22 vs 24 and 29 vs 32 instructions). The original needs x's first add first in code, y's and z's first adds kept apart from their second adds, and every store last.
- Gates: 4/4, 0 WARN/HIT, 4 better, 0 worse; matched 7367 -> 7367.

## sig9
Signature lane on alchemy_1911B0 and alchemy_1DDC30 (from `0bbd3f6`). Placeholder scan regenerated (`build/sig9/argscan.py`, sig6's with the asm path in the worktree): 110 candidates before, 107 after.
- igDisableExt slot 0x70 `int vfunc70(int which)` and slot 0x74 `void vfunc74(int which, bool value)` (pure base): `vfunc70__12igDisableExtFv` -> `...Fi`, `vfunc70__16igPsx2DisableExtFv` -> `...Fi`, `vfunc74__16igPsx2DisableExtFv` -> `...Fib`. The base body (`return -1;`) stays exact. Both PS2 bodies exact and linked: switches over the byte flags at `0x46EA18`-`0x46EA54` (jump tables of 13 entries; entry 3 points at the end). vfunc70 needs `int result = -1;`, `case N: result = D; break;` and `return result;` (the -1 sits in the delay slot of the range test); one `return` per case is 22 diffs. vfunc74 is plain `case N: D = value; break;`. `D_0046EA40`/`44`/`48`/`54` declared `extern "C" bool` in the unit.
- igEnvironmentMapShader2 slot 0x8C renamed `setEnvMapTexture(igTextureCubeAttr*)` (`vfunc8C__23igEnvironmentMapShader2Fv` -> `setEnvMapTexture__23igEnvironmentMapShader2FP17igTextureCubeAttr`; the slots 0x90-0xA4 are the setters of the fields 0x24-0x30 in order, and 0x8C stores the field at 0x20). Exact and linked: `_envMapTexture = envMapTexture; _envMapTexture->_applyType = igTextureCubeAttr::NOT_SET; bool hasImage = _envMapTexture->getImage(0) != NULL; if (!hasImage) func_00211920(_envMapTexture); _configured = false;`. Without the `bool` local, `if (!...getImage(0))` drops the target's `sltu` (11 diffs). The `bool` local may need a ruling.
- Looked at and left: `igGeometry::vfunc94` (false positive, a1/a2 set in the body), `igShaderFactory::vfunc54` (igRef temporary on the stack; the igIniShaderFactory override is in a second vtable), `igPsx2VisualContext::vfunc64` (a "vtab2" slot of a second base).
- GATES sig9: build OK, gates 4/4 passed, 0 WARN/HIT, 3 better (3 now 100%), 0 worse, 0 new; matched functions 7372 -> 7375. unguard_loop: 2 + 1 taken out of the guard, byte-identical. vtfix diag: vtables 456, same 456, differ 0.
- Scripts in `build/sig9/`: `argscan.py`, `argscan.txt`, `rn.py` (sig1's), `vtfix.py` (sig4's, paths changed), pairs `p1.txt`, `p2.txt`, blocks `b1.txt`-`b4.txt` (b2 vfunc70, b1 vfunc74, b4 setEnvMapTexture are the kept ones).

## strpool1, 2026-11-09
String-pool lane on alchemy_1169E0 (from `0bbd3f6`). The pool sequence needed no new inline: `igStringRef(const char*)` (alch57) and `operator=(const char*)` (alch2) in `igObject.h` already are it, and every function below uses one of them unchanged. No header edits.
- Exact and linked (11; unguard_loop twice, build byte-identical): `func_0016C390` (igStringRefList resize: `if (count <= old) { for (i = count; i < old; i++) ((igStringRef*)list->_data)[i] = (const char*)NULL; list->_count = count; } else { list->setCount(count, 4); memset(list->_data + old * 4, 0, (count - old) * 4); }`, first try), `vfunc2C__15igStringRefListFv` (the same clear loop from 0, `_count = 0;`, `igObject::vfunc2C();`), `func_0016A420` (`*(igStringRef*)field->_default = value;`), `vfuncD8__17igStringMetaFieldFPvPCc` (`igStringRef* ref = (igStringRef*)value; *ref = string; return strlen(string);`; without the local the two parameters swap s1/s2, 6 diffs), `vfunc58__17igStringMetaFieldFP8igObjectPv` and `vfunc68__17igStringMetaFieldFP8igObject` (`func_0016A360(this, object, *(char**)value)` / `*(char**)_default` with `func_0016A360` declared taking `igStringRef` by value: the implicit `igStringRef(const char*)` temporary is the null test, intern and release), and five name setters `field = name;`: `func_00145E90` (igFile `_fileName`), `func_0015D9B0` (igMetaObject `_name`), `func_0013C450` (igDirectory `_name`), `func_001454D0` (igExternalDirEntry `_directoryName`), `func_0015EC00` (igNamedObject `_name`; the old `void*` declaration kept, `igNamedObject* named = (igNamedObject*)object; named->_name = name;`: the cast in the assignment keeps `&_name` in a register, 40 diffs).
- `(const char*)NULL` picks `operator=(const char*)` over the copy assignment (plain `NULL` is `0` here and would also convert; the cast states it). It needs a ruling if it counts as a same-type cast; it is not one (int 0 to pointer).
- igString C4 (`vfuncC4__17igStringMetaFieldFPvPvP11igDirectoryb`): three tries, 84, 20, 15 diffs, left bare (row). `int size = 0;` declared before the data local puts them in s3/s2 as the game; `char* p` before `unsigned int n` gives the a1/a0 pair; `if (n != 0) *string = (char*)memory + 4; else { copy path }` and no `text` local. The loop's first test is a materialised `n == 0` (`sltu v0,zero,a0; xori v0,v0,1; bnez`), which `while (n != 0 && *p)` (signed or unsigned), `while (n > 0 && *p)` and `for (; n > 0; n--, p++) if (*p == 0) break;` do not give; `memory` still lands in s1 (game s0).
- GATES strpool1: build OK, gates 4/4 passed, 0 WARN/HIT, 11 better (11 now 100%), 0 worse, 0 new; matched functions 7372 -> 7383.
- Scripts in `build/strpool1/`: `t.sh BLOCKS [--keep]` (try.sh plus the differing lines), `sh.sh NAME...` (asm without address columns); blocks `b1.txt` (16C390 + first C4), `b2.txt`-`b4.txt` (C4 tries), `b5.txt`-`b7.txt` (the exact sets).

## igref3, 2026-11-09
How the original builds `igRef<T>` from a created object (alchemy_1027D0, alchemy_1911B0, alchemy_1DDC30; investigation lane, from `ae98e00`).
- **Two take-over spellings.** The taking constructor `igRef(T*, igTakeReference)` is the same in every site; what differs is the tag argument. A value-initialised temporary `igTakeReference()` is the zero byte 3.0b52 stores in the creating call's delay slot (25 sites, alch2). A declared tag object passes nothing: `include/alchemy/igObject.h` now declares `extern const igTakeReference igTakeOver;` (hand: igref3, the `std::nothrow` pattern), never defined and never referenced in the object code (copying an empty struct reads no byte). igref2's `igTakeReference take;` local gives the same code; the extern object is the proposal (ruling wanted).
- **No new member was needed for the counted shape.** sig8's "counting igRef(T*) then a release-and-store with no second addRef" is the taking constructor plus `operator=(const igRef&)`: the addRef the target shows is the assignment's, then it releases the old pointer, stores, and the temporary's destructor releases once (igref2's third shape).
- **`vfunc4C__17igGeometryAttr1_5FP12igMetaObject` exact and linked**: `if (_stripLengths) igRef<igPrimLengthArray>::release(_stripLengths);` then `_stripLengths = igRef<igPrimLengthArray>(igPrimLengthArray::instantiateFromPool(func_00160E30(this)), igTakeOver);`. The written-out first release has the precedent of sig8's vfunc78 (`igRef<T>::release` explicit); `_stripLengths.~igRef()` adds a `this + 0x30` test (sig8).
- **`vfunc74__15igVisualContextFv`** 102 -> 21 diffs with `igTakeOver` (106 of 106 words, s-register colouring only); still guarded, row updated.
- **`func_001C8C30`**: its second zero byte (0x98) is stored before the old vertex data's release and the creating call; none of the header's members gives a tag there (row updated). Not changed.
- **`igShaderFactory::vfunc54`** (`0x226DE0`, `vfunc54__15igShaderFactoryFv`): the body uses `a1`, so the signature is wrong: `int vfunc54(X* arg)` with `X` the object whose 0x24 field gets vfunc5C then vfunc58(list, list, 0) and which gets slot 0x74; the list is `igRef<igAttrList> list(igAttrList::instantiateFromPool(func_00160E30(arg)), igTakeOver);` (stored at 0x3C, no byte, no count, released at the end); returns 1. Needs a rename (config), not done here.
- `func_00146750` (alchemy_1169E0, igref2's 147-word probe) can now be written with `igTakeOver` instead of the local tag.
- **Made writable by `igTakeOver`, exact and linked on the first or second try:** `vfunc98__17igGeometryAttr1_5FiUi` (`if (_stripLengths == NULL) _stripLengths = igRef<igPrimLengthArray>(..., igTakeOver);` then grow to `index + 1` through slot 0x54 and set through slot 0x60), `vfunc94__17igGeometryAttr1_5F11IG_GFX_DRAWUiUi` (stores the three fields; for `_primType == 4 || == 5 || == 2` the same create-and-grow to `numPrims`; a `switch` is 78 diffs; slot 0x94 now returns `bool`, `true`, in igGeometryAttr.h and igGeometryAttr1_5.h: the target sets `v0 = 1`, the return type is not mangled), `func_00226F10` (alchemy_1DDC30, igShaderInfo registration: `igRef<igShaderInfo> info(..., igTakeOver); func_0015EC00(info, D_0043AAD0); func_0013B8E0(func_00168110(D_00470910, D_0042B208), info);` with `func_00168110` returning `igRef<igObject>` by value into the caller's frame at 0x18, released after the call; prototypes in the unit are guesses from the registers).
- Scan `build/igref3/scan.py UNIT` lists asm functions with a tagless creating call stored to the stack. Most of the rest are `Fv` placeholders whose bodies use `a1`/`a2` (`vfuncA8__19igVertexArrayHelperFv`, `vfunc54__15igShaderFactoryFv`, ...): renames first.
- GATES igref3: build OK, gates 4/4 passed, 0 WARN/HIT, 5 better (4 now 100%), 0 worse, 0 new; matched functions 7379 -> 7383. unguard_loop: alchemy_1027D0 3 taken out of the guard, alchemy_1DDC30 1; byte-identical.
- Scripts in `build/igref3/`: `sh.sh UNIT NAME` (compact asm listing), `tagscan.py UNIT_C OUT` (guarded bodies using `igTakeReference()`, as a try.sh blocks file with `igTakeOver`), `docs.py`; blocks `c3.txt` (vfunc4C, kept), `b4.txt` (vfunc74, kept), `b1`-`b3` (vfunc74 variants).

## alch154, 2026-11-09
String-pool users in alchemy_1169E0 (from `b8b1722`), with the unchanged `igStringRef` constructor and `operator=(const char*)` of `igObject.h`. No header edits.
- Exact and linked (5; unguard_loop, build byte-identical): `vfunc28__10igPsx2FileFv` (`_prefix = D_00470C78;`), `vfunc54__13igProgramFileFv` (`_fileName = (const char*)NULL; _file = NULL;`), `func_00146060` (`if (path == NULL) { igStringRef* ref = *func_00145DC0(); if (ref) { ref->~igStringRef(); func_0014F610(ref); } } else **func_00145DC0() = path;`: the destructor's inner null test is the second `beqz`), `func_00146A20` (igIGBFile: if `_name` is null or equals `D_00427ED0`, `_name` becomes the base name of `_file->_fileName`; first try), `func_001321B0` (a field from `func_00117A90(func_001523F0())`, `func_0015C570(field, D_004291F0)` declared with an `igStringRef` by value, `field->_offset = 0; func_0015C6B0(field); func_00161B00(owner, field); igRef<igMetaField>::release(field);`; as an `igRef` local the address escapes and the object lives on the stack, 36 diffs).
- `func_00145DC0` now returns `igStringRef**` and `func_00146270` returns `const char*` (`(*func_00145DC0())->_string`; still exact).
- Left: `func_00145DC0` (7 diffs, row), `__ct__11igMetaFieldFP12igMetaObjecti` (exact only with a repeated `_parentMetaObject = NULL`, refused as a dead store; row). `func_00164300` is the `igRef` take-over without the tag's zero byte (igref2's `func_00146750` case), not tried. `vfunc9C__11igMediaFileFv` and `vfunc78__22igStringArrayMetaFieldFv` take a second argument their `Fv` slot declarations lack (slot retypes: igFile 0x9C `(const char* name)` returning it after `_completeFilename = name;`; igMetaField 0x78 `(igObject* object)` clearing `_num` string slots at `_offset` when byte 0x35 is set).
- GATES alch154: build OK, gates 4/4 passed, 0 WARN/HIT, 5 better (5 now 100%), 0 worse, 0 new; matched functions 7396 -> 7401.
- Scripts in `build/alch154/`: `t.sh`, `sh.sh` (copies of strpool1's), blocks `b1.txt`-`b7.txt` (`b3`, `b4`, `b5`, `b7` the exact sets; `b2` 145DC0; `b6` the igMetaField constructor probe).

## sig10, 2026-11-09
Signature lane on alchemy_1911B0, alchemy_1DDC30 and alchemy_1027D0 (from `ecaebc2`). Renames applied with sig9's `rn.py` (config + INCLUDE_ASM names), headers tagged `/* hand: sig10 */`, re-split, fresh build byte-identical after each step.
- igShaderFactory slot 0x54 is `bool vfunc54(igSimpleShader* shader, igShaderData* data, void* arg)`: `igInterpretedShaderProcessor::vfunc58` calls it as `shader->_shaderData->_0x18->vfunc54(shader, shader->_shaderData, a2)` and tests the byte result; the igIniShaderFactory override (0x21B290) stores `data` at its 0x30 (`_data`), passes `shader` and `arg` to `func_00219A80` and calls the base with all three. `vfunc54__15igShaderFactoryFv` -> `vfunc54__15igShaderFactoryFP14igSimpleShaderP12igShaderDataPv`, `vfunc54__18igIniShaderFactoryFv` -> `vfunc54__18igIniShaderFactoryFP14igSimpleShaderP12igShaderDataPv`. The type of `arg` is unknown (`void*`). Base body exact and linked: `igShaderData* shaderData = shader->_shaderData; igRef<igAttrList> list(igAttrList::instantiateFromPool(func_00160E30(this)), igTakeOver); shaderData->vfunc5C(); shaderData->vfunc58(list, list, NULL); shader->vfunc74(); return true;` (the pool is the factory's, `this`, not the shader's: 41 diffs with `shader`).
- igMorphBase slot 0x54 `bool vfunc54(IG_GFX_DRAW primType, unsigned int numPrims, unsigned int offset)` (`vfunc54__11igMorphBaseFv` -> `vfunc54__11igMorphBaseF11IG_GFX_DRAWUiUi`): igGeometryAttr1_5::vfunc94's body without the `_numStrips` test, exact and linked on the first try.
- igVertexArray2Helper slot 0x60 `void vfunc60(unsigned int flags)` (`...Fv` -> `vfunc60__20igVertexArray2HelperFUi`): `mode = flags & 1 ? IG_VERTEX_ACCESS_WRITE : IG_VERTEX_ACCESS_READ_WRITE` (written as an `if`), set on `_vertexArray->_vertexStream`, or a new igVertexStream (`igTakeOver`) gets it and is stored. Exact and linked with `igVertexArray2* array = _vertexArray; array->_vertexStream = stream;` inside the creating branch; `_vertexArray->_vertexStream = stream;` keeps `&..._vertexStream` in s1 (8 diffs).
- igVertexArrayHelper slots 0x6C `void vfunc6C(igGeometryAttr* dst, igGeometryAttr* src, int arg)` and 0xA8 `void vfuncA8(igGeometryAttr* source, int count)` (`vfunc6C__19igVertexArrayHelperFv` -> `...FP14igGeometryAttrP14igGeometryAttri`, `vfuncA8__19igVertexArrayHelperFv` -> `...FP14igGeometryAttri`). vfuncA8 exact and linked: a new igGeometryAttr (`igTakeOver`), `vfunc94(IG_GFX_DRAW_TRIANGLES, count, 0)`, `unsigned int* format = source->_vertexArray->vfunc5C(); attr->vfunc78(format, count * 3, 0, NULL);`, `vfunc6C(attr, source, 0)`. The `format` local is needed: with the call inline in the argument list `attr` is read before the call and kept in an s-register (61 diffs).
- `vfunc74__15igVisualContextFv`: dumped, not changed (row: all locals are high-degree nodes coloured from the highest vreg down; index needs the lowest number).
- GATES sig10: build OK, gates 4/4 passed, 0 WARN/HIT, 4 better (4 now 100%), 0 worse, 0 new; matched functions 7400 -> 7404. unguard_loop: alchemy_1DDC30 3, alchemy_1911B0 1; byte-identical. vtfix diag: vtables 456, same 456, differ 0.
- Scripts and blocks in `build/sig10/`: pairs `p1.txt`-`p4.txt`, blocks `b1.txt`-`b4.txt` (all kept), `scan.py` outputs `s1.txt`-`s3.txt` (1911B0, 1DDC30, 1027D0).

## alch155, 2026-11-09
Volume lane on alchemy_1DDC30, bare 200-600-byte functions with typed slots (from `87cf1b9`). Most candidates are `vfunc*Fv` placeholders whose bodies read `a1`/`a2` (igHashedUserInfo 0x8C, igShaderData 0x54, igTransformSequence1_5 0x90, igVertexArrayHelper 0xA0, igShaderInfo 0x54, igInterpretedShaderProcessor 0x58 reads `a2`) or need fields still in `_pad` (igSorter 0x40-0x58 for `vfunc20__8igSorterFi`), so few were writable.
- Exact and linked (4; unguard_loop, build byte-identical): `vfunc64__10igLightSetFPC11igMatrix44f` (each light's position and direction transformed by the matrix with `func_001DC690`/`func_001DC620`, read through `igLightAttr_k_position->_offset` and `igLightAttr_k_direction->_offset` as the code does, then `setPosition`/`setDirection`; `unsigned int count = _lights->getCount();` and an `unsigned int i`: an `int count` gives the right code with count, i and light rotated, 12 diffs), `vfunc30__20igIntersectTraversalFb` (`igTraversal::vfunc30(reset); _volumes = func_001D8EC0(func_00160E30(this)); func_0021D1D0(this);`, `func_001D8EC0` declared returning `igRef<igVolumeList>` by value: the frame temporary at 0x3C, then `operator=(const igRef&)`), `vfunc74__8igShaderFv` (for each list in `_attrLists`, re-read in the condition, an `igRef<igAttrList>` local from the element, then slot 0x68 on each attribute with an `unsigned int` count and index), `vfunc74__20igMultiTextureShaderFv` (`_numTextureStages = 1; _isOptimized = false;`, `igInterfaceManager::removeAllDevices`'s release-all-and-clear spelling on `_platformAttrLists`, then `igShader::vfunc74()`). All first tries except the `unsigned` count.
- `createBinding__11igAnimation...` guarded, 12 diffs, registers only (row). `vfunc24__18igAttrStackManagerFv` not kept (row): a `find(T* const&)` in `igTNonRefCountedObjectList<T>` does not keep `this`'s temporary in memory as the target does (header change reverted).
- Skipped: `apply__11igTraversalFP6igNode` moves `$sp` to the scratchpad (0x70003FE0) when `D_0046EA80` is set, which has no C spelling without inline asm. The 200+-byte `instantiateVtable`s (igPsx2EnvironmentMapShader, igPlanarShadowShader, igMorphInstance, igCompiledGraph, igCompileTraversal) inline constructors and destructors of `igRef<T>` members that the headers still type as plain pointers.
- GATES alch155: build OK, gates 4/4 passed, 0 WARN/HIT, 5 better (4 now 100%), 0 worse, 0 new; matched functions 7408 -> 7412.
- Scripts in `build/alch155/`: `own.py` (alch147's, for 200-600 bytes), blocks `b2.c` (LightSet, IntersectTraversal), `b4.c` (the two vfunc74), `b5.c` (AttrStackManager probe), `b7.c` (createBinding).
