# stackalch2 hand-off

Open targets, in order:
1. `func_00201D50` and `func_00201A90` (alchemy_1DDC30): guarded, 7 diff lines each, colour only: index/count s0/s2 swap. One fix probably closes both (mwdump of both; declsweep once).
2. `vfunc68__15igParticleArrayFUiUiPif` (alchemy_1911B0): not tried; its row needs a vector method in `include/` (address-taken rate vectors).
3. `func_001D6AF0`, `func_001DACB0` (alchemy_1C9820): `&v.y`/`&v.z` hoisting of an address-taken igVec3f local; `operator[]`, `set()` and declaration order do not move it. Next: a compiler-internals dump.
4. `func_001D43A0` (needs a ruling on float references or a method rename), `func_00164420` (needs a `setLocation` overload in `include/`), `func_001D55A0` (old WARN draft): not tried.

What worked: the by-value `find(T* item)` of igTNonRefCountedObjectList (vfunc24 igAttrStackManager, vfunc80 igNode); the Malloc sibling's declarations-first order for vfuncAC igArenaMemoryPool.
Scripts: `build/stackalch2/` (t.sh, getblk.py, setrow.py KEY ROWFILE, mvrow.py).
