# Matching notes (digest)

Levers, one line each, pointing to `docs/matching-log.md` ("log: <lane>"); the digest wins over an old log section.

**Size:** kept under about 22 KB. A lane adds one short line per lever with its evidence pointer; the detail goes in the log.

*(GC)*: from the owner's GameCube project (CodeWarrior PowerPC), unproven for MWCC PS2; replace or delete once checked.

## 1. The gate and what to trust
- Matched only when the unit is marked matching and the build prints the OK line from a fresh marker; a possibly stale hash proves nothing.
- objdiff pairs functions by name: 100% each can still link in the wrong order; compare symbol order first.
- Masked pool and relocation fields hide wrong literals: compare the bytes too.
- The splitter can invent relocations from data words that look like addresses (`lui`/`addiu` pairs, `%hi`/`%lo` in data).
- Register-only diffs can hide behaviour (`a < b` and `b < a` can share instructions): run the gates (section 7).
- m2c (`mipsee-mwcc-c++`) gets control flow right, types and grouping wrong, and lacks VU0/COP2 and EE FPU extras (`madd.s`, `min.s`): read the disassembly.

## 2. Compiler and flags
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

### Known compiler differences, 2.3-991202-ra_sd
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

## 3. Data and pool layout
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

### Working in a big unit (every Alchemy lane; alchinfra1)
A unit's data stays in assembly pieces until the whole unit is C (`docs/building.md` "C++ sections"). Until then (log: alchinfra1):
- No own data: the C replaces the `INCLUDE_ASM` line. Own data (literal, switch table, static, vtable, a `D_` it defines): C in `#ifdef NON_MATCHING`, `#else` the `INCLUDE_ASM`; matched when code and data match. Game units too.
- A constructor scores 100% only with every virtual of its vtable in `config/symbol_addrs.txt` under the C's name; so does an inline's out-of-line copy the original has (one it lacks is dead-stripped).
- With the last `INCLUDE_ASM` gone, one lane moves the data: drop `NON_MATCHING` and the yaml's data pieces, get the OK line; static initialisers and module init too.

## 4. Register allocation and scheduling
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

### Game code, 2.3-991202-ra_sd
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

### Alchemy, 3.0b52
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

### Reading a dump (dumps1)

`tools/mwdump_read.py` shows the colouring order, first coloured first. The allocator (the same code in `2.3-991202-ra_sd` and `3.0b52-030722`; `--sim` reproduced every order and register on the functions tried):
- Simplify sweeps the virtual registers upward and pushes each with fewer than `k` neighbours left; a stuck sweep pushes the cheapest (weight / degree). The last pushed is coloured first, so in one sweep **the higher number is coloured first and gets the lower register.**
- A register with `k` or more neighbours waits for a later sweep and so is coloured before everything the first sweep pushed. **One neighbour more or less can swap two registers** (`func_0032E6F0`).
- Select takes the lowest free volatile register. With none free it opens the next saved one (`s0`, `s1`, ...), so saved registers go out in colouring order.
- `k` is 26 in `2.3-991202-ra_sd` (`ra` allocatable) and 25 in `3.0b52-030722` (`ra` reserved); the game's own compiler looks like 25 (`docs/compiler-id.md`, "Allocator facts"), so try `--sim --k 25` on a game function. Neighbours count physical registers (argument and call clobbers).
- Numbers, as seen in `readPad`: arguments, then named locals in declaration order, inner blocks later, then the frontend's temporaries and split webs. Copy propagation removes a plain `T *p = arg;` before the backend (object unchanged), so it is no lever.

