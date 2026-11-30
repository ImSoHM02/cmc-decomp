# Matching notes (digest)

Levers, one line each. A line ending in "(log)" was cut short to keep the digest under its cap: its full text is in `docs/matching-log.md` under the same section heading (log: docs5, 2026-12-01). For other detail, grep the log for the function or phrase.

Compiler, SDK and tool behaviour, by tool: `docs/toolchain.md`.

**Size:** at most 25 KB: one short line per lever, the detail in the log under the lane's name.

*(GC)*: from the owner's GameCube project, unproven for MWCC PS2; replace or delete once checked.

## 1. The gate and what to trust
- Matched only when the unit is marked matching and the build prints the OK line from a fresh ... (log)
- objdiff pairs functions by name: 100% each can still link in the wrong order ... (log)
- Masked pool and relocation fields hide wrong literals: compare the bytes.
- The objdiff base object is not the object that links (fprcheck1). (log)
- A bare `INCLUDE_ASM` function can score 100% too (count2): the base object holds a compiled ... (log)
- The splitter can invent relocations from address-like data words ... (log)
- Register-only diffs can hide behaviour (`a < b` and `b < a` can share instructions): run ... (log)
- m2c (`mipsee-mwcc-c++`) gets control flow right, types and grouping wrong ... (log)

## 2. Compiler and flags
Flags per region and file: the box at the top of `docs/compiler-id.md` ... (log)
- Three toolchains: game and CW runtime (`paddub` moves, `sq` saves, `sd $ra`) ... (log)
- Flags differ per file; *(GC)* the inline mode showed in the order of read-only pools. (log)
- *(GC)* Prototype before use: a math header made a call mangled C++ ... (log)
- 3.0b38 `long` is 64 bits: 32-bit fields need `int` ... (log)
- `-str readonly` puts strings in `.rodata` beside const data and jump tables ... (log)
- Double arithmetic calls Metrowerks routines (`dpadd`, `dpmul`, `fptodp`...).
- Carried state (game compiler): after the first runtime-helper call taking `a0`/`a1` in a ... (log)
- Alchemy: 3.0b52; `-flag explicit_zero_data` puts `static int x = 0;` in `.data`. (log)
- (clear1) `explicit_zero_data` also decides how a local aggregate initialiser with ... (log)
- (zdata1) Only the 3.0b52 Alchemy units name the flag (`config/cflags.txt`). (log)
- (clear2) With the flag on, the loop comes from placement array value-initialisation (`new (x) T[n]()`). (log)
- Library code: compile the official file whole; configure through offsets and strings, never code edits. (log)
- Game inline setting: the default; `level=2..8` give the same objects, others lose functions ... (log)

