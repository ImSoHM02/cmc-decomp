# alch252 chain hand-off (after alch298)
Scripts: `build/alch298/` (apply.py, guard.py, sh.py, sh2.sh, cands2.py, rowcheck.py, fbits.py,
vdiff.py, mk_apply.py, mv1.py, mv2.py, docs298.py; blocks t1-t11). Copy only the .py/.txt/.sh
files; set `R` in apply.py, guard.py, sh.py, rowcheck.py, mv1.py, mv2.py and docs298.py, one file
at a time. rowcheck.py's `units` now lists alchemy_1169E0 and alchemy_1DDC30.
`sh2.sh NAME...` prints a function's asm without nops and frame lines (quick triage).

Done in alch298 (exact, bare, gates 4/4): igMediaFile::vfunc74, func_00170EE0,
igStructMetaField::vfuncDC, func_001713F0, igPsx2File::vfunc9C, func_00154050, func_00154220,
func_0022BAE0.
Levers that worked:
- `table->_records[index]._key` written out at every use (a `record` pointer local swapped the
  `addu` operands: target index*0x90 + table).
- igNamedPoolTable and its record struct now sit above func_00154050 in 1169E0 (moved, so code
  before the old place can use them).
- `*remainder = D_00473FF0 = dividend - quotient * divisor;` (store of the value, no reload).
- `unsigned long` is 64-bit here (ld/sd, __udivdi3).

Open targets, in order
1. Untried candidates from `cands2.py 200` through `rowcheck.py` at 48 bytes and up, skipping
   the lists below: func_00204AB0/func_00204CE0 (traversal node with fields 0x30/0x34/0xB0/0xB4:
   find its class first), func_0020CB10, func_00208650, func_00209660, func_0020BA80,
   func_00219930, igMemoryRefMetaField::vfuncA0, igPsx2EnvironmentMapShader::vfuncAC,
   igThread::vfunc58 (igPsx2Thread), func_0015E780; then 60+ bytes.
2. igGroup::__ct (1DDC30): needs `igGroup();` in igGroup.h (implicit igNamedObject/igNode ctors
   look inlined: vt, _name, vt, 0xC, 0x10, vt, 0x1C); batch it with another header edit.
3. func_0015D390 and func_00160E40 as a pair (igRef by value; not tried this lane).
4. func_0013B800 (46 diff, row), igArenaMemoryPool::vfunc140 (9 diff, new row; same puzzle as
   the two vfunc164 rows: solve the three together).
5. igTransformSequence1_5 vfunc84/vfunc80 (row 19), func_00166020 and friends (rows).
Need renames first (proposed-names alch298): igRef<T> out-of-line dtors and operator=, vtable
ctors (func_00185920, func_0018AC00, func_00185940, func_0018AC40, func_0013F440), igMediaFile/
igPsx2File vfunc84/vfunc8C, igThread vfunc94, igIGBFile vfunc80 (igDirEntry slot 0x94 takes one
argument); plus alch296's queue (igCallStackTracer vfunc60/64, func_00136720, func_00134CD0).
Skip: rename20/alch288 lists (git show 3f7a81f4:handoff/alch252.md), primitive MetaField vfuncDC
(row: igIntMetaField's), func_0016AF50/B220, func_0015FAE0, vfunc164 pair, func_0013DD90/DE50,
pool manager, quicksort.
Rows to read: hard-functions `vfunc140__17igArenaMemoryPoolFPv`, `func_0013B800`, row 19.
