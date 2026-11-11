# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch343)
Scripts: `build/alch343/` (apply.py, guard.py, combine.py with R set; blocks r1-r3.txt, t73b.txt,
log343.txt). One try of the unit takes about 40 to 70 s; score several functions per run.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000 100 256` (smallest first).

Done in alch343 (exact, bare): igAliasMemoryPool::vfunc80, func_0014B0F0, func_00148290,
func_001473B0. See matching-log "## alch343".

What worked: `enable == false` / `enable == true` for a bool masked once with `andi 0xFF` and
tested twice; `x > -1` for `slti at, x, 0` + `bnez`; `buf[j++]` three times where `buf[j]`,
`buf[j + 1]`, `buf[j + 2]`, `j += 3` gets strength-reduced into a pointer; C89 declarations,
declared last gets the lower s-register. IGB file functions have twins next to each other
(func_0014B300 for 0014B0F0, func_00148090): use them as templates.

Open targets, in order
1. Untried candidates: func_001475F0 (meta objects from D_00470910+0x28 held in an igRef, a
   select `list ? list->_count : 0`), func_0014A9B0, igExternalDirEntry vfunc9C,
   igMetaField vfuncE0, igCompoundMetaField vfuncDC, func_0013EFD0, igAliasMemoryPool vfunc180,
   func_00148BB0, func_00139D80, igMediaFile vfunc70, func_00147CC0, func_0015BF90.
2. func_001575E0 (record array of 40 x 0x90 bytes at +0x14, flags at +0x88; type unknown).
3. Rows: igCallStackTable::vfunc68 (registers), func_00147840 (registers), func_0015DCC0
   (one idea left: `_offset` read before the `_isRunTime` branch). Not tried this lane.
Skip: func_0013D250, func_00135590, func_00147B10, func_0015F2C0, func_0012B170,
func_0013E300/func_0013E5B0, the igDriverDatabaseEntry family, every hard-functions row not named.
