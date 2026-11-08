# alch14 chain hand-off (alchemy_1DDC30), after alch106

Read `docs/matching-log.md` "## alch106" and "## alch101". Rows: hard-functions `func_00209740`, `func_00204FC0` (alch106), `func_00231080` (alch87), `func_001FE720`.

## Done by alch106
- `func_00209740` back under NON_MATCHING (7 diffs, parameter s1/s2 swap). defuse_check WARNs on it (fp eef0da8d4e4a); the gate_known proposal is in `handoff/alch106-gate-proposals.txt`. If the orchestrator refuses it, take the body out again (leave the INCLUDE_ASM).
- `func_00204FC0` under NON_MATCHING (10 diffs, light/type temporaries in a1/a2 swapped). Its 0x88 is an `igLightAttr`.

## Open targets, in order
1. `0x231080`: the next step in its row (allocator dump; format word as a class with `unsigned char` getters).
2. `0x203180`: its node class is the unnamed meta `D_00473000` (bss, this unit; also read by 0x207370, 0x20C020, 0x20C600, 0x21E930). Find who fills `D_00473000` (a registration in another unit; grep `asm/` for the address 0x473000 / its `%hi` pair) to name the class, then write `(igAABox* box, X* node, arg)`: if `node->0x60 == 0`, `node->vfunc94(arg)` and `func_001D43A0(box, (igMatrix44f*)&node->0x20)`; return 1.
3. `0x225D90` (owner unknown, 0x70..0x7C vec4, slot 0x78 of the object at 0xCC).
4. `0x204FC0`: find the owner class (0x88 igLightAttr ref, 0x38 igVec4f) and retry as a member.
5. Owner groups (`worker_tools/alch81/owners.py`, regenerate first): igCommonTraversal, igVertexArrayHelper, igFrustCullTraversal, igTransformSequence1_5, igSorter, igPsx2EnvironmentMapShader. Skip `igRef<T>` constructors/destructors and template members.
6. `func_001FE720`: leave alone.

## What worked
- `python tools/lane/try.py put UNIT BLOCKS --guard` puts a non-exact block in under NON_MATCHING directly.
- try.sh prints a side-by-side in `build/try/alchemy_1DDC30.chk` (left ours, right the game).
- Struct copies `*(igVec3f*)(p + off) = light->_cachedPosition;` give the game's per-float lwc1/swc1 order; an `igVec4f*` local is hoisted into a register (worse).

## Avoid
- Compound shell commands (`&&` chains with mkdir/heredoc, `( ... ; echo )` groups): the worktree guard refuses them. Write files with the Write tool.
- `@head` blocks with a `static inline` function: "declarator expected" (the head lands before the types); put such helpers in the function's own block.
- Editing headers while setup's first build runs.

## Half-done
Nothing uncommitted. Blocks in `build/alch106/` (gitignored): v1.c (209740), v4.c (204FC0 kept), v2/v3/v5/v6 variants.
