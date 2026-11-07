# Hand-off: order1

No function went exact and no C changed. The lane read scheduler and allocator dumps; the findings are in the rows.

## Open targets, in order
1. `func_00322BC0`, `func_003D7090`, `func_002C7AF0`: the only 3 places in the game with the argument ahead and the result's store in the next call's slot (40 places go the other way, `build/order1/slotstore.py`). Find what they share. `func_00322BC0` also has `tw`/`th` in swapped volatile registers.
2. `func_00371B20`, `func_00371CA0`, `func_00318E30`: the low half goes ahead of a tie in the game.
3. `func_0030B790`, `func_0030B830`: `a1` built after `a0`; in `func_0030B830` a copy of the size that survives in `v0`.
4. `func_003204E0`, `func_00320430`: the global loaded before the index arithmetic, `addu mul, D`.
5. Not reached: `func_003D8200`, `func_003D7E60`, `func_002E1590`, `func_00341B00`, `func_0035E140`. `func_0032D150` is the known epilogue difference.
6. `func_00349E60`, `func_00349090`, `func_00349C20`: partial at `k` 25. With `k` 25 the game's order is close but a local or two sit elsewhere, so the C may also be off; no 2.3 spelling is likely.

## What worked
- `python -I tools/mwdump_read.py DUMP --stage before-preallocation-scheduling` first: a same-deadline tie in the second pass follows that order.
- `python -I tools/mwdump_read.py DUMP --sim --k 25` on any register-only miss. `build/order1/k25sweep.py` ran it on the first 90 of 339 game functions with 4 or more register rows, against struct_diag's pairs: 9 fully explained (the 6 known plus `func_0031D0B0`, `func_0035ED20`, `func_0035E3E0`), 7 partial. The other 249 are not swept (`names[:maxf]` in the script; about 1 s each). Pass it `build/order1/diag/`, written by `struct_diag.py --out`.
- `build/order1/varrun.py SRC FUNC VARFILE show`: a body per `=== name` through mwdump, source restored after. Print-only, about 3 s a variant.

## What to avoid
- Locals, inline helpers, assignments inside arguments and same-width result copies for these order puzzles: they propagate to the same PCode (tried on `func_0030B790`, `func_0030B830`, `func_003204E0`, `func_00318E30`, `func_00322BC0`).
- The return and parameter types of `func_002B76A0` don't move the store.
- `struct_diag.py` needs the venv Python (`build/tools-shared/venv/Scripts/python.exe`); plain `python` has no `rabbitizer`.

## Half-done
Nothing. No source edits are pending.

## Rows to read
`docs/hard-functions.md`: `func_00318E30`, `func_002AE720`, `func_00371B20`, `func_0030B790`, `func_0031D0B0`, the `game_31DE60` row (`func_003204E0`, `func_00322BC0`), the `game_35A5E0` rows. `docs/matching-notes.md` section 2 number 28, section 4 "Scheduler ties".
