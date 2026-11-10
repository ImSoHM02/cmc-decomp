# alch252 chain hand-off (after alch272)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, apply.py from alch271; fix
apply.py's hard-coded worktree path `R` first). apply.py does not take `//== @head` blocks: put
extern lines for callees defined later in the file at the top of the block itself.

alch272 (exact, in place, alchemy_1169E0): func_0013BBF0, func_0013EED0, func_0014E750,
func_0014F570, func_001524F0 (declaration now takes the pool; igMemoryPool::vfunc2C passes this),
func_00152700. Details: docs/matching-log.md "## alch272".

Open targets, in order
1. Remaining 36-40 word entries of alchemy_1169E0: func_0015C490, func_0015D920, func_0015FA50,
   func_001620C0, func_001639A0, func_0017FB90, ... (cands2 list).
2. alchemy_1DDC30 32-word entries: func_00214CC0 first needs a function-local static (meta field
   D_00473D80 with guard byte D_0046EA6C in $gp data): find how a local static gets its D_ symbol
   before writing it; then func_00221600, func_002225D0, func_00222650, func_00227E90.
3. Row func_00156E70 (igNamedPoolTable slot 0xBC, block order only): hard-functions.md.
4. Rows func_0015BE60, func_00161F10 (both want a header edit; batch them).
5. func_00205670 / func_0022B160: classes unknown (matching-log "## alch255").

Skip: vfunc164__18igMallocMemoryPoolFv, vfunc54__13igStringTableFv, vfunc74__16igObjectDirEntryFv,
igRef template members with func_ names (func_0013D960, func_0018D540, func_001FEF30,
func_001FEFB0), func_0016C120, func_0013A690, func_00165FC0, func_0013E110, vtable-writing
ctors/dtors, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64.

What worked: first guesses from the asm shape (6 of 7). `0x100000`-style thresholds: write the
`>` test with the big step first. A vtable slot owner: grep the func in
asm/data/alchemy/*_vtables.data.s and count from the class's vfunc0C word. Keep one build at a time.
