# alch11 chain hand-off (alchemy_1169E0), last lane sig11

Done so far: `docs/matching-log.md` "## sig11", "## alch154", "## strpool1", "## sig7", "## sig5", "## sig2", "## sig1", "## alch143".."## alch131". Nothing guarded waits.

## What worked
- Slot retypes (sig11: igFile 0x9C, igMetaField 0x78): headers (tag `hand: <lane>`), `python build/sig11/rn.py PAIRS` from the worktree root,
  `build/tools-shared/venv/Scripts/python.exe configure.py --split`, gates (0 worse) before the bodies.
- String pool: `obj->_field = name;` setters, `= (const char*)NULL` clears; `igStringRef(location)` explicitly is worse.
- Take-over: `field = igRef<T>(T::instantiateFromPool(pool), igTakeOver);` on an `igRef<T>` member (sig11 made `igIGBFile::_file` one).
- A block calling a function declared later in the file needs its own declaration in the block (`func_0015C490`).

## Open targets, in order
1. `func_00164300` (row, 2 tries; next: raw pointer read of the igRef after naming, or `func_0015EC00` as a member).
2. Task left by sig11: class `operator new`/`delete` on the `D_00470958` holder via `func_0014F420`/`func_0014F610`, accepted only if
   both `func_00145DC0` and `func_00146060` then match with `new`/`delete` (rows: `func_00145DC0`).
3. `vfunc9C__10igPsx2FileFPCc` (`func_00188020` returns an igStringRef by value; `_completeFilename = r; return` its string).
   igMetaField 0x78 overrides now typed: igCompound, igMemoryRef, igObjectRefArray, igObjectRef, igString bodies.
4. `__ct__11igMetaFieldFP12igMetaObjecti` (exact only with a repeated store; `build/alch154/b6.txt`; stays asm).
5. igString C4: 15 diffs (row; `build/strpool1/b4.txt`).
6. `vfuncC0__14igRefMetaFieldFPvPvP11igDirectoryb`: 90 diffs (row). Flags gp-relative.
7. Row (hard-functions line 16): `func_0015C780`, `vfuncBC__17igStringMetaFieldFP8igObject`, `vfuncBC__19igCompoundMetaFieldFP8igObject`.
8. Placeholder scan: `python build/tools-shared/worker_tools/sig5/scan.py asm/nonmatchings/alchemy/alchemy_1169E0`.
   Next: igFile 0x5C (return type undecided: Media/Psx2 `this` or NULL, igMemoryFile 0/1; decide from callers), Media/Psx2 0x54 bodies,
   igMemoryPool 0xF8, 0xFC-0x134, igFile 0x68-0x98.
9. `vfunc6C__14igEventTrackerFiPi`, `vfuncBC__14igEventTrackerFii`, `init__17igArenaMemoryPoolFPvUlb`.
10. `vfunc78__15igLocationTableFv` (76), `vfunc78__13igSymbolTableFv`, `func_0013ED10`, `vfunc74__16igCallStackTableFi`.
11. igMediaFile/igPsx2File 0x70/0x74 bodies (`FPCce`, big varargs bodies).
12. Remaining `func_0013A480` callers (grow.py, 21).
13. Leftovers: `func_0013B940`, `func_0015C740`, `func_0013AE30`, `vfunc5C__16igCallStackTableFi`.
14. Rows: `vfunc58__19igPsx2ThreadManagerFP8igThread`, `func_0013A500`/`func_0013A800`.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C` (incl. igEventTracker's), `func_00189B90`, `func_0017F750`.
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies, primitive 0xDC/0xE0,
  `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows), `getMeta` bodies, `func_0018C8E0`.

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body.
- The harness refuses heredocs and `&&`/`;` chains mixing git with other commands, and `sed -i 'Nr file'`: use the Edit tool,
  one plain git command per call. Scripts: `build/sig11/t.sh BLOCKS [--keep]`, `sh.sh NAME...`.
- Never run gates or try.sh while another run is going. Never type `python -`.
