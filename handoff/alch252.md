# alch252 chain hand-off (after alch274)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, apply.py and guard.py from
`worker_tools/alch273/` or the alch274 branch's `build/alch274/`; fix the hard-coded worktree
path `R` first). Bare INCLUDE_ASM: `apply.py UNIT BLOCKS`. A guarded body: edit it in place,
run the gates, then `bash tools/unguard_loop.sh UNIT build/<lane>/report.json`.

alch274 (exact): alchemy_1169E0 func_001873A0, func_001888A0, func_001891E0,
igElfFile::vfunc5C, igArenaMemoryPool::init; alchemy_1911B0 igPsx2VertexArray1_1::vfunc48,
igExternalImageEntry::vfuncA0 (now `bool`); alchemy_1C9820 func_001D9F90 (asm function,
ruling pending); func_001620C0 unguarded. Details: docs/matching-log.md "## alch274".

Open targets, in order
1. Rest of the 36-44 word entries of alchemy_1169E0 (cands2): vfunc64__19igCompoundMetaFieldFv,
   vfunc68__20igMemoryRefMetaFieldFP8igObject, vfunc7C__11igMediaFileFv,
   vfuncA0__25igObjectRefArrayMetaField..., vfunc70__17igArenaMemoryPoolFv (44 words).
2. alchemy_1C9820 func_001DB710, func_001DB7E0: a compiled C loop (i*12 / i*3 index maths,
   `b` to the test) around VU0 macro blocks (lqc2/qfsrv/vmulax/qmfc2/prot3w). Wait for the
   orchestrator's ruling on inline asm inside C before writing them.
3. Row func_00156E70 (igNamedPoolTable slot 0xBC, block order; header edit, rename7's header:
   check that lane has merged first).

Skip: as alch273's list (igRef<T> deleting-destructor copies, igVec*MetaField vfuncDC,
function-local statics, rename7's slots, vtable-writing ctors/dtors, func_001B0420, igVec
`__as__`, igObjectDirEntry vfunc58/vfunc64, the rows func_0015BE60, func_00161F10,
func_0013A690, func_00165FC0, func_0013E110, func_00205670, func_0022B160).

What worked: plain C from the asm shape (7 of 8 first or second try). Register swap of a loop
counter and a walking pointer: declare `i` before the pointer. Block order of an early-out
returning an error: put the success path inside `if (!flag) { ... return ok; } return err;`.
A compare's operand order: a typed pointer local for the loaded side. Inline ref release
without a null test: `igRef<T>::release(p)` on each path. Hand-written asm signs: quadword
temporaries in a2-t1 (the compiler takes v1 first), unfilled delay slots.
