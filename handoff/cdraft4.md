# cdraft4 hand-off (2026-11-20)

Open targets, in order:
1. game_2F9AF0 `script_op_416260_0` (180; not started): reads the op through the code pointer (`g_script_data` advanced, `g_script_pos` zeroed), flag bits 1/2 give two optional u16s, 0x10/0x40/0x20 pad masks, `flag_test`, `func_002FF330(…, 120.0f)`.
2. game_35A5E0 `func_003651C0` (188), then by size in game_35A5E0, game_317E20, game_31DE60, game_2E1850 (`build/cdraft4/lsasm.py`).
3. `func_00362940` (row): ask the orchestrator whether `D_005033A8` (bss) is game_35A5E0's local initializer template first.
4. `func_00331990` / `func_00331780` (rows): what keeps `__muldi3` for a product by 1000000000. Not the literal's side or an inline parameter (both expand); try the operand or product as an `s64` local, or write `func_003325D0` (304) and compare.
5. `func_00330E70` (30, colour) and `func_003320F0` (11, colour) guarded: rows give the next steps.

What worked: `hasMeta(Class::_Meta)` for a meta compare whose `_Meta` load comes before the call; `getCount()` in a loop test that re-reads the count (the game's guarded loop); `(s64)` of a float (cvt.w.s, no sign extension; `(s64)(s32)` adds one); a constant that the game multiplies instead of folding (`x * 1.0f`) as an inline's parameter.
Avoid: s8 locals for differences the game compares as int (behav_check HIT).

Rows to read: hard-functions rows for `func_00330E70`, `func_003320F0`, `func_00331990` (game_32E630) and `func_00362940` (game_35A5E0).
Scripts: `build/cdraft4/` (t.sh, ins.py, lsasm.py, unguard.py, putbody.py, getblk.py; R is this worktree).
