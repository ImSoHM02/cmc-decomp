# alchsrc1 hand-off (Alchemy free functions made members)

Done, each byte-identical with no objdiff score moved (only the renamed symbols changed in the report):
- igGroup: `appendChild(igNode *)` (was func_00214250), `removeChild(int)` returning `igRef<igNode>` (func_002143F0;
  the hidden return pointer stays in a0 with `this` in a1, as the free function had it), `removeChild(igNode *)`
  (func_00214590), declared in include/alchemy/igGroup.h. Game callers in eight units are member calls; scenegraph.h's
  free declarations and the private ones in game_312140 and game_35A5E0 are gone (game_35A5E0 casts its AttrSetView
  `refE4` to igGroup, since AttrSetView is the game's partial view of an igGroup).
- igAppearance: `attachGraph` / `detachGraph(igModelViewMatrixBoneSelect *)` (func_002001D0/func_002001E0), the
  `_attachedGraphs` append and remove-all; handbook 19 Corrections row extended. game_337FF0 now includes igAppearance.h.
- The rows' symbols were applied with `tools/rename.py --apply --lane alchsrc1`, and the source edits were kept
  (the C changed with the symbol). Rows `ig_realloc` (func_0014F4F0) and `ig_free` (func_0014F780) are pending: plain
  C names, so the merge's rename.py applies them in every unit.

Open, in order:
1. func_00161DD0 (igObjectList remove-all from start, returns the count): make it an igObjectList member (`removeAll`?)
   in include/alchemy/igObjectList.h; callers are alchemy_1169E0 (memory-file unregister) and detachGraph in
   alchemy_1DDC30 (declared there with `void *list`).
2. func_0014F610 (the free that func_0014F780 forwards to) and func_0014F600 (realloc wrapper) have no names yet.
3. AttrSetView (board.h) could become igGroup if game_35A5E0's bytes stay; check board_clear's score.
Scripts: build/alchsrc1/check.sh (split, OK build, objdiff report, compare with report_start.json), e1-e3.py edits.
