# alch14 chain hand-off (alchemy_1DDC30), after alch81

Read `docs/matching-log.md` "## alch81" and "## alch79". Rows: hard-functions "igCommonTraversal's time stack", "slot 0x20", `vfunc6C__22igTransformSequence1_5Fv`, the near-miss row for `0x22DD10`/`0x2375B0`.

## Owner groups (build/alch81/owners.tsv; rebuild with build/alch81/targets.py 100000 > targets.txt, then owners.py)
584 bare INCLUDE_ASM: `?` 139, igCommonTraversal 44, igVertexArrayHelper 30, igTraversalFunctionList 29, igFrustCullTraversal 26, igTransformSequence1_5 23, igSorter 23, igPsx2EnvironmentMapShader 15, igAnimationCombiner 13. The 16-byte "caller" entries are `igRef<T>` constructors called from `instantiateVtable` (template copies; skip). The 128-byte "between" entries are mostly `igRef` destructors (skip unless dtsolve says `L`).

## Done by alch81
- Owner of the list lookups: igAnimation (members in `igAnimation.h`, mangled names in symbol_addrs). Exact: `getTrackIndex` (0x1FC4F0), `getBinding` (0x1FC6D0). Asm: `createBinding` (0x1FC5A0), `findBinding` (0x1FC740).

## Open targets, in order
1. `findBinding__11igAnimation...` (0x1FC740): target re-reads `this->_bindingList` each pass and tests the binding's 0x18 field with `sltu v1,zero,v1; bnez`. Tried `!entry->_reflectTrack &&` and a bool local. Next: an inline bool getter of that field, or an inline list element getter.
2. igAnimationCombiner around the lookups: `func_001FEC30` (this, igAnimation*, five more args forwarded to `func_001FE720`), `func_001FF3B0` (calls it, then sets the last igAnimationState's 0x48 = 1, 0x50 = f12, 0x54 = f13 - f12, 0x58 = t3, 0x60 = stack arg). Type `func_001FE720`'s arguments first; then `createBinding` (0x1FC5A0, about 300 bytes; it uses the hierarchy's slots 0x58/0x60 and `func_001FC970`).
3. **Big, typed, asm:** igTransformSequence1_5 `vfunc60`/`vfunc68` (`0x22E2D0`, `0x22DDF0`).
4. **Types still missing (alch47's list):** `0x21CE00` owner, sret `igRef` getters `0x202E40`/`0x21E160`/`0x21B260`, `vfunc58__15igShaderFactoryFv`'s class, `0x220BB0`'s class, `vfunc58__11igSceneInfoFv`, `0x203960`/`0x2039C0`, `0x207860`, `0x224700`, `0x227F90`/`0x227FF0`, `0x1FF4A0`.
5. **Blocked on one signature (alch55's list):** `vfunc58__18igCompileTraversalFv`, `vfunc6C__17igCommonTraversalFv`, igGeometry `vfunc40`/`vfunc68`.
6. **instantiateVtable** of igTransformStack / igTraversalFunctionList: need the template base (vtables `0x46D5D0`, `0x46C570`) in the headers.
7. Near misses: `0x2375B0`, `0x22DD10`, `vfunc20__18igAttrStackManagerFi`, `vfunc6C__22igTransformSequence1_5Fv`.

## What worked
- Owner from field offsets: follow a caller's `this` field into the callee and match the offsets against generated headers (igAnimationState's 0x48..0x60 named `0x1FF3B0`'s stores at once).
- New members: add the mangled names to symbol_addrs and rename the INCLUDE_ASM lines, run `configure.py --split`, then try.sh.
- `tools/unguard_loop.sh` with `build/alch81/report.json` from a gates run after try.sh --keep (the setup baseline keeps new functions guarded).

## Avoid
- `if (!s) s = D;` before strcmp where the target sets up both arguments twice: use the ternary in the call.

## Half-done
Nothing uncommitted. No gate proposals.
