# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch445)
Scripts: `build/alch445/` (alch442's ap1.py, apg.py, cands_range.py, row440.py; docs445.py and
row445.py append doc text; mvfind.py was a one-off header move). ap1.py copies everything after
its `//== NAME` marker to the end of the file: apply one-block files only. One try of two
functions takes about 60-80 s under `nice -n 19`; the full build runs several minutes on two cores.
The lower half (below 0x150000) is the alch1169lower chain's.

Done in alch445 (matching-log "## alch445")
- Exact, bare: `func_00161DD0` (igObjectList remove-all from a start index, 320 bytes; a2 is the
  third parameter `start`), `func_00167D90` (default message handler, 312 bytes; switch with its
  jump table links from C).
- New igObjectList members `find(igObject* item, int start)` (by-value, address to the pointer
  form, as igTNonRefCountedObjectList's alch324 find): each search keeps its own stack copy.
- Slot 0xAC of igThread/igPsx2Thread is now `igResult vfuncAC()`.
- igPsx2Thread `vfuncA8`/`vfuncAC` (one body): INCLUDE_ASM with a row, 1 line off in the best form
  (`TerminateThread(id)` instead of a second `_threadID` read). Read the row before trying again.

Open targets, in order
1. The rest of `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 80 300`:
   func_00186460 (prints a 64x0x4000 bitmap of 1-bit states, sprintf + func_00186A60 per bit,
   untried), func_00169BB0, func_0016C8F0, igPsx2File vfunc90, igArenaMemoryPool vfunc15C,
   func_00183430, igMallocMemoryPool vfunc144, func_001893F0, then the 96s
   (func_00180CF0, func_00185FE0, func_00186280, func_00189270).
2. `cands_range.py ... 40 80`, largest first.
3. `func_00158190` (row, 3 lines) and igMediaFile `vfunc54`'s row; igPsx2Thread vfuncA8/AC (row).
Skip: `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10, func_00170FC0; every
function with a hard-functions row unless named above.
What works: a matched twin's shape; for an if/else whose else returns, write the else with its
return and put the shared tail after the if (func_00167D90). Avoid: awk, `$(...)` in commands,
`for` loops, `python -`; use script files. Long builds may be moved to the background by the
harness: wait for the notification, don't start a second one.
