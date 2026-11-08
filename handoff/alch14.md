# alch14 chain hand-off (alchemy_1DDC30), after alch55

Read `docs/matching-log.md` "## alch55", then "## alch47". Rows: hard-functions "igCommonTraversal's time stack" (push puzzle, now also igNode slot 0x7C), "slot 0x20", and `vfunc6C__22igTransformSequence1_5Fv` (alch55).

## Open targets, in order
1. **Types still missing (alch47's list, untouched by alch55):** `0x21CE00` owner (class > 0x78 with a list at 0x74, from `0x2098A0`), sret `igRef` getters `0x202E40`/`0x21E160`/`0x21B260`, `vfunc58__15igShaderFactoryFv`'s returned class, `0x220BB0`'s class (coefficient list 0x2C, morph sequence 0x34), `vfunc58__11igSceneInfoFv` (needs `igInfo::vfunc58`, alchemy_1169E0), `0x203960`, `0x207860`, `0x224700`, `0x227F90`/`0x227FF0`, `0x1FF4A0`.
2. **Small, owner known, blocked on one signature:**
   - `vfunc58__18igCompileTraversalFv` (`func_00207D50(this); func_002281D0(_sorter, _attrStack); if (_userTimeState) vfunc7C(); igTraversal::vfunc58(arg);`): igTraversal slots 0x54/0x58 take one argument every override passes on in `a1`; read it from `vfunc58__17igCommonTraversalFv` or a caller, then retype the whole family (igIntersectTraversal, igFrustCullTraversal bodies are exact and only forward).
   - `vfunc6C__17igCommonTraversalFv`: counted setter of `_sorter` (0x44), declared `igSorter*`. Retyping to `igRef` changes the class's implicit members; check instantiateVtable and the destructor first.
   - igGeometry `vfunc40`/`vfunc68` (`0x213A40`, `0x213B00`): a field found at run time through the meta field `D_00473D78` (its offset at +8); `0x214CC0` fills a similar cache `D_00473D80` with `func_0015DB50(_Meta__11igMetaField, name)`. Find who fills `D_00473D78`.
3. **By size:** `build/alch55/lssm.py MIN MAX` after `build/alch55/t/targets.py 100000 > build/alch55/targets.txt`. 110-200 listed by alch55 (`build/alch55/l1.txt`, `l2.txt`); most are loops over lists, instantiateVtable or constructors.
4. Near misses: `0x2375B0`, `0x22DD10`, `vfunc20__18igAttrStackManagerFi`, `vfunc6C__22igTransformSequence1_5Fv`.
5. Template `_Meta` getters `0x238360`..`0x238550`: ruled to stay asm.

## What worked
- Counted setters: type the slot from the igRef field it stores and write `_field = value;` (igRef's `operator=`). Base pure slots get the same signature; rename in `symbol_addrs.txt`, then `python configure.py` to re-split before `cmp.py`.
- Float-vector compare: `return !(a.x != Z[0] || a.y != Z[1] || a.z != Z[2]);` gives the target's materialized `||` + `xori`. `extern const float D_004372C8[3]` is in the extern block (zero vector).
- `putm.py FILE`, `cmp.py NAME...`, `fin.py [REVERT...]` as before.

## Avoid
- The push shape (`_count++` after `index = _count`): every spelling reuses the first load.
- igRef fields in `&&`/`!` tests give `sltu`/`sltiu` the target doesn't have (row).

## Half-done
Nothing uncommitted. No gate proposals.
