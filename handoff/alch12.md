# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch112 (2 exact and linked: `0x1DC2B0` nlerp, `0x1DB640` determinant). alch109's
hand-off is in git history.

## Helpers available
- `igFabs`, `igDet2x2`, `igDet3x3` (Graphics Gems I form) in `include/alchemy/igMath.h`;
  `sqrtf` from `<math.h>` (emits `sqrt.s`; igTypes.h now includes it).
- `igVec3f::dot`, `igQuaternionf::length()` in `igTypes.h`; `igSphere::isEmpty()` in `igSphere.h`.
  The det inlines are free functions (like `igFabs`): ruling asked for.

## Key findings
- Inline function boundaries stop MWCC reusing loads made before them (alch109).
- `0x1DB640`: register colouring follows the order of the declaration list, the load order
  follows the assignments. `float a1, a2, ..., d4;` in one list, then assigned row by row, was
  the lever (Graphics Gems style). Try this split on other colouring puzzles.
- `0x1DC2B0`: an if/else loading `b` in both arms fixed the delay slot and `mul` operand order.

## Open targets, in order
1. `0x1D6E20` (13 colouring diffs): try the matrix elements as locals declared in one list and
   assigned in another order (the 0x1DB640 lever).
2. `0x1D7830` (38): far point computed y,z,x (target x,z,y); try the same split-declaration
   lever on dx/dy/dz and the far point, or an if/else shape.
3. `0x1D6A40`: done (units5: `tools/cc.py` gives the literal one section per pool copy; no unit split, the unit is still `alchemy_1C9820`).
4. alch70's list: `0x1D81A0`, `0x1D41C0`/`0x1D4290`, `0x1D73B0` with `0x1D4C60`, `0x1D7F90`,
   `0x1D4B70`, `0x1DBE00`; then by size. Graphics Gems I code (inverse.c, det, adjoint) may
   be the source of other matrix helpers here: `0x1DB3E0` (adjoint) is the next guess.

## What worked
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS [--keep]` (1-2 s per run);
  `build/alch112/runv.sh PREFIX` scores every `build/alch112/b/PREFIX*.c`.
- Then `bash build/<lane>/gates.sh`, then `tools/unguard_loop.sh` (about 30 s here).

## Avoid
- The worktree guard refuses compound commands with loops, `$(...)` arithmetic or heredocs
  plus a build. Write files with the Write tool and loop inside a script file.

## Half-done
Nothing uncommitted. Rows: `hard-functions.md` alchemy_1C9820 rows for 0x1D6E20, 0x1D7830;
`matching-log.md` "## alch112", "## units5".
