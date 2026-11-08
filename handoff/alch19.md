# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 8 exact. Read `docs/matching-log.md` "## alch45" and "## alch42".

## Open targets, in order
1. Unowned point-sprite helpers `0x1A6F80` (tail call of vertex array 0xCC) and `0x1A6FA0` (copies a vec2 to the stack, calls 0xD4). They are in no vtable: callers are `igParticleArray::vfunc68` and `func_001C9A30` (alchemy_1C9820), so they are non-virtual helpers; find their class from those callers.
2. The other callers of the vertex-data loops `0x1A8850`/`0x1A88C0` (now C): igPsx2VertexStream 0x58/0x60 and `func_001BFC20`, `func_001C6610`, `func_001C6C60`, `func_001C7050`, `func_001C8C30`. Their first argument is an `igVertexDataList*` (`*a1` in 0x60).
3. igImage 0x54 body (`0x19FC70`), then by size: `python build/alch45/lsown.py 8 160` (needs `targets.txt`, copied from alch42; refresh with `t/targets.py 100000`). Run `tools/unguard_loop.sh alchemy_1911B0 build/report.json` after each batch. Unowned getters `0x1AED90`..`0x1AEDF0` need their class.
4. Rows: igPsx2VertexArray1_1 0xA0 (`0x1C5D90`, new), `func_001A3680`, `func_001A8090`, `func_001A4030`.

## What worked
- `build/alch45/ts.sh BLOCKS [-v]`: builds the objdiff object and prints every block's score (diffs to `build/alch45/diff.txt`). Blocks go in with `t/put.py` (`#nm` first line guards a block).
- A same-unit callee whose callers keep `t` registers across the call is file-local: `extern "C" { static int func_X(...) {...} }` (proposed for a ruling; the loops then match).
- Duplicated calls in both branches of an `if` when the target has them (igPsx2PointSpriteExt 0xA0).
- `operator[]` on igVec2f for `coord[corner]`.
- Floats loaded with `%gp_rel` are own data: the function stays behind `NON_MATCHING` even when exact (A8).

## Avoid
- `getMeta` definitions outside `NON_MATCHING`; the instantiateVtable bodies (lane ivt4).
- Never run gates while editing the unit. No compound `$(...)`/heredoc-into-python commands; `sed` with an `r` program is refused, use the Edit tool.

## Half-done
Nothing uncommitted. No gate proposals.
