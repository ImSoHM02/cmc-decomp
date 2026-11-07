# Hand-off: game20

## Open targets, in order
1. `game_3AC190` unwritten without loops, big ones: `func_003AFC80` (1620 bytes, vector maths), `func_003B1110` (1008, damage preview), `func_003B0E10` (552; `madd.s`, known difference 2), `func_003B02E0` (376, a constructor with four refs: known difference 11 likely). `func_003B0DD0` is a varargs wrapper of `func_003B0460` (frame 0x70, `sw a1, 0x2C(sp)`, `addiu a2, sp, 0x20`); no game unit uses `va_start` yet.
2. `game_2BB7A0` large functions, none with a loop, not written: `func_002BC270`, `func_002BD450`, `func_002BD980`, `func_002BDCB0`, `func_002BE740`, `func_002BEBD0`.
3. The register question behind several rows (`open (game20b)`): one dump of `func_002BD3E0` (flag register) and one of `func_003AE6C0` (`sll` before the base load).
4. `game_3AC190` loops: `func_003AC280`, `func_003AC870`, `func_003ACB10`, `func_003AD2C0`, `func_003AD510`, `func_003AD5C0`, `func_003AD670`, `func_003AD980`, `func_003AE7C0`, `func_003AE940`, `func_003B0460`: one pass with a short row.

## What worked
- Whole batches, then read only the differing lines (`build/game20b/it.sh UNIT FRAG FUNC...`). The left column is ours, the right the game's.
- A two-value `switch` the game shows as `bnez; ...; bne`: an `if` chain on a named value, down to the odd `else if (which != 0)` (`func_003B18C0`).
- Case compares come in reverse source order: list the cases so the game's first compare is last. A `case 13: break;` last gives `beq; li v0, 1` (`func_003AFAF0`, `func_003AF840`).
- Bit-fields: `u8 bit1 : 1` gives `dsll32 30; dsrl32 31`, `bit0` in a test gives `andi 1` (`func_003ADB80`).
- A value `div.s` in a branch slot: compute it in a local before the test (`func_002BC8F0`).
- `s32 mode = op[0]` passed to a `u8` parameter gives the `andi` the game has; `arg = (u8)on` the masked argument (`func_002BE230`).
- An `f12` loaded before the integer arguments: the float comes earlier in the prototype (`func_002B2860` in `game_2BB7A0`; `game_3AC190` still has the old order and its callers are exact).
- A local `UnkActor` calls the `igMatrix44f` constructor; a stack actor the game builds through `func_002D77C0` needs a plain view (`UnkTempActor`).

## What to avoid
- The harness refuses compound shell commands that write files, use `$(...)` around git-free pipelines with `bash`, or `git -C .`: Write the file, then run it in a separate plain call.
- `python` on PATH prints nothing here: use `build/tools-shared/venv/Scripts/python.exe`.
- Don't retry `depth` locals on `func_003AE470`: they move the `lhu` first and cost 20%.
- `gates.sh` tails each gate's output: list findings with `tools/equiv_check.py --report build/game20b/report.json --no-detail`.

## Half-done work
- `include/game/keymgr.h` is new; `game_36EB00` and `game_2B7750` still have their own `UnkKeyMgr`/`UnkKeyItem` views.
- `UnkOptionBits` (`game_309F50`), `UnkScriptReg` and the `UnkBoardView`s are unit-local copies.
- `func_002BE2F0`, `func_002BBEB0`, `func_002BF760` have own literals and stay guarded even when exact.

## Rows and files
- `docs/hard-functions.md`: rows marked `open (game20)` and `open (game20b)`.
- `handoff/game20-gate-proposals.txt`: 1 proposed `config/gate_known.txt` line.
- Scripts in `build/game20b/` (not tracked): `it.sh`, `apply.py`, `q.py`, `fdiff.py`, `unguard.py`.
