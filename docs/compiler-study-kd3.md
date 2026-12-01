# Compiler study kd3: differences 3 and 20

Written 2026-12-02 from `091c6955` (log: kd3). A study only: no compiler, `src/`, `config/` or `tools/` file changed, and no patch is proposed for adoption here. Any port goes to the owner first.

Probes were compiled with the game's flags (`-O4,p -sdatathreshold 0 -lang c++ -Cpp_exceptions off`), one build at a time, on 2.3-991202, the game build (`2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3`), 2.3.3-000906, 2.4-001213, 3.0-011126, 3.0.1-020123, 3.0.3-020716, 3.0b38, 3.0b50, 3.0b52 and 3.0.1b44, b51, b74, b75, b87, b95 and b103. Compiler addresses are virtual addresses in each build's `mwccps2.exe` (file offset + `0x400C00` in both 2.3 and 2.3.3). Dump stages are `tools/mwdump.py` stage names.

In short: difference 3 has two halves. The pointer walk (2.3 advances the array pointer where the game adds a byte offset to the base) was closed by the `lc` patch; the rows that still cite it for that are stale. What is left is the start of a strength-reduced offset in a loop that contains a call: 2.3 starts it with `sll sN, zero, k`, the game with a move of zero. That comes from 2.3's IR copy and constant propagation, which refuses to propagate into a variable carrying flag `0x4000`; 2.3.3 removed that refusal. Removing it in the game build fixes the start but moves 18 exact functions, and 2.3.3, 2.4 and 3.0-011126 propagate in those functions too, so the game's rule is narrower than any public build's. Difference 20 has no donor build (as the earlier study found, `docs/compiler-study-kd20.md`); its count is unchanged.

## Difference 3: loop induction, byte offset

### The two shapes

| Probe | Game | 2.3-991202 | game build | 2.3.3, 2.4 | 3.0-011126, 3.0.1, 3.0.3 | 3.0b38-b52, 3.0.1b44-b103 |
|---|---|---|---|---|---|---|
| downward scan of a parameter's array, early return (`anim2d_mgr_find_free`, now exact) | base + offset, `addiu a1, zero, 124` | pointer walk, `addiu a0, a0, 124` | base + offset | pointer walk | base + offset | pointer walk |
| `shaderbuf_restore_transparent`'s loop (a call in the body, `b` to the test) | `paddub s1, zero, zero` | `sll s1, zero, 2` | `sll s1, zero, 2` | `paddub s1, zero, zero` | `daddu s1, zero, zero` | `daddu s1, zero, zero` |
| `script_op_part_counts_money`'s loop (two offsets, steps 1 and 2, a call) | `paddub s0`, `paddub s1` (both zero) | `paddub s0`, `sll s1, zero, 1` | the same | one offset register less (2.3.3 allocates differently) but both started with a move of zero | both zero | both zero |
| the same loop with no call | | both zero | both zero | | | |
| a call before the loop only | | both zero | both zero | | | |

The pointer walk turns into base + offset between `-pcrel` and `-pcrel-lc` (the same probe on both builds), so the `lc` patch (`loopinv_reset`) closed it. `anim2d_mgr_find_free` and `anim2d_mgr_update`'s row, and any row that names a pointer walk (`addiu aN, aN, size`) as difference 3, should be rechecked.

The remaining shape needs a call inside the loop: with the call removed, or moved before the loop, 2.3 starts the offset with a move of zero as the game does.

### Where 2.3 leaves the `sll`

A dump of the game build (`counts`, the `script_op_part_counts_money` shape) shows the IR already carries the shift: code selection gives `qmove r34, r0`, `sll r40, r34, 1`, `qmove r33, r40`, and the peephole only propagates `r0` into it (`sll r33, r0, 1`). 3.0b52's code selection (`#pragma optimize_for_size off` and `opt_strength_reduction on` over the Alchemy flags) gives `dmove r34, r0` directly. So the fold happens in the IR, before code selection.

With `#pragma opt_propagation off`, 2.3.3 gives `sll s1, s0, 1` like 2.3, and so does 2.3 in a call-free loop. With `#pragma peephole off`, 2.3.3 still gives `paddub s1, zero, zero`. So in every build the strength-reduction rewrite builds `t = i << k`, and the IR copy and constant propagation folds `i = 0` into it afterwards. The rewrite is the same in both builds: the init builder (2.3 `0x4c8ec0`, 2.3.3 `0x4cc400`) is 0x540 bytes of identical code, the rewrite loop around "Found reduction in strength" (2.3 `0x4ca8e8`, 2.3.3 `0x4cde28`) makes the same calls, and the kill-set builder for a call node (2.3 `0x4b6080`, 2.3.3 `0x4b9170`) is the same. The IR pass order in the optimizer driver (2.3 `0x43caf0`-`0x43ce20`, 2.3.3 `0x43e8b0`) is the same, with three extra calls at the end in 2.3.3.

