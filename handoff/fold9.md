fold9 (2026-11-20): CamPose nested into CamNode; game_2BFB00 on stage.h; six size comments settled. Byte-identical.
Done: stage.h `CamPose` (0x88: `UnkPose pose`, `igVec4f target` at 0x74, `f32 distance`); `CamNode` holds `cur`
(0x000) and `saved` (0x234). 91 uses in 7 units moved by `tools/fieldref.py --path CamNode.pose=cur.pose
CamNode.pos=cur.target CamNode.unk80=cur.target.w CamNode.distance=cur.distance CamNode.saved=saved.pose
CamNode.savedPos=saved.target CamNode.savedUnk80=saved.target.w CamNode.savedDistance=saved.distance --apply`.
game_2BFB00 folded (build/fold9/fold2bfb.py): views dropped, UnkCamVec -> igVec4f, CamPose `t[i]` ->
`pose.t.pos/rot/scale.x..w`, focus bytes -> `unk2C0.indices[0]/[1]`, `bits` -> `flags`. That made
script_op_camera_turn_side exact and linked (igVec4f's member-wise copy of `*xform_get_angles(...)`).
camera_node_copy takes and returns `CamPose *` in all four units that declare it (its body copies one CamPose).
Sizes: UnkBattleState/UnkBattleSave tail pads to 0x2868 (game_37E970's memcpy); BoardMarker to 0x80
(board_marker_reset's memset); BlockHeap 0x24/0x28 (heap_init clears 0x2C, sets 0x28 = -1); UnkEffect
`color`/`color2` at 0x4034/0x4038; the 0x10 comment moved from Anim2DResSlot to Anim2DRes.
Open, in order:
1. Other units' `UnkCamVec`-style plain 4-float locals copied from a function result: igVec4f's copy
   constructor changes the copy order (turn_side went 84.8% -> 100%); worth a try in camera drafts still guarded.
2. camera_node_copy and cam_state_copy are the same copy (one inlined, one through pose_copy/vec4_copy); a name
   ruling for camera_node_copy (`cam_pose_copy`?) is the orchestrator's.
Scripts: build/fold9/fold2bfb.py (2BFB00 fold), copybody.py; build/fold9/campose_dry.txt is the dry run.
