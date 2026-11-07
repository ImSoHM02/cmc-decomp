# Vtables that still differ (unguard1, 2026-11-08)

A class's `getMeta` is its key function: defining it makes MWCC emit the class's vtable. While
the C vtable differs from the original's, `tools/cc.py` finds no address for it and the
`getMeta` stays behind `NON_MATCHING` (`tools/unguard_loop.sh` keeps it there). Fixing a class's
vtable frees its `getMeta`; run `bash tools/unguard_loop.sh UNIT REPORT` afterwards.

unguard1 named every slot function it could prove from the vtables alone (682 lines in
`config/symbol_addrs.txt`, section "Vtable slot names"): 456 non-template vtables in the seven
big Alchemy units, 275 now the same as the original's, 181 still differ. The rows below are
those 181, one per class, from lane unguard1's `build/unguard1/vtfix.py diag` and `vtsum.py`
(compare each C vtable's relocations with the `.word`s of the same label in
`asm/data/alchemy/UNIT_vtables.data.s`, continuing across split `D_` labels inside a vtable).

Slot kinds (C name against the original's):

- missing (631 slots, main kind of 142 vtables): the C names an ancestor's member where the
  original has another function. The class's header lacks the override. Declare it in the
  header, give the function the class's mangled name in `config/symbol_addrs.txt` and in its
  `INCLUDE_ASM`, and split again.
- extra (197 slots, 18 vtables): the C names the class's own member where the original has the
  ancestor's. The header declares an override the original doesn't have; take it out (check
  first that nothing defines or calls it).
- naming (64 slots, 8 vtables): the C names the class's own member, the original a `func_`, but
  unguard1 left it: the `func_` is called by that name from C (`extern "C"`, for example
  `func_00139D60`, `func_001380A0`), its `INCLUDE_ASM` is in a PS2-layer unit (lane alch26), or
  the same function sits in a class and a subclass whose headers disagree (13 functions).
- pure (34 slots, 3 vtables): one side is 0. A base declared pure where the original has a
  function (`igLongTimer`'s eight slots), or the reverse (`igVisualAttribute` 0x58, 0x60).
- other (30 slots, 10 vtables): both sides named and different in another way, such as
  `igGeometryAttr` against `igGeometryAttr1_5`.

Columns: slots differing, then the count per kind (missing / extra / naming / pure / other),
then the first two slots as offset, C name, original name.

| Unit | Class | Slots | missing / extra / naming / pure / other | First slots (offset: C, original) |
|---|---|---:|---|---|
| `alchemy_1027D0` | `igBlendFunctionAttr` | 4 | 0 / 4 / 0 / 0 / 0 | 0x64: `vfunc64__19igBlendFunctionAttrFv`, `vfunc64__6igAttrFv`; 0x68: `vfunc68__19igBlendFunctionAttrFv`, `vfunc68__6igAttrFv` |
| `alchemy_1027D0` | `igDepthStateAttr` | 6 | 0 / 6 / 0 / 0 / 0 | 0x5c: `vfunc5C__16igDepthStateAttrFs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__16igDepthStateAttrFv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igGeometryAttr` | 3 | 0 / 0 / 0 / 1 / 2 | 0x58: `vfunc58__6igAttrFP15igVisualContext`, `0x00000000`; 0x68: `vfunc68__6igAttrFv`, `vfunc68__17igGeometryAttr1_5Fv` |
| `alchemy_1027D0` | `igGeometryAttr1_5` | 7 | 1 / 6 / 0 / 0 / 0 | 0x4c: `vfunc4C__8igObjectFv`, `func_00110C20`; 0x5c: `vfunc5C__17igGeometryAttr1_5Fs`, `vfunc5C__6igAttrFs` |
| `alchemy_1027D0` | `igGeometrySetAttr` | 4 | 0 / 4 / 0 / 0 / 0 | 0x5c: `vfunc5C__17igGeometrySetAttrFs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__17igGeometrySetAttrFv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igImageMipMapList` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__23igTObjectList<7igImage>Fv`, `func_00116590` |
| `alchemy_1027D0` | `igLightAttr` | 5 | 0 / 5 / 0 / 0 / 0 | 0x5c: `vfunc5C__11igLightAttrFs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__11igLightAttrFv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igLightStateAttr` | 5 | 0 / 5 / 0 / 0 / 0 | 0x5c: `vfunc5C__16igLightStateAttrFs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__16igLightStateAttrFv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igRenderListAttr` | 5 | 0 / 5 / 0 / 0 / 0 | 0x5c: `vfunc5C__16igRenderListAttrFs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__16igRenderListAttrFv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igTextureAttr` | 5 | 0 / 5 / 0 / 0 / 0 | 0x5c: `vfunc5C__13igTextureAttrFs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__13igTextureAttrFv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igTextureBindAttr` | 2 | 0 / 2 / 0 / 0 / 0 | 0x64: `vfunc64__17igTextureBindAttrFv`, `vfunc64__6igAttrFv`; 0x70: `vfunc70__17igTextureBindAttrFv`, `vfunc70__6igAttrFv` |
| `alchemy_1027D0` | `igTextureCubeAttr` | 5 | 5 / 0 / 0 / 0 / 0 | 0x5c: `vfunc5C__13igTextureAttrFs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__13igTextureAttrFv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igTextureInfo` | 2 | 2 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__6igInfoFv`, `func_001148A0`; 0x58: `vfunc58__6igInfoFv`, `func_00114750` |
| `alchemy_1027D0` | `igVertexBlendMatrixListAttr` | 6 | 0 / 6 / 0 / 0 / 0 | 0x5c: `vfunc5C__27igVertexBlendMatrixListAttrFs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__27igVertexBlendMatrixListAttrFv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igViewportAttr` | 6 | 0 / 6 / 0 / 0 / 0 | 0x5c: `vfunc5C__14igViewportAttrFs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__14igViewportAttrFv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igVisualAttribute` | 2 | 0 / 0 / 0 / 2 / 0 | 0x58: `vfunc58__6igAttrFP15igVisualContext`, `0x00000000`; 0x60: `vfunc60__6igAttrFP15igVisualContext`, `0x00000000` |
| `alchemy_1169E0` | `__internalObjectList` | 2 | 2 / 0 / 0 / 0 / 0 | 0x24: `vfunc24__8igObjectFv`, `func_0014CBC0`; 0x44: `vfunc44__8igObjectFv`, `func_0014CF40` |
| `alchemy_1169E0` | `igAliasMemoryPool` | 30 | 2 / 28 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00152150`; 0x2c: `vfunc2C__8igObjectFv`, `func_00152160` |
| `alchemy_1169E0` | `igArenaMemoryPool` | 23 | 4 / 19 / 0 / 0 / 0 | 0x8: `vfunc08__8igObjectFv`, `func_0017E200`; 0xc: `vfunc0C__8igObjectFv`, `func_0017E320` |
| `alchemy_1169E0` | `igBoolArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igBoolMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igCallStackTracer` | 1 | 0 / 0 / 1 / 0 / 0 | 0x5c: `vfunc5C__17igCallStackTracerFv`, `func_001380A0` |
| `alchemy_1169E0` | `igCharArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igCharMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igCompoundMetaField` | 24 | 24 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0012F210`; 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290` |
| `alchemy_1169E0` | `igContext` | 1 | 0 / 0 / 1 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60` |
| `alchemy_1169E0` | `igDependencyMetaField` | 24 | 24 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0012B160`; 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290` |
| `alchemy_1169E0` | `igDirEntry` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70` |
| `alchemy_1169E0` | `igDirectory` | 2 | 0 / 0 / 0 / 0 / 2 | 0x2c: `vfunc2C__8igObjectFv`, `func_0013B150`; 0x58: `vfunc58__12igObjectListFv`, `vfunc58__27igTObjectList<10igDirEntry>Fv` |
| `alchemy_1169E0` | `igDoubleArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igDoubleMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igDriverDatabase` | 2 | 2 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013C740`; 0x2c: `vfunc2C__8igObjectFv`, `func_0013C8C0` |
| `alchemy_1169E0` | `igElfFile` | 9 | 9 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__13igProgramFileFv`, `func_0017F7A0`; 0x58: `vfunc58__13igProgramFileFv`, `func_0017F800` |
| `alchemy_1169E0` | `igEnumArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igEnumMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igExternalDirEntry` | 3 | 3 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_001459D0`; 0x2c: `vfunc2C__8igObjectFv`, `func_00145A00` |
| `alchemy_1169E0` | `igExternalIndexedEntry` | 2 | 2 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70`; 0x70: `vfunc70__10igDirEntryFv`, `func_00145A40` |
| `alchemy_1169E0` | `igExternalInfoEntry` | 2 | 2 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70`; 0x6c: `vfunc6C__10igDirEntryFv`, `func_00145AB0` |
| `alchemy_1169E0` | `igFloatArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igFloatMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igIGBFile` | 3 | 0 / 0 / 0 / 0 / 3 | 0xc: `vfunc0C__8igObjectFv`, `func_0014B660`; 0x2c: `vfunc2C__8igObjectFv`, `func_0013B150` |
| `alchemy_1169E0` | `igIntArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igIntMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igLongArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igLongMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igLongTimer` | 8 | 0 / 0 / 0 / 8 / 0 | 0x54: `0x00000000`, `func_0018C0B0`; 0x5c: `0x00000000`, `func_0018C1A0` |
| `alchemy_1169E0` | `igMallocMemoryPool` | 24 | 0 / 24 / 0 / 0 / 0 | 0x64: `vfunc64__18igMallocMemoryPoolFv`, `vfunc64__12igMemoryPoolFv`; 0x68: `vfunc68__18igMallocMemoryPoolFv`, `vfunc68__12igMemoryPoolFv` |
| `alchemy_1169E0` | `igMediaFile` | 1 | 0 / 0 / 1 / 0 / 0 | 0x98: `vfunc98__11igMediaFileFv`, `func_00145F30` |
| `alchemy_1169E0` | `igMemoryDescriptorMetaField` | 24 | 24 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_001321A0`; 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290` |
| `alchemy_1169E0` | `igMemoryDirEntry` | 7 | 7 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70`; 0x60: `vfunc60__10igDirEntryFv`, `func_00151410` |
| `alchemy_1169E0` | `igMemoryPool` | 5 | 2 / 0 / 3 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00152150`; 0x2c: `vfunc2C__8igObjectFv`, `func_00152160` |
| `alchemy_1169E0` | `igMemoryRefArrayMetaField` | 19 | 19 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x68: `vfunc68__11igMetaFieldFP8igObject`, `func_0015B180` |
| `alchemy_1169E0` | `igMemoryRefMetaField` | 19 | 19 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x68: `vfunc68__11igMetaFieldFP8igObject`, `func_0015B180` |
| `alchemy_1169E0` | `igMetaField` | 2 | 1 / 0 / 1 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igMetaObject` | 2 | 2 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_0015E0A0`; 0x40: `vfunc40__8igObjectFv`, `func_0015E340` |
| `alchemy_1169E0` | `igObjectDirEntry` | 14 | 14 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70`; 0x2c: `vfunc2C__8igObjectFv`, `func_00160F20` |
| `alchemy_1169E0` | `igObjectRefArrayMetaField` | 22 | 22 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00163010`; 0x2c: `vfunc2C__8igObjectFv`, `func_00162FE0` |
| `alchemy_1169E0` | `igObjectRefMetaField` | 20 | 20 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00163010`; 0x2c: `vfunc2C__8igObjectFv`, `func_00162FE0` |
| `alchemy_1169E0` | `igPluginHelper` | 1 | 1 / 0 / 0 / 0 / 0 | 0x24: `vfunc24__8igObjectFv`, `func_00164970` |
| `alchemy_1169E0` | `igPsx2CallStackTracer` | 2 | 2 / 0 / 0 / 0 / 0 | 0x58: `vfunc58__17igCallStackTracerFv`, `func_00186CC0`; 0x5c: `vfunc5C__17igCallStackTracerFv`, `func_00186D30` |
| `alchemy_1169E0` | `igPsx2File` | 2 | 1 / 0 / 1 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0018C4F0`; 0x98: `vfunc98__10igPsx2FileFv`, `func_00145F30` |
| `alchemy_1169E0` | `igPsx2Folder` | 3 | 3 / 0 / 0 / 0 / 0 | 0x58: `vfunc58__8igFolderFv`, `func_001882B0`; 0x5c: `vfunc5C__8igFolderFv`, `func_001884E0` |
| `alchemy_1169E0` | `igPsx2IopRpcConnection` | 2 | 2 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00189140`; 0x2c: `vfunc2C__8igObjectFv`, `func_00189190` |
| `alchemy_1169E0` | `igPsx2LongTimer` | 13 | 0 / 5 / 8 / 0 / 0 | 0x54: `vfunc54__15igPsx2LongTimerFv`, `func_0018C0B0`; 0x5c: `vfunc5C__15igPsx2LongTimerFv`, `func_0018C1A0` |
| `alchemy_1169E0` | `igPsx2Media` | 3 | 3 / 0 / 0 / 0 / 0 | 0x8: `vfunc08__8igObjectFv`, `func_001896C0`; 0xc: `vfunc0C__8igObjectFv`, `func_001897A0` |
| `alchemy_1169E0` | `igPsx2Semaphore` | 1 | 1 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__11igSemaphoreFv`, `func_0018C030` |
| `alchemy_1169E0` | `igPsx2Thread` | 13 | 2 / 11 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0018AED0`; 0x2c: `vfunc2C__8igObjectFv`, `func_0018BEA0` |
| `alchemy_1169E0` | `igPsx2ThreadManager` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0016DA70` |
| `alchemy_1169E0` | `igRawRefArrayMetaField` | 10 | 10 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x7c: `vfunc7C__11igMetaFieldFv`, `func_00165120` |
| `alchemy_1169E0` | `igRawRefMetaField` | 10 | 10 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x7c: `vfunc7C__11igMetaFieldFv`, `func_00165120` |
| `alchemy_1169E0` | `igRefMetaField` | 8 | 8 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x7c: `vfunc7C__11igMetaFieldFv`, `func_00165120` |
| `alchemy_1169E0` | `igRegistry` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00165810` |
| `alchemy_1169E0` | `igResource` | 1 | 1 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_00168670` |
| `alchemy_1169E0` | `igShortArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igShortMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igStackMemoryPool` | 32 | 2 / 30 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00152150`; 0x2c: `vfunc2C__8igObjectFv`, `func_00152160` |
| `alchemy_1169E0` | `igStandardQueue` | 2 | 2 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_001850D0`; 0x2c: `vfunc2C__7igQueueFv`, `func_00185160` |
| `alchemy_1169E0` | `igStringArrayMetaField` | 20 | 20 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0016A1B0`; 0x2c: `vfunc2C__8igObjectFv`, `func_0016A180` |
| `alchemy_1169E0` | `igStringMetaField` | 20 | 20 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0016A1B0`; 0x2c: `vfunc2C__8igObjectFv`, `func_0016A180` |
| `alchemy_1169E0` | `igStringRefList` | 1 | 0 / 0 / 0 / 0 / 1 | 0x2c: `vfunc2C__8igObjectFv`, `func_0016C2B0` |
| `alchemy_1169E0` | `igStructMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igThread` | 2 | 2 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0018C840`; 0x2c: `vfunc2C__8igObjectFv`, `func_0018BEA0` |
| `alchemy_1169E0` | `igThreadManager` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0016DA70` |
| `alchemy_1169E0` | `igUnsignedCharArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igUnsignedCharMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igUnsignedIntArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igUnsignedIntMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igUnsignedLongArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igUnsignedLongMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igUnsignedShortArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igUnsignedShortMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1169E0` | `igVirtualCFuncMetaField` | 5 | 5 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x68: `vfunc68__11igMetaFieldFP8igObject`, `func_0016E430` |
| `alchemy_1911B0` | `igBlendEquationExt` | 1 | 1 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60` |
| `alchemy_1911B0` | `igContextExt` | 1 | 1 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60` |
| `alchemy_1911B0` | `igCustomStateCollection` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__12igObjectListFv`, `vfunc58__30igTObjectList<13igCustomState>Fv` |
| `alchemy_1911B0` | `igDecalExt` | 1 | 1 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60` |
| `alchemy_1911B0` | `igDisableExt` | 1 | 1 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60` |
| `alchemy_1911B0` | `igExternalImageEntry` | 4 | 4 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0019EBE0`; 0x2c: `vfunc2C__8igObjectFv`, `func_00145A00` |
| `alchemy_1911B0` | `igFileImage` | 2 | 2 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_001A2750`; 0x40: `vfunc40__8igObjectFv`, `func_001A34B0` |
| `alchemy_1911B0` | `igFileImagePng` | 4 | 4 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_001B0430`; 0x40: `vfunc40__8igObjectFv`, `func_001A34B0` |
| `alchemy_1911B0` | `igGenericCapabilityManager` | 1 | 0 / 1 / 0 / 0 / 0 | 0x58: `vfunc58__26igGenericCapabilityManagerFv`, `vfunc58__19igCapabilityManagerFv` |
| `alchemy_1911B0` | `igImage` | 2 | 2 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_001A2750`; 0x40: `vfunc40__8igObjectFv`, `func_001A34B0` |
| `alchemy_1911B0` | `igMemoryImage` | 2 | 2 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_001A2750`; 0x40: `vfunc40__8igObjectFv`, `func_001A34B0` |
| `alchemy_1911B0` | `igMultiTextureExt` | 1 | 1 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60` |
| `alchemy_1911B0` | `igParticleArray` | 1 | 1 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_001A5A90` |
| `alchemy_1911B0` | `igPointSpriteExt` | 2 | 1 / 1 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60`; 0x68: `vfunc68__16igPointSpriteExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2BlendEquationExt` | 2 | 1 / 1 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60`; 0x68: `vfunc68__22igPsx2BlendEquationExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2DecalExt` | 2 | 1 / 1 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60`; 0x68: `vfunc68__14igPsx2DecalExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2DisableExt` | 2 | 1 / 1 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60`; 0x68: `vfunc68__16igPsx2DisableExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2Image` | 11 | 11 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_001B7070`; 0x40: `vfunc40__8igObjectFv`, `func_001A34B0` |
| `alchemy_1911B0` | `igPsx2MultiTextureExt` | 2 | 1 / 1 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60`; 0x68: `vfunc68__21igPsx2MultiTextureExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2ParticleArray` | 9 | 9 / 0 / 0 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_001BEFC0`; 0x48: `vfunc48__8igObjectFv`, `func_001BEE70` |
| `alchemy_1911B0` | `igPsx2PointSpriteExt` | 15 | 15 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60`; 0x68: `vfunc68__16igPointSpriteExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2ScissorExt` | 2 | 1 / 1 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60`; 0x68: `vfunc68__16igPsx2ScissorExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2UserUCodeExt` | 2 | 1 / 1 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60`; 0x68: `vfunc68__18igPsx2UserUCodeExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2VertexArray1_1` | 9 | 3 / 2 / 4 / 0 / 0 | 0x2c: `vfunc2C__8igObjectFv`, `func_001C5840`; 0x48: `vfunc48__8igObjectFv`, `func_001C6400` |
| `alchemy_1911B0` | `igPsx2VertexArray2` | 1 | 1 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__14igVertexArray2Fv`, `func_001C79D0` |
| `alchemy_1911B0` | `igPsx2VertexStream` | 4 | 4 / 0 / 0 / 0 / 0 | 0x38: `vfunc38__8igObjectFv`, `func_001C7CF0`; 0x58: `vfunc58__14igVertexStreamFv`, `func_001C84F0` |
| `alchemy_1911B0` | `igPsx2VisualContext` | 53 | 5 / 11 / 37 / 0 / 0 | 0x8: `vfunc08__8igObjectFv`, `func_001B41C0`; 0x20: `vfunc20__8igObjectFi`, `func_001B41D0` |
| `alchemy_1911B0` | `igScissorExt` | 1 | 1 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60` |
| `alchemy_1911B0` | `igTrackedElementMetaField` | 24 | 24 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00196BC0`; 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290` |
| `alchemy_1911B0` | `igUserUCodeExt` | 1 | 1 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__9igContextFi`, `func_00139D60` |
| `alchemy_1911B0` | `igVertexArray` | 1 | 0 / 0 / 0 / 0 / 1 | 0x60: `vfunc60__13igVertexArrayFUi`, `vfunc60__20igPsx2VertexArray1_1FUi` |
| `alchemy_1911B0` | `igVertexArray1_1` | 23 | 1 / 0 / 0 / 21 / 1 | 0x4c: `vfunc4C__8igObjectFv`, `func_001A7710`; 0x54: `0x00000000`, `func_001A76A0` |
| `alchemy_1911B0` | `igVisualContext` | 17 | 3 / 0 / 2 / 0 / 12 | 0x8: `vfunc08__8igObjectFv`, `func_001AE1B0`; 0x20: `vfunc20__8igObjectFi`, `func_001AEB70` |
| `alchemy_1911B0` | `igVisualContextCapabilityManager` | 1 | 0 / 1 / 0 / 0 / 0 | 0x58: `vfunc58__32igVisualContextCapabilityManagerFv`, `vfunc58__19igCapabilityManagerFv` |
| `alchemy_1C9820` | `igMatrix44fMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1C9820` | `igVec2fMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1C9820` | `igVec3fMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1C9820` | `igVec4fArrayMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1C9820` | `igVec4fMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1C9820` | `igVec4ucMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x3c: `vfunc3C__8igObjectFv`, `func_0015D290`; 0x94: `vfunc94__11igMetaFieldFv`, `func_0015CAC0` |
| `alchemy_1DDC30` | `igActor` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igAnimationCombiner` | 1 | 1 / 0 / 0 / 0 / 0 | 0x40: `vfunc40__8igObjectFv`, `func_001FE1D0` |
| `alchemy_1DDC30` | `igAnimationCombinerList` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__36igTObjectList<19igAnimationCombiner>Fv`, `func_002383C0` |
| `alchemy_1DDC30` | `igAnimationDatabase` | 2 | 2 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__6igInfoFv`, `func_001FFA50`; 0x58: `vfunc58__6igInfoFv`, `func_001FF4D0` |
| `alchemy_1DDC30` | `igAttrSet` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igAttrStackManager` | 2 | 2 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00200350`; 0x24: `vfunc24__8igObjectFv`, `func_00200440` |
| `alchemy_1DDC30` | `igBillboard` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igBlendMatrixSelect` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igCamera` | 2 | 2 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igCommonTraversal` | 2 | 2 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00207610`; 0x54: `vfunc54__11igTraversalFv`, `func_00207D60` |
| `alchemy_1DDC30` | `igCompileTraversal` | 4 | 4 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_0020BD50`; 0x54: `vfunc54__11igTraversalFv`, `func_0020C350` |
| `alchemy_1DDC30` | `igCompiledGraph` | 4 | 4 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x28: `vfunc28__8igObjectFv`, `func_0020DC00` |
| `alchemy_1DDC30` | `igEnvironmentMapShader2` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002103A0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igFrustCullTraversal` | 2 | 2 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00212CD0`; 0x54: `vfunc54__11igTraversalFv`, `func_00207D60` |
| `alchemy_1DDC30` | `igGeometry` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igGroup` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igHashedUserInfo` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igIniShaderFactory` | 3 | 3 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__15igShaderFactoryFv`, `func_0021B290`; 0x58: `vfunc58__15igShaderFactoryFv`, `func_002158F0` |
| `alchemy_1DDC30` | `igInterpretedShader` | 6 | 6 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00226730`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igInterpretedShaderData` | 1 | 1 / 0 / 0 / 0 / 0 | 0x40: `vfunc40__8igObjectFv`, `func_00226D90` |
| `alchemy_1DDC30` | `igInterpretedShaderProcessor` | 1 | 1 / 0 / 0 / 0 / 0 | 0x58: `vfunc58__17igShaderProcessorFP14igSimpleShader`, `func_0021CD30` |
| `alchemy_1DDC30` | `igIntersectTraversal` | 1 | 1 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_0021CE30` |
| `alchemy_1DDC30` | `igLightSet` | 2 | 2 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_0021EAE0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igLightStateSet` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_0021EC90`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igModelViewMatrixBoneSelect` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igMorphInstance` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igMultiTextureShader` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00226550`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igNode` | 2 | 1 / 0 / 1 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igOverrideAttrSet` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igPlanarShadowShader` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00222B10`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igPsx2EnvironmentMapShader` | 9 | 9 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00235180`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igSceneInfo` | 1 | 1 / 0 / 0 / 0 / 0 | 0x58: `vfunc58__6igInfoFv`, `func_00224B10` |
| `alchemy_1DDC30` | `igShader` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00226550`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igShader2` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00226730`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igShaderData` | 1 | 1 / 0 / 0 / 0 / 0 | 0x40: `vfunc40__8igObjectFv`, `func_00226D90` |
| `alchemy_1DDC30` | `igShaderInfo` | 2 | 2 / 0 / 0 / 0 / 0 | 0x54: `vfunc54__6igInfoFv`, `func_00227060`; 0x58: `vfunc58__6igInfoFv`, `func_00227140` |
| `alchemy_1DDC30` | `igSimpleShader` | 6 | 3 / 3 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00226730`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igSorter` | 1 | 1 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_00228ED0` |
| `alchemy_1DDC30` | `igTimeTransform` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igTimeTransform1_5` | 4 | 4 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igTransform` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_0022B570`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igTransformRecorder` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
| `alchemy_1DDC30` | `igTransformSequence` | 9 | 2 / 0 / 0 / 2 / 5 | 0x58: `vfunc58__17igTransformSourceFR11igMatrix44flii`, `vfunc58__22igTransformSequence1_5FR11igMatrix44flii`; 0x5c: `vfunc5C__17igTransformSourceFv`, `0x00000000` |
| `alchemy_1DDC30` | `igTransformSequence1_5` | 2 | 1 / 1 / 0 / 0 / 0 | 0x4c: `vfunc4C__8igObjectFv`, `func_0022BCF0`; 0x70: `vfunc70__22igTransformSequence1_5FPC11igMatrix44f`, `vfunc70__19igTransformSequenceFPC11igMatrix44f` |
| `alchemy_1DDC30` | `igTransformSource` | 4 | 0 / 0 / 4 / 0 / 0 | 0x5c: `vfunc5C__17igTransformSourceFv`, `func_001FDE50`; 0x60: `vfunc60__17igTransformSourceFv`, `func_001FDF20` |
| `alchemy_1DDC30` | `igTransientShaderData` | 1 | 1 / 0 / 0 / 0 / 0 | 0x40: `vfunc40__8igObjectFv`, `func_00226D90` |
| `alchemy_1DDC30` | `igTraversal` | 1 | 1 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_0022E920` |
| `alchemy_1DDC30` | `igTraversalFunctionList` | 2 | 2 / 0 / 0 / 0 / 0 | 0x44: `vfunc44__8igObjectFv`, `func_00238560`; 0x54: `vfunc54__10igDataListFv`, `func_002383A0` |
| `alchemy_1DDC30` | `igUserInfo` | 3 | 3 / 0 / 0 / 0 / 0 | 0x20: `vfunc20__8igObjectFi`, `func_002228E0`; 0x30: `vfunc30__6igNodeFb`, `func_00222A90` |
