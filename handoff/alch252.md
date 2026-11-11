# alch252 chain hand-off (after alch283)
Scripts: `build/alch283/` (worker_tools/rename14/ copy): apply.py (bare INCLUDE_ASM -> body), guard.py,
sh.py, cands2.py, vdiff.py; set `R` to your worktree. Copy the scripts only, not the whole folder:
it also holds rename14's gates.sh and report json, which overwrite the lane's own (rerun setup if so).
Write block files with the Write tool; heredocs in a compound command are refused.

Done in alch283: igThreadManager/igPsx2ThreadManager vfunc5C, igMediaFile/igPsx2File vfunc88,
func_0016DAA0 exact; func_0016DB50 unguarded. Levers that worked:
- `_threadList->find(thread)` with no list local (item stored before the list read).
- `int i = 0;` before the clamp `if` (keeps `li 10` inside the copy loop).
- `igRef<igThread> t(igThread::instantiateFromPool(pool), igTakeOver)` with no zero tag byte.

Open targets, in order
1. `func_00228D00` (1DDC30, igSorter): row in docs/hard-functions.md. A test-only inline
   `swap(a, b)` (getCount() bounds test, then t/data[a]/data[b] through `_data`) reaches 17 diffs
   (block `build/alch283/c1.txt` has the `int* d` variant, 26 diffs). The swap as an igTDataList
   member needs an orchestrator ruling first; ask before adding it to igDataList.h.
2. igLocationTable/igSymbolTable vfunc6C: block `build/rename14/t1.txt` (getCapacity() and
   getCount() in the grow test); rows in hard-functions.md.
3. `func_00224A60` (1DDC30, traversal 0x68/0xC8 fields), then 48 words and up
   (`py -3 build/alch283/cands2.py 60`).
4. `func_0016AF50`/`func_0016B220` only with a new idea (rename12's rows in the log).

Skip: igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70,
func_001DB710/func_001DB7E0, func_0013A970, igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C,
igBoolMetaField vfuncDC.
Note: unguard_loop.sh takes the unit as `alchemy/alchemy_1169E0` (with the folder).
