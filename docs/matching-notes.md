# Matching notes (digest)

Levers for matching work, one line each, pointing to `docs/matching-log.md` ("log: <lane>"). The digest wins over an old log section. **Keep it under about 22 KB:** a short line here, the detail in the log.

*(GC)*: a rule from the owner's GameCube project (CodeWarrior PowerPC), unproven for MWCC PS2. Replace or delete it once checked.

## 1. The gate and what to trust
- Matched only when the unit is marked matching and the build prints the OK line from a fresh marker. A possibly stale hash proves nothing.
- objdiff pairs functions by name: per-function 100% can still link in the wrong order. Compare symbol order first.
- Masked pool and relocation fields hide wrong literals: compare the literal bytes too.
- The splitter can invent relocations from data words that look like addresses (`lui`/`addiu` pairs, `%hi`/`%lo` in data).
- Register-only diffs can hide behaviour differences (`a < b` and `b < a` can share instructions): run the checkers (section 7).
- m2c (`mipsee-mwcc-c++`) gets control flow right, types and grouping wrong, and lacks VU0/COP2 and EE FPU extras (`madd.s`, `adda.s`, `min.s`). Read the disassembly.

## 2. Compiler and flags
Flags per region and file: the box at the top of `docs/compiler-id.md`; flag rulings: `docs/contributing.md` "Rulings".
- Three toolchains: game and CW runtime (`paddub` moves, `sq` saves, `sd $ra`), Alchemy and zlib/libpng (`daddu` moves, `sq` saves), Sony's ee-gcc (`sd` saves). (`docs/recon.md`)
- Flags differ per file; *(GC)* the inline mode showed in the order of read-only literal pools. Once proven, stop trying flags: none closes a game-code blocker.
- *(GC)* Include traps: a math header made a call mangled C++; a missing varargs prototype dropped an instruction. Declare prototypes before use.
- 3.0b38 `long` is 64 bits: 32-bit fields need `int`; a library typedef is a config change (`png_uint_32`). (log: zlib1)
- `-str readonly` puts strings in `.rodata` beside const data and jump tables (zlib, libpng, `game_340C20`). (log: zlib1, game2)
- Double arithmetic calls Metrowerks routines (`dpadd`, `dpmul`, `fptodp`...), named in `config/symbol_addrs.txt`. (log: zlib1)
- Alchemy: 3.0b52 (`addiu` case base, never in 3.0b38), `-O4,s -inline level=8 -flag explicit_zero_data` (`static int x = 0;` in `.data`); zlib, libpng: 3.0b38 `-O4,p`. (log: alch1, alch4)
- Library code: compile the official file whole; its configuration comes from struct offsets, missing functions and strings, never code edits. (log: zlib1)
- Game inline setting: the default; `level=2..8` give the same objects, every other setting loses functions; `level=4` is free and game2's chains need it. (log: compid3)

