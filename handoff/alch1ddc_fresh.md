# alchemy_1DDC30 fresh functions (after alch437)

alch437 took the bare functions of `cands_range.py alchemy/alchemy_1DDC30 0x1DDC30 0x238790 40 600`
largest first. Scripts: `build/alch437/` (`cands_range.py`, `fam.py`; blocks `c2.txt`, `d1.txt`,
`e2.txt` exact; `b3.txt`/`g1.txt`, `f1.txt`/`g2.txt` guarded). Run try.sh, py and git as separate
plain commands; `tools/lane/try.py put UNIT BLOCKS` puts a block in (`#nm` second line: guarded).

What worked
- Traversal callbacks `(igCommonTraversal* traversal, Node* node)` returning int: the model-view
  top written out (`_cachedOverride >= 0`, then `_count != 0` with `int last`, then `_default`),
  a `float m[4][4]` local for a scratch matrix (igMatrix44f's constructor calls func_001D9A20).
- A second top lookup in one function needs fresh locals (`mvmStack`, `mvm`, `mvmLast`); reusing
  the first ones shifts the scheduling (func_0020B340).
- An igVec3f copy whose loads come z, y, x before the stores: `v.set(t->x, t->y, t->z)` through a
  pointer; `operator=` interleaves load/store.

Avoid
- The inlined list append where the target colours the list below the count (func_002094E0,
  func_0022AA20): declaration order, list locals, the base `igTDataList::append` do not move it.

Open targets, in order
1. Rest of the 92s: `func_001FCC20` (flag-heavy loop nest), `func_00212650`, `func_002138D0`,
   `func_00221680`, `func_00224B80`, `func_002277B0`; then the 88s and 84s of the brief.
2. `func_0022AA20` (10 diffs): mwdump the append (smallest case), then apply to `func_002094E0`.

Rows to read: func_0022AA20, func_002094E0.
