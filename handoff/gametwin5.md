# gametwin5 hand-off

Branch `worktree-agent-gametwin5`, from `4198d10a`.

## Done
- No exact bodies. Closer guarded drafts, checkers clean: `func_002B94D0` (registers only),
  `func_002B9630`, `func_002B89D0`, `func_002B9580` (game_2B7750), `func_002E7280` (game_2E2C60).

## What worked
- `andi` then a later sign extension: `u16 raw = lo | (hi << 8);` and `s16 index = raw;` placed
  where the game extends. A slot the game masks once and passes unmasked: `s32 slot = (u16)(...)`.
- Call arguments loaded before clamps (`func_002E7280`): `s32 a = op[0]` locals after the `s8`
  operand loads.

## Open, in order (rows in `docs/hard-functions.md`, each has a gametwin5 note)
1. Flag colouring row (`func_002B8B50`, `func_002B9210`, ...): the flag's constant must be created
   before the slot chain; `s32 found = true;` first gives the registers but loses the `movz`.
   Find a form that keeps the select (dump with `tools/mwdump.py`, `--stage before-register`).
   `func_002B94D0` is the same puzzle (registers only left).
2. `func_002B9630`: the game keeps `slot * 4` in `s1` for all three `units[slot]`; dump it.
3. `func_002B89D0`: operand load order; `--sched` dump.
4. `func_002E7280`: `w - 1` computed once for the compare and the store; dump the clamp blocks.
5. `func_002E4C00`: first read folds into `%lo`; tried reference, extern `D_004FE10C`, inline.

## Avoid
- `func_002B8930` (difference 33). `func_002E7400` with the 7280 locals is worse (77 vs 74).

Scripts: `build/gametwin5/` (`t.sh`, `regd.py UNIT TAG FUNC` replaces a guarded body,
`note.py NOTEFILE` appends tab-separated notes to rows, the gamemid1 set).
