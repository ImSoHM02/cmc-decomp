# alch11 chain hand-off (alchemy_1169E0), last lane sig1

Done so far: `docs/matching-log.md` "## sig1" (3 slot retypes + renames, 7 exact, linked), "## alch143",
"## alch138", "## alch136", "## alch133", "## alch131". Nothing guarded waits.

## What worked
- Slot retypes: edit the headers (tag `hand: <lane>`), write `old new` pairs, `python build/sig1/rn.py PAIRS`
  (config + every src INCLUDE_ASM/definition), `configure.py --split`, `ninja`, byte-identical check, commit.
  Change hand-written definitions' parameter lists by hand first (rn.py only renames mangled text).
- `targets.py 200` sorted by size, `owners.py`, `build/alch143/fp.py 64 100` for opcode fingerprints.
- Member bodies in `func_ADDR` blocks: try.sh writes symbol lines to `build/try/syms_*.txt`.
- Register swaps between locals: declaration order (first declared gets the higher saved register).

## Open targets, in order
1. `vfuncBC__11igMetaFieldFP8igObject`, `func_0015C780` (row): try a result variable or a `?:` return.
2. Now typed, bodies not tried: `vfuncBC__17igStringMetaFieldFP8igObject`, `vfuncBC__19igCompoundMetaFieldFP8igObject`,
   the C0/C4 overrides (igRef, igObjectRef, igMemoryRef, arrays, string), `vfunc6C__14igEventTrackerFiPi`,
   `vfuncBC__14igEventTrackerFii`, `init__17igArenaMemoryPoolFPvUlb`.
3. `vfunc78__15igLocationTableFv` (76), `vfunc78__13igSymbolTableFv`, `func_0013ED10`,
   `vfunc74__16igCallStackTableFi` (124).
4. Varargs `func_00151F70`/`func_00151FA0` (slots 0x70/0x74, `FPCce` renames), not started.
5. `func_0016C390`: needs the string-pool inline first (see "## alch133").
6. Remaining `func_0013A480` callers (grow.py, 21).
7. Leftovers (two tries each, see logs): `func_0013B940`, `func_0015C740`, `func_0013AE30`,
   `vfunc5C__16igCallStackTableFi`.
8. Rows: `vfunc58__19igPsx2ThreadManagerFP8igThread`, `func_0013A500`/`func_0013A800`.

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
