# fieldname6 hand-off (placeholder fields: Anim2D, Board, BattleState, WindowMenu)
Rows: `config/renames.tsv` block `# fieldname6, 2026-12-02` (12 field rows), each batch test-applied, OK build,
`--check` clean, scores unchanged. Anim2D 0x50 `keyWait`, 0x54 `frameTime`, 0xC0/0xC4/0xC8 `loopStart`/`stopTime`/
`seekTime`, 0xD8 `skipButtons`; Board 0xF8 `topViewAlpha`, 0xFC `topViewFadeStep`; BattleState 0x8A0 `player0Name`;
WindowMenu 0x08/0x09 `originX`/`originY`, 0x18/0x1A `stepX`/`stepY`.
Types changed in the headers (bytes unchanged): Anim2D 0x50 and Board 0xF8 `s32` to `f32`; Anim2D 0xD4 a function
pointer `void (*)(struct Anim2D *)`. rename.py refuses a row for 0xD4 ("not a field of Anim2D"): its field parser does
not read function-pointer members, so 0xD4 keeps `unkD4` until the tool handles them (proposed name `onRefresh`).
Commented, no role settled: Anim2D 0xE6/0xE8 (the data's first two header halfwords, no reader).
Next, in order: WindowMenu 0x00/0x04/0x07 (window_menu_setup sets pages, a per-page size and rows, but
game_2E7D50's up/down wrap and script_op_side_var_copy's redraw pass them in ways that don't agree yet: read
both before naming); BoardCell 0x08/0x0A/0x0D (asm only: board_mark_move_range, ai_build_threat_map);
placement.h (UnkWords15 0x108, 0x170, 0x1B8); BattlePlayer 0x2C (players[i].unk2C is the next duelist
record's name at 0x8A0 + (i + 1) * 0x54, so it is an overlay, not a field of the player).
bigname21's list is partly stale: ScriptData 0x71 (`restartRequested`) and CardData 0x0C are already named.
window_menu_setup's comment calls 0x18/0x1A "the list position"; they are the column and row steps (fix it in a
lane that may edit game_378090.c).
Scripts (in `build/fieldname6/`): `check.sh` (split, OK build, score compare), `ucount.py HDR N`,
`infofind.py BASEOFF OFF`, `unapply.py` (turns applied member names back while keeping comments and types).
