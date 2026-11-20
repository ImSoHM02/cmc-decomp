# read51 hand-off (readability, game_32E630 and game_2D9980, second pass)

Rows: `config/renames.tsv` block `# read51, 2026-11-20` (17 functions). Handbook line after the linked-entry opcodes (7.3).

Functions left under placeholders, in the order I would take them:
- game_2D9980: `script_op_4157B0_32` and `_53` (turn actors 20-29 to 90 degrees with anim_start and fade some of them by the player's stat unk12; purpose of the row open), `_35` (cost-payable actors' mode at 0x155), `_36` (1424 bytes, spawns and links entries), `_42` (jump on info bit 3 or leader; bit 3's meaning open), `_30`/`_33`/`_40`/`_49` (fill registers 0-3; the values' use is open), `_39` (stores at Track 0x9C, field role open), `_43` with `func_002DBD90` (cell pick open).
- game_32E630: `func_00333260` (collects and sorts camera paths with camera_path_compare; igActorInfo meta), `func_00330480` (2544 bytes, caller func_00337FF0, uses gfx_attrs_make_transparent/undo), `func_0032F580`, `func_00337F00`/`func_00337A60` (node list for scene_lighting_off), the ref getters `func_00331110`/`func_003314F0`/`func_00332D20`/`func_00333FB0`/`func_003370F0` (wait on the role of the object at 0x10/0x18/0xA8), the stubs `func_0032E630`/`func_0032E6B0`/`func_0032E6C0` (no evidence for a role).

Proposals for other headers and types (not applied):
- Track slots 0x20/0x24 (`include/game/track.h` `unk20`/`unk24`): 0x20 takes a start and end in frames (AnimTrack's func_003322F0 passes them to setRange as nanoseconds, TimedTrack's func_00331660 seeks to the start); a name like `setFrames` would fit both, but wait for slot 0x24 (func_003323E0/func_00331780).
- `UnkLightSet` means two different types: game_3239B0's 64-slot class and game_32E630's 0x60-byte entry set (stage.h 0x10C, game_2AB7A0, 2C3500, 337FF0). Give game_32E630's one its own name (`EntryLightSet`) in stage.h and its users in one fold; a unit-scoped row alone would split stage.h's pointer type from the unit's.
- game_337FF0's `UnkActor2.counter` (0x10C, type `UnkCounter`) is the stage entry's light set that func_00334EB0 builds (func_00337180 stores it at 0x10C; lightset_remove_light/lightset_delete act on it): field name `lights`, type the entry light set.
