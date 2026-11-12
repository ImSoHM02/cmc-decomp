# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch423)
Scripts: `build/alch423/` (alch421's .py with R set in apply.py and guard.py; `mkec.py` and
`mkv60.py` make variants of a block; opdiff.py reads `build/try/UNIT.chk`; filter its output with
`grep -v "jal \|^== \|NAME+0x"`: the rest of the lines are relocation names and branch offsets).
One try ~30-60 s. Blocks start with `//== NAME`.

Done in alch423 (matching-log "## alch423")
- igEnvironmentMapShader2 `vfuncB8` (alchemy_1DDC30, 320 bytes): exact, first build. A raw
  `igAttrList*` released with `igObjectRef::release` right after the two list appends and used after.
- igVertexArray2Helper `vfuncEC` (alchemy_1911B0, guarded, block `build/alch423/ec7.txt`): the float
  loop written out with `q = (unsigned char)q;` / `(unsigned short)q;` after the unsigned appends;
  now functionally equivalent and one instruction short (the target's second `andi s5,0xff` at the
  join after `shift = 2`). Tried: `size * 8` twice, `shift + isSigned > bits`, `exponent` first (worse).
- igEventTracker `vfunc60` (guarded, block `build/alch423/v60c.txt`): grow test through
  `_eventRecords->getCount()` gives setCapacity's `_count` re-read; 1092 of 1093, equiv OK.
  Left: v0/v1 swap and an unfilled delay slot in the grow test (3 spellings, no change), and the
  alignment varint on a pointer copy (row item 1).

Open targets, in order
1. igEventTracker `vfunc90` (1176, the formatter; returns `int`), per alch416's notes in the log.
   Not started: needs a whole lane.
2. vfuncEC's last `andi` (row: inline helper or dump next).
3. vfunc60's grow-test register swap and item (1) (row).
4. igEventRecord field retype to `const char*` waits for the constructors' signature batch
   (proposed-names, alch423): the `int` parameters are in their mangled names.
Skip: the alch423 brief's skip list; allocator family; func_00155FA0, func_00157810.
