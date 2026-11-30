# typename13 hand-off (unit-local Unk types)

Done (each byte-identical): game_312140 has no UnkRefObject, UnkGroupView, AttrSetView, UnkGeometryAttr or UnkValueAttr left.
geomattr_create returns igRef<igGeometryAttr> (configureVertexArray/setPrimitives), the texture helpers build igTextureStateAttr
(setEnabled, `bool enabled`) and igTextureBindAttr (setTexture); node_* and group_* take igNode/igGroup/igAttrSet, children through
`_childList->get(i)`, casts through igDynamicCast; the blend function calls setSrc/setDst (D_004419E0/E4 typed IG_GFX_BLENDING_FUNCTION).
group_cast stays written out: igDynamicCast makes a branch-likely there. Rows: UnkWorldPos -> Vec4, UnkVertexFormat@game_312140 -> VertexFormat.

Open, in order:
1. UnkBlendFunctionView (game_312140): ssBlendFunctionAttr::_linkMaterial is counted in the game (handbook section 14); the generated
   header has a plain pointer. Marking it `igRef<igMaterialAttr>` (hand) lets the view go; check its other users first.
2. UnkActor2 (game_337FF0, 38 uses): a StageEntry view kept by fold16. Conflicts: 0xB4 scene/model, 0xC0/0xC4 raw void* (igRef in
   StageEntry), 0xC8 heldObject retained by hand (matched actor_set_held_object), 0xD4/0xD8 arrays of 11 objects (StageEntry s32),
   0xDC/0xE0 typed refs (StageEntry igRef<igObject>). Needs a ruling on raw `_ptr` use of an igRef member before the swap.
3. UnkLayerVec4 (kept by ruling typename2); cross-unit prototypes of group_wrap_children/group_take_children/node_get_world_matrix
   in game_32E630, game_337FF0, game_36DCC0 and game_3AC190 still differ from game_312140's.
Scripts: build/typename13/ (check.sh, fd.py UNIT FUNC... compares a function's disassembly, ed.py FILE SPEC exact replacements,
cut.py, addrows.py). Guarded scores moved: hard-functions rows of game_312140 (attrlist_find_type, node_link_blend_materials,
datapump_info_move_tree).
