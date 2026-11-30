# cdraft33 hand-off (2026-12-01)

Done: script_op_actors_move_onto_board 119 to 13 (behav SOFT gone, its soft-triage line removed);
script_op_part_list_sort 136 to 132; new guarded drafts script_op_actors_attach_to_entry_nodes (48) and
msg_line_width (190, label alignment; soft-triage line next to msg_text_height's).
Open targets, in order:
1. script_op_actors_move_onto_board (game_2D2310): only the `ground` to `target` copy is left (the game loads x, z, y
   before any store; `set` and member assignment both give x, y, store, z).
2. script_op_actors_attach_to_entry_nodes (game_3A63C0): actor loop colouring (index, offset, pointer rotated) and
   one alignment nop. declsweep's 43 by count is worse in shape; keep the natural initialisers.
3. `python tools/pick.py` after msg_line_width: script_op_ai_pick_actor, script_op_part_list_page,
   script_op_duelists_setup, script_op_stage_entry_menu.
Worked: operand reads in the game's load order; block-local declaration order sets frame slots; `s32 x = (u16)(...)`
for a value masked once and passed raw; `(u16)` on one argument the game masks; `Board::cellAt` for Vec4 temporaries.
Rows: hard-functions.md (search the names); log: matching-log.md "## cdraft33"; toolchain.md 5.13.
Scripts: build/cdraft33/ (t.sh, getblk.py, putbody.py, ins.py, setrow.py, addrow.py, insline.py, insblock.py).
