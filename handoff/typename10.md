# typename10 hand-off (unit-local Unk types)

Done (each byte-identical):
- game_32E630: `UnkAnim` -> `igAnimationCombiner` (AnimHolder 0x20), `UnkAnimNode` -> its `_animHierarchy` (slots 0x58/0x5C are getBoneCount/getJointCount, the counts func_0015B640 sizes the holder's memory fields 0x24/0x28 with), `UnkAnimStateList`/`UnkAnimState` -> igAnimationStateList/igAnimationState, `UnkStatus` -> igResult. pause__9AnimTrackFv 97.27 -> 96.59 (row 610).
- CamNode 0x174 `device` -> `vertices`, 0x178 typed `igRef<igVertexArray>`; game_2B2C00's vtx_write_points_2d prototype takes igVertexArray*.
- CardModelFit 0x00 is `u16 unk0` (lhu in script_op_attack_pair_place); name waits for a second use (bigname11).
- scene.h `UnkAttr` -> igFrustCullTraversal, `UnkAttrState` -> igSorter (_mode, _transparencyDrawMode, _modeMask).
- game_3D4F40 `UnkTimeTraversal` -> igCommonTraversal (getTimeLong, vfunc78 push time, vfunc7C pop; if avname8 renames those slots, follow it here).

Not done:
- Target 2: Track/TimedTrack/AnimTrack already carry the vtable names. The constructors take igRef copies by value (scene_build passes &sp temporaries: AnimTrack two, TimedTrack three plus a word), from StageEntry 0xC4/0xB4/0xC8/0xC0; 0xB4 is `igRef<UnkObjList>`, a placeholder, so the mangled `__ct__` names wait until those template arguments are real.
- open.py list from `UnkTransformView` on (UnkTimeTraversal done; game_312140: igTransform's `_m`/`_transformInput`, but its `UnkRefObject`/`UnkSourceView` views come with it; igTransformSource needs the two slots getAnimationDuration and getMatrix).
Scripts in build/typename10/: check.sh, open.py, addrows.py, retype.py, bufview.py, ed_anim.py, ed_attr.py (one-shot edits, as examples).
