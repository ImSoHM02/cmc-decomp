# Vtables that still differ (unguard1, vtab1, vtab2, vtab3, 2026-11-08)

vtab3: 405 of 456 match (358 at start); the table below is regenerated (`vtsum.py` now writes
`vtsum.md` itself; then `hand.py`). New `build/vtab3/shared.py [REGEX]`: for each original
`func_` slot it finds every vtable holding it, the holders' deepest common ancestor, and checks
that no other descendant would inherit the new declaration; writes `addover.py` arguments to
`shared.txt` (`addover.py @build/vtab3/shared.txt`). Run it in rounds: a SKIP "would reach X"
clears once X's own override is in. Open: the 3 `igRefMetaField` slots 0x80/0xC0/0xC4
(`func_00165160`, `func_001651A0`, `func_00165250`; run `shared.py` again), `igMemoryPool`
0x28/0x2C (`func_00152150`/`60` are `extern "C"` bodies called by name), `igVisualContext`
0x08/0x20/0x24 (`func_001AE1B0` is called by `igPsx2VisualContext::vfunc08`'s body),
`igDirEntry`/`igExternalDirEntry` 0x28, `igThread` 0x28, `igVertexArray1_1` 0x4C,
`igTransformSource` 0x5C/0x60/0x64, `igPsx2LongTimer` (pure in the base), template lists
(`func_00116590`, `func_002383C0`: no header line to copy), `igMediaFile`/`igPsx2File` 0x98.

vtab2: 358 of 456 match (310 at start). Done: every class of `missing.py`'s list but the
template ones and `igCallStackTracer`; `igMetaField` 0x3C (`func_0015D290`) and 0x94 (the
`extern "C" func_0015CAC0` body is now `igMetaField::vfunc94`), and the 0xDC override of 20
meta-field classes (the Array classes inherit it). The table below is older (unguard1's rows,
minus vtab1's and these fixes): regenerate with `build/vtab2/vtfix.py diag` (vtab2 worktree;
`vtsum.py` did not write `vtsum.md` this lane, untested why). `build/vtab2/genargs.py` turns
`missing.py`'s list into `addover.py` arguments. Left partial: `igPsx2CallStackTracer` 0x5C
(`func_00186D30` is an `extern "C"` body), `igTraversalFunctionList` 0x54 (`func_002383A0`, same).
Next: the remaining meta fields (`igObjectRef*`, `igString*`, `igMemoryRef*`, `igRawRef*`,
`igRefMetaField`: shared `func_` across a common base), `igNode` 0x20/0x30 shared by ~25 node
classes (`func_002228E0`, `func_00222A90`), `igImage` 0x2C/0x40 (`func_001A2750`, `func_001A34B0`).

vtab1 (after unguard1): 302 of 456 now match, 154 differ (rows below regenerated). Tools in a
vtab1 worktree's `build/vtab1/`: `rmextra.py [--apply] CLASS...` takes out every `extra`
override of a class (done for all classes whose slots were only `extra`); `missing.py` lists
classes whose differing slots are all a `func_` used by that one vtable; `addover.py
CLASS:BASEMANGLED:func_ADDR...` copies the base's declaration into the class header, adds the
`symbol_addrs` line and renames the `INCLUDE_ASM` (then `configure.py --split`). Next: the rest
of `missing.py`'s list (2-slot classes such as `igTextureInfo`, `igMetaObject`,
`igStandardQueue`, `igDriverDatabase`), then `func_` shared by a class and its subclasses (meta
fields: name it in the common base). Skipped: template bases (`igTObjectList<...>`, no header
line to copy), `func_001380A0` (called by name from C).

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

