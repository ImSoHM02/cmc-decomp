# Compiler study kd20: differences 20, 15, 25 and 34

Written 2026-12-01 from `4967bdb5` (log: kd20). A study only: no compiler, `src/`, `config/` or `tools/` file changed. Any port proposed here goes to the owner first.

Probes were compiled with the game's flags (`-O4,p -sdatathreshold 0 -lang c++ -Cpp_exceptions off`), one build at a time, on 2.3-991202, the game build (`2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3`), 2.3.3-000906, 2.4-001213, 3.0-011126, 3.0.1-020123, 3.0.3-020716, 3.0b38, 3.0b50, 3.0b52 and 3.0.1b44, b51, b74, b75, b87, b95 and b103 (not every probe on every build; the tables say which). Compiler addresses are virtual addresses in each build's `mwccps2.exe`. Dump stages are `tools/mwdump.py` stage names on the game build. Function counts come from `tools/kindscan.py --report` on this tree; "only" means no other strict kindscan difference (19 is advisory), an upper bound as in the study of difference 22 (`compiler-study-kd22.md`).

In short: 15 and 25 are one mechanism, the IR common-subexpression pass of 2.4/3.0-011126 treating constants as common subexpressions. 20 is a rule of 2.3's peephole pass that the game's compiler did not apply. 34 is 2.x's if-conversion after register allocation, which every 3.0 build restricts to arms that are plain moves. For 20 a C spelling gives the game's code on the current compiler (needs a ruling); 15, 25 and 34 have none.

## Difference 20: a loaded value zero-extended to 64 bits

### What the game does

`script_op_board_set_alpha`, `script_op_obj_fade_to` and the other script ops: `lbu a1`, `dsll32 a1, a1, 0`, `dsrl32 a1, a1, 0`, `andi a1, a1, 0xFF`, the byte passed on as a `u8` argument. `layer2d_unit_set_flags` (mode < 0): `lw v1, 0x48(s1)`, `dsll32`, `dsrl32`, `sw v1, 0x48(s1)`. `color_fade_to` re-reads byte 3 the same way before storing it. Every one of these is a 32-bit unsigned value converted to a 64-bit type (`long` is 64 bits in MWCC PS2) and back.

### Which builds emit it

No build does, from any cast spelling. `(u64)op[0]`, `(unsigned long)op[0]`, `(u64)(u32)op[0]`, a `u64` or `unsigned long` local, an inline function with a `u64` parameter, a 64-bit bit-field and `| 0`, `* 1`, `>> 0`, `/ 1` on the 64-bit value all compile to a bare `lbu` (or `lw`, `sw`) on every build tried. 3.0.1b74 and b75 give `lwu`, `dsll32`, `dsra32` for `u->flags = (u64)u->flags`, which is not the game's code either.

### Where 2.3 drops it

At `-O0` the game build emits the game's sequence for `(u64)(u32)op[0]`: `lbu`, `andi 0xFF`, `dsll32`, `dsrl32`, `andi 0xFF`. At `-O1` and above it is gone. `#pragma peephole off` at `-O4,p` brings it back, and a dump shows where: after code selection the function has `lbu r34`, `zext r35, r34, 8`, `zext r36, r33, 0x20`, `zext r37, r36, 8`; after the peephole pass (stage `after-macro-expansion-b`) only the `lbu` is left. For `unsigned long t = u->flags; u->flags = t;` code selection gives `lw`, `zext 0x20`, `sw`, and the peephole turns the pair into `lwu`. So the peephole of 2.3-991202 (`0x49ed50`, called at `0x433d3c`) has two rules the game's compiler did not apply here:

- a `zext 0x20` (the `dsll32`/`dsrl32` macro) of a value already known to be zero-extended (`lbu`, `lhu`, `zext 8`) becomes a move, and a later `zext 8` of that value is dropped too;
- `lw` followed by `zext 0x20` of its result becomes `lwu`.

The game does have `lwu` (`script_op_money_after_pay`, exact: `lwu` of `g_money` in a 64-bit subtraction), so the second rule, or code selection's direct `lwu` for a 32-bit load used as 64 bits, exists in some form. The game keeps the first `andi 0xFF` after `lbu` dropped, as 2.3 does. Every public build folds both shapes, so the game's peephole is neither 2.3's nor any later one's on this point; no other build to copy a rule from was found.