### Known compiler differences, 2.3-991202-ra_sd
No C spelling gives these: a function missing only on them goes `NonMatching`, its row and any `gate_known.txt` entry citing the number. 1-6 are `docs/compiler-id.md` "Remaining differences"; rulings in `docs/contributing.md` "Rulings" under the lane named.
1. Narrow unsigned compares: 2.3 `sltu`/`sltiu` on a zero-extended `u8`/`u16` plus an `andi`, the game `slt`/`slti` with one extension (and re-masks `u8`/`s8` parameters); a switch bias as two `addi` against `lui`/`ori`/`add`. (compid2)
2. Float multiply-add: 2.3 `mula.s`/`madda.s`, the game `mul.s`, `mul.s`, `adda.s`, `madd.s`. (compid2)
3. Loop induction: 2.3 walks a pointer (or starts an offset with `sll r, zero, 2`); the game adds the base to a byte offset inside the loop. (compid2)
4. Short-loop padding: the game pads short loops with `nop`s and leaves the loop branch's slot empty; loop guards differ with it. (compid2)
5. Epilogue: 2.3 moves `ld $ra` into the gap after `mtc1`, the game leaves `nop`s. (compid2)
6. Forward branch-likely: 2.3 `bnel` where the game has `beqz`, `nop`, `b` (`func_002B1F30`; open, may be C). (compid2)
7. Inline `cvt.w.s` where 2.3 calls `fptosi`. (game2)
8. `nop`s between `div`/`multu` and `mfhi`/`mflo`. (game2, game3)
9. A compare in `$v0`/`$v1` where 2.3 uses `$at`. (game3)
10. A switch's default block after the cases with a `nop` slot, and a trailing `default: return` block (2.4 gives both). (game2/game4)
11. Constructors keeping `this` in a stack slot, reloaded per member access (`game_32E630`). (game5)
12. An address-taken `s8` parameter stored `sw`, read `lb`. (game5)
13. A recursion inlined exactly once, nothing inlined into the out-of-line copy (`func_0031F830`). (compid3)
14. 4-byte `u8` struct copies loading bytes 3..0 (`func_0031F700`, `func_0031FA20`). (compid3, game10)
15. A low-half mask as `ori 0xFFFF; and` (2.3 `andi`). (game8)
16. Unrolling: the game unrolls loops 2.3 keeps (by 8 in `func_002AB8F0`, `func_003C22A0`; `func_002AF270` written as 8 statements), 2.3 unrolls one the game keeps (`func_002F8C10`). (game8, game12, game13)
17. Recursion inlined 5-6 levels (`func_0031C840`, `func_0031C9C0`). (game11)
18. `a || b` as a value: `sltu; bnel; andi 0xFF` per operand. (game11)
19. The original instruction kept after a branch-likely slot fill (`func_0031B560`). (game11)
20. A loaded byte zero-extended to 64 bits (`dsll32`/`dsrl32 0`) before use (`func_002F8A50`, `func_0031C4C0`). (game13)
21. `nop`s after `mtc1` and between `div.s` and a call (`func_002F8950`). (game13)
22. `div1`/`mflo1` (`func_002F9210`). (game13)
23. Store order: `D_0048FD98` before `D_0048FD9C`. (game13)
24. A constant reused from the register of a case compare (`andi a0, v1, 1` for `= 1`, `func_002E2440`, `func_002E0540`, `func_002E0DA0`). (game15)
25. A float 0.0f stored from the live compare register (`swc1 $f0` where 2.3 stores `sw zero`, `func_002DFF50`). (game15)
26. A byte global reloaded after a word store to another global (`func_002E06D0`). (game15)

## 3. Data and pool layout
- *(GC)* Three or more objects of one section defined earlier share one base anchor; others use their own symbol.
- *(GC)* `.bss`: uninitialised globals in reverse definition order, zero-initialised scalars first. (conflict: see log)
- Literals are the nearest float; the game's own are short decimals (pi `3.141592f`). (log: game5)
- One short `.rodata` shifts every later displacement (all at 99.9%): check section sizes first.
- A stripped earlier function changes its unit's pools and codegen; a stand-in for its literals is a listed fakematch only.
- Each function and data object has its own section in source order (strings, jump tables after their function); `tools/cc.py` dead-strips unreferenced ones. (log: zlib1)
- Data objects are 8-aligned (16 from 16 bytes) and end unpadded; the next unit's start shows the gap. (log: zlib1, game2)
- C `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its image position. (log: zlib1)
- Small data per file (`config/cflags.txt`): game code is `$gp`-free but `game_340C20`, `func_003D4F70` (`-sdatathreshold 1`); Alchemy reads its init flag via `$gp`, keeps `_Meta` pointers in `.bss`. (log: alchinfra1, game2)
- Game data in C needs `tools/cc.py` to raise alignment; asm after C data starts at the padding; an asm `.sbss` after C small data loses its 4-alignment. (log: game2)

### Working in a big unit (every Alchemy lane; alchinfra1)
A unit's data stays in assembly pieces until the whole unit is C, then the C supplies its sections (`docs/building.md` "C++ sections"). Until then (log: alchinfra1):
- No own data: replace the `INCLUDE_ASM` line with the C and link it.
- Own data (literal, switch table, static, vtable, a `D_` the C defines): C in `#ifdef NON_MATCHING`, `#else` the `INCLUDE_ASM`; matched when code and data match. Game units too.
- A constructor scores 100% only when every virtual in its vtable is in `config/symbol_addrs.txt` under the C's name.
- The build's check is the gate. An inline's out-of-line copy the original lacks is dead-stripped; one it has needs its name in `config/symbol_addrs.txt`.
- With the last `INCLUDE_ASM` gone, one lane moves the data: drop `NON_MATCHING`, delete the yaml's data pieces, get the OK line; static initialisers and module init go with it.

