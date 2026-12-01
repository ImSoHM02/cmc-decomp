# cdraft41 hand-off (2026-12-02)

Done: guarded drafts snd_load_queue_update (game_2FC0B0, sched: one block's placement) and
script_op_card_marks_clear_all (game_3B1960, compiler 16). Row for board_cell_nearest_free (assembly,
behav HIT on the distance). battle_obj_apply_position row extended (three more colour tries).
Header: SndLoad `u16 state` union member (sound.h). Names: D_004FD820/828/830 (renames.tsv block cdraft41).
Open targets, in order:
1. snd_load_queue_update: the free branch's placement (row has the tried shapes; try an if / else if chain).
2. board_cell_nearest_free: a distance spelling 2.3 does not fuse into maddu; the clearing loop's entry test.
3. heap_alloc, snd_cmd_driver_song_ramp, ai_decide_queued_order (cdraft40 rows), not reached here.
4. pick.py: view_input_update, entry_chain_set_own_color (div1 pairs), entry_chain_set_rgb, script_op_4152E0_2.
Worked: `g_snd.loads[i].field` links against split labels inside g_snd; byte operands in `s32` locals.
Avoid: more FPR colour tries on battle_obj_apply_position without a new shape; switch default reordering.
Rows: hard-functions.md (end of Open), soft-triage.md, toolchain.md 5.13, matching-log "## cdraft41".