### A C lever (needs a ruling)

Writing the zero-extension as shifts gives the game's code on the current compiler, because the peephole only knows the `zext` macro:

- `(u8)(((unsigned long)op[0] << 32) >> 32)` (the cast because the in-tree prototype takes `s32`) makes `script_op_board_set_alpha` exact in the objdiff base object (try.sh, guarded block);
- `u8 a = ((unsigned long)op[1] << 32) >> 32;` with `u16 b`, `u16 c` locals makes `script_op_obj_fade_to` exact in the base object;
- `unsigned long t = (s32)u->flags; t = (t << 32) >> 32; u->flags = t;` gives `layer2d_unit_set_flags`'s `lw`, `dsll32`, `dsrl32`, `sw` in a probe (a plain `unsigned long t = u->flags` gives `lwu`).

The shift pair is a no-op on the value, written to get the instructions, so it sits close to the refused no-op casts; the orchestrator rules on it. If it is refused, these functions stay guarded with `kind: compiler 20`.

### Port estimate

- **Size**: the change would remove a rule, not add one: skip the `zext 0x20` folds in `0x49ed50` (a branch or a table entry, probably a few bytes once found). Not located in this lane.
- **Risk**: high. The rule fires on every 32-to-64-bit conversion in the game code, and exact functions such as `script_op_money_after_pay` show `lwu`, so the game's compiler did fold some of them. Removing the rule blindly would break exact functions. The game's own boundary between the two cases is not known.
- **Would unblock** (kindscan, difference 20 in 24 functions): 21 functions (6,736 bytes) show nothing else, among them `script_op_board_set_alpha`, `script_op_board_set_color`, `script_op_actor_set_alpha`, `script_op_obj_fade_to`, `layer2d_unit_set_flags`, `script_op_screen_light_set_colors` and `color_fade_to`. 3 (17,200 bytes) show 22 or 25 as well (`script_op_layer2d_fade_color`, `layer2d_text_update`, `battle_obj_run_msg`).

## Differences 15 and 25: constants as common subexpressions

### Difference 15, which builds emit it

| Probe | Game | 2.3, game build, 2.3.3 | 2.4, 3.0-011126, 3.0.3 | 3.0b38, 3.0b52, 3.0.1b44, b103 |
|---|---|---|---|---|
| `func_003B9F20` with `pack(u16 hi, u16 lo) { return ((hi & 0xFFFF) << 16) \| (lo & 0xFFFF); }`, `HI(x) = ((x) >> 16) & 0xFFFF` | `ori a1, zero, 0xFFFF`, `srl`, `and`, `andi 0xFFFF`, `and`, `sll` | `srl`, `andi 0xFFFF`, `sll` | the game's code (nops not compared) | as 2.3 |
| `o[0] = a & 0xFFFF; o[1] = b & 0xFFFF;` | | two `andi` | `li a2, 0xFFFF`, `and`, then `andi` for the last use | two `andi` |
| the same with `0xFF`, `0x7FFF` | | `andi` | `andi` | `andi` |
| the same with `0x8000` | | `andi` | `li`, `and` | `andi` |
| one `& 0xFFFF` | | `andi` | `andi` | `andi` |
| `o[0] = a & 0xFFFF; if (c) o[1] = b & 0xFFFF;` | | `andi` | `li`, `and` in the first block, `andi` in the second | |
| `a + 0x12345`, `b + 0x12345` (one block) | | one `lui`/`ori` (2.3 shares it already) | one `lui`/`ori` | |
| `if (x > 0x12345) *p = x; else *p = 0x12345;` | | `lui`/`ori` twice (`0x12346` for the compare) | one `lui`/`ori` in a register, compare `slt at, v1, a1` | as 2.3 |

