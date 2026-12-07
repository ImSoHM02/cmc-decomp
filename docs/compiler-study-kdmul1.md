# Compiler study kdmul1: multiply latency and the order of `a * b / 205`

Written 2026-12-07 from `a1812238` (log: kdmul1). A study only: no compiler, `src/`, `config/` or `tools/` file changed, and no patch is adopted here. Any port goes to the owner first.

Probes were compiled with the game's flags (`-O4,p -sdatathreshold 0 -lang c++ -Cpp_exceptions off`), one build at a time, on 2.3-991202, the game build before and after `p1` (`...-al3`, `...-al3-p1-cp`), 2.3.3-000906, 2.4-001213, 3.0-011126, 3.0.1-020123, 3.0.3-020716, 3.0b38, 3.0b50 and 3.0b52. Compiler addresses are virtual addresses in each build's `mwccps2.exe`; opcode numbers are each build's own (2.3's three-operand `mult` is `0x1ae`, 2.3.3's `0x1b2`).

In short: the order is decided by the latency the list scheduler gives a multiply. 2.3 gives the three-operand `mult` a latency of 1, so the sign `srl` of the product is ready at once and fills the gap before the magic-number `mult`. 2.3.3 and every later build take the latency of a multiply or divide from the functional-unit occupancy routine, 4 for a multiply, so the product waits and the `lui`/`ori` of the magic number go in between. Pointing 2.3's default latency call at its own occupancy routine (4 bytes) gives the game's order in every probe, makes `colornode_get_color` identical to the game and moves no function that is identical today.

## Which builds give the game's order

| Probe | Game | 2.3-991202, game build | 2.3.3, 2.4, 3.0-011126 to 3.0.3, 3.0b38-b52 |
|---|---|---|---|
| `return a * b / 205;` (also `/ 100`) | (`colornode_get_color`) the three-operand `mult` first, `lui`/`ori` after it | `lui`, `mult`, `ori`, `srl`, magic `mult`, `mfhi` | `mult`, `lui`, `ori`, magic `mult`, `mfhi`, `srl` |
| `return a / 205;` | | `srl` right after the magic `mult` | the same |
| two products in a row, `o[0] * r / 205`, `o[1] * g / 205` | magic `mult` straight after the product, `srl` after it | `srl` between the product and the magic `mult` | as the game |
| `(r[3] * bits) >> 3`, `(r[2] * bits) >> 3`, difference (`image_rect_is_empty`) | both products back to back, then the two `sra` | `mult`, `sra`, `mult`, `sra` (the game build with `p1`: `mult`, `mult1`, `sra v1`, `sra v0`) | `mult`, `mult1`, `sra v0`, `sra v1` |

The `/ 205` expansion itself (`lui`/`ori` magic number, two-operand `mult`, `mfhi`, `sra`, sign `srl`, `addu`) is the same in every build; only the order differs, and `p1` changes nothing in it (log: cpatch14).

## Where it is decided

The scheduler takes each instruction's latency from the machine description's callback `+8` (node field `+0x10`, "actual latency" in the mwdump profile). The routine is 2.3 `0x4a3ee0`, 2.3.3 `0x4a6c30`, the same code under renumbered opcodes: flag 2 gives 6; `mfhi`, `mflo`, `mthi`, `mtlo` 3; `mfc1`, `mtc1`, `dmfc1`, `dmtc1` 2; two more small ranges 2. The rest goes to a default, and that is the difference:

- 2.3 calls `0x4a4030`, a latency table: three-operand `mult`/`multu` 1, `madd` family 1, two-operand `mult`/`multu` 3, `mul`/`mulo` macros 3, `div`/`divu`, the divide macros and `rem` 36, `div1`/`divu1` 1, MMI multiplies 1.
- 2.3.3 calls `0x4a6cc0` (through a pointer at `0x541164` that its first call sets), which is the functional-unit occupancy routine, 2.3's `0x4a3f70`: the divide family (`div`, `divu`, `div1`, `divu1`, the divide macros, `rem`, `pdivw`, `pdivuw`, `pdivbw`) 37, the multiply family (`mult`, `multu` with two and three operands, `madd`, `maddu`, `madd1`, `maddu1`, `mul`, `mulo` macros, `pmaddh`, `pmaddw`, `pmadduw`, `pmsubh`, `pmsubw`, `pmulth`, `pmultw`, `pmultuw`, `phmadh`, `phmsbh`) 4, the rest the same table as 2.3. 2.3.3's occupancy routine also has two cases 2.3's lacks: `addiu`, `addu` and `slti` give 2.

2.3 uses `0x4a3f70` only for occupancy: the issue callback (`0x4a45a0`) marks the instruction's unit (opcode table field `+0x26`, multiplies are unit 2) busy for that many cycles, and the ready test (`0x4a4520`) waits for it. The opcode tables (unit, flags, names, read under GDB from both builds) agree for every opcode involved. The rest of the scheduler module (2.3 `0x4a3ee0`-`0x4a5930`, 2.3.3 `0x4a6c30`-`0x4a86c0`) is the same code except the register class count (6 to 7) and one more node flag (`0x100000`) in the dependence builder at 2.3 `0x4a5517`.

A GDB trace of the ready selector (2.3 `0x4a5600`, 2.3.3 `0x4a8390`) on `a * b / 205` shows the effect. In 2.3 the product has latency 1, height 10, below the `lui`'s 11, so after allocation `lui` goes first, and the `srl` is ready at cycle 2 while the magic `mult` waits for `ori`. In 2.3.3 the product has latency 4 and height 15 against the `lui`'s 13: the product goes first, the magic `mult` waits for the multiply unit, and before allocation the `srl` follows it, so the allocator gives the `srl` the product's own register (`srl v1, v1, 31`); after allocation that `srl` cannot pass the magic `mult` and is ready only with `mfhi`, which has the greater height.

