# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch148 (volume; no exact functions here, four bodies guarded with rows).

## Helpers available
- `igFabs`, `igDet2x2`, `igDet3x3` in `include/alchemy/igMath.h`; `sqrtf` from `<math.h>`.
- `igVec3f::dot`, `igQuaternionf::length()` in `igTypes.h`; `igSphere::isEmpty()` in `igSphere.h`.

## Key findings
- The split declaration lever (one list, assignments after) fixed 0x1DB640 only. On 0x1D7830 it
  moves colours (38 -> 32) but not the structure; on 0x1D6E20 it is worse (19-23 vs 13).
- 0x1D7830 is 61 vs 60 in every form tried: our far point chain is emitted in reverse source
  order with a `nop` after `mtc1 0.5f`; the target does x first, then interleaves z and y.

## Open targets, in order
1. alch70's list. Done by alch148 as NON_MATCHING with rows: `0x1D41C0` (FP colours only),
   `0x1D73B0` (s1/s2 swap only; `0x1D4C60` is the same body for boxes, left bare, block in the
   row), `0x1D4B70`, `0x1DBE00`. Still unwritten: `0x1D81A0`, `0x1D4290`, `0x1D7F90`; then by
   size. `0x1DB3E0` (adjoint, Graphics Gems I) if still unwritten. Skip `0x1DB710`/`0x1DB7E0`
   (VU0 macro code), the `vfuncDC` sprintf bodies (the 1169E0 null-test row) and `0x1DD7C0+`.
2. `0x1D7830`: try the far point through an `igVec3f` scale-add inline returning by value, or a
   lerp-style member with 0.5f (header member, needs a ruling). Best block so far:
   `build/alch117/b/c_33.c` (32).
3. `0x1D6E20` (13): `s0`/`s1`/`s2` (and `max`) split in all 6 orders: 13 each, no change. Low
   priority; next idea is the row lengths through a `matrix` row member inline returning float.

## What worked
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS [--keep]`; `build/alch117/runv.sh PREFIX`
  scores every `build/alch117/b/PREFIX*.c`. Generators: `gen7830.py`, `genb.py`, `genc.py`,
  `gend.py` (0x1D7830), `gene.py` (0x1D6E20).
- Don't run try.sh while gates.sh runs (both build the unit).

## Avoid
- The worktree guard refuses compound commands with `git` plus a pipe or subshell, and heredocs
  plus a build: write scripts with the Write tool, run git commands on their own.

## Half-done
Nothing uncommitted. Rows: `hard-functions.md` alchemy_1C9820 rows for 0x1D6E20, 0x1D7830,
0x1D41C0, 0x1DBE00, 0x1D4B70, 0x1D73B0; `matching-log.md` "## alch148". 0x1D73B0's defuse WARN
is proposed as known in `handoff/alch148-gate-proposals.txt`.
