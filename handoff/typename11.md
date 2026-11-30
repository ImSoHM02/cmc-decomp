# typename11 hand-off (unit-local Unk types)

Done (each byte-identical):
- Actor 0x11C/0x124: `ActorClip clip`/`nextClip` (slot, index); actor_play_clip_object prototypes name their parameters.
- `D_004933B0` is `MenuList` in shop.h (`entries[0x118]`, then `marks`, the object g_actor_set names); script_op_actor_clone 98.85 -> 98.28 (row 143, declaration order only).
- game_312140: `UnkTransformView`/`UnkSourceView` -> igTransform/igTransformSource (`getAnimationDuration` through igTransformSequence); node_tree_anim_duration returns and keeps `long`.
- `UnkObjList` -> igActor (StageEntry 0xB4, RefArray owner): getParentCount/getParent, `_modifierList`, `_appearance`.

Open, in order:
1. game_3654B0's prototype of node_tree_anim_duration should be `long ... long depth` (cam_anim_play 81.26 -> 83.47, cam_anim_start 78.72 -> 81.16) but config/gate_known.txt lines 111/112 need new fingerprints with it (same mask finding); a lane allowed to edit gate_known does both.
2. Track constructors' `__ct__` names: 0xB4 is igActor now, but 0xC0/0xC4/0xC8 are still `igRef<igObject>`; find those element types first (ruling bigname13: write the mangled name once).
3. StageEntry 0xB4 field name (`unkB4` -> `model`?), 9 uses in 6 units; D_004933B0 symbol name (proposal `g_menu_list`).
4. open.py list: `UnkRefObject` (game_312140, igNode-like: 0x54/0x58 getParentCount/getParent), then UnkLayerVec4 (kept by ruling typename2), UnkWorldPos, UnkActor2 ... skip placement.h and UnkSideCell.
Scripts: build/typename11/ (check.sh, fdiff.sh on the objdiff object, open.py, ed_*.py one-shot edits).
