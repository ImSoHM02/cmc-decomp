# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch70 (1 exact: `func_001D80B0`). alch66's hand-off is at `90559cf`.

## Open targets, in order
1. **By size**: copy alch66's scripts (`build/tools-shared/worker_tools/alch66/` or `alch70/`), `t/targets.py 100000`. Unlooked-at, 270-330 bytes: `0x1D5FB0` (plane by matrix), `0x1D6AF0`, `0x1D71F0`, `0x1DB8C0`, `0x1DBCE0`, `0x1DBF80`, `0x1DA0F0`, `0x1DC690`, `0x1DAB70`, `0x1D8400` (12 `func_001523F0` calls).
2. **Near misses from alch70** (one honest try each; ideas for the next):
   - `0x1D81A0` blend of 3-float points: shape and order right with `float w = weights[j]; float* t = ...; x, y, z` locals and `dst[k] += w * x`; only FP registers (target: dst in `f0`, x/y/z in `f1`/`f3`/`f2`; ours result in `f2`). `dst[k] = dst[k] + w * x` is the same. Next: an inline vector op (`igVec3f` add-scaled through a reference to `dst`).
   - `0x1D41C0` box corners (and the jump-table twin `0x1D4290`): `corners[0] = box->_min`, `.set(...)` for 1-6, `corners[7] = box->_max` gives everything but `f1`/`f2` swapped for y/z (target loads z->`f2`, y->`f1`, x->`f0`). A 3-float constructor gives the same. Next: three float locals in the target's load order, or a `set` taking a `const igVec3f&`.
   - `0x1D73B0` sphere contains ray: alch66's `0x1D4C60` form (callback form, `float len = ray->_len`, `end` local, `startInside && endInside` -> 2, `||` chain with `func_001D9780` -> 1); `s1`/`s2` swapped exactly as in `0x1D4C60`, also with both parameters downcast. Solve the two together.
   - `0x1D7F90` blended transform (signature now declared): shape right, the `0.0001f` literal links to `D_0046E6A8`; target keeps `w` in `f16`, x/y/z in `f15`/`f14`/`f13`, computes x first and stores it before y/z loads finish. Tried: `+=` of the whole expression, `rx`/`ry`/`rz` locals (the form that made `0x1D80B0` exact), an `igVec3f p` local. Next: `if (w <= 0.0001f) continue;`, or the matrix transform as an inline returning `igVec3f`.
3. Older near misses: `0x1D4C60`, `0x1D4B70`, `0x1DBE00` (alch66's notes at `90559cf`).
4. Skip: `sqrt.s` users (`0x1D7510`, `0x1D7830`, `0x1DA910`, `0x1DC2B0`, `0x1D70A0`, `0x1D6A40`, `0x1D6E20`): no `sqrtf` in `include/` (only `double sqrt` in `math.h`). The sign-bit `fabs` (byte 3 `& ~0x80` through the stack: `0x1D62A0`, `0x1DB2E0` matrix invert returning `igResult`) needs a ruling on a bitfield union spelling first. `0x1DB640` (4x4 determinant, `mula`/`msub` chains). `vfuncDC` of the vector meta fields; `0x1DB710`, `0x1DB7E0` (VU0); the template tail `0x1DD7C0`-`0x1DDC00`.

## What worked
- Point transforms: results in `float rx, ry, rz` locals, then the stores (the target finishes all loads before any store).
- `extern "C"` prototypes for the function-pointer routines once their arguments are read, with the `D_004727xx` pointer types to match.

## Avoid
- After a try that changes `symbol_addrs.txt`, run `python configure.py --split` before building.
- The harness refuses heredocs with `cd`; write scripts with the Write tool.

## Half-done
Nothing uncommitted.
