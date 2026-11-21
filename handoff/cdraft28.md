# cdraft28 hand-off (2026-11-22)

Guarded (rows in hard-functions.md, last three rows and 1131):
- board_top_view_enter (game_39B9F0, 240 diff of 396 words; equiv OK, behav SOFT on stack
  addresses). Prototype now `igRef<igObject> board_actor_squares_create(s32 mode)`; the leave's
  extern "C" block moved above the enter; `game/scene.h`, `game/track.h` included. A static
  inline for the four colour loops fixes the stack (232, `build/cdraft28/e8.txt`, not committed):
  asked for a ruling. The `Stage_entry` inline changes nothing (the dead `sll` is difference 19).
- ai_rate_damage_effect (game_3BC880, cdraft27's d5) with a gate_known entry (fp 4d154d17e898).
- script_op_board_slot_track_setup (game_2CB350, 189 diff; equiv NOTE, behav OK): `s32 slot`,
  `s32 rangeEnd`, `Board_isValid`. Left: a seventh saved register (mode/fallback colour).
Open targets, in order:
1. pick.py after script_op_board_slot_track_setup: script_threads_run, ai_plan_same_card_attacks,
   msg_buf_put_number_capped, msg_text_height (maybe 19) ...
2. board_top_view_enter after the helper ruling: then the per-byte colour copy and actor loop.
3. Row 1129 (entry_track_setup): if/else chain and id-before-mask both 152, the switch stays.
   Row 1128 (entry_spawn) waits on its twin entry_copy's colour fix.
Scripts: build/cdraft28/ (t.sh, ins.py, row.py, getblk.py; R = this worktree).
