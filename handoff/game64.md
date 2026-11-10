# game64 chain hand-off (after game98; volume in game code, compiler cpatch9)

Candidate list: `labels.py` has run dry; pick by hand. Scripts in `build/game98/` (copied from
`worker_tools/game98/` if the orchestrator saves them): `mkblk3.py UNIT FUNC DEFLINE REPL.json OUT`
turns a guarded region plus [old, new] replacement pairs into a `try.sh` block, so a variant is
one JSON file and one run. `guard.py`/`row.py` as before.

Done by game98 (build byte-identical):
- `UnkSave`/`UnkSaveEntry` are in `cardman.h` (`D_00509930` is `UnkSave`; entry byte 0x08 is
  `round`), and `func_003D4CF0(UnkCardRecord *)` is declared there once. game_341B00's slot view
  now uses `entries[]` too. No `u8 D_00509930[]` declarations are left.
- `func_00338C80` exact and unguarded: `0 <= call(...)` gives `slt at, v0, zero`.
- `func_002F3DA0` at 21 (guarded): step 5 written through `D_00509930.entries[unk010]` and a
  `u8 *round` pointer; `> 99` for `slti at`. Only register choice is left (its row).

What worked
- Constant-first compares (`0 <= x`, `x > 99`) for `slt(i) at`; `>=` gives `v0`.
- Whole-entry expressions `D_00509930.entries[D_0050A250.unk010].field` instead of a `row`
  pointer: a pointer local adds the `+0x98` base the game never forms.

Avoid: the `unkCC` retype (separate lane), `func_003ABB80`, `func_002B8150`, `func_002A9BB0`,
`func_003060A0`, `func_003B8C70`, `func_00306210`, `func_0033FAA0`, `func_002F5560`,
`func_002F28F0`, `func_002A9900`, `func_002A96B0`, `func_002A97E0`, `func_0033A910`,
`func_002AA630`.

Open, in order
1. `func_002F4370` (438 asm lines, pad input on the card screen: bits 0x10/0x40/0x80/0x20/
   0x4000/0x2000 of `D_00486652`/`D_004867AA`; not started), then `func_002F3180` (776 lines).
2. `func_002F3DA0` (21): the copies in another order, or an entry pointer set before the call.
3. `func_002F3010` (48; 46 with a default-first `switch (error)`, which needs a ruling first).
4. `func_00338D70` (2): unchanged; try a register dump.
5. `func_00393A40`, `func_003BAAB0` rows.
Rows to read: `docs/hard-functions.md` rows of the functions above (search the name).
