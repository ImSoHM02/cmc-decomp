# Hand-off: game36

New C for small `INCLUDE_ASM` game functions. 26 new exact (all unguarded) in `game_300F70` (4),
`game_33D360` (4), `game_2B2C00` (4), `game_2C3500` (14). Gates clean. Blocks files and the
size-listing script are in `build/game36/` (`small.sh UNIT [maxwords]` lists a unit's open
functions smallest first); read `docs/matching-log.md` "## game36" for the forms.

## What worked
- Declarations go straight into the unit's `extern "C" {` block in src before `try.sh` (an
  `@head` block lands before the unit's typedefs, so it can't use them).
- Bodies in a C++ unit need `extern "C"` on the definition when the unit has no prototype,
  otherwise objdiff says "not found (base)".
- Deleting destructors: `if (obj) { dtor(obj); if ((s16)flags > 0) func_0014F780(obj); } return obj;`.
- A `movz` then `sltu` return is a `bool` return of `x ? 1 : 0`.
- Script opcodes that only advance `D_0048FD40.pos` (`D_0048FD9C` in asm) match with `.pos += n`.
- Register order of independent float subtractions follows declaration order of the locals.

## Avoid
- Loops over a table with index + byte offset counters (difference 3): `func_00304970`,
  `func_003049C0`, `func_00305E40`, `func_00305E80`, `func_002B5E80`, `func_002B7580`, `func_002B4A40`.
- `func_002FF330` (cvt.w.s), `func_002B7700` (madd.s): differences 7 and 2.
- `func_00340630`/`func_00340690`: igBlendFunctionAttr class methods (vfunc calls).
- Bash heredocs and `sed '53r file'` are refused by the worktree guard; use Write/Edit.

## Open targets, in order
1. `game_2FC0B0` rows (`func_00300EB0`/`EF0`/`F30`: same C exact in `game_300F70` gives
   `sltiu` here; `func_002FF9E0`), then the 28-word functions there (`func_002FC300`, `func_002FDCB0`).
2. `game_2C3500`: `func_002C7A50` (20), `func_002C36D0`, `func_002C7360` (28).
3. `game_2B2C00`: `func_002B4C50` row; `func_002B2C00`, `func_002B6520` (28).
4. `game_33D360`: `func_0033DB70`, `func_0033E5C0`, `func_00340270` (28).
5. Units game35 listed (`game_2E7D50`, `game_373860`) and the next by count.

## Rows to read
`docs/hard-functions.md`: `func_002B4C50`, `func_00300EB0`..., `func_002FF9E0` (game36).
