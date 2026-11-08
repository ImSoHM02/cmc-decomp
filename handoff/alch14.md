# alch14 chain hand-off (alchemy_1DDC30), after alch171

Read the log's "## alch171" and "## alch163"; rows for `findBinding__11igAnimation...`, `vfunc94__16igHashedUserInfo...`,
`vfunc74__19igVertexArrayHelper...`, `removeDataPump__14igDataPumpInfo...` (alchemy_238790).

## Done (alch171)
- `vfunc54__12igShaderInfoFP9igIGBFileP8igObject` exact and linked: by-value `igTObjectList<T>::find(T* item)`
  forwarding `&item` to `find(T* const*)`, plus a list local for the search (`igShaderFactoryList* list = _factoryList;`).
- `sortedInsert` now tests `_count == index` (target order); igHashedUserInfo 0x94 still 35.

## Open targets, in order
1. igTextureInfo 0x54 (1027D0, `0x1148A0`): first retype igTextureAttr 0x8C (`vfunc8C__13igTextureAttrFv`, 0x113890)
   to `char* vfunc8C(int unused, igMemoryPool* pool)` (a1 never read; caller passes 1; bool vs int open), then write
   the body: the search is `list->find(attr)` with `igTextureList* list = _textureList;` as igShaderInfo. Log "## alch171"
   has the body outline (igRef<igObject> of object, igRef cast to igTextureAttr / igImage, static field cache D_0046F328).
2. igAnimationDatabase 0x54 (`0x1FFA50`, sig15 hand-off item 3) with the same `find`.
3. removeDataPump (238790, other unit): `igDataPumpList* list = _dataPumpList; int index = list->find(pump);` should be exact now.
4. igVertexArrayHelper placeholders: 0x5C (0x230430), 0x60 (0x2301E0) `(igGeometryAttr*, LIST*)` (igIntList vs
   igUnsignedIntList undecided: find a caller), 0x68, 0x70, 0x7C, 0x8C-0x9C, 0xAC; vfunc84 typed and unwritten.
5. findBinding (24; count spelling is free, list re-read and `sltu` bool left), igHashedUserInfo 0x94 (35), igShaderData 0x54.
6. Bare 100-300-byte candidates (`build/alch159/own.py`): `vfunc68__10igGeometryFib`, `vfunc64__10igGeometryFPC11igMatrix44f`,
   `vfunc58__17igCommonTraversalFP6igNode`.
7. `vfuncAC__26igPsx2EnvironmentMapShaderFP11igTraversal` (guarded static, NON_MATCHING only); retype candidates
   from alch163's list (igTransformSequence1_5 0x90/0xEC, igSimpleShader 0x90, igNode 0x78, ...).

## What worked
- A by-value inline parameter whose address is taken gives the target's "store item to the stack after reading the
  list, load it once before the loop" shape; the list must be read into a local first or the store moves up.
- Comparisons written in the order the target's operands appear (`bne a0,v0`: item first).
- try.sh replaces a guarded body when the block has the same name (use that to score NON_MATCHING bodies).

Avoid: `git`/`bash`/`python` inside compound commands, `$(...)`, loops or heredocs (the guard refuses them).
Half-done: nothing uncommitted. Scripts: `build/alch171/` (edh2.py, rows.py, docs.py; blocks b1-b3).
