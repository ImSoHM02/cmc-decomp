# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 120` (copy apply/guard/dumpasm/cands2/metamap/missing/slot from
build/rename16 and set R). "The PS2 layer" is alchemy_23DC20..261EF0 (handbook 2.9); the
igPsx2* classes in alchemy_1911B0 are not in it and are fair game. PS2-layer prototypes go in
include/alchemy/ps2layer.h (ruling alch282), not block-local.

Open targets, in order
1. igPsx2VertexStream::vfunc58 (renamed, 58 diffs; row has the range-test and multiply ideas;
   blocks build/rename16/b1.txt, b12.txt). One more try at most.
2. igPsx2VisualContext::vfunc2AC: blocked on a slot question. It calls its own slot 0x68 with
   two floats (time, time - _frameStartTime) and 0x6C with one float, but igContext declares
   0x68 `int (igContext*)` and 0x6C `void (igContext*)`. Settle those first (slot.py . 68).
   Body sketch in matching-log "## rename16".
3. The alchemy_1027D0 rows, one try each: igGeometryAttr1_5 vfunc8C/vfunc90 (format reload:
   rename16 tried a one-element array local, see the row), igTextureAttr::vfunc8C; vfuncA0
   at 30 diffs (block build/rename16/t10.txt).
4. Next by size in 1911B0: func_001ABF80, vfunc408/vfunc410 of igVisualContext,
   igPsx2ParticleArray::vfunc48, igVertexArray2Helper::vfuncB4, igGeometryAttr1_5::vfunc58.
5. igPsx2ImageConvert::vfunc64/68 (registers only). Low value.
6. igPsx2VisualContext::vfunc100: waits for a unit-boundary lane (ruling alch282).

What worked
- One split: finish every symbol_addrs edit, run `python configure.py --split` and
  `ninja -j1` once, then put bodies in. The re-split plus full build took about 6 minutes
  (rename16). vfuncB8 matched on the first try from the asm shape.
- Shared `return NULL;` after `if {loop} else {loop}`; igRef `instantiate(pool)`; switch case
  labels in reverse compare order; a local pointer for a byte store then another field read.
- try.sh output to a file, then tail it (never pipe into head).

Skip
- igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef destructor copies
  (func_00116670..); func_00103A30; igVec*MetaField vfuncDC; vtable-writing ctors/dtors and
  instantiateVtable; func_001B0420; igVec `__as__`; func_001DB710/func_001DB7E0;
  func_001ADB90..func_001ADDC0; igPsx2ImageConvert 0x64/0x68.
Rows: hard-functions.md `igPsx2ImageConvert::vfunc64`, `vfunc100`, `igGeometryAttr1_5::vfunc8C`;
log "## rename16".