### Known compiler differences, 2.3-991202-ra_sd
1. **Mostly closed by `promote_cmp` (cpatch6):** narrow compares. 2.3 compared two operands of one narrow type, or a narrow operand and a fitting constant, without the integer promotions (`sltu`/`sltiu` on a `u8`/`u16`, no re-extension of a parameter); the game promotes as 2.3.3 does, and the build's compiler does too (`compiler-id.md` "Difference 1 (cpatch6)"). C fitted to 2.3's rule needs re-fitting: compare an `int` local (`s32 c = p[i];`) or parameter where a `u8`/`u16`/`s8` one gets a new `andi` or `dsll32`/`dsra32`, write `if (x)` for `if (x != 0)` on a narrow local. Left: `script_op_actors_mask_cell_id`'s second `andi 0xFFFF` (no spelling found, 2.3.3 folds it too) and the switch-bias half (a switch bias as two `addi`), not looked at.
No C spelling gives these: a function missing only on them goes `NonMatching` ... (log)
1. **Mostly closed by `promote_cmp`:** narrow compares. 2.3 compared two operands of one ... (log)
2. **Closed by `usefloatacc`:** float multiply-add, 2.3 `mula.s`/`madda.s`, the game `mul.s` ... (log)
3. Loop induction: 2.3 walks a pointer (or starts an offset with `sll r, zero, 2`) ... (log)
4. Short-loop padding: the game pads short loops with `nop`s, the loop branch's slot empty ... (log)
5. Epilogue: 2.3 moves `ld $ra` into the gap after `mtc1`, the game leaves `nop`s. (log)
6. Forward branch-likely: 2.3 `bnel` where the game has `beqz`, `nop` ... (log)
7. **Closed by `fast_fptosi`:** inline `cvt.w.s` + `mfc1` where 2.3 calls `fptosi` ... (log)
8. **Closed by `hilo_nops`:** `nop`s between `div`/`multu` and `mfhi`/`mflo`. (log)
9. **Closed by `ge_vreg`:** a compare in `$v0`/`$v1` where 2.3-991202 always uses `$at` ... (log)
10. A switch's default block after the cases with a `nop` slot ... (log)
11. Constructors keeping `this` in a stack slot, reloaded per member (`game_32E630`).
12. An address-taken `s8` parameter stored `sw`, read `lb`.
13. A recursion inlined exactly once ... (log)
14. 4-byte `u8` struct copies loading bytes 3..0 (`colornode_set_color`, `colornode4_set_color`).
15. A low-half mask as `ori 0xFFFF; and` (2.3 `andi`).
16. Unrolling: the game unrolls loops 2.3 keeps ... (log)
17. Recursion inlined 5-6 levels (`layer2d_unit_world_matrix`, `layer2d_unit_changed`) ... (log)
18. `a || b` as a value: `sltu; bnel; andi 0xFF` per operand. (log)
19. The original instruction kept after a branch-likely slot fill (`sprite_record_get_corners`).
26. **Not a difference:** `g_battle_player` and `D_004906C0` are one object, and a load after a store into an object repeats (`script_op_actor_mark_acted`, which still misses on its loop).
27. **Not a difference:** `D_0049D6A8` and `D_0049D6AC` are one object; a real struct gives the order (`script_op_voice_wait`).
20. A loaded byte zero-extended to 64 bits (`dsll32`/`dsrl32 0`) before use ... (log)
21. `nop`s after `mtc1` and between `div.s` and a call ... (log)
22. The second pipeline: `div1`/`mflo1` (`script_op_obj_fit_window`) ... (log)
23. **Not a difference:** `g_script_timer` and `g_script_pos` are one object ... (log)
24. A constant reused from a case compare's register ... (log)
25. 0.0f stored from the live compare register ... (log)
26. **Not a difference:** `g_battle_player` and `D_004906C0` are one object ... (log)
27. **Not a difference:** `D_0049D6A8` and `D_0049D6AC` are one object ... (log)
28. **Closed by `ra_reserved`:** the build's compiler reserves `ra` (`k` = 25) ... (log)
29. Short destructor flag (CodeWarrior runtime, cwrt3/cwrt4): the runtime's compiler ... (log)
30. Exception-specification landing pad (runtime): the original keeps the pad between the ... (log)
31. **Closed by `loopinv_reset`:** invariants left in loops that contain a call ... (log)
32. A load left in a call-free loop: the game loads an invariant member once before the loop ... (log)
33. A `nop` after a call block inside a loop ... (log)
34. A wrap-to-zero kept as a branch ... (log)

`tools/kindscan.py` finds 12, 15, 16, 19 (advisory), 20, 22, 25 ... (log)

