# alchemy_1DDC30 hand-off (after alch409)
Scripts: `build/alch409/` (R set in apply.py, guard.py, mkblk.py, fam.py; log2.py appends a
text file to matching-log.md). Run try.sh, cp, py and git as separate plain commands.

alch409 (all exact, bare)
- `func_0020D8F0` (280 bytes), `func_0020DA10` (352), `func_0020B7C0` (304), `func_002098A0`
  (316), `func_002084F0` (352).
- Levers that worked: `stack = traversal->_attrStack._ptr;` where the `operator T*()` read put
  `stack` in s0 regardless of declaration order; C89 declarations in use order; plain pointers
  from `instantiateFromPool(NULL)` released by hand with `igObjectRef::release` after an append;
  if/else with `palette = NULL;` in the else when the target clears in the else block; the
  parameter cast at each use instead of a cast local (s0/s1 swap); a list local before
  `sortedFind` so the list is read before the key copy is stored.
- Callees declared only under NON_MATCHING need prototypes in the block (func_00209DE0,
  func_0016ACE0, func_0016AEE0 got them).

Open targets, in order
1. `func_00200570` (84 instr), the last small one from fam.py; not started.
2. `func_00208140`: row (alch409). Needs a sorted-insert-with-compare inline (ruling).
3. `func_001FCE90`, igSorter `vfunc54`, `func_00203AC0`, `func_0020CCA0`, `func_002218E0`,
   `func_0020EF40`, `func_002239D0`; then cands_range 500-1200.
4. `func_002082C0` row: try alch409's `func_002084F0` levers (list local, per-use casts).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_00208140 (alch409); func_002082C0 (alch342); func_0021D7D0 (alch406).
