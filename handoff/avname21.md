# avname21 hand-off (Alchemy slot families and math/pool free functions)
Rows pending for the merge (block `# avname21, 2026-12-02`, 65 rows, test-applied: OK, `--check` clean, reverted):
igLocationTable 0x54-0x6C get/setLocationCount, getLocation, findLocationIndex, findLocation, appendLocation,
findOrAppendLocation; igSymbolTable 0x68/0x6C findOrAppendSymbol/appendSymbol; igCallStackTable 0x54-0x68
get/setCallStackCount, getCallStack, appendCallStack, findOrAppendCallStack, findCallStackIndex; igNamedPoolTable
0x78/0x7C readFromRegistry, 0x80/0x84 get/setContextInfo, 0x88/0x8C get/setPoolInfo, 0x94/0x98/0x9C
activate/deactivate/resetPools, 0xB8/0xBC create/releaseContextInfo; igUserInfo 0x8C/0x90/0x94 get/remove/addProperty;
setVisualContext on igLightAttr 0x98, igRenderListAttr 0x78, igTextureAttr 0x88 (reflected _vc).
Free functions: ig_matrix44f_* (make_identity, transpose, multiply[_aligned], copy, set/get_translation, make/set_scale,
invert, get_determinant, get_adjoint, make_orthographic/frustum/perspective/look_at[_direction]), ig_vec2f/3f_lerp,
ig_vec3f_cross, ig_vec3f/4f_transform_vector, ig_vec4f_transform, ig_quaternionf_multiply, ig_calloc[_aligned],
ig_malloc_aligned, ig_meta_object_get/find_meta_field, _get_meta_field_count, ig_float_meta_field_set_default_value,
ig_psx2_multi_texture_ext_set_blending_state/_function. Handbook 2.6 has the projection fact.
Read, not named: igMetaField 0x60 (int form of getTypeSize; no word for it); igNamedPoolTable 0x90 (_flags is our
name), 0xA0, 0xAC, 0xB0/0xB4; the tables' hash slots (0x70-0x78; free setters ig_*_set_hash_capacity already exist,
so a member setHashCapacity would blur the two); matrix rotation forms 0x1DA430/0x1DA4B0/0x1DA890/0x1DA810/0x1DA850.
Open, in order: igVertexStream 0x60/0x64 with igVertexArray2 0x54; igDirEntry 0x70/0x74/0x78; igMemoryDictionary
0x5C-0x80; igEventTracker; quaternion/matrix conversions (0x1DBAC0, 0x1DBE00, 0x1DBED0); the rest of slotfam --unnamed.
Scripts (build/avname21/): gen21.py, append21.py, cmt21.py (from avname20's), famcmt.py (unnamed families with their
header comments), fdef.py (a func_'s comment and body), strfind.py.
