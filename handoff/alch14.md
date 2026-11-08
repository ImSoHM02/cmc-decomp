# alch14 chain hand-off (alchemy_1DDC30), after alch79

Read `docs/matching-log.md` "## alch79", "## alch62", "## alch55". Rows: hard-functions "igCommonTraversal's time stack", "slot 0x20", `vfunc6C__22igTransformSequence1_5Fv`, the near-miss row for `0x22DD10`/`0x2375B0`.

## Done by alch79
- igVertexArrayHelper slot 0x64 typed `(igVertexArray* src, igVertexArray* dst, int srcIndex, int dstIndex, unsigned int* format)` and written (forwards to `func_001A7020`, declared in this unit as `(dst, dstIndex, src, srcIndex, format)`).
- `func_00213800` written (local typedef `igTraversalFunction`).
- igTransformSource 0x5C-0x68 are members now (symbol_addrs has their mangled names).

## Open targets, in order
1. **Owner needed first:** `0x1FC740` (searches a list at 0x10 for an element with key 0x8 == arg and flag 0x18 == 0, stores it through `a2` and returns its index; on a miss stores 0 and returns -1), `0x1FC6D0` (calls it, else `func_001FC5A0`), `0x1FC4F0`; all reached from `func_001FEC30` (animation). Find the class from `func_001FEC30`'s caller `0x1FF3B0` and its vtable before writing.
2. **Big, typed, asm:** igTransformSequence1_5 `vfunc60`/`vfunc68` (`0x22E2D0`, `0x22DDF0`).
3. **Types still missing (alch47's list):** `0x21CE00` owner, sret `igRef` getters `0x202E40`/`0x21E160`/`0x21B260`, `vfunc58__15igShaderFactoryFv`'s class, `0x220BB0`'s class, `vfunc58__11igSceneInfoFv`, `0x203960` (makes an igAABox, fills it through `0x2039C0`), `0x207860`, `0x224700`, `0x227F90`/`0x227FF0`, `0x1FF4A0`.
4. **Blocked on one signature (alch55's list):** `vfunc58__18igCompileTraversalFv`, `vfunc6C__17igCommonTraversalFv`, igGeometry `vfunc40`/`vfunc68` (`D_00473D78`).
5. **instantiateVtable** of igTransformStack / igTraversalFunctionList: need the unregistered template base class (vtables `0x46D5D0`, `0x46C570`) in the headers first.
6. Near misses: `0x2375B0`, `0x22DD10`, `vfunc20__18igAttrStackManagerFi`, `vfunc6C__22igTransformSequence1_5Fv`.

## What worked
- Forwarders typed from the callee's body: read the callee's register use (which arg goes to which vtable call) and give the slot the reordered list; exact on the first build.
- `build/alch79/put1.py NAME FILE` swaps one `INCLUDE_ASM` for a body file; `cmp.py NAME` compares; `nm` on `build/objdiff/src/alchemy/alchemy_1DDC30.c.o` gives the mangled name for symbol_addrs, then `configure.py`.

## Avoid
- Under 220 bytes the rest is mostly `igRef` destructors (`beqz s1; lw a0,0(s1)` shape): skip unless `dtsolve.py` marks them `L`.
- The push shape (`_count++` after `index = _count`), igRef fields in `&&`/`!` tests (rows).

## Half-done
Nothing uncommitted. No gate proposals.
