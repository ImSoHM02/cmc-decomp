# alchemy_1DDC30 hand-off (after alch346)
Scripts: `build/alch346/` (apply.py, guard.py, mkov.py, log_b.py with R set; twinfind.py takes
decimal bounds, so call it with `0x1DDC30 0x23DC20`-style ints or edit it). Copy them, then set
R with the Edit tool.

Done in alch346 (all exact on the first build, bare)
- func_00200A30 (580 bytes): igAttrStackManager reset; D_00473BF8 retyped `igObjectList*`.
- igPlanarShadowShader::vfunc24 (580 bytes): nine `if (D) igObjectRef::release(D);`, no clears.
- igPlanarShadowShader::vfunc74 (600 bytes): three list clears, two `ref = NULL`.
- func_0020DC60 (640 bytes): igCompiledGraph, four list clears and one `_count = 0`.
- `build/alch346/mkclr.py OUT NAME SIG FIELD...` writes such list-clear bodies (`-F` for a
  bare `F->_count = 0;`). Every clear-only function tried so far matched on the first build.
- Shape that keeps matching: an object-list clear as its own block with
  `igObjectList* list = owner->_ref;` (implicit igRef conversion, no casts).

Left
- func_00202500 (igBillboard matrix, 139 diff after 3 tries; log only, no row): parameter
  s-registers in reverse (target viewInverse s3, billboard s2, out s1, modelView s0) and the
  vector sums go through `addiu v1, sp, off` temporaries where the target loads six floats,
  adds, then stores. Next: an mwdump of the parameter numbering, or an inline igVec3f
  add/scale member that computes into temporaries before storing.

Open targets, in order
1. cands_range 100-256 from vfunc8C__7igActorFP17igCommonTraversal, func_00233B80,
   func_00200E80, func_00207370 (smallest first; check rows first). func_002196D0 and
   igIniShaderFactory::vfunc64 are nulldef-survey functions (lane nulldef3): skip.
2. vfunc60__19igVertexArrayHelperFv (needs slot typing; two arguments).
3. func_001FF030, igEnvironmentMapShader2 vfuncC4/C8/A8/B8.
4. func_00209BA0 (29 diff, s-registers; row), colouring dumps as alch344's list.

Skip: as alch344's list and every row.
Rows to read: func_00232410, func_002082C0, func_002018D0, func_00209BA0.
Renames for a batch: vfunc60__19igVertexArrayHelperFv takes (a1, a2) arguments.
