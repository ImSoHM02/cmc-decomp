# game64 chain hand-off (after game99; volume in game code, compiler cpatch9)

Candidate list: `labels.py` has run dry; pick by hand. `mkblk3.py` (game98) was not saved in
`worker_tools/`; game99 used `build/game99/ed.py IN OUT PAIRS.txt` instead (pairs written as
`<<<` old `===` new `>>>`; a variant is one pairs file and one `try.sh` run), plus
`rows.py ROWS.txt` (replaces or adds hard-functions rows by their unit/function prefix).
`tools/mwdump.py` refuses the game's compiler build (no profile), so no register dumps.

Done by game99 (build byte-identical, gates 4/4):
- `func_002F3010` 48 -> 46: step 1 `switch (error) { default: return 1; case 0: ... }`, step 2
  `case 0:` falling into `default: return 1;` (the game's step-2 blocks exactly).
- `func_002F4370` written and guarded (59 of 417, register choice only): card screen pad input.
  Externs for the pad words and `func_00306210`/`func_003063C0` sit above it at file scope.

What worked
- A `case 0:` that falls into `default: return 1;` when the game's error branch jumps to the
  body's own trailing `return 1` block.
- `a - b <= c` for `slt at` with the `<=` side's block first (0x40 case of `func_002F4370`).

Avoid: the `unkCC` retype (separate lane), `func_003ABB80`, `func_002B8150`, `func_002A9BB0`,
`func_003060A0`, `func_003B8C70`, `func_00306210`, `func_0033FAA0`, `func_002F5560`,
`func_002F28F0`, `func_002A9900`, `func_002A96B0`, `func_002A97E0`, `func_0033A910`,
`func_002AA630`.

Open, in order
1. `func_002F3180` (776 asm lines, not started).
2. `func_002F4370` (59): `u8 n` gives the right registers but re-masks n per case; find how
   the game keeps a `u8` without the mask (row).
3. `func_002F3010` (46): step 1's lone `b epilogue` block; step 2's divide registers (row).
4. `func_002F3DA0` (21): an `UnkSaveEntry *entry` before the call (row).
5. `func_00338D70` (2): needs a dump; parked until mwdump has a profile.
6. `func_00393A40`, `func_003BAAB0` rows.
Rows to read: `docs/hard-functions.md` rows of the functions above (search the name).
