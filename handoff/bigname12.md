# bigname12 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname12, 2026-11-21` (12 functions, 1 field). Handbook: the `(bigname12)` lines.
Commented without a name (each comment says what is open):
- `func_003C6F30` (game_3BC880, planner for vars.unk149 20): per-element counters and the walk onto a
  D_00424DE0 element cell are read; how the counters add up as a plan is not.
- `func_003C45C0` stays unnamed under read45 (mixed results); its comment is complete.
Field row `CardModelFit.pad0` -> `pairScale` written as the brief asked; bigname11's ruling wanted a
second use first, and only script_op_attack_pair_place reads it (the type is still char[2]).
Left, in order (`build/bigname12/biggest.py` sorts what is left, from bigname11's report):
`script_op_4171B0_7` (mixed), `script_op_415250_19` (anim2d_step_keys times), `func_00347920` (text
banks), `func_003569F0` (which screen), `script_op_4243C0_60`, `script_op_4243C0_74`, `func_00351EA0`,
`func_003563C0`, `func_00359380` (which screen), `script_op_4174A0_8`, `func_0030AE40`,
`script_op_4243C0_54`, `script_op_415540_6`, `script_op_415750_7`, `script_op_4174A0_29`, `func_0032EB50`.
Scripts: `build/bigname12/ed2.py` (insert a comment before an anchor line), `ed3.py` (replace a text
block), `lines.py` (replace a line range), `ins.py` (insert lines after an anchor line).
