# read3 hand-off (game_2A7270, game_2AB7A0)

Rows: `config/renames.tsv` block `# read3, 2026-11-20` (78 rows, not yet applied; `rename.py --apply --lane read3 --dry-run` ran clean).

Functions left unnamed (comment written where the role is partly known), in order of value:
- `func_002AB330` (game_2A7270, 992 bytes asm): reads the pads for many callers (scripts, message windows, `flag_get_number`); name it once its return is read.
- `func_002A9E20` (main's per-frame draw), `func_002A8B30` (view step), `func_002A89A0` (debug font setup), `func_002AA9C0` (stick callback, 0x24), `func_002AA810`, `func_002A9A00`, `func_002A8E40` (interface manager virtual 0x54), `func_002A8E10` / `D_004864E0` (an object the window gives; perhaps the visual context, unproven).
- game_2AB7A0: `func_002ADD50`/`func_002ADDE0`/`func_002ADE70` (entry draw passes; name after func_00337FF0, func_00338600, func_00338D70), `func_002ACC40`, `func_002AC750`, `func_002AE540` (clip->wait), `func_002AE590` (twin of `stage_entry_next`), `func_002AE8B0`, `func_002AF8A0`, `func_002ABC60`.
- Out-of-line `igRef` helpers (`func_002AD030`, `func_002AD0B0`, `func_002AD170`, `func_002AD180`) and `func_002AFB80`/`func_002AFC00`: per the read1 ruling they want mangled names (`__ct__...igRef<...>Fv`, `__as__...`); do them after the type rows are applied.

Field proposals (not applied):
- `include/game/stage.h` `UnkStage`: `unk7618` is the byte the loader jobs and `func_002AF8A0` test (the handbook calls it busy); confirm before naming. `UnkStageEntry` unkB0/unkB4/unkC0/unk148/unk16C/unk170/unk184 not worked out.
- game_2A7270 local types: `UnkTimedObj` is the pad record (proposed `PadRecord`: buttons at 0x110 from the interface callbacks, key masks 0x116/0x118, motor slots 0x138); `UnkFlagsObj` is the pads object at D_00486550 seen whole (flags 0x2B4, controller-manager ref 0x2B8); `UnkView` row given as `DebugFont`.
- `UnkCamNode` fields left alone (read4's camera/board units use them).

Scripts: `build/read3/addcomments.py SOURCE SPEC` inserts a wrapped comment above each named function (spec lines `NAME<TAB>text`; skips ones that already have one).
