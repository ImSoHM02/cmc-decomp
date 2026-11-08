# Hand-off: game40

Medium game functions (50-150 words) with no `hard-functions.md` row. No new exact function.
`func_003BE560` (`game_3BC880`) went in as NON_MATCHING (its declaration now returns `u16`);
`func_003C5880`/`func_003C5980` stay assembly with a row. Gates clean. Read
`docs/matching-log.md` "## game40". Scripts in `build/game40/`: `med.sh UNIT...` lists open
50-150-word functions with no row; game38's `small.sh`, `rows.sh`, `putnm.py`, `dropnm.py`.

## What worked
- `try.sh` with a `//== NAME` block then `#nm` as its first line re-scores a guarded body.
- `med.sh` on the three units: `game_317E20` has no unrowed medium function left.

## Avoid
- `func_003C5880`/`5980`: kd7 (`cvt.w.s`) and 2.3 drops the `s16` return narrowing even for
  `return (s16)(...)` or an `s16` local; the body without it WARNs in equiv_check.
- `func_003BE560`: two `for (j < 8)` loops are worse than eight statements.
- `func_003322F0`/`func_003323E0` (`game_32E630`): `cvt.w.s` (kd7).
- Heredocs and `for` loops calling scripts are refused by the worktree guard; write scripts
  to `build/game40/` with Write and run them plainly.

## Open targets, in order
1. `func_00335150` (`game_32E630`): a deleting destructor of a class with `igRef` arrays
   `[11]` at 0x00 and 0x2C and `UnkLight *[2]` at 0x58. Body: for each i < 11 with the
   0x2C ref set, `n = ref->child(0)` (vfunc 0x58, `UnkSceneNode`), `func_00317000(n, ref2C)`,
   `func_00214590(n, ref2C)`, `func_00214590(n, ref00)`, then both refs `= NULL` (inline
   release); then `func_00334D60(lights[i], 1)` for the two lights; then the compiler's
   `__destroy_arr` (`func_00100200`) with the outlined ref dtors `func_00278E10` (0x2C array)
   and `func_00278E90` (0x00 array); `func_0014F780` when `(s16)flags > 0`. Needs the two
   outlined `~igRef` instantiations to carry those names (ask the orchestrator about symbols).
   `func_00335580` is its sibling (12 `nop`s; `instantiateFromPool__16igLightStateAttr`).
2. `func_003BC9F0` (`game_3BC880`): fills `ai->unk00`/`values` with the live actors passing
   the arg's flag bits (0x115 card id, bits of info 0x10/0x11, `actor->unk140` against a
   `u16` at `D_0048FDE0` + 0x8C8 + 0x6C * side): needs a 0x6C-byte per-side record type; kd4.
3. `func_003C5680`, `func_003C6A80`, `func_003CC4C0` (cvt), `func_003C0DB0` (cvt), `func_003BE380`
   (cvt) in `game_3BC880`.

## Rows to read
`docs/hard-functions.md`: `func_003C5880`, `func_003BE560`.
