# alchemy_1DDC30 hand-off (after alch372)
Scripts: `build/alch372/` (apply.py, guard.py, unguard.py UNIT BLOCKS replaces a guarded region with a
block; mk.py SRC DST OLD NEW copies a blocks file with one replacement, `~` for a newline). Set `R`
in each to your worktree. try.sh writes the side-by-side diff to `build/try/alchemy_1DDC30.chk`.
No m2c drafts exist for this unit (split changed): work from `asm/nonmatchings/...`.

alch372
- func_00215A90 (904 bytes) exact, bare: inline `igShaderData::setDataPumps(info)` setter.
- func_0020E680 (976 bytes) guarded at 120 diff: only the palette index loop (igRef address
  `attr + 24` hoisted, target re-reads). `igBlendListRecord::_fwdPtr` is now `igAttr**`.
- func_0020AD20 (1004 bytes) guarded at 26 diff, registers only, in the `_matrixOptimization`
  push and pop blocks (the inlined bodies of func_00201A90/func_00201B60).

Levers that worked here
- s-register order: C89 declarations at the top of a loop body (`int k; igAttrStack* stack; int m;`)
  with a separate counter for a reverse loop; `int i;` before `int count = ...`.
- The inline field setter (alch370's lever) again: store through the object, not the igRef address.

Open targets, in order
1. func_0020AD20: try inline igAttrStackManager members for the one-attr push/pop (needs a ruling;
   see its row). func_0020A490 has the same `_matrixOptimization` push puzzle (row).
2. func_0020E680: see its row (an inline getter/setter around the index loop).
3. Rest of `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20 100 500`, smallest first, skipping
   the brief's Skip list: func_002132F0, func_002211F0 (memcpy + 3 slot calls), func_00235FC0,
   func_0020E070, func_0020FF70, igTransformSequence1_5 vfuncDC/vfunc54, ...
4. igAnimationDatabase vfunc58 (row), func_00201120, igSkeleton vfunc54, igShaderProcessor vfunc60,
   igActor vfunc8C (rows).

Skip (not C-ready): as alch370's list (igVertexArrayHelper vfunc90/68/54/5C/60/6C, func_00231CC0,
func_00207370, func_0022A750, func_00212EC0, func_00202500, func_0022D270, func_002006C0) plus the
brief's colouring/FP rows.

Rows to read: func_0020AD20, func_0020E680, func_0020A490.
