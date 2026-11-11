# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch351)
Scripts: `build/alch351/` (apply.py, guard.py, combine.py with R set; chkdiff.py prints only
the differing lines of `build/try/alchemy_1169E0.chk`). One try of the unit took 70 to 120 s.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000 100 300` (smallest first).

Done in alch351 (exact, bare): func_0015BF90 (748 bytes), igMemoryPoolInfo vfunc64 (772).
See matching-log "## alch351".

What worked: igRef `instantiate(pool)` for a field released then refilled from a pool read
first; a temporary `igStringRef(names[i])` passed to `set` where the target destroys the string
before the next statement; the template's `igTDataList<int>::set` (by reference) where the
target reads the value after the list's `_data` (ruling pending); `x ? x : D_00427ED0` where the
copy arm is laid out first with a `b` over the default (the other order from nulldef2's lever).

Blocked by signatures (need a rename batch first; mangled names change):
- igDirEntry `vfunc60` takes the igIGBFile (func_00147CC0, func_0014A4A0, igMemoryDirEntry
  vfunc60 all pass it in a1): vfunc60__10igDirEntryFv and its overrides.
- igExternalDirEntry `vfuncA0` takes the user load function (vfunc9C passes a1).
- igMemoryPool `vfunc15C(block, pool)` returns igResult (igAliasMemoryPool vfunc180 calls it with
  both); func_001523A0 takes (block, pool) like func_00152320.
- igIGBFile vfunc68 takes an argument (a1 to func_00146B20).

Open targets, in order
1. func_0013B4D0 (guarded, 3 diff; row): one igRef reload in the `continue` path.
2. func_0014B870 (guarded, 2 diff; row): two loads swapped at the first path store.
3. Untried: igMediaFile vfunc70 (vsscanf-like parser, 0x2D0 frame), igMediaFile vfunc54 (two jump
   tables), func_0013CEF0 (igDriverDatabase: needs func_0013AE30 on an igStringRefList), func_0015E830.
4. Rows, one try each: func_001475F0 (6), func_00147840 (10), igCallStackTable vfunc68 (34).
Skip: alch349's Skip list, func_0013BD80, igAliasMemoryPool vfunc80, func_001575E0.
