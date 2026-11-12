# alchemy_1DDC30 hand-off (after alch395)
Scripts: `build/alch395/` (R set in apply.py, guard.py, mkblk.py, docs1.py; ed3.py/ed4.py make the
C89-declaration variants of func_00209FF0). chkdiff.py CHK prints the differing lines of try.sh's
`build/try/alchemy_1DDC30.chk` (ours on the LEFT, the target on the RIGHT).
Run try.sh, cp, py and git as separate plain commands (a `cd; py; try.sh` chain and a heredoc were
refused); write scripts with the Write tool.

alch395 (nothing linked; one guarded body with a row)
- `func_00209FF0` (0x209FF0): 193 -> 183 (block `build/alch395/f9ff0f.txt`). Every s-register and
  frame slot as the target: `int index = ...[meta->_id];` as a statement, `bool skinned;` before
  `pushed`, C89 `stack, pool, top, objects` at the skinned branch's top, `int count;` at function
  level before `mvm`. Left: the first stack lookup loads `meta->_id` before the index table and
  keeps table/data in a1/v1 (ours a0/v0), shifting all later code by one slot. Tried and worse:
  `meta` before `manager` (274), no `manager` local (274); `int id` no change. Next: an inline
  `igAttrStackManager::getStack(igMetaObject*)`. The trim after `func_00161BB0` is written as
  `attr->_matrixList->igTDataList<igObject*>::vfunc44();` and waits for a ruling.

Open targets, in order
1. igMorphInstance `vfunc64` (0x220500, 300 instructions). Read twice, not written. Shape: if
   `_privateBase` (0x48) is null, `igRef` it from `igMorphBase::instantiateFromPool(func_00160E30(this))`
   (a by-value igRef temp at 0x10C), `func_001604D0(_privateBase, _base)`, clear `_base` (0x2C);
   `flags = _privateBase->_0x8->vfunc5C()` read through `*v0`; bit 1: lock positions
   (`func_001A6FF0` builds a 16-byte lock struct at sp+0xE0, slot 0x64 locks, 0x68 unlocks),
   vertex count from `_privateBase` 0xC or a prim-type switch on 0x28 (4: sum of 0x38's slot 0x64
   over 0x2C prims; 2/5: same loop; 0: n; 1: 2n; 3: 3n), stride 12 -> one `func_001DB7E0(m, p, p, n)`
   else per-vertex; then the 0x18 list of vec3 arrays through `func_001DB710`. Bit 2: normals the
   same with an inverse-transpose matrix (`func_001D9A20` identity at sp+0xA0, `func_001DB2E0`,
   `func_001D9A70`) and the 0x20 list.
2. `func_002239D0` (300), then the rest of `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20
   100 500`, smallest first.
3. `func_0021E480` (row, 87).

Skip: the brief's Skip list; igTransformSequence1_5 `vfuncE0` (slot signature); every function
with a hard-functions row.
Rows to read: func_00209FF0; igVertexArrayHelper vfunc68; igTransformSequence1_5 vfunc54.
