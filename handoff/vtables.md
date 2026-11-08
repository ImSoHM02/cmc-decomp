# Vtables that still differ (unguard1, vtab1-vtab4, 2026-11-08)

vtab7: 446 of 456 match. A function named after a Psx2 subclass but sitting at the same slot of
the base's vtable is the base's member: igVisualContext (0x7C/80/88/230/234/30C/348/34C/40C/414/418,
plus 0x84 = former `func_001AED90`), igVertexArray1_1 (20 slots, `func_001A7E90` = 0xB4,
`func_001A8120` = 0xE0) and igTransformSequence (0x58/7C/B0/C4/C8; 0x5C/0x64 pure). Left, all
outside this lane's files: `igPsx2VisualContext` 0x2F0 and `igVertexArray` 0x60 have C bodies in
`alchemy_1027D0.c` qualified with the subclass (`igPsx2VisualContext::vfunc2F0`,
`igPsx2VertexArray1_1::vfunc60`; rename the qualifier to igVisualContext / igVertexArray, config
too); igPsx2VisualContext's 37 `func_` slots are called by name from 1027D0's attribute code
(`func_001B5CF0(context, ...)` etc.): they need a qualified member call there
(`((igPsx2VisualContext*)context)->igPsx2VisualContext::vfuncFC(...)`, a ruling question first).
`build/vtab7/side.py UNIT VT1 VT2` prints two original vtables side by side with the C names.
`unguard_loop.sh` linked 13 getMeta (9 in 1911B0, incl. igPsx2VertexArray1_1 and the 8 context extensions; 4 in 1DDC30: igTransformSequence(1_5), igSimpleShader, igInterpretedShader).

vtab6: 441 of 456 match; table regenerated (`build/vtab6/vtsum.py`). Note: `igGeometryAttr` 0x68 holds 0x110A60, named `vfunc68__17igGeometryAttr1_5Fv` in config: likely igGeometryAttr's own 0x68 misnamed (1027D0, check before renaming).

vtab4: 422 of 456 match (405 at start); the table below is regenerated (`build/vtab4/vtsum.py`,
then `hand.py`; vtab3's tools copied with paths repointed). Done: `igRefMetaField` 0x80/0xC0/0xC4,
`igExternalDirEntry`/`igDirEntry` 0x28 (two `shared.py` rounds), `igThread` 0x28,
`igVertexArray1_1` 0x4C, `igVisualContext` 0x08/0x20/0x24, `igMemoryPool` 0x28/0x2C (the
`extern "C"` bodies are now the members; `igMallocMemoryPool::vfunc28/2C` and
`igPsx2VisualContext::vfunc08` call `igMemoryPool::vfunc28()` etc. qualified), and 0x98 of the
`igFile` family: `func_00145F30` sits at 0x98 of `igFile`, `igMediaFile`, `igMemoryFile` and
`igPsx2File`, so it is `igFile::vfunc98` and the three subclass placeholders went. Open, in order:
`igPsx2LongTimer`/`igLongTimer` (the eight `func_0018C0B0`..`func_0018C410` sit in both vtables and
right after `igPsx2LongTimer::getMeta`; `igLongTimer` declares them pure in C: read the bodies, then
probably declare them non-pure in `igLongTimer` and drop the subclass placeholders),
`igMemoryPool` 0x14C/0x154/0x158 (naming: alch39's slots, check with it), `igTransformSource`
0x5C-0x68 (naming), `igVisualContext` 0x84 (naming), template lists (`func_00116590`,
`func_002383C0`: `addover.py` finds no base line; they need a `vfunc58` in the template header
`igTObjectList<T>` specialised per class, or an explicit specialisation; not tried), and the
`extra` rows (`igAliasMemoryPool`, `igArenaMemoryPool`, `igStackMemoryPool`, `igPsx2Thread`,
`igPsx2VisualContext`: run `rmextra.py` from a vtab1 worktree after checking callers).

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
| `alchemy_1911B0` | `igCustomStateCollection` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__12igObjectListFv`, `vfunc58__30igTObjectList<13igCustomState>Fv` |
| `alchemy_1911B0` | `igPsx2VisualContext` | 37 | 0 / 0 / 37 / 0 / 0 | 0xfc: `vfuncFC__19igPsx2VisualContextFv`, `func_001B5CF0`; 0x120: `vfunc120__19igPsx2VisualContextFi`, `func_001B9320` |
| `alchemy_1911B0` | `igVertexArray` | 1 | 0 / 0 / 0 / 0 / 1 | 0x60: `vfunc60__13igVertexArrayFUi`, `vfunc60__20igPsx2VertexArray1_1FUi` |
| `alchemy_1911B0` | `igVertexArray1_1` | 1 | 0 / 0 / 0 / 0 / 1 | 0x60: `vfunc60__13igVertexArrayFUi`, `vfunc60__20igPsx2VertexArray1_1FUi` |
| `alchemy_1911B0` | `igVisualContext` | 1 | 0 / 0 / 0 / 0 / 1 | 0x2f0: `vfunc2F0__15igVisualContextFv`, `vfunc2F0__19igPsx2VisualContextFv` |
| `alchemy_1DDC30` | `igAnimationCombinerList` | 1 | 0 / 0 / 0 / 0 / 1 | 0x58: `vfunc58__36igTObjectList<19igAnimationCombiner>Fv`, `func_002383C0` |
