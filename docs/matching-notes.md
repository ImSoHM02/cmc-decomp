# Matching notes (digest)

Levers, one line each. Detail: grep `docs/matching-log.md` for the function or phrase; its section "docs5" has this digest with lane pointers.

**Size:** at most 25 KB: one short line per lever, the detail in the log under the lane's name.

*(GC)*: from the owner's GameCube project, unproven for MWCC PS2; replace or delete once checked.

## 1. The gate and what to trust
- Matched only when the unit is marked matching and the build prints the OK line from a fresh marker; a possibly stale hash proves nothing.
- objdiff pairs functions by name: 100% each can still link in the wrong order; compare symbol order first.
- Masked pool and relocation fields hide wrong literals: compare the bytes.
- The objdiff base object is not the object that links (fprcheck1). It compiles the unit with `NON_MATCHING` and without the `INCLUDE_ASM` functions; the full build compiles every `INCLUDE_ASM` function as a `nop` placeholder in the same run and leaves guarded drafts out. 2.3 carries state across functions, so the same body can differ between the two: `func_002C7CD0` is exact in the base when `func_002C77C0` is `INCLUDE_ASM`, has `$f13` for `$f12` in the full build, and a 6-word schedule difference in either object once `func_002C77C0` is compiled from C before it (its draft guarded in the base, or bare). `try.sh` now scores a bare block that is exact in the base again in the full-build object, which it compiles only then (EXACT only if both match; "in the full build (objdiff base exact)" otherwise). A body under `#ifdef NON_MATCHING` is never counted as matched, whatever objdiff scores it (orchestrator, fprcheck1; `tools/guarded.py`, used by `score.py` and `progress.py`). `tools/bytes_check.py` compares every 100% function's bytes outside relocation fields (`--full` for the linked objects, `--guarded` lists drafts at 100% still under the guard: their 100% says nothing about the full build).
- The splitter can invent relocations from address-like data words (`lui`/`addiu` pairs, `%hi`/`%lo` in data).
- Register-only diffs can hide behaviour (`a < b` and `b < a` can share instructions): run the gates.
- m2c (`mipsee-mwcc-c++`) gets control flow right, types and grouping wrong, and lacks VU0/COP2 and EE FPU extras (`madd.s`, `min.s`): read the disassembly.

## 2. Compiler and flags
Flags per region and file: the box at the top of `docs/compiler-id.md`; flag rulings: `docs/contributing.md` "Rulings".
- Three toolchains: game and CW runtime (`paddub` moves, `sq` saves, `sd $ra`), Alchemy and zlib/libpng (`daddu` moves, `sq` saves), Sony ee-gcc (`sd` saves).
- Flags differ per file; *(GC)* the inline mode showed in the order of read-only pools. Once proven, stop trying flags.
- *(GC)* Prototype before use: a math header made a call mangled C++; a missing varargs prototype dropped an instruction.
- 3.0b38 `long` is 64 bits: 32-bit fields need `int`; a library typedef is a config change (`png_uint_32`).
- `-str readonly` puts strings in `.rodata` beside const data and jump tables (zlib, libpng, `game_340C20`).
- Double arithmetic calls Metrowerks routines (`dpadd`, `dpmul`, `fptodp`...).
- Carried state (game compiler): after the first runtime-helper call taking `a0`/`a1` in a compiler run (double maths or compare, 64-bit multiply or divide, `dptoli`), later helper calls treat `a0`/`a1` as in use, in later functions and files too. Writing an earlier helper user in C can therefore change a later function of the same unit. Units the original built in that state compile after `tools/warm_up.c` (`config/warm_files.txt`, listed only with evidence); `docs/compiler-id.md` "Carried state".
- Alchemy: 3.0b52 (`addiu` case base); `-flag explicit_zero_data` puts `static int x = 0;` in `.data`.
- Library code: compile the official file whole; configure through struct offsets, missing functions and strings, never code edits.
- Game inline setting: the default; `level=2..8` give the same objects, others lose functions; `level=4` is free and game2's chains (four deep) need it; `game_317E20` has `level=5`.

