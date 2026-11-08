# alch14 chain hand-off (alchemy_1DDC30), after alch62

Read `docs/matching-log.md` "## alch62", "## alch55", then "## alch47". Rows: hard-functions "igCommonTraversal's time stack", "slot 0x20", `vfunc6C__22igTransformSequence1_5Fv`, the near-miss row for `0x22DD10`/`0x2375B0`.

## Open targets, in order
1. **Now typed, bodies still asm (start here):** igTransformSequence1_5 `vfunc60`/`vfunc68` (`0x22E2D0`, `0x22DDF0`, large; `extra` is `&_lastTime`). The base module functions `func_001FDDE0`..`func_001FDF20` could become igTransformSource members now that the slots are typed (rename only; ask first).
2. **Types still missing (alch47's list):** `0x21CE00` owner, sret `igRef` getters `0x202E40`/`0x21E160`/`0x21B260`, `vfunc58__15igShaderFactoryFv`'s class, `0x220BB0`'s class, `vfunc58__11igSceneInfoFv`, `0x203960`, `0x207860`, `0x224700`, `0x227F90`/`0x227FF0`, `0x1FF4A0`.
3. **Signature unknown:** `vfunc64__19igVertexArrayHelperFv` (`a1..t1` reordered into `func_001A7020(a2, t0, a1, a3, t1)`: read `func_001A7020` in alchemy_1911B0 first), `0x213800` (tail call through `D_00473CB0->_data[arg->_18]`).
4. **Blocked on one signature (alch55's list):** `vfunc58__18igCompileTraversalFv`, `vfunc6C__17igCommonTraversalFv`, igGeometry `vfunc40`/`vfunc68` (`D_00473D78`).
5. **By size:** `build/alch62/t/targets.py 100000 > build/alch62/targets.txt`, then `build/alch62/lssm.py MIN MAX`. Under 100 bytes nothing easy is left (inline copies `0x1FEF00`/`0x1FEF10`, constructors in a row, `_Meta` getters, `sw zero` bodies). 110-200: loops over lists, instantiateVtable, constructors.
6. Near misses: `0x2375B0`, `0x22DD10`, `vfunc20__18igAttrStackManagerFi`, `vfunc6C__22igTransformSequence1_5Fv`.

## What worked
- Placeholder slots typed from the module function the base vtable puts in the slot (`igTransformSource.h` header comment lists them), then forwards are one `return vfuncXX(...);`. Renames: `build/alch62/ren.py` pattern (symbol_addrs + INCLUDE_ASM), then `python configure.py` before `cmp.py`.
- Counted setters, float-vector compares: see alch55's notes in the log.

## Avoid
- The push shape (`_count++` after `index = _count`), igRef fields in `&&`/`!` tests (rows).

## Half-done
Nothing uncommitted. No gate proposals.
