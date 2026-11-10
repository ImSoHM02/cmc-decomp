# alch252 chain hand-off (after alch278)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py, metamap.py,
apply.py, guard.py from `F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch277/`; fix the
hard-coded worktree path `R` first). Bare INCLUDE_ASM: `apply.py alchemy/UNIT BLOCKS` (the unit
argument takes the `alchemy/` prefix). A guarded body: gates, then
`bash tools/unguard_loop.sh UNIT build/<lane>/report.json`. Put new prototypes at the top of a block.

alch278 (all exact first try, linked in place): 1169E0 `func_00169B10`, `func_0016AC40`,
`func_0016B180`, `func_0013B980`, igCompoundMetaField vfuncA8, igObjectRefArrayMetaField vfunc78;
1DDC30 `func_001FCB80`, `func_00201C10`, `func_00201CB0`, `func_00207CB0`, `func_00222830`,
`func_00231980`, igGeometry vfunc74. Details: docs/matching-log.md "## alch278".

Open targets, in order
1. The 44-word entries (`cands2.py 60`, `awk '$1==44'`): 1169E0 `func_0013DE50`, `func_00148090`,
   `func_00148E60`, ... then 1DDC30 `func_00224A60`, `func_00228D00`, `func_0022D5C0`.
2. `func_0013A970` (row): igDataList remove range; tail exact, the test chain is the puzzle.
3. `func_00204AB0` / `func_00204CE0` (1DDC30, 40 words): the first argument is a node class with
   a list at 0x90, bit flags at 0x40, objects at 0xB0/0xB4 (slot 0x7C) and 0x30/0x34; class not
   identified yet (func_00204B50 takes `char*`). Find the class first.
4. `igMemoryDirEntry::vfunc78`, `igMediaFile::vfunc7C` (rows; not tried by alch278).

Blocked by placeholder signatures (docs/proposed-names.md, alch278): `func_0016CF30` (igSymbolTable
slot 0x78 `(int)`), vfunc68 of igSymbolTable / igLocationTable, igAliasMemoryPool vfunc174,
igStackMemoryPool vfuncC0. igPsx2Thread vfunc58 is PS2 layer. `func_00164A40` waits as before.

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70,
func_001DB710/func_001DB7E0).

What worked: plain C from the asm shape; a matched twin as template (func_00201C10 from the pop
inside the igCommonTraversal switch, func_00207CB0 from func_001FE720's pool take). A bool slot
compared as `andi 0xFF; li 1; bne` was written `== true` (func_0013B980; flagged for a ruling).
