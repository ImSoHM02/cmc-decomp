# cdraft28 hand-off (2026-11-22)

Guarded: board_top_view_enter (game_39B9F0, 240 diff of 396 words; equiv OK, behav SOFT on
stack addresses). Unit prototype now `igRef<igObject> board_actor_squares_create(s32 mode)`; the
leave's extern "C" block moved above the enter; `game/scene.h` and `game/track.h` included.
Its row (hard-functions.md, last rows) lists the causes: igRef temporaries below the colours,
per-byte colour copy with `&color.a` in a2, a dead `sll` copy (difference 19), actor loop s0/s1.
A static inline for the four colour loops fixes the stack (232, `build/cdraft28/e8.txt`, not
committed): asked for a ruling.
Guarded: ai_rate_damage_effect (game_3BC880, cdraft27's d5) with a gate_known entry (fp
4d154d17e898); equiv KNOWN, behav OK.
Open targets, in order:
1. board_top_view_enter after the helper ruling: the colour copy, then the actor loop's colour.
2. pick.py from script_op_board_slot_track_setup on (script_threads_run, ai_plan_same_card_attacks,
   msg_buf_put_number_capped ... follow); not started.
3. Rows 1125-1131 Next cells (entry_spawn's s0/s1 swap waits on its twin entry_copy, which has
   no fix yet; entry_track_setup id truncation): not tried.
Scripts: build/cdraft28/ (t.sh, ins.py, row.py, getblk.py; R = this worktree).
