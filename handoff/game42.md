# game42 hand-off (2.3 register dumps, game code)

Base: main 5f14627. Read first: `docs/matching-notes.md` section 4, "2.3 register rule" and
"2.3 numbering"; log `## game42`.

## Done
- `func_002E61A0` exact and linked (game_2E2C60): `s32 z = (s8)op[3];` declared last, so its load
  ends `op`'s life and both share `$v0`.

## What the dumps showed
- Temporaries numbered above variables in code-selection order; user locals in reverse declaration
  order (first declared coloured first, `$s0`); compiler-made variables (propagated pointer
  re-created by CSE, hoisted invariant load) below the user locals, coloured last.
- Declaration order only moves real user locals; `op` with a pure initialiser is not one.

## Open targets, in order (rows updated with the dump facts and a next step)
1. `func_00389CB0`: needs `op` kept as a user variable (it is always `v33`, lowest).
2. `func_003842E0`/`func_00384200`: the address `addu` must come before the sum's `sw` in the
   pre-allocation order; five spellings leave the `sw` first (the `lbu`s depend on the store).
3. `func_002B5E80`: hoisted count is a CSE variable coloured last; game colours it first.
4. `func_00367350`: the shared 128.0f temp coloured before `left`; an `f32 scale` local is propagated.
5. Not reached: `func_002E0A80` (compare selection, `slt $at`), `func_003255E0` (FPR, likely the same
   constant-temp shape as `func_00367350`), the rest of `build/game42/list97.txt`.

## Avoid
- Writing the body files for `dd.sh` with the `#ifdef`/`#else` lines: the dump aborts
  ("Errors caused tool to abort") and later reads look stale. Body = signature line to closing brace.

## Scripts (build/game42/, untracked)
- `dd.sh UNIT SIG FUNC NAME...` (reread4's, lane paths), `sub.py`, `fdiff.py`; FPR colouring:
  `tools/mwdump_read.py build/game42/d_NAME --class FPR`.
- `rows2.py` (move a row to done), `rowfix.py` (append to rows), `inslog.py`, `list97.txt`.
