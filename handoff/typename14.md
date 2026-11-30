# typename14 hand-off (unit-local Unk types, repeated prototypes)

Done (byte-identical): game/scenegraph.h declares group_wrap_children, group_take_children, node_get_world_matrix (returns
igMatrix44f by value, `s64 frame`) and node_visit_tree_with_matrix once; game_312140, 32E630, 337FF0, 36DCC0, 3AC190 include it.
game_36DCC0's UnkNode is igNode (getParent(0), `_name._string`); UnkActor2::unkC4 is `igAttrSet *`; ray_probe_cast takes
`igNode *` and the visitor. cam_anim_get_view 92.4% -> 89.7% (row: the caller saw a 32-bit frame); its gate_known fingerprints
(lines 116/118) need refreshing: same findings plus a dead `a4` leftover at node_visit_tree.

Open, in order:
1. UnkBlendFunctionView: retyping `_linkMaterial` as igRef breaks matched actor_set_blend (game_337FF0). `blend->_linkMaterial =
   material` matches the objdiff base object but the full build swaps s0/s1 (colouring); three spellings tried. Needs a ruling:
   keep the raw pointer (then node_link_blend_materials' redundant null test has no natural raw spelling) or guard actor_set_blend.
2. UnkActor2 -> StageEntry (conflicts as in typename13's hand-off; 0xC4 now typed igAttrSet *, StageEntry has igRef<igAttrSet>).
3. Actor.cur.pos cannot be igVec3f: `.w` is read and written by matched code (game_2D2310 633, 2159; game_2BB7A0 260; game_2BFB00 821)
   and rot sits at 0x10. The cast view in script_op_actors_move_onto_board stays listed.
4. UnkLayerVec4; func_00214590 / func_00214250 are also declared differently per unit (void * in game_337FF0).
Scripts: build/typename14/ (check.sh, fd.py, fdfull.py = fd.py on the full-build object).
