# Compiler study kd22: the second pipeline (difference 22) and unrolling (difference 16)

Written 2026-11-22 at `b904212c` (log: kd22). A study only: no compiler, `src/`, `config/` or `tools/` file changed. Any port proposed here goes to the owner first.

Probes were compiled with the game's flags (`-O4,p -sdatathreshold 0 -lang c++ -Cpp_exceptions off`), one build at a time, on 2.3-991202, the game build (`2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3`), 2.3.3-000906, 2.4-001213, 3.0-011126, 3.0.1-020123, 3.0.3-020716, 3.0b38, 3.0b50, 3.0b52, 3.0.1b44 and 3.0.1b103. Compiler addresses are virtual addresses in each build's `mwccps2.exe`. The function counts come from `tools/kindscan.py --report` on this tree. A function counted as "only" shows no other strict kindscan difference (19 is advisory and is ignored), so the count is an upper bound: kindscan does not see every difference.

## Difference 22: `mult1`, `div1`, `mflo1`

### Which builds emit it

| Probe | Game | 2.3, game build | 2.3.3, 2.4 | 3.0-011126 to 3.0.1b103 |
|---|---|---|---|---|
| `a*b + c*d` | (no example found) | `mult`, `maddu` | `mult`, `mult1`, `addu` | as 2.3.3, except 3.0.1b44 and b103 (`mult`, `maddu`) |
| two divides, `x + (p->x << 8) / p->sx, y + (p->y << 8) / p->sy` (`script_op_obj_fit_window`) | `div`, `mflo`, `div1`, `mflo1` | `div`, `mflo`, `div`, `mflo` | as the game | as the game |
| four `o->c = o->c * c->c / 205` (`colornode_get_color`) | pipe 1 for the second product only | no `mult1` | pipe 1 for the second product only | pipe 1 for the second and the fourth |
| `a / b + c * d` | | `div`, `mflo`, `mult` | `div`, `mult1`, `mflo` | as 2.3.3 |

2.3.3-000906 is the first build that emits the second pipeline, at `-O4,p` with no extra flag or pragma. 2.4-001213 has the same rule. The 3.0 builds move one more multiply to pipe 1 than the game does, so the game's rule is 2.3.3's. 2.3-991202 already knows the opcodes (`mult1` is opcode `0x1d5`, `div1` `0x1a6`, `mflo1` `0x1ce`) and the `div1` macro `0x3e9`, which expands to `div1` and `mflo1`. It has no pass that selects them.

### The pass in 2.3.3

The pass is called `pipeline1` (debug label "After pipeline1"). It runs after register coalescing and before the peephole pass (call at `0x4358cc`, under the same optimisation test as coalescing). Its code runs from `0x4a0e00` to `0x4a111c`, about 0x31d bytes of x86 in six routines:

- `0x4a0fc0`: the driver. It sets up, then for each block with instructions it links uses to definitions and runs the block walk.
- `0x4a1000`: the setup. For each of the 7 register classes it allocates a table of last definitions (`0x432ac0`), and it makes a sentinel instruction (`0x4957c0`, `0x4936e0`).
- `0x4a1050`: the per-block links. The tables are filled with the sentinel, then each use operand (flag 1) gets a pointer to its register's last definition in the block (operand `+6`), and each definition (flag 2) updates the table.
- `0x4a0f30`: the block walk. Only the three-operand `mult` (`0x1b2`) and `multu` (`0x1b3`) count, plus the divide macro (`[0x557b9e]`, `0x3f2` on the R5900). The first one in a block stays on pipe 0. Each later one is checked: if either of its source operands comes from a pipe-1 instruction, it moves to pipe 1; if neither source comes from a multiply or divide, it moves to pipe 1 only when nothing has moved in the block yet. So a block gets at most one independent move, plus the chains that feed on it.
- `0x4a0e00`: the classifier. It follows an operand to its definition and returns -1 for the sentinel (`nop`, `0xba`), 0 for a pipe-0 multiply or divide, and 1 for `mult1`/`multu1` (`0x1d9`, `0x1da`), `div1`/`divu1` (`0x1aa`, `0x1ab`) or the `div1` macro (`0x3f3`). For any other instruction it recurses into the operands.
- `0x4a0eb0`: the move. It rewrites the opcode (`mult` to `mult1`, `multu` to `multu1`, the divide macro to the `div1` macro) and moves each HI/LO operand (class 2, register 0) to register 1. Any other opcode is an internal error (`0x45b760`, line 0x58).

