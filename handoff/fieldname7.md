# fieldname7 hand-off (placeholder fields: BattlePlayer, WindowMenu, Actor)
Rows: `config/renames.tsv` block `# fieldname7, 2026-12-02` (7 field rows), test-applied together, OK build,
`--check` clean, scores unchanged. BattlePlayer 0x08 `valueLeft`, 0x0F `liveActorCount`, 0x1E/0x20/0x22
`leaderGain`/`leaderHp`/`leaderDefense`, nibbles 0x24 high `gainLevel` and 0x25 low `hpLevel`.
Comments only: WindowMenu 0x00 (page count), 0x04 (entries per page), 0x07 (rows of a page): the redraw in
script_op_side_var_copy passes 0x00 back as setup's per-page argument, which overwrites 0x04 (asm confirms the
`lbu 0x0` argument); left unnamed. BattlePlayer 0x0A (only stored), 0x2C (the next duelist's name), 0x24 low
nibble (allocation row 2). Actor 0x156 (a list line's mark state 0/1/2), 0x16C (no reader).
window_menu_setup's comment now says origin and steps. Handbook 5.1: leader stats fact; the card gain line fixed.
Source comments still say unk1E/unk24_4 in game_37E970 (players_points_init) and 0x1E/0x20 in game_3B1960
(points_store_player): refresh them after the merge applies the rows.
fieldname6 (unmerged when this ran) names WindowMenu 0x08/0x09/0x18/0x1A; this lane did not touch those.
Next, in order: BattlePlayer 0x14/0x1D (0x14 starts as 0x1D, 0-100 edited by script_op_pad_edit_element;
actor_recalc_stats_mode multiplies it by Actor 0x15D and picks D_00421140 element bonuses by thresholds
2000/4000/5000: read that block before naming either, and Actor 0x15D/0x15E/0x15F with it: 0x15E is the
multiplier in actor_add_cell_bonus_at, 0x15F in actor_add_tile_bonus_mode); BoardCell 0x08/0x0A/0x0D
(board_mark_move_range stores a pattern halfword at 0x08); AttackSideState 0x04 (no reader).
Scripts (in `build/fieldname7/`): `check.sh`, `addrows.py ROWS`, `unapply.py`, `docedit.py FILE OLD NEW`, `ucount.py`.
