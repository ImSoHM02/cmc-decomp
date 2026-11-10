# game64 chain hand-off (after game91; volume in game code, compiler cpatch9)

Candidate list: `build/tools-shared/worker_tools/game91/labels.py` and `cands.py` (copy both to
`build/LANE/`, point `labels.py` at your `cands.py`); `py -3 build/LANE/labels.py` lists
`labels words unit name jals`, fewest first. Write blocks and scripts with the Write tool; the
harness refuses heredocs. `tools/lane/try.sh` scores one block per run.

Done by game91 (build byte-identical):
- Exact and unguarded: `func_00302410` (game_300F70), `func_003395D0` (game_337FF0).
- NON_MATCHING with a row: `func_002B4CC0` (loop constants hoisted plus difference 33).
- Rows only: `func_003B8580` (two argument moves swapped; the draft made defuse_check WARN, so
  it was taken out), `func_002B7ED0` (difference 4).
- game_2E2C60's `D_005097C0` on `UnkRanks`: byte-identical (commit da679adb) but reverted
  (413cd725). It changes the guarded `func_002E6FD0`'s code, so `config/gate_known.txt:86` needs
  the new fingerprint (orchestrator). After that, reapply da679adb.

What worked
- An early `return` the game sends to the shared epilogue: wrap the body in the `if` and keep one
  `return` (`func_003395D0`, `func_00302410`).
- `bool flag = false; ... flag = true;` gives `daddiu r, zero, 1`; an `s32` gives `li`.
- One address read at two widths (`lhu` in `func_00302410`, `lbu` in `func_00303A40`): keep each
  function's own block-scope `extern` type. Do not unify them.

Avoid
- `func_002A9900`, `func_002A96B0`, `func_002A97E0` (class modelling, see game90's notes),
  `func_0033A910` (Alchemy matrix calls plus a virtual call).

Open, in order
1. labels.py rows not tried: `func_00305BF0` (game_300F70), `func_00393A40` (game_38C400),
   `func_002AA630` (game_2A7270), `func_0033CFC0`, `func_0033AEB0`, `func_0033ADA0` (game_337FF0),
   `func_002F5560` (game_2E7D50), `func_0033EA00` (game_33D360).
2. Reapply da679adb once gate_known.txt:86 is re-listed.
3. `func_002F28F0`, `func_003BAAB0` rows' next steps.
4. `func_00383A90`, `func_00381270`, `func_00396DE0`, `func_00324E50`: rows only.

Rows to read: `docs/hard-functions.md` the game88-game91 rows (end of the main table).
