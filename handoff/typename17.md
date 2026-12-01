# typename17 hand-off (unit-local Unk types)

Done (each byte-identical): rows for UnkLightSet -> LightSet and its `__ct__`/`__dt__` symbols (pending; the merge's
rename.py applies them, the type row rewrites the mangled names). actor_part_detach's part is the
igModelViewMatrixBoneSelect (its children's list is igGroup::_childList); `group_count` (the if-form child count) moved
from game_312140 into game/scenegraph.h, since igGroup::getChildCount's ternary compiles to movz in game code.
UnkClock gone (g_cam_anims[cur].end/.pos). Clip 0x18 is an igSkeleton (findBone), 0x1C an igSkin (track.h ref1C typed);
UnkClipObj and UnkClipObj337 gone. UnkRect33D is Image2DRect; its bounds are bottom/top/right/left as RectF.

Open, in order:
1. alchemy_1DDC30's func_002001D0/func_002001E0 (outside this lane's files): typed as igAnimationDatabase skeleton-list
   add/test; they are igAppearance `_attachedGraphs` (0x14) append and remove-all (returns count > 0). Retype and fix the
   comments, then give one declaration (game_337FF0 has the right types now).
2. Clip.ref18 is still igObjectRef: igRef<igSkeleton> would change func_00332D20's copy; try it with a check.
3. UnkLayerVec4 (53 uses) and UnkActorVec4 (34) are deliberate plain copies of igVec4f (constructor emitted out of line
   otherwise, see layer2d.h): leave unless a lane can show the bytes stay. UnkTempActor (25) next by open.py.
Scripts: build/typename17/ (check.sh, fdfull.py UNIT, open.py, addrows.py, e2-e8.py edit scripts).
