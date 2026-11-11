# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 120` (copy cands2/metamap/apply/guard/dumpasm/slot from
worker_tools/rename15 or build/rename15, set R). "The PS2 layer" is alchemy_23DC20..261EF0
(handbook 2.9); the igPsx2* classes in alchemy_1911B0 are not in it and are fair game.

Open targets, in order
1. Rows from rename15, one try each: `igPsx2ImageConvert::vfunc64`/`vfunc68` (registers only;
   blocks build/rename15/t1b.txt), `igPsx2VisualContext::vfunc100` (relocation only: the 1/255
   literal is `D_0046E6D4`; see how vfuncA8 of igPsx2VertexArray1_1 scores), `igTextureInfo::
   vfunc58` (one delay slot; t4.txt).
2. `func_001C5980` (blend lists of igPsx2VertexArray1_1; draft t5.txt at 129 diffs, unstudied:
   check where the igRef releases sit against instantiateFromPool before trying again).
3. Next rename batch (one re-split + full build): igPsx2VertexStream 0x58 and igVertexStream 0x58
   (a1 a record: words 0x0, 0x4, 0xC read, 0x8, 0x10, 0x14 written; needs a struct), igPsx2
   VisualContext 0xB8 `(int id)` (stores `_368`, picks a render buffer), 0x2AC (reads `_timer`
   0x38 slots 0x5C/0x6C through dptofp; return type to read).
4. func_001B3F80 (CLUT upload: `igPsx2ClutSlot::_04` is not an igObject ref but a record with a
   bool at 0x1C and a word at 0x14; func_00240870/func_0025F770/func_002603A0 need prototypes),
   func_001A19B0; then the alchemy_1027D0 rows (igGeometryAttr1_5 vfunc8C/90/A0,
   igTextureAttr::vfunc8C), one try each.

What worked (rename15: 3 of 7 tried exact)
- A branch whose taken side the target lays out first: write that side first
  (`if (context) {...} else {...; return 0;}` in igPsx2ParticleArray::vfunc68).
- Two for-loops in the two arms of an if: declare each counter in its own `for` (a shared
  counter initialised up front moves the zeroing and the loop entry).
- A slot rename that changes a helper's prototype (func_001DCC60) breaks every other caller:
  grep the helper first and rename those slots in the same batch (0x2C0 came along here).
- Changing config/symbol_addrs.txt after configure has started needs another configure; the
  first build still printed OK with a stale vtable name. If try.sh's configure re-splits, the
  functions its blocks replace land in asm/matchings and the gates then fail on their
  INCLUDE_ASM: `py -3 build/rename15/missing.py --move` puts them back.

Skip
- igCapabilityManager::vfunc58 (row: `.data` tables copied to the stack); func_00114110;
  igRef/igStringRef destructor copies (func_00116670..); func_00103A30; igVec*MetaField
  vfuncDC; vtable-writing ctors/dtors and instantiateVtable; func_001B0420; igVec `__as__`;
  func_001DB710/func_001DB7E0; func_001ADB90..func_001ADDC0.
Rows: hard-functions.md `igPsx2ImageConvert::vfunc64`, `vfunc100`, `igTextureInfo::vfunc58`; log "## rename15".
