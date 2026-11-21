# bigname16 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname16, 2026-11-22` (13 functions, 2 fields). Handbook: the `(bigname16)` lines.
Settled: a type 7 card effect's sub-type is `actor_effect_apply`'s kind, so 0x11/0x12 (and flag 0x4D1) mean helps/hurts;
actor 0x158 `value` is what a card counts against the battle's value limit (`BattlePlayer.unk0C`, rows at D_00424166).
Header comments to fix (not in this lane's files): `Actor.unk11C`/`unk124` in `include/game/actor.h` say "a board cell";
they hold a clip slot and index (playing and next, `actor_play_clip_object`); the `UnkCellXZ` x/z names follow the old reading.
Left, in order, with what each needs:
- `func_003569F0`, `func_00359380` (game_353BD0): which screen; D_004934E5-EC are scratch bytes shared by many screens,
  so trace the script that calls entry 109 of the 0x417200 table instead.
- `script_op_4243C0_60` (game_3A63C0): which board (cells 0x13-0x73 to entry slots by D_00424500).
- `func_00342C40` (game_341B00): which six-way choice the ring shows (glyphs 2-6/14, 9-13/15, 16-27).
- `func_00337F00` (game_32E630): comment rewritten (lists unlit sets, scene_lighting_off); a name once entry_tint_init's use is clear.
- `script_op_4171B0_7`, `script_op_4152E0_2`/`_3`, `func_003C45C0`, `func_003C6F30`: stay unnamed (read45, bigname6).
- Then `build/bigname16/biggest.py` (bigname15's script with R set to this worktree).
