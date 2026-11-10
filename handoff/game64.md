# game64 chain hand-off (after game90; volume in game code, compiler cpatch9)

Candidate list: `build/tools-shared/worker_tools/game89/labels.py` and `cands.py` (copy both to
`build/LANE/`, point `labels.py` at your `cands.py`); `py -3 build/LANE/labels.py` lists
`labels words unit name jals`, fewest first. Write blocks with the Write tool; the harness
refuses heredocs. `tools/lane/try.sh` scores one block per run.

Done by game90 (build byte-identical, gates 4/4, 0 worse):
- `UnkRanks` moved to `include/game/ranks.h` (game_32B1C0, game_3B1960). Not in `battle.h`:
  game_2E2C60 declares `D_005097C0` as `u8[]` (lines 596-598, 667), a conflict to sort out there.
- Exact and unguarded: `func_0032E100` (the func_003B8290 levers), `func_002C70E0`, `func_0039B000`.
- New NON_MATCHING with rows: `func_00383A90` (registers, an inlined-helper look), `func_003ABA70`
  (registers plus difference 33).

What worked
- `s32 id = func_002AF9B0(...)` (a `u16` return kept as `s32`) puts the result straight in `s0`.
- `switch` bodies follow source order: write the cases in the game's body order; empty cases up to
  the jump table's last index (`case 2: case 4: case 7: case 8: break;`).
- `x -= a / b` on a `u16` re-masks the quotient; `x = x - a / b` does not.
- `if (v > 999)` gives `slti at`; `v >= 1000` gives `slti v1`.
- Bitfields here are allocated low bits first: the high nibble is the second `:4` field.
- A table copied by `lq`/`sq`: a 16-byte struct copy from the extern (`UnkCellIds table = D_00424580;`).

Avoid
- `func_002A9900`, `func_002A96B0`, `func_002A97E0` (game_2A7270): `new`/`delete` of the object at
  `D_00486518`, built on `func_00320A10`/`func_00321470` (UnkScene's constructor/destructor in
  game_31DE60). They need class modelling and symbol renames (orchestrator call).
- `func_0033A910`: Alchemy matrix calls plus a virtual call.

Open, in order
1. labels.py rows not tried: `func_003B8580` (game_3B1960), `func_00305BF0`, `func_003395D0`,
   `func_00302410` (0 jals), `func_00393A40`, `func_002B4CC0` (0 jals), `func_002B7ED0` (0 jals).
2. `func_00383A90` row: needs a ruling on a helper, or a header inline found in other code.
3. `func_00381270` registers (row): a dump of the register order, else difference 3.
4. `func_002F28F0`, `func_003BAAB0` rows' next steps.
5. `func_00396DE0`, `func_00324E50`: rows only, need a new idea or a ruling.

Rows to read: `docs/hard-functions.md` the game88-game90 rows (end of the main table).
