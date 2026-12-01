# fieldname5 hand-off (placeholder fields: card, actor info, board)
Rows: `config/renames.tsv` block `# fieldname5, 2026-12-02` (5 field rows), test-applied, OK build,
`--check` clean, scores unchanged. CardForm 0x0A `evolveLimit`; Board 0x47 `savedCameraMode`,
0x88 `load`, 0xC8 `switchEntry`, 0xFD `topView`. CardData pad 0x0E became `u16 price` + `pad10`
in card.h (shop price; ruling fieldname2, no row).
Commented, no role settled: ActorInfo 0x00 (0xFFFF on reset, no reader), 0x14 (AI criterion 12,
cleared by actor_set_card), 0x1D (card form byte 0x07 via actor_effect_start, no reader), 0x20/0x22
(first two int-list values, save/restore layout); CardForm 0x0B low nibble (effect counter / 2);
Board 0x7C (cells marked, no reader), 0xF8 (an f32 alpha in board_update; type change not tried),
0xFC (fade step).
Next, in order: BoardCell 0x08/0x0A/0x0D (all uses in asm: board_mark_move_range stores a pattern
byte at 0x08 and an index at 0x06 beside the step at 0x04; read the range walks and
ai_build_threat_map first); Board.unkF8 as `f32` (check `= 0` stores stay `sw $zero`); Anim2D
0xC0/0xD4/0xD8/0xE8 in keymgr.h (game_373860 init, anim2d_step_keys asm); placement.h
(UnkWords15 0x108, 0x170, 0x1B8).
Method: `build/fieldname4/infofind.py BASEOFF OFF` for info fields reached through the actor; for
g_board fields, `grep -rnF "0xNN("` over the unit's asm dir and keep the hits whose base came
from `%lo(g_board)` or a Board argument.
Handbook: 7 (shop line) has the price fact and the top-view fade fact; game-structs rows for
CardData, CardForm and Board carry the new notes.
