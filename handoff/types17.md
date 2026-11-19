# types17 hand-off

Done: `UnkTempActor` is in `include/game/actor.h` (four units use it); `UnkShopEntry`'s flag byte
is `UnkShopFlags flags` at 2 (`include/game/shop.h`). Both byte-identical, 0 worse.

Open targets, in order (rows in `docs/hard-functions.md`, each with a types17 note):
1. One compiler question for `func_002D89C0`, `func_00393A40`, `func_00386D40`: the game tests
   the flag byte and reuses that loaded register in the read-modify-write store made through a
   second address register (row + 0x2D8 / entry + 2). Ours reloads the byte or folds the two
   addresses into one. Decide whether this is a `kind: compiler` difference before more tries.
2. `func_002D89C0`: `build/types17/v2d8d.txt` gives the game's 8 saved registers and allocation
   (219 diff, not kept, committed body 207). `func_00386D40`: `v386a.txt` matches the pointer
   arithmetic (127) but equiv_check WARNs on the extra load, so not kept.

Avoid: a nested halfword struct for `UnkBattleItem` (tried, 59 uses in 7 units, no change).
Scripts in `build/types17/`: `t.sh UNIT TAG`, `getblk.py`, `putbody.py`, `rownote.py`,
`chk.sh` (`units.txt` = the 41 units that include actor.h/shop.h/battle.h), `edflags.py`.
