# views1 hand-off

## Done (all six targets have a first view)
- `UnkBattleSound` `D_0049BF58` (`battle.h`): 4 bytes; `sound` must be `s16` (a `u16` member gives `lhu`).
- `UnkAttack` `D_004FE0E0`..`D_004FE14A` (`battle.h`): whole range is one object; no exact function lost.
- `UnkSortTable` `D_0050AAD0`, `UnkStreamSource` `D_0050AAE0` (local to `game_3D6B00.c`): tried as two objects only; joining them is untested and had no evidence.
- `D_0048FF30` is `D_0048FDE0.vars.side`. The labels `D_004906C0`, `C5`, `C6`, `C8`, `D0`, `719`, `71A`, `71C` are `players[n]` members. `UnkPlayer` gained `unk1D`, `unk1E`, `unk20`, `money`.
- `UnkActorBlock` `D_00503230` (`actor.h`): the 0x18 bytes after the actors; `func_0032D1A0` clears them with the actors.
- `UnkMenuState` `D_004934D0`..`F0` (`game/shop.h`, new header).

## Objects left, in order
1. The rest of the player record labels still separate: `D_004906A8`, `AA`, `AC`, `B4`, `B6`-`BC`, `D4`, `FC`, `70A`-`70D`, in `game_2DF9B0`, `2E1850`, `341B00`, `34A070`, `2D9980`, `2E2C60`. Fold onto `players[n]` the same way (`build/views1/v5b.py` is the pattern). `D_004906BA[][0x54]` forms take `players[i].unk12`.
2. The other battle state labels `D_0048FF24`..`D_0048FFF6`, `D_004900B8`, `D_00490680`, and the 0x2E-stride group `D_00490728`..`D_00490755` in `game_2E2C60`.
3. Shop state: `D_004934B0`..`BC` (pointers declared with different types per unit: `UnkShopItem *`, `u8 *`, `void *`), `D_004934C8` (`s32`, `s64`, `u8[]`), `D_004934ED` (`UnkBattleBitsED`, `UnkBoardMode`). Not tried. Unify the types first.
4. `D_00493350`..`D_004933B0` near options: untested.

## What worked
- `build/views1/t.sh UNIT,UNIT func,func`: rebuild, score, changes against `report_start.json`. `odiff.py UNIT func [-a]` shows the rest.
- A regex rewrite over `src/game/*.c`, skipping comments and dropping the externs (`v2.py`, `v4.py`, `v6.py`). A whole object takes about 40 s to rebuild.
- The gates take about 40 s; run them per object.

## What to look for after a view
- A load order flips: swap the compare's operands (`unk04 > index`, `func_0037AD60`) or the declarations (`func_00326A50`).
- A member is not copied forward over a store like a plain global: `func_002DBAB0` needed its `player = side` after the store. Check any exact function that loses a load order this way before calling the boundary wrong.
- Fingerprints of known gate entries move: see `handoff/views1-gate-proposals.txt`.

## Near misses left by these views (rows in `docs/hard-functions.md`)
- `func_003ADD90` 99.04%: register only (s2/s1/s0 against s0/s2/s1).
- `func_002E06D0` 98.73%: `i`/`end` swapped, loop mechanism 3.
- `func_003B1070` 98.38%: temporaries in `v1` where the game has `v0`; an `s32` return doesn't change it.
- `func_003D7EB0` 98.40%, `func_003D7090` 82.6%: known scheduling and frame differences.
- `func_002E1080` 90.71%: mechanism 4; uses a `count` local awaiting a ruling.

## Known slip
- `func_002D7320` 73.66% to 73.64%: the source order now matches the game's order; the score moves only by how the differing block aligns. No exact function was lost.
