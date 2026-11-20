# bigname7 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname7, 2026-11-21` (14 functions, 2 data). Handbook: the `(bigname7)` lines.
Commented without a name (each comment says what is open):
- `func_003C6F30` (game_3BC880): runs only for card 0x115 actors, scores eight cells (D_00424DE0, element tables).
- `script_op_415250_19` (game_2BB7A0): anim2d times 0xC8/0xC0/0xC4; read their use in anim2d_step_keys.
- `func_003A3C30` (game_39B9F0): a board view switch for script_op_board_cam_next_view; which view?
- `script_op_4243C0_60` (game_3A63C0): one board's sinking floor piece (table D_00424500); check in game.
- `script_op_4243C0_74` (game_3AC190): entries along the cell-flag-0x80 line; m2c draft damaged, read the asm.
Left as they were: `func_003C8560`, `func_003C45C0`, `func_003CBEB0`, `func_00347920`, `script_op_4171B0_7`,
`script_op_4153F0_7` (comments exist), `func_00301730` (banks against channels).
Next largest: `func_00375A80`, `func_00358D70`, `func_003569F0`, `func_00369FD0`, `func_003581B0`,
`func_0033DD40`, `func_00352650`, `func_003339E0`, `func_003D2CD0`, `func_003374A0`, `script_op_424660_24/_21`.
Open: `snd_cmd_song`'s comment (and handbook 1066) says bytes 0 and 1 go to `snd_cmd_voice_song`, which is
its own table entry (kind 0x15): recheck snd_cmd_song's cases 0/1. D_0049D6BA/BB (loaded song group, song) unnamed.
Scripts: `build/bigname7/addlines.py WT` (inserts handbook lines after anchor lines).
