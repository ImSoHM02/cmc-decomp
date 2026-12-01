# cdraft39 hand-off (2026-12-01)

Done: stage_lights_build_scene guarded draft (game_3239B0, equiv NOTE, behav OK; header prototype in
light.h, LightSet::root is `igRef<igAttrSet>`); ai_decide_queued_order stays assembly (draft equiv WARN),
its header prototype is now `s32 (BattleAI *, u8 side, s32 prev)` and AIMove 0x06 a `score`/`kind` union.
Open targets, in order:
1. ai_decide_queued_order (game_3BC880): row has the draft's spelling. Try `g_ai_orders` next/count as
   fields at 0x80/0x82 (D_00509840 is g_ai_orders + 0x80) for the count re-read; then the 0xFF compare.
2. pick.py's next ones (both brief targets are now tried).
3. game_frame (game_2B2C00): why 2.3 inlines anim_update_in_range (not reached).
4. cam_anim_base_matrix, script_op_attack_pair_place: rows unchanged.
Worked: `f(x) == NULL` on a returned igRef for the game's kept 0/1 test; `s32` return with `(u16)` casts
for masked decision values. Avoid: `switch` on a light's type (worse); u16 return type (no masks).
Needs header prototypes: func_00161B00 (igObjectList append) and ig_transform_instantiate_from_pool,
declared per unit today. Rows: hard-functions.md (both functions); toolchain.md 5.8; log: matching-log
"## cdraft39".
