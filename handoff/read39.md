# read39 hand-off (game_2CF6A0)

Named 29 functions of `game_2CF6A0` (sub-opcodes 13-76 of `script_op_actor`, `jtbl_004155F0`), one data
symbol (`D_00493670`) and one type (`UnkMotionArgs` -> `ScriptColorArgs`); rows in the `# read39` block of
`config/renames.tsv`. Every function of the unit now has a comment; the unit has an opening comment.

Functions left unnamed, with why:
- `script_op_4155F0_15`: passes four colour bytes to `func_00339770`, which compares them with entry
  bytes 0x106-0x109 and stops animations; probably "set colour at once". Read `func_00339770` first.
- `script_op_4155F0_35`: three-way jump on actor byte 0x1F6, whose meaning is unknown.
- `script_op_4155F0_57`: sets or clears actor flag 0x200, meaning unknown.
- The ~31 empty slots (list in the handbook line under `actor_change_owner`): no name needed.

Field proposals for other headers (include/game/actor.h, UnkActor):
- 0x108 `unk108[4]` -> `clips` (Clip pointers: game_32B1C0 stores `&g_stage->clips[...]`, game_2D2310 reads
  them as `Clip *`, script_op_4155F0_22/23 load and release them by slot).
- `ScriptColorArgs` fields a-d: channel order not checked; rename once `func_00339E10` is read.

Open questions: `script_op_4155F0_28` returns 0x81 at step 1, which seems to leave steps 2-3 unused
(check `script_run`'s handling of g_script_data.step after 0x81). `script_op_4155F0_40` advances pos by 4
though it reads 9 operand bytes (op size table may say 9).
