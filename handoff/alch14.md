# alch14 chain hand-off (alchemy_1DDC30), after alch101

Read `docs/matching-log.md` "## alch101", "## alch98" and "## alch87". Rows: hard-functions `func_001FE720`, `func_00209740` (alch101), `func_00231080` (alch87), "igCommonTraversal's time stack".

## Done by alch101
`func_00208730` exact, unguarded and linked (executable byte-identical, gates clean). `func_00209FF0` (`int (igTraversal*, igGeometry*)`) and `func_0021FD90` declared after the includes.

## Open targets, in order
1. `0x231080`: the next step in its row (allocator dump; format word as a class with `unsigned char` getters).
2. Typed small ones: `0x203180` (`(igAABox* box, X* node, arg)`: if `node->0x60 == 0` then `node->vfunc94(arg)` and `func_001D43A0(box, (igMatrix44f*)&node->0x20)`; return 1; called twice from `0x203400`, find X there), `0x204FC0`, `0x225D90` (hints in alch87's hand-off in git history: `git show 83d047a:handoff/alch14.md`).
3. `0x209740`: 7 register diffs, body in the alch101 log section; needs the parameter registers swapped (row).
4. Owner groups (`worker_tools/alch81/owners.py`, regenerate first): igCommonTraversal, igVertexArrayHelper, igFrustCullTraversal, igTransformSequence1_5, igSorter, igPsx2EnvironmentMapShader. Skip `igRef<T>` constructors/destructors and template members.
5. `func_001FE720`: the inline pool get did not move it (213); only the `igBitMask` inline or an allocator dump is left.

## What worked
- Traversal callbacks: `int (igTraversal* traversal, Node* node)`; the time is `traversal->vfunc60()` (long).
- `build/alch101/unguard1.py UNIT NAME OUT` moves a NON_MATCHING body into a blocks file (bare INCLUDE_ASM left) so `try.sh` can score it; `try.py put ... --guard` puts it back.
- `showasm.py` hides `nop` delay slots: a line after `jalr` with normal indentation is not in the slot.

## Avoid
- Editing headers while setup's first build runs (it broke the first setup).
- Declaring `func_0022AF20` in `igObjectPool.h`: game_3D4F40.c declares it with `void*` (overload error) unless that is changed too.
- Swapped parameter registers fail defuse_check (WARN, even when equivalent): such bodies cannot stay in as NON_MATCHING.
- Compound shell commands with git: the worktree guard refuses them.

## Half-done
Nothing uncommitted.
