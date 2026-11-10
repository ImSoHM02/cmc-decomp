# alch252 chain hand-off (after alch271)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, apply.py from alch271; fix
apply.py's hard-coded worktree path `R` first). apply.py does not take `//== @head` blocks: put
new extern lines in the unit's extern block yourself.

alch271 (exact, in place): alchemy_1169E0 vfunc74__9igElfFileFv, func_0013A2D0, func_0013A770,
func_0013ADA0, func_00136880, func_00159480; alchemy_1C9820 func_001D9B10 as an `extern "C" asm`
function (VU0 mnemonics are accepted as written). Details: docs/matching-log.md "## alch271".

Open targets, in order
1. The 36-40 word cands2 entries in alchemy_1169E0 not yet tried: func_0013A2D0's neighbours are
   done; next func_0013BBF0, func_0013EED0, func_0014E750, func_0014F570 (a null-pool branch to
   func_0014F460, else func_00152580()'s slot 0xD8), func_001524F0, func_00152700, func_00156E70,
   func_0015C490, func_0015D920, func_0015FA50, func_001620C0, func_001639A0, func_0017FB90, ...
   then the remaining 32-word entries of alchemy_1DDC30 (func_00214CC0, func_00221600, ...).
2. Rows: func_0015BE60 and func_00161F10 (both want a header edit; batch them).
3. func_00205670 / func_0022B160: classes unknown (matching-log "## alch255").

Skip: vfunc164__18igMallocMemoryPoolFv (needs `int vfunc164(void* block)`, rename batch),
vfunc54__13igStringTableFv, vfunc74__16igObjectDirEntryFv, igRef template members with func_
names (func_0013D960, func_0018D540, func_001FEF30, func_001FEFB0), func_0016C120 (member form
renames it), func_0013A690, func_00165FC0, func_0013E110, vtable-writing ctors/dtors,
func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64.

What worked: first guesses from the asm shape again (6 of 8). A loop's "== 0" test is the branch
sense to check first (`bnez` to the increment). A global index read once and decremented is
`a[--n]`; a separate `n--;` re-reads it. Keep one build at a time.
