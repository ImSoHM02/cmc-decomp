# alch14 chain hand-off (alchemy_1DDC30), after alch87

Read `docs/matching-log.md` "## alch87" and "## alch84". Rows: hard-functions `func_00231080` (alch87), `findBinding__11igAnimation...` (alch84), "igCommonTraversal's time stack", "slot 0x20", the near-miss row for `0x22DD10`/`0x2375B0`.

## Done by alch87
`0x231760` exact (igVertexArrayHelper comparator). `0x231080` typed and in the source as NON_MATCHING (31 of 439 words, an s0/s1 swap between the format word and the loop counter). Globals `D_00474018`/`D_0047401C` (`igVertexArray*`), `D_00474020` (`igIntList*`) and the `func_00231080` prototype are declared after the includes.

## Open targets, in order
1. igAnimationCombiner: type `func_001FE720` first (352 lines, 8 arguments, t3 included, t2 stored as a byte, a bool), from its stores; then `0x1FEC30` (forwards only 7, a0..t2), `0x1FF4A0` (passes `&anim->_priority` copy and 0 as the last two), `0x1FF3B0`.
2. `0x231080`: the next step in its row (format as a small class with `unsigned char` getters, or counts read inline in the loop conditions).
3. Typed small ones: `0x203180`, `0x208730`, `0x209740` (traversal callbacks `(traversal, node)`: confirm the node type from callees `0x21FD90`/`0x209FF0`), `0x204FC0` (owner unknown: 0x88 a light, 0x38..0x44 a vec4 from its position (w = 1) or direction (w = 0)), `0x225D90` (owner unknown, 0x70..0x7C vec4, slot 0x78 of the object at 0xCC).
4. Owner groups (`worker_tools/alch81/owners.py`, regenerate first): igCommonTraversal, igVertexArrayHelper, igFrustCullTraversal, igTransformSequence1_5, igSorter, igPsx2EnvironmentMapShader. Skip `igRef<T>` constructors/destructors and template members.
5. `findBinding` (0x1FC740): see the row. `createBinding` (0x1FC5A0).

## What worked
- Register order of block-top declarations: the first declared gets the highest s register (ia, ib, va, vb gave s5, s4, s3, s2), except variables the allocator coalesces.
- Comparisons that the target does with `sltu` on `andi 0xFF` values: hold the `unsigned char` result in an `unsigned int`.
- `if (a < b) return 1; if (a > b) return -1;` gives the target's `c.lt.s`/`bc1f` then `c.le.s`/`bc1t` pairs.
- `try.py put UNIT BLOCKS --only NAME --guard` puts a near miss in as NON_MATCHING after `try.sh --keep`.
- `build/alch84/rdstr.py`, `showasm.py` (alch84) for strings and asm.

## Avoid
- Inline bool getters for `sltu`-then-`bnez` tests in loops: the bottomup inliner folds them (alch84).
- Compound shell commands: the worktree guard refuses them; write scripts with the Write tool.

## Half-done
Nothing uncommitted. No gate proposals.
