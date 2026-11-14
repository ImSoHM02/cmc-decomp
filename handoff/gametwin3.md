# gametwin3 hand-off

Branch `worktree-agent-gametwin3`, from `f7826609`.

## Done (exact, bare)
- `func_002D09A0` (game_2CF6A0, 196 B), `func_002D1CF0` (game_2CF6A0, 388 B),
  `func_003429F0` (game_341B00, 160 B), `func_002F76B0` (game_2F5850, 284 B),
  `func_0037CFF0` (game_378090, 100 B).

## What worked
- Actor-code loops: `func_002CF360`'s shape (`if`/`else` for the start index, `while (i >= 0)`,
  `else if (code >= 0x40) { if (code < 0x80) ... else break; } else break;`); the byte locals'
  declaration order fixes the s-register colouring. `func_002D03E0`, `func_002D2170` (row 463)
  are the same loop.
- Two calls' results used as indexes: both results into `u8` locals first, then the addresses.
- A unit prototype brought to the callee's real parameter types (`func_0036A5B0` `s32 x, s32 y`)
  put the argument loads in the game's order.
- `u16 id` read first and an `s32 cmd = id;` copy where the game masks it again (needs a ruling).
- Statement order for load order: the side read first, `s8 page` as `func_0037C9F0`, the
  offset store last.

## Open, in order
1. `func_002C2420` (game_2BFB00, guarded, 2 diff: `addu` operand order; row in game_2BFB00's
   first row). Next: a `--sched` dump of `(op[3] << 8) + op[2]` against `op[2] + (op[3] << 8)`.
2. `func_002F6B20` (game_2F5850, 2 diff, row): `lw` before `lbu` at the second call.
3. `func_00341B00`: probably a real C++ destructor of `UnkIntNode` (twin `__dt__8UnkLightFv`):
   needs a rename to `__dt__10UnkIntNodeFv` first (orchestrator).
4. `func_002BB8F0` (colouring, 25 diff now), `func_0035A3A0` (colouring), `func_00302BD0`/
   `func_003039A0` (unfilled delay slots): parked rows.

## Skipped
- `func_002CF6A0`, `func_002F8A50` (known difference 20), `func_00331060` (known difference 12).
