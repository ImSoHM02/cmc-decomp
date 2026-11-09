# sig32 hand-off (2026-11-09)

## Done
- `ScriptMarks D_004934C8` declared once in `include/game/shop.h`; every C user of the old
  `s64 D_004934C8` uses `.mask`, every `D_004934D0.` user but game_2D2310's uses
  `D_004934C8.menu.`. game_385700 func_0038A990 84.40% -> 96.59% from it.
- `const igVec4f D_00437420` in `include/game/orient.h` (game_32B1C0, game_373860).

## Open, in order
1. game_2D2310 still names `D_004934D0` (extern kept in shop.h): moving its users shifts the
   registers of guarded func_002D57F0 (98.16 -> 97.97). Retry when that function changes.
2. game_2AB7A0's `const UnkVec4 D_00437420`: needs func_002AEF30's `dir` and
   func_002B0BF0's second parameter as `igVec4f` (a body edit; do it when no game lane holds
   2AB7A0), then drop the local extern and include `game/orient.h`.
3. sig31 items not started: `D_00470B30` (`igThreadManager*` vs `UnkGfxManager*`; check
   2AB7A0's slots against igThreadManager's vtable), game_32E630 `func_0015B640` third
   parameter (element count, not `igObject*`).
4. Split declarations from `decls.py <worktree> game`, most users first: `D_00486518`,
   `D_00486550`, `D_004866A8`, `D_00486810`, `D_004869B0`, `D_004869B8`.
5. sig30 items 1-2 unchanged.

## What worked / avoid
- Changing a global's spelling elsewhere in a unit can move registers of an unrelated guarded
  function in the same unit: run the gates (not only the hash) after each unit.
- objdiff matches `SYM+off` relocations by address, so struct-member spellings of split labels
  (`D_004934D6`, `D_00437424`) score the same.
- Build with `ninja -j2` (owner asked for low CPU); one build or gates run at a time.
- No shell loops or heredocs (the guard).

## Scripts (build/sig32/)
- relocs.py (reloc names per unit), fnrel.py (one function side by side with relocations,
  objdiff base vs expected), quickscore.sh, apply1-4.py.
