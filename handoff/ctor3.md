# ctor3 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor3" and "## ctor1"; `handoff/ctor1.md` for the recipe.

## Done (GATES: build OK, 4/4 passed, 0 WARN/HIT, 20 better, 0 worse; 7711 -> 7731)
- igCompiledGraph (0x1F0BA0): 12 members `igRef<T>`, ivt in C, copies 0x1F0D20-0x1F0ED0 linked;
  `0x1E19C0` named `__ct__32igRef<23igNonRefCountedAttrList>Fv`, `0x1262B0` `__ct__17igRef<9igIntList>Fv`.
- igPsx2EnvironmentMapShader (0x1FBBF0): 3 members `igRef<T>`, ivt in C, base destructor copy
  `0x1FBCC0` (`__dt__23igEnvironmentMapShader2Fv`), copies to 0x1FC1D0 and the base constructor
  `0x1FC1E0` linked. Lever: the twins1 out-of-line `igEnvironmentMapShader2()` declaration had to
  go. With a user-declared base constructor the derived constructor stays small and MWCC inlines
  the three `igRef` constructors; with the implicit one it calls all four out of line.

## Next targets, in order
1. igMorphInstance (`instantiateVtable__15igMorphInstanceFv`): trial in `build/ctor3/morph_trial.diff`
   (`git apply`; spec `build/ctor3/mi.txt`): 9 members `igRef<T>`, ivt in C, INCLUDE_ASM
   `func_001EA2C0`..`func_001EA3A0` dropped, `0x1EA3A0` named `__ct__10igGeometryFv` (implicit
   igGeometry constructor), `0x1E95B0` named `__dt__10igGeometryFv` (earlier base destructor copy).
   Not built: after naming 0x1E95B0 the split no longer writes `func_001E95B0.s`, so cc.py stops
   on its INCLUDE_ASM line. Next: rename that line to `__dt__10igGeometryFv` (as ctor1 did for
   `__ct__7igVec4fFv`) and check the asm file name the split writes, then full build.
2. igSorter (0x1E1380): 15 copies. Header needs the 0x2C-0x7C members spelt out; the member list
   with types (from arkRegisterFields via `fields.py igSorter`) is in
   `build/ctor3/sorter_members.txt`. `_cachedPackage` (0x7C) is not constructed: raw.
   igSorter has many exact C users (func_002280E0, func_00229AA0, ...): full build, watch shifts.
3. igCompileTraversal (0x1F1A30): base is igCommonTraversal (lane ctor2), wait for it.
4. igDriverDatabase, igMediaFile (alchemy_1169E0), 1-2 copies each.

## Watch
- A class whose base has a user-declared constructor (twins1 `hand` lines) inlines the member
  `igRef` constructors; check the base header first.
- An unlinked copy shifts the image: the link fails with "small-data section exceeds 64KB".

## Scripts (build/ctor3/; the orchestrator copies them to worker_tools/ctor3/)
`fb.sh` full build, `obj.sh` 1DDC30 object only, `ofn.sh SYM` object disassembly (calls),
`osyms.sh PAT`, `showasm.sh UNIT NAME [full]`, `fields.py CLASS`, plus ctor1's `syms.py`,
`inc.py`, `hdr2.py` (marks `hand: ctor3`).
