# cdraft36 hand-off (2026-12-01)

Done: script_op_card_effect_classify exact (game_3AC190); board_grid_build_mesh guarded draft (198, sched);
script_op_element_choice_apply row only (draft kept out, equiv WARN on the hoisted loop address).
Open targets, in order:
1. board_grid_build_mesh (game_3B8680): only the inner body's first `mult` (z * w) and its a1/v0 colour differ;
   find what makes the delay-slot filler copy rather than move it (toolchain.md 5).
2. script_op_points_panel (game_341B00): `side` sits in two registers in ours; try it as `s32`.
3. script_op_stage_entry_menu (game_378090): op/dir swap; orders and initialisers are used up.
4. pick.py: cam_anim_load_clips (multi-step loadState, s64 slots), game_frame, script_op_attack_pair_place.
Worked: the sibling's spelling plus a `CardForm *form = &D_0041AB90[...]` pointer (member offset as load
displacement); a ternary in a unit-local inline for a bounds-checked read (the game's branch chain).
Avoid: including game/flags.h in game_3AC190 (its `u16 flag_get_number` drops the matched callers' `andi`);
the shop loops' hoisted `&g_battle_state` (element_choice_apply, shop_buy_marked) is not closed by spelling.
Rows: hard-functions.md (the names above); log: matching-log.md "## cdraft36".
