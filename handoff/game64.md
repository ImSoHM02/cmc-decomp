# game64 chain hand-off (after game92; volume in game code, compiler cpatch9)

Candidate list: `build/tools-shared/worker_tools/game91/labels.py` and `cands.py` (copy both to
`build/LANE/`, point `labels.py` at your `cands.py`); `py -3 build/LANE/labels.py` lists
`labels words unit name jals`, fewest first. Write blocks and scripts with the Write tool; the
harness refuses heredocs. `tools/lane/try.sh` scores one block per run.

Done by game92 (build byte-identical):
- game_2E2C60 on `UnkRanks` reapplied; `config/gate_known.txt:86` re-fingerprinted (`2287470236ab`).
- Exact and unguarded: `func_00305BF0` (game_300F70), `func_0033AEB0`, `func_0033CFC0` (game_337FF0).
- Rows only: `func_002AA630` (address form, as `func_002AA750`), `func_00393A40` (local actor set-up).

What worked
- `delete`/`new` written out as the calls (see `func_00305A30`, `func_00305BF0`).
- An inline view method `s32 count = 0; if (p) count = p->getCount(); return count;` for a loop bound
  where the game branches (a ternary gives `movz`). Pending a ruling.
- A byte-offset local stepped in the `for` header; the order of the steps sets the order of the adds.
- `if (!(x & 1)) return 1;` first when the game branches to the shared return.
- An `igRef` user just before the unit's last `INCLUDE_ASM` needs a braced `extern "C" { }` after it,
  or the full build fails although try/objdiff say exact.

Avoid
- `func_002A9900`, `func_002A96B0`, `func_002A97E0`, `func_0033A910` (see game91's notes).
- `func_002AA630` until `func_002AA750` is solved (same lever).

Open, in order
1. labels.py rows not tried: `func_0033ADA0` (game_337FF0; igRef returned by value, `func_001EB010`
   is `igModelViewMatrixBoneSelect::instantiateFromPool`), `func_002F5560` (game_2E7D50),
   `func_0033EA00` (game_33D360).
2. `func_00393A40`: next step in its row (a u8 view of the item byte; info store before the actor).
3. `func_002F28F0`, `func_003BAAB0` rows' next steps (not reached by game92).
4. `func_00383A90`, `func_00381270`, `func_00396DE0`, `func_00324E50`: rows only.

Rows to read: `docs/hard-functions.md` the game88-game92 rows (end of the main table).
