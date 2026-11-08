# alch11 chain hand-off (alchemy_1169E0), last lane sig2

Done so far: `docs/matching-log.md` "## sig2" (11 exact, linked, no renames), "## sig1" (3 slot retypes),
"## alch143", "## alch138", "## alch136", "## alch133", "## alch131". Nothing guarded waits.

## What worked
- Meta-field array bodies: copy the parameters into locals declared in register order (item, cur, start);
  base calls qualified with the direct parent. Result variable + if/else for the zero path (igMetaField BC).
- Register swaps between a parameter and a local: a local copy of the parameter declared first
  (`void** slot = (void**)data;`, igRefMetaField C4).
- Slot retypes: headers (tag `hand: <lane>`), `old new` pairs, `python build/sig1/rn.py PAIRS`,
  `configure.py --split`, `ninja`, byte-identical check, commit.

## Open targets, in order
1. Not tried yet: `vfuncC0__14igRefMetaFieldFPvPvP11igDirectoryb` (105 lines), `vfuncC4__20igMemoryRefMetaField...` (63),
   igCompound C0/C4 (60 each), igString C0 (58) / C4 (168). igRef C4's body (exact) is the model for C0.
2. Row (hard-functions line 16): `func_0015C780`, `vfuncBC__17igStringMetaFieldFP8igObject` (block layout),
   `vfuncBC__19igCompoundMetaFieldFP8igObject` (one sign-extension `addu v0,v0,zero`).
3. `vfunc6C__14igEventTrackerFiPi`, `vfuncBC__14igEventTrackerFii`, `init__17igArenaMemoryPoolFPvUlb`.
4. Varargs `func_00151F70`/`func_00151FA0` (igMemoryFile slots 0x70/0x74, `FPCce`): the rename covers igFile,
   igMediaFile (0x14EB60/0x14EE30), igPsx2File (0x1876C0/0x187990); check those bodies take a format and `...`.
5. Placeholder scan: `vfunc*Fv` bodies in this unit that read a1-a3 (brief sig2 task 3), not started.
6. `vfunc78__15igLocationTableFv` (76), `vfunc78__13igSymbolTableFv`, `func_0013ED10`, `vfunc74__16igCallStackTableFi`.
7. `func_0016C390`: needs the string-pool inline first (see "## alch133").
8. Remaining `func_0013A480` callers (grow.py, 21).
9. Leftovers (two tries each, see logs): `func_0013B940`, `func_0015C740`, `func_0013AE30`,
   `vfunc5C__16igCallStackTableFi`.
10. Rows: `vfunc58__19igPsx2ThreadManagerFP8igThread`, `func_0013A500`/`func_0013A800`.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C` (incl. igEventTracker's),
  `func_00189B90`, `func_0017F750`.
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies,
  primitive 0xDC/0xE0, `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows),
  `getMeta` bodies, `func_0018C8E0`. Unknown owners: `func_00145220`/`290`/`300`, `func_0015AA70`,
  `func_00165FC0` and alch138's list.

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body.
- The harness refuses heredocs, `sed NUMr FILE`, `$VAR` program paths and `&&` chains with git:
  one plain command per call; write files with the Write tool, insert with `build/sig1/ins.py`.
- Never run gates or try.sh while another run is going. Never type `python -`.