## 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`; a shared tail a `goto`. Probe shapes in a ten-line file.
- `switch`: few cases a compare tree, ranges a range tree, dense cases a jump table; bodies in source order.
- Inline helpers show as repeated blocks, fresh global address loads mid-function, or a helper's temp numbering; write a module-local helper only with that evidence.
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one, apply to every twin.
- Compiled-out debug code leaves empty loops, unread buffers, empty calls.
- One `igRef<T>` (`include/alchemy/igObject.h`): static `addRef`/`release`, destructor `if (_ptr) release(_ptr);`. `igObjectRef ref = f(); return ref;`: temporary, copy, `v0 = 0`. (log: game3, unify1)
- Inline depth: `release` is one level; game chains are four deep (`level=4`, not applied yet), Alchemy's up to six. (log: game2, alch4)
- A materialised bool test (`li v0, 1; movz; bnez`) is a boolean ternary: `inline bool` with `(_validity & 4) ? true : false`. (log: game2, alch1)

### Game code, 2.3-991202-ra_sd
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

### Alchemy, 3.0b52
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

## 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code: change a shared one only with the orchestrator; re-check dependents.
- Use the array shapes the code shows; a value used as integer and struct is a union.
- `igMatrix44f`: identity constructor (`0x1D9A20`), copy constructor and `operator=` (`0x1D9F90`); declare a local at the identity call; `m = f()` for a by-value return. (log: alchfix1) `func_001999F0` is that constructor out of line (matrix1). A local with no identity call is raw storage, `float m[4][4]` with a cast (the igTransformSource getters); a stack actor calls the actor's own out-of-line constructor (`func_002D77C0`).
- `igRef(T*)` counts; `igRef(T*, igTakeReference())` takes over (a local from a creating call; 3.0b52 stores the tag's zero byte); getters and casts count. (log: igref1)
- Release, create, store uncounted: `ref.instantiate(pool)`; counted assignment from an untagged temporary: `igTakeReference take;` (ruling pending). (log: igref2)
- Reflection strings give class and field names (457 classes, ~1,260 fields); asserts and file names give identifiers.

## 7. Tools and workspace
- **Gates:** `tools/equiv_check.py`, `behav_check.py`, `defuse_check.py`, `data_check.py` after the build, from the repository root; a merge adds no `WARN` or `HIT` (`tools/README-gates.md`). (log: gates2)
- **Known findings** (`config/gate_known.txt`) print `KNOWN`; a changed C or finding fails again. A lane proposes `[fp ...]` with proof and a section 2 number. Literals, tables, strings pair by label, not `@NNN`. (log: toolsfix5)
- **Diagnosis tools:** `build/tools-shared/worker_tools/`, each with a README; `toolsfix4/vslots.py` checks Alchemy header slots.
- **Near-miss diagnosis:** `build/tools-shared/venv/Scripts/python.exe tools/struct_diag.py --out build/diag` (`--function NAME`, `--selftest`): `index.md` gives each function's class, known numbers (section 2) and levers. Skip functions in the `known` classes (no C spelling fixes them); start from `register only` and `structural`. Its detectors read the assembly, not `hard-functions.md`; `check_rows.tsv` compares the two. Never a gate.
- **Alchemy slot signatures:** in the base header, rerun `tools/alchemy_meta.py`, then `worker_tools/toolsfix6/merge_overrides.py` (`docs/building.md`). (log: toolsfix6)
- **Allocator and scheduler dumps:** `python tools/mwdump.py SRC FUNC [--src-override FILE]` (from a worktree root; about 3 s for a unit; it checks the object is the same as a direct compile), then `python tools/mwdump_read.py DUMP` for each virtual register's register, neighbours and colouring order, `--stage before-register` for PCode, `--sched` for scheduler picks, `--sim --what renum:v32:v33 --target v32=s0,v33=s1` for what-ifs. How to read them: section 4 "Reading a dump". A dump holds the C body behind `NON_MATCHING`, so a function needs one (a scratch file with `--src-override` is enough). Builds with a profile: `3.0b52-030722`, `2.3-991202-ra_sd`. (log: dumps1)
- **Workspace:** copy tool folders, never link them. Scripts in files (`python -` hangs on stdin), sources with `newline=""`, no stdlib-like script names, short paths.
- **Refused shortcuts:** compiler forks, register pins, toolchain changes, junk statements. Output-neutral instrumentation is fine.
