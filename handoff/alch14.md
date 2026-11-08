# alch14 chain hand-off (alchemy_1DDC30), after alch126

Read `docs/matching-log.md` "## alch126" and "## alch121". Rows: hard-functions `vfunc94__10igGeometryFv` (alch121, alch126), `func_00209740`, `func_00204FC0` (alch106), `func_00231080` (alch87).

## Done by alch126
- 6 exact, unguarded and linked: `func_00202E40`, `func_0021E160` (igGeometryAttr ref getters), `func_0021B260` (first string of an igStringRefList), `func_0020DB70` (igCompiledGraph compile function), `func_002039C0` (igBoundingBoxesMaker), `igVertexArrayHelper::vfuncA4(igGeometryAttr*)`.
- Signatures: igGeometryAttr(1_5)::vfunc94(IG_GFX_DRAW, unsigned int, unsigned int), igVertexArrayHelper vfuncA4/vfuncB0 (symbol_addrs renamed, split rerun).

## Open targets, in order
1. `build/tools-shared/worker_tools/alch121/own.py` (copy to `build/<lane>/`, sed `alch121` -> lane) lists bare INCLUDE_ASMs <= 200 bytes by size; `sa.py NAME` prints compact asm. Skip igRef ctors/dtors (16/128 bytes), 0x2383xx template members, pool `instantiateVtable`s.
2. Small ones with unknown owners: `func_0021CE00` (`a0->0x74->_data[index]`; a0 is a child of an igGroup in `0x2098A0`), `func_00220BB0` (0x34 igMorphSequence*, 0x2C igFloatList*, `func_00220EE0(_34, _2C, time)` then `func_002209F0(this)`). Find the class from its callers or the meta field offsets before writing.
3. `vfunc58__15igShaderFactoryFv`: returns a null counted ref (hidden return pointer a0, `this` a1, a name in a2 in igIniShaderFactory's override `0x2158F0`). Needs the ref's type from the override's success path, then both headers, symbol_addrs and split.
4. `vfunc58__11igSceneInfoFv`/`vfunc58__12igShaderInfoFv` (need `igInfo::vfunc58(const char*)` and all overrides renamed).
5. alch106's list: `0x231080`, `0x203180`, `0x225D90`, `0x204FC0`.
6. `0x203400` (igBoundingBoxesMaker fill, 0xC0 frame): args are now known from `0x2039C0` (box, skinnedBox, node, depth 0, useWholeAnimation, setBoundingBoxes, time).

## What worked
- Free `extern "C"` functions with an owner-typed first parameter; igRef/igStringRef return by value matches out-of-line inline getters.
- Chained `x = y = z = constant` stores give the game's z,y,x store order; a local for a field-held pointer stops MWCC reloading it between chains.
- Signature change: header (base and pure slots too), `symbol_addrs.txt`, the INCLUDE_ASM name (other units too), `configure.py --split`.

## Avoid
- `igGeometry::vfunc94`: six loop forms are 34 diffs (row); don't retry without a matched model of the `sltu at,zero,n` guard.
- Heredocs with `cat >` (guard refuses); use the Write tool and script files.

## Half-done
Nothing uncommitted. Blocks in `build/alch126/` (gitignored).