Slot kinds (C name against the original's; counts are unguard1's, before vtab1):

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
| `alchemy_1027D0` | `igGeometryAttr` | 3 | 0 / 0 / 0 / 1 / 2 | 0x58: `vfunc58__6igAttrFP15igVisualContext`, `0x00000000`; 0x68: `vfunc68__6igAttrFv`, `vfunc68__17igGeometryAttr1_5Fv` |
| `alchemy_1027D0` | `igGeometryAttr1_5` | 6 | 0 / 6 / 0 / 0 / 0 | 0x5c: `vfunc5C__17igGeometryAttr1_5Fs`, `vfunc5C__6igAttrFs`; 0x64: `vfunc64__17igGeometryAttr1_5Fv`, `vfunc64__6igAttrFv` |
| `alchemy_1027D0` | `igImageMipMapList` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__23igTObjectList<7igImage>Fv`, `func_00116590` |
| `alchemy_1027D0` | `igVisualAttribute` | 2 | 0 / 0 / 0 / 2 / 0 | 0x58: `vfunc58__6igAttrFP15igVisualContext`, `0x00000000`; 0x60: `vfunc60__6igAttrFP15igVisualContext`, `0x00000000` |
| `alchemy_1169E0` | `igAliasMemoryPool` | 30 | 2 / 28 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00152150`; 0x2c: `vfunc2C__8igObjectFv`, `func_00152160` |
| `alchemy_1169E0` | `igArenaMemoryPool` | 21 | 2 / 19 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00152150`; 0x2c: `vfunc2C__8igObjectFv`, `func_00152160` |
| `alchemy_1169E0` | `igCallStackTracer` | 1 | 0 / 0 / 1 / 0 / 0 | 0x5c: `vfunc5C__17igCallStackTracerFv`, `func_001380A0` |
| `alchemy_1169E0` | `igDirEntry` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70` |
| `alchemy_1169E0` | `igDirectory` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__12igObjectListFv`, `vfunc58__27igTObjectList<10igDirEntry>Fv` |
| `alchemy_1169E0` | `igExternalDirEntry` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_001459D0` |
| `alchemy_1169E0` | `igExternalIndexedEntry` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70` |
| `alchemy_1169E0` | `igExternalInfoEntry` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70` |
| `alchemy_1169E0` | `igIGBFile` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__12igObjectListFv`, `vfunc58__27igTObjectList<10igDirEntry>Fv` |
| `alchemy_1169E0` | `igLongTimer` | 8 | 0 / 0 / 0 / 8 / 0 | 0x54: `0x00000000`, `func_0018C0B0`; 0x5c: `0x00000000`, `func_0018C1A0` |
| `alchemy_1169E0` | `igMediaFile` | 1 | 0 / 0 / 1 / 0 / 0 | 0x98: `vfunc98__11igMediaFileFv`, `func_00145F30` |
| `alchemy_1169E0` | `igMemoryDirEntry` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70` |
| `alchemy_1169E0` | `igMemoryPool` | 5 | 2 / 0 / 3 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00152150`; 0x2c: `vfunc2C__8igObjectFv`, `func_00152160` |
| `alchemy_1169E0` | `igMemoryRefArrayMetaField` | 1 | 1 / 0 / 0 / 0 / 0 | 0x80: `vfunc80__11igMetaFieldFv`, `func_00165160` |
| `alchemy_1169E0` | `igMemoryRefMetaField` | 2 | 2 / 0 / 0 / 0 / 0 | 0x80: `vfunc80__11igMetaFieldFv`, `func_00165160`; 0xc0: `vfuncC0__11igMetaFieldFv`, `func_00165250` |
| `alchemy_1169E0` | `igObjectDirEntry` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0013AF70` |
| `alchemy_1169E0` | `igObjectRefMetaField` | 1 | 1 / 0 / 0 / 0 / 0 | 0xc0: `vfuncC0__11igMetaFieldFv`, `func_00165250` |
| `alchemy_1169E0` | `igPsx2File` | 1 | 0 / 0 / 1 / 0 / 0 | 0x98: `vfunc98__10igPsx2FileFv`, `func_00145F30` |
| `alchemy_1169E0` | `igPsx2LongTimer` | 13 | 0 / 5 / 8 / 0 / 0 | 0x54: `vfunc54__15igPsx2LongTimerFv`, `func_0018C0B0`; 0x5c: `vfunc5C__15igPsx2LongTimerFv`, `func_0018C1A0` |
| `alchemy_1169E0` | `igPsx2Thread` | 11 | 0 / 11 / 0 / 0 / 0 | 0x7c: `vfunc7C__12igPsx2ThreadFv`, `vfunc7C__8igThreadFv`; 0x80: `vfunc80__12igPsx2ThreadFv`, `vfunc80__8igThreadFv` |
| `alchemy_1169E0` | `igRawRefArrayMetaField` | 1 | 1 / 0 / 0 / 0 / 0 | 0x80: `vfunc80__11igMetaFieldFv`, `func_00165160` |
| `alchemy_1169E0` | `igRawRefMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x80: `vfunc80__11igMetaFieldFv`, `func_00165160`; 0xc0: `vfuncC0__11igMetaFieldFv`, `func_00165250` |
| `alchemy_1169E0` | `igRefMetaField` | 3 | 3 / 0 / 0 / 0 / 0 | 0x80: `vfunc80__11igMetaFieldFv`, `func_00165160`; 0xc0: `vfuncC0__11igMetaFieldFv`, `func_00165250` |
| `alchemy_1169E0` | `igStackMemoryPool` | 32 | 2 / 30 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_00152150`; 0x2c: `vfunc2C__8igObjectFv`, `func_00152160` |
| `alchemy_1169E0` | `igStringArrayMetaField` | 1 | 1 / 0 / 0 / 0 / 0 | 0x80: `vfunc80__11igMetaFieldFv`, `func_00165160` |
| `alchemy_1169E0` | `igStringMetaField` | 1 | 1 / 0 / 0 / 0 / 0 | 0x80: `vfunc80__11igMetaFieldFv`, `func_00165160` |
| `alchemy_1169E0` | `igThread` | 1 | 1 / 0 / 0 / 0 / 0 | 0x28: `vfunc28__8igObjectFv`, `func_0018C840` |
| `alchemy_1911B0` | `igCustomStateCollection` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__12igObjectListFv`, `vfunc58__30igTObjectList<13igCustomState>Fv` |
| `alchemy_1911B0` | `igPointSpriteExt` | 1 | 0 / 1 / 0 / 0 / 0 | 0x68: `vfunc68__16igPointSpriteExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2BlendEquationExt` | 1 | 0 / 1 / 0 / 0 / 0 | 0x68: `vfunc68__22igPsx2BlendEquationExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2DecalExt` | 1 | 0 / 1 / 0 / 0 / 0 | 0x68: `vfunc68__14igPsx2DecalExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2DisableExt` | 1 | 0 / 1 / 0 / 0 / 0 | 0x68: `vfunc68__16igPsx2DisableExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2MultiTextureExt` | 1 | 0 / 1 / 0 / 0 / 0 | 0x68: `vfunc68__21igPsx2MultiTextureExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2PointSpriteExt` | 1 | 1 / 0 / 0 / 0 / 0 | 0x68: `vfunc68__16igPointSpriteExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2ScissorExt` | 1 | 0 / 1 / 0 / 0 / 0 | 0x68: `vfunc68__16igPsx2ScissorExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2UserUCodeExt` | 1 | 0 / 1 / 0 / 0 / 0 | 0x68: `vfunc68__18igPsx2UserUCodeExtFv`, `vfunc68__12igContextExtFv` |
| `alchemy_1911B0` | `igPsx2VertexArray1_1` | 6 | 0 / 2 / 4 / 0 / 0 | 0x54: `vfunc54__20igPsx2VertexArray1_1Fv`, `func_001A76A0`; 0xb4: `vfuncB4__20igPsx2VertexArray1_1Fv`, `func_001A7E90` |
| `alchemy_1911B0` | `igPsx2VisualContext` | 48 | 0 / 11 / 37 / 0 / 0 | 0xfc: `vfuncFC__19igPsx2VisualContextFv`, `func_001B5CF0`; 0x114: `vfunc114__19igPsx2VisualContextFv`, `vfunc114__15igVisualContextFv` |
| `alchemy_1911B0` | `igVertexArray` | 1 | 0 / 0 / 0 / 0 / 1 | 0x60: `vfunc60__13igVertexArrayFUi`, `vfunc60__20igPsx2VertexArray1_1FUi` |
| `alchemy_1911B0` | `igVertexArray1_1` | 23 | 1 / 0 / 0 / 21 / 1 | 0x4c: `vfunc4C__8igObjectFv`, `func_001A7710`; 0x54: `0x00000000`, `func_001A76A0` |
| `alchemy_1911B0` | `igVisualContext` | 16 | 3 / 0 / 1 / 0 / 12 | 0x8: `vfunc08__8igObjectFv`, `func_001AE1B0`; 0x20: `vfunc20__8igObjectFi`, `func_001AEB70` |
| `alchemy_1DDC30` | `igAnimationCombinerList` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__36igTObjectList<19igAnimationCombiner>Fv`, `func_002383C0` |
| `alchemy_1DDC30` | `igInterpretedShader` | 3 | 3 / 0 / 0 / 0 / 0 | 0x9c: `vfunc9C__14igSimpleShaderFv`, `vfunc9C__9igShader2Fv`; 0xa0: `setUseRenderPackage__14igSimpleShaderFb`, `setUseRenderPackage__9igShader2Fb` |
| `alchemy_1DDC30` | `igSimpleShader` | 3 | 0 / 3 / 0 / 0 / 0 | 0x9c: `vfunc9C__14igSimpleShaderFv`, `vfunc9C__9igShader2Fv`; 0xa0: `setUseRenderPackage__14igSimpleShaderFb`, `setUseRenderPackage__9igShader2Fb` |
| `alchemy_1DDC30` | `igTransformSequence` | 8 | 1 / 0 / 0 / 2 / 5 | 0x58: `vfunc58__17igTransformSourceFR11igMatrix44flii`, `vfunc58__22igTransformSequence1_5FR11igMatrix44flii`; 0x5c: `vfunc5C__17igTransformSourceFv`, `0x00000000` |
| `alchemy_1DDC30` | `igTransformSequence1_5` | 1 | 0 / 1 / 0 / 0 / 0 | 0x70: `vfunc70__22igTransformSequence1_5FPC11igMatrix44f`, `vfunc70__19igTransformSequenceFPC11igMatrix44f` |
| `alchemy_1DDC30` | `igTransformSource` | 4 | 0 / 0 / 4 / 0 / 0 | 0x5c: `vfunc5C__17igTransformSourceFv`, `func_001FDE50`; 0x60: `vfunc60__17igTransformSourceFv`, `func_001FDF20` |
