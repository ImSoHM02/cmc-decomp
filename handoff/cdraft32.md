# cdraft32 hand-off (2026-12-01)

Done: msg_buf_put_number_capped and msg_text_height in guarded (gate_known entries, soft-triage lines);
script_op_part_list_sort (136) and script_op_actors_move_onto_board (119) new guarded drafts; ai_hit_area_cell_score 80.
Open targets, in order:
1. script_op_actors_move_onto_board (game_2D2310): colouring and two swapped frame slots; try the operand reads in
   the game's load order (op[6], op[5], op[2] first) and `hold` declared before `ground`.
2. script_op_part_list_sort (game_38B320): colouring under the game's dead `paddub a0` copies (difference 19).
3. `python tools/pick.py` from script_op_actors_attach_to_entry_nodes (game_3A63C0; ray probe and igTransform walk),
   then msg_line_width (game_30A050; msg_line_length's loop and jump table).
Worked: `(s32)` on a float-to-u16 frame count (no `fptoui`); `default: case 12:` keeps the game's test for 12;
igVec3f's copy constructor for a copy the game reloads member by member; declsweep `--split-init`.
Avoid: msg_line_length with msg_text_height's `s32 c` and `p[1] << 8 | p[0]` (82 against 80).
Rows: hard-functions.md (search the names); log: matching-log.md "## cdraft32"; toolchain.md 5.13.
Scripts: build/cdraft32/ (t.sh, ins.py, putbody.py, addrow.py, splside.py; R = this worktree).
