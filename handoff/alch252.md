# alch252 chain hand-off (after alch273)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, apply.py and guard.py from
`worker_tools/alch273/` if the orchestrator copies them there, else from the alch273 branch's
`build/alch273/`; fix the hard-coded worktree path `R` first). Put extern lines for callees
inside the block itself. Edit block files with the Edit tool; compound shell commands that run
python on a heredoc are refused by the worktree guard.

alch273 (exact, in place): alchemy_1169E0 func_0015C490, func_0015D920, func_0015FA50,
func_001639A0, func_0017FB90; alchemy_1911B0 igPsx2VisualContext::vfunc64. Guarded:
func_001620C0 (1 word, compare operand order). Details: docs/matching-log.md "## alch273".

Open targets, in order
1. Rest of the 36-40 word entries of alchemy_1169E0 (cands2): func_001873A0, func_001888A0,
   func_001891E0, init__17igArenaMemoryPoolFPvUlb, vfunc5C__9igElfFileFv,
   vfunc64__19igCompoundMetaFieldFv, vfunc68__20igMemoryRefMetaFieldFP8igObject,
   vfunc7C__11igMediaFileFv, vfuncA0__25igObjectRefArrayMetaField...
2. Row func_001620C0 (one try: typed slot pointer local), hard-functions.md.
3. alchemy_1911B0: igPsx2VertexArray1_1::vfunc48 (44 words, alpha rescale loop over the
   vertex colours; read the vertex data layout first), vfuncA0__20igExternalImageEntryFv.
4. alchemy_1C9820: func_001D9F90, func_001DB710, func_001DB7E0.
5. Row func_00156E70 (igNamedPoolTable slot 0xBC, block order only; a header edit: batch it).

Skip: alchemy_1DDC30 func_00221600, func_002225D0, func_00222650, func_00227E90 (four
out-of-line igRef<T> deleting destructors, like func_001FEF30: need mangled names, a rename
batch); igVec*MetaField vfuncDC (the igIntMetaField vfuncDC row's unfolded null test);
func_00214CC0 and other function-local statics; vfunc164__18igMallocMemoryPoolFv,
vfunc54__13igStringTableFv, vfunc74__16igObjectDirEntryFv, func_0013D960, func_0018D540,
func_001FEF30, func_001FEFB0, func_0016C120, func_0013A690, func_00165FC0, func_0013E110,
func_0015BE60, func_00161F10, func_00205670, func_0022B160, vtable-writing ctors/dtors,
func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64.

What worked: first guesses from the asm shape (6 of 7). Register order of a loop: declare `i`
before `count` to give `i` the higher register. For `bne` operand order, a local holding the
call's result (section header) changed it where swapping the C operands did not.
`igTObjectList::find(T*)`: read the list into a local after the NULL test so the item's stack
store follows the list load.
