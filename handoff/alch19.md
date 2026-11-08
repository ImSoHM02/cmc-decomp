# alch19 chain hand-off (alchemy_1911B0)

Done: alch156 5 (static meta tables `func_001ADD20`, `func_001ADDC0`, `func_001ADE10`, `func_001ADE40`, `func_001ADE70` exact and linked: table stores first, `initialized = 1;` last; igParticleArray slot 0x54 returns `int`, both vfunc54 bodies guarded at 8 and 11 diffs, rows; sig10's small take-over candidates `func_0019E840`, `vfunc94`/`vfunc9C__11igPsx2ImageFv`, `vfuncE0__16igVertexArray1_1Fv` all need signatures first; read "## alch156"), sig10 1 (`igVertexArray2Helper::vfunc60(unsigned int)` retyped, exact and linked; `vfunc74__15igVisualContextFv` dumped, colouring in its row, still open; read "## sig10"; take-over candidates in this unit: `build/igref3/scan.py alchemy_1911B0`, e.g. `func_0019E840`, `vfunc94`/`vfunc9C__11igPsx2ImageFv`, `vfuncE0__16igVertexArray1_1Fv`), sig9 2 (igDisableExt 0x70 `(int which)` / 0x74 `(int which, bool value)` retyped; `igPsx2DisableExt::vfunc70`/`vfunc74` exact and linked; read "## sig9"), sig8 0 (vfunc84 base guarded at 6 diffs; read "## sig8"), alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8, alch124 4, alch127 6, alch129 7, alch132 7, alch134 0, alch137 0, alch140 3, alch142 2, alch146 8, alch149 4, sig6 1 (`igPsx2VertexArray1_1::vfunc4C`; read "## sig6"), sig3 5 exact and linked (`igPsx2VisualContext::vfunc8C`, `igPsx2PointSpriteExt::vfunc78`/`vfunc84`, `func_001A3980`, and `igTimeTransform1_5::vfunc4C` in alchemy_1DDC30). Read `docs/matching-log.md` "## sig3", "## alch149".

## Open targets, in order
1. Static tables: `func_001ADB10` (look first; same pattern). Then signature work for sig10's take-over candidates (alch156 log: igFile 0x5C `(name, mode)`/0x60 close with 1169E0 overrides; igPsx2Image 0x94 `(const char*)`, 0x9C `(igFile*)`; igVertexArray1_1 0xE0 = slot 0x58's arguments). Typed candidates left in sig10 `s1.txt`: `func_001C3E40` (256 words), `vfunc208__19igPsx2VisualContextFiP7igImagei`, `vfunc90__7igImageFP7igImageb`; `func_0010F4F0` in 1027D0. The particle vfunc54 pair (rows; v0/v1 pointer-vs-field colouring).
2. `func_001B8370` (2 diff, delay-slot fill from the join; row).
3. `func_001C8800` (guarded, 7 diffs, frame only): read `vfunc60__18igPsx2VertexStreamFv`'s stack temporaries first.
4. Slot 0x4C: sig6 did igPsx2VertexArray1_1's and igTransformSequence1_5's. Left: `vfunc4C__16igVertexArray1_1FP12igMetaObject` (136 words, ignores `meta`, needs `func_001A75C0` typed) and `vfunc4C__17igGeometryAttr1_5FP12igMetaObject` (1027D0; needs the retypes in "## sig6").
5. igPointSpriteExt base (sig8): slot 0x84 and `igVertexArray::vfunc58` now return `int` (byte sizes; t0 was already the fourth argument, `access`, no rename needed). `vfunc84__16igPointSpriteExtFP13igVertexArrayPUiii` is NON_MATCHING in the source, 6 diffs (the `units` multiply registers; row). `vfunc78__16igPointSpriteExtFUsUs` (big, sprite corners) not tried.
5b. Placeholder scan (sig9 regenerated it in its worktree, `build/sig9/argscan.txt`, 107 left; skip `igPsx2VisualContext::vfunc64` and other "vtab2" slots, which belong to a second base, and `igGeometry::vfunc94`, whose a1/a2 are set by the code): `python build/sig9/argscan.py alchemy_1911B0 alchemy_1DDC30` lists the `vfunc*Fv` whose asm reads a1-a3 before the first call (110; struct returns such as `igPsx2VisualContext::vfunc10C` are false positives: a0 is the result). Retype small ones from evidence, base and every override (skip slots with overrides in 1169E0).
6. `vfunc60__18igPsx2VertexStreamFv`, `vfunc20__19igPsx2VisualContextFi`, `vfunc54`/`vfuncEC__20igVertexArray2HelperFv`; `vfunc318` (row).
7. By size: `build/alch149/targets.txt` style list (`t/targets.py 600` from worker_tools/alch108, `show.py` with your targets path).

## What worked / avoid
- Slot retype: pairs file + `build/sig3/rn.py PAIRS` (config + INCLUDE_ASM/definition names), edit headers and C definition lines, then `configure.py --split` AFTER the source edits, then gates (fresh build). Check `grep -rn "vfuncNN()" src` for local class declarations and callers first.
- Switch with a jump table longer than the written cases: the extra entries pointing at the post-switch `return 0` come from `case N: break;` labels (ruling pending).
- Function-local static tables: stores first, guard byte last (alch156). `x > 1` gives `slti at` where `x >= 2` gives `slti v0` (alch156).
- `if (Base::_Meta == meta)` gives `bne v1,a1`; `meta == Base::_Meta` swaps the operands.
- A tail call returning a callee's `int` (`j func`): the function returns `int`; `bool` adds `sltu` and a frame.
- igRef assignment from a virtual call (`_vertexArray = _context->vfuncEC();`) and from a parameter is exact through `igRef::operator=`.
- Register order of pointer/table locals follows declaration and assignment order; `or` operand order follows locals.

## Skip
- As before: `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, `vfuncF8`, `vfunc174`, `func_001A2F10`, `vfunc12C`, `func_001C8C30`.
- `instantiateVtable` with `igRef` members (hard-functions twins1 rows); `func_00194E30`; `func_001A75C0` (not a bitfield).

## Tools
- `tools/lane/try.sh UNIT BLOCKS [--keep]`, then gates, then `tools/unguard_loop.sh UNIT build/LANE/report.json`. Write files with the Write tool and run one plain command per git call.