### Known compiler differences, 2.3-991202-ra_sd
No C spelling gives these: a function missing only on them goes `NonMatching`, its row and `gate_known.txt` entry citing the number. 1-6: `docs/compiler-id.md`. 2, 4, 5, 7, 8 were MIPS backend passes that 2.3-991202 lacks (`usefloatacc`, `padloop`, `dividefix`, `fast_fptosi`, the HI/LO rule); the build's compiler has them since cpatch2-cpatch5.
1. **Mostly closed by `promote_cmp` (cpatch6):** narrow compares. 2.3 compared two operands of one narrow type, or a narrow operand and a fitting constant, without the integer promotions (`sltu`/`sltiu` on a `u8`/`u16`, no re-extension of a parameter); the game promotes as 2.3.3 does, and the build's compiler does too (`compiler-id.md` "Difference 1 (cpatch6)"). C fitted to 2.3's rule needs re-fitting: compare an `int` local (`s32 c = p[i];`) or parameter where a `u8`/`u16`/`s8` one gets a new `andi` or `dsll32`/`dsra32`, write `if (x)` for `if (x != 0)` on a narrow local. Left: `func_0038B4C0`'s second `andi 0xFFFF` (no spelling found, 2.3.3 folds it too) and the switch-bias half (a switch bias as two `addi`), not looked at.
2. **Closed by `usefloatacc` (cpatch5):** float multiply-add, 2.3 `mula.s`/`madda.s`, the game `mul.s`, `mul.s`, `adda.s`, `madd.s`. The build's compiler has 2.3.3's second fusion rule (`compiler-id.md` "Differences 2 and 7").
3. Loop induction: 2.3 walks a pointer (or starts an offset with `sll r, zero, 2`); the game adds base to a byte offset in the loop. Where the game re-does `sll i, 2` (or `i * size`) from the counter each pass in a loop with a call, index with an unsigned value: 2.3 does not strength-reduce it (ind1, after the Monster Hunter 2 decomp, docs/mwcc-matching.md, CC0). Spell it as the ruling orders: an accessor shared by the functions that index the same array (`UnkStage::entryAt(u32)`, `include/game/stage.h`), else `a[(u32)i]` at the use. It does not touch the byte-offset form (the game's `addu base, off` with `off += 4`); those rows stay open.
4. Short-loop padding: the game pads short loops with `nop`s, the loop branch's slot empty; loop guards differ with it. This is 2.3.3's `padloop` pass (loops of up to six instructions padded to seven), which 2.3 lacks: a port, not a byte patch (cpatch3; the experimental port gains 4, not adopted). `nop`s in long loops (`func_0035E540`) are something else; neither 2.3.3 nor 2.4 gives them.
5. Epilogue: 2.3 moves `ld $ra` into the gap after `mtc1`, the game leaves `nop`s. The `nop`s are 2.3.3's `dividefix` pass (`div.s` kept out of delay slots and away from a block's end), which 2.3 lacks (cpatch3; the experimental port gains 7, not adopted).
6. Forward branch-likely: 2.3 `bnel` where the game has `beqz`, `nop`, `b` (`func_002B1F30`; open, may be C).
7. **Closed by `fast_fptosi` (cpatch5):** inline `cvt.w.s` + `mfc1` where 2.3 calls `fptosi`, for a `float` converted to a 32-bit int; a plain `(s32)` cast now gives the game's code (a `double` source or a 64-bit result still calls the runtime).
8. **Closed by `hilo_nops` (cpatch2):** `nop`s between `div`/`multu` and `mfhi`/`mflo`. Not `dividefix`: 2.3.3 turned 2.3's HI/LO hazard rule round (a HI/LO write followed by `mfhi`/`mflo` gets two slots); the build's compiler does the same, 29 functions gained (`compiler-id.md` "Patches").
9. **Closed by `ge_vreg` (cpatch2):** a compare in `$v0`/`$v1` where 2.3-991202 always uses `$at`; the game follows 2.3.3: `x >= K` a general register, `x > K-1` `$at`. The build's compiler has 2.3.3's rule, so spell the compare as the register shows (`>=` for a general register, `>` with K-1 for `$at`); a named compare local stays refused (`contributing.md`). 23 functions gained, five respelled.
10. A switch's default block after the cases with a `nop` slot, and a trailing `default: return`. Not from MH2's switch forms: 2.3 fills the case compare's slot from the target with default first or last (refs1).
11. Constructors keeping `this` in a stack slot, reloaded per member (`game_32E630`).
12. An address-taken `s8` parameter stored `sw`, read `lb`.
13. A recursion inlined exactly once, nothing inlined into the out-of-line copy (`func_0031F830`): the bottom-up inliner, which 2.3 lacks.
14. 4-byte `u8` struct copies loading bytes 3..0 (`func_0031F700`, `func_0031FA20`).
15. A low-half mask as `ori 0xFFFF; and` (2.3 `andi`).
16. Unrolling: the game unrolls loops 2.3 keeps (by 8: `func_002AB8F0`, `func_003C22A0`; `func_002AF270`), keeps one 2.3 unrolls (`func_002F8C10`). 2.3 has no loop unroller; the limits are 3.0-011126's.
17. Recursion inlined 5-6 levels (`func_0031C840`, `func_0031C9C0`), the bottom-up inliner too. `func_0031C840` matches with `-inline level=5`; `func_0031C9C0` can't, 2.3 won't inline it at any depth.
18. `a || b` as a value: `sltu; bnel; andi 0xFF` per operand. With calls as operands 2.3 gives `li 1`.
19. The original instruction kept after a branch-likely slot fill (`func_0031B560`).
20. A loaded byte zero-extended to 64 bits (`dsll32`/`dsrl32 0`) before use (`func_002F8A50`, `func_0031C4C0`).
21. `nop`s after `mtc1` and between `div.s` and a call (`func_002F8950`; recheck it: `func_002FB390`'s `nop` went under a one-object view). Between `div.s` and a call: `dividefix`, as 5 (cpatch3). After `mtc1` in `func_0036E010`: open; 2.3.3 doesn't give it and 2.4 does.
22. The second pipeline: `div1`/`mflo1` (`func_002F9210`), `mult1` (`func_0036A820`, `func_0036A8B0`, `func_0031F830`).
23. **Not a difference:** `D_0048FD98` and `D_0048FD9C` are one object; a real struct gives the order (`func_002FB390`).
24. A constant reused from a case compare's register (`andi a0, v1, 1`, `func_002E2440`). (tried: log)
25. 0.0f stored from the live compare register (`swc1 $f0`, 2.3 `sw zero`, `func_002DFF50`). (tried: log)
26. **Not a difference:** `D_0048FF30` and `D_004906C0` are one object, and a load after a store into an object repeats (`func_002E06D0`, which still misses on its loop).
27. **Not a difference:** `D_0049D6A8` and `D_0049D6AC` are one object; a real struct gives the order (`func_002F77D0`).
28. **Closed by `ra_reserved` (cpatch1):** the build's compiler reserves `ra` (`k` = 25); 9 functions gained. It was colouring that fits `ra` reserved: `func_002F5BE0`, `func_00311C20`, `func_00315820`, `func_00319760`, `func_00322FC0`, `func_0032E6F0`, `func_0032E8A0`, `func_0031D0B0`, `func_0035ED20`, `func_0035E3E0`.
29. Short destructor flag (CodeWarrior runtime, cwrt3/cwrt4): the runtime's compiler re-extends a deleting destructor's hidden flag as 16-bit (`dsll32`/`dsra32`), 2.3 tests it as an `int` (`func_001005F0`, `func_00101370`). `docs/compiler-id.md` "Remaining differences" 29.
30. Exception-specification landing pad (runtime): the original keeps the pad between the call and the epilogue with a branch over it; 2.3 puts it after the epilogue (`__dl__FPv` 0x1004F0, `func_00100590`, `__nw__FUi`). `docs/compiler-id.md` 30.
31. **Closed by `loopinv_reset` (cpatch8):** invariants left in loops that contain a call (a `u8` bound's mask in the loop test, an address from `s8` locals recomputed after a call). 3.0-011126 clears the IR optimiser's invariant marks before its loop motion, so only the back end hoists, and it skips loops with a call; the build's compiler (`-pcrel-lc`) does the same. A narrow local the game never re-extends in such a loop was an `int` (`func_002FAD90`). Constants still leave call-free loops.
32. A load left in a call-free loop: the game loads an invariant member once before the loop (`func_00377180`'s `stateCount`), the build's compiler reloads it each pass. 3.0-011126's back-end loop-invariant pass hoists it with the game's registers; 2.3's refuses every load through a pointer. Closed for loops with no store and no call by the `load_hoist` patch (`-pcrel-lc-bh`, cpatch9, `compiler-id.md` "Load hoist (cpatch9)"); a loop that stores still reloads, as in 3.0-011126's probes.
33. A `nop` after a call block inside a loop (`jal`, `nop`, `nop` before the loop's increment: `func_002ADD50`, `func_002AC3B0`). 3.0b38, 3.0b52 and 3.0-011126 emit it, 2.3.3 and 2.4 do not (kdsurvey1).

## 3. Data and pool layout
- *(GC)* Three or more objects of one section defined earlier share one base anchor. `.bss`: uninitialised globals in reverse definition order, zero-initialised scalars first (conflict: see log).
- Literals are the nearest float; the game's own are short decimals (pi `3.141592f`).
- One short `.rodata` shifts every later displacement (all at 99.9%): check section sizes first.
- A stripped earlier function changes its unit's pools and codegen; a stand-in for its literals is a listed fakematch only.
- Each function and data object has its own section in source order (strings, jump tables after their function); `tools/cc.py` dead-strips unreferenced ones.
- Data objects are 8-aligned (16 from 16 bytes) and end unpadded; the next unit's start shows the gap.
- C `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its image position.
- A unit whose data sits in a generic piece (`data_43AF20`) can't place its switch tables: cut it an `alchemy/UNIT_rodata` piece over the items only its code uses, with the `.rodata` entry in front (tools5, `alchemy_25BE10`).
- Small data (`config/cflags.txt`): game code `$gp`-free but `game_340C20`, `func_003D4F70` (`-sdatathreshold 1`); Alchemy: init flag via `$gp`, `_Meta` pointers in `.bss`.
- Game data in C needs `tools/cc.py` to raise alignment; asm after C data starts at the padding; an asm `.sbss` after C small data loses 4-alignment.
- **Data object extents** (split1). splat labels every data address some code or data word names, so a jump table, struct or array can come out as one label per word (`jtbl_00441020` then `D_00441024`, often from a stray `.word` in another piece). A `size:` attribute in `config/symbol_addrs.txt` (`jtbl_00441020 = 0x00441020; // size:0x1C`) keeps one label over the whole object: references inside it become `symbol + offset`, and a number in data that only looks like an inner address stays a number. Take the extent from the code (the switch bound, the `memset`/copy length), keep the existing name, run `configure.py --split`, and check that no C or matched asm still names an inner label. `tools/split_scan.py` lists candidates.

- **One-object views** (ruling: `contributing.md`, "levers1"; steps: log). One `extern` struct at the object's first symbol in a shared header, `D_` offsets as members, the separate externs gone from every unit using the words. A function taking the address shows the start. An exact function lost in `tools/score.py` means a wrong boundary. If `tools/cc.py`'s address naming moves a fingerprint, say so in the proposal.
- Views, views1: `UnkBattleSound` `D_0049BF58` (4 bytes; signed `sound`, a `u16` member gives `lhu`); `UnkAttack` `D_004FE0E0`..`D_004FE14A` (the four actors, both side states, timer, flags); in `game_3D6B00.c`, `UnkSortTable` `D_0050AAD0` and `UnkStreamSource` `D_0050AAE0`.
- The battle state view: `D_0048FF30` is `D_0048FDE0.vars.side`, the 0x54 records' labels `D_004906C0`.. are `players[n]` members. A member load is not copied forward over a store like a plain global: `func_002DBAB0` needed its `player = side` after the store (views1).
- `UnkActorBlock` `D_00503230`: the 0x18 bytes after the actors (`current` is `D_0050323B`, `selected` `D_0050323D`). `UnkMenuState` `D_004934D0` in `game/shop.h` (`D_004934ED` stays out: its bit views differ per unit). Under a view, loads follow the source operands: `index < unk04` loads `index` first, so write `unk04 > index` where the game loads `unk04` first (`func_0037AD60`). (views1)

### Working in a big unit (every Alchemy lane)
A unit's data is assembly pieces until the whole unit is C; C data objects are placed inside them (`docs/building.md` "Data placement"):
- An exact function links from C with its own data (data1): `python tools/unguard.py UNIT REPORT` drops its guard. A data section with no proved address stops the build ("no address in the original ... used by"): rerun on the guarded source with `--log` (its users stay guarded; a vtable that differs keeps its class's `getMeta`); `bash tools/unguard_loop.sh UNIT REPORT` runs those rounds and the check. Vtables still differing, by class: `handoff/vtables.md` (unguard1). A static shared with a guarded function goes outside the guard. Non-exact code: C in `#ifdef NON_MATCHING`, `#else` the `INCLUDE_ASM`. Game units and `$gp` literals too (log: place2).
- Trying a block (toolsfix8): `bash tools/lane/try.sh UNIT BLOCKS [--keep] [-v]` puts the `//== NAME` C blocks in place of their `INCLUDE_ASM` lines (or, since toolsfix11, of the whole `#ifdef NON_MATCHING` ... `#endif` region when the function already has a guarded body; a name found in neither form stops the run with `TRY FAILED`; an `@head` block goes in whole, skipped only if its exact text is already there), builds the objdiff base object, prints errors and an EXACT / N diff line per block, and restores the source on exit. `--keep` leaves the exact ones in, guarded, for `tools/unguard_loop.sh`, which now splits again by itself when an `INCLUDE_ASM` line names a missing `.s` file.
- A constructor scores 100% only with every virtual of its vtable in `config/symbol_addrs.txt` under the C's name; so does an inline's out-of-line copy the original has.
- With the last `INCLUDE_ASM` gone, one lane moves the data and drops `NON_MATCHING`.

## 4. Register allocation and scheduling
- Register puzzles: dump the compiler's internals (`tools/mwdump.py`, `Raikaru/mwccps2-debugger`).
- What moves registers: declaration order, point, initialiser, scope; reused or fresh local; named local or expression; field re-read or cached; loop form; counter or derived index; operand order; store order; callee prototypes; local types.
- **Saved-register order of two locals (3.0b52, reread2).** Locals get virtual registers in the order of their first assignment in the code, not their declaration. Simplify removes the nodes of degree < k in ascending vreg order, so the local assigned first is coloured last and gets the higher saved register; a node of degree >= k (25) is coloured before all of them. For "target keeps A in s1, B in s2" assign B first: `int index = _timeStack->getCount(); igLongStack* stack = _timeStack;` (the field load is shared). Exact on `vfunc78__17igCommonTraversalFl` and `vfunc7C__6igNodeFP6igNode`.
- **2.3 register rule: scratch registers follow the pre-allocation order (game, reread4).** The allocator colours on the order the pre-allocation scheduler leaves, which keeps code selection's statement order for independent instructions; the post-allocation scheduler then moves loads down to where both builds show them. So a scratch value in a lower register than the game's (`$v1` for `$a0`) means the game's value was live across a point where ours is not: in the game an operand load came earlier in the source than the address chain it now follows. A local initialised with a call is computed at its declaration; split the call result into its own narrow local (`u8 index = func_0032E310(op[0], 0);`) and the derived pointer becomes a call-free statement you can place after the operand loads (`UnkActor *actor = &D_004FEA30[index];` after `u8 slot = op[1]; s32 id = op[4];`, or used once and substituted at its use). Dump evidence (`build/reread4/` in the lane, profile `mwcps2-2.3-991202-ra_sd-k25-ge-hl-df-pl.json`): `func_002D1B50` with the cast inline has `lbu op[1]` after the chain (`v48` -> `$v1`); with the index local it follows the `zext`, interferes with the chain's `$v1` temporaries and takes `$a0`. `func_002DCDD0`: the `op[3]` switch value loaded before the chain holds `$v1`, so the chain takes `$a0`. Exact so: `func_002D1B50`, `func_002D1530`, `func_002DCDD0`, `func_002E2D50` (`s32 index`, then the `id` local, then `actor`). Not the cause in `func_00384200` (the sum's `$a0` needs `op + side` coloured before the sum; an earlier `p = op + side` or `op += side` makes it a named local, coloured last). The same holds for the base pointer: the operand loaded last ends `op`'s life and can share its register (`func_002E61A0`: `z = (s8)op[3]` declared last, `op` and `z` both `$v0`).
- **2.3 numbering (game42 dumps).** Temporaries are numbered in code-selection order above all variables. User locals are numbered in reverse declaration order, so among saved registers the first declared takes `$s0`. Compiler-made variables sit below the user locals and are coloured after them: a pointer local whose initialiser is propagated and re-created by CSE (`op` in `func_00389CB0`, always lowest), a hoisted loop-invariant global (`func_002B5E80`). A float constant shared across branches stays a temporary and is coloured before the locals, even from an `f32 scale = 128.0f;` local (`func_00367350`). Declaration order therefore moves only real user locals.
- *(GC)* Constant CSE on temporaries only; scheduler ties by opcode class; blocks cut at 100 instructions; conditional code leaves loops of at most 25.
- An unused stack slot is the unused end of a real object: map every offset first. Never-read stores are array elements or struct temps.

- **Globals that are one object**: stores to different symbols may swap (a zero store goes first); within one symbol they keep statement order, and a load after a store into it repeats. A store order or reload no statement order gives means one struct. Under a view, `base + off++` loads `off` first: write `base + off; off++;` (`func_002E0CD0`). Pairs proved not one object: log, "Not one object".
- Commutative weight: for `+` and `|`, a multiply, call, `?:` or nested group goes right in any source order; a shift keeps source order; name a product to get it left.
- `s32 *q = &p->q->v;` loads the base into a volatile and adds into the saved register; offset 0 doesn't. Sums keep their grouping: `x + 8 + i * 12` and `x + (i * 12 + 8)` differ.
- 2.3 and 3.0b52 stack: larger objects lower; within a size class 2.3 ascends in declaration order, 3.0b52 descends. `long` is 64-bit on both, so no `int`-against-`long` lever.
- A narrow value both tested raw and widened: `u8 raw = ...; s16 index = raw; u16 slot = index + 0x20; if (raw != 0xFF)`.
- A `void` function keeps `$v0` live back to its last call; a leaf using `$v0` as a temporary returns something (`func_0032E000`, the old value). `worker_tools/regs1/voidscan.py` lists them.
- `or a1, a1, v0` into an argument: `u32 bits = unit->flags; bits |= x; f(unit, bits);`. First operand numbered after the second: reuse the local, `s = p[2] | s;`.
- Scheduler ties: deadline, then the order of `--stage before-preallocation-scheduling`. A local, inline or propagated copy doesn't swap same-deadline argument setups. Register-only miss: `--sim --k 25` first (28).
- Failed, don't retry without new evidence: a store-order search alone, `x -= 4` for `x = x - 4`, a `u8` local before a compare, testing a field and re-reading it, unrolling by trip count, `func_002D1B50` and `func_00373660` by compare or grouping spellings.

### Game code, 2.3-991202-ra_sd
- 2.3 narrowing: `(s16)` directly on a float doesn't narrow, `(s16)(s32)f` does; `s16 v = expr; f32 f = v` drops the extension, `f32 f = (s16)expr` keeps it; `u8 d = s32param; if (d == 0)` tests the unmasked register, `param &= 0xFF;` masks it.
- Saved registers follow declaration order: assigned first, declared last takes the highest `$s`; long builders come out reversed.
- Integer address arguments (`(u32)&o->a`): offset first, the next argument's setup earlier; a function name cast to the parameter type sets `a1` first.
- `void *` member indexed: `((T **)list->data)[i]` (Alchemy lists stay `void *`). Element via a struct pointer: `T *rec = &D->records[i];` first.
- Narrow values: a byte loaded before a byte store, small-constant test or mask RMW: `s32` local; re-masked by the game: `s32` narrowed at the use (`(u16)id == 0x115`); `u16` return no caller masks: `s32`.
- Table value in the index's register: `index = table[index]`; `s32 bit = (u16)(1 << i); field |= bit;` keeps the `andi`.
- `s16` sign-extended into fresh registers: `s32` parameters, `s16` locals; computed `s16` return: `s32`, `return (s16)(...)`; `u8` compared signed: `s32 id = (u8)arg;`.
- A value used twice keeps its register only as a local; stored and passed in one register: `f(x, h->cb = g)`; a global kept and passed to the first call: `meta = G; f(G);`.
- Lookup returning the table value or the argument: two `return`s, `int` argument; a constant in `a3` before a virtual call: a 4th argument.
- Store order follows statements (`a = b = x` stores `b` first); operands in locals: loads, then stores; one-store set-or-mask: `mask |= p->flags; p->flags = mask;`.
- Branches: `x ? p->count : 0` or two `return`s: `beqzl`; a local set in an `if`: `beqz`; `u8 has = p->type ? 1 : 0;`: `li 1; movz; andi`; `x == 0 ? 0 : 1`: `movn`; `x != 0`: `sltu`; `r != 0 ? -2 : 1`: `movz`.
- `bool`: returned `!busy`: `sltu; xori`, a `bool x = !field;` local adds `andi 0xFF`; `sltu/beqzl/andi`: inline `bool` (`a && !b`) in a `u8` local; `!(p == NULL)`: `xor; sltiu; xori`.
- Early returns: `if ((x & m) == 0) return 0;`: `bnez`; `beqz` to the exit, value in its slot: nested `if`s; `b`/`nop` before a shared `return 1`: if/else whose `else` returns; keep the test order.
- Floats: `if (f)`: `c.eq.s f, 0`; `f != 0.0f`, `f == 0.0f`: `c.eq.s 0, f`; decode integers, convert after (`s32 ox = ...; f32 x = ox;`).
- 64-bit: `lo = v & 0xFFFFFFFF`, `hi = v >> 32`; OR chains keep their order. To a 64-bit parameter, `dsrl32` is `(u32)(...)`, `dsra32` plain `int`.
- Bitfields fill from bit 0 (`u16 lo:6, id:9, hi:1`); read `lhu`, written `sw -1`: a union; a handle used as an index without `andi`: `u32` local.
- Deleting destructor flags (`dsll32`/`dsra32` 16, `blez`): `s32` parameter, `(s16)flags > 0`.
- A local unset on some switch paths takes the replaced parameter's register; an unread parameter in `a1` is passed on. No invented initialisers.
- `daddiu reg, zero, imm`: a constant set on a `u8`/`u16` local in an if/else chain (a ternary: `li`).
- `new T(args)`: `mem = op_new(size); obj = mem; if (mem) obj = ctor(mem, ...);`.
- Stack order "result temp, then the rest in reverse": declare so, returned struct first.
- A reused sub-expression: the assignment in the test, `count < (n = index + 1)`.
- A parameter copied to its `$s` after an early return or late across a call: a local cast from another type, before the first test (same-type copies, and a cast repeated at each read, propagate).
- Passed to a call and used after: a second local first (`u32 n = size; p = f(size, a); memset(p, 0, n);`).
- Inline evidence: an argument loaded ahead of tests it has no part in; a repeated `slt; xori; beqz` chain (`Board_isValid`); `idx*4 + base` on a global table.
- 2.3 emits a jump table only with about 3/4 of the range labelled.
- Struct copies member by member (stack bytes, `lwc1`/`swc1` pairs, no padding): member assignments; struct assignment: word loop or loads then stores; `lbu` 1, 2, 3, 0, `or`s, `sw`: `r | g << 8 | b << 16 | a << 24`.
- A 5th argument spilled, copied `lw`/`sw`: a 4-byte class by value; a member copy keeps the word copy.
- `multu`/`srl` pointer difference: `((u32)p - (u32)base) / sizeof(T)`; `abs()` (`stdlib.h`): `neg`/`movz`; a 9th argument: `sd` at `0($sp)`.
- A loop helper called from an inline helper stays out of line (`Bonus_best`): call both; get-or-create branching over the create block: an inline with an early `return`.
- An inline setter: base+offset stores (`holder->ref = p`: address first); a counted member released before its replacement's call: module-local inline on `&member`.
- Script operands: an `s32` local of `(u16)(...)` masks at the definition and at a narrow parameter; `(u8)` on an `s32` index: `andi 0xFF`; `D_0048FD9C` loaded before `D_0048FD40`: `D_0048FD40[D_0048FD9C + n]`; bytes loaded before a call: one local each, in order.
- An out-of-line `operator=` from an implicit assignment: a member defined after first use, named in `config/symbol_addrs.txt`.
- Inline type tests reading the meta after the null test: one inline per class (`UnkGroup_cast`); smart pointer by value: copy constructor `if (object) object->refCount++;`.
- Bit setter (`li 1; movz; beqz`, stack word RMW): inline `set(bool on)` called with `(f & m) ? true : false`; multi-bit: `v &= mask; v |= n << 16;`.
- `li v0, 1` in each branch: a `return 1` per branch (one after an if/else fills the last slot).
- Member offset not folded into `%lo` (`addiu base`, `lw 0x130(reg)`): a pointer local, `UnkActor *actor = &D_004FEA30[i];`.
- Arguments in saved registers before an inlined `__divdi3`: locals assigned first.
- A byte tested `& 0x80`, used `& 0x7F`, no `andi 0xFF`: `s32 code = *op;`; a switch on it scheduled early: `s32 kind = code & 0x7F;` first; a `beq` to a block a `b` skips: one-case `switch`.
- A global loaded after the call it is compared with: `u8 now = f(); if (G != now)`; `dsll32 9; dsrl32 9`: `& 0x7FFFFF`; an `lb` operand: `s8`; halfword to float: `f32` of `(u16)`.
- `D_0048FD40` loaded before `D_0048FD9C`: `u8 *op = D_0048FD40 + D_0048FD9C;`; a `u16` field passed on unmasked: `s32` local; unfolded `+ 0x20`: `s32 slot = (u16)(...) + 0x20;`.
- Adding to `D_0048FD9C` with no local `off`: `u8 *op = D_0048FD40 + D_0048FD9C;`, `D_0048FD9C += n;`. Load order `i, kind, x, z`: declare `i, z, kind, x`. Bit from an operand: if/else `= 1`/`= 0`.

### Alchemy, 3.0b52
- Warning reports (`func_00167BD0`) are `IG_REPORT_WARNING(flag, format, ...)` from `alchemy/igReport.h`: skipped when the site's flag is set, answer 1 is the compiled-out `IG_DEBUG_BREAK()`, answer 2 sets the flag (`li a0,1; beq v0,a0; li v1,2; bne v0,v1; sb a0,flag`).
- `bnez a0` around `b end`, `li v0, 1` in the slot: `if (p == NULL) { return true; } else { return p->f(); }`; other spellings give `beqz`.
- Compare register: `x >= K`: `slti v0,v0,K; bnez v0`; `x > K-1`, `if (x < K) { }`: `$at`. Two variables (alch166): `start > x` and `start <= x` give `sltu at`; `x < start` and `x >= start` a general register.
- Declaration order (3.0b52): the first-declared local takes the higher saved register, the opposite of 2.3; assignment order alone does not move it. An inlined helper's locals count as declared after all of the caller's: a value no declaration order moves may be one. (refs1; DW4_Decomp docs/engine/matching-decomp.md, CC0)
- A load kept twice with no store between: a const accessor beside a plain read (CSE merges only loads of the same type). Two plain reads, or two const ones, share one load. (refs1; DW4_Decomp matching-decomp.md, CC0)
- A 0/1 ternary on enum constants gives movz; on int it folds to sltu/xori. (refs1; DW4_Decomp, CC0)
- daddiu reg, zero, N is a constant assigned to an unsigned narrow variable (bool, u8, u16, or such a parameter reassigned); s8, s16, char, int and a ternary give li. Both compilers. (refs1; Monster Hunter 2 decomp docs/mwcc-matching.md, CC0)
- A small sparse `switch` is a compare chain in reverse case order, bodies in source order.
- Two copies of a block sitting differently: write both out, no helper.
- Field setup reuses one `igMetaField *field`; several fixed-up fields: one typed local each.
- A call taking a header's first word and the header: counted-string release (two arguments).
- `srlv` test of an `unsigned short` field: an `unsigned int` local.
- Interpolation factors are named locals; by-value vector results stay in FP registers if declared, then assigned.
- **FP register numbers (3.0b52, reread3).** Same rule as for integers: in one colouring sweep the higher virtual register is coloured first and takes the lowest free `$f`. What numbers the float values: (1) named locals, by declaration in one list, before everything else; (2) an inline's by-value parameters, which become variables at inlining time, numbered in parameter order, per call in call order, still before all temporaries (an argument used once and evaluated last, the first one, is substituted instead); (3) temporaries and CSE'd repeated loads, in evaluation order, which is right to left for call arguments and `b, a, c` for `a*a + b*b + c*c`. A float-only near miss whose instructions are all right is usually a value numbered as a temporary where the original had it as an inline's parameter (or the reverse): pass the values through the member or helper (`igVec3f::set(a + b * t, ...)`, `igLengthSquared(m00, m01, m02)`). Exact so: `0x1D6E20`, `0x1C9F40`, `0x1CA770`. `0x1D41C0` (set with loads) shows the reverse: y and z as `set`'s parameter variables, x substituted, where the original numbers z < y < x.
- **Static callees (static1).** When the target keeps `a0`..`a3` (or a copy of an argument) live across a `jal` with no saved register, the callee was a `static` function defined earlier in the same file: MWCC tracks the register use of such a callee only. Write it `static` above its callers; `tools/cc.py` (`export_static_functions`) gives its symbol the original global name. `func_0017F650`, `func_0017F6D0`, `func_0017F750` (the igElfFile byte swaps). The export idea is from the Monster Hunter 2 decomp (`tools/mwcc_cc.py`, CC0).
- **Delay slots left `nop` where the original has the next block's first instruction (dslot2).** This is a whole-function switch, not a local one. If the post-allocation branch optimiser changes anything in the function (a branch to a block that is only `b L` retargeted to `L`, a `b` to the next block removed, or a single-successor block merged with its single-predecessor successor), the filler loses its predecessor lists and pulls from no fall-through or join block anywhere in the function. Look for the source shape that makes such a block, usually a `c ? p : NULL` ternary or `&&` value, and spell it like its neighbours (if/return). `tools/fillprobe.py SRC FUNC LOG` prints `CHANGE` lines and `pred-edges=0` when this happens. igTextureInfo 0x54 went from 231 to 37 diffs. A switch with a non-empty default: written first is one such shape: it removes a jump to the next block (pred-edges=0), and the slot then gets a copy of the target's first instruction with the original left behind. (refs1; MH2 mwcc-matching.md "Delay slots", CC0; MH2's empty slots are at -O3,p only)

- **Null-default delay slot (3.0b52, nulldef1, nulldef2; lever found).** 30 unmatched functions (survey below, nulldef1's `joins.py`) have `bnez s, join` with the fall-through's `lui at, %hi(D_003F0408)` in the slot. The filler (dslot2) only tries the fall-through when step 1 *refuses* the join head (flags `0x48000106`: `jal`, loads, branches, `jr`; or the head's register live out of the branch block). A head it merely cannot copy (`lui %hi` with a two-predecessor join) gives a `nop` instead. So at fill time the original's join head was refused even where the target shows a plain `lui a3`/`lui t0`/`daddu a0` there (12 of 30). Where the target join head is a `jal`/`lw`/`b`/`bnez`/`jr` (18 of 30), ours has an argument move or `lui` scheduled ahead of it (func_00165E70: target `jal; daddu a0,s3` in the slot, ours `daddu a0,s3` first). fillprobe on func_00166EC0 (no optimiser `CHANGE`, 13 edges, blocks filled in list order B0..B9): join B4 `lui r7` fl `02000000`, `live -> 0`, `ftcheck -> 1`, moved into the slot. Shapes probed, none changes the decision: the if-form, `getString()` (alch323), a module inline taking all four arguments (`enumOf(s, v, m, f)`: identical), the format in a local declared first (the `lui a3`/`addiu` go into the branch block and fill the slot from there), the ternary at the call, an if/else with a field re-read and an inline returning a ternary (all three: `beq` to the default with an empty `b` fall-through, the 31-diff shape). nulldef2: the two sets are plain physical-register liveness. `0x4BB3E0` (called by the filler after every move or copy) allocates per class four bit vectors per block (`0x4BAED0`: +0 use, +4 def, +8 live-in, +0xC live-out), fills use/def from the operand flags (`0x4BAFE0`: bit 1 use, bit 2 def), seeds the exit block's use set from the list at `0x58ACC0`, and solves in = use | (out & ~def), out = union of the successors' in (`0x4BB140`). So a join head that writes a register is never live there, and no C shape makes the plain `lui a3` heads count as live. The real lever is step 1's other refusal: an **empty join block** (head `-`) sends the filler straight to the fall-through. `const char* text = obj->_buffer; f(text == NULL ? D_003F0408 : text, ...)` gives it: the default arm is laid out first, the copy arm `= text` coalesces to nothing and is the `bnez` target, and its `b` over the empty block disappears (func_00166EC0, func_00166FA0 exact; `if (text == NULL) s = D_003F0408; else s = text;` probes the same). `text ? text : D_003F0408`, `if (!text) s = D_003F0408; else s = text;`, getString() and the if-form all put the copy arm first or have no empty block. 3.0b50 compiles the old form like 3.0b52; 3.0.1b44/b51/b74 lay the function out differently (`beqz`). nulldef3: the lever carries to every join kind tried so far: `lui` heads (func_00167F50, init), a `jal` head (func_00165E70: `daddu a0` goes back into the `jal` slot), a `beqz` head with the target's extra `b join; lw` (igMemoryPoolInfo `vfunc5C`), two sites in one function (igMemoryPoolContextInfo `vfunc60`), a `jal strcmp` head inside a loop (func_0014AD20), and func_0013D250, where the target keeps `nop` in the slot (the getString() form put the join's `move a0` there). nulldef4: it also covers `lw` heads (func_0013E300, func_0013E490), `lb` heads with the copy arm in the slot (func_0016AF50, four sites on one local) and a `jr` head with a `b` fall-through (func_00167980, `return text == NULL ? D_003F0408 : text;`); no join kind has failed so far. nulldef5: `lui` heads again in loops and in a call whose two arguments select the same `text` (func_0013E5B0), with an argument read into a local before the select when the target loads it in the join's delay slot (func_00200050, func_0013E5B0). nulldef6: `jal` heads three times in one loop (one `text` local per branch, func_002196D0) and an `addiu` (sret argument) head (igIniShaderFactory vfunc64), both exact on the first try; in func_0013E110 the lever fixed the first strcmp, the rest is v0/v1 colouring. nulldef7: a `lw` head again (func_00188930, the folder from the registry; exact with the fail arm first in its fioOpen loop and `strlen(found) > 0xFB` for the target's `sltiu at`), and the select as an `igStringRef` constructor argument (func_00188020: the select itself exact, the rest is the inlined appends' s1/s3 colouring). nulldef8: `jal` heads in a loop again (func_00167610, `strcmp` and func_0016B5B0) and `lw` heads into a local the tail stores (func_00189B90): the selects exact in both; neither function is whole (an igRef return copy, the append colouring).

| function | unit | target fall-through | target join head |
|---|---|---|---|
| func_00135790 | alchemy_1169E0 | `b .L00135E6C` | `daddu $v1, $a0, $zero` |
| func_0013E110 | alchemy_1169E0 | `lw $a0, %lo(D_003F0408)($at)` | `lui $a1, %hi(D_00429B00)` |
| func_0013E300 | alchemy_1169E0 | `lw $a2, %lo(D_003F0408)($at)` | `lw $a1, 0x8($s0)` (done, nulldef4) |
| func_0013E490 | alchemy_1169E0 | `lw $a2, %lo(D_003F0408)($at)` | `lui $t0, %hi(D_00427ED0)` (done, nulldef4) |
| func_0013E5B0 | alchemy_1169E0 | `lw $t0, %lo(D_003F0408)($at)` | `lw $a1, 0x18($s2)` (done, nulldef5) |
| func_001475F0 | alchemy_1169E0 | `lw $a0, %lo(D_003F0408)($at)` | `jal strlen` |
| func_0014AD20 | alchemy_1169E0 | `lw $a0, %lo(D_003F0408)($at)` | `jal strcmp` |
| func_00165CD0 | alchemy_1169E0 | `lw $a2, %lo(D_003F0408)($at)` | `daddu $a0, $s4, $zero` (done, nulldef5) |
| func_00165E70 | alchemy_1169E0 | `lw $a1, %lo(D_003F0408)($at)` | `jal func_0016B5B0` |
| func_00166360 | alchemy_1169E0 | `lw $s1, %lo(D_003F0408)($at)` | `lui $at, %hi(D_00470A60)` |
| func_00166EC0 | alchemy_1169E0 | `lw $a0, %lo(D_003F0408)($at)` | `lui $a3, %hi(D_004299E8)` |
| func_00166FA0 | alchemy_1169E0 | `lw $a0, %lo(D_003F0408)($at)` | `lui $a3, %hi(D_004299E8)` |
| func_00167610 | alchemy_1169E0 | `lw $a0, %lo(D_003F0408)($at)` | `jal strcmp` |
| func_00167980 | alchemy_1169E0 | `b .L001679C8` | `jr $ra` (done, nulldef4) |
| func_00167F50 | alchemy_1169E0 | `lw $s0, %lo(D_003F0408)($at)` | `lui $a1, %hi(D_0042B1D8)` |
| func_0016AF50 | alchemy_1169E0 | `lw $a2, %lo(D_003F0408)($at)` | `lb $a0, 0x0($a2)` (done, nulldef4) |
| func_0016B2D0 | alchemy_1169E0 | `lw $a1, %lo(D_003F0408)($at)` | `jal func_0016ACE0` (done, nulldef4) |
| func_00188020 | alchemy_1169E0 | `lw $s0, %lo(D_003F0408)($at)` | `bnez $s0, .L001881CC` |
| func_00188930 | alchemy_1169E0 | `lw $s1, %lo(D_003F0408)($at)` | `jal strlen` (done, nulldef7) |
| func_00189B90 | alchemy_1169E0 | `lw $s0, %lo(D_003F0408)($at)` | `b .L00189E7C` |
| vfunc5C__16igMemoryPoolInfoFP10igRegistryPCc | alchemy_1169E0 | `b .L0015A294` | `beqz $a3, .L0015A30C` |
| vfunc60__23igMemoryPoolContextInfoFP10igRegistryi | alchemy_1169E0 | `lw $a2, %lo(D_003F0408)($at)` | `lui $t0, %hi(D_00427ED0)` |
| init__23igPsx2ControllerManagerFP8igWindow | alchemy_18D5C0 | `lw $s2, %lo(D_003F0408)($at)` | `lui $a1, %hi(D_0042F520)` |
| func_00200050 | alchemy_1DDC30 | `lw $a1, %lo(D_003F0408)($at)` | `jal func_002082C0` (done, nulldef5) |
| func_00214EE0 | alchemy_1DDC30 | `lw $a1, %lo(D_003F0408)($at)` | `jal func_0016B5B0` |
| func_00215EA0 | alchemy_1DDC30 | `lw $s4, %lo(D_003F0408)($at)` | `bnez $s4, .L00216EB0` |
| func_002196D0 | alchemy_1DDC30 | `lw $s0, %lo(D_003F0408)($at)` | `daddu $a0, $s2, $zero` (done, nulldef6) |
| func_00219A80 | alchemy_1DDC30 | `lw $s1, %lo(D_003F0408)($at)` | `bnez $s1, .L0021A080` |
| func_0021B450 | alchemy_1DDC30 | `lw $a2, %lo(D_003F0408)($at)` | `addiu $a0, $sp, 0x7C` (done, nulldef5) |
| vfunc64__18igIniShaderFactoryFv | alchemy_1DDC30 | `lw $a2, %lo(D_003F0408)($at)` | `addiu $a0, $sp, 0x40` (done, nulldef6) |

### Reading a dump

`tools/mwdump_read.py` shows the colouring order, first coloured first; `--sim` reproduces it (`compiler-id.md`; wording: log). In one sweep the higher virtual register gets the lower register; **one neighbour more or less can swap two registers** (`func_0032E6F0`). `k` is 25 for 3.0b52 and, it seems, the game, 26 in 2.3: `--sim --k 25`. Numbers: arguments, named locals by declaration, inner blocks, temporaries; a plain `T *p = arg;` is propagated: no lever.
- **A `lui $at` in a conditional branch's delay slot (dslot1, 3.0b52 dumps).** In PCode the instruction just before a branch is its slot. A global's `lui r1` gets there in the nop-fill stage (between `after-postallocation-scheduling` and `after-nop-fill`), which can pull the first instruction of the fall-through block up (`func_001466F0`: B1's `lui` goes before B0's `beq`). The scheduler doesn't put it there. Rule not found yet: in the igTextureInfo 0x54 trial the call block and the join both start with `lui r1` at that stage, and the filler still puts `nop`. Of the 139 matched pulls, only 1 follows a `lw rX,N($sp)` test, and all six open cases (alch179) follow an igRef re-read (`matching-log.md` "## dslot1").
- **Two argument loads before a call are ordered by the pre-allocation scheduler (dumpprof9).** `func_00338D70` and its exact twin `func_00338C80` reach that stage with the same `unkFA` call block (`lw r4,D_00486518; lw r6,0xc0(r32); jal`, both loads earliest 0, deadline 0, height 7); the tie goes to `a2` first in C80 and `a0` first in D70, the post-allocation scheduler keeps that order, and the nop-fill stage then moves the first of the two loads to just before the `jal`, into its slot (C80 `a2`, as the game; D70 `a0`). Not the allocator: both are physical before colouring.
- **A named local coalesced with the optimiser's copy of its value takes the lower (named) number (game100).** A local read in later blocks gets a copy temp (`qmove rN, value` beside `qmove rLocal, value`); when the first block also reads the named local, the two coalesce and colour late. Assigning it where it is first used (`objs[n = code[pos]]`, `func_002F4370`) leaves only the copy, numbered after the block's other temps.
- **An instruction in a branch slot that both schedulers left in place came from the nop-fill stage (game102).** It moves a free instruction of the block (here an `addiu` whose result is only used in a later block) down into the closing branch's slot unless a later instruction redefines its source register; the game's copy stays put when the colouring reuses that register for a later load (`func_002F3DA0`: base `a0`, then `lbu a0, 0xA0(a0)`). Compare the `after-postallocation-scheduling` and `after-nop-fill` stages before blaming the scheduler.
- **A loop's pointer local assigned in the test colours by declaration (game105, 2.3 warm).** In `func_002E1860`, `UnkActor *actor = &arr[i]; if (actor->flags & 1)` uses the optimiser's copy (numbered below every named local); `if ((actor = &arr[i])->flags & 1)` uses the named vreg, and named locals are numbered in reverse declaration order (first declared highest, coloured first, lowest `s` register), so moving the declaration sets its register. Same fix in `func_00389900`.

## 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`; a shared tail a `goto`. Probe shapes in a ten-line file.
- `switch`: few cases a compare tree, ranges a range tree, dense cases a jump table; bodies in source order.
- 3.0b52: six consecutive cases make a jump table, five a chain; a function's tables are emitted last switch first. (refs1; MH2, CC0)
- Two identical if/else arms are merged and the test dropped; identical case tails never are. (refs1; MH2, CC0)
- Loops: while and for with an init rotate (test at the bottom), for (;;) { if (c) break; } keeps it on top. b52 counts i != 0 down with bgtz on s32 and bnez on u32; 2.3 uses bnez for both. (refs1; MH2, CC0)
- Inline helpers show as repeated blocks, fresh global address loads mid-function, or a helper's temp numbering; a module-local helper only with that evidence.
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one, apply to every twin.
- Compiled-out debug code leaves empty loops, unread buffers, empty calls.
- One `igRef<T>` (`include/alchemy/igObject.h`): static `addRef`/`release`, destructor `if (_ptr) release(_ptr);`. `igObjectRef ref = f(); return ref;`: temporary, copy, `v0 = 0`.
- Inline depth: `release` is one level; game chains four (section 2), Alchemy's up to six.
- A materialised bool test (`li v0, 1; movz; bnez`) is a boolean ternary: `inline bool` with `(_validity & 4) ? true : false`.

### Game code, 2.3-991202-ra_sd
- Emission order (game55): MWCC 2.3 holds back the code of a function that uses a class template member (any `igRef` user) until the next file-scope declaration that is not a function definition (an extern variable, a prototype, a typedef, a struct, a braced `extern "C" { }`, or two `;` in a row; one `extern "C"` declaration or one `;` is not enough). When a neighbour of an `igRef` user is decompiled, put the next function's declarations just before it, or the user comes out late and `unguard_loop.sh` reports "out of address order".
- Emission order, placement (game81): the releasing declaration must come before the next `INCLUDE_ASM` line as well as the next C function, because mwccgap's placeholders count as functions; placed after a placeholder, the held-back body lands behind that assembly and the full build fails while `unguard.py`'s address-order check (objdiff base objects have no assembly) still passes. Put a braced `extern "C" { ... }` with a prototype the unit needs right after the function.
- `func_` names in an `extern "C" { }` block atop the unit; shared prototypes in `include/game/*.h`, `__cplusplus` guards.
- A virtual call is `obj->vtbl[n]`, 8-byte vtable header (first virtual at 0x08).
- Inlined counting: `refCount--` at 0x04, a low-23-bit test before `func_0015F5D0`; a class with a destructor used as a local: out-of-line destructor, dead-stripped.
- A release before the creating call is written out (`operator=` calls first); `operator=` adds before releasing; `return obj->ref;` is the copy getter.
- A struct returned by value: `*out = func(...)`; `new`/`delete` of game classes: explicit `func_` calls (`func_0014F420`; deleting destructor `(p, 1)`).
- Step tables: `return table[i]();` is a tail call; a local array of function names copies a template.
- 2.3 guards each function-local static with a byte (the game's module init); `-sdatathreshold 1` makes both `$gp`-relative.
- Inlined later, called earlier: `inline` defined after first use; its copy (binding 13) keeps callers `NON_MATCHING` until `tools/cc.py` rebinds it; no `-inline auto`.
- A `return 0` block after the last case: `break`, one `return 0` after.
- Generated deleting destructors (`addiu v0, this, off; beqz v0` per member, reverse order): `obj->ref.~igRef();` each; a struct with an `igRef` declares a constructor.
- `sqrt` and other libm calls (game50): `include/math.h` declares them inside `extern "C" { }` under `__cplusplus`, which gives the game's plain `jal sqrt`. Before, its C++-linkage `double sqrt(double)` (pulled in through `game/actor.h` -> `alchemy/igTypes.h`) was the first declaration, and 2.3 kept that linkage for every later `extern "C"` redeclaration (`sqrt__Fd`). Products in double are `(f64)a * a` (two `fptodp` per square); `sin(phi / 2.0f)` three times is one CSE'd `phi / 2.0f`.

### Alchemy, 3.0b52
- Warning reports (`func_00167BD0`) are `IG_REPORT_WARNING(flag, format, ...)` from `alchemy/igReport.h`: skipped when the site's flag is set, answer 1 is the compiled-out `IG_DEBUG_BREAK()`, answer 2 sets the flag (`li a0,1; beq v0,a0; li v1,2; bne v0,v1; sb a0,flag`).
- Per class: `registerClass`, `arkRegister`, `getClassMeta`, `getStaticMeta`, `arkRegisterFields`, `instantiateVtable`, `instantiateFromPool`; statics (`IG_DECLARE_META`) mangle without `S`.
- By-value class return: hidden pointer in `a0`, `v0 = 0`; a 4-byte one copies via `lwc1`/`swc1` without a copy constructor (`igResult`).
- `instantiateVtable`: `new (NULL) T`, vtable read at `_vTablePointerOffset`, `delete`.
- A vtable goes where the first declared virtual is defined (everywhere if none).
- Zeros after `getMeta` are pure virtuals; `tools/alchemy_meta.py` keeps `/* hand: <lane> */` headers.
- `if (p) { ...; return true; } return false;` and `if (!p) return false; ...` give different block orders.
- `igStringRef::operator=(const char*)`: counted-string assignment; unnamed igObject slots are `extern "C"` `func_` calls.
- Twins: `tools/alchemy_twins.py`; measure on the objdiff base; a linked non-exact twin shifts the image ("small-data section exceeds 64KB").
- Counted members: those an `instantiateVtable` constructor zeroes and the destructor releases; others are raw pointers.
- A constructor is out of line only if its class's `instantiateVtable` calls it (or there is none).
- An `instantiateVtable` that calls the base and member constructors out of line (`jal` per member, `a0 = s0 + offset`) needs those members as `igRef<T>` (or `igVec4f`, `igMatrix44f`) in the header: with them MWCC 3.0b52 calls every one out of line and emits the copies after it in the original's order; with raw pointers it inlines the base chain (ctor1: igPlanarShadowShader; the same for igCommonTraversal matches its ivt but moves registers in func_00209080, which reads `_attrStack`).
- Typed lists and stacks derive from invented templates (`igTDataList<T>` and three more), one per vtable.
- Template instances follow a file's functions in reverse order of first use; one mid-unit stays `INCLUDE_ASM` (`tools/cc.py` drops the weak copies).
- `igRef<T>` copies (destructor, `igRef()`) come right after the first function that needs them, callees first, even when that function inlines every call; an original file emits each once. All copies have the same bytes, so name one by what our C emits there (`.mwcats_` section order, `build/refcopy1/cand.py`), drop its `INCLUDE_ASM`, and the extra weak copies go `.dead`. Groups after a class's last function (`arkRegisterFields`, `getClassMeta`) are not emitted by our C. (log: refcopy1)
- A tail-call argument in a temp before `move a0, a1`: the parameter's type differs from the field's (enum, `unsigned int`); address-argument registers follow the parameter list.
- Emission order, PS2 layer (3.0.3-020716, alch249): a function that assigns a struct by value (`*(Ps2GifTag*)start = D_003F8F40;`, a bitfield `Ps2Half` copy) is held back, like 2.3's `igRef` users, until the next file-scope declaration that is not a function definition or the next `INCLUDE_ASM` stub, and held functions come out in reverse order (`build/alch249/ordtest.c`: plain, loop, branch, float and division functions are not held); put an extern the next function needs right after each such function (`func_00246C40`/`DA0`/`ED0`, `func_00261580`).

## 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code: change a shared one only with the orchestrator; re-check dependents.
- Use the array shapes the code shows; a value used as integer and struct is a union.
- `igMatrix44f`: identity constructor (`0x1D9A20`; out of line `__ct__11igMatrix44fFv`), copy constructor and `operator=` (`0x1D9F90`); a local at the identity call; `m = f()` for a by-value return. No identity call: `float m[4][4]` with a cast. A stack actor calls its own constructor.
- `igRef(T*)` counts; `igRef(T*, igTakeReference())` takes over (a local from a creating call; 3.0b52 stores the tag's zero byte, in a call's delay slot); getters and casts count.
- Release, create, store uncounted: `ref.instantiate(pool)`; counted assignment from an untagged temporary: `igTakeReference take;` (ruling pending).
- Reflection strings give class and field names; asserts and file names give identifiers.

## 7. Tools and workspace
- **Gates:** `bash build/LANE/gates.sh` runs `tools/equiv_check.py`, `behav_check.py`, `defuse_check.py`, `data_check.py`; a merge adds no `WARN` or `HIT` (`tools/README-gates.md`).
- **Known findings** (`config/gate_known.txt`) print `KNOWN`; a lane proposes `[fp ...]` with proof and a section 2 number.
- **Diagnosis tools:** `build/tools-shared/worker_tools/`, each with a README; `toolsfix4/vslots.py` checks Alchemy header slots.
- **Near-miss diagnosis:** `tools/struct_diag.py --out build/diag` (venv Python; `--function NAME`, `--selftest`): `index.md` lists class, known numbers, one-object candidates (23, 26, 27: fixable in C, section 3) and levers. Skip the `known` classes; start from `register only` and `structural`. Never a gate.
- **Alchemy slot signatures:** in the base header, rerun `tools/alchemy_meta.py`, then `worker_tools/toolsfix6/merge_overrides.py` (`docs/building.md`).
- **Allocator and scheduler dumps:** `python tools/mwdump.py SRC FUNC [--src-override FILE]` (worktree root), then `python tools/mwdump_read.py DUMP` (`--stage before-register`, `--sched`, `--sim --what renum:v32:v33 --target v32=s0,v33=s1`). Needs a C body behind `NON_MATCHING` (a scratch file will do). Reading: section 4. It does not apply the warm-up: for a unit in `config/warm_files.txt`, pass a `--src-override` file that holds `tools/warm_up.c`'s function and then the unit (game104).
- **unguard_loop.sh** (tools5): when the image stops matching it puts every guard back, retries several functions one at a time and prints `kept guarded NAME: why` for each left guarded.
- **Workspace:** copy tool folders, never link them. Scripts in files (`python -` hangs), sources with `newline=""`, no stdlib-like script names.
- **Refused shortcuts:** compiler forks, register pins, toolchain changes, junk statements. Output-neutral instrumentation is fine.
- **stdarg (rename4):** `include/stdarg.h`: `va_list` is `char*`; `va_start(ap, last)` is `__builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)`; the `>= 8 ? 0 :` order gives the game's `slti v0`/`bnez` (the `< 8 ?` order gives `slti at`/`beqz`). `va_arg(ap, type)` is `(*(type*)(((ap) += 8) - 8))` (alch264, from igPsx2File::vfunc70: the game reads `lw a2,-8(s4)`, the slot start; the old `[-1]` form read `-4` for a 4-byte type, which was also wrong on little-endian).
