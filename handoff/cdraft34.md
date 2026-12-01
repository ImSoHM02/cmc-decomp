# cdraft34 hand-off (2026-12-01)

Done: script_op_actors_attach_to_entry_nodes 48 to 42; new guarded drafts script_op_ai_pick_actor (82, sched;
behav SOFT triaged) and script_op_part_list_page (48, colour); script_op_actors_move_onto_board unchanged at 13.
Open targets, in order:
1. script_op_actors_move_onto_board (game_2D2310): the `target` copy; the game's -1.0f in f5 says the constant is
   live across the three `ground` loads, so try spellings that form the step test or -1.0f before the copy.
2. script_op_part_list_page (game_353BD0): loop counter against list offset colouring.
3. script_op_actors_attach_to_entry_nodes (game_3A63C0): offset and pointer swapped, one alignment nop.
4. script_op_ai_pick_actor (game_2E2C60): step 8's four `* weight / 100` lines (mult/mult1 pairing).
5. `python tools/pick.py`: script_op_duelists_setup, script_op_stage_entry_menu, then further.
Worked: `if (reg < 32U)` with the loop initialised from the register (the index takes the game's register);
`s32` for a `u16` list entry read once (no extra `andi`); a nested test with its own else where the game
duplicates the else's stores.
Avoid: the igVec3f copy constructor from a cast `ground` (goes through an address register); a ternary for the
current actor in script_op_ai_pick_actor (worse).
Headers: include/game/ai.h now declares the AI stage callees (ai_create .. ai_decide_tied_actors).
Rows: hard-functions.md (search the names); log: matching-log.md "## cdraft34".
