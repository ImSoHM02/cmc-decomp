# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10 exact; alch50 unguarded 0xA8 and took 0xA0 to 2 words. Read `docs/matching-log.md` "## alch50" and "## alch45".

## Open targets, in order
1. igPsx2VertexArray1_1 0xA0 (`0x1C5D90`, behind `NON_MATCHING`, 2 of 97 off): only the `lwc1` of `color->z` and `color->x` are swapped. Its `hard-functions.md` row lists what was tried. Next: an inline converter per channel, or member reads through a reference. Stop after one or two tries.
2. The other callers of the vertex-data loops `0x1A8850`/`0x1A88C0` (now C): igPsx2VertexStream 0x58/0x60 and `func_001BFC20`, `func_001C6610`, `func_001C6C60`, `func_001C7050`, `func_001C8C30`. Their first argument is an `igVertexDataList*` (`*a1` in 0x60).
3. igImage 0x54 body (`0x19FC70`), then by size: `python build/alch50/lsown.py 8 160` (needs `targets.txt`, copied from alch45; refresh with `t/targets.py 100000`). Run `bash tools/unguard_loop.sh alchemy/alchemy_1911B0 build/<lane>/report.json` after each gated batch (UNIT is `alchemy/alchemy_1911B0`, with the folder). Unowned getters `0x1AED90`..`0x1AEDF0` need their class.
4. Rows: `func_001A3680`, `func_001A8090`, `func_001A4030`.

## What worked
- `build/alch45/ts.sh BLOCKS [-v]` (copied to `build/alch50/`, repointed): builds the objdiff object and prints each named block's score, `-v` writes the diffs. A block file of bare `//== NAME` lines scores functions already in the unit.
- Float colour packing: one `unsigned int` local per channel, packed in one expression, rematerialises the float constant per channel like the target.
- MWCC numbers float locals in reverse definition order (last defined gets the lowest `f` register).
- `$gp` literals are placed by data placement: guarded-only-for-sdata functions come out with `unguard_loop.sh`.
- Same-unit leaf callees whose callers keep `t` registers: `extern "C" { static ... }` (ruled).

## Avoid
- `getMeta` definitions outside `NON_MATCHING`; the instantiateVtable bodies (lane ivt4).
- Never run gates while editing the unit. No compound `$(...)`/heredoc-into-python commands; use the Edit tool for inserts.

## Half-done
Nothing uncommitted. No gate proposals.
