# ctor11 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor11" (survey table of the open weak copies).

## Done (full builds byte-identical; gates in the log section)
- 56 named weak copies right after a C caller linked from C by dropping their `INCLUDE_ASM` lines
  (52 below plus igTextureCubeAttr 2 and igIGBFile 2; 59 open copies left)
  (49 `igRef<T>` destructor copies after C `instantiateVtable` bodies in 1169E0/1911B0/1DDC30,
  igPsx2ParticleArray's igVec2f/3f/4f copy constructors). One commit per class. No score change
  (the objdiff base already had them).
- 0x109260: ctor10's direct-return probe adds no small data to the 1027D0 object; it shrinks that
  arkRegister 0xE0 -> 0x90 and the link shift causes the GPREL16 overflows. Not a lever for the copy.

## Open, in order of yield
1. Done here: igTextureCubeAttr's `0x105460`/`0x1054E0` and igIGBFile's `0x1263A0`/`0x126420`
   stubs dropped (game_317E20's `func_` names still resolve). Rerun `survey.py` after any C ivt
   lands: a named copy right after it usually links by dropping its stub (full build).
2. Class constructors with no C body (twins1 declarations): `__ct__11igMetaFieldFP12igMetaObjecti`,
   `__ct__12igMetaObjectFP12igMetaObjecti`, `__ct__20__internalObjectListFP12igMetaObjecti` (1169E0),
   `__ct__15igVisualContextFv` (1911B0; calls func_001D9A20 twice and `__construct_array`, then
   `func_00199AD0` is its `igRef<igVertexArray2>()` copy). Body lane.
3. igObject's two constructors (0x15ED10, 0x15ED70): callers asm.
4. 36 end-of-class copies (refcopy1's end-of-original-file case) and 20 after asm or template
   owners: research lane, not cheap.

## Avoid
- Don't rewrite arkRegister as a direct return: it is 0x50 bytes shorter than the original.
- "kept mwccgap's code" for 1169E0, 1911B0, 1027D0 is the base state, not a regression.

## Scripts (build/ctor11/, gitignored; copy to worker_tools/ctor11 at the merge)
`survey.py [OUT]` (run from the worktree root), `drop.py UNIT STEM...`, `batch.py`, `batch2.py`,
`fb.sh`, `sd.sh TAG`, `sdcmp.py A.h B.h`.
