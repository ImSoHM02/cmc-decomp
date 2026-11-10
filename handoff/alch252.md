# alch252 chain hand-off (after alch280)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py, metamap.py,
apply.py, guard.py from `F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch278/`; fix the
hard-coded worktree path `R` first). Bare INCLUDE_ASM: `apply.py alchemy/UNIT BLOCKS`. A guarded
body: gates, then `bash tools/unguard_loop.sh UNIT build/<lane>/report.json`. Put new prototypes
at the top of a block. `vdiff.py FILE` (rename9) prints the differing lines of a `try.sh -v`
output; `build/alch280/sh.py UNIT FUNC...` prints asm without the address columns.

alch280 made 9 of the 44-word 1169E0 entries exact (see matching-log "## alch280").

Open targets, in order
1. Remaining 44-word entries (`cands2.py 60`, `awk '$1==44'`): 1169E0 `func_0015F790` (needs igObject
   slot 0x08 to take an int: it is called with 1; list for renames), `func_001605A0`,
   `func_00161A50`, `func_00163050`, `func_00164080`, `func_00168110`, `func_0016AF50`,
   `func_0016B220`, `func_0016DAA0`, `func_0016DB50`, `func_00186B40`, igThreadManager vfunc5C,
   igMediaFile/igPsx2File 0x88/0x8C/0x9C, igBoolMetaField vfuncDC; then 1DDC30 `func_00224A60`,
   `func_00228D00`, `func_0022D5C0`; then 48 words and up.
2. `func_0013DE50` (row: s1/s2 swap; try an inline igStringObj append member).
3. igLocationTable::vfunc6C (guarded, grow test; row). igStackMemoryPool::vfuncC0 (row: vfuncC4's
   body inline). `func_00204AB0` / `func_00204CE0` (class not found yet).

Blocked on renames: `func_0014DE20` (igMedia 0x78 `(const char* name, int length)`, pure),
`func_0015E780` (the igObjectRef its register functions return is walked as data 0x08, count
0x0C: class unknown), igSymbolTable::vfunc6C (slot 0x74).

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70,
func_001DB710/func_001DB7E0, func_0013A970, igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C).

What worked: plain C from the asm shape; a matched twin (igObject(meta, flag) for func_0015F060,
instantiateVtable for func_0015F1D0). `igResult result = D_0042B270; if (!ok) result = D_0042B278;`
for a delay-slot select (a ternary selects the address). A loop that jumps to its decrement
first: `i = n; while (--i >= 0)`.
