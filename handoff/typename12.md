# typename12 hand-off (unit-local Unk types)

Done (each byte-identical): game_3654B0 declares node_tree_anim_duration as `long (igNode *, long)` (gate_known 111/112 refreshed);
StageEntry 0xB4 `model`, 0xC0 `root` (`igRef<igNode>`), 0xC4 `igRef<igAttrSet>`; Scene 0x185DC `overlay` (screen-size sprite);
game_312140's attrlist_add_* now build igRef<igDepthWriteStateAttr/igDepthStateAttr/igBlendStateAttr/igLightingStateAttr/
igCullFaceAttr/igMaterialModeAttr> with `bool enabled` parameters (the game passes the word through unconverted, so `bool` matches).

Open, in order:
1. Track constructors' `__ct__` names: not written. scene_build passes the 0xC4 igAttrSet ref (and 0xB4 / 0xC0 refs) by value,
   but a copy of igRef<igAttrSet> and a conversion to igRef<igNode>/igRef<igGroup> give the same bytes, so the parameter
   class inside the mangled name is unsettled; needs a ruling or other evidence. 0xC8 has no use outside the destructor.
2. UnkRefObject (85 uses left): next geomattr_create (igGeometryAttr; UnkGeometryAttr view's configure/setPrimitives),
   attrlist_add_texture_state / _texture_bind (slots 0x78/0x7C not in the generated headers), then the node functions
   (UnkGroupView -> igGroup, node_* -> igNode). func_00161B00 now takes `igObject *`.
3. Then UnkLayerVec4 (kept by ruling typename2), UnkWorldPos, UnkActor2; skip placement.h and UnkSideCell.
4. D_004933B0 -> g_menu_list is a row only (no symbol renames in this lane).
Scripts: build/typename12/ (check.sh, fdiff.sh, open.py, addrows.py, ed_*.py one-shot edits).
