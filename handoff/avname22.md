# avname22 hand-off (Alchemy slot families and free functions)
Rows pending for the merge (block `# avname22, 2026-12-07`, 106 rows, test-applied: OK, `--check` clean, reverted):
igVertexStream 0x60/0x64 configure/unconfigure, igVertexArray2 0x54/0x58 configure/unconfigure, 0x5C getVertexCount;
igMemoryDictionary 0x5C-0x80 allocate, deallocate, clear, find, insert, remove, getHashBucket, rehash; the hash trio
getHashBucket/addToHashIndex/rebuildHashIndex (igStringTable's names) on igCallStackTable, igLocationTable, igSymbolTable,
igEventTracker; igEventTracker 0x54/0x58/0x5C allocate/deallocate/clear, 0x80 getNextEventRecord, 0x90 formatEventRecord,
0x9C/0xA0 printEventRecord(s); igTransformSequence 0x80/0x84 set/getKeyframeMatrix, 0x88 removeKeyframe, 0x8C insertKeyframe,
0x90 setKeyframeCount, 0xEC setInterpolationData; igFolder 0x58-0x60 getFileNames/getFolderNames/getEntryNames; igClut 0x54
load; igDisableExt 0x70/0x74 get/setDisable; igImage 0x58 copyRegion, 0x5C resample, 0x64 setImage, 0x88 setPixel.
Free functions: ig_*_table_allocate/deallocate/clear, ig_string_table_get/set_string_count, ig_symbol_table_set_address_range,
ig_matrix44f_make/set_rotation[_angles|_quaternion], _pre_multiply, _pre/post_rotate, _pre_scale, ig_quaternionf_set/get_matrix,
_set_rotation_angles, ig_vec3f_transform_point[_array], ig_vec3f_transform_vector_array, ig_vec4f_transform_array,
ig_vec4f_pack_color, ig_*_meta_field_set_default_value (int, bool, string, unsigned short, enum), ig_meta_object_append_meta_field[s],
ig_meta_enum_create, ig_resource_load[_async], ig_resource_find/append_directory, ig_psx2_visual_context_create/free/load/bind_clut,
ig_object_list_remove, ig_vertex_array_lock_init (really igVertexArrayLock's constructor: a source lane can make it one).
Read, not named: igMemoryPool 0xB0/0xBC (same body in every pool); igEventTracker 0xA4, 0xAC, 0xB0/0xB4; igImage 0x60/0x8C/0x90;
igGroup 0x88 (0 or 1 kind); igContext 0x54/0x58; func_0015E780/0015E830 (class registration, asm, needs a full read).
Source comment to fix in a source lane: alchemy_1DDC30.c igTransformSequence1_5 0x8C says "Removes key index"; it inserts a copy.
Open: the rest of `slotfam.py --unnamed` (rank.py sorts it by symbols + calls); func_0015DBF0.
Scripts (build/avname22/): gen22.py, append22.py, cmt22.py, famcmt.py, fdef.py, strfind.py (from avname21's), rank.py,
gamefuncs.py (game calls to Alchemy func_ names), hb.py (handbook inserts).
