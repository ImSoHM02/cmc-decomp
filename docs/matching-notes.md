# Matching notes (digest)

Levers, one line each. A line ending in "... (log)" was cut short to keep the digest under its cap, and one ending in "(log)" has more: the full text is in `docs/matching-log.md` under the same section heading (log: docs5-notes, docs6). For other detail, grep the log for the function or phrase.

Compiler, SDK and tool behaviour, by tool: `docs/toolchain.md`.

**Size:** at most 25 KB: one short line per lever, the detail in the log under the lane's name.

*(GC)*: from the owner's GameCube project, unproven for MWCC PS2; replace or delete once checked.

## 1. The gate and what to trust
- Matched only when the unit is marked matching and the build prints the OK line from a fresh marker. (log)
- objdiff pairs functions by name: 100% each can still link in the wrong order; compare symbol order first.
- Masked pool and relocation fields hide wrong literals: compare the bytes.
- The objdiff base object is not the object that links (fprcheck1). (log)
- A bare `INCLUDE_ASM` function can score 100% too (count2): the base object holds a compiled ... (log)
- The splitter can invent relocations from address-like data words (`lui`/`addiu` pairs, `%hi`/`%lo` in data).
- Register-only diffs can hide behaviour (`a < b` and `b < a` can share instructions): run the gates (section 7).
- m2c (`mipsee-mwcc-c++`) gets control flow right, types and grouping wrong, and lacks VU0/COP2 and EE FPU extras (`madd.s`, `adda.s`, `min.s`). (log)

## 2. Compiler and flags
Flags per region and file: the box at the top of `docs/compiler-id.md`; flag rulings: `docs/rulings.md`.
- Flags differ per file; *(GC)* the inline mode showed in the order of read-only literal pools. (log)
- *(GC)* Prototype before use: a math header made a call mangled C++; a missing varargs prototype dropped an instruction.
- 3.0b38 `long` is 64 bits: 32-bit fields need `int`; a library typedef is a config change (`png_uint_32`). (log)
- `-str readonly` puts strings in `.rodata` beside const data and jump tables (zlib, libpng, `game_340C20`). (log)
- Double arithmetic calls Metrowerks routines (`dpadd`, `dpmul`, `fptodp`...).
- Alchemy: 3.0b52; `-flag explicit_zero_data` puts `static int x = 0;` in `.data`. (log)
- `explicit_zero_data` also decides how a local aggregate initialiser with ... (log: clear1)
- Only the 3.0b52 Alchemy units name the flag (`config/cflags.txt`). (log: zdata1)
- With the flag on, the loop comes from placement array value-initialisation (`new (x) T[n]()`). (log: clear2)
- Library code: compile the official file whole; configure through offsets and strings, never code edits. (log)

