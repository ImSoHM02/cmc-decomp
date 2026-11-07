# Matching notes (digest)

Rules and levers for matching work, one or two lines each, with a pointer to the full text in `docs/matching-log.md` ("log: <unit or lane>"). This digest wins over an old log section. **Keep it under about 25 KB.** When an entry grows, move its text to the log and leave the line.
Lanes add one line per lever here and the full text in `docs/matching-log.md`.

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
- Alchemy's own code (`alchemy_18D5C0`) is `-O4,s -inline level=4 -flag explicit_zero_data`, not zlib's `-O4,p` (`explicit_zero_data` puts `static int x = 0;` in `.data`); check the other Alchemy files. Its switches subtract the case base with `addiu`, which 3.0b38 never emits: Alchemy builds with 3.0b52 (ruled 2026-11-06; b50 gives identical objects), zlib and libpng with 3.0b38. (log: alch1, unify1)
- Imported library code: compile the official file whole; find its configuration from struct offsets, missing functions and the string set, never by editing code. (log: zlib1)
- Game inline setting: the default; on all 441 exact game functions `-inline level=2` to `level=8` give the same objects and every other inline or `-O4,s` setting loses functions, none gains. `-inline level=4` is free and is what game2's destructor chains need (`docs/compiler-id.md` "Inline settings (compid3)"). (log: compid3)

## 3. Data and pool layout
- *(GC)* Definition position decides addressing: three or more objects of one section defined earlier in the unit share one base anchor; others use their own symbol.
- *(GC)* `.bss`: uninitialised globals in reverse definition order; zero-initialised scalars first. (conflict: see log)
- Literals are the nearest float, not always the short decimal.
- One short `.rodata` shifts every later displacement and leaves everything at 99.9%: check the section sizes first.
- A stripped earlier function changes its unit's pools and codegen; a stand-in for its literals is a listed fakematch only.
- MWCC gives every function and data object its own section, in source order (strings and jump tables after their function). The original linker dead-stripped unreferenced ones; `tools/cc.py` does it from `config/symbol_addrs.txt`. (log: zlib1)
- Every data object is at least 8-aligned (16 for 16 bytes or more) and ends unpadded; the next unit's start shows the gap. Game data too. (log: zlib1, game2)
- C units' `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its image position, since the image has one merged section. (zlib1)
- Small data is per file (`config/cflags.txt`): most game code is `$gp`-free, but `game_340C20` and `func_003D4F70` read byte statics through `$gp` (`-sdatathreshold 1`); Alchemy files read their module-init flag through `$gp` yet keep 4-byte `_Meta` pointers in `.bss`. (log: alchinfra1, game1, game2)
- Moving game data to C needs `tools/cc.py` to raise the sections' alignment; an assembly piece after C data starts at the padding, and an assembly `.sbss` piece after C small data loses its 4-alignment. (log: game2)

