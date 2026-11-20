# cdraft13 hand-off (2026-11-20)

Done: igVisualContext/igPsx2VisualContext `loadTexture` return `bool` (full build OK). ai_pick_enemy guarded at 23
(colour). No new exact functions.
Open targets, in order:
1. ai_pick_enemy: a `distance` expression with no u16 local for the re-mask, then leave it (row).
2. script_op_4171B0_10 (game_378090): not started; m2c draft func_0037AA10; needs g_side_sub_script's fields
   (0x505384 count, 0x505386, 0x505387 == 5 picks 190 against 250, 0x50538E side), two statics 0x504100/0x504108.
3. debugfont_create_texture: assembly; `lhu` against `lw` for an int global passed to igImage's `unsigned short`
   slots 0x68/0x6C (both checkers flag it) and hoisted loop constants (row; toolchain cdraft13 line).
4. file_load_start_at, datapump_info_move_tree, actor_markers_update_alpha: rows hold the tries; each is near its cap.
Avoid: `start = entry->offset; start += offset;` (two stores); an igAttrList view for datapump (no change);
operator[] colour copies (optimised away).
Scripts: build/cdraft13/ (cdraft12's set with R = this worktree, plus setrow.py KEY FILE and mkma.py).
Rows: hard-functions `debugfont_create_texture`, `ai_pick_enemy`, `file_load_start_at`, `datapump_info_move_tree`,
`actor_markers_update_alpha`.
