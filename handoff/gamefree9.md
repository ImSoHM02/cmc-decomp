# gamefree9 hand-off

Exact (bare): `func_003A4CC0` (game_39B9F0, 356), `func_00374520` (game_373860, 396).

Guarded with rows: `func_003BBA50` (game_3B8680, sched, 17 lines), `func_002A9CD0`
(game_2A7270, colour, 15), `func_002A9560` (game_2A7270, sched, 37).
Rows only: `func_0037F220` (game_37E970, the game's loop unrolled by 8, known difference 16;
the draft is in the row), `func_0033F3A0` (game_33D360, needs `UnkLight.unk94`/`unk98` as f32).
Skipped: `func_002A97E0` (deletes D_00486518 through an inlined derived destructor and
`__dt__8UnkSceneFv`: the same class derived from UnkScene as `func_002A9900`/`func_002A96B0`).

Open targets, in order:
1. `func_0033F3A0` once the f32 fields land (the row spells the body).
2. `func_003AADE0` (game_3A63C0) under -al3; `func_003A4640` bare is 39 lines under -al3 (compiler 33b).
3. `func_002A9560`: the float block's load order (row); `func_003BBA50`: the clamp's load order.
4. `func_002A9CD0`: colouring dump (`list` local against the inlined `append` parameter).

What worked
- `func_003A4CC0`: `(u8)id == p->unk00` (operand order) and `count > 1` (not `>= 2`) for the
  game's `slti $at` in the slot.
- `func_00374520`: `func_002B6000((u32)item, (u32)(item + 1))` with the `(u32, u32)` prototype
  game_2AB7A0 uses; the pointer form schedules `a0` before `a1` (2 lines off).
- igCommonTraversal fits game callbacks: `_nodeSelectProcEnabled`, `vfunc74`, `apply`, `vfunc70`.

Scripts: build/gamefree9/ (t.sh, place.py, guard.py, row.py, getblk.py; R set to the worktree).
Rows to read: search `gamefree9` in docs/hard-functions.md.
