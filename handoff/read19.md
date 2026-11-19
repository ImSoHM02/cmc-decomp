# read19 hand-off: naming game_2C3500

Rows: `config/renames.tsv` block `# read19, 2026-11-20` (47 functions, 1 data, 1 type). Handbook: the (read19) line in 3.12.

Left unnamed, in order of what to read next:
- `script_op_415470_0` (1344 bytes, asm): makes an entry from an archive file or straight (func_002B16C0 decides); comment from m2c only. Name it beside `script_op_415470_29` (`script_op_entry_load`) once func_002B16C0 has a role.
- `script_op_415470_22`: the D_00486520 calls by stage slot; name once `func_00324890`/`func_00324DA0`/`func_00324E50`/`func_00324F70` (game_3239B0) have roles.
- `script_op_415500_3` (11,440 bytes, asm): pad, camera states and board_marker_step; a unit of its own.
- `script_op_415500_1` (func_00328FD0), `script_op_415500_11` (func_0032A620): wait for those callees' names.
- Empty and skip opcodes `script_op_415410_12`, `_13`, `_15`-`_20`, `script_op_415470_16`, `script_op_415500_5`, `_10`: no name (comments say what they skip).
- `script_op_415470_17`, `_21`, `_23` are named from the m2c drafts (comments say so); check them when they get C.

Proposals for other headers and units:
- `UnkEntryLink` in game_35A5E0 is the same member as this unit's `UnkLink2C` (row to `EntryLink`): unify both as `EntryLink` in `include/game/stage.h`, and `StageEntry.unk120` becomes that type (`char unk120[4]` today, the link's flags; 0x128 `next` is its target).
- `Track` (include/game/track.h) slot `unk24` is the set-up (`func_003323E0`): `setup` once its arguments are named.
- `UnkBoard2C.lightIndex` (0x40) here; game_2BFB00 and game_2CB350 read the same field as `unk40`.
- `jtbl_00415500` could become `g_script_marker_ops` and `D_00415470` `g_script_stage_ops` (data rows not written: the tables are still in asm data).
