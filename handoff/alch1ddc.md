# alchemy_1DDC30 hand-off (after alch332)
Scripts: `build/alch332/` (apply.py, guard.py with R set; rename332.py the slot-0x54 batch; docs*.py
append log/rows/names; twinfind.py, cands2.py). Copy them, then set R with the Edit tool.

Done in alch332
- Rename: igTraversal slot 0x54 is `vfunc54(igNode*)` (apply passes its node); igTraversal,
  igCommonTraversal, igCompileTraversal, igIntersectTraversal retyped; re-split, byte-identical.
- igCompileTraversal::vfunc54 (484 bytes) exact: two take-over igRef locals in their own block
  (released before the user-time push), `xform->_source = NULL`, `igMatrix44f m;`.
- func_001FF840 (520 bytes) exact: `igObjectRef ref(object)`, igTObjectList's `find(T*)` through a
  cast of the `igObject*` list parameter, then `igRef<igNamedObject>` from igDynamicCast.
- Guarded with rows: func_00225B90 (array zero-fill shape), func_0022AC30 (s1/s2 swap).

Levers that worked
- Ref locals scoped in a block when the target releases them before later code.
- A `package` local read after the count in a written-out non-counted append (target loads it in
  the compare's delay slot).

Open targets, in order
1. igCommonTraversal::vfunc54 (0x207D60, now typed `(igNode*)`; twin of the compile one with a
   registerClass check and a push of func_00207CB0).
2. func_0022AC30 row: one s1/s2 swap left (sorter vs list).
3. func_00225B90 row: find what MWCC clears with a byte loop.
4. func_0021CA90: blocked on the rename `func_0011A840` -> igStringObj::instantiateFromPool
   (docs/proposed-names.md alch332).
5. cands_range 100-256 upward; igEnvironmentMapShader2 vfuncC4/C8/A8/B8; func_002143F0 (inline
   `getChildCount()`); func_002018D0.

Skip: as alch328's list (alch252's list, func_00219930, func_0022D670, func_0021E480,
func_00222F90, func_002194F0, igGroup::vfunc40, func_0020B8F0) and every row.
Constructs for a ruling: the scoped block for igRef lifetimes (vfunc54); the
`(igTObjectList<igObject>*)list` cast in func_001FF840 (or retype the parameter `igObjectList*`).