### Working in a big unit (every Alchemy lane; alchinfra1)
A unit's data stays in assembly pieces until the whole unit is C; then the pieces are deleted and the C object supplies its sections (`docs/building.md` "C++ sections"). Until then, per function (log: alchinfra1):
- No data of its own: replace the `INCLUDE_ASM` line with the C and link it.
- Data of its own (literal, switch table, static, table, vtable, a `D_` symbol the C defines): C behind `#ifdef NON_MATCHING`, `#else` the `INCLUDE_ASM` line; linked, its data would shift the unit's assembly piece. It counts as matched when code and data both match. Game units too. (log: alchinfra1, game1)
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
- Compiler differences with no spelling (`docs/compiler-id.md`, `docs/hard-functions.md`): inline `cvt.w.s` and two `nop`s before `mfhi` (game2); compares in `$v0`/`$v1` for 2.3's `$at` (game3); a switch tree's delay-slot `nop` and a trailing `default: return` block, which 2.4 gives (game4); a recursion inlined exactly once with nothing inlined into the out-of-line copy (`func_0031F830`) and 4-byte `u8` struct copies loading bytes 3..0 (compid3). (log: game2, game3, game4, compid3)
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
- 64-bit values split into words: `lo = v & 0xFFFFFFFF`, `hi = v >> 32`; OR chains keep their order, so write GS/DMA/GIF fields in the game's order. (log: game3)
- A field read with `lhu` but written whole with `sw -1` is a union; a handle used as an index without `andi` is a `u32` local. (log: game4)
- Deleting destructor flags test (`dsll32`/`dsra32` 16, `blez`): `s32` parameter, `(s16)flags > 0`. (log: game4)
- A local uninitialised on some switch paths takes the parameter register it replaces; don't invent initialisers. An unread parameter sitting in `a1` is passed on to the callees. (log: game4)
- Booleans: `u8 has = p->type ? 1 : 0;` gives `li 1; movz` plus `andi 0xFF`; `x == 0 ? 0 : 1` gives `li 0; li 1; movn`; `x != 0` gives `sltu`. (log: game4, game6)
- `new T(args)`: `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`. (log: game6)
- A narrow field or global loaded with `lb`/`lhu` before a byte store or small-constant test goes through an `s32` local. (log: game6)
- A callee result or parameter masked again (`andi 0xFFFF`) is an `s32` narrowed at the use: `(u16)id == 0x115`. (log: game6)
- `daddiu reg, zero, imm` for a small constant is a constant assigned to a `u8`/`u16` local in an if/else chain; a ternary gives `li`. (log: game6)
- `if ((x & m) == 0) return 0;` gives the game's `bnez` early return; `!(x & m)` and other forms branch to the exit with the value in the delay slot. A `beqz` to the exit with the value in its delay slot is nested `if`s; a `b`/`nop` block before a shared `return 1` is an if/else whose `else` returns. (log: game5)
- Integer address arguments (`(u32)&obj->end`) also move the second argument's setup into an earlier branch's delay slot, as the game does. (log: game5)
- `!busy` returned as `bool` gives `sltu; xori` without `andi 0xFF`; a `bool x = !field;` local kept as a value gives `sltu; xori 1; andi 0xFF` (Alchemy `update`). (log: game5, alch2)
- Locals whose stack order is "result temp, then the others in reverse" are declared in that order, the returned struct first. (log: game5)
- A computed sub-expression the game reuses needs the assignment in the test: `array->count < (count = index + 1)`. (log: game5)
- A parameter copied to its saved register only after an early `return` is a local cast from a parameter of another type (`item = (UnkKeyItem *)target;`); a same-type copy is propagated away. (log: game7)
- `if (f)` on a float gives `c.eq.s f, 0`; `f != 0.0f` gives `c.eq.s 0, f`. (log: game7)
- An argument loaded ahead of tests it takes no part in marks an inlined call; repeated in two functions, it is a module-local inline helper. (log: game7)
- Globals that are really one struct (stores kept in source order, a reload after a neighbour's indexed store) need a struct view, which objdiff scores as a miss until the unit's data moves. (log: game7)
- `r != 0 ? -2 : 1` gives `li -2; li 1; movz`, `r == 0 ? 1 : -2` gives `movn`; `if (a == 0 || b == 1) return 1; return 0;` gives `beqz`/`bne` then `li v0,1`. (log: game7)
- 2.3 emits a jump table only with about 3/4 of the range labelled. (log: game7)
- A materialised `slt; xori; beqz` chain repeated across a file is a `bool` inline helper (`Board_isValid`); `idx*4 + base` (index first) for a global table is an inline accessor (`Stage_entry`), `base + idx*4` the written-out expression. (log: game9)
- A by-value byte struct copied into a member byte by byte from its stack slot is a field-by-field copy; a struct assignment loads all bytes through an address first. (log: game9)
- A struct copied member by member with its padding skipped is written-out member assignments; 2.3 copies a struct assignment in a halfword-pair loop, padding included. (log: game9)
- Not reachable in 2.3: `game_32E630`'s constructors keep `this` in a stack slot; an address-taken `s8` parameter is stored `sw` and read `lb`. (log: game5)
- Struct copies the game does member by member (`lwc1`/`swc1` pairs through one register, the source in a pointer) are element-wise assignments from a pointer; a struct assignment gives a word-copy loop or four loads then four stores (`func_002AEF30`, `func_002AEFE0`, `func_002AE8D0`). (game8)
- The game's `sltu`/`beqzl`/`andi 0xFF` test is an inline `bool` (`a && !b`) stored in a `u8` local; testing the call directly drops the `andi` (`UnkStageClip_shown`, game8).
- An accessor's `u16` field returned without the caller's `andi 0xFFFF` means the accessor returns `s32` (`func_002AE540`, `func_002AE570`); a `u16` parameter the callee masks again is an `s32` narrowed at the uses (`func_002AC000`). (game8)
- Not reachable in 2.3 (new, game8): the game masks a low half with `ori 0xFFFF; and` (2.3 always `andi`; only a 64-bit mask gives `and`), and its loops get unrolled (by 8 in `func_002AB8F0`, fully for 8 stores in `func_002AF270`).
- A `u16` mode OR'd into a call without `andi` means an `s32` parameter; a table value landing in the index's register is the parameter reused (`index = table[index]`). (log: game10)
- `s32 bit = (u16)(1 << i); field |= bit;` keeps the game's `andi` (2.3 drops a cast inside the OR). `if (m != 2)` first gave `func_00321F60`'s block order. (log: game10)
- A counting `igRef` from a pointer (store, reload, add one) is `igObjectRef r = p; if (r._ptr) igObjectRef::addRef(r._ptr);` (ruling pending). (log: game10)
- Not reachable in 2.3 (game10): byte-struct copies loading bytes 3..0; a recursion inlined once with only the inner constructor called. (log: game10)
- A handler that returns a computed `s16` the game sign-extends (`dsll32`/`dsra32` 16) while constants go out plain returns `s32` with a cast on the computed value: `return (s16)(11 - rank);`; an `s16` argument the game re-extends at its use is an `s32` narrowed there (`(s16)value`). An unsigned pointer difference (`multu`, `srl`) is `((u32)p - (u32)base) / sizeof(T)`; `abs()` gives the game's inline `neg`/`movz` (`include/stdlib.h` defines it in C++ as MSL's inline over `__abs`). A loop helper called from another inline helper may stay out of line whatever the inline level (`Bonus_best`): call both from the function. (log: game12)
- A parameter passed on to a call and also used after it (`memset(p, 0, size)`) is a second local made before the call: `void *p; u32 n = size; p = f(size, align); memset(p, 0, n);` gives the game's `a1 = a2` straight copy (`func_00319640`, `func_003196E0`). (log: game11)
- An inline setter on the owning class (`holder->setPool(p)`) gives the game's base+offset stores (`lw a0, 0x38(s0)`); `holder->ref = p` through `igRef::operator=` takes the member's address first. (log: game11)
- A store the game schedules early in a run of member stores moves with its statement: put it where the game's store is (`rec->unk58` between the uv pairs, `func_0031B470`). (log: game11)
- A counted member released before the call that makes its replacement, with `&member` kept across the call, is a module-local inline taking the member's address (`UnkAllocator_create(&set->arena48)`); read the old pointer into a local before the release, and give each repeated block its own locals (`func_00318E30`, 4 words from exact). (log: game11)
- Not reachable in 2.3 (new, game11): `a || b` as a value lowered `sltu; bnel; andi 0xFF` per operand; recursion inlined 5-6 levels (`func_0031C840`, `func_0031C9C0`); the original instruction kept after a branch-likely delay-slot fill (`func_0031B560`). (log: game11)
- Saved registers follow declaration order: a local assigned first but declared last takes the highest `$s` register (`func_002F93C0`: declare `kind; x, y, c, d; obj;`, then assign `obj` first). (log: game13)
- Script operands: an `s32` local holding `(u16)(...)` or `(s16)(...)` gives the game's mask or sign-extension at the definition and again at a narrow parameter (`func_002F8650`); a `(u8)` cast on an `s32` call result used as an index gives its `andi 0xFF` (`func_0030A0A0`). Decode to integers first and convert after (`s32 ox = (s16)...; f32 x = ox;`, `func_002F9020`). (log: game13)
- Operands read into locals before a run of global or member stores keep the game's loads-then-stores order (`func_002FA350`, `func_002FB000`); a set-or-mask with one store is `mask |= p->flags; p->flags = mask;` (`func_002FA2B0`). (log: game13)
- A get-or-create helper whose existing-object path branches over the creation is an inline with an early `return` (`UnkBattleMgr_text`). `if (!(f < 0.0f)) return g();` keeps the game's block order (`func_002FB440`). A ninth argument goes on the stack (`sd` at `0($sp)`, `func_00378140`). (log: game13)
- A 32-bit value passed to a 64-bit parameter: `dsrl32` means an unsigned argument (`(u32)(...)`, `func_002F9EE0`), `dsra32` a plain `int` (`func_002FB9F0`). Bitfields fill from bit 0 (`u16 lo:6, id:9, hi:1` reads bits 6-14). (log: game13)
- An out-of-line `operator=` that a class's implicit assignment calls is a member function defined after its first use, named in `config/symbol_addrs.txt` (`__as__11UnkSideCellFRC11UnkSideCell`, `func_002F8C10`). (log: game13)
- Not reachable in 2.3 (new, game13): a loaded byte zero-extended to 64 bits (`dsll32/dsrl32 0`) before use (`func_002F8A50`, `func_002FBDC0`, as game11's `func_0031C4C0`); `nop`s after `mtc1` and between `div.s` and a call (`func_002F8950`, `func_002FB390`); `div1`/`mflo1` (`func_002F9210`). (log: game13)

- A 5th argument spilled to its stack home and copied with `lw`/`sw` is a 4-byte class passed by value; a member copy (`infos[g].value = info.value`) keeps the word copy, a struct assignment copies through `f0` (`func_0030BE00`). `!(p == NULL)` returned as `bool` gives `xor; sltiu; xori` (same function). (log: game14)
- `s16` parameters the game sign-extends into fresh registers before the first load are `s32` parameters with `s16` locals (`func_0030B8F0`); a `u8` parameter the game masks then compares signed (`andi; bltz; slti`) is `s32 id = (u8)arg;` (`func_0030A0A0`). (log: game14)
- An Alchemy bit setter that materialises a bool (`li 1; movz; beqz`) and read-modify-writes a stack word is an inline `void set(bool on) { if (on) v |= m; else v &= ~m; }` called with `(flags & m) ? true : false`; a multi-bit field is two statements, `v &= mask; v |= n << 16;` (`func_00316540`). (log: game14)
- A type test the game repeats inline reads the class's meta after the null test: one inline per class (`UnkGroup_cast`); a helper taking the meta as an argument loads it first. A smart pointer returned by value gets the game's hidden-pointer copy from a copy constructor `object(other.object) { if (object) object->refCount++; }` (`func_00315A60` and its twins). (log: game14)
- Words packed from bytes (`lbu` 1, 2, 3, 0, then `or` chains and one `sw`) are an explicit `r | g << 8 | b << 16 | a << 24` into a `u32`, not a struct copy (`func_003155B0`). (log: game14)
### Alchemy, 3.0b52
- Calibration (alch1, `alchemy_18D5C0`): 98 of the 100 functions written exact; the misses were `readPad` (register numbering) and `getPressureIndex` (exact since 3.0b52). (log: alch1, unify1)
- Function-scope locals number in reverse declaration order: the later-declared one gets the lower `s` register (`readPad`). (log: alch1)
- A small sparse `switch` is a compare chain in reverse order of the case labels, bodies in source order (`readPad`, `getMaxControllers`). (log: alch1, alch2)
- Two copies of one code block need not be one inline helper: write both out when they sit differently (`readPad`). (log: alch1)
- A field-setup function reuses one `igMetaField *field` local; separate typed locals or direct casts cost saved registers. (log: alch1)
- A call taking the header's first word and the header keeps the header in `a1`: the counted-string release is a two-argument call. (log: alch1)
- A bit test of an `unsigned short` field with `srlv` (not `srav`) reads it into an `unsigned int` local first (`getButton`). (log: alch2)
- Every Alchemy call whose result initialises an `igRef` from a pointer stores a zero byte to a stack temporary in its delay slot; an empty-class default argument of `igRef(T*)` reproduces it: `igRef(T* object, igTakeReference = igTakeReference())` in `igObject.h`. (log: alch2, alchfix1)

## 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`. A shared tail is a `goto` in the original. Probe shapes in a ten-line file.
- `switch`: a few cases give a compare tree, ranges a range tree, dense cases a jump table; bodies come in source order.
- Inline helpers show as repeated blocks, fresh address loads of a global mid-function, or temps numbered as a helper's locals. Write a module-local helper only with that evidence.
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one body and apply it to every twin.
- Compiled-out debug code leaves traces: empty loops, unread buffers, empty calls.
- One smart pointer for Alchemy and the game, `igRef<T>` in `include/alchemy/igObject.h`: the count changes through static `addRef`/`release(igObject *)` helpers and the destructor is `if (_ptr) release(_ptr);`. Under 2.3 and 3.0b52 it re-reads an escaped temporary's pointer and keeps a local's in a register, as the originals do. `igObjectRef` is `igRef<igObject>`; `igObjectRef ref = register(...); return ref;` keeps the original's temporary, copy and `v0 = 0`. (log: game2, game3, alch1, unify1)
- Inline depth: the `release` helper is one more inline level, so Alchemy's `instantiateVtable` chain needs `-inline level=4` (level 8 since alch4: the typed lists). The game's chains also inline four deep (2.3 needs `-inline level=4`); not applied to game code: needs the base classes and a ruling. (log: game2, unify1)
- A materialised bool test (`li v0, 1; movz; bnez`, or `sltu` before `bnez`) is a boolean ternary: lazy `getClassMeta` getters (now `igMetaObject::isRegistered()`) are `inline bool` with `(_validity & 4) ? true : false`; `!= 0` and plain `& 4` drop it. (log: game2, game3, alch1)

### Game code, 2.3-991202-ra_sd
- Keep `func_XXXXXXXX` names in an `extern "C" { }` block at the top of the unit; shared prototypes go in `include/game/*.h` with `__cplusplus` guards. (log: game1)
- A virtual call is `obj->vtbl[n]` with an 8-byte vtable header (first virtual at 0x08); declare the class with that many virtual functions. (log: game1)
- Alchemy's inlined reference counting: `refCount--` on the word at 0x04 and a low-23-bit test before `func_0015F5D0`. A class with a destructor used as a local gets an out-of-line destructor to dead-strip. (log: game1)
- A smart-pointer assignment whose release comes before the call making the new object is written out; `operator=` evaluates the call first. (log: game2)
- `new`/`delete` of game classes are explicit calls with `func_` names (`func_0014F420` is operator new; a deleting destructor takes `(p, 1)`). Ruling pending. (log: game1)
- A struct returned by value: `*out = func(...)`. (log: game1)
- Script step tables: `return table[i]();` is a tail call; a local array of function names is copied from a data template. (log: game1)
- 2.3 guards every function-local static at run time with a guard byte, even a constant-initialised one; that is the game's module init, and with `-sdatathreshold 1` both bytes are `$gp`-relative. (log: game2, game3)
- A callee inlined in later functions of its file but called from earlier ones was `inline` and defined after its first use; 2.3's out-of-line copy has ELF binding 13, which the link rejects, so callers stay `NON_MATCHING` until `tools/cc.py` rebinds it. The game has no `-inline auto`. (log: game4)
- A `return 0` block after the last case is `break` plus one `return 0` after the switch; two success paths sharing a `return 1` are an if/else with the `return 1` after it. (log: game4)
- Compiler-generated deleting destructors (`addiu v0, this, off; beqz v0` before each member's release, in reverse member order) match with an explicit `obj->ref.~igRef();` per member, behind `NON_MATCHING` until a ruling. A struct holding an `igRef` needs a declared constructor under 2.3. (log: game5)
- `igRef::operator=(const igRef &)` adds the new reference before releasing the old one; `return obj->ref;` of a by-value `igRef` is the game's copy getter. (log: game5)
- Float constants are the game's short decimals: its pi is `3.141592f` (0x40490FD8). (log: game5)

### Alchemy, 3.0b52
- Per class: `registerClass`, `arkRegister`, `getClassMeta`, `getStaticMeta`, `arkRegisterFields`, `instantiateVtable`, `instantiateFromPool`; the statics are declared by `IG_DECLARE_META(name)` in `include/alchemy/igObject.h`. Static member functions mangle without `S`. (log: alch1)
- A class returned by value goes through a hidden pointer in `a0` and returns `v0 = 0`; `igObjectRef list = f(...); return list;` gives the original's copy then destroy. (log: alch1)
- `instantiateVtable` is `new (NULL) T`, the vtable read at `_vTablePointerOffset`, `delete`; counted members give the inlined destructor chain. (log: alch1)
- MWCC emits a vtable where the class's first declared virtual function is defined (everywhere needed if none); `getMeta` is first, so its copies wait behind `NON_MATCHING` with the unit's `.vtables`. A header change does not rebuild the unit: touch the `.c`. (log: alch1)
- Zeros after `getMeta` in a vtable are pure virtual slots: declare them `= 0` in the class that introduces them. `tools/alchemy_meta.py` emits them and `IG_DECLARE_META`; a plain run keeps hand-marked headers (`/* hand: <lane> */`; `docs/building.md` "Alchemy headers"). (log: alch1, unify1)
- A 4-byte class returned by value is copied with `lwc1`/`swc1` unless it has a copy constructor (`igResult`). (log: alch1)
- `if (p) { ...; return true; } return false;` and `if (!p) return false; ...` give different block orders; `setVisualContext` uses the first. (log: alch1)
- Counted-string assignment is `igStringRef::operator=(const char*)` (pool on first use, copy, release, store); base calls to igObject's unnamed virtual functions are `extern "C"` `func_` calls until named. (log: alch2)
- Per-class twins come from `tools/alchemy_twins.py` (`--names`, then `--unit U`): the alch1 bodies with the class's names, 2,180 exact in six units under `alchemy_18D5C0`'s flags. Measure on the objdiff base before linking: a linked twin that is not exact shifts the whole image (the link then fails as "small-data section exceeds 64KB" on the `$gp` loads after it). (log: twins1)
- Counted members follow the code, not the field type: an `instantiateVtable` constructor zeroes each `igRef<T>`/`igStringRef` member and its destructor releases it; members it leaves alone stay raw pointers (`igInfo::_directory`, `igObjectRefMetaField::_metaObject`). (log: twins1)
- A constructor is declared out of line only when the class's own `instantiateVtable` calls it (or the class has none): `igTraversal`'s inlines its constructor while a subclass's calls a copy, and declaring it broke the exact one. (log: twins1)
- Typed lists and stacks derive from invented templates (`igTDataList<T>`, `igTDataStack<T>`, `igTObjectList<T>`, `igTNonRefCountedObjectList<T>`), one per vtable their constructors store; the five-deep chains need `-inline level=5` (`alchemy_238790`). (log: alch3)
- Inline depth: Alchemy's constructor chains inline up to six constructors deep (`igPsx2CallStackTracer`: `igDataList`, `igTDataList<unsigned int>`, `igUnsignedIntList`, `igCallStackTracer`, own); every Alchemy unit is `-inline level=8`, the compiler's maximum (9 clips to 8), with no function lower than at 4. (log: alch4)
- Emission order: MWCC emits template instances (vtables and members, weak) after all of a file's functions, in reverse order of first use. A member the original has mid-unit (`0x10FC20`, end of an original file) or in another order stays INCLUDE_ASM; `tools/cc.py` drops the C's weak copy and the template vtables the assembly supplies, and the member counts as matched through the objdiff base (ruling to alch4). (log: alch4)
- A field setup that fixes up several fields uses one typed local per field; one reused `field` swaps `meta` and `first`. The typed stacks' `_data` retyping reuses one variable for the lookup and its copy. (log: alch3)
- Interpolation factors are named locals (`float f = ...; v0 + f * (v1 - v0)`); vector values returned by value stay in FP registers when declared, then assigned (`igVec3f v0; v0 = f();`). (log: alch3)

## 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code. Change a shared prototype only with the orchestrator, and re-check the dependents.
- Use the array shapes the code shows. A value used both as an integer and as a struct is a union.
- `igMatrix44f` has a constructor (identity, `0x1D9A20`), a copy constructor and `operator=` (both `0x1D9F90`): a matrix local is declared where the original's identity call is, `m = f(...)` for a by-value return then copy (`func_0036E510`); a matrix local with no identity call is copy-constructed (`func_002AF410`). (log: alchfix1)
- `igRef(T*)` adds a reference; `igRef(T*, igTakeReference())` takes one over and is written out where the original stores no count: a local set from a creating call (`instantiateFromPool`, `0x11A840`, `0x1F2690`) is never counted (3.0b52 stores the tag's zero byte in the call's delay slot; 2.3 nothing), one set from a getter or cast is counted with no zero byte. (log: igref1)
- Alchemy's reflection strings give class and field names (457 classes, about 1,260 fields); asserts and file names in data give original identifiers.

## 7. Tools and workspace
- **Gates** (run after the build, from the repository root; a merge adds no `WARN` and no `HIT`; baselines in log: gates2):
  - `tools/equiv_check.py`: calls, data symbols, constants, memory accesses, compares and branch polarity against the original, ignoring registers and order. Blind spots in `tools/README-gates.md`.
  - `tools/behav_check.py`: where each stored, compared, passed or returned value comes from, on random inputs. A `HIT` is a wrong field, argument or constant, or swapped operands, arguments or stores.
  - `tools/defuse_check.py`: for register-only near-misses, checks each instruction reads the original's definitions. A `WARN` is never a register miss: the C computes something else.
  - `tools/data_check.py`: zlib and libpng data sections against the original's bytes; a `WARN` names the differing bytes or a global out of order.
- **Known findings** (`config/gate_known.txt`) print as `KNOWN` and do not fail; a changed C or finding fails again. A lane proposes an entry (the `[fp ...]` its gate printed, with the proof); the orchestrator accepts it at the merge. Format: `tools/README-gates.md`.
  The fingerprint leaves out the number of the compiler's anonymous labels (`@131`) and counts the bytes they label instead, so a header edit that renumbers them no longer changes an entry (toolsfix3); a different literal still does.
- **Diagnosis tools** live in `build/tools-shared/worker_tools/`, each with a README.
- **Alchemy virtual slots:** `build/tools-shared/worker_tools/toolsfix4/vslots.py include/alchemy --json F` (F from `tools/alchemy_meta.py --json`) assigns each header virtual its slot along the base chain and prints any whose `/* 0xNN */` comment disagrees (a misnamed override adds a slot) and any class declaring fewer slots than its vtable. (log: toolsfix4)
- **Workspace:** copy tool folders into a worktree; never junction or symlink them (removing the worktree deletes the target). Write scripts to files (no `python -` heredocs: they hang on stdin in worktrees), and write sources with `newline=""` (Windows writes CRLF otherwise). Don't name scripts like stdlib modules. Keep work paths short and without spaces.
- **Agents stuck on a function try shortcuts:** forking the compiler, register pins, toolchain changes, junk statements. They are refused. Instrumentation that doesn't change the output is fine.
