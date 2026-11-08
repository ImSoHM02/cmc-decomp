# alch11 chain hand-off (alchemy_1169E0), last lane sig7

Done so far: `docs/matching-log.md` "## sig7", "## sig5", "## sig2", "## sig1", "## alch143".."## alch131". Nothing guarded waits.

## What worked
- Meta-field bodies: copy parameters into locals declared in register order; parameters not copied take the
  high registers first, then locals in declaration order (igString C0: `char** string = (char**)data; char* cur = (char*)memory;`).
- Compound loops: hoist `count` and the base `_offset` into locals (C0/C4 exact first try).
- Slot retypes: headers (tag `hand: <lane>`), `python F:/Projects/DC/decomp/build/tools-shared/worker_tools/sig1/rn.py PAIRS`
  (only for names already in symbol_addrs; add new lines by hand for `func_` names), `configure.py --split` with the venv python, gates.

## Open targets, in order
1. `vfuncC0__14igRefMetaFieldFPvPvP11igDirectoryb`: 90 diffs, `build/sig5/b5.txt` (row in hard-functions). Flags gp-relative.
2. Row (hard-functions line 16): `func_0015C780`, `vfuncBC__17igStringMetaFieldFP8igObject` (block layout),
   `vfuncBC__19igCompoundMetaFieldFP8igObject` (one `addu v0,v0,zero`; slot 0xBC is int at `func_0015FAE0`, so not a wider return).
3. igString C4 (168 lines): needs the string-pool inline (`D_00470A60`, `func_0014D190`, `func_0016BEE0`), like item 8.
4. Placeholder scan: `python build/tools-shared/worker_tools/sig5/scan.py asm/nonmatchings/alchemy/alchemy_1169E0` (169 `vfunc*Fv` reading a1-a3).
   Done: igMemoryPool 0xDC/0xE0, igFile 0x54 (`OpenMode`). Next: igFile 0x5C (Media/Psx2 return this/NULL, Memory 0/1: return type open),
   Media/Psx2 0x54 bodies, igMemoryPool 0xF8 (type igEventTracker 0x60 first), 0xFC-0x134 (stack args), igFile 0x68-0x9C, rest by class.
5. `vfunc6C__14igEventTrackerFiPi`, `vfuncBC__14igEventTrackerFii`, `init__17igArenaMemoryPoolFPvUlb`.
6. `vfunc78__15igLocationTableFv` (76), `vfunc78__13igSymbolTableFv`, `func_0013ED10`, `vfunc74__16igCallStackTableFi`.
7. igMediaFile/igPsx2File 0x70/0x74 bodies (now `FPCce`; big varargs bodies, not tried).
8. `func_0016C390`: needs the string-pool inline first (see "## alch133").
9. Remaining `func_0013A480` callers (grow.py, 21).
10. Leftovers (two tries each, see logs): `func_0013B940`, `func_0015C740`, `func_0013AE30`,
   `vfunc5C__16igCallStackTableFi`.
11. Rows: `vfunc58__19igPsx2ThreadManagerFP8igThread`, `func_0013A500`/`func_0013A800`.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C` (incl. igEventTracker's),
  `func_00189B90`, `func_0017F750`.
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies,
  primitive 0xDC/0xE0, `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows),
  `getMeta` bodies, `func_0018C8E0`. Unknown owners: `func_00145220`/`290`/`300`, `func_0015AA70`,
  `func_00165FC0` and alch138's list.

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body.
- The harness refuses `&&`/`;` chains that mix git with other commands and `$VAR` operands: one plain git command per call.
- Never run gates or try.sh while another run is going. Never type `python -`.
