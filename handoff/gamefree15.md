# gamefree15 hand-off

No exact functions. Guarded with rows: `func_0033B9D0` (game_337FF0, colour, 23 lines),
`func_00328830` (game_3239B0, sched, 155 lines; equiv NOTE / behav SOFT on the game's second
`flags & 1` test). Row only: `func_00369D30` (game_3654B0, compiler: `__construct_array` for the
empty `igVec3f points[16]` loop the game inlines; equiv WARN, kept out; draft in the row).
Headers: `board.h` `igRef<igGroup> group84` (0x84); `actor.h` `fields154.size` (bits 4-6).

Open targets, in order:
1. `func_00389A30`, `func_00388E20` (game_385700), `func_002DB680`, `func_002DC0A0`
   (game_2D9980), `func_003D6B00` (no m2c draft): untried.
2. `func_00328830`: the double `flags & 1` test and the size join shape (row: try an actor
   accessor inline and a module-local size inline), then a declsweep.
3. `func_0033B9D0`: colour of meta/attr/light (row; dump next).

What worked
- `node->hasMeta(igXxx::_Meta)` where the game loads the meta before the `getMeta` call.
- `i = 0; if (0 < n) do { ... } while (++i < n);` for the guarded loop entry (92 -> 23 lines).
- `switch` cases written in reverse order give the game's compare order (3, 2, 5, 6, 1).
- MWCC fills u8 bit fields from bit 0: bits 4-6 are `u8 : 4; u8 size : 3;`.
- An `igRef<igGroup>` member (not a raw pointer) gives the game's `beqzl` in `getChildCount()`.

Avoid: `inline` on `func_00366360`'s definition (rpc1) when nothing in the unit calls it out of
line: 2.3 drops the body and the link fails.

Scripts: `build/gamefree15/` (t.sh, gb.py guards a block, row.py, place.py, getblk.py; R set to
the worktree).
