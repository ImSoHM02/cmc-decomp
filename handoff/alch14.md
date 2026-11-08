# alch14 chain hand-off (alchemy_1DDC30), after alch163

Read the log's "## alch163", "## alch161", "## alch159"; rows for `vfunc74__19igVertexArrayHelper...`,
`vfunc54__12igShaderDataFi`, `findBinding__11igAnimation...`, `vfunc94__16igHashedUserInfo...`,
`createBinding__11igAnimation...`, `vfunc24__18igAttrStackManagerFv`, `func_00231A20`.

## Done (alch163)
- Typed igVertexArrayHelper 0xA0 `void (igGeometry*)` (provisional, body only); vfuncA0 exact and linked.
- findBinding `(entry->_reflectTrack != NULL) == false`: 24, not kept (row has the next step).

## Open targets, in order
1. igVertexArrayHelper placeholders left: 0x5C (0x230430), 0x60 (0x2301E0), 0x68 (0x22FB20), 0x70 (0x22F5F0),
   0x7C (0x2320A0), 0x8C, 0x90, 0x94, 0x98, 0x9C, 0xAC. 0x5C/0x60 are `(igGeometryAttr* attr, LIST* removed)`
   (handbook line): decide igIntList vs igUnsignedIntList (find a caller, or the list's use elsewhere) before
   renaming. 0x68 reads a1-a3 (a3 stored to the stack), 0x70 a1 only (an object with a vtable: slot call first),
   0x7C a1-a3 (format words, `& 0xF0000` count compares). `build/alch163/args.sh 68 70 7C` prints the arg lines.
   vfunc84 (0x3C0, igIntLists + `func_00231A20`) is typed and unwritten.
2. igVertexArrayHelper 0x74 and igShaderData 0x54: rows. igHashedUserInfo 0x94 (35, registers): row, not tried.
3. Bare 100-300-byte candidates (`build/alch159/own.py`, `owners.tsv`): `findBinding` (row: count in the loop test next),
   `vfunc68__10igGeometryFib`, `vfunc64__10igGeometryFPC11igMatrix44f` (208), `vfunc58__17igCommonTraversalFP6igNode` (240).
4. `vfuncAC__26igPsx2EnvironmentMapShaderFP11igTraversal`: guarded function-local static, NON_MATCHING only.
5. Retype candidates left (`sig5/scan.py`): igTransformSequence1_5 0x90/0xEC, igTransformSequence 0x80/0x84,
   igSimpleShader 0x90, igNode 0x78, igIniShaderFactory 0x58, igCompileTraversal/igCommonTraversal 0x54/0x68.
   Avoid igInfo 0x54. False positive: `vfunc94__10igGeometryFv`.
6. From alch155: `func_00231A20` (9), `createBinding` (12), `vfunc24__18igAttrStackManagerFv`/`vfunc80__6igNodeFP6igNode`,
   `func_0022AA20`, `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, `func_00201A90`/`D50`/`B60`.

## What worked
- vfunc88's loop shape carries over to the other per-attribute slots (vfuncA0 first try; the count re-read in the
  test when the target reloads `geometry->_attributes` each pass, a list local when it keeps it).
- A pointer local for a counted member the target keeps in a register across igRef local set-up (vfunc88's `source`).
- Comparisons written in the order the target computes the operands (`slt at, other, format`: `format > other`).
- Mangled names with `<...>` go in `symbol_addrs.txt`, but the asm file and INCLUDE_ASM use `func_ADDR`.

Avoid: `git`, `bash` or `python` inside compound shell commands, loops, `for`/`$(...)` or heredocs (the guard
refuses them); put loops in a script file and run it by name. Copy shared scripts into `build/<lane>/` first.
Half-done: nothing uncommitted. Scripts: `build/alch163/` (sh.sh, args.sh, rn.py, blocks b1, b2).