This rule explains the game's evidence. In `colornode_get_color` the four products of each block go `mult`, `mult1`, `mult`, `mult`. The magic-number multiply of `/ 205` is the two-operand `mult` (`0xb6`), which the pass does not touch. In `script_op_obj_fit_window` the second divide moves. In `board_cell_side_value_at` the second of two identical products moves. That function also needs the game's second `y * w` (2.3 and 2.3.3 both fold it into one), so the pass alone does not make it exact.

### Port estimate

Everything the pass needs is already in 2.3-991202 under other numbers. The opcodes are listed above. The machine variables are `[0x50d0a4]` = `mult` `0x1ae`, `[0x50d19a]` = `multu` `0x1af` and `[0x50d0a6]` = divide macro `0x3e8`, set at `0x43479b`, `0x4347a4` and `0x434b5e`. The insertion point is between coalescing (`0x433d1a`) and the peephole call (`0x433d3c`, `call 0x49ed50`). One way to hook it: point that call at a cave stub that calls the pass with the same argument and then jumps to `0x49ed50`.

- **Size**: about 800 bytes of x86 in a cave, written new from the description above as the padloop patch was (log: cpatch4), with no 2.3.3 code copied. There are about ten address mappings: the allocator and its release (`0x432bc0`), the sentinel maker, the register-class count table (2.3.3 `0x5572bc`), the instruction and operand offsets (`+0x14` first instruction, `+0x20` opcode, `+0x22` operand count, `+0x34` operands of 14 bytes), the opcode ids and the internal-error routine. It is larger than an in-place rewrite (log: cpatch9) and close to the padloop patch (log: cpatch4).
- **What to check first**: that 2.3's instruction and operand layout is 2.3.3's (the padloop and dividefix ports found the same block layout), that its register class 2 is HI/LO with two registers, and that 2.3's scheduler treats HI1/LO1 as separate from HI/LO, so that the moved multiply overlaps as in the game.
- **Risk**: medium. The pass is self-contained and runs late, but it changes every block with two independent products, so it also touches matched functions. In particular it stops 2.3's `mult`/`maddu` fusion of `a*b + c*d`, because the peephole that fuses them would see the products on two pipes. The game has no integer `madd`/`maddu` anywhere in its code (0 in `asm/`), which is a point for the port, but every function the current build fuses has to be rescored. Scoring needs the full build and gates, as for the padloop patch (log: cpatch4).
- **Would unblock** (kindscan, difference 22 in 47 functions): 36 functions (49,520 bytes) show no other strict difference. Among them are `colornode_get_color`, `script_op_obj_fit_window`, `board_cell_side_value_add_at`, `script_op_image2d_fade_color`, `script_op_anim2d_fade_color`, `script_op_layer2d_fade_color`, `anim2d_key_msg_color`, `anim2d_key_apply_unit`, `anim2d_key_apply_image`, `board_grid_resize`, `hit_grid_flood` and `image_rect_is_empty`. 11 more (44,256 bytes) show another difference as well (`board_update`, `ai_decide_tied_actors`, `battle_obj_run_msg` and others). The full list was kept only in the lane's scratch. log: kd22

## Difference 16: unrolling

### Which builds unroll

