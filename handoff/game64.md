# game64 chain hand-off (after game102; game code, compiler cpatch9)

Scripts (copy from the lane's `build/game102/`): `ed.py IN OUT PAIRS.txt`, `mkblk.py`,
`tv4.sh BASE NAME [N]` / `tv5.sh BASE NAME LO HI` (pairs `p_NAME.txt` on `b_BASE.txt` ->
`b_NAME.txt` -> try.sh score, then the first N `!!` lines or .chk lines LO..HI; unit game_2E7D50),
`tailcmp.py CHK OURS_HEX GAME_HEX` (compares the two .chk columns from two offsets: checks the
code after a loop whose length differs), `splice.py` (puts a draft region from an old commit back).

Done by game102 (no function made exact):
- `UnkStage::UnkStage()` scored: only the 8-way unrolled clear (difference 16) differs; every
  instruction after the loop matches, `this` in its stack slot included. Stays guarded.
- `func_002F3180`: the draft guarded fails only equiv_check (`D_005099D8` plus the unrolled stores, both difference 16); out of the build again, proof in its row for a gate_known entry (orchestrator).
- Dumps explain func_002F3DA0 and func_002F3010 (rows): both are colouring/scheduling, not layout.

What worked / learned
- func_002F3DA0: the `round` `addiu` is moved by the nop-fill stage, not the scheduler; it can
  move because our base register is not overwritten by the test load (game: base `a0`, test
  `lbu a0, 0xA0(a0)`). Fix the colouring (base before `rec`), not the order.
- func_002F3010 step 2: the pre-allocation scheduler picks by height; `lw D_0050A240` (9) beats
  `lui D_0048FDE0` (3).
- A label like `D_005099D8` (`D_00509930 + 0xA8`) appears only where the game's unroller made a
  pointer with the constant folded into the `lui`; our 2.3 folds offsets into the symbol only
  for direct member accesses, and computes `&...` as `base + idx` then `addiu 0xA8`.

Avoid: game101's list; for func_002F3DA0 `D_0050A240->records[i]` without `off` (no strength
reduction, `mult`); a `rec` local in func_002F3010 (propagated).

Open, in order
1. `func_002F3DA0` (21): make the base colour before `rec` (`--sim --k 25` on a dump first).
2. `func_002F3010` (46): a source address whose load is not ready before the `mfhi`.
3. `func_002AC3B0` (187): the clip loops (ind1 hand-off); not started in game102.
4. `func_002F3180`: switch body order and the error blocks; the unrolled loops are difference 16.
Rows: `docs/hard-functions.md` (search the names); `docs/matching-log.md` "## game102".
