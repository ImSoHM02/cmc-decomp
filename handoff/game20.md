# Hand-off: game20

## Open targets, in order
1. `game_3AC190`: 11 first-pass bodies never diffed (rows `open (game20)`): most are one pass from exact.
2. `game_3AC190` unwritten without loops: `func_003AD4E0` is done; remaining drafts `func_003ADB80`, `func_003ADCB0`, `func_003ADD90`, `func_003AD980`, `func_003AE940`, `func_003AF840`, `func_003AFC80`, `func_003B02E0`, `func_003B0E10`, `func_003B1110`, `func_003B1500`; `func_003B0DD0` looks like a varargs wrapper of `func_003B0460`.
3. `game_2BB7A0` large functions, none with a loop, not written: `func_002BC270`, `func_002BD450`, `func_002BD980`, `func_002BDCB0`, `func_002BE740`, `func_002BEBD0`.
4. `game_2BB7A0` second-pass rows: `func_002BE230`, `func_002BE2F0`, `func_002BF580`, `func_002BF760`.
5. `game_3AC190` loops: `func_003AC280`, `func_003AC870`, `func_003ACB10`, `func_003AD2C0`, `func_003AD510`, `func_003AD5C0`, `func_003AD670`, `func_003AE7C0`, `func_003B0460`: one pass with a short row.

## What worked
- Whole batches, then read only the differing lines (`build/game20/it.sh`). 71 exact in 20 minutes.
- Arguments that are computed before stack stores are locals: `f32 x`, `s32 time`, `s32 mode`, `item`, then the stores (`func_002BBA20`, `func_002BBB10`, `func_002BBC40`). Prototype `s32`, not `u16`, or the call re-masks.
- A value used across a call and computed first is the first local (`func_002BBD10`: `f32 b`, the other inline).
- `s32 on = op[1] != 0 ? 1 : 0;` used as test and argument went exact (`func_002BCAA0`); `? true : false` puts an `andi 0xFF` in. Try it on the flag rows.
- `(s8)` on an operand gives `lb`. `(u32)(u16)` gives the unsigned-to-float test. `switch` with one case gives `beq; b`.
- A local camera pointer per `if` block (`func_002BFA10`). `&D_004FEA30[i]` in a local, not `D_004FEA30[i].info` (`func_003AC1C0`).
- `func_002BE5A0` shows `s64` rows through `__divdi3`/`__floatdisf`: check `ld` before reading a draft's `s32`.

## What to avoid
- The harness refuses long compound shell commands that also write files: write files with the Write tool, run them in a separate call.
- Don't retry the `li 1; movz; beqz` flag with an inline `bool` helper: it changes nothing (row `game_2B7750`).
- `gates.sh` tails each gate's output, so WARN lines drop off: list them with `python tools/equiv_check.py --report build/game20/report.json --no-detail`.

## Half-done work
- `include/game/keymgr.h` is new; `game_36EB00` and `game_2B7750` still have their own views of `UnkKeyMgr`/`UnkKeyItem` for a types lane to move.
- `UnkOptionBits` (`game_309F50`), `UnkScriptReg` and the `UnkBoardView`s are unit-local copies.
- `func_002BE2F0`, `func_002BBEB0`, `func_002BF760` have own literals and stay guarded even when exact.

## Rows and files
- `docs/hard-functions.md`: rows marked `open (game20)`.
- `handoff/game20-gate-proposals.txt`: 3 proposed `config/gate_known.txt` lines.
- Scripts in `build/game20/` (not tracked): `it.sh`, `apply.py`, `q.py`, `fdiff.py`, `mkhdr.py`.
