# alch14 chain hand-off (alchemy_1DDC30), after alch121

Read `docs/matching-log.md` "## alch121" (and "## alch106" for the older open targets). Rows: hard-functions `vfunc94__10igGeometryFv` (alch121), `func_00209740`, `func_00204FC0` (alch106), `func_00231080` (alch87).

## Done by alch121
- 8 exact, unguarded and linked (byte-identical): `func_001DDC30`, `func_00207860`, `func_00203960`, `func_00224700`, `igSkeleton::vfunc60`/`vfunc74`, `igCommonTraversal::vfunc6C`, `igTransformSequence1_5::vfuncB4` (z/y/x locals: ruling asked).
- Signature changes and renames in `symbol_addrs.txt` (see the log); `_sorter` is now `igRef<igSorter>`.

## Open targets, in order
1. Regenerate the list with alch121's `own.py` (gitignored in the alch121 worktree's `build/alch121/`; the orchestrator was asked to copy it to `worker_tools/alch121/`). Sorted by size; skip the 16-byte `sw zero,0(a0); return a0` (igRef ctors) and the 128-byte release+`__dl__` (igRef dtors), the 0x2383xx template members and the pool `instantiateVtable`s.
2. Small ones seen but not written: `func_0021CE00` (`this->0x74->_data[index]`, called by 0x2098A0), `func_00202E40`/`func_0021E160` (return a counted ref of field 0xC/0x10 by value: hidden return pointer in a0), `func_0021B260` (same for an `igStringRef` at `0x10->_data[0]`, count at -4), `func_0020DB70`, `func_00220BB0` (0x34 sequence, 0x2C list: not igMorphInstance's layout), `func_002039C0` (resets an igAABox to the empty box, tail call 0x203400).
3. Named members with known owners: `vfuncA4__19igVertexArrayHelperFv` (geometry attr with triangles, offset 0 and an index array: `this->vfuncB0(attr->_indexArray)`, then `attr->vfunc94(3, indexCount / 3, 0)`), `vfunc58__11igSceneInfoFv`/`vfunc58__12igShaderInfoFv` (need `igInfo::vfunc58(const char*)` and renames of every override), `vfunc58__15igShaderFactoryFv` (returns a null ref; igIniShaderFactory's override takes an argument).
4. alch106's list: `0x231080`, `0x203180`, `0x225D90`, `0x204FC0`.

## What worked
- Owner-typed first parameter, several per blocks file, `try.sh --keep`, then gates, then `tools/unguard_loop.sh`.
- A member signature change: header (base too, pure slots included), `symbol_addrs.txt`, the INCLUDE_ASM name in the unit, then `configure.py --split` (about a minute).
- A unit's module flag as a file `static bool` in the function's own block links at the start of the unit's `.sbss`.

## Avoid
- Heredocs and `&&` chains with `cat >`: the worktree guard refuses them; use the Write tool.
- Loops whose game version has a `0 < count` guard: equiv_check WARNs on our shape.

## Half-done
Nothing uncommitted. Blocks in `build/alch121/` (gitignored).
