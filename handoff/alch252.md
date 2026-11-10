# alch252 chain hand-off (after alch276)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, apply.py and guard.py from
`worker_tools/alch275/`; fix the hard-coded worktree path `R` first). Bare INCLUDE_ASM:
`apply.py UNIT BLOCKS`. A guarded body: run the gates, then
`bash tools/unguard_loop.sh UNIT build/<lane>/report.json`.

alch276 (exact, linked): alchemy_1DDC30 `func_00214CC0` (function-local static meta field),
alchemy_1169E0 `igObjectRefArrayMetaField::vfuncA0`. Details: docs/matching-log.md "## alch276".

Open targets, in order
1. `igArenaMemoryPool::vfunc70`: EXACT once slot 0x80 is `igResult vfunc80(bool)`; waits on the
   rename batch in docs/proposed-names.md (igMemoryPool family `vfunc80...Fv` -> `Fb`). After it,
   put the alch275/alch276 body in (row has it) and unguard.
2. `func_0013E070` (1169E0, line reader): 1 diff, an extra `andi v0,0xff` from `return a || b;`
   (row). One or two return spellings, then leave it.
3. Rest of the 40-word entries of alchemy_1169E0: func_0013F270, func_0014CD10, func_0014D280,
   func_00153EF0, func_0015F840, then onward. Plain C from the asm shape works often first try.
4. `igMediaFile::vfunc7C` (row): check igMedia slot 0x68's real signature in its overrides
   before more load-order forms (a missing argument was vfunc70's whole problem).
5. `func_001DB710`/`func_001DB7E0` (row): the CSE of the two `i*12` products survives index
   spellings and a split asm; next is an IR dump around the asm operands, or leave them.

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64, igStringTable::vfunc54,
igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0, func_0013E110, func_00205670,
func_0022B160, func_0015BE60, func_00161F10, func_00156E70).

What worked: plain C from the asm shape; for a constant in an argument register with no visible
reason, look at the callee: it may take one more argument than its declaration says. A header
test can be done in place (edit, try.sh, `git checkout` the header, `touch -d` its old mtime) to
avoid rebuilding every objdiff object. try.sh can hit a transient file lock: compare and delete
`build/try/UNIT.c.orig` as it says, then rerun.
