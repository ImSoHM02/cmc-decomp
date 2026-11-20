fold15 (2026-11-20): board marker labels as fields, igDirEntry slot 0x58, three view folds; byte-identical.
Done: g_cursor_cell_x/y, g_selected_actor, g_board_marker_flags are `g_board_marker.cell.x/.z`, `.selectedActor`
(was `id`), `.flags`; their symbol lines are gone and 616 reloc lines join fold14's block in
`config/reloc_addrs.txt` (`build/fold15/relocgen.py WT` lists them all from the asm; `merge.py` merges).
Slot 0x58 is `vfunc58(igObject*)`; igObjectDirEntry's body is C (28 bytes, exact); rows `# fold15` in
renames.tsv are applied in symbol_addrs.txt (rename.py is idempotent; docs/renamed-symbols.md left to the merge).
Folds: game_2CB350's UnkClipView/UnkClipObj into Clip (`igRef<UnkClipObj> ref1C`, class in track.h);
game_39B9F0's UnkActorSave into HitArea; CellCoords (2D2310) and UnkShort3 (373860) into CellPos.
Gate fingerprints to refresh (same findings, symbol names moved): gate_known.txt:127 script_op_415750_15
-> 8c9f59de1ec6; gate_known.txt:104 script_op_set_attacker_card -> 998308e60bc1.
Open, in order:
1. BoardMarker 0x16-0x2C, 0x5B, 0x5C: only asm uses them (board_markers_update, func_00328AE0,
   script_op_board_cursor, script_op_edit_cell_heights/_ids); 0x5B is a byte state set to 2 when
   board_markers_update moves pos (0x30/0x38) and cleared by func_00328AE0; 0x5C a u16 the cursor ops read.
2. viewclust 13: game_39B9F0's UnkHitArea (0x32-byte grid of hit_area_init) vs game_3A63C0's UnkHitAreaView;
   D_005055C0 is typed UnkValueTable (u16 values from 0x08) there, a third view to settle first.
3. viewclust 7: g_anim_heap's AnimHeap is game_2B7750's BlockHeap holding AnimNode pointers in HeapBlock.data;
   a shared heap.h would need casts at the AnimSlot uses.
4. viewclust 1: game_337FF0's UnkActor2/UnkOwned33B are StageEntry (8 name clashes, igRef vs raw pointers).
Old docs (game-engine.md) still name the four labels in earlier bullets; the fold15 bullet maps them.
