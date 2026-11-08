# Hand-off: game34

New C for small `INCLUDE_ASM` game functions (not near-miss sweeps). 32 new exact in
`game_2E7D50` (20) and `game_373860` (12), all unguarded; gates clean.
Blocks files kept in `build/game34/` (`b2e7.txt`, `b2e7b.txt`, `b373.txt`, `b373b.txt`,
`b373c.txt`) show the form that works.

## What worked
- Smallest first from `asm/nonmatchings/game/<unit>/`, m2c draft only for the shape; many
  handlers are `return 1` / `return 0x80` / one call then `return 0x81`. The script-state
  struct (`D_0048FD40`) and `D_0048FDE0.vars` reach every global in these units.
- One `try.sh --keep` per batch, gates, then `tools/unguard_loop.sh` per unit.
- Parameter types from the callers (`grep` the callee in other units' `src/`):
  `func_00377530(UnkKeyMgr *)` from game_36EB00, `func_00371B20` for the voice bank.

## Avoid
- `@head` traps: each line goes in once and is dropped if the unit already has the same line,
  so `extern "C" {` / `}` and repeated pad names (`char pad00[0x38];`) vanish silently.
  Write `extern "C"` on every declaration and give pads unique names.
- `@head` lines go after the includes, before the unit's own typedefs: use
  `struct UnkKeyItem *` (elaborated) when a block needs a type the unit defines.
- Loops over `p->arr[i]` in 2.3 walk a pointer (known difference 3): don't spend attempts.

## Open targets, in order
1. Remaining small `INCLUDE_ASM` in `game_373860` (24-32 words): `func_00375870`,
   `func_003774C0`, `func_00377570`, `func_00377940`, `func_00377B20`, `func_00377B90`,
   `func_003775E0`, `func_00376870`, `func_00377CD0`, ... (list with the count loop in
   `matching-log.md` "## game34" method).
2. `game_2E7D50`: `func_002F5190` (byte at `D_0048FF26` = vars + 0x146, but `battle.h` has a
   `u16 unk146` there; settle the field first), `func_002F0080` (an `operator=`-like copy),
   then the 28-56 word ones (`func_002F23E0`, `func_002F52A0`, `func_002F2300`, ...).
3. Skipped by design: `func_002F4250` (unset `$a0` argument), `func_002F57F0` (table in asm data).

## Rows to read
`docs/hard-functions.md`: the three `game_373860` rows (game34); `docs/matching-log.md` "## game34".
