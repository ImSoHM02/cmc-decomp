# alch11 chain hand-off (alchemy_1169E0), last lane sig13

Done so far: `docs/matching-log.md` "## sig13", "## sig11", "## alch154", "## strpool1", "## sig7", "## sig5", "## sig2", "## sig1", "## alch143".."## alch131". Nothing guarded waits.

## What worked
- Slot retypes: headers (tag `hand: <lane>`), `python build/sig13/rn.py PAIRS` (it asserts the old name is in config: for an
  auto-named `func_` add the config line by hand and rename the `INCLUDE_ASM` with sed), `configure.py --split`, gates, vtfix diag 456/456.
- sig13: a `bool`/`igResult` local set in each branch with one common `?:` return (the target's shared tail); `igResult() {}` now exists.
- Take-over: `igRef<T> r(T::instantiateFromPool(pool), igTakeOver);`; a raw pointer local read after a call when the target loads it once.

## Open targets, in order
1. Rulings pending (sig13): `igResult() {}`; `func_00164300`'s raw `repo` local next to an igRef store.
2. `func_00145DC0` (row): `new igStringRef` via class operators gives 7 diffs (regs only) but `delete` breaks `func_00146060`;
   next a reread2 register dump of the `new` form. Without a match of both, no class operators.
3. `vfunc9C__10igPsx2FileFPCc` (`func_00188020` returns an igStringRef by value; `_completeFilename = r; return` its string).
4. `__ct__11igMetaFieldFP12igMetaObjecti` (stays asm, dead store refused). 5. igString C4: 15 diffs (row).
6. `vfuncC0__14igRefMetaFieldFPvPvP11igDirectoryb`: 90 diffs (row).
7. Row (hard-functions line 16): `func_0015C780`, `vfuncBC__17igStringMetaFieldFP8igObject`, `vfuncBC__19igCompoundMetaFieldFP8igObject`.
8. Placeholder scan (`build/sig13/scan.py asm/nonmatchings/alchemy/alchemy_1169E0`): Media/Psx2 0x54 bodies, igMemoryPool 0xF8,
   0xFC-0x134, igFile 0x68-0x98. igProgramFile/igElfFile `vfunc5C` are igObject-derived (no args, igResult by hidden pointer).
9. `vfunc6C__14igEventTrackerFiPi`, `vfuncBC__14igEventTrackerFii`, `init__17igArenaMemoryPoolFPvUlb`.
10. `vfunc78__15igLocationTableFv` (76), `vfunc78__13igSymbolTableFv`, `func_0013ED10`, `vfunc74__16igCallStackTableFi`.
11. igMediaFile/igPsx2File 0x70/0x74 bodies (`FPCce`, big varargs bodies).
12. Remaining `func_0013A480` callers (grow.py, 21).
13. Leftovers: `func_0013B940`, `func_0015C740`, `func_0013AE30`, `vfunc5C__16igCallStackTableFi`.
14. Rows: `vfunc58__19igPsx2ThreadManagerFP8igThread`, `func_0013A500`/`func_0013A800`.
- For 1911B0 lanes (not this chain): `vfunc94__11igPsx2ImageFv` should be `(const char* name)`, `vfunc9C__11igPsx2ImageFv` `(igFile* file)`.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C` (incl. igEventTracker's), `func_00189B90`, `func_0017F750`.
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies, primitive 0xDC/0xE0,
  `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows), `getMeta` bodies, `func_0018C8E0`.

## Avoid
- try.sh does not compile a block for a function that already has a body (matching or NON_MATCHING): edit the source and use
  `tools/lane/try.py score UNIT BLOCKS -v --syms F` after building.
- The harness refuses heredocs and `&&`/`;` chains mixing git with other commands: write files with the Write tool, one git command per call.
- Never run gates or try.sh while another run is going. Never type `python -`.
