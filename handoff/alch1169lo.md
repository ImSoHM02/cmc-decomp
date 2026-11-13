# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch447)
Scripts: `build/alch447/` (ap1.py, apg.py, cands_range.py, row445.py from alch445; log447.py).
ap1.py copies everything after its `//== NAME` marker to the end of the file: apply one-block
files only. try.sh takes several `//==` blocks in one file: batch two functions per try (about
3 minutes under `nice -n 19` when a block is exact, since the full object is built then).
The lower half (below 0x150000) is the alch1169lower chain's.

Done in alch447 (matching-log "## alch447"), all exact and bare, full build OK
- `func_00186460` (page-state dump, 316 bytes), `func_00169BB0` (field object of the first info
  of a class in a directory, 336), `func_0016C8F0` (igStringTable find, 332), `func_00183430`
  (igMallocMemoryPool free of a `_recordShifted` block, 344), `func_001893F0`
  (igPsx2IopRpcConnection one-word RPC, 344). sceSifCallRpc now has a prototype above it.

Open targets, in order
1. alch445's list, not yet tried: igPsx2File vfunc90, igArenaMemoryPool vfunc15C,
   igMallocMemoryPool vfunc144 (template: igAliasMemoryPool's vfunc144), then the 96-instruction
   group func_00180CF0, func_00185FE0, func_00186280, func_00189270 (func_00189270 is
   func_001893F0's sibling with send/receive buffers: same RPC shape, start from it).
2. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 40 80`, largest first.
3. `func_00158190` (row, 3 lines) and igMediaFile `vfunc54`'s row; igPsx2Thread vfuncA8/AC (row).
Skip: `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10, func_00170FC0; every
function with a hard-functions row unless named above.
What works: a matched twin's shape (func_001865A0 for 186460, vfuncF4 for 183430); C89
declarations in register order fix pure s-register swaps; a probe loop whose count was tested
before a call is a do-while; for a hoisted invariant, write the expression inline instead of a
local. Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files. Long tries
and builds get moved to the background by the harness: wait for the notification.
