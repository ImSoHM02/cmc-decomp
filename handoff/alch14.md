# alch14 chain hand-off (alchemy_1DDC30), after sig4

Read `docs/matching-log.md` "## sig4", "## alch147", "## alch144", "## alch139", "## alch135"
and "## reread2"; rows in hard-functions.md for `func_00231A20`, `func_00201D50` and the
`vfunc40__22igTransformSequence1_5Fv` row (0x2375B0).

## Done by sig4 (exact, linked)
- `igTObjectPool<T>` (igObjectPool.h): the 12 pool `instantiateVtable` bodies and `igTNonRefCountedObjectStack<T>` for igTransformStack; instance vtables
  named in `config/symbol_addrs.txt` (required for the link). `vfunc74__22igTransformSequence1_5Fv`.

## Done by sig6 (read "## sig6")
- `igTransformSequence1_5::vfunc4C`, `igAttrStack::instantiateVtable` over
  `igTNonRefCountedObjectStack<igAttr>`; `func_001000E0` named `_dpfge` (double `>=`).

## Open targets, in order (guarded near misses: unchanged from alch135)
1. `func_00231A20` (guarded, 9 diffs, registers only): `last` must share s0 with `arg`
   and `found`. Next: allocator dump with `reread2/t.sh`, or one variable for last/found.
2. `func_0022AA20` (not started): see alch135's notes in the log; find a1's type first.
3. `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, then callers.txt by size.
4. `func_00201A90` / `func_00201D50` / `func_00201B60` (attr spilled to 0x5C).
Volume candidates (`build/alch147/lst.py` after `own.py`; copy both from
`build/tools-shared/worker_tools/alch139/` and change the paths):
- Near misses: igTransformSequence1_5 `vfunc40` (registers only, two more tries by sig4, see
  row), `findBinding__11igAnimation...`, `vfunc80__6igNodeFP6igNode` (try the find/remove
  inlines on `igTNonRefCountedObjectList<T>` with `T* const&`).
- igCommonTraversal vfunc58 (calls `func_00201EF0`); igGeometry vfunc40/68/6C once
  `D_00473D78` is identified.
- Placeholder scan (sig6 target 4, not started): `vfunc*Fv` here whose asm reads a1-a3.
- igSkeleton `vfunc6C__10igSkeletonFiPi` (160 bytes), igShaderFactory `vfunc54`,
  igTransformSequence1_5 `vfunc6C` (float compares against D_004372C8.. then the three lists).

## What worked
- Template base that overrides nothing: declare it empty, derive the class from it, and name
  each instance vtable `__vt__NN<mangled> = ADDR; // type:u32` (ld otherwise fails with
  "defined in discarded section .dead"), then `configure.py --split`.
- A slot signature change: rename every override in config, INCLUDE_ASM lines, C bodies and
  headers (including a pure base's), then `configure.py --split` before `try.sh`.
- Registry reads: `igRegistry* registry = D_00470908->_registry;` before the flag local.

## Avoid
- Compound shell commands with `&&` plus heredocs/loops, or `git` inside compound commands.
- The 16-byte `_Meta` getters and the 128-byte `beqz s1` igRef members.
- Unknown-owner functions (`func_0021CE00`, `func_00220BB0`, `func_00225D90`): type work first.

## Half-done
Nothing uncommitted besides gitignored scripts and blocks in `build/sig4/`.
