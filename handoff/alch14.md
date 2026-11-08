# alch14 chain hand-off (alchemy_1DDC30), after alch155

sig10 (read "## sig10"): slots retyped and written, exact and linked: igShaderFactory 0x54 `(igSimpleShader*, igShaderData*, void*)` (Ini override renamed too, still asm), igMorphBase 0x54, igVertexArrayHelper 0xA8 (and 0x6C retyped, body asm). Next take-over candidates: `func_0021C130` (igDriverDatabase, counted temp at 0x4C with a NULL start), then `build/igref3/scan.py alchemy_1DDC30`.

Read the log's "## alch155", "## sig10", "## sig8", "## sig6", "sig4", "alch147", "alch139", "alch135", "reread2"; rows
for `createBinding__11igAnimation...`, `vfunc24__18igAttrStackManagerFv`, `func_00231A20`, `func_00201D50`
and `vfunc40__22igTransformSequence1_5Fv` (0x2375B0).

## Done (alch155)
- Exact and linked: `vfunc64__10igLightSetFPC11igMatrix44f`, `vfunc30__20igIntersectTraversalFb`,
  `vfunc74__8igShaderFv`, `vfunc74__20igMultiTextureShaderFv`. Guarded: `createBinding` (12, registers).

## Open targets, in order (guarded near misses: unchanged from alch135)
1. `func_00231A20` (guarded, 9 diffs, registers only): `last` must share s0 with `arg` and `found`.
2. `createBinding__11igAnimation...` (guarded, 12, registers: `i` must take s2). Allocator dump.
3. `vfunc24__18igAttrStackManagerFv` and `vfunc80__6igNodeFP6igNode`: one `find(T* const&)` spelling
   that keeps the argument's temporary in memory would do both (row).
4. `func_0022AA20` (not started): see alch135's notes in the log; find a1's type first.
5. `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, then callers.txt by size.
6. `func_00201A90` / `func_00201D50` / `func_00201B60` (attr spilled to 0x5C).
Volume: `python build/alch155/own.py` (alch147's for 200-600 bytes; writes `build/alch155/owners.tsv`).
Of the 200-600-byte set, named non-placeholder bodies are nearly used up; the rest need:
- Placeholder retypes (bodies read a1/a2): igHashedUserInfo 0x8C/0x90/0x94, igShaderData 0x54/0x5C,
  igShaderInfo 0x54, igTransformSequence1_5 0x90/0x100, igVertexArrayHelper 0xA0/0xA8,
  igInterpretedShaderProcessor 0x58 (a2), igGeometryAttr 0x7C (called with a matrix by
  `vfunc64__10igGeometryFPC11igMatrix44f`), igTransformSequence 0x80/0x84 (used by its vfunc70).
- Field typing: igSorter 0x40-0x58 (`vfunc20__8igSorterFi`).
- `igRef<T>` member retypes for the inlined constructors in the 200+-byte `instantiateVtable`s.
- Near misses from before: igTransformSequence1_5 `vfunc40`, `findBinding__11igAnimation...`.

## What worked
- `unsigned int count = list->getCount()` with an unsigned index when the loop tests with `sltu`.
- A callee returning `igRef<T>` by value (declared so) gives the frame temporary plus
  `operator=(const igRef&)`; release-all-and-clear: `igInterfaceManager::removeAllDevices`'s spelling.
- Template base that overrides nothing; slot signature renames: see the log's sig4/sig6.

Avoid: `apply__11igTraversalFP6igNode` (switches `$sp`, needs asm); `git` or heredocs inside compound
shell commands (the guard refuses them; use Write and plain commands); the 16-byte `_Meta` getters;
unknown-owner functions before type work. Half-done: nothing uncommitted.
