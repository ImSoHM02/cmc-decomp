# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 120` (copy apply/guard/dumpasm/cands2/metamap/missing/rep from
build/alch282 or build/rename15 and set R). "The PS2 layer" is alchemy_23DC20..261EF0 (handbook
2.9); the igPsx2* classes in alchemy_1911B0 are not in it and are fair game.

Open targets, in order
1. The alchemy_1027D0 rows, one try each: igGeometryAttr1_5 vfunc8C/vfunc90,
   igTextureAttr::vfunc8C (not tried yet); vfuncA0 is at 30 diffs (row, block
   build/alch282/t10.txt in alch282's worktree: copy it if you continue).
2. Next by size in 1911B0: func_001ABF80, vfunc408/vfunc410 of igVisualContext,
   igPsx2ParticleArray::vfunc48, igVertexArray2Helper::vfuncB4, igGeometryAttr1_5::vfunc58.
3. igPsx2ImageConvert::vfunc64/68 (registers only; four spellings tried, row has the next idea:
   the else loop written first). Low value.
4. igPsx2VisualContext::vfunc100: blocked on a split question (its 1/255 literal sits in a
   second `.lit4` pool, 0x46E6D0.., not vfuncA8's 0x46E69C; row). Orchestrator call.
5. Rename batch still queued (rename15 hand-off): igPsx2VertexStream/igVertexStream 0x58,
   igPsx2VisualContext 0xB8 and 0x2AC.

What worked (alch282: 5 of 7 tried exact)
- Shared `return NULL;` after `if {loop} else {loop}`: the first exit's `b` takes the
  `move v0,zero` into its delay slot and the join leaves the loop branch slot empty.
- `igRef<T>::instantiate(pool)` for "release old, then store instantiateFromPool" (igref2).
- Switch case chains: MWCC tests the labels in reverse source order (func_001A19B0).
- A local `T* p = slot->_ref;` when the target stores a byte through it and then reads
  another field without re-reading the pointer.
- igPsx2ClutSlot word 0x4 is `igRef<igClut>` (struct at the top of 1911B0).
- try.sh piped into `head` can die before restoring the source: redirect to a file, then
  tail it. If `build/try/UNIT.c.orig` is left, `git checkout` the source and delete it.

Skip
- igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef destructor copies
  (func_00116670..); func_00103A30; igVec*MetaField vfuncDC; vtable-writing ctors/dtors and
  instantiateVtable; func_001B0420; igVec `__as__`; func_001DB710/func_001DB7E0;
  func_001ADB90..func_001ADDC0.
Rows: hard-functions.md `igPsx2ImageConvert::vfunc64`, `vfunc100`; log "## alch282".
