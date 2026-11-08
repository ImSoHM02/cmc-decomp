# alch11 chain hand-off (alchemy_1169E0), last lane alch154

Done so far: `docs/matching-log.md` "## alch154", "## strpool1", "## sig7", "## sig5", "## sig2", "## sig1", "## alch143".."## alch131". Nothing guarded waits.

## What worked
- String pool: `igStringRef(const char*)` and `operator=(const char*)` in `igObject.h` are the whole sequence. Setters `obj->_field = name;`;
  a slot cleared is `= (const char*)NULL`; a counted temporary passed to a callee is a function declared with an `igStringRef`
  parameter given a `char*`. A heap holder freed: `ref->~igStringRef(); func_0014F610(ref);` (func_00146060).
- A created field released at the end with no null test: raw pointer local plus `igRef<T>::release(field);` (func_001321B0);
  an `igRef` local there puts the object on the stack (36 diffs).
- Meta-field bodies: parameters copied into locals in register order; compound loops hoist `count` and `_offset`.
- Slot retypes: headers (tag `hand: <lane>`), `python F:/Projects/DC/decomp/build/tools-shared/worker_tools/sig1/rn.py PAIRS`,
  `configure.py --split` with the venv python, gates (only when the brief allows config edits).

## Open targets, in order
1. Pool users left: `vfunc9C__11igMediaFileFv` (needs igFile 0x9C retyped `(const char* name)`, `_completeFilename = name; return name;`),
   `vfunc78__22igStringArrayMetaFieldFv` (igMetaField 0x78 retyped `(igObject* object)`; loop over `_num` slots at `_offset`, gated
   by byte 0x35), `func_0015C3A0` (returns `func_0015C490`'s result, 0 for a null name; `func_0015C570(this, igStringRef)`),
   `func_001613B0`, `func_00164300` (igRef take-over without the zero byte: igref2 says leave). Rows: `func_00145DC0` (7 diffs),
   `__ct__11igMetaFieldFP12igMetaObjecti` (exact only with a repeated store; `build/alch154/b6.txt`).
2. igString C4: 15 diffs (row; `build/strpool1/b4.txt`).
3. `vfuncC0__14igRefMetaFieldFPvPvP11igDirectoryb`: 90 diffs (row). Flags gp-relative. Not tried yet.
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
  `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows), `getMeta` bodies, `func_0018C8E0`, `func_00164300`.

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body. A block calling a function
  declared later in the file needs its own declaration (build fails otherwise); check existing prototypes first
  (`func_00161B00` is `(igObjectList*, igObject*)`).
- The harness refuses heredocs and `&&`/`;` chains mixing git with other commands: write files with the Write tool,
  one plain git command per call. Scripts: `build/alch154/t.sh BLOCKS [--keep]`, `sh.sh NAME...`.
- Never run gates or try.sh while another run is going. Never type `python -`.
