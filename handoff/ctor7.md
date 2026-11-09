# ctor7 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor7"; `handoff/ctor6.md` and `handoff/ctor1.md` for the recipe.

## Done (all in `alchemy_1169E0`, each byte-identical on its first full build)
- igDriverDatabase (0x129680): ivt in C; copies 0x129770/0x1297F0 (already named) linked from C.
- igMediaFile (0x123730): ivt in C; copy 0x1237F0 (`__dt__15igRef<7igMedia>Fv`) linked from C.
- igStandardQueue (0x1322C0): ivt in C; 0x132390 is the implicit `__dt__7igQueueFv`, named.
- igIGBFile (0x125EE0): 10 reference members as `igRef<T>` and `_previousResourceFilePath` as
  `igStringRef` (`/* hand: ctor7 */`); ivt in C; copies 0x126050-0x126320 linked from C, named
  (`__dt__11igDirectoryFv`, `__ct__11igDirectoryFv`, `__ct__11igStringRefFv`, `__ct__`s of
  igRef<igMemoryPool/MetaField/MetaObjectList/MetaFieldList/File/ObjectList>). The one exact
  writer (`_alignmentListInFile` release and store, around line 10745) uses `._ptr`.
  0x1263A0 (`__dt__24igRef<15igShortListList>Fv`) keeps its INCLUDE_ASM line.

## Blocked: igTextureCubeAttr (1027D0, 0x105100)
`_cubeImage` as `igRef<igImage>[6]` makes MWCC call `__construct_array` / `__destroy_arr`, which
are `func_00100270` / `func_00100200` in `src/cw/runtime.c` (INCLUDE_ASM) and are called by that
name from five game units, so the link fails. Needs the orchestrator to name 0x100270
`__construct_array` and 0x100200 `__destroy_arr` (check that game C calling `func_` names still
links through cc.py's stub alias). After that: drop the INCLUDE_ASM lines of 0x105200, 0x105280,
0x105300 (`__dt__13igTextureAttrFv`), keep 0x105460 and 0x1054E0 (`__ct__15igRef<7igImage>Fv`;
game_317E20 calls both by `func_` name), and `func_00114410` reads `_cubeImage[i]._ptr`.
Script: `build/ctor7/tc_src.py`, names `build/ctor7/tc_syms.txt`.

## Next
1. igTextureCubeAttr once the runtime names exist.
2. igDirectory's own ivt (1169E0, asm): check whether it calls the newly named
   `__ct__11igDirectoryFv`/`__dt__11igDirectoryFv` out of line.
3. Other asm ivts in 1169E0 (igLocationTable, igExternal*Entry, igEventTracker, the memory pools,
   igPsx2File) have no INCLUDE_ASM copies after them; check each for out-of-line calls first.

## Scripts (build/ctor7/)
`fb.sh` full build, `syms.py SPEC`, `ivt_src.py CLASS UNIT DROPS...` (ivt body + INCLUDE_ASM drops),
`igb_src.py`, `tc_src.py`, `waitfor.sh FILE PATTERN SECONDS`.
A header change to igIGBFile.h rebuilds about 170 objects (about 4 minutes).
