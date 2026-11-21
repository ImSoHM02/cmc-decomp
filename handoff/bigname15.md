# bigname15 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname15, 2026-11-22` (11 functions). Handbook: the `(bigname15)` lines.
Settled: `BattlePlayer.gain` keeps its name; `battle_strength_share` compares the members' summed cost with it.
Left, in order, with what each needs:
- `func_00347920` (game_341B00): which message banks its two numbers select (halfword 0x0C as is,
  where the range page adds 0x200); its caller is now `battle_screen_actor_effect_text`.
- `func_003569F0`, `func_00359380` (game_353BD0): which screen; flag 0x445 value 1 is not read.
- `script_op_4243C0_60` (game_3A63C0): which board (cells 0x13-0x73 to entry slots by D_00424500).
- `script_op_4243C0_77` (game_3AC190): 0x11 / 0x12 in register 1 likely raise / lower; check the
  effect texts of types 6 and 7 before a name.
- `func_0037C660` (game_378090): what actor 0x158 (`value`) is; then the stage-limit table D_00424160.
- `func_00342C40` (game_341B00): which six-way choice the ring shows.
- `script_op_4171B0_7`, `script_op_4152E0_2`/`_3`: stay unnamed (rulings read45, bigname6).
- Then `build/bigname15/biggest.py` (reads `build/namefill/placeholders.txt` after `namefill.py --report`).
Scripts: `build/bigname15/cmt.py` (replace the comment above an INCLUDE_ASM), `rep.py` (replace a
comment by its first words), `ins.py` (insert a comment before an anchor line).
