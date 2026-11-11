# alchemy_1DDC30 hand-off (after alch370)
Scripts: `build/alch370/` (apply.py, guard.py with R set to alch370's worktree; mk.py SRC DST OLD NEW
copies a blocks file with one replacement, `~` for a newline). A blocks file must not start with
an inline `X::Y(` definition: try.sh takes the block's first `X::Y(` line as its function.

alch370 (three exact, bare; one guarded draft improved)
- igCommonTraversal vfunc68 (788 bytes): `igRef::instantiateAs<U>(pool)` (new member template in
  igObject.h, rename32) and an inline `setVisualContext` setter on both visual-context managers.
- func_002363E0 (936 bytes), func_0021F110 (948 bytes): first build, plain C.
- func_00215A90: `isNotOfType`/`isNotSubclassOf` now defined in the unit after the `func_0015DE80`
  declaration; both meta tests match. Guarded at 67 diff, one instruction long in the
  `factory->_data->_dataPumps = info` store.

Lever found: when the target keeps an object in an s-register and addresses a counted field as
off(sN) across the release call, while ours keeps `obj + off` (the field's address as igRef's
`this`), an inline `set<Field>` setter on the object's class gives the target's form (vfunc68).

Open targets, in order
1. func_00215A90: one try with `factory->_data->setDataPumps(info)` (inline setter on igShaderData,
   see its row). Likely exact.
2. func_00231CC0 (igVertexArrayHelper vfunc84; asm label already mangled, INCLUDE_ASM says
   func_00231CC0: see proposed-names), func_0020E680 (igBlendListRecord / igBlendMatrixPaletteAttr
   builder, 269 lines), func_0020AD20, then the rest of
   `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20 100 500`.
3. func_0020A490, igAnimationDatabase vfunc58 (rows), func_00201120, igSkeleton vfunc54,
   igShaderProcessor vfunc60, igActor vfunc8C (rows).

Skip (not C-ready): igVertexArrayHelper vfunc90 and vfunc68 (their `Fv` symbols take arguments:
proposed-names, alch370), vfunc54/5C/60/6C, func_00207370, func_0022A750, func_00212EC0,
func_00202500, func_0022D270, igTransformSequence1_5 vfunc8C, func_002006C0 (slot 0x74), plus
the brief's colouring/FP rows.

Rows to read: func_00215A90, func_0020A490, vfunc58__19igAnimationDatabaseFPCc.
