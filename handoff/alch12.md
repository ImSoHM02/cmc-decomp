# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch35 (4 exact, 5 behind `NON_MATCHING`). The older `alchemy_1027D0` items of this chain (destructor copies, `__dl__FPv`, igTextureCubeAttr) are in this file's git history at `00013fc`.

## Open targets, in order
1. **Volume callbacks still open** (`hard-functions.md` rows "box functions", "sphere functions"): `0x1D4A20`, `0x1D71A0`, `0x1D66B0` in the callback form below; then `0x1D7010`/`0x1D7310`/`0x1D74A0` (in C behind `NON_MATCHING`, FP registers only: try an inline squared-distance helper on igVec3f).
2. **By-value matrix returns** (row "not written: matrix temporaries"): `0x1D9A70` (transpose into a stack matrix, then `func_001D9F90(this, &tmp)`), `0x1DA810`, `0x1DA850`, `0x1DA430`/`0x1DA4B0`/`0x1DA890`. Not started.
3. **Weighted adds** `0x1C9EF0`, `0x1C9F40`, `0x1CA770`, `0x1CA4D0`, `0x1CC640`, `0x1CAB20` (row "weighted adds"): not retried.
4. `.lit4` literals: `arkRegisterFields__7igAABoxFv` and `func_001D5060` are code-exact behind `NON_MATCHING`; unguarded, the link drops their shared `.lit4` (`@3344`/`@3345` "discarded section"). Needs data placement for shared literal pieces (tool lane), then drop the guards.
5. By size: `python build/alch35/lsown.py 8 200` (after `t/targets.py 100000 > build/alch35/targets.txt`). The `0x1DD7C0`-`0x1DDC00` tail is template members (`igTDataList<T>`), out of address order: leave them.

## What worked
- Function-table callbacks (`func_001D3FB0`/`func_001D6C10` register them) written with the table's typedef signature from the unit's top (`igIntersectionFunction`, `igExtendByRayFunction`...) and downcast locals (`igAABox* box = (igAABox*)a;`): fixes `s0`/`s1` swaps.
- Early-exit pairs as one `if (a || b) return false;`: gives the original's shared `b end` block.
- `float len = ray->_len;` before the end-point stores (one load instead of three).
- Scripts in `build/alch35/`: `try1.sh rN.c rN.decl` (blocks file `//== NAME`, `#nm` line for a guard), `t/chk.py` output in `f.chk`. Refresh `clean.c` from the unit after each commit.

## Avoid
- `getMeta` in C outside `NON_MATCHING`; instantiateVtable bodies (deadcopy1).
- Never run gates while editing the unit. Gates take about 1-2 minutes here.

## Half-done
Nothing uncommitted. No gate proposals.
