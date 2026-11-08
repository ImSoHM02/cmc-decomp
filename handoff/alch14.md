# alch14 chain hand-off (alchemy_1DDC30), after alch159

Read the log's "## alch159", "## sig12", "## alch155"; rows for `vfunc74__19igVertexArrayHelper...`,
`vfunc54__12igShaderDataFi`, `findBinding__11igAnimation...`, `vfunc94__16igHashedUserInfo...`,
`createBinding__11igAnimation...`, `vfunc24__18igAttrStackManagerFv`, `func_00231A20`.

## Done (alch159)
- Exact and linked: `vfunc8C__16igHashedUserInfoFP13igPropertyKey` (a `list` local for the `sortedFind` call, as vfunc90),
  `vfunc6C__10igSkeletonFiPi` (subscript `[*iterator]`, then `(*iterator)++;` as its own statement).
- Guarded: igVertexArrayHelper 0x74 (only the second null test's branch shape: `bnez` + `b` to epilogue+4),
  igShaderData 0x54 (30, loop entry block after the body; bounds test with an unfilled `bltz` slot).

## Open targets, in order
1. igVertexArrayHelper 0x74 and igShaderData 0x54: rows (next steps there). igHashedUserInfo 0x94 (35, registers): row.
2. Bare 100-300-byte candidates (`build/alch159/own.py`, `owners.tsv`): `findBinding__11igAnimation...` (row),
   `vfunc68__10igGeometryFib` (flags then a dynamic meta field `D_00473D78`'s object, its 0x18 set 2/1/0 from flag bits
   8/4: needs a type for that object), `vfunc64__10igGeometryFPC11igMatrix44f` (208), `vfunc58__17igCommonTraversalFP6igNode` (240).
3. `vfuncAC__26igPsx2EnvironmentMapShaderFP11igTraversal`: guarded function-local static igVec4f (`D_0043AB00`, guard
   `D_0046EA84`): own data, so NON_MATCHING only.
4. Retype candidates left (`sig5/scan.py`): igTransformSequence1_5 0x90/0xEC, igTransformSequence 0x80/0x84,
   igSimpleShader 0x90, igNode 0x78 (check other lanes first), igIniShaderFactory 0x58, igCompileTraversal/igCommonTraversal
   0x54/0x68. Avoid igInfo 0x54. False positive: `vfunc94__10igGeometryFv`.
5. From alch155: `func_00231A20` (9, registers), `createBinding` (12), `vfunc24__18igAttrStackManagerFv`/`vfunc80__6igNodeFP6igNode`
   (a `find(T* const&)` spelling), `func_0022AA20`, `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, `func_00201A90`/`D50`/`B60`.

## What worked
- A named call result before a call that also passes an igRef local (`unsigned int index = indices->vfunc80(i);`):
  the igRef's pointer is then read after the call, as the target does.
- A `list` local for the call only, field re-read for the element (vfunc8C, vfunc90).
- By-value inline parameter for a value stored just before a call that takes its address (`sortedFind`).

Avoid: heredocs, `sed -i` with `r`, and `git` inside compound shell commands (the guard refuses them); write files with
the Write tool. Half-done: nothing uncommitted. Scripts: `build/alch159/` (sh.sh, own.py, blocks b1-b4).
