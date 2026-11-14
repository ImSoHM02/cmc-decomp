# gamefree6 hand-off

Units: game_373860, game_39B9F0, game_3A63C0, game_32E630, game_341B00.

Exact (bare): `func_0032E640` (game_32E630, 100 bytes): `s32 n` parameter with `(u8)n` at the
compare gives the game's entry `andi` (rulings gamefresh26/28); game_32E630 now includes
`game/battle.h` for `D_0048FDE0.cards`.

Guarded, with rows (read them in `docs/hard-functions.md`, search `gamefree6`):
- `func_003770D0`: exact with refit33b's assign-in-test local (`*(state = bank->states[i])`);
  waits on the same ruling as `func_00377020`. Plain test: 13 lines (colour).
- `func_0039BAF0`: 1 line, the pre-test's `addu` operand order (rotated-loop pre-test).
- `func_003A4E30`: 9 lines, index/offset swap a3/t0 (colour). Same spelling fits `func_003A4EA0`.
- `func_003A9260`: 9 lines, where the bit-field byte's address is formed.
- `func_00377570`: the `id` stack spill only; a by-value struct key is exact but breaks the
  matched caller `func_00377390` (16-byte temp).

Not written, open:
- `func_003A4EF0`: new rectangle fields and prototype committed; the build's compiler hoists
  loads out of call-free loops (load_hoist) where the game reloads: a load_hoist counter-example
  for the compiler lane. Also drops the inline helper result's `andi` (equiv WARN).
- `func_003771E0`: the game fully unrolls an 8-trip clear loop (known difference 16).
- `func_003768F0`: `li 0x8000; and` where 2.3 gives `andi` (difference 15 family); structure fine.
- `func_003A7120`: no matched function has the `swc1` clamp shape (scanclamp.py).
- `func_003A6600` (difference 20), `func_00332D50` (`this` in a stack slot),
  `func_00341B60` (two-level recursive destructor inlining): skipped by their rows.

Scripts: `build/gamefree6/scanclamp.py` (find a code shape in matched functions), `rowedit*.py`.
