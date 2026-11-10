# alch252 chain hand-off (after rename8)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, apply.py and guard.py from
`worker_tools/alch275/`; fix the hard-coded worktree path `R` first). Bare INCLUDE_ASM:
`apply.py UNIT BLOCKS`. A guarded body: run the gates, then
`bash tools/unguard_loop.sh UNIT build/<lane>/report.json`.

rename8 (exact, linked in place, alchemy_1169E0): `igArenaMemoryPool::vfunc70`,
`igObjectDirEntry::vfunc78`, `func_0013E070`, `func_0013F270`, `func_0014CD10`, `func_0015F840`.
Slot 0x80 of the igMemoryPool family is now `igResult vfunc80(bool)`, slot 0x78 of the
igDirEntry family `void vfunc78(igIGBFile*)`. Details: docs/matching-log.md "## rename8".

Open targets, in order
1. `func_0014D280` (1169E0, 40 words, not tried): an object with a count at 0x8, an int at 0xC
   passed to its slot 0x78, a data list at 0x10 grown through `func_0013A370` when 5*count >=
   its count, and two string tables at 0x18/0x1C set up through `func_0016C4C0/4D0/4E0`. Find
   the class first (vtable that holds it, or its callers).
2. `igMemoryDirEntry::vfunc78` (1169E0, 0x151950): now has its file argument; reads the file's
   0xB8 list by `_index`-like field 0x28, tests `func_00160B00(obj, igRefMetaField::_Meta)`,
   then slot 0xC8 with a divide. Larger; start from the m2c draft.
3. Rest of the 40-word entries of alchemy_1169E0 onward (`func_00153EF0` is a vtable-writing
   constructor: skip).
4. `igMediaFile::vfunc7C` (row): check igMedia slot 0x68's real signature in its overrides
   before more load-order forms.
5. `func_001DB710`/`func_001DB7E0` (row): IR dump around the asm operands, or leave them.

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64, igStringTable::vfunc54,
igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0, func_0013E110, func_00205670,
func_0022B160, func_0015BE60, func_00161F10, func_00156E70).

What worked: plain C from the asm shape; a register swap of two loop locals came out with a
declaration list in the swapped order and the assignments in load order (alch111 ruling); an
`a || b` return into an int gives an `andi 0xFF`: write `result = a; if (!result) result = b;`.
For a constant in an argument register with no visible reason, check the callee's arity.
try.sh can hit a transient file lock: compare and delete `build/try/UNIT.c.orig`, then rerun.
