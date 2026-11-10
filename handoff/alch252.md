# alch252 chain hand-off (after alch277)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, apply.py from `worker_tools/rename8/`,
guard.py from `worker_tools/alch274/`; fix the hard-coded worktree path `R` first). Bare INCLUDE_ASM:
`apply.py UNIT BLOCKS`. A guarded body: run the gates, then
`bash tools/unguard_loop.sh UNIT build/<lane>/report.json`. try.sh needs `//== @head` for new
prototypes; apply.py doesn't take @head, so put the prototypes at the top of the block itself.

alch277 (exact, linked in place, alchemy_1169E0): `func_0014D280` (igLocationTable setup),
`func_0015F9B0`, `func_00160430` (igObject field walks, the func_0015F840/func_0015FA50 shape),
`func_001638B0` (igObjectStringMap add with `igRef<igNamedObject> entry(..., igTakeOver)`).
Details: docs/matching-log.md "## alch277".

Open targets, in order
1. Rest of the 40-word entries of alchemy_1169E0: `func_00169B10`, `func_0016AC40`,
   `func_0016B180`, `func_0016CF30`, then the vfunc entries (vfunc68 of igSymbolTable and
   igLocationTable, igCompoundMetaField vfuncA8, igObjectRefArrayMetaField vfunc78, ...), then
   the 40-word ones of alchemy_1DDC30 (`func_001FCB80`, `func_00201C10`, ...), then 44 words.
2. `igMemoryDirEntry::vfunc78` (row; draft `build/alch277/v78.txt` in the alch277 worktree,
   gitignored; the row describes it): the first func_00160B00 test needs `sltu/xori/beqz` and the
   third an `andi 0xFF`; look for that shape in matched code to find the bool helper's form.
   Don't commit a guarded body with the pointer-returning declaration: equiv_check WARNs.
3. `igMediaFile::vfunc7C` (row): slot 0x68's signature is confirmed right; register puzzle only.
4. `func_001DB710` (alchemy_1C9820, row): one IR-dump try, nothing VU0 committed unless exact.

Waiting for a rename batch: `func_00164A40` (igQueue service-thread entry) needs igQueue slot
0x64 as `igResult vfunc64(void** item, bool wait)` (docs/proposed-names.md, alch277).

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70).

What worked: plain C from the asm shape (four of four 40-word entries first try); find the class
from the neighbours and the field offsets in the header; a twin function already matched is the
best template.
