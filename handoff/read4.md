# read4 hand-off (naming game_35A5E0, game_36DCC0)

Rows: `config/renames.tsv`, block `# read4, 2026-11-20` (41 functions, 11 types; no data rows).

Functions left unnamed, in order of value:
- game_35A5E0 asm: `func_0035B070` (board per-frame update, 4560 bytes), `func_0035C240` (cursor ray pick? builds an igRay from the camera), `func_0035D610` (board scene nodes, uses `func_0035D580`), the four geometry builders `func_0035F950`, `func_0035FE40`, `func_00360360`, `func_00360860`, `func_00361BA0`, the grid builders `func_00360E80`/`func_003613E0`, the actor steps `func_00362380`, `func_00362BF0`, `func_003631A0`, `func_00363BD0`, `func_00362940`, the highlight makers `func_00364420`/`func_00364820` (`func_00364D50` wraps the second).
- game_35A5E0 C: `func_0035EA20` (callee `func_0033A450` unknown), `func_00363B20`, `func_003646D0`, `func_00364D60`, `func_00364ED0`, `func_003651C0`: the step functions need the meaning of the cell marks first.
- game_36DCC0: `func_0036DEF0` (needs `func_002B3100`), `func_0036E010` (target `D_004FE9C0` unknown), and the empty state handlers `func_0036DF30`, `func_0036DF40`, `func_0036DF50`, `func_0036E0B0`, `func_0036E140` (commented, not named).
- Data: `D_005055C0` (deleted by `board_destroy` through `func_003A5010`), `D_005055B8` (item list), `D_00417150`-`D_00417178` (step templates).

Field proposals for other headers and units (not applied):
- `include/game/board.h` `BoardView`: `sizes`/`size` -> `grids`/`gridIndex` everywhere (all local board copies use the same pair); `ids` -> `entrySlots`.
- Local board views in game_2BFB00, 2CB350, 2E1850, 2E2C60, 32B1C0, 3BC880: `unkD8` -> `entrySlot`, `unk45`/`unk46` -> `cameraMode`/`nextCameraMode` as in game_35A5E0. `UnkBoard373` (game_373860) is the same board: `Board` or a view name.
- `include/game/stage.h` `UnkCamNode`: `unk2C0.index` is the camera node number for state 6, `unk2C0.value` the wait time of states 14/15.

Note for the merge: the type row `UnkBoard -> Board` also rewrites the example in `docs/contributing.md` "Naming" (`UnkBoard` becomes `Board`); fix that line by hand after `rename.py --apply`.