In 2.4 and 3.0-011126, `#pragma opt_common_subs off` gives `andi` again, so the register comes from the IR pass `IRO_CommonSubs` (`IroCSE.c`). Its candidate test (2.4 `0x4dc020`, called from `IroCSE` at `0x4beff5` and from the loop module at `0x4d698d`) accepts an integer constant when `0x439230` says it is costly: not a signed 16-bit value and not a value with a zero low half (that is, it needs `lui`+`ori` or `ori` from `$zero`). 2.3-991202 has no function of that shape. The constant is computed once into a temporary at its first use and reused, across blocks; the last use keeps its immediate. 2.3's IR copy propagation folds a constant back into each use: with `#pragma opt_propagation off`, a mask held in a local (`u32 m = 0xFFFF;`) gives the game's code on 2.3.

The game fits 2.4 and 3.0-011126, not 2.3 or the later 3.0 builds, the same build family as the IR motion port (cpatch8).

### Difference 25, which builds emit it

| Probe | Game | 2.3, game build, 2.3.3, 2.4 | every 3.0 build tried |
|---|---|---|---|
| `if (left > 0.0f) x = left; else x = 0.0f;` (`snd_update`, `u_one`) | `swc1 $f0` (the register the compare loaded with `mtc1 zero`) | `sw zero` | `swc1 $f0`; 3.0-011126 gives `snd_update`'s whole tail, slot fills included |
| the same with `1.5f` | | `sw v1` (the constant built again in a GPR) | `swc1` from the compare's register |

In 3.0-011126 `#pragma opt_common_subs off` gives `sw zero`, so the float constant is a common subexpression there as well. In 2.3, code selection emits `mtc1 r0, f34`, `swc1 f34` in the `else` block, and the peephole turns the pair into `sw r0`; with `#pragma peephole off` 2.3 also stores `swc1 $f0`. 3.0's CSE leaves no `mtc1` in the `else` block, so the peephole has nothing to fold. 2.4 still gives `sw zero`: its CSE takes costly integer constants only.

### C levers

None found. On 2.3 a mask or a zero in a local is propagated back (`u32 m = 0xFFFF`, `f32 z = 0.0f`); `x > 0.0f ? x : 0.0f` and `if (x <= 0.0f) x = 0.0f; *p = x;` change the code shape (one store, `mov.s`). The two pragmas that do it (`opt_propagation off`, `peephole off`) are new pragma kinds and change every other line of a function.

### Port estimate

- **Size**: the rule is small: in 2.3's CSE candidate test, accept an integer constant that is costly by 2.4's measure (about 20 bytes of x86 for the test, plus a call site in a cave) and, for 25, a float constant. What is not small is making 2.3's CSE handle a constant node at all: its candidate test and the temporaries it creates were not compared with 2.4's in this lane. Check that first (2.3's `IroCSE.c` asserts span `0x4be866`-`0x4bf4ed`, 2.4's `0x4be766`-`0x4bf5bc`, so the modules are about the same size).
- **Risk**: high. It changes every function that uses one costly constant twice (also across blocks, also through the loop module's caller at `0x4d698d`, so loop-invariant constants too), and it changes compare forms (`x > 0x12345` became `slt at, v1, a1` against 2.3's `slt at, a1, 0x12346`). The matched functions where 2.3's present behaviour is right would have to be rescored with the full build and gates. Difference 24 (a constant reused from a case compare's register) may be the same mechanism; not checked.
- **Would unblock**: difference 15 in 25 functions: 23 (15,504 bytes) show nothing else (`func_003B9F20`, `entry_place_between`, `entry_place_at_camera`, `entry_copy_node_position`, `snd_driver_song_ramp_up`, `snd_channel_stop`, `layer2d_model_init`, `cam_anim_set_clip`, `anim2d_key_msg_sound` and others), 2 (544 bytes) also show 22. Difference 25 in 18 functions: 16 (39,748 bytes) show nothing else (`snd_update`, `script_op_wait_or_button`, `script_op_vibrate_start_wait`, `lightset_set_light`, `file_queue_update`, `script_op_board_cursor`, `msg_window_update`, `board_cursor_move_by_pad` and others), 2 (8,544 bytes) also show 20 or 22.

## Difference 34: a wrap to zero kept as a branch

