# Hand-off: chain game23

Both units are C in `config/main.yaml`; every function not listed exact is `INCLUDE_ASM` or a
`#ifdef NON_MATCHING` body, and the full build is byte-identical. Exact: 32 of 64 in `game_3654B0`,
26 of 64 in `game_2D2310`. `NON_MATCHING` with rows: 19 in `game_3654B0`, 27 in `game_2D2310`.

## Open targets, in order
1. `game_2D2310`, not written: `func_002D4510`, `func_002D4890`, `func_002D6680`, `func_002D7990`, `func_002D7D00`, `func_002D89C0`, `func_002D8DA0`, `func_002D9240`,
   `func_002D6A60`, `func_002D2FA0` (large). `func_002D24B0` needs the real prototype of
   `func_0032D640`: three other units disagree, and this unit's new declaration is `(u8, f32 *, f32)`.
2. `game_3654B0`, not written: `func_0036DA40`, `func_0036C930`, `func_0036D0F0`, `func_0036C1C0`,
   then the large highlight makers `func_003654D0`, `func_00365C60`, `func_003674E0`, `func_00367E90`,
   `func_003687C0`, `func_003690F0`, `func_00369D30`, `func_00369FD0`, `func_0036AAD0`.
3. Near-misses with a next step in their rows: `func_002D7870` (91%, tail only), `func_002D2730` (89%),
   `func_002D5220` (84%), `func_002D62F0` (78%), `func_002D57F0`, `func_002D51F0`, `func_002D2310`.
   `func_002D6200` and `func_002D8550` wait for a one-object view.

## What worked
- Batches with `build/game23b/it.sh UNITADDR FRAG FUNC...`; `apply.py` re-applies a fragment over its guard.
- Read the asm behind each gate finding: it found wrong readings of m2c (`func_002D5080`'s accept logic,
  `func_002D5CA0`'s pick loop, the bit field in `func_002D2D90`).
- `func_002D5F60` went exact once `on` was a local with the `movz` and case 0 fell into case 1.
- Symbol renames: `func_0029BBBC` is `memset`, `func_0029CF08` is `qsort`, `func_002A64E8` is `fptoui`
  (a `(u16)` cast of a float calls it), `func_002A46A8` is `__divdi3` (plain `s64 / n`).

## What to avoid
- A prototype line in this unit's `s32 func_XXX(void);` list hides a mismatch: with other arguments the
  compiler makes a C++ overload ("not in base" in `fdiff.py`). Fix the list line when you write the function.
- Copying a lane's `build/` folder over yours overwrites `gates.sh` and `report_start.json`.

## Half-done work
- A local actor is a `u8 buffer[0x268]` stand-in in `func_002D7320` and `func_002D8660`: a real class
  (actor, info, constructor) is the next step.
- `UnkClipAnim`, `UnkClipAnimList` in `game_3654B0.c` view a clip's word 0 (`unk00` stays `s32`).

## Rows and files
- `docs/hard-functions.md`: rows marked `open (game23b)` and `open (game23)`.
- `handoff/game23-gate-proposals.txt`: 17 proposed `config/gate_known.txt` lines, three marked UNCONFIRMED;
  the `func_0036C6F0` line replaces line 235.
- Scripts in `build/game23b/` (not tracked).
