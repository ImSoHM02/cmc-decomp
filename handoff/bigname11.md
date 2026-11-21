# bigname11 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname11, 2026-11-21` (11 functions). Handbook: the `(bigname11)` lines.
Answered: actor 0x15C is pending experience; `script_op_exp_commit` adds it, `script_op_exp_level_up` never reads it.
Commented without a name (each comment says what is open):
- `script_op_4152E0_2`/`_3` (game_2BB7A0): archive 7 is `D_FACE.BIN`, two card image sets (0x000+card, 0x200+card,
  285 images of 0x6800 bytes each); what picture the second set holds needs the image format decoded
  (`build/bigname11/arch7.py N` prints archive N's offset table from the ELF).
- `script_op_4174A0_8` (game_378090): five-entry menu gated by flags 0x340 + 5 * D_0048FF28 - 4 + i; what the entries are.
Left, in order (largest first, from `build/bigname11/biggest.py` after `namefill.py --report build/bigname11/report.txt`):
`func_003C8560`, `func_003C45C0` (read45: mixed), `script_op_4171B0_7` (mixed), `func_003C6F30`, `script_op_415250_19`,
`func_00347920`, `func_003CBEB0`, `func_003569F0` (which screen), `script_op_4243C0_60`, `script_op_4243C0_74`,
`func_00351EA0`, `func_003563C0`, `func_00359380`, `script_op_4594B0_63`, `script_op_4594B0_2`, `func_00353ED0`,
`func_00378C20`/`func_00378830` (cursor layouts against `battle_side_move_cursor`).
Field rows not written: `CardModelFit.pad0` is a second scale in percent (`script_op_attack_pair_place`).
