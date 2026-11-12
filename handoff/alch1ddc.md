# alchemy_1DDC30 hand-off (after alch395)
Scripts: `build/alch395/` (R set in apply.py, guard.py, mkblk.py, docs1.py; ed3.py/ed4.py make the
C89-declaration variants of func_00209FF0). chkdiff.py CHK prints the differing lines of try.sh's
`build/try/alchemy_1DDC30.chk` (ours on the LEFT, the target on the RIGHT).
Run try.sh, cp, py and git as separate plain commands (a `cd; py; try.sh` chain and a heredoc were
refused); write scripts with the Write tool.

alch395 (nothing linked; two guarded bodies with rows)
- `func_00209FF0` (0x209FF0): 193 -> 183 (block `build/alch395/f9ff0f.txt`). Every s-register and
  frame slot as the target: `int index = ...[meta->_id];` as a statement, `bool skinned;` before
  `pushed`, C89 `stack, pool, top, objects` at the skinned branch's top, `int count;` at function
  level before `mvm`. Left: the first stack lookup loads `meta->_id` before the index table and
  keeps table/data in a1/v1 (ours a0/v0), shifting all later code by one slot. Tried and worse:
  `meta` before `manager` (274), no `manager` local (274); `int id` no change. Next: an inline
  `igAttrStackManager::getStack(igMetaObject*)`. The trim after `func_00161BB0` is written as
  `attr->_matrixList->igTDataList<igObject*>::vfunc44();` and waits for a ruling.

- igMorphInstance `vfunc64` (0x220500): 219 -> 174 (block `build/alch395/m64c.txt`), guarded with
  a row. The vertex count is an if chain `4 || 2 || 5` then 0, 1, 3 (a switch makes a jump table).
  Left: format/count/stride-pointer s-registers (s3/s2/s6, target s6/s3/s2) and a `b` the target
  has at the end of the type-3 arm. Third try spent (m64d worse); a fourth only with a new idea.

Open targets, in order
1. `func_002239D0` (300), then the rest of `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20
   100 500`, smallest first.
2. `func_0021E480` (row, 87).

Skip: the brief's Skip list; igTransformSequence1_5 `vfuncE0` (slot signature); every function
with a hard-functions row.
Rows to read: func_00209FF0; igMorphInstance vfunc64; igVertexArrayHelper vfunc68; igTransformSequence1_5 vfunc54.