| Probe | Game | 2.3, game build, 2.4 | every 3.0 build tried (011126 to 3.0.1b103) |
|---|---|---|---|
| `if (i < 4) i++; else i = 0;` | `slti at`, `beql at, zero`, `move i, zero` (slot), `addiu i, i, 1` | `slti at`, `addiu`, `movz i, zero, at` | `slti at`, `beqz at`, `b`, `addiu` (slot), `move i, zero` |
| `i < n` (register) | | `slt at`, `addiu`, `movz` | branch |
| `if (a != 0) i++; else i = 0;` | | `addiu`, `movz i, zero, a` | branch |
| `return i < 4 ? i + 1 : 0;` | | `addiu`, `movz` | branch, `move v0, zero` in the slot |
| `if (i < 4) a = b; else a = 0;` | | `movz` | `movz` |
| `p[i] != 0`, `(a & 4) != 0` | `sltu` | `sltu` | `sltu` |

So 2.x if-converts a two-arm `if` into `movz`/`movn` when one arm is a single ALU instruction writing the same register as the other arm's move, while every 3.0 build converts only when both arms are moves. The game's `movz`/`movn` sampled fit the 3.0 rule (constant or register moves, for example `file_load_start_at`: `sltu at, t0, v1`, `movn v1, t0, at`, a minimum). The game's branch-likely fill of the kept branch is 2.x's.

In 2.3 the `movz` appears between the dump stages `after-register-allocation` and `after-prologue-epilogue`. The driver (`0x4340f5`-`0x43410c`) runs, after the prologue and epilogue and before the "After block optimization" dump, the pass at `0x4a6230` when `[0x50d141]` and `[0x50d0c4]` are set. Its arm test is `0x4a60e0` (and `0x4a61a0` for the other arm), and `0x4a63a0` builds the conditional move (`movn` `0x10d`, `movz` `0x10e`; `0x115`-`0x118` for the floating-point forms). 3.0-011126 has the same block step and a separate "conditional move optimization" pass (`0x4af6f0`, dump at `0x4361f5`), and neither converts an arm with arithmetic. matching-notes' note that 2.3 forms it "after register allocation" holds: the rule needs the two arms to share a register.

### Port estimate

- **Size**: small if the arm test is the only change: make `0x4a60e0`/`0x4a61a0` accept a move or a constant load only. The test reads the arm instruction's operand count (`+0x2c`) and, for two operands, the defining opcode (`+0x20`: `0x39`, `0x357`, `0x358`); which of these is the ALU case was not worked out here. Probably a byte patch or a short cave, as an earlier in-place rewrite (log: cpatch9).
- **Risk**: low to medium. It only touches functions where 2.3 makes a `movz`/`movn` after an arithmetic arm; the game has none on `$at`, and kindscan's rule finds only these three. Exact functions with an arithmetic-arm `movz` would show up in a full rescore.
- **Would unblock**: 3 functions (2,496 bytes), all showing nothing else: `script_op_settings_menu`, `script_op_ring_choice`, `script_op_side1_choice`.

## Recommendation

1. Difference 20: ask for a ruling on the shift spelling. If accepted, it is a lever for up to 21 functions now, with no compiler change; two were checked exact in the base object. No patch proposed: the game folds some 64-bit conversions, and where it stops is not known.
2. Difference 34: worth a small port lane (arm test in `0x4a60e0`/`0x4a61a0`), after pinning which opcode is the arithmetic arm and checking the game's other `movz`/`movn` sites still come out. Smallest payoff, smallest risk.
3. Differences 15 and 25: one change (constants as CSE candidates, 2.4's costly-constant test plus float constants as in 3.0-011126) would cover up to 39 functions (55,252 bytes) but touches register use across the whole game code. Compare 2.3's and 2.4's CSE candidate code before any port, and check difference 24 alongside.

Lane scripts and probes (gitignored): `pr.sh CC SRC [flags]` (one compile, one line per function), `all.sh SRC` (every build, `PAT` counts, `B` picks builds), `strref.py`, `immref.py`, `xd.py`, `ks.py` (from the difference-22 study); probes `t20.c` to `t20g.c`, `t15.c` to `t15d.c`, `t25.c`, `t25b.c`, `t34.c`, `t34b.c`; try blocks `b20.txt`, `b20b.txt`. log: kd20
