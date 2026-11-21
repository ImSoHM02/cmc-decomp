# bigname13 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname13, 2026-11-21` (12 functions). Handbook: the `(bigname13)` lines.
Note for the 4243C0 opcodes: `D_005033A0` is `g_board` (entrySlots at 0xE0, count 0xDC), not the stage.
Left, in order, with what each needs:
- `script_op_4171B0_7`: stays unnamed (read45, mixed sub-ops).
- `func_00347920` (game_341B00): which text banks the halfword 0x0C and 0x200 + it select in the
  battle message table; read the consumer of the packet (battle screen op 23's drawing).
- `func_003569F0`, `func_00359380` (game_353BD0): which screen; game flag 0x445 is 2 in two-player
  play (pad_select, the pick list), the value 1 is not read.
- `script_op_4243C0_60`, `_74` (game_3A63C0, game_3AC190): which board (60), which ends of the line (74).
- `func_00351EA0` (game_34A070): what fills g_shop_card_list with ids from 0x11C (only it and
  script_op_element_choice_apply use that base).
- `script_op_4174A0_8` (game_378090): what the five flag-gated entries are.
- Then the next placeholders from `namefill.py --report` (bigname12's `biggest.py` sorts them).
Scripts: `build/bigname13/ins.py` (insert a text file's lines after an anchor line).
