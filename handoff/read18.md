# read18 hand-off (naming game_2BFB00)

Named in `config/renames.tsv` block `# read18`: 37 functions and 2 unit-only types (`CamPose`, `CamPreset`). Every function of the unit has a comment; fields renamed in the source (`target`, `distance`, `focusEntry`/`focusEntry2`, CamAnim `clip`/`pos`/`speed`).

Left unnamed (behaviour in their comments, evidence too thin for a name):
- `script_op_415300_24`..`_27`, `_32`, `_33` (empty) and `script_op_415410_0`..`_5`, `_9`..`_11` (skip operands): no names needed unless a style for empty opcodes is ruled.
- `script_op_415300_31` (calls the empty `func_0036D0E0`), `_39` (vectors at 0x190/0x19C, frames at 0x1A8, flag 0x100: maybe a shake), `_40`/`_41` (g_cam_anims vectors 0xB0/0xC0), `_44` (projection values 0x154/0x158), `_50` (turn relative to an actor; asm), `script_op_4153F0_4`..`_7`.

Proposals for other units (not applied):
- `func_0036CF60` -> `cam_anim_set_flags` (game_3654B0: replace/add/clear the current entry's flags by mode sign).
- `func_002B2810` -> `cam_move_target` (Vec3 version of `func_002B2850`, which animates the 0x74 target); `func_002B2860`/`func_002B28A0` -> `cam_set_distance`/`cam_add_distance`; `func_002B4920` -> `cam_stop_anims`.
- `D_004869B8` -> `g_light_set` (UnkLightSet, game_3239B0; lights removed by `func_00326140`).
- `UnkCam` (game_2BFB00 view of g_camera) should merge with stage.h's `UnkCamNode` when that type is named; its 0x000 member is `CamPose`.
- `func_00326870` -> `scene_set_clear_color` (game_3239B0: writes g_scene->clear).
