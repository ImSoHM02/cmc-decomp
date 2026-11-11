# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch377)
Scripts: `build/alch377/` (apply.py, guard.py, addrow.py, unguard2.py, log377.py with R set;
combine.py, chkdiff.py). One try of the unit takes about 60-90 s; score several blocks per try.
Blocks: e68*.txt (igElfFile vfunc68), d60.txt (igObjectDirEntry vfunc60), fc0*.txt
(func_00170FC0), i6c.txt (igIGBFile vfunc6C, done). Guarded callees need prototypes above the
function, or the full build fails while the base object scores exact (i6c's first try).

Done in alch377 (matching-log "## alch377")
- igIGBFile vfunc6C (0x14BD70, 1520 bytes): exact, bare.
- igElfFile vfunc68: guarded at 41 diff (row). Blocked by the slot 0x6C signature: the target
  passes a fourth argument (t1 = 0); proposed in docs/proposed-names.md (alch377). After that
  rename, try loop 2 without the `info` local.
- igObjectDirEntry vfunc60: written from igMemoryDirEntry::vfunc60 (its matched twin), guarded
  at 77 diff (row): the return's re-read of `_data[i]` is merged with the loop's entry.
- func_00170FC0: 160 diff after two tries (fc0.txt, fc0b.txt), left INCLUDE_ASM; s-register
  order and block layout both off.

Avoid: igArenaMemoryPool vfunc1A0 (its mangled name is `Fv`, but it takes (address, size):
proposed rename first); func_00160060's helper returning `int` (106 diff, worse than the
guarded `short` helper at 35).

Open targets, in order
1. igObjectDirEntry vfunc60 (row's next step), then func_00173C80 (func_00170FC0's igResult
   twin with IG_REPORT_WARNING sites), func_0016F880, func_0016ED50 (arena chunk checks; use
   igArenaChunk::total()/links() from igArenaMemoryPool.h).
2. igCallStackTracer vfunc68, func_00154A70, func_00155180 (large).
3. igPsx2File vfunc54 (two jump tables), igArenaMemoryPool vfuncF0, igMallocMemoryPool
   vfuncD4/vfuncE4; func_00160060 with a `short&` out-parameter helper (one try).
4. func_00135FF0, func_00136910, func_0015E830.
Read: hard-functions rows for igElfFile vfunc68 and func_00160060.
