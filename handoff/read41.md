# read41 hand-off (game_2AFC10 naming)

Rows: `config/renames.tsv` block `# read41, 2026-11-20` (46 functions, 4 data, 12 types).

Functions left unnamed, in order:
- `func_002B2300`: a func_002B17D0 variant with two more arguments (sound code, game_2FC0B0; calls func_0014F460).
- `func_002B20A0`: the 24-bit value of a record of the 0x40C850 table (likely a disc position; check func_00301DB0).
- `func_002B1770`, `func_002B1790`, `func_002B17B0`: load-slot fields 0x10, 0x14, 0x16 (0x14/0x16 meaning unknown; script_op_board_load).
- `func_002B12D0`: twin of vec4_set; needs a distinct name (orchestrator's call).

Types: the six local transform views (XformVecs, XformFloats, XformQuat, XformAngles, XformRotView,
XformFlagsView) should fold into one `Transform` from `include/game/actor.h`'s UnkTransform once a lane
checks the bytes; `UnkRotObj`, `UnkAngles2B1`, `UnkAngleSrc2B1` (guarded bodies) are not renamed.

Shared-header field proposals:
- `include/game/actor.h` UnkTransform -> `Transform` (type row; it is used by many units, so not in this lane).
- `include/game/stage.h` UnkPose -> `Pose` (transform plus its matrix, func_002AFDA0).
- UnkCamNode.unk84 (0x84) -> `distance` (cam_set_distance, as CamPose.distance in game_2BFB00); 0x74 `pos` is the look-at target.
