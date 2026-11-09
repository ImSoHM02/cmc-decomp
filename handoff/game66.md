# game66 hand-off

Base dec7ec4. `-inline auto` per game unit, tested one unit at a time.

## State
- `config/cflags.txt` (block under game_317E20's line, with a comment): `-inline auto` on
  `game_2B2C00`, `game_300F70`, `game_32B1C0`. Each kept every exact function; build byte-identical.
- `game_32E630` dropped: the flag loses the exact `func_00332E60` and `func_00333090`
  (`func_003330F0` only 18 -> 16 diffs). Its row says so.
- Exact and unguarded: `func_002B6360`, `func_00306350`, `func_003063C0`.
- `func_0032E310` and `func_0032E090`: down to the mechanism 4 `nop` after the loop
  (the pointer walk `UnkActor *actor = &D_004FEA30[start]`). Parked; rows updated.
- `config/gate_known.txt`: the `func_0032E310` entry passes now and should be removed (orchestrator).

## Open targets, in order
1. `func_0033C3D0` (game_337FF0), not started: inlined deleting destructor of the singleton
   `D_005032D0`: `if (p) { if (p) { __destroy_arr(p + 0xC, func_0033C440, 0xA8, 0x18);
   func_0033FF60(p, 0); func_0014F780(p); } } D_005032D0 = 0;`. Ruling: the real class with
   its destructors and `delete` (alch120-alch122 line), so `func_0033C440` is the element class's
   destructor and `func_0033FF60` the base destructor; that likely needs symbol renames
   (propose them, the orchestrator applies). Read "## game63" in the matching log first.
2. Other inline-after-use candidates: other game units where a caller inlines a helper defined
   just above it. Use `build/game66/unitcheck.py UNIT` before and after the flag (it lists every
   differing function of the unit and the exact count).

## Avoid
- `inline` on a helper other units call (refused: drops the global copy).
- `#include "game/message.h"` in game_300F70: clashes with its `func_0030A030` prototype; it uses
  `struct UnkMsgTable *` instead.
- Editing config/cflags.txt re-runs every compile (about 7 minutes at -j1).

## Scripts
- `build/game66/unitcheck.py` (score a whole unit), `rows.py`, `log.py` (one-off doc edits).
