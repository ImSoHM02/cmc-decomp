# cdraft29 hand-off (2026-11-22)

Done:
- board_top_view_enter (game_39B9F0, guarded): `static inline stage_id_set_color` helper (ruling
  cdraft28) used by the enter and the exact leave (leave still byte-identical); `||` mode test.
  374 diff at 394 of 396 words: all of it the 2-word difference-19 shift plus two local spots.
  equiv NOTE 96.9%, behav OK. Fakematch row listed with the helper.
- script_threads_run (game_2D9980): 1 try, 244 diff, stays assembly; prototype fixed to
  `void script_threads_run(ScriptThreads *threads)`. Row next to board_top_view_enter's.
Open targets, in order:
1. Ruling asked: `u8 *alpha = &color.a;` member-wise colour copy (build/cdraft29/x2.txt), exact
   for the enter's colour bytes and likely actor_markers_update_alpha's (row 456) too.
2. script_threads_run: copy from 4-aligned members (word-pair loops), timers kept in memory.
3. pick.py next: ai_plan_same_card_attacks, msg_buf_put_number_capped, msg_text_height (maybe 19).
4. script_op_entry_copy's colour (op/entry in s0/s1), then script_op_entry_spawn (row 1128).
Avoid: judging the enter by diff count (the shift dominates); compare the instruction order.
Scripts: build/cdraft29/ (t.sh, putbody.py, rowfix.py, tcnote.py, docs29.py; R = this worktree).
