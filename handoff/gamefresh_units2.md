# gamefresh units hand-off 2 (gamefresh18, 2026-11-13)

Units: game_2D2310, game_300F70, game_312140, game_373860, game_3AC190, game_2E7D50.
Read the rows marked `open (gamefresh18)` (`func_003130B0`), `open (gamefresh16)`
(`func_002D89C0`, `func_003ACF90`) and `open (gamefresh11)` (`func_00302C70`); `func_002D8DA0` is
now parked (the game unrolls its clearing loops by 8, known difference 16).

Scripts (in `build/gamefresh18/`; fix the lane name in `t.sh`): `t.sh UNIT TAG` (try.sh on
`TAG.txt`, diff in `out.txt`), `put.py UNIT FUNC BLOCKS [guard]`, `getblk.py`, `replblk.py`,
`bare.py`, `cands.txt`. Equivalence: rebuild `build/objdiff/src/game/UNIT.c.o`, then
`tools/equiv_check.py --unit game/UNIT --function NAME`.

Done: `func_003B1110` (game_3AC190) exact. game_312140 now includes `alchemy/igDataPumpInfo.h`
and `alchemy/igDataPumpList.h` (for the guarded `func_003130B0`).

What worked:
- `func_003B1110`: the operand-0 owner test written `info->owner == otherInfo->owner` with
  info locals, the operand-1 one `other->info->owner == actor->info->owner` with no info locals
  (that alone fixed the a3/t0 and a0/v1 colouring); `op` declared before the
  `UnkSlotState *state` local (head registers); `s32 func_0038C510(s8, u16)` and
  `void func_0039AFA0(UnkActor *, u16)` unit-local prototypes give the `andi` re-masks.
- `func_003130B0`: per-class inline casts and field-read inlines give every instruction; only
  `s3`/`s4` colouring is left.

Avoid: `func_002F2710`, `func_002F4CF0`, `func_002D9240` (jump tables in `data_43DB24`);
`func_003747E0` (known difference 10); `func_002D8DA0` (difference 16).

Open targets, in order:
1. `func_003161F0` (200, game_312140): untried; loops over `owner->list20` with refcounted
   results (the `func_00316140` row's loop mechanism may block it).
2. `func_00317B10` (104), then `func_00302C70` (game_300F70) per its row.
3. `func_003ACF90` per its row; `func_003764C0` last (case 2 inlines a sibling's loop).
4. `func_003130B0` only with a colouring dump.
