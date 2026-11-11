# alch252 chain hand-off (after isof1; unit alchemy_1169E0 only)
Scripts: `build/isof1/` (apply.py, guard.py, mv3.py, cands2.py, rowcheck.py, findpat.py; b1..b10.txt
are the func_0014B300 probes). Set `R` in each with Edit to your worktree.

The `sltu zero,v0; xori 1; beqz/bnez` test after func_00160B00 is solved (isof1):
- It is an inlined bool function whose body is `return !func_00160B00(this, meta);`, called
  positively: `if (obj->isNotOfType(meta))`. The inline's return value is not narrowed (no
  `andi 0xFF`), and the call-site `!` cannot fold into a branch. Works with the unit's
  `igObject*` declaration and with a `bool` one (b9, b10: func_0014B300 EXACT).
- Not it (all tried on func_0014B300): `bool b = f(); if (!b)` (sltu, bnez), `if (b == false)`
  (same), `bool nb = !f(); if (nb)` and `int nb = !f()` (sltu, xori, andi 0xFF, beqz),
  `if (!(bool)f())` (bnez), an inline `bool isOfType() { return f(this, m); }` with `!` at the
  call site (folds to bnez; pointer, int and bool declarations alike).
- Committed: `inline bool isNotOfType(igMetaObject*)` declared in igObject (igObject.h, hand:
  isof1), defined inline under the func_00160B00 declaration in alchemy_1169E0.c. The name and
  the negating body are accepted provisionally (ruling isof1); func_0014B300 went in bare at the merge.
- func_00169540: `if (dir && !obj->isNotOfType(meta))` is the expected form (sltu, xori, bnez).
  vfunc78 first test: `if (_memType->isNotOfType(igRefMetaField::_Meta) && _endianSwap)`.

Open targets, in order
1. func_0014B300: done (bare at the merge, 388 bytes).
2. vfunc78 (row) and vfunc94 (row; draft build/tools-shared/worker_tools/alch304/v1.txt) with
   isNotOfType at the first test (and vfunc94's last); then vfunc94's join register.
3. func_00169540 with `!isNotOfType` after the `dir &&` test.
4. Candidates of 100..256 instructions (`cands2.py 256`, `rowcheck.py cands.txt 100 256`; not run).
5. update__10igDataPumpFl (alchemy_238790, another unit) likely takes the same form over func_0015DE80.
Skip: as before (git show 48438e7c:handoff/alch252.md), func_00219930, func_0015D390 and every
function with a hard-functions row other than those above.
Read: matching-log "## isof1"; hard-functions rows for vfunc94 and vfunc78.
