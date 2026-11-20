# bigname9 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname9, 2026-11-21` (9 functions, 5 data). Handbook: the `(bigname9)` lines.
Commented without a name (each comment says what is open):
- `func_00351EA0` (game_34A070): the shop list rows for ids from 0x11C; what those ids are (the last 29 of g_card_data).
- `func_003563C0` (game_353BD0): a five- or six-entry ring around a menu index (flag 0x4DC); which screen.
- `func_00300F30` (game_2FC0B0, kind 0x06): name it with `func_00302900`/`func_00303620` (kinds 0x12/0x16).
To check in game: `ai_plan_attack_target` (func_003CA640) keeps only plans without kills as its comparison reads.
Left from earlier lists, in order: `func_003A3680`/`func_003A3C30` (game_39B9F0, board view geometry),
`func_002B41A0`, `func_0031F1A0`, `script_op_415E10_10`, `script_op_4243C0_0`, `func_002FD1B0`, then
bigname7's `script_op_415250_19`, `script_op_4243C0_60`, `script_op_4243C0_74`, `func_003C6F30`.
Not written: data rows for `D_0049D6BA`/`D_0049D6BB` (they are fields of `D_0049D6A8`, `UnkSceneAudio.songGroup`/`song`).
