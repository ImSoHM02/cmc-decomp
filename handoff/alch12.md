# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch117 (no new exact functions; source unchanged). alch112's hand-off is in git
history.

## Helpers available
- `igFabs`, `igDet2x2`, `igDet3x3` in `include/alchemy/igMath.h`; `sqrtf` from `<math.h>`.
- `igVec3f::dot`, `igQuaternionf::length()` in `igTypes.h`; `igSphere::isEmpty()` in `igSphere.h`.

## Key findings
- The split declaration lever (one list, assignments after) fixed 0x1DB640 only. On 0x1D7830 it
  moves colours (38 -> 32) but not the structure; on 0x1D6E20 it is worse (19-23 vs 13).
- 0x1D7830 is 61 vs 60 in every form tried: our far point chain is emitted in reverse source
  order with a `nop` after `mtc1 0.5f`; the target does x first, then interleaves z and y.

## Open targets, in order
1. alch70's list (untouched for several lanes, start here): `0x1D81A0`, `0x1D41C0`/`0x1D4290`,
   `0x1D73B0` with `0x1D4C60`, `0x1D7F90`, `0x1D4B70`, `0x1DBE00`; then by size.
   `0x1DB3E0` (adjoint, Graphics Gems I) if still unwritten.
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
Nothing uncommitted. Rows: `hard-functions.md` alchemy_1C9820 rows for 0x1D6E20, 0x1D7830;
`matching-log.md` "## alch117".
