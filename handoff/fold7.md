fold7 (2026-11-20): more per-unit views folded into shared types, each commit byte-identical.
Done: game_33D360 uses layer2d.h's `ColorChannel` (0x4 `bits`, 0x8 `parent`) and scene.h's `Scene`/`DrawCommand`;
stage.h's UnkCamNode is `CamNode` (12 units) with read29/read41 names (0x84 `distance`, 0x150-0x15C fov/nearZ/farZ/
aspect, 0x160 `screenOffset[2]`, 0x168 `pointsOffset[2]`, 0x188 `color2`, 0x190-0x1A8 shake, 0x2B8 `savedDistance`),
0x174/0x178 `igRef` members (`device` is `igRef<igVertexArray>`); game_2B2C00's and game_2AFC10's camera views folded;
game_2CB350/2D2310/2E7D50 declare `g_scene` through scene.h.
Pitfall: `cam->device` held camera_node_draw_points back (game55): func_001DA0B0/func_001DA0D0's prototypes moved
into a braced extern "C" right after it. Range ends spelled as addresses: `node + 1`, `obj->pointsOffset`, `&obj->color2`.
Guarded draft moved: game_33D360 image2d_bank_draw_quads 98.92% -> 98.67% (context now an igRef; row updated).
Open, in order:
- game_2BFB00's UnkCam/CamPose: CamNode's layout (0x00-0x88 pose + vec4 look-at + distance, again at 0x234; no
  overlap with projection, viewclust's 144 bytes was wrong). Folding needs `CamPose cur`/`saved` in CamNode
  (cam_state_copy takes CamPose *): every camera `->pose`/`->pos`/`->distance`/`saved*` use in 12 units moves to
  `cur.`/`saved.` (StageEntry has `pose`/`pos` too: rename by type, not text), and 0x74 becomes a 4-vector.
- game_300F70's UnkCam300 stays a view: stage.h brings actor.h's `g_board_actors` (UnkActor[32]), which clashes
  with its guarded code's UnkActor300; fold UnkActor300 first.
- game_32E630 UnkScene vs StageEntry (fold6's item 2, needs a ruling).
Scripts: build/fold7/fold.py FILE 'old@@new' ... (text replace, \n allowed), camren.py, cmprep.py OLD NEW.
