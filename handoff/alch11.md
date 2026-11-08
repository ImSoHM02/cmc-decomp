# alch11 chain hand-off (alchemy_1169E0), last lane alch131

Done so far: `docs/matching-log.md` "## alch131" (15 `func_0013A480` callers exact and linked),
"## alch128", "## alch125". Nothing guarded waits from alch131 (unguard_loop ran: 15 out, 5 kept
were older guarded bodies).

## Tools
- `build/alch131/grow.py` (in alch131's worktree; copy it): lists the unit's INCLUDE_ASM functions
  that call `func_0013A480`, by size (25 left, one is `func_0013A480` itself).
- `build/tools-shared/worker_tools/alch125/` (`asm.py NAME...`, `owners.py`, `targets.py`), alch128's
  `ren.py`. Renames: edit `config/symbol_addrs.txt` + the INCLUDE_ASM name, then
  `build/tools-shared/venv/Scripts/python.exe configure.py --split` (about a minute).
- The harness refuses `&&` chains with `bash script > log` plus heredocs: write files with the
  Write tool, then run one command per call.

## What works
- `igDataList::setCount(count, elementSize)` / `setCapacity(capacity, elementSize)` inlines
  (include/alchemy/igDataList.h): resizes and clears (set-count 0 then set-capacity 0) match
  first try. Appends: reread1's `getCount()`/`getCapacity()` lever.
- Register order puzzles in small loops: declaring `int i; int found;` before the other locals
  fixed a fully reversed allocation (`vfunc58__16igCallStackTableFi`).
- The truncation loops read `*data` (no index) in the original; keep that.

## Open targets, in order
1. `vfunc58__17igCallStackTracerFv` (28 words): set-count 1, then `_count != 0` and `0 < _count`
   on one load, store `D_003F0000` to element 0, return `_data`. Try an inlined bounds-checked
   set via a const accessor.
2. `func_0013DA50` (collect `func_0013E110` results into a new igDataList until NULL),
   igEventTracker `vfunc5C`/`vfunc58`/`vfuncC0`, `func_0014A3B0` (rebuild igPointerList at 0x2C),
   `func_0016C390`, `vfunc78__15igLocationTableFv`, `vfunc5C__13igStringTableFi` (108 words,
   rebuilds `_hashIndex`, set-count/set-capacity seen), `vfunc74__16igCallStackTableFi` (its twin).
3. The rows in `docs/hard-functions.md`: `func_0013A500`/`func_0013A800` (branch layout),
   `vfunc58__19igPsx2ThreadManagerFP8igThread` (registers).
4. The old list: rest of `igNamedPoolTable` (slots 0x54.., ctor/dtor `func_00153EF0`/`func_00153F90`),
   `func_00164260`, bit-slot helpers `func_00145180`..`func_00145300`.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C`, `func_00189B90`, `func_0017F750`.
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies,
  primitive 0xDC/0xE0, `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows).

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body.
- Never run gates or try.sh while another run is going. Never type `python -`.
