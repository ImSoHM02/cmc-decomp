# game26 hand-off

Units `game_38C400` and `game_39B9F0` are now C (yaml lines `c`). Start from `0d25519` plus this branch.

## Open targets, in order
- `game_38C400`: 32 unwritten. Next: `func_003916E0`, `func_00393150` (both kd20), `func_00396470`, `func_00396B30`,
  `func_00396DE0`, `func_00393A40`, `func_00393B60`, then the large ones (`func_0038D4C0`, `func_0038DF30`,
  `func_0038FC80`, `func_003919D0`, `func_00393C50`). Most carry kd9 or a loop.
- `game_39B9F0`: 34 unwritten. Short ones first: `func_0039C170`, `func_0039C610`, `func_0039BAF0`, `func_0039DB60`,
  `func_0039FAE0`, `func_0039F910`, `func_003A4780`, `func_003A4640`, `func_003A4BC0`, `func_003A4CC0`, `func_003A6150`.
- 29 `NON_MATCHING` functions have rows in `docs/hard-functions.md`: search for `game26`.

## What worked
- 9 of the 22 exact in `game_39B9F0` are `return 1;` steps; both dispatchers `return jtbl[D_0048FDA1]();` are exact.
- `s32 x = func_0032E310(...)`, then `&D_004FEA30[x]`: a `u16` return would add an `andi` (`func_003A6010`).
- `D_0048FF78[(u8)index]` with an `s32 index`: returns the unmasked value as the game does (`func_0039B390`, exact).
- Set the `1` first, then the base: `flags = 1; card = ...;` gave the game's registers in `func_0039B390`.
- `(u16)` on `s32` proto result, `id &= 0xFFFF` on an `s32` parameter, `(s8)x` on an `s32` parameter: these satisfy
  the gates' compare checks where a `u16`/`s8` parameter drops the game's mask.
- `s32 mode` with `(s8)mode` gives the game's `dsll32`/`dsra32 24`, and `id &= 0xFFFF` its re-mask: `func_0039AEE0`,
  `func_00393710` exact, kd20 marker or not. Try them on `func_0038C510`, `func_003915E0`.
- `Actor_cardId` (copied from `game_35A5E0`) is a block the game repeats here too; `form = &D_0041AB90[...]` keeps
  the field offset in the load.

## What to avoid
- `bash build/game26/gates.sh > build/game26/gates.log` clobbers its own log: send it to another file.
- `build/game26/ed7.py` takes a guard off without checking: only give it functions at 100%. Doing otherwise fails the
  build at the hash check.
- Removing a function's prototype from the extern block mangles its name: objdiff then says "not in base", 0%.
- Anonymous structs inside a union are refused by this compiler: `UnkBattleCardBits` is a local view for that reason.
- `D_0048FF78`.. and `D_0048FDE0` are one object (`cards` at 0x198), but relocations keep the split's labels.

## Half-done work
- `UnkBattleCardBits` is local in both units; `UnkCardForm`, `UnkCardBase` are local to `game_38C400`, while
  `game_35A5E0` has `UnkCardDef` and others `UnkCardStats` for the same tables: a types lane can merge them.
- `handoff/game26-gate-proposals.txt`: 9 lines. The equiv gate fails on exactly these until they are in
  `config/gate_known.txt`.
- `func_00396850` is one store order away from exact, `func_003938E0` is two branch opcodes away, `func_0039FE10`
  only differs in two bit-clear blocks.
