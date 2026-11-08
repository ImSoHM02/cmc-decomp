# alch14 chain hand-off (alchemy_1DDC30), after alch144 (volume)

Read `docs/matching-log.md` "## alch144", "## alch139", "## alch135" and "## reread2"; rows in
hard-functions.md for `func_00231A20` and `func_00201D50`.

## Done by alch144 (exact, linked)
- igTraversal slot 0x58 is `void vfunc58(igNode* node)` (five `FP6igNode` renames done:
  igTraversal, igCommonTraversal, igCompileTraversal, igFrustCullTraversal, igIntersectTraversal).
- `vfunc58__18igCompileTraversalFP6igNode`.

## Open targets, in order (guarded near misses: unchanged from alch135)
1. `func_00231A20` (guarded, 9 diffs, registers only): `last` must share s0 with `arg`
   and `found`. Next: allocator dump with `reread2/t.sh`, or one variable for last/found.
2. `func_0022AA20` (not started): see alch135's notes in the log; find a1's type first.
3. `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, then callers.txt by size.
4. `func_00201A90` / `func_00201D50` / `func_00201B60` (attr spilled to 0x5C).
Volume candidates (`build/tools-shared/worker_tools/alch139/lst.py` lists them):
igCommonTraversal vfunc58 (now with the node parameter; calls `func_00201EF0`);
igGeometry vfunc40/68/6C once `D_00473D78` (a meta field whose object has a word at 0x18)
is identified; `vfunc4C__18igTimeTransform1_5Fv` needs igObject slot 0x4C's argument.

## What worked
- A slot signature change: rename every override in config, the INCLUDE_ASM lines, the C
  bodies and the headers, then `configure.py --split` before `try.sh`.
- An append whose value comes from a field: load the value into a local before the
  reread2 pair (`igAttr* attr = s->_lightAttrs; int index = ...getCount(); list = ...;`).
- A field pointer used for a store and then a member call: a local (`igBitMask* mask`).
- `setCount(0, 4)` folds to the target's `cap < 0` test.
- Registry reads: `igRegistry* registry = D_00470908->_registry;` before the flag local.

## Avoid
- Compound shell commands with `&&` plus heredocs/loops or redirects into new files (the
  worktree guard refuses them); write files with the Write tool.
- The 16-byte `lui; jr; lw _Meta__X` functions after igTransientShaderData and the
  128-byte `beqz s1` ones are template/igRef members: skip.
- Setup takes about 2.5 minutes of the clock.

## Half-done
Nothing uncommitted besides gitignored blocks in `build/alch144/`.