## 3. Data and pool layout
- *(GC)* Three or more objects of one section defined earlier share one base anchor. (log)
- Literals are the nearest float; the game's own are short decimals (pi `3.141592f`).
- One short `.rodata` shifts every later displacement (all at 99.9%): check section sizes first.
- A stripped earlier function changes its unit's pools and codegen ... (log)
- Each function and data object has its own section in source order ... (log)
- Data objects are 8-aligned (16 from 16 bytes) and end unpadded ... (log)
- C `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its ... (log)
- A unit whose data sits in a generic piece (`data_43AF20`) can't place its switch tables: ... (log)
- (ps2l14) The PS2 layer (`alchemy_23DC20`..`alchemy_261EF0`, `SHARED_DATA_RANGE` in ... (log)
- A game unit's switch tables in the shared piece `data_43DB24` link from C as they are: each ... (log)
- Small data (`config/cflags.txt`): game code `$gp`-free but `game_340C20` ... (log)
- Game data in C needs `tools/cc.py` to raise alignment ... (log)
- **Data object extents.** splat labels every data address some code or data word names ... (log)
  Folded references (split2): MWCC folds a constant index into the address ... (log)

- **One-object views.** One `extern` struct at the object's first symbol in a shared header ... (log)
- Views, views1: `BattleSound` `g_battle_sound` ... (log)
- The battle state view: `g_battle_player` is `g_battle_state.vars.side` ... (log)
- `ActorSelection` `g_actor_selection`: the 0x18 bytes after the actors ... (log)

### Working in a big unit (every Alchemy lane)
A unit's data is assembly pieces until the whole unit is C ... (log)
- An exact function links from C with its own data (data1): ... (log)
- Trying a block (toolsfix8): `bash tools/lane/try.sh UNIT BLOCKS [--keep] [-v]` puts the ... (log)
- A constructor scores 100% only with every virtual of its vtable in ... (log)
- With the last `INCLUDE_ASM` gone, one lane moves the data and drops `NON_MATCHING`.

## 4. Register allocation and scheduling
- Register puzzles: dump the compiler's internals (`tools/mwdump.py`, `Raikaru/mwccps2-debugger`).
- What moves registers: declaration order, point, initialiser, scope; reused or fresh local ... (log)
- **Saved-register order of two locals.** Locals get virtual registers in the order of their ... (log)
- **2.3 register rule: scratch registers follow the pre-allocation order.** (log)
- **2.3 numbering.** Temporaries are numbered in code-selection order above all variables. (log)
- *(GC)* Constant CSE on temporaries only; scheduler ties by opcode class ... (log)
- An unused stack slot is the unused end of a real object: map every offset first. (log)

- **Globals that are one object.** stores to different symbols may swap ... (log)
- Commutative weight: for `+` and `|`, a multiply, call ... (log)
- `s32 *q = &p->q->v;` loads the base into a volatile and adds into the saved register ... (log)
- 2.3 and 3.0b52 stack: larger objects lower ... (log)
- A narrow value both tested raw and widened: ... (log)
- A `void` function keeps `$v0` live back to its last call ... (log)
- `or a1, a1, v0` into an argument: `u32 bits = unit->flags; bits |= x; f(unit, bits);`. (log)
- Scheduler ties: deadline, then the order of `--stage before-preallocation-scheduling`. (log)
- (kdsched1) The pre-allocation scheduler of the game build always runs in register-pressure ... (log)
- (kdsched1) The `li 1; movz` flag rows: the game's flag is numbered like a local declared ... (log)
- Failed, don't retry without new evidence: a store-order search alone ... (log)

### Game code, 2.3-991202-ra_sd
- 2.3 narrowing: `(s16)` directly on a float doesn't narrow, `(s16)(s32)f` does ... (log)
- Saved registers follow declaration order: assigned first ... (log)
- Integer address arguments (`(u32)&o->a`): offset first, the next argument's setup earlier ... (log)
- `void *` member indexed: `((T **)list->data)[i]` (Alchemy lists stay `void *`). (log)
- Narrow values: a byte loaded before a byte store ... (log)
- Table value in the index's register: `index = table[index]` ... (log)
- `s16` sign-extended into fresh registers: `s32` parameters, `s16` locals ... (log)
- A value used twice keeps its register only as a local ... (log)
- Lookup returning the table value or the argument: two `return`s, `int` argument ... (log)
- Store order follows statements (`a = b = x` stores `b` first) ... (log)
- Branches: `x ? p->count : 0` or two `return`s: `beqzl`; a local set in an `if`: `beqz` ... (log)
- `bool`: returned `!busy`: `sltu; xori`, a `bool x = !field;` local adds `andi 0xFF` ... (log)
- Early returns: `if ((x & m) == 0) return 0;`: `bnez` ... (log)
- Floats: `if (f)`: `c.eq.s f, 0`; `f != 0.0f`, `f == 0.0f`: `c.eq.s 0, f` ... (log)
- 64-bit: `lo = v & 0xFFFFFFFF`, `hi = v >> 32`; OR chains keep their order. (log)
- Bitfields fill from bit 0 (`u16 lo:6, id:9, hi:1`); read `lhu`, written `sw -1`: a union ... (log)
- Deleting destructor flags (`dsll32`/`dsra32` 16, `blez`): `s32` parameter, `(s16)flags > 0`.
- A local unset on some switch paths takes the replaced parameter's register ... (log)
- `daddiu reg, zero, imm`: a constant set on a `u8`/`u16` local in an if/else chain ... (log)
- `new T(args)`: `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`.
- Stack order "result temp, then the rest in reverse": declare so, returned struct first.
- A reused sub-expression: the assignment in the test, `count < (n = index + 1)`.
- A parameter copied to its `$s` after an early return or late across a call: a local cast ... (log)
- Passed to a call and used after: a second local first ... (log)
- Inline evidence: an argument loaded ahead of tests it has no part in ... (log)
- 2.3 emits a jump table only with about 3/4 of the range labelled.
- Struct copies member by member (stack bytes, `lwc1`/`swc1` pairs, no padding): member ... (log)
- A 5th argument spilled, copied `lw`/`sw`: a 4-byte class by value ... (log)
- `multu`/`srl` pointer difference: `((u32)p - (u32)base) / sizeof(T)` ... (log)
- A loop helper called from an inline helper stays out of line (`Bonus_best`): call both ... (log)
- An inline setter: base+offset stores (`holder->ref = p`: address first) ... (log)
- Script operands: an `s32` local of `(u16)(...)` masks at the definition and at a narrow ... (log)
- An out-of-line `operator=` from an implicit assignment: a member defined after first use ... (log)
- Inline type tests reading the meta after the null test: one inline per class ... (log)
- Bit setter (`li 1; movz; beqz`, stack word RMW): inline `set(bool on)` called with ... (log)
- `li v0, 1` in each branch: a `return 1` per branch (one after an if/else fills the last slot).
- Member offset not folded into `%lo` (`addiu base`, `lw 0x130(reg)`): a pointer local ... (log)
- Arguments in saved registers before an inlined `__divdi3`: locals assigned first.
- A byte tested `& 0x80`, used `& 0x7F`, no `andi 0xFF`: `s32 code = *op;` ... (log)
- A global loaded after the call it is compared with: `u8 now = f(); if (G != now)` ... (log)
- `g_script_data` loaded before `g_script_pos`: `u8 *op = g_script_data + g_script_pos;` ... (log)
- Adding to `g_script_pos` with no local `off`: `u8 *op = g_script_data + g_script_pos;` ... (log)

### Alchemy, 3.0b52
- Warning reports (`func_00167BD0`) are `IG_REPORT_WARNING(flag, format, ...)` from ... (log)
- `bnez a0` around `b end`, `li v0, 1` in the slot: ... (log)
- Compare register: `x >= K`: `slti v0,v0,K; bnez v0`; `x > K-1`, `if (x < K) { }`: `$at`. (log)
- Declaration order (3.0b52): the first-declared local takes the higher saved register ... (log)
- A load kept twice with no store between: a const accessor beside a plain read ... (log)
- A 0/1 ternary on enum constants gives movz; on int it folds to sltu/xori. (refs1; DW4_Decomp, CC0)
- daddiu reg, zero, N is a constant assigned to an unsigned narrow variable ... (log)
- A small sparse `switch` is a compare chain in reverse case order, bodies in source order.
- Two copies of a block sitting differently: write both out, no helper.
- Field setup reuses one `igMetaField *field`; several fixed-up fields: one typed local each.
- A call taking a header's first word and the header: counted-string release (two arguments).
- `srlv` test of an `unsigned short` field: an `unsigned int` local.
- Interpolation factors are named locals ... (log)
- **FP register numbers.** Same rule as for integers: in one colouring sweep the higher ... (log)
- **Static callees.** When the target keeps `a0`..`a3` (or a copy of an argument) live across ... (log)
- **Delay slots left `nop` where the original has the next block's first instruction.** (log)

- **Null-default delay slot.** 30 unmatched functions (survey below, nulldef1's `joins.py`) ... (log)

- **Inlined append and the igRef return copy, two open shapes.** In `func_00188020` the ... (log)
- **A reused local is split into webs; the first keeps its number.** The function-level ... (log)
- **`x == 0` is not `!x` for block order.** `if (!x) return a; return b;` ... (log)
- **`slti at; bnez at; nop` is `x <= K - 1`, not `x < K`.** `t < 10` selects `slti rN, t, 10` ... (log)
- **A mixed-type compound assignment makes a low-numbered copy.** In 3.0.3, `start += n` with ... (log)
- **A min written as a ternary can turn the slot filler into copy mode.** `n = max < count ? m (log)
- **A global's signedness moves a shared conversion temp.** With every 64-bit stat declared ... (log)
- **3.0.3 numbers values shared by the front end below every ternary result.** (log)
- **Block-scoped locals give each site its own numbers.** A function-level local assigned at ... (log)
- **The inlined push's `this` is numbered before its `index`.** An inline member's `this` and ... (log)
- **A sum's operands are numbered in the order code selection emits them.** (log)
- **Block-scoped locals per arm against one shared local.** Each arm's own `float x, y, z` ... (log)
- **Stack slots of inline temporaries follow inline depth.** The frame offsets are already ... (log)
- **An inline accessor's result is numbered after every named local.** `modifier = modifiers-> (log)

