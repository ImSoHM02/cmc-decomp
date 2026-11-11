# refit1 hand-off (2026-11-12)

Read `docs/compiler-id.md` "Open differences after cpatch9 (refit1, 2026-11-12)" and `docs/matching-log.md` "## refit1".

Done:
- Refreshed kdsurvey1's survey: 716 guarded game functions under 100%; 64 rows (17,260 B) cite only
  closed differences (1, 2, 7, 9, 31, 32), 39 of them at 90% or more. List: lane's `build/refit1/closed.tsv`
  (regenerate: `guarded.py . REPORT > guarded.tsv`, then `closedsel.py guarded.tsv docs/hard-functions.md
  config/gate_known.txt closed.tsv`).
- `func_00379760` exact under its guard but held back at the merge (ruling refit1: the empty
  `else if (mode == 3) {}` arm is refused); it stays guarded, with its row and gate_known line.
- Rows updated: `func_002CD190`, `func_002CE980`, `func_00331140`, `func_00367350`.

Open targets, in order (from closed.tsv, 90%+):
1. `func_002CE980`: exact with `func_0032D660(u8 slot, u8 on)` declared in game_2CB350 only; needs a
   ruling (the definition in game_32B1C0 must stay `s32 on`: `u8` there changes 21 bytes).
2. `func_002CD190`: 4 words, `igRef` release keeping `&board->refB8` in `s0`.
3. `func_00331140`, `func_00367350`: colouring only (6 words); try `tools/mwdump.py`.
4. Not yet rescored: `func_0035A3A0` (94.2), `func_002E6000` (96.8, diff 7), `func_003AE180`,
   `func_0037AD60`, `func_00326A50` (diff 2), `func_002D2D90` (diff 7) and the rest of closed.tsv.
5. Rescored, structural (37-83 words, rows understate): `func_002CDC00`, `func_002CE3F0`,
   `func_002CCC60`, `func_002D2170`, `func_002D1CF0`, `func_002D03E0`, `func_002F9B30` (frame 144 vs 128).

What worked: re-check the row's cited difference first; many are gone and only a type or a written-out
inline is left (`s32` for a `u8` loaded and compared, `s16` locals where the game has `lh`).
Avoid: `igRef<T> *ref = &x->ref; *ref = NULL;` for `func_002CD190` (79 words).

Setup note: the first setup failed on missing alchemy asm (stale split); `python configure.py --split`
then setup again fixed it.

Scripts (lane `build/refit1/`): `closedsel.py`, `guarded.py`, `classify.py`, `getblk.py UNIT NAME OUT`
(guarded body to a blocks file), `bare.py UNIT BLOCKS` (put exact bodies in bare), `rows.py` (one-off).
