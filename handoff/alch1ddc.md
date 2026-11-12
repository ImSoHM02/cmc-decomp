# alchemy_1DDC30 hand-off (after alch378)
Scripts: `build/alch378/` (from alch376; set `R` in each): apply.py, guard.py, unguard.py,
regard.py UNIT BLOCKS; mkb.py SRC DST OLD NEW [OLD NEW ...] (`~` newline, several pairs per run);
nest.py SRC DST COND (nests a body under `if (COND)`, for vfunc90's format test).
try.sh writes its side-by-side diff (ours | target) to `build/try/alchemy_1DDC30.chk`.
A block containing `Class::member(` text makes try.py look for a member symbol: put helper
inline member definitions in the source, not in the block.

alch378
- igVertexArrayHelper vfunc84 (`func_00231CC0`, 956 bytes) exact on the first build: plain C,
  `igRef<igIntList> x(create, igTakeOver)`, setCount/setCapacity/set inlines,
  `igRef::instantiate(pool)` on the out-parameters, a qualified `igVertexArrayHelper::vfunc64`.
- vfunc90 (912 bytes) guarded, one load short (row): the target re-reads `format` from the frame
  for `format |= 2` after `format & 2`. C89 `igVec3f* p0;` before `int i0` fixed the loop.
- func_002132F0 (1040 bytes) guarded at 171 (row). MWCC emits a small switch's compare chain in
  the reverse of the source's case order (cases 2, 5/1, 3, 4 give the target's 4,3,1,5,2).
  Left: case 2's own `move v0,zero` return, case 3's hoisted `lui`, the push's colouring.

Open targets, in order
1. cands_range 100..500 smallest first: func_002211F0 (FP index fade, memcpy), func_00235FC0
   (two igAttrList refs at 0x2C/0x28 filled with 34 func_00161B00 appends of this->_40.._78
   and globals D_00474118, D_00473D48, D_00474058, ...; then FP tests of this->_2C against 1.0:
   identify the class from the caller first), func_0020E070, func_0020FF70.
2. vfunc90 row (a test form not CSE'd with the `|=`), func_002132F0 row (case 2's body).
3. func_0020AD20, func_0020E680 (rows: colouring).

Skip: as the alch378 brief's Skip list (colouring rows, FP rows, data placement, argument types).
Rows to read: igVertexArrayHelper vfunc90, func_002132F0, func_0020AD20.
