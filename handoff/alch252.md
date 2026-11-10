# alch252 chain hand-off (after rename9)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py, metamap.py,
apply.py, guard.py from `F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch278/`; fix the
hard-coded worktree path `R` first). Bare INCLUDE_ASM: `apply.py alchemy/UNIT BLOCKS` (the unit
argument takes the `alchemy/` prefix). A guarded body: gates, then
`bash tools/unguard_loop.sh UNIT build/<lane>/report.json`. Put new prototypes at the top of a block.
`build/rename9/vdiff.py FILE` prints only the differing lines of a `try.sh -v` output.

rename9 applied the alch277/alch278 slot renames (igSymbolTable 0x68/0x6C/0x78, igLocationTable
0x68/0x6C, igAliasMemoryPool 0x174, igQueue 0x64) and made igMemoryPool 0x160 return bool.
Exact: `func_0016CF30`, both `vfunc68`, igAliasMemoryPool vfunc174, `func_00164A40`.
igStackMemoryPool 0xC0 was not renamed: the override takes no argument.

Open targets, in order
1. The 44-word entries (`cands2.py 60`, `awk '$1==44'`): 1169E0 `func_0013DE50`, `func_00148090`,
   `func_00148E60`, ... then 1DDC30 `func_00224A60`, `func_00228D00`, `func_0022D5C0`.
2. igLocationTable::vfunc6C (guarded, 6 words, grow test; row). igSymbolTable::vfunc6C needs slot
   0x74 renamed `(address, size, index)` first (row). igStackMemoryPool::vfuncC0 (row: vfuncC4's
   body inline).
3. `func_0013A970` (row): igDataList remove range; tail exact, the test chain is the puzzle.
4. `func_00204AB0` / `func_00204CE0` (1DDC30, 40 words): node class with a list at 0x90, bit
   flags at 0x40, objects at 0xB0/0xB4 (slot 0x7C) and 0x30/0x34; class not identified yet.
5. `igMemoryDirEntry::vfunc78`, `igMediaFile::vfunc7C` (rows; not tried).

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70,
func_001DB710/func_001DB7E0). igPsx2Thread vfunc58 is PS2 layer.

What worked: plain C from the asm shape; a matched twin as template (func_0016CF30 from
func_0014D280). Register swap between two loads from one struct: change the locals' declaration
order (func_00164A40). A byte store of a slot result with no `sltu`: the slot returns bool.
