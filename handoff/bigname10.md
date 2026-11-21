# bigname10 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname10, 2026-11-21` (24 functions, 1 data). Handbook: the `(bigname10)` lines.
Fixed: the variant id handbook lines (stage entry ids) and D_0049D6A8's song bytes (the loaded song).
Rename to list for the orchestrator: `script_op_song_set_tempo` queues a song volume ramp, not a tempo.
Left open, in order:
- `script_op_4152E0_2`/`_3` (game_2BB7A0): card images (archive 7) into g_layer2d units 0x2A + n;
  `_3` loads card + 0x200: find what the 0x200 offset selects before naming.
- bigname7's `script_op_415250_19`, `script_op_4243C0_60`, `script_op_4243C0_74`, `func_003C6F30`.
- Next largest in `namefill.py --report`: `func_003CB3E0` (has a comment), `script_op_4594B0_8`,
  `func_003325D0`, `func_003387F0`, `func_00333260`, `script_op_4243C0_76`, `func_0033B010`.
Open questions:
- CamNode 0x188 (`color2`) is the border colour and 0x18C the border width (`func_002B41A0`):
  field rows not written.
- Actor byte 0x15C: `script_op_424660_11` counts it up to a share of g_side_level_sum; check that
  `script_op_exp_level_up` adds it as experience.
- `func_00338EA0` looks like show or hide of a stage entry (0 or 1 in the uses read here); not named.
Scripts: `build/bigname10/addlines.py` (handbook lines after anchor lines), `ed*.py` (one-off comment edits).