The difference is in `IRO_CopyAndConstantPropagation` (2.3 `0x4c4cc0`, 2.3.3 `0x4c81e0`, both 0x6f0 bytes; it is the first call of the driver's "Second pass" group, under the `opt_propagation` flag `0x50d151`). For each use it looks at, 2.3 skips the use when its variable's flags (word at `+2`) have bit `4` or bit `0x4000` (`0x4c50d4`-`0x4c50ee`: `and edx, 4; jne`, `and eax, 0x4000; jne`). 2.3.3 keeps the bit-4 test and drops the `0x4000` one, and adds a check before the rewrite (`call 0x4c7f20` on the use and the copy's definition, skip when it returns non-zero). 2.3's `0x4c53b0` (the next pass, probably expression propagation) has the same `0x4000` test at `0x4c5568`. The use-def builder (`0x4b6a95`) reads the same bit when it marks a definition. Where the bit is set was not found; from its effect it marks a variable live across a call in a loop, or a similar call-related class [guess].

### A study build

`jne` at `0x4c50ee` replaced with six `nop`s in a scratch copy of the game build (not kept; the replacement was run once alone, with a timeout, and exited without a window):

- every probe above gives the game's move of zero (`restore`, `counts`, `halves`, `onecall`);
- over the game units, compiled with `-DNON_MATCHING` and compared function by function against the build's compiler, 58 functions change. 18 of them are exact today (their assembly is in `asm/matchings/game`) and move: `value_read`, `script_op_script_select`, `script_op_edit_tile_side_value`, `func_002F15C0`, `script_op_scene_rebuild`, `script_op_card_find_save`, `script_op_card_var`, `script_op_channel_stop`, `mem_print_pools`, `mem_alloc_zeroed`, `mem_can_alloc`, `script_op_player_first_actor_level`, `script_op_menu_cursor_frames`, `script_op_ring_text`, `script_op_points_add_actor_gain`, `movie_buffers_init`, `movie_video_mode_set`, `particle_timer_visit`;
- `texture_free_clut_handles` becomes identical to the expected object; `shaderbuf_restore_transparent` and `shaderbuf_set_transparent` (3 to 2 lines: the `addu` operand order is left), `script_op_part_counts_money` and `script_op_side_part_counts`, `layer2d_model_delete`, `layer2d_model_prefix_textures`, `light_set_colors`, `scene_lights_update` and `track_apply_colors` come closer.

`mem_alloc_zeroed` shows why: without the test, the arguments after its virtual call are propagated copies (`a1 = s1`, `a2` re-masked from `a3`); 2.3.3, 2.4 and 3.0-011126 compile it the same way, and the game keeps 2.3's code. So the game's compiler folds the constant `0` into the offset start but does not propagate those copies. A rule that fits both is "a variable with flag `0x4000` takes constants, not copies" [guess]: in the loops the propagated definition is `i = 0`, in `mem_alloc_zeroed` it is a register copy. The routine already tests the kind of the copy's definition a little later (`0x4c5180`: `cmp byte ptr [eax], 1` on the definition node; that 1 means a constant is not checked), so such a variant would likely be a short cave.

### Port estimate and risk

- **Size**: a jump around the `0x4000` test when the copy's source is a constant: about 20 to 30 bytes in the `.cpat` cave, one 6-byte jump at `0x4c50ee`, maybe the same at `0x4c5568`. Not written in this lane.
- **Touches**: no current patch. `lc` clears an IR invariance mark in the loop module and `bh` is the back end's invariance test; this is the propagation pass that runs after both, so the two interact only through the code they leave.
- **Risk**: medium. The blanket removal moves 18 exact functions; the constants-only variant has to be scored on the full build (exact lost, closer, gates) before anyone proposes it. Changing the offset start also changes register pressure and the scheduler's picks in the loop's function.
- **Would unblock**: kindscan has no rule for difference 3 (the game's form is ordinary code), so the count comes from the rows. Of the 23 `docs/hard-kinds.tsv` rows citing it, 8 functions show the `sll sN, zero, k` start: `scene_prefix_textures`, `layer2d_model_delete`, `script_op_part_counts_money`, `script_op_side_part_counts`, `texture_free_clut_handles`, `image2d_update` (its `sll v0, zero, 1` did not change in the study build: another shape), `shaderbuf_restore_transparent`, `shaderbuf_set_transparent`. One becomes exact with the start alone (`texture_free_clut_handles`); the others have one more difference each (the `addu` order, the compare register, colouring). The other rows cite the pointer walk (closed), invariant motion with a `break` (`script_op_card_find_record`, difference 32's family) or nothing specific; they need a recheck rather than a compiler change.

## Difference 20: a byte zero-extended to 64 bits

Nothing new on the builds: the earlier study compiled the cast spellings on the allowed builds (not every probe on every build) and none emits the game's `lbu`, `dsll32`, `dsrl32` (`docs/compiler-study-kd20.md`). The rule that removes it is in 2.3's peephole (`0x49ed50`), and every later build has it, so there is no build to copy a pass from; a port would remove or narrow a rule, and the game keeps `lwu` elsewhere (`script_op_money_after_pay`, exact), so the boundary is unknown.

Counts at `091c6955` (`tools/kindscan.py --report`): difference 20 in 24 functions, 21 with nothing else (19 ignored), the same as the earlier study. `docs/hard-kinds.tsv` has 19 rows citing it.

The two differences share a pattern: in both, the game's compiler keeps code that 2.3 and every later public build optimise (a zero-extension of a known-narrow value, a copy across a call), while it does fold a constant into a loop offset where 2.3 does not. A build between 2.3-991202 and 2.3.3-000906 (a 2.3.x not in hand) would fit both [guess].

## Recommendations

1. Recheck the difference-3 rows that describe a pointer walk; `lc` closed that shape.
2. If the owner wants difference 3's offset start, a scoring lane writes the constants-only variant of the `0x4000` test (above), scores it on the full build and runs the gates; drop it if any exact function moves.
3. No port for difference 20; the shift-pair spelling stays refused (ruling kd20) and the functions stay guarded.
