# alch252 chain hand-off (after alch292)
Scripts: `build/alch292/` (apply.py, guard.py, sh.py, cands2.py, slot.py, mk_apply.py, vdiff.py;
docs292.py/docs292b.py as doc-edit models). Copy only the .py/.txt files and set `R` in apply.py,
guard.py and sh.py by hand, one file at a time. Write block files with the Write tool. List
candidates with `py -3 build/<lane>/cands2.py 200`.

Done in alch292 (all bare, applied in place): igTransformSequence::vfunc80, igPluginHelper::vfunc24,
func_001FFF80 (igAnimationState local time).
Levers that worked:
- `v.set(1.0f / s[0], 1.0f / s[1], 1.0f / s[2])` for three loads then three divides (vfunc80).
- A by-value `igRef<T>` parameter on a pure slot with no implementation (igLibraryLoader 0x58): the
  caller's temporary re-reads the pointer before the 23-bit test, which a named local can't give.
  Needs a ruling. The open row igInterpretedShaderProcessor::vfunc58 has the same release shape.
- Running-value locals: `float scaled = (unsigned int)(t >> 18); scaled *= k;` and
  `long x = c << 18; x += bias;` (func_001FFF80).

Open targets, in order
1. func_0016C7D0 (38 diffs, row; block `build/alch292/b3.txt`): only a v0/v1 swap in the capacity
   test. Try an igDataList grow inline in the header (batch it with other header edits).
2. igStringTable::vfunc58 (58 diffs, block in `build/rename22/t7.txt`, not retried).
3. igTransformSequence1_5 vfunc80/vfunc84: blocked (row): they read a float through `%gp_rel`
   (D_0046E6DC 57.29578, D_0046E6E8), which `-sdatathreshold 2` can't produce. Wait for a ruling.
4. Bare candidates: func_0018AD20 (fills a stack-bounds record from a local's address,
   0x30000 below it; struct unknown), func_00134CD0, vfunc5C igEventTracker, vfunc60
   igCallStackTracer/igIGBFile, vfuncC8 igCompoundMetaField; the 56s: func_0011F6F0, func_00136720,
   func_0013A0B0, func_0013B800, func_0015D390, func_0015E580, func_00160850, func_00160E40,
   func_00166020, func_00166EC0, func_00166FA0, func_00169100, func_00170EE0, func_00180900,
   func_00185AC0, func_00185D60, vfunc140 igArenaMemoryPool, vfunc74 igMediaFile.
5. Waiting on a rename (proposed-names rename22): igSymbolTable 0x64, igMetaField 0xD8 (vfuncE4),
   igEventTracker 0x94.
Skip: rename20's list (see git history), func_0016AF50/B220, func_0015FAE0 (row), the vfunc164 pair,
func_0013DD90/func_0013DE50 (rows), pool manager, quicksort.
Rows to read: hard-functions `func_0016C7D0`, `vfunc80__22igTransformSequence1_5...`,
`vfunc58__28igInterpretedShaderProcessor...`.
