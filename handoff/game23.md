# Hand-off: chain game23

Both units are C in `config/main.yaml`; every function not listed exact is `INCLUDE_ASM` or a
`#ifdef NON_MATCHING` body, and the full build is byte-identical. Exact: 32 of 64 in `game_3654B0`,
25 of 64 in `game_2D2310`. `NON_MATCHING` with rows: 11 and 8.

## Open targets, in order
1. `game_2D2310`, drafts read but not written, no marker: `func_002D7870` (a switch with a table),
   `func_002D62F0`, `func_002D5F60`, `func_002D5CA0` (has a loop), `func_002D9640` (function statics,
   `func_00100270` runs their constructors), `func_002D2730`.
2. `game_2D2310`, not read: `func_002D2D90`, `func_002D42D0`, `func_002D4510`, `func_002D4890`,
   `func_002D4DB0`, `func_002D5080`, `func_002D5520`, `func_002D5B20`, `func_002D64C0`, then the rest.
   `func_002D24B0` needs the real prototype of `func_0032D640` first (three other units disagree).
3. `game_3654B0`, not written: `func_0036D760`, `func_0036D8E0` (the clip's animation view is the only
   thing missing: `clips[n]`'s word 0, then 0x1C, then 0x10 is an array; `UnkStageClip.unk00` is `s32`),
   `func_0036CD80`, `func_0036CFD0`, `func_0036C770`, `func_0036D560`, `func_0036DA40`, `func_003671A0`,
   `func_00367350`, then the large highlight makers `func_003654D0`, `func_00365C60`, `func_003674E0`,
   `func_00367E90`, `func_003687C0`, `func_003690F0`, `func_00369D30`, `func_00369FD0`, `func_0036AAD0`.

## What worked
- Whole batches; 57 exact in about 15 minutes. `build/game23/go.sh UNITADDR FRAG` applies a fragment and
  prints the differing lines of the functions in it.
- `board->ref58 = func_003690F0(...)` with `igRef` members and an `igRef<igObject>` return: two functions
  of 107 and 318 instructions exact in one pass (`func_00366B80`, `func_00366460`).
- A struct by value: `s32 func_00366360(UnkBoardCell cell)` gives the callee's copy loop.
- An inline over the block the game repeats: `tileIndex(id)`, exact in 12 functions.
- Bit fields read through `u16` members narrow to `lbu` by themselves (`UnkTileDef`).
- Functions that look empty but return `$a0`: `void *func_002D7820(void *object) { return object; }`.
- `s32 base`, `s32 value` instead of `u8 base` drops the `andi` (`func_0036AA20`).
- Comparators: `s32 x = *a; s32 y = *b;` gives `slt`, used three times, so not a compare local.

## What to avoid
- m2c drafts through `build/game23/dr.sh` hide `return` lines: read `$v0` in the asm. These units return
  1, 0x80 and 0x81.
- The harness refuses compound commands with a shell variable path, `git -C .`, or computed `awk -v`.
- `apply.py --exact` keeps anything with a float literal guarded; lui-loaded ones have no own data:
  `build/game23/ed7.py UNIT FUNC...` takes the guard off.
- `D_0048FDB4`..`D_0048FDC0` and `D_0048FD9C` are one object by the store order (`func_002D6200`,
  `func_002D8550`); don't expect these to go exact without a one-object view.

## Half-done work
- `include/game/board.h` is new: `UnkBoardView` is a view of the board that `game_35A5E0.c` has as a
  local `UnkBoard`. A types lane can merge them; `UnkCamAnim` in `game_3654B0.c` is `UnkCamEntry` in
  `game_2BFB00.c`.
- `func_002D57F0` differs in registers only; see its row.

## Rows and files
- `docs/hard-functions.md`: rows marked `open (game23)`, and the other rows of these units.
- `handoff/game23-gate-proposals.txt`: 5 proposed `config/gate_known.txt` lines.
- Scripts in `build/game23/` (not tracked).
