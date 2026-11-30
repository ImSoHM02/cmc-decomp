# cdraft31 hand-off (2026-12-01)

Done: ai_plan_same_card_attacks in guarded (soft-triage entry); ai_hit_area_cell_score guarded (82 diff).
Open targets, in order:
1. msg_buf_put_number_capped (game_30A050): draft build/cdraft31/m5.txt, 34 diff, kept out on equiv WARN.
   What's left is the over-range loop's hoisted invariants (ours `andi 0x800`, `li` glyphs before the loop;
   the game recomputes them each pass). Either a body form 2.3 doesn't hoist from, or a gate_known entry plus
   a soft-triage line (orchestrator). Prototype is already in message.h.
2. msg_text_height (game_30A050): draft build/cdraft31/h8.txt, 196 diff (shift), kept out on equiv WARN from
   the dead branch-likely copy (difference 19) and the merged `p++` blocks. Same verdict question as 1;
   msg_line_length (its guarded twin) has the same shape.
3. ai_hit_area_cell_score: the side's `movz`/`movn` (game branches); `index` mask (difference 1).
4. Then `python tools/pick.py` (script_op_part_list_sort was next without a FOLD11 tag).
Worked: reading the store/load order from the game (a byte load through another pointer pins stores after
it); `(u32)` on a u16 call result for the game's `andi 0xFFFF` (needs a ruling, S7).
Avoid: judging msg_text_height by the count (a 4-word shift inflates it).
Rows: hard-functions.md, search the function names; log: matching-log.md "## cdraft31".
Scripts: build/cdraft31/ (t.sh, ins.py, putbody.py, fixrow.py, perm.py; R = this worktree).
