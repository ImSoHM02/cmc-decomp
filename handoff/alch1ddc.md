# alchemy_1DDC30 hand-off (after alch376)
Scripts: `build/alch376/` (copied from alch372; set `R` in each): apply.py, guard.py, unguard.py,
regard.py UNIT BLOCKS (replace an already-guarded body with a block, stays guarded), mk.py SRC DST
OLD NEW (`~` newline), mkad*.py (func_0020AD20 variants), mke6.py (func_0020E680 block).
try.sh writes its side-by-side diff (ours | target) to `build/try/alchemy_1DDC30.chk`.
A block containing `Class::member(` text makes try.py look for a member symbol: put helper
inline member definitions in the source, not in the block.

alch376
- `igAttrStackManager::push(igAttr*)`/`pop(igAttr*)` inline members (ruling alch372), declared in
  igAttrStackManager.h and defined in alchemy_1DDC30.c just before func_0020A490's guard.
- func_0020AD20 (1004 bytes) now uses them for every push/pop: pass loops match with no C89
  declarations; still 26 diff in the two `_matrixOptimization` blocks (row). A block-local
  manager is copy-propagated (no change).
- func_0020E680: 2 more tries, 120 diff (row): the igRef address `attr + 24` stays hoisted.

Open targets, in order
1. func_0020AD20: a mwdump of the current form (inline `this` temp numbered after the inline's
   locals). func_0020A490 calls func_00201A90 out of line, so the members don't apply there.
2. igVertexArrayHelper vfunc90 (0x234B40, 912 bytes) and vfunc84 (`func_00231CC0`, 240 instr:
   two igIntList creations sized to `a1->_0C`, globals D_00474018/1C/20, func_00231A20 per item).
3. cands_range 100..500 smallest first (all 240+ instructions): func_002132F0 (inlined push/pop
   of attr 0x224 around a slot call through D_00473CB0, a switch on a2 = 1..5),
   func_002211F0 (FP index fade, memcpy), func_00235FC0, func_0020E070, func_0020FF70 (15
   func_00201D50/E30 pairs, fptodp).
4. func_0020E680 (row), igAnimationDatabase vfunc58, func_00201120, igSkeleton vfunc54,
   igShaderProcessor vfunc60, igActor vfunc8C (rows).

Skip: as the alch376 brief's Skip list (colouring rows, FP rows, data placement, argument types).
Rows to read: func_0020AD20, func_0020E680, func_0020A490.
