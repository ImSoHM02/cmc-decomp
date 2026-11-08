# game41 hand-off (2.3 register rule, game opcode handlers)

Base: main 5f14627. Read first: `docs/matching-notes.md` section 4 ("2.3 register rule"); log `## game41`.

## Done
- Exact and linked: `func_003B7950` (game_3B1960), `func_003A60C0` (game_39B9F0), `func_003A63C0`,
  `func_003A8F70`, `func_003A9BC0` (game_3A63C0, new C).
- `func_003AA0C0` NonMatching, 1 diff (known difference 1); its gate WARN needs a
  `config/gate_known.txt` entry (fp `4af9280ef14b`), not yet added.

## What worked
- Index local `s32 index = func_0032E310(...)` (`u8` only where the game has `andi 0xFF`).
- Operand local before the actor when our operand is one register too low (`$v1` vs `$a0`);
  after the actor when it is one too high (`$a0` vs `$v1`, `func_003A63C0`).
- Each branch returning `1` itself when the game sets `$v0 = 1` in each arm (`func_003A8F70`).

## Open targets, in order
1. Bare handlers from `build/game41/bareidx.py` (size order): `func_003B7860`, `func_002C24B0`,
   `func_002D0BF0`, `func_003B3080`, `func_003B43A0`, `func_003B4BE0`, `func_003A7EF0`,
   `func_003AA1D0`... Several need `D_0048FDE0` (0x0A-byte per-index records at 0x19E, 0x2D9) or
   `UnkCamVec` by-value passing (`func_002C24B0` copies `actor->cur.pos` through `func_002C26B0`).
2. `func_003A9260`: row in `hard-functions.md` (bit-field `andi 0xFF` + `blez`).
3. The rest of the `callidx.py` list is not this rule (loops, `div1`, structure).

## Scripts (build/game41/, untracked)
- `callidx2.py` (defined names of the guarded call-index bodies), `runall.sh` (fdiff them),
  `bareidx.py` (bare candidates by size), `sa.sh UNIT FUNC` (compact assembly),
  `addrows.py`, `rows2.py`, `fdiff.py`, `dd.sh`, `sub.py` (copies of reread4's).
