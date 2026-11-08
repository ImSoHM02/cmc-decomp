# alch11 chain hand-off (alchemy_1169E0), last lane strpool1

Done so far: `docs/matching-log.md` "## strpool1", "## sig7", "## sig5", "## sig2", "## sig1", "## alch143".."## alch131". Nothing guarded waits.

## What worked
- String pool: no new inline needed. `igStringRef(const char*)` (null test, intern) and `operator=(const char*)`
  (intern, release old, store) in `igObject.h` are the whole sequence. Setters are `obj->_field = name;`; a slot
  released and cleared is `= (const char*)NULL` (`0x14D190` returns NULL for NULL); a counted copy passed by value is a call to a
  function declared with an `igStringRef` parameter given a `char*` (implicit constructor temporary).
- Meta-field bodies: copy parameters into locals declared in register order; parameters not copied take the
  high registers first, then locals in declaration order (igString D8: `igStringRef* ref = (igStringRef*)value;`).
- Compound loops: hoist `count` and the base `_offset` into locals.
- Slot retypes: headers (tag `hand: <lane>`), `python F:/Projects/DC/decomp/build/tools-shared/worker_tools/sig1/rn.py PAIRS`,
  `configure.py --split` with the venv python, gates.

## Open targets, in order
1. More pool users in 1169E0 (asm with `D_00470A60`, still INCLUDE_ASM): `vfunc28__10igPsx2FileFv`, `vfunc9C__11igMediaFileFv`,
   `func_00145DC0`, `vfunc54__13igProgramFileFv`, `vfunc78__22igStringArrayMetaFieldFv`, `func_0015C3A0`,
   `__ct__11igMetaFieldFP12igMetaObjecti`, `func_00146060`, `func_00146A20`, `func_001321B0`, `func_00164300`, `func_001613B0`.
   List: `grep -l D_00470A60 asm/nonmatchings/alchemy/alchemy_1169E0/*.s` minus non-INCLUDE_ASM. The vfuncDC set is alch57's row.
2. igString C4: 15 diffs (row in hard-functions; `build/strpool1/b4.txt`): only the scan loop's materialised `n == 0` test and one register.
3. `vfuncC0__14igRefMetaFieldFPvPvP11igDirectoryb`: 90 diffs (row). Flags gp-relative. Not tried this lane.
4. Row (hard-functions line 16): `func_0015C780`, `vfuncBC__17igStringMetaFieldFP8igObject`, `vfuncBC__19igCompoundMetaFieldFP8igObject`.
5. Placeholder scan: `python build/tools-shared/worker_tools/sig5/scan.py asm/nonmatchings/alchemy/alchemy_1169E0`.
   Next: igFile 0x5C, Media/Psx2 0x54 bodies, igMemoryPool 0xF8, 0xFC-0x134, igFile 0x68-0x9C.
6. `vfunc6C__14igEventTrackerFiPi`, `vfuncBC__14igEventTrackerFii`, `init__17igArenaMemoryPoolFPvUlb`.
7. `vfunc78__15igLocationTableFv` (76), `vfunc78__13igSymbolTableFv`, `func_0013ED10`, `vfunc74__16igCallStackTableFi`.
8. igMediaFile/igPsx2File 0x70/0x74 bodies (`FPCce`, big varargs bodies).
9. Remaining `func_0013A480` callers (grow.py, 21).
10. Leftovers: `func_0013B940`, `func_0015C740`, `func_0013AE30`, `vfunc5C__16igCallStackTableFi`.
11. Rows: `vfunc58__19igPsx2ThreadManagerFP8igThread`, `func_0013A500`/`func_0013A800`.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C` (incl. igEventTracker's), `func_00189B90`, `func_0017F750`.
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies, primitive 0xDC/0xE0,
  `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows), `getMeta` bodies, `func_0018C8E0`.

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body.
- The harness refuses heredocs and `&&`/`;` chains mixing git with other commands: write files with the Write tool,
  one plain git command per call. Scripts: `build/strpool1/t.sh BLOCKS [--keep]`, `sh.sh NAME...`.
- Never run gates or try.sh while another run is going. Never type `python -`.
