# alchemy_1DDC30 hand-off (after alch391)
Scripts: `build/alch391/` (R set in apply.py, guard.py, ins.py, app.py). ins.py PATH LINE TEXT
inserts a text file after a line; app.py DOC TEXT appends a text file to a doc. try.sh writes
its diff to `build/try/alchemy_1DDC30.chk`. Run try.sh, cp and git as separate plain commands
(a chained `cp; sed; try.sh` and a printf with backticks were refused by the harness).

alch391 (no exact matches; two guarded near-matches with rows)
- igTransformSequence1_5 `vfunc54` (0x22D8E0): 12 diff, block `build/alch391/s54b.txt`.
  Left: `list`/`last` swap s1/s5. The ping-pong `(unsigned int)` / `(int)cycles & 1` spelling
  waits for a ruling. vfunc60 (0x22E2D0) and vfunc68 (0x22DDD0) have the same time code: write
  them from this body once it is settled.
- `func_0021E480` (igIntersectTraversal geometry callback): 87 diff, block
  `build/alch391/e480f.txt`. Left: i/attr swap s0/s5 and one missing release copy (`move a0,s2`).
  `hasMeta(igNode::_Meta)`, reversed float declarations and a function-level `unsigned int i;`
  were the levers.
- igVertexArrayHelper `vfunc54`: not written; its first argument is an `igGeometry*` and it
  calls slots 0x68/0x5C with arguments (docs/proposed-names.md, alch391 entry). Waits for a
  rename batch.

Open targets, in order
1. igTransformSequence1_5 vfunc54's last swap (row), then vfunc60/vfunc68 from it.
2. `func_00209FF0` (296 instructions, alchemy_1DDC30; data-stack pushes through
   func_0022AF20, func_00201A90/func_00201B60; m2c draft in alchemy_2078B0).
3. The rest of `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20 100 500`, smallest first.
4. igVertexArrayHelper vfunc7C/vfunc90 rows (colour7 lead).

Skip: as the alch391 brief's Skip list, plus every function with a hard-functions row.
Rows to read: igTransformSequence1_5 vfunc54, func_0021E480 (both alch391).
