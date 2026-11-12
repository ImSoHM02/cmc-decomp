# alchemy_1DDC30, functions under 500 instructions (after alch419)
Scripts: `build/alch419/` (alch418's and alch415's copied, R set only where used; `dumpvar.sh BLOCK
FUNC OUTDIR` puts a block into a scratch copy of the unit and runs mwdump plus mwdump_read on it;
blocks in `build/alch419/v/`). Run try.sh, cp, py and git as separate plain commands.

alch419 (inline stack push numbering, nothing linked)
- The push's four s-registers follow plain vreg numbering (higher number, lower register). Target
  order needs count < manager < stack < index; ours numbers index/stack first (named), the
  `traversal->_attrStack` temp and the `getCount()` result after.
- Levers seen (none kept): `int index = attr->_cachedAttrIndex; index = ... + table[index];` makes
  index a late web (highest: index s0 as the target); `stack = m->_attrStacks->get(index)` makes
  stack an inline result; a plain `int count = s->_count;` numbers count low and gives all four push
  registers, but folds `_count++` into `count + 1` (the target re-reads `_count`).
- Best instruction-exact form: `build/alch419/v/n.txt` (30 diff, func_0020B1A0). Register-exact push
  with the fold: `v/m.txt` (81). Pop still wants stack > index > manager.
- Open question: a spelling with a low-numbered count that keeps the `_count` re-read. Then the pop.
  The out-of-line `func_00201A90` (7 diff) is the cheapest test bed (`v/g.txt` dump `dg`).

Open targets, in order
1. alch418's list, largest first: `func_002281E0`, igVertexArrayHelper `vfunc8C`, `func_00205030`,
   igAnimationCombiner `vfunc58`, `func_00203400`, `vfunc70`, `func_002234B0`, `func_002253A0`,
   `func_0020C600`, `vfunc98`, `func_0020EA50`, `func_00218DD0`, `func_00224CF0`.
2. The push numbering above, then carry it to `func_00201A90`, `func_0020B1A0`, `func_00208A10`,
   `func_00225DF0`, igCommonTraversal `vfunc54`.
3. `func_00223E80` waits for `func_002239D0` (data placement).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_0020B1A0 (alch419 part), func_00201A90, func_00208A10.
