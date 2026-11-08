# alch14 chain hand-off (alchemy_1DDC30), after alch161

Read the log's "## alch161", "## alch159", "## sig12"; rows for `vfunc74__19igVertexArrayHelper...`,
`vfunc54__12igShaderDataFi`, `findBinding__11igAnimation...`, `vfunc94__16igHashedUserInfo...`,
`createBinding__11igAnimation...`, `vfunc24__18igAttrStackManagerFv`, `func_00231A20`.

## Done (alch161)
- Typed igVertexArrayHelper 0x80 `bool (unsigned int* format, unsigned int* other)`, 0x84 `void (igVertexArray*,
  igRef<igVertexArray>*, igRef<igIndexArray>*)` (template mangled name: its asm and INCLUDE_ASM stay `func_00231CC0`),
  0x88 `void (igGeometry*)`. vfunc80 and vfunc88 exact and linked.
- Ruled setter trial for igShaderData 0x54: 30, not kept. vfunc74 `if (!source) return; if (indices)`: 92, unchanged.

## Open targets, in order
1. igVertexArrayHelper placeholders left: 0x5C (0x230430), 0x60 (0x2301E0), 0x68 (0x22FB20), 0x70 (0x22F5F0),
   0x7C (0x2320A0), 0x8C, 0x90, 0x94, 0x98, 0x9C, 0xA0, 0xAC. Type from bodies (`build/alch161/sh.sh UNIT NAME`), then
   bodies; vfunc84 (0x3C0, igIntLists + `func_00231A20`) is now typed and unwritten.
2. igVertexArrayHelper 0x74 and igShaderData 0x54: rows (next steps there). igHashedUserInfo 0x94 (35, registers): row.
3. Bare 100-300-byte candidates (`build/alch159/own.py`, `owners.tsv`): `findBinding__11igAnimation...` (row),
   `vfunc68__10igGeometryFib`, `vfunc64__10igGeometryFPC11igMatrix44f` (208), `vfunc58__17igCommonTraversalFP6igNode` (240).
4. `vfuncAC__26igPsx2EnvironmentMapShaderFP11igTraversal`: guarded function-local static, NON_MATCHING only.
5. Retype candidates left (`sig5/scan.py`): igTransformSequence1_5 0x90/0xEC, igTransformSequence 0x80/0x84,
   igSimpleShader 0x90, igNode 0x78, igIniShaderFactory 0x58, igCompileTraversal/igCommonTraversal 0x54/0x68.
   Avoid igInfo 0x54. False positive: `vfunc94__10igGeometryFv`.
6. From alch155: `func_00231A20` (9), `createBinding` (12), `vfunc24__18igAttrStackManagerFv`/`vfunc80__6igNodeFP6igNode`,
   `func_0022AA20`, `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, `func_00201A90`/`D50`/`B60`.

## What worked
- A pointer local for a counted member the target keeps in a register across igRef local set-up (vfunc88's `source`).
- Comparisons written in the order the target computes the operands (`slt at, other, format`: `format > other`).
- A named call result before a call that also passes an igRef local; a `list` local for a call only.
- Mangled names with `<...>` go in `symbol_addrs.txt`, but the asm file and INCLUDE_ASM use `func_ADDR`.

Avoid: `git` or `python` inside compound shell commands and heredocs that run Python (the guard refuses them);
write files with Write/Edit and run scripts by file name. Half-done: nothing uncommitted.
Scripts: `build/alch161/` (rn.py, sh.sh, docs.py, blocks b1-b3).
