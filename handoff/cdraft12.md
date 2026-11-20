# cdraft12 hand-off (2026-11-20)

Guarded: func_002B2300 (game_2AFC10, 97: compiler 33b + the start offset's `and 0x7FFFFFFF`; proposed
file_load_start_at, gate_known entry proposed), datapump_info_move_tree (game_312140, 57: the igAttrSet loop).
No new exact functions.
Open targets, in order:
1. func_002B2300: `start = entry->offset; start += offset;` or a u32 local (file_load_start's lone read has the mask form).
2. datapump_info_move_tree: attribute list through a plain `igAttrList *` view at 0x20 (not igRef's operator->).
3. actor_markers_update_alpha: a colour copied `c[i] = o[i]` through operator[] on both sides (row).
4. debugfont_create_texture: make igVisualContext::loadTexture `bool` (returns vfunc208) first (row).
5. ai_pick_enemy, script_op_4171B0_10 (game_378090, message.h bitfields) not started.
Avoid: loops for the igVec4f scaling (not unrolled); memcpy (a call); func_00338EA0 until the link can drop a
second copy of a header inline (row).
Worked: `void *meta = _Meta__X; if (node->getMeta() == meta)` for the game's meta compares (toolchain 5.13).
Scripts: build/cdraft12/ (cdraft11's set with R = this worktree; t.sh, getblk.py, ins.py, row.py, pick.py).
Rows: hard-functions `func_002B2300`, `datapump_info_move_tree`, `debugfont_create_texture`,
`actor_markers_update_alpha`, `script_op_actor_move_forward`, `func_00338EA0`.
