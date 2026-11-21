# bigname14 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname14, 2026-11-21` (12 functions). Handbook: the `(bigname14)` lines.
Left, in order, with what each needs:
- `script_op_4171B0_7`: stays unnamed (read45, mixed sub-ops).
- `func_00347920` (game_341B00): which text banks the halfword 0x0C and 0x200 + it select; read
  the drawing of battle screen op 23 (func_00349300's packet consumer).
- `func_003569F0`, `func_00359380` (game_353BD0): which screen; flag 0x445 value 1 is not read.
- `script_op_4243C0_60`, `_74` (game_3A63C0, game_3AC190): which board (60), which ends of the line (74).
- `script_op_4174A0_8` (game_378090): what the five flag-gated entries are.
- `func_002DBD90` (game_2D9980): which cell it picks for script_op_4157B0_43.
- `func_002FD830` (game_2FC0B0): per-frame sound load work; read the asm (read26's note).
- `script_op_4152E0_2`/`_3` (game_2BB7A0): stay unnamed with their full comments (D_FACE loaders).
- Then `namefill.py --report` and `build/namefill/placeholders.txt` (sort its rows by size).
Open doubt: `BattlePlayer` halfword 4 is "gain" in fold18 but `battle_strength_share` uses it as
a cost limit against the members' 0x140 sum; one of the two readings needs a second look.
Scripts: `build/bigname14/cmt.py NAME...` prints the comment above each function.
