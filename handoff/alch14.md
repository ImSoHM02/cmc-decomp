# alch14 chain hand-off (alchemy_1DDC30), after alch130

Read `docs/matching-log.md` "## reread1" and "## alch130". Rows: hard-functions "slot 0x20"
(igSorter part still open) and `vfunc78__17igCommonTraversalFl` (now also covers vfunc7C).

## Done by alch130
- `vfunc20__18igAttrStackManagerFi` exact, unguarded, linked: read `D_00470908->_registry`
  into a local before `bool simple = _simpleLightMgr;`.
- `vfunc7C__6igNodeFP6igNode` written, guarded (11 of 31 words, the s1/s2 swap).

## Open targets, in order
1. The s1/s2 swap (vfunc78, vfunc7C): target keeps the list in s1 and the index in s2; the
   append form gives the reverse whenever the list is loaded from `this` with `this` dead
   afterwards. Tried: inline `igTDataStack<T>::push(T)` and `push(const T&)`, `int index;`
   declared first, null test on the field with the local inside the `if`. Next: an allocator
   dump (`tools/mwdump.py`) of vfunc7C against vfunc20 (which colours right).
2. `func_00201A90` (attr push, 49 diffs): target spills `attr` to 0x5C(sp) and reloads it
   after the grow call, so `attr` is address-taken in the original (a by-reference push?).
   My block `build/alch130/b7.c` has the right slot math
   (`attr->_cachedUnitID + _attrStackIndexTable[attr->_cachedAttrIndex]`) and the call
   `func_00201EF0(manager, stack, slot, attr)`; the 2nd parameter should be `igAttr*`
   (the extern says igMatrixOptStateAttr*). A `push(const T&)` on igTDataStack did not
   change the output (check igNonRefCountedObjectStack's base first).
3. Other bare callers, smallest first: `build/alch130/callers.txt` (asm line counts):
   `vfunc74__19igInterpretedShaderFv` (ref assign from instantiateFromPool without addRef,
   then an inline `setCount(0)`-like on 0x2C: `if (cap < 0) grow(list, 0, 4) else _count = 0`),
   `func_00231A20`, `func_00229AA0`, `func_0022EC60`, `func_00201D50`, ...
4. The previous hand-off's list (own.py volume, `func_0021CE00`, `func_00220BB0`, ...).

## What worked
- When the target loads a global before a field byte, a local for the global's field read
  first lets the scheduler put the byte load in the load's latency.
- `build/alch130/strip.py NAME` moves a guarded body to `g_NAME.c` so `tools/lane/try.sh`
  really compiles a block for it; `guard.py BLOCKFILE` puts it back guarded.

## Avoid
- try.sh on a function that still has a guarded body (scores the old body).
- Heredocs with `cat >` and `python -c` multi-statement commands (guards refuse); use scripts.

## Half-done
Nothing uncommitted besides gitignored blocks in `build/alch130/`.