## 4. Register allocation and scheduling
- Dump the compiler's internals for register puzzles (`Raikaru/mwccps2-debugger`).
- What moves registers: declaration order, point, initialiser and scope; reused or fresh local; named local or expression; field re-read or cached; loop form; counter or derived index; operand order; store order; callee prototypes; local types.
- *(GC)* `int` copies propagated, `long` kept; constant CSE on temporaries only; scheduler ties by opcode class; blocks cut at 100 instructions; conditional code leaves loops of at most 25.
- An unused stack slot is the unused end of a real object: map every offset to an object first. Never-read stores are array elements or struct temps.
- *(GC)* Address-taken locals ascending by size class, reverse declaration order within one.

### Game code, 2.3-991202-ra_sd
- Calibration: 105 of 114 exact; misses were known differences and register ties. (log: game1)
- Saved registers follow declaration order: assigned first, declared last takes the highest `$s` (`func_002F93C0`). Long straight-line builders still come out reversed. (log: game13, game6)
- Integer address arguments (`(u32)&o->a`) compute the offset first and move the next argument's setup into an earlier slot; a function name cast to the parameter type sets `a1` first. (log: game1, game5)
- `void *` member indexed: `((T **)list->data)[i]` (Alchemy lists stay `void *`). Element via a struct pointer: `T *rec = &D->records[i];` first. (log: game1)
- Narrow values: a byte load before a byte store, small-constant test or mask RMW is an `s32` local; a value the game re-masks (`andi`) is an `s32` narrowed at the use (`(u16)id == 0x115`); `u16` returned with no caller `andi`: the accessor returns `s32`. (log: game1, game6, game8)
- A table value in the index's register is the parameter reused (`index = table[index]`); `s32 bit = (u16)(1 << i); field |= bit;` keeps the `andi`. (log: game10)
- `s16` sign-extended into fresh registers: `s32` parameters, `s16` locals; a computed `s16` return: `s32` with `return (s16)(...)`; `u8` masked then compared signed: `s32 id = (u8)arg;`. (log: game12, game14)
- A loaded value used twice keeps its register only as a local; stored and passed in one register: `f(x, h->cb = g)`. (log: game1)
- A global kept and passed to the first call: `meta = G; f(G);` (load `a0`, copy `s0`). (log: game2)
- Lookup returning the table value or the argument: two `return`s, `int` argument. A constant in `a3` before a virtual call is a fourth argument. (log: game1)
- Store order follows statements: `a = b = x` stores `b` first; put a statement where the game's store is (`func_0031B470`); operands in locals give loads-then-stores; one-store set-or-mask: `mask |= p->flags; p->flags = mask;`. (log: game1, game11, game13)
- Branches: `x ? p->count : 0` or two `return`s give `beqzl`, a local set in an `if` `beqz`; `u8 has = p->type ? 1 : 0;` gives `li 1; movz; andi`; `x == 0 ? 0 : 1` `movn`; `x != 0` `sltu`; `r != 0 ? -2 : 1` `movz`. (log: game4, game6, game7)
- `bool`: returned `!busy` is `sltu; xori`, a `bool x = !field;` local adds `andi 0xFF`; `sltu/beqzl/andi` is an inline `bool` (`a && !b`) in a `u8` local (a direct test drops the `andi`); `!(p == NULL)` is `xor; sltiu; xori`. (log: game5, game8, game14)
- Early returns: `if ((x & m) == 0) return 0;` gives `bnez`; `beqz` to the exit with the value in its slot: nested `if`s; `b`/`nop` before a shared `return 1`: if/else whose `else` returns; `if (!(f < 0.0f))`, `if (m != 2)` keep the game's order. (log: game5, game10, game13)
- Floats: `if (f)` gives `c.eq.s f, 0`, `f != 0.0f` `c.eq.s 0, f`; decode integers, convert after (`s32 ox = ...; f32 x = ox;`). (log: game7, game13)
- 64-bit: `lo = v & 0xFFFFFFFF`, `hi = v >> 32`; OR chains keep their order (GS/DMA/GIF fields). To a 64-bit parameter, `dsrl32` is `(u32)(...)`, `dsra32` plain `int`. (log: game3, game13)
- Bitfields fill from bit 0 (`u16 lo:6, id:9, hi:1`). Read `lhu`, written `sw -1`: a union; a handle used as an index without `andi`: a `u32` local. (log: game13, game4)
- Deleting destructor flags (`dsll32`/`dsra32` 16, `blez`): `s32` parameter, `(s16)flags > 0`. (log: game4)
- A local unset on some switch paths takes the parameter register it replaces; an unread parameter in `a1` is passed on. No invented initialisers. (log: game4)
- `daddiu reg, zero, imm`: a constant assigned to a `u8`/`u16` local in an if/else chain (a ternary gives `li`). (log: game6)
- `new T(args)`: `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`. (log: game6)
- Stack order "result temp, then the rest in reverse": declare so, the returned struct first. (log: game5)
- A reused sub-expression: the assignment in the test, `count < (n = index + 1)`. (log: game5)
- A parameter copied to its `$s` only after an early return: a local cast from another type (a same-type copy is propagated). (log: game7)
- Passed to a call and used after: a second local first, `u32 n = size; p = f(size, a); memset(p, 0, n);`. (log: game11)
- Inline evidence: an argument loaded ahead of tests it plays no part in; a repeated `slt; xori; beqz` chain (`Board_isValid`); `idx*4 + base` on a global table (`Stage_entry`). (log: game7, game9)
- Globals that are one struct need a struct view; objdiff scores it a miss until the data moves. (log: game7)
- 2.3 emits a jump table only with about 3/4 of the range labelled. (log: game7)
- Struct copies: member by member (bytes from a stack slot, `lwc1`/`swc1` pairs, padding skipped) is written-out member assignments; a struct assignment is a halfword or word loop or loads then stores. `lbu` 1, 2, 3, 0, `or`s, one `sw`: `r | g << 8 | b << 16 | a << 24`. (log: game8, game9, game14)
- A 5th argument spilled and copied `lw`/`sw`: a 4-byte class by value; a member copy keeps the word copy (`func_0030BE00`). (log: game14)
- `multu`/`srl` pointer difference: `((u32)p - (u32)base) / sizeof(T)`; `abs()` from `stdlib.h` gives `neg`/`movz`; a ninth argument is `sd` at `0($sp)`. (log: game12, game13)
- A loop helper called from another inline helper stays out of line (`Bonus_best`): call both from the function. (log: game12)
- An inline setter on the owner gives base+offset stores, `holder->ref = p` takes the address first; a counted member released before its replacement's call is a module-local inline on `&member` (`UnkAllocator_create`), own locals per repeat. (log: game11)
- Script operands: an `s32` local holding `(u16)(...)` masks at the definition and again at a narrow parameter; `(u8)` on an `s32` index gives `andi 0xFF`. (log: game13)
- Get-or-create with the create block branched over: an inline with an early `return` (`UnkBattleMgr_text`). (log: game13)
- An out-of-line `operator=` called by an implicit assignment: a member defined after its first use, named in `config/symbol_addrs.txt`. (log: game13)
- Inline type tests read the meta after the null test: one inline per class (`UnkGroup_cast`); a helper taking the meta loads it first. Smart pointer by value: copy constructor with `if (object) object->refCount++;`. (log: game14)
- Bit setter (`li 1; movz; beqz`, stack word RMW): inline `set(bool on)` called with `(f & m) ? true : false`; multi-bit: `v &= mask; v |= n << 16;`. (log: game14)
- A handler whose `li v0, 1` sits inside each branch returns in each branch (`if (c) { ...; return 1; } ...; return 1;`); an if/else with one `return 1` after it puts the `li` in the final delay slot. Most of `game_2DF9B0`'s jumps needed it. (log: game15)
- A field read through an array element whose offset is not folded into the address (`addiu base` then `lw 0x130(reg)`) is a pointer local: `UnkActor *actor = &D_004FEA30[i]; actor->info->...` (`func_002E0630`, `func_002E2340`, `func_002E25E0`); `D_004FEA30[i].info` folds 0x130 into the `%lo`. (log: game15)
- Arguments the game loads into saved registers before an inlined 64-bit division (`__divdi3`) are locals assigned first: `u8 a = D_0048FDA3; UnkFlagsObj *obj = &D_00486550; f(obj, a, Script_frameTime(x), b);` (`func_002DFB40`); written in the call, 2.3 evaluates the division first. (log: game15)
- A byte tested with `& 0x80` and used as `& 0x7F` without `andi 0xFF` is an `s32` local (`s32 code = *op;`, `func_002E0CD0`); a switch on `code & 0x7F` scheduled before the other operand's test takes an `s32 kind = code & 0x7F;` declared before it (`func_002E2710`, `func_002E2860`). A `beq` to a block with a `b` over it to the rest is a one-case `switch` (`func_002E1A70`, `func_002E2710`; accepted, game15 ruling). (log: game15)
- Script operands with `D_0048FD9C` loaded before `D_0048FD40` (`addu off, base`): index the script directly, `D_0048FD40[D_0048FD9C + n]`, not through an `op` pointer (`func_002F79D0`, `func_002F75E0`); operand bytes loaded in the game's order before a call: one local each in that order (`s32 first = op[0]; s32 code = op[1];`, `func_002CFB30`). (log: game16)
- A global compared with a call result and loaded after the call: the result in a local, the global on the left (`u8 now = f(...); if (D_00493670 != now)`, `func_002D1200`). `dsll32 9; dsrl32 9` is `& 0x7FFFFF`; an `lb` operand byte is an `s8` local (`func_002F8020`); the unsigned-to-float pattern on a halfword is an `f32` local from `(u16)(...)` (`func_002D1A60`). (log: game16)

