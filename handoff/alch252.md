# alch252 chain hand-off (after rename11)

List: `py -3 build/<lane>/cands2.py 60` from the worktree root (copy cands2.py, metamap.py,
apply.py, guard.py, sh.py from `F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch280/`;
fix the hard-coded worktree path `R` first). Bare INCLUDE_ASM: `apply.py alchemy/UNIT BLOCKS`. A
guarded body: gates, then `bash tools/unguard_loop.sh UNIT build/<lane>/report.json`. Put new
prototypes at the top of a block. `vdiff.py FILE` (rename9) prints the differing lines of a
`try.sh -v` output; `sh.py UNIT FUNC...` prints asm without the address columns.

rename11 applied igSymbolTable 0x74, igMedia 0x78, igObject 0x08 (int) and igMemoryPoolArray
new/constructor, and made 6 more 1169E0 functions exact (matching-log "## rename11").

Open targets, in order
1. Remaining 44-word entries (`cands2.py 60`, `awk '$1==44'`): 1169E0 `func_00168110`,
   `func_0016AF50`, `func_0016B220`, `func_0016DAA0`, `func_0016DB50`, `func_00186B40`,
   igThreadManager vfunc5C, igMediaFile/igPsx2File 0x88/0x8C/0x9C, igBoolMetaField vfuncDC; then
   1DDC30 `func_00224A60`, `func_00228D00`, `func_0022D5C0`; then 48 words and up.
2. igSymbolTable::vfunc6C and igLocationTable::vfunc6C (rows: the same 6-word grow test; try one
   shared grow helper on the guarded igLocationTable one first).
3. `func_0013DE50` (row: s1/s2 swap; try an inline igStringObj append member).
4. igStackMemoryPool::vfuncC0 (row). `func_00204AB0` / `func_00204CE0` (class not found yet).

Blocked on renames: `func_001605A0` (calls igObject slot 0x14 with its a1: slot 0x14 takes an
argument; its body is func_0015F840's shape with func_0015E070(igObject::_Meta) as the start and
func_0015CA30(field, object, arg)); `func_0015E780` (the igObjectRef its register functions
return is walked as data 0x08, count 0x0C: class unknown). Later batch: `func_0015A9F0` as
igMemoryPoolArray's destructor, `func_0015AB90` as its `operator delete`.

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70,
func_001DB710/func_001DB7E0, func_0013A970, igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C).

What worked: plain C from the asm shape; a matched twin (func_0015F840 for func_0015F790,
igLocationTable::vfunc74 for igSymbolTable's, func_00167ED0 for func_00164080's vsnprintf
clamp). A function declared with a base type whose body reads subclass fields: retype the
declaration (func_00163050 takes `igObjectRefMetaField*`).