- **Reads of a compiler temporary's frame slot are not CSE'd; a named local's are.** (log)
- **A dispatch branch's slot is filled from its target only when the target's first register is free in the dispatch.** (log)
- **Commutative operands are ordered at code selection, not by the C.** `corners[j][0] + pos.x (log)
- **A named local is always the lower operand of a commutative op.** Named locals are ... (log)
- **Stack slots: alignment round, then list order; spill slots widen when the variable was a coalesce root (kdframe1; `compiler-id.md` "Stack-slot order (kdframe1)").** (log)
  - 3.0b52 places memory objects top-down, all 1-aligned ones first, then 2, 4, 8 and up. (log)
  - Parameter homes come after the list, in reverse parameter order ... (log)
  - A spilled variable or parameter takes a home of its own type's size. (log)
  - 2.3 uses the same list and rounds but gives the last object the highest slot.

### Reading a dump

`tools/mwdump_read.py` shows the colouring order, first coloured first ... (log)
- **The PS2 layer's compiler 3.0.3-020716 has a profile.** Its allocator matches 3.0b52's: k ... (log)
- **3.0.3 pads every fall-through block that ends in a load, and the game never does.** (log)
- **A `lui $at` in a conditional branch's delay slot.** In PCode the instruction just before ... (log)
- **Two argument loads before a call are ordered by the pre-allocation scheduler.** (log)
- **A named local coalesced with the optimiser's copy of its value takes the lower (named) number.** (log)
- **An instruction in a branch slot that both schedulers left in place came from the nop-fill stage.** (log)
- **A loop's pointer local assigned in the test colours by declaration.** (log)
- **Declaration-order sweep.** `python tools/declsweep.py UNIT FUNC BLOCKS [--max N]` tries ... (log)

## 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`; a shared tail a `goto`. (log)
- `switch`: few cases a compare tree, ranges a range tree, dense cases a jump table ... (log)
- 3.0b52: six consecutive cases make a jump table, five a chain ... (log)
- Two identical if/else arms are merged and the test dropped; identical case tails never are. (log)
- Loops: while and for with an init rotate (test at the bottom), for (;;) { if (c) break ... (log)
- Inline helpers show as repeated blocks, fresh global address loads mid-function ... (log)
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one, apply to every twin.
- Compiled-out debug code leaves empty loops, unread buffers, empty calls.
- One `igRef<T>` (`include/alchemy/igObject.h`): static `addRef`/`release` ... (log)
- Inline depth: `release` is one level; game chains four (section 2), Alchemy's up to six.
- A materialised bool test (`li v0, 1; movz; bnez`) is a boolean ternary: `inline bool` with ... (log)

### Game code, 2.3-991202-ra_sd
- Emission order (game55): MWCC 2.3 holds back the code of a function that uses a class ... (log)
- Emission order, placement (game81): the releasing declaration must come before the next ... (log)
- Emission order, check (order1): `tools/lane/try.sh` now compares the full-build object's ... (log)
- `func_` names in an `extern "C" { }` block atop the unit ... (log)
- A virtual call is `obj->vtbl[n]`, 8-byte vtable header (first virtual at 0x08).
- Inlined counting: `refCount--` at 0x04, a low-23-bit test before `ig_object_release` ... (log)
- A release before the creating call is written out (`operator=` calls first) ... (log)
- A struct returned by value: `*out = func(...)` ... (log)
- Step tables: `return table[i]();` is a tail call ... (log)
- 2.3 guards each function-local static with a byte (the game's module init) ... (log)
- Inlined later, called earlier: `inline` defined after first use ... (log)
- A `return 0` block after the last case: `break`, one `return 0` after.
- Generated deleting destructors (`addiu v0, this, off; beqz v0` per member, reverse order): ... (log)
- `sqrt` and other libm calls (game50): `include/math.h` declares them inside ... (log)

### Alchemy, 3.0b52
- Warning reports (`func_00167BD0`) are `IG_REPORT_WARNING(flag, format, ...)` from ... (log)
- Per class: `registerClass`, `arkRegister`, `getClassMeta`, `getStaticMeta` ... (log)
- By-value class return: hidden pointer in `a0`, `v0 = 0` ... (log)
- `instantiateVtable`: `new (NULL) T`, vtable read at `_vTablePointerOffset`, `delete`.
- A vtable goes where the first declared virtual is defined (everywhere if none).
- Zeros after `getMeta` are pure virtuals ... (log)
- `if (p) { ...; return true; } return false;` and `if (!p) return false; ...` give different ... (log)
- `igStringRef::operator=(const char*)`: counted-string assignment ... (log)
- Twins: `tools/alchemy_twins.py`; measure on the objdiff base ... (log)
- Counted members: those an `instantiateVtable` constructor zeroes and the destructor ... (log)
- A constructor is out of line only if its class's `instantiateVtable` calls it (or there is none).
- An `instantiateVtable` that calls the base and member constructors out of line ... (log)
- Typed lists and stacks derive from invented templates (`igTDataList<T>` and three more) ... (log)
- Template instances follow a file's functions in reverse order of first use ... (log)
- A bare `INCLUDE_ASM` of a template or inline copy can simply be deleted when the compiled ... (log)
  - The members of class templates come at the file's end ... (log)
  - To get the original order, include the header of the instance that should come last first ... (log)
  - It does not work when the first user is still assembly ... (log)
  - (link3) Copies that sit before their first caller come right before a class block whose ... (log)
  - (link4) The missing `instantiateFromPool` is not the user: written in the siblings' form ... (log)
- Where MWCC 3.0b52 puts a deferred copy ... (log)
  - A template member reached only through vtables goes to the tail. (log)
  - A copy used in the body of a written function goes right after that function ... (log)
  - A qualified call (`TDL<T>::vfunc54()`) that gets inlined ... (log)
  - That block comes out in reverse order of marking.
  - When `vfunc44`'s in-class body uses `TDL<T>::vfunc54()` ... (log)
  - Splitting `igTDataList<T>` into two templates renames the members (`vfunc44__6TDB<c>`) ... (log)
  - tmpl1 found the whole tail. (log)
  - (order3) When one instance's `vfunc44` is emitted mid-unit ... (log)
  - (tmpl4) A virtual defined in its class is deferred like a template copy: it comes out ... (log)
  - Copies after the whole tail come from file-scope objects (order2). (log)
  - (sinit1) Moving a unit's `__sinit` to C: define the globals and delete the tail lines ... (log)
  - (sinit2) `tools/cc.py` does that pairing now. (log)
- Before cutting a unit at an original file boundary (split3), check its string pool. (log)
- `igRef<T>` copies (destructor, `igRef()`) come right after the first function that needs ... (log)
- A tail-call argument in a temp before `move a0, a1`: the parameter's type differs from the ... (log)
- Emission order, PS2 layer (3.0.3-020716, alch249): a function that assigns a struct by ... (log)

## 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code: change a shared one only with the orchestrator ... (log)
- Use the array shapes the code shows; a value used as integer and struct is a union.
- `igMatrix44f`: identity constructor (`0x1D9A20`; out of line `__ct__11igMatrix44fFv`) ... (log)
- `igRef(T*)` counts; `igRef(T*, igTakeReference())` takes over ... (log)
- Release, create, store uncounted: `ref.instantiate(pool)` ... (log)
- Reflection strings give class and field names; asserts and file names give identifiers.

## 7. Tools and workspace
- **Gates:** `bash build/LANE/gates.sh` runs `tools/equiv_check.py`, `behav_check.py` ... (log)
- **Known findings.** print `KNOWN`; a lane proposes `[fp ...]` with proof and a section 2 ... (log)
- **Diagnosis tools:** `build/tools-shared/worker_tools/`, each with a README ... (log)
- **Near-miss diagnosis:** `tools/struct_diag.py --out build/diag` ... (log)
- **Alchemy slot signatures:** in the base header, rerun `tools/alchemy_meta.py` ... (log)
- **Allocator and scheduler dumps:** `python tools/mwdump.py SRC FUNC [--src-override FILE]` ... (log)
- **Repeatable compiles:** mwccps2 2.3 sometimes schedules a tie the other way from the same ... (log)
- **unguard_loop.sh.** : when the image stops matching it puts every guard back ... (log)
- **Workspace:** copy tool folders, never link them. (log)
- **Refused shortcuts:** compiler forks, register pins, toolchain changes, junk statements. (log)
- **stdarg:** `include/stdarg.h`: `va_list` is `char*` ... (log)

### Finding a twin: tools/similar.py
Before writing a function from scratch, look for a matched sibling to start from (similar1):

    python tools/similar.py FUNC [-n 5] [--window]     # closest matched functions of FUNC's region
    python tools/similar.py --index                    # build/similar_index.txt, every untried or guarded game function

The score is 0-100: above about 60 the best match is usually a real sibling, under 40 rarely. (log)
