# alch14 chain hand-off (alchemy_1DDC30), after alch98

Read `docs/matching-log.md` "## alch87" and "## alch84". Rows: hard-functions `func_001FE720` (alch98), `func_00231080` (alch87), `findBinding__11igAnimation...` (alch84), "igCommonTraversal's time stack", "slot 0x20", the near-miss row for `0x22DD10`/`0x2375B0`.

## Done by alch98
`0x1FEC30`, `0x1FF3B0`, `0x1FF4A0` exact (guarded, gates clean; unguard them with `tools/unguard_loop.sh`). `func_001FE720` typed in full and in the source as NON_MATCHING (registers and one `andi`; row). Prototypes `func_001FE720`/`func_001FEC30`, pools `D_00473BD8` (igAnimationState) and `D_00473BC0` (igAnimationCombinerBoneInfo) as `igObjectPool*`, `func_0022AF20`, `func_001FCA40`, `func_001FE350` are declared after the includes.

## Open targets, in order
1. Unguard the three exact wrappers (`tools/unguard_loop.sh alchemy/alchemy_1DDC30 build/<lane>/report.json`).
2. `func_001FE720`: the row's next step (an inline pool get returning the object).
3. `0x231080`: the next step in its row.
4. Typed small ones: `0x203180`, `0x208730`, `0x209740` (traversal callbacks `(traversal, node)`), `0x204FC0`, `0x225D90` (see the alch87 hand-off notes in git history for the field hints).
5. Owner groups (`worker_tools/alch81/owners.py`, regenerate first): igCommonTraversal, igVertexArrayHelper, igFrustCullTraversal, igTransformSequence1_5, igSorter, igPsx2EnvironmentMapShader. Skip `igRef<T>` constructors/destructors and template members.
6. `findBinding` (0x1FC740), `createBinding` (0x1FC5A0), and the other igAnimationCombiner callers of `0x1FE350`/`0x1FE5F0`.

## What worked
- `_data[count - 1]`: MWCC folds the `- 1` into the load offset (`lw -4(a1)`); the target computes the index first: `int last = list->_count - 1;` then `_data[last]` (0x1FF3B0).
- Register order of block-top declarations: the first declared gets the highest s register, except variables the allocator coalesces.
- Comparisons that the target does with `sltu` on `andi 0xFF` values: hold the `unsigned char` result in an `unsigned int`.
- `try.py put UNIT BLOCKS --only NAME --guard` puts a near miss in as NON_MATCHING after `try.sh --keep`.
- `build/tools-shared/worker_tools/alch84/showasm.py NAME` (run from the worktree root) prints a function's asm.

## Avoid
- Inline bool getters for `sltu`-then-`bnez` tests in loops: the bottomup inliner folds them (alch84).
- Compound shell commands and `sed` with file-path programs: the worktree guard refuses them.
- Running `try.sh` while the gates build runs: try.sh edits `src/` in place.

## Half-done
Nothing uncommitted. Open question: `func_001FF3B0` stores 1 into `_blendStartTime` (0x48, a long) from the header's field names; the field name may be wrong.
