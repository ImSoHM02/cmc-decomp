# alch11 chain hand-off (alchemy_1169E0), last lane alch133

Done so far: `docs/matching-log.md` "## alch133" (4 exact and linked, `func_0013DD80` given its
four parameters), "## alch131", "## alch128", "## alch125". Nothing guarded waits from alch133
(unguard_loop ran: 4 out, 5 kept were older guarded bodies).

## Tools
- `build/tools-shared/worker_tools/alch131/grow.py` (copy into `build/<lane>/`): the unit's
  INCLUDE_ASM functions calling `func_0013A480`, by size (21 left, one is `func_0013A480` itself).
- `worker_tools/alch125/` (`asm.py NAME...`, `callers.py`, `owners.py`, `targets.py`).
  Renames: edit `config/symbol_addrs.txt` + the INCLUDE_ASM name, then
  `build/tools-shared/venv/Scripts/python.exe configure.py --split` (about a minute).
- The harness refuses chained commands with heredocs or `&&` + redirects into scripts: write
  files with the Write tool, run one plain command per call.

## What works
- `setCount`/`setCapacity` inlines for resizes and clears; `getCount()`/`getCapacity()` for appends.
- `igRef<T>::instantiate(pool)` for "release old, store new instance" (`func_0014A3B0`).
- Declaring the loop's item local before the list local fixed swapped s0/s1 (`func_0013DA50`).
- A bool-returning inline written with `? true : false` keeps the target's `andi`+`sltu`
  (`igEventTracker::isFlagSet`); `!= 0` drops the `sltu`.
- `igTDataList<T>::set(index, const T&)` (a by-value parameter loads the value too early).

## Open targets, in order
1. Rulings pending: `igTDataList::set` and `igEventTracker::isFlagSet` (new inlines).
2. `vfunc78__15igLocationTableFv` (76), `vfuncC0__14igEventTrackerFv` (84: setCapacity,
   setCount on `_hashIndex`, fill with `D_003F0280`, then walk `_eventRecords` 2-byte headers
   calling slots 0x6C/0xBC), `vfunc78__13igSymbolTableFv`, `vfunc5C__13igStringTableFi` (108),
   `func_0013ED10`, `vfunc74__16igCallStackTableFi` (124).
3. `func_0016C390`: a counted-string list resize (release at -4 via `func_0016BEE0`, fill with the
   string pool's empty string; pool `D_00470A60` made on first use). Find or write the string-pool
   inline first.
4. Rows in `docs/hard-functions.md`: `func_0013A500`/`func_0013A800` (one try each, not done this
   lane), `vfunc58__19igPsx2ThreadManagerFP8igThread`.
5. The old list: `igNamedPoolTable` slots 0x54.., `func_00153EF0`/`func_00153F90`, `func_00164260`,
   bit-slot helpers `func_00145180`..`func_00145300`.

## Leave
- `igArenaMemoryPool::vfunc18C`, `vfunc160` twins, `vfunc5C` (incl. igEventTracker's),
  `func_00189B90`, `func_0017F750`.
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` copies, `vfunc28` bodies,
  primitive 0xDC/0xE0, `vfunc5C__11igPsx2Media`, `func_00145120`, `vfunc94__11igMediaFile` (rows).

## Avoid
- try.sh does not compile a block for a function that already has a NON_MATCHING body.
- Never run gates or try.sh while another run is going. Never type `python -`.