### Alchemy, 3.0b52
- Calibration: 98 of 100 exact in `alchemy_18D5C0` (`readPad`; `getPressureIndex` exact since b52). (log: alch1, unify1)
- Function-scope locals number in reverse declaration order (`readPad`). (log: alch1)
- A small sparse `switch` is a compare chain in reverse case order, bodies in source order. (log: alch1, alch2)
- Two copies of a block need not be one helper: write both out when they sit differently. (log: alch1)
- Field setup reuses one `igMetaField *field`; several fixed-up fields take one typed local each. (log: alch1, alch3)
- A call taking the header's first word and the header: counted-string release has two arguments. (log: alch1)
- `srlv` test of an `unsigned short` field: read it into an `unsigned int` local. (log: alch2)
- A zero byte stored in a call's delay slot is the `igTakeReference` tag (section 6). (log: alch2, igref1)
- Interpolation factors are named locals; by-value vector results stay in FP registers when declared, then assigned. (log: alch3)

## 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`; a shared tail is a `goto`. Probe shapes in a ten-line file.
- `switch`: few cases a compare tree, ranges a range tree, dense cases a jump table; bodies in source order.
- Inline helpers show as repeated blocks, fresh global address loads mid-function, or temps numbered as a helper's. Write a module-local helper only with that evidence.
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one, apply to every twin.
- Compiled-out debug code leaves empty loops, unread buffers, empty calls.
- One `igRef<T>` (`include/alchemy/igObject.h`; `igObjectRef` = `igRef<igObject>`): static `addRef`/`release`, destructor `if (_ptr) release(_ptr);`, giving both compilers' destructor shapes. `igObjectRef ref = f(...); return ref;` keeps temporary, copy, `v0 = 0`. (log: game3, unify1)
- Inline depth: `release` is one level; game chains are four deep (`level=4`, not applied yet), Alchemy's up to six. (log: game2, alch4)
- A materialised bool test (`li v0, 1; movz; bnez`) is a boolean ternary: `inline bool` with `(_validity & 4) ? true : false`. (log: game2, alch1)

