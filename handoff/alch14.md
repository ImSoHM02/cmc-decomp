# alch14 chain hand-off (alchemy_1DDC30), after sig8

sig10 (read "## sig10"): slots retyped and written, exact and linked: igShaderFactory 0x54 `(igSimpleShader*, igShaderData*, void*)` (Ini override renamed too, still asm), igMorphBase 0x54, igVertexArrayHelper 0xA8 (and 0x6C retyped, body asm). Next take-over candidates: `func_0021C130` (igDriverDatabase, counted temp at 0x4C with a NULL start), then `build/igref3/scan.py alchemy_1DDC30`.
Read the log's "## sig8" (nothing here; placeholder scan still open), "## sig6", "sig4", "alch147", "alch144", "alch139", "alch135", "reread2"; rows
for `func_00231A20`, `func_00201D50` and `vfunc40__22igTransformSequence1_5Fv` (0x2375B0).

## Done
- sig4: `igTObjectPool<T>` (12 pool `instantiateVtable`), `igTNonRefCountedObjectStack<T>` for
  igTransformStack, `vfunc74__22igTransformSequence1_5Fv`. sig6: `igTransformSequence1_5::vfunc4C`,
  `igAttrStack::instantiateVtable` over `igTNonRefCountedObjectStack<igAttr>`; `func_001000E0`
  named `_dpfge` (MWCC's double `>=`). All exact and linked.
- sig9: igEnvironmentMapShader2 slot 0x8C renamed `setEnvMapTexture(igTextureCubeAttr*)`, exact
  and linked (`bool hasImage = ...->getImage(0) != NULL; if (!hasImage)` gives the `sltu`; ruling
  pending). Placeholder scan: `build/sig9/argscan.txt` (worktree; regenerate with
  `python build/sig9/argscan.py alchemy_1911B0 alchemy_1DDC30`). Skip in it: `igGeometry::vfunc94`
  (a1/a2 set by the code, false positive), igShaderFactory/igIniShaderFactory 0x54 (igRef temp on
  the stack, and the Ini override sits in a second vtable).

## Open targets, in order (guarded near misses: unchanged from alch135)
1. `func_00231A20` (guarded, 9 diffs, registers only): `last` must share s0 with `arg`
   and `found`. Next: allocator dump with `reread2/t.sh`, or one variable for last/found.
2. `func_0022AA20` (not started): see alch135's notes in the log; find a1's type first.
3. `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, then callers.txt by size.
4. `func_00201A90` / `func_00201D50` / `func_00201B60` (attr spilled to 0x5C).
Volume (`build/alch147/lst.py` after `own.py`, from `worker_tools/alch139/`, paths changed):
- Near misses: igTransformSequence1_5 `vfunc40` (registers only, see row),
  `findBinding__11igAnimation...`, `vfunc80__6igNodeFP6igNode` (find/remove inlines on
  `igTNonRefCountedObjectList<T>` with `T* const&`).
- igCommonTraversal vfunc58 (calls `func_00201EF0`); igGeometry vfunc40/68/6C once
  `D_00473D78` is identified.
- Placeholder retypes: `build/sig6/argscan.py alchemy_1DDC30` (copy from sig6's worktree build
  or rewrite: `vfunc*Fv` whose asm reads a1-a3 before its first call; struct returns are false
  positives). Retype base and every override; skip slots with overrides in 1169E0.
- igSkeleton `vfunc6C__10igSkeletonFiPi`, igShaderFactory `vfunc54`, igTransformSequence1_5 `vfunc6C`.

## What worked
- Template base that overrides nothing: declare it empty, derive the class from it, name each
  instance vtable `__vt__NN<mangled> = ADDR; // type:u32` (ld otherwise fails with "defined in
  discarded section .dead"), then `configure.py --split`. Check the vtable with `vtdump.py`.
- igList append inline: `int index = list_member->getCount();` before the `list` local.
- A slot signature change: rename every override in config, INCLUDE_ASM lines, C bodies and
  headers (including a pure base's), then `configure.py --split` before `try.sh`.

Avoid: `git` or heredocs inside compound shell commands; the 16-byte `_Meta` getters, the
128-byte `beqz s1` igRef members; unknown-owner functions (`func_0021CE00`, `func_00220BB0`,
`func_00225D90`) before type work. Half-done: nothing uncommitted.
