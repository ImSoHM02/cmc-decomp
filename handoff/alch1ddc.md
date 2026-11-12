# alchemy_1DDC30 hand-off (after alch402)
Scripts: `build/alch402/` (R set in apply.py, guard.py, mkblk.py, fam.py, docs1.py; v2..v13.py
generate the func_0021F4D0 variants from `b4d0.txt`). `chkdiff.py CHK` prints differing lines of
`build/try/alchemy_1DDC30.chk` (ours LEFT). Run try.sh, cp, py and git as separate plain commands.

alch402 (none exact; one guarded)
- `func_0021F4D0` (557 instr, igMorphInstance morph apply): guarded at 74 diff, same length; only
  the inner vertex loops' t-registers differ. Row in hard-functions.md has the levers that worked
  (a `last` local, test via local mask / set via `instance->_dirty`, unsigned `v >> 5` in the test
  and `int word` in the set, `sqrtf(nrm->dot(*nrm))`, one function-level `i`). Next: one mwdump.
- CSE lesson: MWCC 3.0b52 merges `p->f` loads across if/else joins when the base is the same tree;
  a field reached through a local in one place and through `obj->field` in another is not merged.
  `getData()` did not stop the merge here.

Open targets, in order
1. `func_0021D7D0`, `func_001FCE90`, igSorter `vfunc54`; then the rest of
   `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20 500 1200`.
2. `func_002239D0` (300); other igIniShaderFactory helpers near 0x2158F0..0x21CA90.
3. igRef builder families: `build/alch402/fam.py`.
4. `func_0021F4D0` and `func_00211920`: mwdump colouring (rows).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_0021F4D0 (alch402); func_00211920 (alch399).
