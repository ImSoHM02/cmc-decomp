# alchemy_1DDC30 hand-off (after alch342)
Scripts: `build/alch342/` (apply.py, guard.py, mkov.py with R set; e*.py are one-off block
edits; docs1.py/log1.py write the row and log lines). Copy them, then set R with the Edit tool.

Done in alch342
- func_001FECE0 (536 bytes) exact: igAnimationCombiner clear. Levers: the state count read
  into a local before the hierarchy's slot 0x58 call and read again into it after
  `_cacheValid = false`; `igAnimationCombinerBoneInfo* info; int j;` declared C89-style in
  that order (for-declared j swapped s2/s3). Prototype now returns `bool`.
- func_002082C0 (548 bytes) guarded, 51 diff, registers plus one store (row). New inline
  `igTObjectList<T>::get(int)`; `stack->get(stack->getCount() - 1)` next to
  `removeAt(stack->_count - 1)` gives the two `_count` loads. func_00208110 retyped to
  `igStringObj**` (reads `_buffer`; same code).

Open targets, in order
1. func_00232410, func_00204D80, func_00209BA0, func_00200A30, func_00202500 (cands_range
   100-256, smallest first; run twinfind first).
2. func_001FF030 (224 instr): the other caller of the igRef copies func_001FEFB0/EF30, likely
   a twin of func_001FECE0's bone-info reset; its prototypes are now at func_001FECE0.
3. igEnvironmentMapShader2 vfuncC4/C8/A8/B8.
4. Colouring dumps (mwdump): func_00201A90 / igCommonTraversal::vfunc54, func_002018D0,
   and now func_002082C0 (why the key is numbered above the name).

Avoid: declaration-order shuffles on func_002082C0 (no effect); all-`_count` or
all-`getCount()` for the pop (CSE'd, 109+ diff).

Skip: as alch339's list (alch252's list, func_00219930, func_0022D670, func_0021E480,
func_00222F90, func_002194F0, igGroup::vfunc40, func_0020B8F0, func_00225B90, func_0021CA90,
func_00214650, func_0022AC30) and every row.
Rows to read: func_002082C0, func_002018D0.
Constructs for a ruling: `igTObjectList<T>::get(int)` with the mixed getCount/_count spelling;
`(igQuaternionf*)&info->_constantQuaternion` (igVec4f field passed to the quaternion setter).