### Game code, 2.3-991202-ra_sd
- `func_` names in an `extern "C" { }` block atop the unit; shared prototypes in `include/game/*.h` with `__cplusplus` guards. (log: game1)
- A virtual call is `obj->vtbl[n]`, 8-byte vtable header (first virtual at 0x08). (log: game1)
- Inlined counting: `refCount--` at 0x04, a low-23-bit test before `func_0015F5D0`. A class with a destructor used as a local gets an out-of-line destructor to dead-strip. (log: game1)
- A release before the call making the new object is written out (`operator=` calls first); `operator=` adds before releasing; `return obj->ref;` is the copy getter. (log: game2, game5)
- `new`/`delete` of game classes: explicit `func_` calls (`func_0014F420`; deleting destructor `(p, 1)`). (log: game1)
- A struct returned by value: `*out = func(...)`. (log: game1)
- Step tables: `return table[i]();` is a tail call; a local array of function names is copied from a template. (log: game1)
- 2.3 guards every function-local static with a guard byte (the game's module init); `-sdatathreshold 1` makes both `$gp`-relative. (log: game2)
- Inlined later, called earlier: `inline` defined after first use; its copy (ELF binding 13) keeps callers `NON_MATCHING` until `tools/cc.py` rebinds it. No `-inline auto`. (log: game4)
- A `return 0` block after the last case: `break` and one `return 0` after; two paths sharing `return 1`: if/else, then the return. (log: game4)
- Generated deleting destructors (`addiu v0, this, off; beqz v0` per member, reverse order): `obj->ref.~igRef();` per member. A struct holding an `igRef` needs a declared constructor. (log: game5)

### Alchemy, 3.0b52
- Per class: `registerClass`, `arkRegister`, `getClassMeta`, `getStaticMeta`, `arkRegisterFields`, `instantiateVtable`, `instantiateFromPool`; statics from `IG_DECLARE_META`. Static members mangle without `S`. (log: alch1)
- By-value class return: hidden pointer in `a0`, `v0 = 0`; a 4-byte one copies via `lwc1`/`swc1` unless it has a copy constructor (`igResult`). (log: alch1)
- `instantiateVtable`: `new (NULL) T`, vtable read at `_vTablePointerOffset`, `delete`. (log: alch1)
- A vtable goes where the first declared virtual is defined (everywhere if none): `getMeta` copies wait in `NON_MATCHING`. Header edits don't rebuild: touch the `.c`. (log: alch1)
- Zeros after `getMeta` are pure virtuals (`= 0`); `tools/alchemy_meta.py` keeps `/* hand: <lane> */` headers. (log: unify1)
- `if (p) { ...; return true; } return false;` and `if (!p) return false; ...` give different block orders. (log: alch1)
- `igStringRef::operator=(const char*)` is counted-string assignment; unnamed igObject slots are called as `extern "C"` `func_`s. (log: alch2)
- Twins: `tools/alchemy_twins.py`; measure on the objdiff base first, a linked non-exact twin shifts the image ("small-data section exceeds 64KB"). (log: twins1)
- Counted members follow the code: those an `instantiateVtable` constructor zeroes and the destructor releases; others stay raw pointers. (log: twins1)
- A constructor is out of line only when the class's own `instantiateVtable` calls it (or it has none). (log: twins1)
- Typed lists and stacks derive from invented templates (`igTDataList<T>` and three more), one per vtable. (log: alch3)
- Template instances come after a file's functions in reverse order of first use; one mid-unit in the original stays `INCLUDE_ASM` (`tools/cc.py` drops the C's weak copies). (log: alch4)
- A tail call's argument loaded into a temporary before `move a0, a1` (from `a0`) is a converted argument: the parameter's type differs from the field's (enum to `unsigned int`, `short` to `int`); a same-type one is loaded last from the copied `this`. Register order of address arguments follows the parameter list (a float parameter's position moves them). (log: alch7)

