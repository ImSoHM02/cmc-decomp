# gamefree10 hand-off

Exact (bare): `func_00335150` (game_32E630, 428): the light set's destructor, `__destroy_arr`
with game_31DE60's `void (*)(void)` prototype (the `void *` one swaps `a0`/`a1`).

Guarded with rows: `func_00335580` (game_32E630, colour, 15 lines), `func_002C73D0`
(game_2C3500, slot, 66), `func_002C7590` (game_2C3500, sched, 122), `func_003A7500`
(game_3A63C0, sched, 75).
Rows only: `func_00323E30`, `func_003259B0` (game_3239B0): both are C++ constructors (`this`
kept on the stack, as `__ct__9UnkFogSetFv`); they need renames to `__ct__9UnkEffectFi` and
`__ct__11UnkLightSetFv` first. `func_002C53C0`: recursion inlined four levels (difference 13).

Open targets, in order:
1. The two constructors once renamed (rows spell the bodies).
2. `func_003A7500`: the owner read sharing the inline's `info` (row).
3. `func_00335580`: colouring of the light against the slot address (row).
4. `func_002C73D0`: the `sltu` in the list choice, then the switch slots (row).
5. Not reached: brief item 3, `func_003AADE0` (game_3A63C0) under -al3.

What worked
- `if (!ref._ptr)` and `setLight(state._ptr, attr._ptr)` (the game_3239B0 inline) for the
  lazily made light state; through `igRef` conversions it compiled 60 lines off.
- An `UnkActor *actor = &D_004FEA30[...]` local keeps `+0x74` out of the `%lo` (equiv WARN otherwise).
- game_32E630 now types `UnkLight.ref30`/`ref38` as `igRef<igLightAttr>`/`igRef<igLightStateAttr>`
  and `UnkLightSet` has `refs[11]` (`igRef<UnkLitObject>`) and `nodes[11]` at 0x00/0x2C.

Scripts: build/gamefree10/ (t.sh, place.py, guard.py, row.py, getblk.py, tob.py: moves a bare body
out of the source into a try block). Rows: search `gamefree10` in docs/hard-functions.md.
