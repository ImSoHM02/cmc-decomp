# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch183 (0x1D66B0 exact and linked; the other sphere tests share one dx/dy colour swap).

## Helpers available
- `igFabs`, `igDet2x2`, `igDet3x3`, `igLengthSquared` in `include/alchemy/igMath.h`.
- `igVec2f::set` (alch153), `igVec3f::set`/`dot`, `igVec4f::set`, `igQuaternionf::length()`.
- vecops1: inline member-wise `operator=` and copy constructors on igVec2f/3f/4f.

## Key findings
- alch153: adda/madd fusion happens at macro expansion in code-selection order; the first
  `a + m1` / `+ m2` pair holds the one ACC until its `madd`.
- alch180: a branchy 0/1 with no `andi` in a bool function is `return <float compare>`.
- alch183: in an `int` function, `if (c) return 1; return 0;` (and `? 1 : 0`, `if (!c) return 0`)
  folds into a bool with `andi 0xFF`; an `int result;` if/else-if/else chain over 2/1/0 keeps
  the target's plain branches (`bc1f end` with `v0 = 0` in the slot; `b end; li v0, 1`).

## Open targets, in order
1. Sphere tests `0x1D74A0` (6), `0x1D7010` (6), `0x1D7310` (13): only dx/dy colours swapped
   (target dx f4, dy f5, dz f3). Dump `build/alch183/d_b1`: x's values need numbers between
   y's and z's (ours x < y < z, declaration order); see the row. 0x1D7310 also wants the result chain with inline squares (`c3.txt`, 12 by try.sh but
   one word longer than the target: its last block falls through, no `b`).
2. `0x1D7F90` skinning (guarded, 38): only the fusion order (ours y, z, x; target x, y, z).
3. Weighted adds (row "weighted adds", guarded): `0x1CC640`/`0x1CAB20`, `0x1C9EF0`/`0x1CA4D0`.
4. `0x1D41C0` (24), `0x1DBE00` (23 with component locals, not kept), `0x1D7830`, `0x1D6E20`.
5. Bare by size (`sizes.py 100 300`): `0x1D9F90` (matrix copy, 128-bit), `0x1DB9E0`,
   `0x1DC3C0`, `0x1D5FB0`, `0x1D4290`, `0x1D8400`, `0x1D6AF0`, `0x1D71F0`, `0x1DB8C0`,
   `0x1DBCE0`, `0x1DBF80`, then `0x1D4C60`/`0x1D73B0` (row). Skip `0x1D9B10`,
   `0x1DB710`/`0x1DB7E0`, `0x1D8250` (VU0), the `vfuncDC` sprintf bodies, `0x1D90E0`/`0x1D9160`, `0x1DD7C0+`.

## What worked
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS [-v]`, then gates and `tools/unguard_loop.sh`.
  try.sh's diff count can disagree with the gates' objdiff score: run the gates before keeping
  a changed guarded body (alch183's 0x1D7310 c3 was "12" but a gate "worse").
- Scripts in `build/tools-shared/worker_tools/alch180/` (main checkout): `extract.py`, `ovr.py`
  (then `tools/mwdump.py ... --src-override`, `tools/mwdump_read.py DIR --class FPR`), `guard.py`, `sizes.py`.

## Avoid
- The worktree guard refuses heredocs, `cd X && sed > file` chains and `git` in pipelines:
  write block files with the editor, run `bash build/alch183/gates.sh` plainly.

## Half-done
Nothing uncommitted. Rows: hard-functions.md alchemy_1C9820 "sphere functions" (alch183 part),
`func_001D7F90`, 0x1D41C0, 0x1DBE00, "weighted adds"; matching-log "## alch183".
