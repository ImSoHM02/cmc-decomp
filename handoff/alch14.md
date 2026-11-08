# alch14 chain hand-off (alchemy_1DDC30), after sig12

Read the log's "## sig12", "## sig10", "## alch155"; rows for `vfunc8C__16igHashedUserInfo...`,
`vfunc94__16igHashedUserInfo...` (sig12), `createBinding__11igAnimation...`, `vfunc24__18igAttrStackManagerFv`,
`func_00231A20`.

## Done (sig12)
- Retyped (all overrides renamed, build byte-identical, vtfix 456 same): igEnvironmentMapShader2/igPsx2EnvironmentMapShader
  0xAC `(igTraversal*)`, igVertexArrayHelper 0x74 `(igGeometryAttr*)` and 0x78 `(igGeometry*)`, igUserInfo/igHashedUserInfo
  0x8C `igProperty* (igPropertyKey*)`, 0x90 `igResult (igPropertyKey*)`, 0x94 `igResult (igProperty*)`; igShaderData 0x54 `(int count)`.
- Exact: `vfunc78__19igVertexArrayHelperFP10igGeometry`, `vfunc90__16igHashedUserInfoFP13igPropertyKey` (uses the provisional
  `igTObjectList<T>::sortedFind`, awaiting a ruling). Guarded near misses: igHashedUserInfo 0x8C (3), 0x94 (35).

## Open targets, in order
1. igHashedUserInfo 0x8C (3 diffs, one store's schedule) and 0x94 (registers): rows.
2. Write `vfunc54__12igShaderDataFi` (resizes
   0x08/0x0C/0x14 with `func_00161BB0`, then releases and clears child-list slots old count..count with a bounds test). Retype candidates left (`sig5/scan.py`):
   igTransformSequence1_5 0x90/0xEC, igTransformSequence 0x80/0x84, igSimpleShader 0x90, igNode 0x78 (many overrides: check
   1169E0/1911B0 lanes first), igIniShaderFactory 0x58, igCompileTraversal/igCommonTraversal 0x54/0x68.
   Avoid igInfo 0x54 (igShaderInfo override): igInfo has overrides in 1027D0 (igTextureInfo) and other units.
   False positive: `vfunc94__10igGeometryFv` (a1/a2 are loop-invariant constants 3/4; really no arguments).
3. `vfuncAC__26igPsx2EnvironmentMapShaderFP11igTraversal`: body has a guarded function-local static igVec4f
   (`D_0043AB00`, guard `D_0046EA84`): own data, so NON_MATCHING only.
4. `vfunc74__19igVertexArrayHelperFP14igGeometryAttr` (108 instructions, now typed).
5. From alch155: `func_00231A20` (9, registers), `createBinding` (12), `vfunc24__18igAttrStackManagerFv`/`vfunc80__6igNodeFP6igNode`
   (a `find(T* const&)` spelling), `func_0022AA20`, `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, `func_00201A90`/`D50`/`B60`.

## What worked
- A by-value inline parameter explains a value stored to the stack just before a call that takes its address (not at entry):
  `sortedFind(T* item, ...) { return func_0013AAA0(this, &item, (void*)compare); }` (vfunc90 exact; 41 -> 3 diffs on 0x8C).
- An `if (index >= 0) { ...; return ok; } return fail;` order where the target branches with `bltz` to the failure.

Avoid: `git` or heredocs inside compound shell commands (the guard refuses them); vtfix.py must sit in `build/<lane>/`
(its ROOT is three levels up) with its `sig9` paths changed to the lane. Half-done: nothing uncommitted.
Scripts: `build/sig12/` (rn.py, vtfix.py, pairs p1/p2, blocks b1/b4).
