# read30 hand-off (game_2D2310 naming)

Rows: `config/renames.tsv` block `# read30, 2026-11-20` (35 functions, 10 data, 3 unit-scoped types). Every function has a comment.

Functions left without a name (comment only), in order of value:
- `func_002D2A80` (dispatcher of jtbl_00415750) and `func_002D57C0` (jtbl_004157B0, which continues in game_2D9980): the handlers are mixed (board fade, pad moves, actor lists; cards, items, actors), so no single object to name them by.
- `script_op_415750_0`/`_1`: raise and lower `g_board->unkF4` 0-255 (func_00364420 first; removes the board's scene nodes refC0/refB8 at the end). Name once func_00364420 and BoardView.unkF4 are known.
- `script_op_415750_2` (cursor cell tests), `_15` (pad branch for the selected actor), `_8` (actor flag 0x1000).
- Asm, not read: `script_op_415750_3`, `_6`, `_7` (actor moves over the board with the camera), `script_op_4157B0_10`, `_11`, `_14`, `_21`.
- Trivial: `script_op_4155F0_78`, `_80`, `script_op_415750_9`..`_13`, `script_op_4157B0_5`, `_6`.

Proposals not in rows (need the orchestrator):
- `func_002D7760` -> `__dt__8UnkActorFv` (deleting destructor; destroys the list at 0x210; board_actors_destroy). Kept out: a compiler-made `UnkActor` destructor elsewhere would clash.
- `func_002D9970` -> `__ct__8UnkVec3fFv` (empty constructor; also called by game_3B1960, check its type there).
- Fields of shared headers: `BoardView.unkF4` (0-255 level the two fade opcodes drive), `UnkActor.unk204` (index of a second stage entry, shown/hidden with flag 0x400), `UnkActor.unk1FA` (source slot of a clone, script_op_4157B0_0), `UnkMenuState.unk04` (first visible row of a 5-row list window, script_op_4157B0_12).
- Globals shared with other units, left for their lanes: `D_004933B0` (slot list), `D_004934ED` (list sort key 0-4).

Scripts: `build/read30/addcomments.py` (inserts comments above functions by name).
