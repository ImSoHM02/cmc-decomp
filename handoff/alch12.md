# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch180 (0x1D6190 and 0x1D81A0 exact and linked; 0x1D7F90 guarded at 38).

## Helpers available
- `igFabs`, `igDet2x2`, `igDet3x3`, `igLengthSquared` in `include/alchemy/igMath.h`.
- `igVec2f::set` (alch153), `igVec3f::set`/`dot`, `igVec4f::set`, `igQuaternionf::length()`.
- vecops1: inline member-wise `operator=` and copy constructors on igVec2f/3f/4f (they moved
  none of this unit's guarded bodies, alch180).

## Key findings
- alch153: adda/madd fusion happens at macro expansion in code-selection order; the first
  `a + m1` / `+ m2` pair holds the one ACC until its `madd`.
- alch180: a branchy 0/1 (`bc1t; li v0,1; daddu v0,0; b end`) with no `andi` is a `bool`
  function returning a float compare; an `int` return adds `andi v0, 0xFF`.
- alch180: in the morph loops, loads hoisted above the `+=` stores mean locals; the products
  as locals (`float x = w * target[0];`) gave the target's FP colouring, plain loads didn't.

## Open targets, in order
1. `0x1D7F90` skinning (guarded, 38): only the fusion order (ours y, z, x; target x, y, z).
2. Weighted adds (row "weighted adds", guarded): `0x1CC640`/`0x1CAB20`, `0x1C9EF0`/`0x1CA4D0`.
3. `0x1D41C0` (24), `0x1DBE00` (23 with component locals, not kept), `0x1D7830`, `0x1D6E20`.
4. Bare by size (`build/alch180/sizes.py 100 300`): `0x1D9F90` (matrix copy, 128-bit),
   `0x1DB9E0`, `0x1DC3C0`, `0x1D5FB0`, `0x1D4290`, `0x1D8400`, `0x1D6AF0`, `0x1D71F0`,
   `0x1DB8C0`, `0x1DBCE0`, `0x1DBF80`, then `0x1D4C60`/`0x1D73B0` (row). Skip `0x1D9B10`,
   `0x1DB710`/`0x1DB7E0`, `0x1D8250` (VU0), the `vfuncDC` sprintf bodies, `0x1D90E0`/`0x1D9160`, `0x1DD7C0+`.

## What worked
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS [-v]`, then gates and `tools/unguard_loop.sh`.
- `build/alch180/extract.py src/alchemy/alchemy_1C9820.c OUT` re-scores all guarded bodies.
- Dump of a guarded body: `build/alch180/ovr.py UNIT.c NAME BLOCK OUT.c`, then
  `tools/mwdump.py src/alchemy/alchemy_1C9820.c NAME --src-override OUT.c --out DIR` and
  `tools/mwdump_read.py DIR --class FPR`.
- `build/alch180/guard.py UNIT.c NAME BLOCK NOTE` puts a body in as NON_MATCHING.

## Avoid
- The worktree guard refuses compound commands with redirects to files plus `bash`, heredocs,
  or `git` in pipelines: run `bash build/alch180/gates.sh` plainly.

## Half-done
Nothing uncommitted. Rows: hard-functions.md alchemy_1C9820 `func_001D7F90` (new), 0x1D41C0,
0x1DBE00, "weighted adds"; matching-log "## alch180".
