# rename43 hand-off

Base 712353ee. Slot batch applied in one split, full build byte-identical. Log: docs/matching-log.md `## rename43`.

Applied (symbol_addrs, headers marked `hand: rename43`):
- igMemoryPool event slots 0xFC-0x134: `const char* x2C, x38, x40` (`...UiPCcPCcPCcii`); no overrides.
- igEventRecord constructors `__ct__13igEventRecordFiPviiPCcPCcPCcPCcPCci`,
  `__ct__13igEventRecordFiiPCcPCcPCcPCcPCcPCci`; fields `_x1C`, `_x2C`, `_x34`, `_x38`, `_x40` `const char*`;
  `func_00158F90`'s x1C `const char*`.
- igVertexArrayHelper 0x8C `(igGeometryAttr*, igRef<igGeometryAttr>*)`, INCLUDE_ASM on `func_00230700`.

Dropped: `func_0020D810`/`func_0020D820` as igVec3f `operator[]` (igVec3f already has the inline pair;
the const one returns `const float&`, 0x20D820 returns by value). Needs an orchestrator call on how the
out-of-line copies come about before anyone renames them.

Open targets, in order:
1. igVertexArrayHelper `vfunc8C` (guarded, 397 vs 397, head branch shape only): row; block
   `build/rename43/v8c.txt` (flat early returns). Nesting the body fixes the head but loses 6 instructions.
2. igEventTracker `vfunc90` (INCLUDE_ASM; 1173 vs 1175 with the string fields, equiv WARN): row; block
   `build/rename43/v90.txt` (made by `v90mk.py` from the alch426 commit 938e527c).
3. igVertexArrayHelper `vfunc94`, `vfuncAC` (not started; m2c drafts
   `build/tools-shared/m2c/alchemy/alchemy_225B90/func_00232730.c`, `func_00233E00.c`).
4. igEventTracker `vfunc60` (guarded, casts dropped, equiv OK, 1092 of 1093).

Notes: slot.py's ASMROOT is the repo root (`py -3 build/rename43/slot.py . 100`); the harness refused
the offset argument `FC` (reads as the `fc` command), so use another slot of the family for the check.
`firstop.py` is broken (the .chk separator is ` | `); use `grep -n '^!!' build/try/UNIT.chk`.
Rows to read: igVertexArrayHelper `vfunc8C`, igEventTracker `vfunc90`, `vfunc60`.
