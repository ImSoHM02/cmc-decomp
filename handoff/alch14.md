# alch14 chain hand-off (alchemy_1DDC30), after alch84

Read `docs/matching-log.md` "## alch84" and "## alch81". Rows: hard-functions `findBinding__11igAnimation...` (alch84), "igCommonTraversal's time stack", "slot 0x20", the near-miss row for `0x22DD10`/`0x2375B0`.

## Owner groups
Regenerate with the shared `worker_tools/alch81/targets.py` and `owners.py` (alch81's `owners.tsv` predates alch82-84). Most 16-byte "caller" entries are `igRef<T>` constructors or out-of-line class constructors (`0x1F2AB0` igTraversal, `0x1E6E60` igGroup) called from `instantiateVtable`; the 128-byte "between" entries are mostly `igRef` destructors. Skip both.

## Done by alch84 (8 exact)
`0x1FEF00`/`0x1FEF10` (igAnimationCombiner's vec3/quat setters), `0x2076C0`, `0x22E9B0`, `0x22C600`, `0x214250` (igGroup append, a C function for the game), igSorter comparators `0x227F90`/`0x227FF0`.

## Open targets, in order
1. Typed small ones left: `0x231760` (igVertexArrayHelper qsort comparator over `D_00474020`; type `func_00231080(a, b)` first, it reads `D_00474018`/`D_0047401C`), `0x203180`, `0x208730`, `0x209740` (traversal callbacks `(traversal, node)`: confirm the node type from the callees `0x21FD90`/`0x209FF0`), `0x204FC0` (owner unknown: 0x88 is a light, 0x38..0x44 a vec4 set from its position (type 1, w = 1) or direction (w = 0)), `0x225D90` (owner unknown, 0x70..0x7C vec4, slot 0x78 of the object at 0xCC).
2. igAnimationCombiner `0x1FEC30`/`0x1FF4A0`/`0x1FF3B0`: `func_001FE720` takes 8 arguments (t3 used; t2 stored as a byte, a bool), but `0x1FEC30` forwards only 7 (a0..t2). Type `0x1FE720` from its stores first. `0x1FF4A0` passes `&anim->_priority` copy and 0 as the last two.
3. `findBinding` (0x1FC740): see the row; getters are folded, try the list re-read forms it names.
4. `createBinding` (0x1FC5A0); then the alch81 list items 3-7 (TransformSequence1_5 `vfunc60`/`vfunc68`, missing types, signature-blocked slots, template instantiateVtable, near misses).

## What worked
- Strings: `build/alch84/rdstr.py ADDR..` prints the C string at an address of `orig/` (read only); literals then pool correctly.
- Comparators: the float compare `d > 0.0f ? 1 : -1` where the target branches to -1 on `c.le`.
- `bash build/alch84/showasm.py NAME..` prints the unit's asm without the address columns.
- `tools/unguard_loop.sh` once failed with PermissionError writing the source (a transient lock); rerunning it worked.

## Avoid
- Inline bool getters for `sltu`-then-`bnez` tests in loops: the bottomup inliner folds them (alch84, findBinding).

## Half-done
Nothing uncommitted. No gate proposals.
