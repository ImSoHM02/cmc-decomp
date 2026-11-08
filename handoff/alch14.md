# alch14 chain hand-off (alchemy_1DDC30), after alch147 (volume)

Read `docs/matching-log.md` "## alch147", "## alch144", "## alch139", "## alch135" and
"## reread2"; rows in hard-functions.md for `func_00231A20` and `func_00201D50`.

## Done by alch147 (exact, linked)
- `vfunc88__22igTransformSequence1_5Fi` (slot 0x88 renamed `Fv` -> `Fi`, pure base too).
- `vfunc64__10igSkeletonFPCc` (slot 0x64 renamed `Fv` -> `FPCc`; igAnimationHierarchy's pure 0x64 too).

## Open targets, in order (guarded near misses: unchanged from alch135)
1. `func_00231A20` (guarded, 9 diffs, registers only): `last` must share s0 with `arg`
   and `found`. Next: allocator dump with `reread2/t.sh`, or one variable for last/found.
2. `func_0022AA20` (not started): see alch135's notes in the log; find a1's type first.
3. `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, then callers.txt by size.
4. `func_00201A90` / `func_00201D50` / `func_00201B60` (attr spilled to 0x5C).
Volume candidates (`build/alch147/lst.py` after `own.py`; copy both from
`build/tools-shared/worker_tools/alch139/` and change the paths):
- Near misses with a next step in "## alch147": igTransformSequence1_5 `vfunc40` (registers
  only), `vfunc74`, `findBinding__11igAnimation...`, `vfunc80__6igNodeFP6igNode` (try the
  find/remove inlines on `igTNonRefCountedObjectList<T>` with `T* const&`).
- igCommonTraversal vfunc58 (calls `func_00201EF0`); igGeometry vfunc40/68/6C once
  `D_00473D78` is identified; `vfunc4C__18igTimeTransform1_5Fv` needs igObject slot 0x4C's arg.
- igSkeleton `vfunc6C__10igSkeletonFiPi` (160 bytes), igShaderFactory `vfunc54`,
  igTransformSequence1_5 `vfunc6C` (float compares against D_004372C8.. then the three lists).

## What worked
- A slot signature change: rename every override in config, the INCLUDE_ASM lines, the C
  bodies and the headers (including a pure base's declaration, or `new` of the class fails
  with "illegal use of abstract class"), then `configure.py --split` before `try.sh`.
- Plain bodies on known owners; name helpers like `func_0013A690(list, index, size)` in @head.
- Registry reads: `igRegistry* registry = D_00470908->_registry;` before the flag local.

## Avoid
- Compound shell commands with `&&` plus heredocs/loops, or `git` inside compound commands
  (the worktree guard refuses them); write files with the Write tool.
- The 16-byte `_Meta` getters, the 128-byte `beqz s1` igRef members, and the 176-byte
  igXxxPool `instantiateVtable` family (needs the unregistered template pool base first).
- Unknown-owner functions (`func_0021CE00`, `func_00220BB0`, `func_00225D90`): type work first.

## Half-done
Nothing uncommitted besides gitignored blocks in `build/alch147/`.
