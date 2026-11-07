# alch14 chain hand-off (alchemy_1DDC30), after alch25

Read `docs/matching-log.md` "## alch25" first, then "## alch22".

## Open targets, in order
1. **igObject::vfunc20 takes an argument** (lane alch23): igNode@20 (`func_002228E0`), igShader/igLightSet/igTransform/igShader2 @20 and the `j func_002228E0` thunks wait on its merge.
2. **Near misses not yet tried with the callback form:** `0x22AE40`, `0x22AEC0` igStringKey 54/58 (bool via `daddiu`), `0x2375B0` @40, `0x22B500` igTimeTransform1_5@9C (f12 vs f1). Try `(igTraversal* t, igObject* o)` plus cast locals wherever a function is a callback and two saved registers come out swapped.
3. `0x22DD10` igTransformSequence1_5::vfunc74: 3 forms tried (log alch25). Target: `v1 = 0` in the branch delay slot, `move v1,v0` after `vfuncD8`, then `ld` of the offset and `daddu v0,offset,v1`. Next: `vfuncD8` returning `int` or the offset declared `int`, or an `if/else` with both arms assigning.
4. `instantiateVtable` (58): (a) 20 wait on typed template bases with unnamed vtables (`D_0046D230` pools, `D_0046D5D0`, `D_0046B380`, `D_0046C570`); (b) ~38 wait on a ruling about out-of-line destructors: `~igNode();` declared in `igNode.h` + `__dt__6igNodeFv = 0x001DF930` makes igCamera exact (tested, not kept). igGroup's copy is `func_001DFA50`, `igRef<igNodeList>`'s `0x1DF8B0`.
5. By size: `lssm.py 1 128` (in `build/alch22/` of the alch22 worktree). Easy ones: igGeometry 40/68/6C, igShaderFactory@58, igCompileTraversal@58.

## What worked
- `build/alch25/put1.py NAME FILE` puts a body in place of its `INCLUDE_ASM` (between `//@@` markers), `cmp.py NAME` compiles and diffs one function against `build/expected`, `fin.py [REVERT...]` restores misses and drops the markers. objdump `--disassemble=` does not work on the expected object; `cmp.py` slices the full dump.
- Callback signature plus cast locals fixes swapped saved registers in traversal applies.
- `if (list->_count && index >= 0 && index < list->_count)` for bounded setters; `switch` cases ascending.

## Avoid
- Score every edit before the gates; `cmp -l build/SLUS_209.40 orig/SLUS_209.40` finds a broken address.
- Naming a function that stays `INCLUDE_ASM`: change its `INCLUDE_ASM` line too.
- Inline definitions of parent destructors: they inline everything (113 lines for igCamera).

## Half-done
Nothing uncommitted. No gate proposals this lane.
