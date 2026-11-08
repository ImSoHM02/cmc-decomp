# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch109 (0 exact; 4 functions narrowed). alch95's hand-off is in git history.

## Helpers available
- `igFabs(float)` in `include/alchemy/igMath.h`; `sqrtf` from `<math.h>` (emits `sqrt.s`).
- `igVec3f::dot(const igVec3f&)` in `igTypes.h` (accepted).

## Key finding (alch109)
An inline function boundary stops MWCC reusing a load made before it. The target reloads
fields this way in `0x1D7830` (`_radius`) and `0x1DC2B0` (`out->x`). Test-only inlines in a
`//== @head` block reproduce both. New inlines need a ruling first: ask the orchestrator for an
igSphere empty-test member and an igQuaternionf length/normalise member before committing.

## Open targets, in order
1. `0x1DC2B0` quaternion nlerp: only the `bc1f` delay slot and the `-1.0f` mul operand order
   are left once the length goes through an inline. C in the `hard-functions.md` row.
   Next: negate through a quaternion-scale inline on fields, or the lerp through an inline.
2. `0x1D7830`: with the inline empty test, 38 diffs: load order and far-point order are left.
   Next: far point and midpoint through `igVec3f` inlines.
3. `0x1D6E20`: 13 colouring diffs; next: row lengths through an inline per row.
4. `0x1D6A40`: literal-copy question (two `5e-07f` pool copies); spellings don't make a second
   `.lit4`. Probably a question for the orchestrator or tools (`tools/cc.py` placement).
5. `0x1DB640` 4x4 determinant: not tried.
6. alch70's list: `0x1D81A0`, `0x1D41C0`/`0x1D4290`, `0x1D73B0` with `0x1D4C60`, `0x1D7F90`,
   `0x1D4B70`, `0x1DBE00`; then by size.

## What worked
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS [--keep]`; then `bash build/<lane>/gates.sh`,
  then `tools/unguard_loop.sh`.
- `@head` lines are inserted once each, and lines already in the file are skipped (a lone `}`
  gets dropped). Write a head inline on one line.
- Declaration order of locals drives FP colouring (0x1D7510); variable reuse for results.

## Avoid
- The worktree guard refuses compound commands with loops, `$(...)`-computed command names or
  heredocs plus a build. Write files with the Write tool, or loop inside a script file.

## Half-done
Nothing uncommitted. Rows to read: `hard-functions.md`, alchemy_1C9820 rows for 0x1D6E20,
0x1D7830, 0x1DC2B0, 0x1D6A40.
