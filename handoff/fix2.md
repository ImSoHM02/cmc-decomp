# Hand-off: fix2

## Open targets, in order
1. `func_00372060` (`game_36EB00`, 99.86%): 3 FPR rows in `if (key->value <= 0.0f)`. The game's literal is numbered below its load (dump: load v48, literal v49 in ours). Row in `docs/hard-functions.md` lists every spelling tried. Next: an exact function with `c.le.s` on a field read and `$f0,$f1`, and what its source does.
2. `func_002BA690` (`game_2B7750`, 83.62%): first-block load order. The behaviour is settled; only schedule and registers are left. 48 declaration orders tried, none exact.
3. Same late parameter copy, type lever untried: `func_0031D3A0`, `func_00322AF0`, `func_0033EB40`, `func_003770D0` (`build/fix2/latecopy.py` is the scan; it stops at each function's first call).

## What worked
- A late `$s` copy of a parameter needs a local of another pointer type. Same-type copies, a `void *` parameter with the cast repeated at each read, and an inline all stay in the entry block. The parameter's own type must differ from the local's: `UnkKeyTarget` is now a separate struct from `UnkKeyItem`.
- `if (value)` on an `f32` gives `c.eq.s value, 0`; `value != 0.0f` gives `c.eq.s 0, value`.
- `build/fix2/var.py` compiles whole-function variants through `mwdump --src-override` in about 3 s each; the gates are only needed for the final score.

## Avoid
- `0.0f >= x` and `!(0.0f < x)`: 2.3 turns them into `c.lt.s`, a different compare.
- `python -I tools/struct_diag.py`: it needs the venv, `build/tools-shared/venv/Scripts/python.exe`, with `--report build/LANE/report.json`.

## Half-done
Nothing. The `$v0` question is closed for the four functions: all stay `void`.

## Rows to read
`func_00372060`, `func_002BA690` in `docs/hard-functions.md`; the bug in `docs/game-engine.md` section 7.