### Known compiler differences, 2.3-991202-ra_sd
1. **Mostly closed by `promote_cmp` (cpatch6):** narrow compares. (log)
No C spelling gives these: a function missing only on them goes `NonMatching`, its row and `gate_known.txt` entry citing the number. (log)
1. **Mostly closed by `promote_cmp`:** narrow compares. 2.3 compared two operands of one ... (log)
2. **Closed by `usefloatacc`:** float multiply-add, 2.3 `mula.s`/`madda.s`, the game `mul.s` ... (log)
3. Loop induction: 2.3 walks a pointer (or starts an offset with `sll r, zero, 2`); the game adds base to a byte offset in the loop. (log)
4. Short-loop padding: the game pads short loops with `nop`s, the loop branch's slot empty; loop guards differ with it. (log)
5. Epilogue: 2.3 moves `ld $ra` into the gap after `mtc1`, the game leaves `nop`s. (log)
6. Forward branch-likely: 2.3 `bnel` where the game has `beqz`, `nop`, `b` (`file_load_done`; open, may be C). (log)
7. **Closed by `fast_fptosi`:** inline `cvt.w.s` + `mfc1` where 2.3 calls `fptosi` ... (log)
8. **Closed by `hilo_nops`:** `nop`s between `div`/`multu` and `mfhi`/`mflo`. (log)
9. **Closed by `ge_vreg`:** a compare in `$v0`/`$v1` where 2.3-991202 always uses `$at` ... (log)
10. A switch's default block after the cases with a `nop` slot, and a trailing `default: return`. (log)
11. Constructors keeping `this` in a stack slot, reloaded per member (`game_32E630`).
12. An address-taken `s8` parameter stored `sw`, read `lb`.
13. A recursion inlined exactly once ... (log)
14. 4-byte `u8` struct copies loading bytes 3..0 (`colornode_set_color`, `colornode4_set_color`).
15. A low-half mask as `ori 0xFFFF; and` (2.3 `andi`).
16. Unrolling: the game unrolls loops 2.3 keeps (by 8: `func_002AB8F0`, `ai_crit23_value`; `fader_construct`), and keeps one 2.3 unrolls (`script_op_side_copy`). (log)
17. Recursion inlined 5-6 levels (`layer2d_unit_world_matrix`, `layer2d_unit_changed`), the bottom-up inliner too. (log)
18. `a || b` as a value: `sltu; bnel; andi 0xFF` per operand. (log)
19. The original instruction kept after a branch-likely slot fill (`sprite_record_get_corners`).
20. A loaded byte zero-extended to 64 bits (`dsll32`/`dsrl32 0`) before use (`script_op_obj_fade_to`, `layer2d_unit_set_flags`).
21. `nop`s after `mtc1` and between `div.s` and a call (`script_op_obj_scale_to`; recheck it: `script_op_timer_set`'s `nop` went under a one-object view). (log)
22. The second pipeline: `div1`/`mflo1` (`script_op_obj_fit_window`) ... (log)
23. **Not a difference:** `g_script_timer` and `g_script_pos` are one object; a real struct gives the order (`script_op_timer_set`).
24. A constant reused from a case compare's register (`andi a0, v1, 1`, `script_op_4410D0_94`). (log)
25. 0.0f stored from the live compare register (`swc1 $f0`, 2.3 `sw zero`, `script_op_wait_or_button`). (log)
26. **Not a difference:** `g_battle_player` and `D_004906C0` are one object ... (log)
27. **Not a difference:** `D_0049D6A8` and `D_0049D6AC` are one object; a real struct gives the order (`script_op_voice_wait`).
28. **Closed by `ra_reserved`:** the build's compiler reserves `ra` (`k` = 25) ... (log)
29. Short destructor flag (CodeWarrior runtime; log: cwrt3, cwrt4): the runtime's compiler ... (log)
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
- A stripped earlier function changes its unit's pools and codegen; a stand-in for its literals is a listed fakematch only.
- Data objects are 8-aligned (16 from 16 bytes) and end unpadded; the next unit's start shows the gap. (log)
- C `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its image position. (log)
- Game data in C needs `tools/cc.py` to raise alignment; asm after C data starts at the padding; an asm `.sbss` after C small data loses 4-alignment. (log)
- **Data object extents.** splat labels every data address some code or data word names ... (log)
  Folded references (split2): MWCC folds a constant index into the address ... (log)

- **One-object views.** One `extern` struct at the object's first symbol in a shared header ... (log)
- Views: `BattleSound` `g_battle_sound` ... (log: views1)
- The battle state view: `g_battle_player` is `g_battle_state.vars.side`, the 0x54 records' labels `D_004906C0`.. (log)
- `ActorSelection` `g_actor_selection`: the 0x18 bytes after the actors (`current` is `g_current_actor`, `selected` `D_0050323D`). (log)

### Working in a big unit (every Alchemy lane)
A unit's data is assembly pieces until the whole unit is C; C data objects are placed inside them (`docs/building.md` "Data placement"):
- An exact function links from C with its own data (data1): `python tools/unguard.py UNIT REPORT` drops its guard. (log)
- Trying a block (toolsfix8): `bash tools/lane/try.sh UNIT BLOCKS [--keep] [-v]` puts the ... (log)
- A constructor scores 100% only with every virtual of its vtable in ... (log)
- With the last `INCLUDE_ASM` gone, one lane moves the data and drops `NON_MATCHING`.

## 4. Register allocation and scheduling
- Register puzzles: dump the compiler's internals (`tools/mwdump.py`, `Raikaru/mwccps2-debugger`).
- What moves registers: declaration order, point, initialiser, scope; reused or fresh local ... (log)
- **Saved-register order of two locals.** Locals get virtual registers in the order of their ... (log)
- **2.3 register rule: scratch registers follow the pre-allocation order.** (log)
- **2.3 numbering.** Temporaries are numbered in code-selection order above all variables. (log)
- *(GC)* Constant CSE on temporaries only; scheduler ties by opcode class; blocks cut at 100 instructions; conditional code leaves loops of at most 25.
- An unused stack slot is the unused end of a real object: map every offset first. (log)

- **Globals that are one object.** stores to different symbols may swap ... (log)
- `s32 *q = &p->q->v;` loads the base into a volatile and adds into the saved register; a pointer to offset 0 doesn't. (log)
- 2.3 and 3.0b52 stack: larger objects lower; within a size class 2.3 ascends in declaration order, 3.0b52 descends. (log)
- A narrow value both tested raw and widened: `u8 raw = ...; s16 index = raw; u16 slot = index + 0x20; if (raw != 0xFF)` (`script_op_layer2d_free`). (log)
- A `void` function keeps `$v0` live back to its last call (`.end r2` in a dump). (log)
- `or a1, a1, v0` into an argument: `u32 bits = unit->flags; bits |= x; f(unit, bits);`. (log)
- Scheduler ties: deadline, then the order of `--stage before-preallocation-scheduling`. (log)
- The pre-allocation scheduler of the game build always runs in register-pressure ... (log: kdsched1)
- The `li 1; movz` flag rows: the game's flag is numbered like a local declared ... (log: kdsched1)

### Game code, 2.3-991202-ra_sd
- Saved registers follow declaration order: assigned first, declared last takes the highest `$s`; long straight-line builders come out reversed. (log)
- Integer address arguments (`(u32)&o->a`): offset first, the next argument's setup earlier; a function name cast to the parameter type sets `a1` first. (log)
- `void *` member indexed: `((T **)list->data)[i]` (Alchemy lists stay `void *`). (log)
- Table value in the index's register: `index = table[index]`; `s32 bit = (u16)(1 << i); field |= bit;` keeps the `andi`.
- Lookup returning the table value or the argument: two `return`s, `int` argument; a constant in `a3` before a virtual call: a 4th argument. (log)
- Floats: `if (f)`: `c.eq.s f, 0`; `f != 0.0f`, `f == 0.0f`: `c.eq.s 0, f`; decode integers, convert after (`s32 ox = ...; f32 x = ox;`).
- 64-bit: `lo = v & 0xFFFFFFFF`, `hi = v >> 32`; OR chains keep their order. (log)
- Bitfields fill from bit 0 (`u16 lo:6, id:9, hi:1`); read `lhu`, written `sw -1`: a union; a handle used as an index without `andi`: `u32` local. (log)
- Deleting destructor flags (`dsll32`/`dsra32` 16, `blez`): `s32` parameter, `(s16)flags > 0`.
- A local unset on some switch paths takes the replaced parameter's register; an unread parameter in `a1` is passed on. (log)
- `daddiu reg, zero, imm`: a constant set on a `u8`/`u16` local in an if/else chain (a ternary gives `li`). (log)
- `new T(args)`: `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`.
- Stack order "result temp, then the rest in reverse": declare so, returned struct first.
- A reused sub-expression: the assignment in the test, `count < (n = index + 1)`.
- Passed to a call and used after: a second local first (`u32 n = size; p = f(size, a); memset(p, 0, n);`). (log)
- 2.3 emits a jump table only with about 3/4 of the range labelled.
- A 5th argument spilled, copied `lw`/`sw`: a 4-byte class by value; a member copy keeps the word copy. (log)
- `multu`/`srl` pointer difference: `((u32)p - (u32)base) / sizeof(T)`; `abs()` (`stdlib.h`): `neg`/`movz`; a 9th argument: `sd` at `0($sp)`. (log)
- An out-of-line `operator=` from an implicit assignment: a member defined after first use, named in `config/symbol_addrs.txt`. (log)
- Bit setter (`li 1; movz; beqz`, stack word RMW): inline `set(bool on)` called with `(f & m) ? true : false`; multi-bit: `v &= mask; v |= n << 16;`. (log)
- `li v0, 1` in each branch: a `return 1` per branch (one after an if/else fills the last slot).
- Member offset not folded into `%lo` (`addiu base`, `lw 0x130(reg)`): a pointer local, `Actor *actor = &g_board_actors[i];`. (log)
- Arguments in saved registers before an inlined `__divdi3`: locals assigned first.
- Adding to `g_script_pos` with no local `off`: `u8 *op = g_script_data + g_script_pos;`, `g_script_pos += n;`. (log)

### Alchemy, 3.0b52
- Compare register: `x >= K`: `slti v0,v0,K; bnez v0`; `x > K-1`, `if (x < K) { }`: `$at`. (log)
- Declaration order (3.0b52): the first-declared local takes the higher saved register, the opposite of 2.3; assignment order alone does not move it. (log)
- A load kept twice with no store between: a const accessor beside a plain read (CSE merges only loads of the same type). (log)
- A 0/1 ternary on enum constants gives movz; on int it folds to sltu/xori. (DW4_Decomp, CC0) log: refs1
- A small sparse `switch` is a compare chain in reverse case order, bodies in source order.
- Two copies of a block sitting differently: write both out, no helper.
- Field setup reuses one `igMetaField *field`; several fixed-up fields: one typed local each.
- A call taking a header's first word and the header: counted-string release (two arguments).
- `srlv` test of an `unsigned short` field: an `unsigned int` local.
- Interpolation factors are named locals; by-value vector results stay in FP registers when declared, then assigned. (log)
- **FP register numbers.** Same rule as for integers: in one colouring sweep the higher ... (log)
- **Static callees.** When the target keeps `a0`..`a3` (or a copy of an argument) live across ... (log)
- **Delay slots left `nop` where the original has the next block's first instruction.** (log)

- **Null-default delay slot.** 30 unmatched functions (survey below, the `joins.py`; log: nulldef1) ... (log)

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
- **Stack slots: alignment round, then list order; spill slots widen when the variable was a coalesce root (`compiler-id.md` "Stack-slot order (kdframe1)").** (log: kdframe1)
  - 3.0b52 places memory objects top-down, all 1-aligned ones first, then 2, 4, 8 and up. (log)
  - Parameter homes come after the list, in reverse parameter order, and spill slots after that, in vreg order.
  - A spilled variable or parameter takes a home of its own type's size. (log)
  - 2.3 uses the same list and rounds but gives the last object the highest slot.

### Reading a dump

`tools/mwdump_read.py` shows the colouring order, first coloured first; `--sim` reproduces it (`compiler-id.md`; wording: log). (log)
- **The PS2 layer's compiler 3.0.3-020716 has a profile.** Its allocator matches 3.0b52's: k ... (log)
- **3.0.3 pads every fall-through block that ends in a load, and the game never does.** (log)
- **A `lui $at` in a conditional branch's delay slot.** In PCode the instruction just before ... (log)
- **Two argument loads before a call are ordered by the pre-allocation scheduler.** (log)
- **A named local coalesced with the optimiser's copy of its value takes the lower (named) number.** (log)
- **An instruction in a branch slot that both schedulers left in place came from the nop-fill stage.** (log)
- **A loop's pointer local assigned in the test colours by declaration.** (log)
- **Declaration-order sweep.** `python tools/declsweep.py UNIT FUNC BLOCKS [--max N]` tries ... (log)

## 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`; a shared tail is a `goto`. (log)
- `switch`: few cases a compare tree, ranges a range tree, dense cases a jump table; bodies in source order.
- 3.0b52: six consecutive cases make a jump table, five a chain; a function's tables are emitted last switch first. (log)
- Two identical if/else arms are merged and the test dropped; identical case tails never are. (log)
- Loops: while and for with an init rotate (test at the bottom), for (;;) { if (c) break; } keeps it on top. (log)
- Inline helpers show as repeated blocks, fresh global address loads mid-function, or temps numbered as a helper's. (log)
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one, apply to every twin.
- Compiled-out debug code leaves empty loops, unread buffers, empty calls.
- One `igRef<T>` (`include/alchemy/igObject.h`): static `addRef`/`release`, destructor `if (_ptr) release(_ptr);`. (log)
- Inline depth: `release` is one level; game chains four (section 2), Alchemy's up to six.
- A materialised bool test (`li v0, 1; movz; bnez`) is a boolean ternary: `inline bool` with `(_validity & 4) ? true : false`. (log)

### Game code, 2.3-991202-ra_sd
- Emission order, check (order1): `tools/lane/try.sh` now compares the full-build object's ... (log)
- `func_` names in an `extern "C" { }` block atop the unit; shared prototypes in `include/game/*.h`, `__cplusplus` guards. (log)
- A virtual call is `obj->vtbl[n]`, 8-byte vtable header (first virtual at 0x08).
- A release before the creating call is written out (`operator=` calls first); `operator=` adds before releasing; `return obj->ref;` is the copy getter. (log)
- A struct returned by value: `*out = func(...)`; `new`/`delete` of game classes: explicit `func_` calls (`operator_new`; deleting destructor `(p, 1)`). (log)
- Step tables: `return table[i]();` is a tail call; a local array of function names copies a template. (log)
- 2.3 guards each function-local static with a byte (the game's module init); `-sdatathreshold 1` makes both `$gp`-relative. (log)
- A `return 0` block after the last case: `break`, one `return 0` after.
- `sqrt` and other libm calls (game50): `include/math.h` declares them inside `extern "C" { }` under `__cplusplus`, which gives the game's plain `jal sqrt`. (log)

### Alchemy, 3.0b52
- By-value class return: hidden pointer in `a0`, `v0 = 0`; a 4-byte one copies via `lwc1`/`swc1` without a copy constructor (`igResult`). (log)
- `instantiateVtable`: `new (NULL) T`, vtable read at `_vTablePointerOffset`, `delete`.
- A vtable goes where the first declared virtual is defined (everywhere if none).
- Zeros after `getMeta` are pure virtuals; `tools/alchemy_meta.py` keeps `/* hand: <lane> */` headers. (log)
- `if (p) { ...; return true; } return false;` and `if (!p) return false; ...` give different block orders. (log)
- `igStringRef::operator=(const char*)`: counted-string assignment; unnamed igObject slots are `extern "C"` `func_` calls. (log)
- Twins: `tools/alchemy_twins.py`; measure on the objdiff base; a linked non-exact twin shifts the image ("small-data section exceeds 64KB"). (log)
- Counted members: those an `instantiateVtable` constructor zeroes and the destructor releases; others are raw pointers. (log)
- A constructor is out of line only if its class's `instantiateVtable` calls it (or there is none).
- Typed lists and stacks derive from invented templates (`igTDataList<T>` and three more), one per vtable. (log)
- Template instances follow a file's functions in reverse order of first use; one mid-unit stays `INCLUDE_ASM` (`tools/cc.py` drops the weak copies). (log)
  - To get the original order, include the header of the instance that should come last first, before the `alchemy_twins.py` block (238790, 1911B0).
  - Copies that sit before their first caller come right before a class block whose ... (log: link3)
  - The missing `instantiateFromPool` is not the user: written in the siblings' form ... (log: link4)
- Where MWCC 3.0b52 puts a deferred copy (tested on scratch files with the Alchemy flags; log: order1):
  - A template member reached only through vtables goes to the tail. (log)
  - That block comes out in reverse order of marking.
  - When `vfunc44`'s in-class body uses `TDL<T>::vfunc54()`, the instance pairs split: every `vfunc54`, then every `vfunc44` in the reverse order. (log)
  - Splitting `igTDataList<T>` into two templates renames the members (`vfunc44__6TDB<c>`), so it can't link the originals' symbols. (log)
  - Found the whole tail (log: tmpl1). (log)
  - When one instance's `vfunc44` is emitted mid-unit ... (log: order3)
  - A virtual defined in its class is deferred like a template copy: it comes out ... (log: tmpl4)
  - Copies after the whole tail come from file-scope objects (order2). (log)
  - Moving a unit's `__sinit` to C: define the globals and delete the tail lines ... (log: sinit1)
  - `tools/cc.py` does that pairing now. (log: sinit2)
- Before cutting a unit at an original file boundary (split3), check its string pool. (log)
- Emission order, PS2 layer (3.0.3-020716): a function that assigns a struct by ... (log: alch249)

## 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code: change a shared one only with the orchestrator, and re-check dependents.
- Use the array shapes the code shows; a value used as integer and struct is a union.
- `igRef(T*)` counts; `igRef(T*, igTakeReference())` takes over ... (log)
- Release, create, store uncounted: `ref.instantiate(pool)`; counted assignment from an untagged temporary: `igTakeReference take;` (ruling pending). (log)
- Reflection strings give class and field names; asserts and file names give identifiers.

## 7. Tools and workspace
- **Gates:** `bash tools/lane/gates.sh LANE` runs the four checkers; a merge adds no `WARN` or `HIT` missing from `config/gate_known.txt`.
- **Known findings.** print `KNOWN`; a lane proposes `[fp ...]` with proof and a section 2 ... (log)
- **Diagnosis tools:** `tools/mwdump.py`, `struct_diag.py`, `declsweep.py`.
- **Near-miss diagnosis:** `tools/struct_diag.py --out build/diag` ... (log)
- **Alchemy slot signatures:** in the base header, rerun `tools/alchemy_meta.py`, then `worker_tools/toolsfix6/merge_overrides.py` (`docs/building.md`). (log)
- **Allocator and scheduler dumps:** `python tools/mwdump.py SRC FUNC [--src-override FILE]` ... (log)
- **Repeatable compiles:** mwccps2 2.3 sometimes schedules a tie the other way from the same ... (log)
- **unguard_loop.sh.** : when the image stops matching it puts every guard back ... (log)
- **Workspace:** copy tool folders; only the venv is linked (`tools/lane/setup.sh`). Scripts go in files (`python -` hangs).
- **Refused shortcuts:** compiler forks, register pins, toolchain changes, junk statements. (log)
- **stdarg:** `include/stdarg.h`: `va_list` is `char*` ... (log)

### Finding a twin: tools/similar.py
Before writing a function from scratch, look for a matched sibling to start from: `python tools/similar.py FUNC`. (log)