## Study builds

Two scratch copies of the game build, each run once alone with a timeout first (both exited without a window), not kept:

- **`lat4`**: the default call at `0x4a3f61` points at `0x4a3f70` instead of `0x4a4030` (file offset `0xa3362`, `ca 00 00 00` to `0a 00 00 00`). This is 2.3.3's rule for multiplies and divides without its ALU cases. Every probe gives 2.3.3's order. `colornode_get_color`'s C body compiles to the game's instructions (only the alignment `nop`s after the function differ, as in any comparison of a lone function). `image_rect_is_empty` gets the game's instruction order; registers are left (colouring).
- **`lat4alu`**: `lat4` plus 2.3.3's `addiu`/`addu`/`slti` cases (a 33-byte cave in `.cpat` at `0x5558c0`, jumped to from `0x4a3ffb`), so 2.3.3's whole latency rule.

Scoring (each unit's objdiff base object, `tools/cc.py --base` with the build's flags, compared per function with `build/expected` by objdump text with relocated fields and branch addresses masked):

| Build | Units | Identical today, moved | Newly identical | Changed, closer / further |
|---|---|---|---|---|
| `lat4` | all game and runtime units | 0 of 2,188 | 11 | 57 changed: 37 closer, 9 further |
| `lat4alu` | 5 units (`game_2A7270`, `game_2C3500`, `game_31DE60`, `game_337FF0`, `game_385700`) | 62 of 193 | 1 | |

So the game's compiler has 2.3.3's multiply and divide latency but keeps 2.3's latency of 1 for `addiu`, `addu` and `slti` [likely]. Like the constant propagation behind difference 3, this places the game's compiler between 2.3-991202 and 2.3.3-000906 [guess].

Newly identical with `lat4` (base object; whether each links exact is for `try.sh`): `colornode_get_color`, `board_cell_index_at`, `board_cell_under`, `battle_exp_level_scale`, `script_op_cam_board_view`, `script_op_jump_if_actor_hit`, `script_op_part_list_status`, `script_op_part_list_build`, `pad_on_button_down`, `pad_on_button_up` and the runtime's `__destroy_arr`. Further: `image_copy_rect4`, `board_mark_sides_around`, `entry_chain_set_own_color`, `board_cell_side_value_at`, `script_op_attack_set_damage`, `script_op_shop_buy_marked`, `script_op_slot_put_part`, `actor_cell_marker_update`, `anim2d_key_msg_color` (most by one or two lines; `script_op_shop_buy_marked` by 22). Their C was fitted under 2.3's latency, so they need a refit, not a revert. Large gains: `board_grid_build_mesh` (350 to 226 lines), `script_op_ai_pick_actor` (321 to 244), `script_op_hit_area_test_current` (47 to 28).

## What it blocks

kindscan has no rule for this shape. In the game's assembly, 203 functions not yet matched contain a three-operand multiply, and in 23 of them the product feeds a magic-number divide within 8 instructions: `colornode_get_color`, `entry_chain_set_color`, `entry_chain_set_own_color`, `entry_chain_set_rgb`, `anim2d_key_apply_image`, `anim2d_key_apply_unit`, `anim2d_key_msg_color`, `anim2d_key_msg_camera_color`, `battle_attack_calc_at`, `battle_exp_level_scale`, `battle_strength_share`, `actor_add_cell_bonus_at`, `actor_add_tile_bonus_mode`, `actor_calc_base_stats`, `script_op_ai_pick_actor`, `script_op_ai_tuning_menu`, `script_op_points_edit_status`, `script_op_duelists_setup`, `script_op_players_points_init`, `script_op_attack_set_damage`, `script_op_money_reward_compute`, `ai_decide_actor_action`, `ai_decide_tied_actors`. Of the matched functions, 20 contain a three-operand multiply and none has the divide shape; none of them moved under `lat4`. The latency also reaches every divide (36 to 37 for `div`, 1 to 37 for `div1`) and `madd`, so functions with no `/ K` can move too, as the scoring shows.

## Port estimate and risk

- **Size**: one relative call target, 4 bytes at `0x4a3f62`, no cave and no relocation. The nearest address the mwdump profile names is `0x4a5600`, so the profile copies over with the new SHA-256.
- **Touches**: no current patch site. It changes the input of the scheduler that `p1`, `hl` and `df` work around: `p1` decides the pipes before scheduling, `hl` and `df` add `nop`s after it, so they still apply as before.
- **Risk**: low to medium. It moved no identical function in the base objects, but these checks are still to do in a scoring lane: the full build and `try.sh` on the 11 (the linked object can differ from the base object), the gates, and 100 or more runs over image bases (section 4 of the toolchain reference; a relative call should not depend on the base, but every patch is checked).
- **Not tried**: `madd`/`div` alone versus multiplies alone (the game has no integer `madd` and `p1` stops 2.3's fusion, so the `madd` part probably never shows); the 3.0.1b44-b103 builds.

## Recommendation

Adopt `lat4` as a patch in a scoring lane (a new suffix after `-cp`), with the checks above, then refit the 9 functions that move further and run `tools/declsweep.py` on `image_rect_is_empty`, whose order then matches and whose registers are left. Do not port 2.3.3's `addiu`/`addu`/`slti` cases. log: kdmul1
