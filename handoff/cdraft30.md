# cdraft30 hand-off (2026-12-01)

Done:
- script_threads_run (game_2D9980): exact and bare. The saved state goes in one local of a
  unit-local view `ScriptThreadSave` (the head of ScriptThread, 0x00-0x93); toolchain.md 5.13.
- board_top_view_enter (game_39B9F0): the `u8 *alpha` colour copy is in (Fakematches row);
  declsweep can't judge it: the 2-word difference-19 shift saturates the count at 374.
Open targets, in order:
1. msg_buf_put_number_capped (game_30A050): draft build/cdraft30/m3.txt (117, colour), not
   committed: equiv WARN on the last loop's `0 < width` guard. Needs the header prototype in
   the row. Find the spelling that gives the guard, then the colours.
2. ai_plan_same_card_attacks (game_3BC880): draft build/cdraft30/a1_keep.txt (187), not
   committed: behav SOFT (abs sign test in a delay slot) needs a soft-triage verdict.
3. msg_text_height (game_30A050, maybe 19), not started; then `python tools/pick.py`.
4. script_op_entry_copy / script_op_entry_spawn colour: `s32 code` gave 26 (worse).
Avoid: judging the enter by the diff count. A function defined outside `extern "C"` in these
units is mangled ("not found (base)"): declare it in an extern "C" block first.
Rows: hard-functions.md, search the function names. Scripts: build/cdraft30/ (t.sh, ins.py,
splice.py, movehead.py, putbody.py; R = this worktree).
