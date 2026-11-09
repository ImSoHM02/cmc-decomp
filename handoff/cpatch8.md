# cpatch8 hand-off (cpatch8b, 2026-11-10)

Read `docs/matching-log.md` "## cpatch8" and "## cpatch8b"; `docs/compiler-id.md` "Loop invariants (cpatch8)".

Done (cpatch8b):
- Gate review of the `-pcrel-lc` switch: 41 entries re-fingerprinted `(cpatch8b)`, 12 removed (pass
  now), 1 added (`func_002D5520`). Gates 4/4, 0 WARN/HIT (see the GATES line in the log).
- Re-fits: `func_002CDC00`, `func_002D2170`, `func_002F7F00`, `func_002F7F90`, `func_002F8E10`.
- New exact and unguarded: `func_003D4AC0`, `func_002ABFC0`, `func_002DF3A0`.

Open:
- Adopting `-pcrel-lc` is the owner's call (the merge needs gates clean and no linked function lost).
- 27 functions still score below main (`build/cpatch8/g2.txt`, score section). Two compiler
  patterns seen, neither a behaviour change:
  - call-free loops: the game keeps invariant loads in registers (`func_00377180` `stateCount`),
    -lc reloads them; a local before the loop fixed `func_002DF3A0`, but in `func_00377180` it adds
    an entry guard.
  - loops with a call: the game recomputes `i * size` each pass (`func_002ADD50`, `func_002ADDE0`,
    `func_002ADE70`, `func_002D5B20`), ours strength-reduces it (one more saved register). Likely
    a compiler matter, not C.
- Lever that worked: `s32` for a byte local that is only compared or passed (`last`, `mode`,
  `owner`); a pointer walk where the game walks a pointer (`func_002ABFC0`); the game's top-tested
  loop as `for (i = 0;; i++) { if (x == 0xFF) break; ... }`.

Scripts (`build/cpatch8/`): `oldnew.sh` (each failing gate finding, main checkout vs ours, read-only),
`items.py` (finding items only one side has), `upd.py GATES_OUT EDITS` (re-fingerprint, tag
`(cpatch8b)`), `try1.sh UNIT FUNC LINE TEXT [keep]` (one-line variant, objdiff object, diff count),
`rep.py FILE OLD NEW` (block replace), `ung.py FILE FUNC` (drop a function's guard), `fd.sh UNIT FUNC`,
`rows.py` (hard-functions notes). cpatch8's own: `pr.sh`, `exp.py`, `gb2.sh`, `gb3.sh`, `xd.py`.
