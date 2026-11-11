# alchemy_1DDC30 hand-off (after alch324)
Scripts: `build/alch324/` (apply.py, guard.py, rowcheck.py with R set; cands2.py, twinfind.py;
d2.py adds log/handbook lines by key). Copy them, then set R with the Edit tool.

Done in alch324 (exact, unguarded):
- func_00224700 retyped `(UnkTransformNode*, igCommonTraversal*)`; func_00224540's casts gone.
- func_00208830 (472 bytes): distance fade callback, unit view `UnkFadeGeometry`; `sqrtf`.
- func_0020E4A0 (476 bytes): igCompiledGraph model-view slots; new inline
  `igTNonRefCountedObjectList<T>::find(T* item, int start)` -> `find(&item, start)`.
- func_00220CF0 (472 bytes): morph key-frame bracket search (leaf).
- igPsx2EnvironmentMapShader::vfuncC4 (472 bytes); `alchemy/igImage.h` now included.

Levers that worked
- Key copied to a stack slot per search: the by-value item passed by address (`find(&item, start)`);
  a plain conversion to the base's `find(const T&, int)` kept it in a register.
- `igRef::instantiate(pool)` where the target releases the old pointer after `func_00160E30`
  and stores the new one raw (not an `igRef<T>(..., igTakeOver)` assignment).
- Operand order `time > key` put the `sltu` in `at` (the `key < time` spelling used v1).
- s-registers: `int index;` declared before the attr local swapped them into place.
- A pointer computed before an early return (`const igMatrix44f* matrix = &top->_m;`) when
  the target's `addiu` sits before the flag test.

Open targets, in order
1. func_00204560, then rowcheck 100-256 (`py -3 build/alch324/rowcheck.py build/alch324/cands.txt
   100 256` after `cands2.py 256`): func_0022B1E0, igCompileTraversal::vfunc54/74, func_0021CA90,
   func_00225B90, func_001FF840, func_0022AC30, ...
2. igEnvironmentMapShader2::vfuncC4 (the base of the one matched here) and its siblings C8/A8/B8.
3. func_002018D0 (binary search), func_002143F0 (inline child count; drafts m1/m2).
4. func_002194F0 / func_00222F90 rows; igGroup::vfunc40 and func_0020B8F0 rows.

Skip: as alch318's hand-off (alch252's list, func_00219930, func_0022D670, func_0021E480).
Constructs for a ruling: the new `find(T* item, int start)` pair in igNonRefCountedObjectList.h;
the `UnkFadeGeometry` view; `_sortExtra`/`_attrE4`/`_attrE8` on UnkTransformNode.
