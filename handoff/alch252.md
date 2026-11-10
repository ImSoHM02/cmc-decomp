# alch252 chain hand-off (after alch275)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, apply.py and guard.py from
`worker_tools/alch274/` or the alch275 branch's `build/alch275/`; fix the hard-coded worktree
path `R` first). Bare INCLUDE_ASM: `apply.py UNIT BLOCKS`. A guarded body: edit it in place,
run the gates, then `bash tools/unguard_loop.sh UNIT build/<lane>/report.json`.

alch275 (exact): alchemy_1169E0 igCompoundMetaField::vfunc64, igMemoryRefMetaField::vfunc68.
Details: docs/matching-log.md "## alch275".

Open targets, in order
1. alchemy_1C9820 func_001DB710 / func_001DB7E0 (row in hard-functions.md): the inline VU0
   asm (owner exception) is written and exact in `build/alch275/vu1.txt` on the alch275
   branch; only the loop's two `i*12` products differ (MWCC CSEs ours). Find what keeps them
   apart, then do DB7E0 with the same shape (add vmaddaz/vmaddw/vdiv/vwaitq/vmulq). After
   one is exact: `python configure.py --split`, rebuild, then the gates.
2. Rows from alch275: igArenaMemoryPool::vfunc70 (2 diff, the constant 1 in a2),
   igMediaFile::vfunc7C (load order `_fileHandle` before `_media`).
3. Rest of the 36-44 word entries of alchemy_1169E0 (cands2): vfuncA0 of
   igObjectRefArrayMetaField, then the 40-word ones (func_0013E070, func_0013F270,
   func_0014CD10, func_0014D280, func_00153EF0, func_0015F840, ...).
4. Header rows still open: func_0015BE60 (const accessor tried, no change), func_00161F10,
   func_00156E70.

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, function-local statics,
vtable-writing ctors/dtors, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160).

What worked: plain C from the asm shape (2 of 4 first try). MWCC accepts VU0 macro, COP2 and
MMI mnemonics in GCC-style `asm("..." : : "r"(p) : "$6", "$7")`; clobbering `$6`/`$7` gives
the target's moves of a2/a3 into t2/t1. Register swap of a loop counter and a pointer: declare
`i` before the pointer. Early-out block order: the success path inside `if (!flag) {...}`.
