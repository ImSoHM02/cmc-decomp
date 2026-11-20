fold9 (2026-11-20): CamPose nested into CamNode; six size comments clang's --layout flagged settled. Byte-identical.
Done: stage.h `CamPose` (0x88: `UnkPose pose`, `igVec4f target` at 0x74, `f32 distance` at 0x84); `CamNode` holds
`CamPose cur` (0x000) and `CamPose saved` (0x234). 91 uses in 7 units moved by `tools/fieldref.py --path
CamNode.pose=cur.pose CamNode.pos=cur.target CamNode.unk80=cur.target.w CamNode.distance=cur.distance
CamNode.saved=saved.pose CamNode.savedPos=saved.target CamNode.savedUnk80=saved.target.w
CamNode.savedDistance=saved.distance --apply`; only hand edit: game_36DCC0 camera_state_follow_marker's local is
`igVec4f *pos`. No objdiff score moved (cmprep: changed 0). --layout is clean on stage.h.
Sizes: UnkBattleState and UnkBattleSave get a tail pad to 0x2868 (game_37E970's memcpy); BoardMarker pad to 0x80
(board_marker_reset's memset); BlockHeap 0x24/0x28 (heap_init's 0x2C memset, 0x28 = -1); UnkEffect `color`/`color2`
at 0x4034/0x4038 (effect_update reads 8 bytes); the 0x10 comment moved from Anim2DResSlot to Anim2DRes.
Open, in order:
1. game_2BFB00's `UnkCam`/`CamPose`/`UnkCamSlots`/`UnkCamVec` views to stage.h's CamNode: include stage.h, drop the
   views. Its CamPose reads the transform as `t[12]` + `flags` (24 `->t[` and 7 `.t[` uses, pose_copy's 12): those
   map to `pose.t.pos/rot/scale.x..w` by index, which --path can't do (write them by hand). `bits` -> `flags`,
   `unk190/19C/1A8` -> shake*, `focusEntry/focusEntry2` -> `unk2C0.indices[0]/[1]` (check the lbu/sb widths);
   expect prototype clashes with stage.h's extern "C" block (g_camera's type, camera_nodes_get, cam_set_distance).
2. game_3AC190's `camera_node_copy(UnkPose *, CamNode *)` prototype could take `CamPose *` (2B2C00 defines it on
   CamNode *): its body copies exactly one CamPose.
Scripts: none new (build/fold9/campose_dry.txt is the dry run).
