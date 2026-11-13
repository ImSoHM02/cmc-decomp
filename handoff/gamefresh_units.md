# gamefresh units hand-off (gamefresh30, 2026-11-14)

Units touched: game_38B320 (`func_0038B810` guarded), game_341B00 (`func_00349960` guarded),
game_2F9AF0 (`func_002FA910` guarded). Read their rows in `docs/hard-functions.md` and
`docs/matching-log.md` "## gamefresh30".
Scripts in `build/gamefresh30/` (copy, fix the lane name and `R`): `t.sh game/UNIT TAG`,
`guard.py`, `place.py`, `addrow.py`, `pick.py`, `appendlog.py`. pick.py skips every unit named
in this file, so the units below count as worked.

What worked: unit-local prototypes with the parameter type the game masks for (a `u8` parameter
masks a `u8` local at the call, an `s32` one does not); `s32` locals for `lhu`/`lbu` values the
game never re-masks; reading a pointer late (`code = D_0048FD40.code;` after other reads) to
move it to a later saved register; reading `objs[i]` before `sides[i]` for the `addu` order.
Avoid: declaring locals in reverse (spills the wrong one); re-guarding a draft whose `@head`
types are already in the source (redefinition errors in try.sh: drop the `@head`).

Open targets, in order:
1. `func_002FA910` (8 lines): the mask's in-place `andi` in the step test's delay slot (`--sched`).
2. `func_0038B810` (one `nop` before the loop-test label): confirm it is difference 33's form.
3. `func_00349960`: colouring only (an mwdump of vreg numbers).
4. `func_00311EB0`, `func_003B4570`, `func_003D7980` (gamefresh29's rows).
Skip: `func_0036DA40`, `func_00369D30` (game_3654B0, Alchemy matrices and smart pointers),
`func_0038BA40` (local actor with a constructed member at 0x210), `func_00362940` (difference 5
`nop`s, odd loop), `func_00345060`, `func_00344CB0`, `func_00364420` (join `nop`s, difference
33/4), plus gamefresh29's skip list.
