# gamefree3 hand-off

Base `29b9d1c0`; full build byte-identical on the last commit.

## Done
- Exact, bare: `func_002F2640` (game_2E7D50), `func_003A9300` (game_3A63C0), `func_002B3F50` (game_2B2C00).
- Guarded with rows in `docs/hard-functions.md`: `func_0033BBF0`, `func_0033D0B0`, `func_0033A790` (all game_337FF0).

## Open targets, in order
1. `func_0033D0B0`: row has `e2` (14 diff, equiv WARN from the `&&` ternary). Look for a cast
   spelling inside the call's arguments that branches instead of making a 0/1 value.
2. `func_00335580` (game_32E630, 420 B): not tried. Two `func_00161CD0` struct returns at sp+0xA8/0xAC,
   `instantiateFromPool__16igLightStateAttr`, virtual 0x78; it has a `beql` whose slot copies the
   label's head (cpatch12's open case), so probably guarded at best.
3. `func_0033A790`: find the inline free that gives the double NULL test.
4. `func_00364420`: blocked by its step template `D_00417148` in the unit's data piece (same as
   `func_003646D0`'s row).
5. `func_00335150`: needs a real destructor (`__destroy_arr` on two 11-reference arrays), a name.

## What worked
- Twin first, m2c for the control flow. Script globals the game reloads after an unrelated store
  are struct fields in our headers (`D_004934C8.menu.*`), not split externs.
- An `igRef` held only for one call goes in an inner block so its release comes before what follows.

## Avoid
- `s16` parameters where the game uses the register as is (2.3 sign-extends again).
- Scripts in `build/gamefree3/`: `t.sh`, `place.py`, `guard.py`, `row.py`, `eng.py`.
