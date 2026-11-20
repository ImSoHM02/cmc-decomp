# read36 hand-off (game_3B1960 naming)

Rows: `config/renames.tsv` block `# read36, 2026-11-20` (27 rows). Handbook: end of 3.1, line `(read36, game_3B1960)`.

Functions left unnamed, in order:
- asm: script_op_424660_10/_11/_12 (actor 0x156 fields cleared, D_00504188/D_0050418A, text packets), _19, _21/_22/_24 (sorting with sort_*, D_00504192/3), _36/_37 (stage and camera), _41 (pad editor of g_point_alloc's 200-point mode, 2528 bytes), _45 (msg windows), script_op_424B70_5.
- C: _15, _20/_35 (card flag4 + info bit 4 + item bit 14: meaning unknown), _23, _47, script_op_424B70_0/_2; guarded _13, _25, _29, _30, _32, script_op_424B70_4 have comments.
- _40/_42 look like a starting setup (200 points, 400 money) but no caller evidence yet; D_00486672 (UnkScreenEntry) unknown.

Field proposals for other files:
- game_3B8680.c FileQueue: `unk28` -> `pool` (func_003B8580 stores the pool number there; -1 after free or a failed allocation), and a `delay` float at 0x2C.
- game_373860.c: func_00377660 -> `anim2d_file_queue_alloc` (calls func_003B8580(g_file_queue, 0x600000, 0)); prototype there names func_003B8580's params `handle, mask, arg2`: should be `queue, size, pool`.
- game_2BB7A0.c declares func_00377660 as taking Anim2DMgr * but the body takes none.

Notes: UnkLoader@game_3B1960 -> FileQueue reuses game_3B8680's name for the same struct in another TU (extern "C" functions, so no mangled names change).