| Probe (constant trip count) | Game | 2.3, game build, 2.3.3 | 2.4 | 2.4 with `opt_unroll_count 8` | 3.0-011126 | 3.0b52, 3.0.1b103 |
|---|---|---|---|---|---|---|
| 32 bytes zeroed (`ai_crit23_value`) | by 8, counter plus `sp` each pass, `slti 0x20` | not unrolled | by 2 | by 8, pointer walk | by 8, counter plus `sp` (the game's form) | by 8, pointer walk |
| 8 bytes zeroed | | not unrolled | | fully (8 `sb`) | fully | fully |
| 4 words | | not unrolled | | fully | fully | fully |
| 16 words, 64 halfwords, 256 bytes | | not unrolled | by 2 | | by 8 | by 8 |
| 12 words | | not unrolled | by 2 | by 8 and a remainder loop | by 8 and a remainder loop | by 6, no remainder |
| variable count | | not unrolled | by 2 | | by 8 with a remainder | by 8 with a remainder |

2.3-991202 and 2.3.3-000906 have no unroller. Neither has the string `IroUnrollLoop.c` or the `opt_unroll_count` pragma. 2.4-001213 has the unroller and unrolls by 2 by default; `#pragma opt_unroll_count 8` gives the game's factor and full unrolls. 3.0-011126 unrolls by 8 by default, and its induction (the counter added to the base each pass) is difference 3's, which 2.4 does not have. 3.0b38, 3.0b52 and 3.0.1b103 pick a factor that divides the trip count (6 for 12), where 3.0-011126, 3.0.1-020123 and 3.0.3-020716 add a remainder loop. The game's loops seen so far are multiples of 8 and do not tell these two rules apart.

### The pass

The unroller is the IR pass `IRO_LoopUnroller` from the source file `IroUnrollLoop.c`. In 3.0-011126 it is entered at `0x4d60b0` (called at `0x43acc2`, between the "Before/After IRO_LoopUnroller" dumps) and its assertions reference the file name from `0x4d6581` to `0x4d98bc`. In 2.4-001213 the same module's assertions span `0x4d07f1` to `0x4d3b1c`. Both modules are about 14 KB of x86, nearly the same size, so 2.4's unroller is 3.0's with another default factor. Its strings show the conditions it checks: "loop not unrolled because induction used in loop", "loop has multiple exits", "IsLoopUnrollable failed", `opt_unroll_instr_count`.

### Port estimate

- **Size**: about 14 KB of x86 from an IR module of a later build, along with its loop-analysis inputs (`IRO_FindLoops_Unroll`, induction-variable records). That is roughly twenty times difference 22's pass, and it works on IR structures that changed between 2.3 and 2.4 (the IR motion port, log: cpatch8, had to map 3.0's IR motion by hand).
- **Risk**: high. A rewrite from the description is not practical at this size, and copying 2.4's module would be a transplant, not a port. The unroller also runs before loop induction and invariant motion, so every loop in the game would be rescored, with the 2.3-fitted C of differences 3 and 32 at stake.
- **Would unblock** (kindscan, difference 16 in 52 functions): 46 functions (60,980 bytes) show no other strict difference, and 6 more (30,368 bytes) show another. The full list was kept only in the lane's scratch. A cheaper path for some of them is a guarded body, or a source form the game's compiler may have kept unrolled: no such C form was looked for here, and matching-notes' "unrolling by trip count" attempts failed. log: kd22

## Recommendation

1. Difference 22: port 2.3.3's `pipeline1` as a new cave pass (`pipeline1` in `tools/mwcc_patch/patch.py`, run before the peephole), in a scoring lane that rescores the full build and gates. It is small, its rule fits all three game shapes checked, and up to 36 functions show nothing else. Before that, check 2.3's operand layout and HI/LO class as listed above.
2. Difference 16: do not port. Leave these functions guarded with `kind: compiler 16` and come back only if a later lane finds a small trigger, such as a 2.4 update with factor 8 by default.

Lane scripts (gitignored): `pr.sh CC SRC [flags]` (one compile per line), `all.sh SRC` (every build), `strref.py EXE STR...` (string and pointer references), `immref.py EXE HEX...` (instructions with an immediate or displacement), `xd.py EXE START END` (x86 listing), `ks.py R DIFF` (kindscan split). Probes: `t22.c`, `t16.c`, `t16p.c`. log: kd22
