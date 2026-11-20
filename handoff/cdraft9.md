# cdraft9 hand-off (2026-11-20)

Done (all guarded, equiv NOTE / behav OK): `snd_voice_song_fill` (78), `script_op_4157B0_52` (89),
`anim2d_step_groups` (96, new Anim2DGroup views), `ai_select_actors` (81; u16 mask, BattleAI.actorIds u16).

Open targets, in order:
1. `ai_select_actors`: a `UnkBits8 *bits = &info->bits10` local or an `s32` bit-3 local (row).
2. `script_op_4157B0_52`: item sub/id into locals before the card stores (row).
3. `func_00338EA0` (not tried; row has the accessor-inline plan), then the smallest asm-only functions.
4. `snd_voice_song_fill`, `anim2d_step_groups`: hoisting/CSE puzzles, see rows.

Worked: stepping an `UnkActor *` with the loop index makes the back end hoist global bases and masks
(indexing `g_board_actors[i]` hoists nothing); split names like `D_00490CE8` keep relocations.
Avoid: static inlines to change codegen (same code as the written-out form here).
Rows: hard-functions `snd_voice_song_fill`, `script_op_4157B0_52`, `anim2d_step_groups`, `ai_select_actors`.
Scripts: `build/cdraft9/` (t.sh, ins.py, putbody.py, unguard.py, getblk.py, row.py, lsasm.py; R = this worktree).
