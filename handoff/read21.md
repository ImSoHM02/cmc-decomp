# read21 hand-off (game_373860 naming)

Rows: `config/renames.tsv` block `# read21, 2026-11-20` (52 functions, 4 types). Handbook: the `(read21, game_373860)` line in 3.7.

Left unnamed, in order:
- func_00373860: sets or clears Anim2D flag 2 (script_op_anim2d_enable); what flag 2 does is unknown. Find its test in func_00374A90/func_00376150.
- func_00375A80: slot-mode g_battle_mgr object kept in step with the three instances named at 0xD0; read the rest (after the 0x1000 test, parent 0x34).
- func_00377660: func_003B8580(g_file_queue, 0x600000, 0) != 0; name once func_003B8580 is read. func_00377690 wraps file_queue_free.
- func_00377B90, func_00377CB0, func_00377E30 (actor helpers; 377E30 calls entry_chain_track_setup, clip_object, actor_set_ref).
- func_003777A0 (empty, called by func_002A9E20).

Types left: UnkKeyFlags373 (Anim2D flags view), UnkKeySlots (sort-key slots of a unit 0x38 and image2d 0x78), UnkEntryA8/UnkEntryList (D_005032D0 view), UnkRefSlots (actor clip slots at 0x108), UnkBoard373 (g_board view; fields already grids/gridIndex/width), UnkObjMgr373, UnkSortRec373.
Anim2D fields still unkXX: 0x50, 0x54, 0x58, 0x5C, 0xA8, 0xAC, 0xB8 (init 5), 0xC0-0xD8, 0xE6, 0xE8, 0x114. 0x10C named groupCount by the count-before-array pattern only.
Other headers: none touched. Proposal: game_36EB00's Anim2D view take this unit's field names (layer 0x98, sortKey 0x9C, listNode 0xB0, dataId 0xDC, rate 0xE4, camCount 0xE5, dataPos 0xF4, camUsed 0xF8, resCount 0xFC, subCount/subs 0x104/0x108, groups 0x110).
Scripts: build/read21/addcomments.py, recomment.py, movecomments.py (one-off comment insertion).