## 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code: change a shared one only with the orchestrator, and re-check dependents.
- Use the array shapes the code shows; a value used as integer and struct is a union.
- `igMatrix44f`: identity constructor (`0x1D9A20`), copy constructor and `operator=` (`0x1D9F90`); declare a local where the identity call is, `m = f()` for a by-value return. (log: alchfix1)
- `igRef(T*)` counts; `igRef(T*, igTakeReference())` takes over, for a local set from a creating call (`instantiateFromPool`; 3.0b52 stores the tag's zero byte, 2.3 nothing); getters and casts are counted. (log: igref1)
- "Release the held object, then call the creator, then store" (no count, pool argument computed first) is `ref.instantiate(pool)` on an `igRef<T>` of the created class: 70 Alchemy sites, 27 game ones. A counted member assignment from an untagged temporary (`sw; lw s0; +1; release; store; release temp`) is a take-over temporary with a default-initialised tag (`igTakeReference take;`, no zero byte), pending a ruling. (log: igref2)
- Reflection strings give class and field names (457 classes, ~1,260 fields); asserts and file names give identifiers.

## 7. Tools and workspace
- **Gates** (after the build, from the repository root; a merge adds no `WARN` or `HIT`; log: gates2; blind spots `tools/README-gates.md`): `tools/equiv_check.py` (calls, data, constants, accesses, compares, ignoring registers and order); `tools/behav_check.py` (value sources on random inputs: wrong field, argument, constant or swapped operands); `tools/defuse_check.py` (register near-misses: a `WARN` computes something else); `tools/data_check.py` (zlib/libpng data bytes).
- **Known findings** (`config/gate_known.txt`) print `KNOWN`; a changed C or finding fails again. A lane proposes its `[fp ...]` with proof and a section 2 number; the orchestrator accepts it at merge. `@NNN` label numbers don't count (toolsfix3). Each `.lit4`/`.lit8` literal pairs by its own label, not the section name (toolsfix5); so does each `.data`/`.rodata` table or string (`@185`, `@207+0x10`; gatesfix3).
- **Diagnosis tools:** `build/tools-shared/worker_tools/`, each with a README; `toolsfix4/vslots.py` checks Alchemy header slots. (log: toolsfix4)
- **Alchemy slot signatures:** give a base slot its signature in the base header and rerun `tools/alchemy_meta.py`: overrides below it follow (no `sig.py`); then `worker_tools/toolsfix6/merge_overrides.py` for the kept headers (docs/building.md "Alchemy headers"). (toolsfix6)
- **Workspace:** copy tool folders, never junction or symlink them. Scripts in files (`python -` hangs on stdin), sources with `newline=""`, no stdlib-like script names, short paths.
- **Refused shortcuts:** compiler forks, register pins, toolchain changes, junk statements. Output-neutral instrumentation is fine.
