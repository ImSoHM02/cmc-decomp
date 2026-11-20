# bigname2 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname2, 2026-11-20` (9 functions); handbook lines `(bigname2)`.
Commented, not named (open parts in their comments):
- `func_003C8560` (game_3BC880, last AI stage): serves AISettings kinds 20 (partner in `arg`),
  8 (group leader) and 9 (members). Open: how the kind-20 attack rating combines its terms, and
  the 0x2000 band test on reach values. A name like `ai_decide_linked_actors` needs that read.
- `func_003C45C0` (stage 5): criteria 48-51, the condition lists and criterion 52 (effect
  rating). Mixed results (0x4000 effect use, 0x8000/0xC000 from list 1), so read45 applies.
- The 0xDC0 record (four pairs of weighted score and raw sum: none, attack, walk, effect) needs a
  type change in `include/game/ai.h` (pad0DC0 -> an array of 32 records); a header lane does that.
Left, in order:
- `func_00350A90` (game_34A070, op table 0x417200 entry 72): a 4-column grid (0x78 px) of the menu
  at D_005051C0 with two cursors (C0/C1), page D_005051C4; read with `script_op_menu_cursor_frames`.
- `func_003147C0` (game_312140, material conversion in `scene_build`): not started.
- `func_00347920` (game_341B00, 1.6 KB): looks like a twin of `battle_screen_put_card_effect_text`
  for `func_00349300`; compare the two.
- `func_0037C660` (game_378090): the ready check of `script_op_two_player_setup_menu`.
Scripts: none new; bigname1's `cases.py` still works.
