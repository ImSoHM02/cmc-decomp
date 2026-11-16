# gamefree14 hand-off

No exact functions. Guarded with rows: `func_003A5350` (game_39B9F0, sched, 23 lines),
`func_0038BA40` (game_38B320, stack, 164 lines, mostly frame offsets). Row only:
`func_00364420` (game_35A5E0, colour, 29; kept out for a behav_check false positive).
Rows extended: `func_003AB870`, `func_002DC660`.

Open targets, in order:
1. `func_00364420`: needs a ruling on behav_check's HIT at the indirect call (leftover a1-a5;
   the callee reads none). The row has the whole body; then commit it guarded.
2. `func_003A5350`: register of `i` and the float-constant order in two of the four tint calls
   (row). After types11 the track call goes through `UnkTrack::unk24`; retry then.
3. `func_0038BA40`: the game keeps `&temp.list` in a sixth saved register (row: try the explicit
   constructor calls of `func_003ADD90`).
4. `func_003AB870`, `func_002DC660`: see their rows; both look compiler-bound.

What worked
- A table copied to the stack: `typedef struct { u8 ids[36]; }` / `{ UnkActorStep1 steps[1]; }`
  as `extern const`, copied by assignment (game20b) gives the game's `lq`/`lwc1` copy.
- Equal float arguments: a two-use inline taking the shared value once (`tint(entry, r, g)`
  passing `g` twice) took func_003A5350 from 79 to 23 lines.
- A guarded-entry loop (`slt`/`beqz` before a do-while) is `if (0 < n) do ... while`; a `for`
  gives the jump-to-test form.
- A derived local `struct X : UnkActorBase { UnkIntList list; ... }` makes 2.3 emit both
  constructor calls and `__dt__10UnkIntListFv(&list, -1)` itself (needs a ruling).

Avoid: a `slot` local for `ids[...]` in func_003A5350 (fixes one register, breaks the index);
separate locals for the stack actor (other layout).

Conflict note: game_39B9F0's `UnkEntryTrack` class block moved above `func_003A5350`
(types11 rewrites that block). Scripts: build/gamefree14/ (t.sh, guard.py, row.py, addrow.py,
getblk.py, place.py, mv.py, fx.py; R set to the worktree).
