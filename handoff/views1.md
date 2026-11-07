# views hand-off (after views2)

## Done in views2
- `UnkScriptState` lives in `include/game/script.h`; `scriptstate.h` only includes it. Every unit
  that used `script.h`'s labels reads `D_0048FD40.code/.pos/.step/.timer/.timer2/.args[n]`.
- `regs[8]` (0x74-0x93) replaces `regs[4]` + `pad84`; s32 `D_0048FDB4`..`D_0048FDD0` are
  `regs[n]` in 12 units. `D_0048FD4C`/`D_0048FD8C` are `.stack[.depth++]` everywhere.
- Exact: `func_002FB390`, `func_002D6200`, `func_003AE470`. Gate fingerprint moves in
  `handoff/views2-gate-proposals.txt`.

## Open, in order
1. The narrow register views still separate: `u8`/`u16 D_0048FDB4`, `u16 D_0048FDB8`,
   `u8 D_0048FDBC` (`game_2CB350`, `game_2F5850`), `u16 D_0048FDB4` (`game_35A270`, `game_35A5E0`),
   `UnkScriptReg D_0048FDB4/B8` (`game_2B7750`, `2BB7A0`, `2BFB00`), `u8 D_0048FDB1` (0x71,
   `unk71`). A narrow read of an `s32` member gives `lw` + mask, not `lbu`/`lhu`: needs a union
   per register (as `UnkScriptReg` does) in `regs`, tried nowhere yet.
2. From the views1 list: the player record labels `D_004906A8`..`D_0049070D` onto `players[n]`
   (`build/views1/v5b.py` pattern), the battle labels `D_0048FF24`..`D_0048FFF6`, `D_004900B8`,
   `D_00490680`, the 0x2E-stride group `D_00490728`..`D_00490755` (`game_2E2C60`).
3. Shop state `D_004934B0`..`BC`, `D_004934C8`, `D_004934ED`: unify the per-unit types first.
4. `D_00493350`..`D_004933B0` near options: untested.

## What worked
- `build/views2/fold.py` (labels -> members, comments skipped), `fold2.py` (s32 externs -> regs),
  `sc.sh` (rebuild + score without needing a byte-identical build), `odiff.py UNIT func [-a]`.
- After a fold, an exact function using `code[pos++]` drops: write `code[pos]; pos++;`.
- Run `sc.sh` per step (about 40 s), the gates once per commit.

## Near misses (rows in docs/hard-functions.md)
- `func_002FB520` 98.78%: xor swap's sign-extension order at the join; operand swaps gave nothing.
- `func_002D8550` 95.23%: `slti` (known difference 9).
- `func_0039DAE0` 91.38%, `func_002E3300` 84.89%: stack pop/push under the view; look again.
- `func_002D57F0` 97.87% (was 98.06): register colouring only, the one drop of the lane.
