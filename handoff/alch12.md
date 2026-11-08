# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch66 (9 exact: six math-list `arkRegisterFields`, `0x1DA290`, `0x1DA360`, `0x1D4A70`). Earlier hand-offs are in this file's git history (alch48's at `1098c9a`).

## Open targets, in order
1. **By size**: copy alch66's scripts (`build/tools-shared/worker_tools/alch66/` once merged), then `t/targets.py 100000 > targets.txt` and `lsown.py 8 400 | cut -d'|' -f1`. Unlooked-at, 240-320 bytes: `0x1D5FB0` (plane by matrix), `0x1D62A0`, `0x1D70A0`, `0x1D71F0`, `0x1D73B0`, `0x1D7510`, `0x1D7830`, `0x1D4290`, `0x1D8400`, `0x1DA0F0`, `0x1DA910` (quaternion to 3x3), `0x1DBCE0`, `0x1DC2B0`, `0x1DAB70`.
2. **Near misses from alch66** (one honest try each):
   - `0x1D4C60` box contains ray: right shape (`float len = ray->_len`, `if (start || end || func_001D4890(...)) return 1;`), only `s1` (box) / `s2` (ray) swapped, typed or callback form alike. Next: a ray local declared before the box, or the ends computed by an `igRay` inline.
   - `0x1D4B70` box contains sphere: the target computes all six differences, then the squares, then six `r2 <= d` compares, last one `bc1t` to `return 2`. Next: an unrolled-loop or array-of-distances form.
   - `0x1DBE00` quaternion to matrix (twin of `0x1DBED0`): products in the order wx, xx, wy, wz, xy, xz, zz, yy, yz from `x2 = 2.0f * q->x` etc.; the compiler moves `zz` first. Next: `zz` from a different operand order, or the stores in a different order.
3. Skip: `vfuncDC` of the vector meta fields (igStringRef null-test row, as `igIntMetaField::vfuncDC`); `0x1DB710`, `0x1DB7E0` (VU0 macro code, `asm` candidates like `0x1D9B10`); `0x1D6E20`, `0x1D6A40` (`sqrt.s`, no spelling known yet); the template tail `0x1DD7C0`-`0x1DDC00`.
4. Older rows: "box and sphere against plane", "sphere functions", "weighted adds" in `hard-functions.md`.

## What worked
- Math-list field setup in `igIntList::arkRegisterFields`' form (`alchemy_1169E0.c`), storage defined in the unit as `<Class>_k_data` with a `symbol_addrs.txt` entry.
- Box tests with `min.x > max.x` for empty (gives `c.le.s`/`bc1f`).

## Avoid
- After a try that changes `symbol_addrs.txt`, ninja re-splits with the try's C in place: functions put back to `INCLUDE_ASM` stay in `asm/matchings`. Run `python configure.py --split`.
- `tools/unguard_loop.sh` needs an existing report: `build/<lane>/report.json` from setup's gates (there is no `build/report.json`).

## Half-done
Nothing uncommitted.
