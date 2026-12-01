# cdraft40 hand-off (2026-12-01)

Done: guarded drafts battle_obj_apply_position (game_300F70, colour), pads_store_stick (game_2A7270,
compiler 19), heap_alloc (game_2B7750, colour + one branch sense). Rows for three left in assembly:
snd_channel_free (unroll, 16), anim2d_set_sort_key (self-inlining, 13), snd_cmd_driver_song_ramp.
Header additions: BattleObj `unitPos`/`xformPos` unions and `posX`/`posY` (battle.h), Pad `sticks`
(pad.h), HeapStats and heap_alloc/heap_insert_slot/heap_get_stats prototypes (blockheap.h).
Open targets, in order:
1. heap_alloc: the gap test as `if (slots[j].data >= ...) { ...; return } i = j - 1;` (row has it).
2. snd_cmd_driver_song_ramp: per-case queue drop as an inline, the three fields read before the switch.
3. ai_decide_queued_order (brief target, not reached this lane): row from cdraft39.
4. pick.py: view_input_update (trackball math, many Alchemy inlines), snd_load_queue_update,
   script_op_4152E0_2; skip battle_mgr_init (difference 11) and __dt__11igSceneInfoFv.
Worked: an `if / else if / else` falling through to one shared error tail (heap_alloc).
Avoid: declsweep for FPR colour (no effect here); guarding drafts whose checkers WARN on unrolling or
inlining (snd_channel_free, anim2d_set_sort_key).
Rows: hard-functions.md (six rows at the end of Open); soft-triage.md (pads_store_stick); toolchain.md
5.8; log: matching-log "## cdraft40".
