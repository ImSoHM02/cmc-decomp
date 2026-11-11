# refit hand-off (refit2, 2026-11-12)

Read `docs/matching-log.md` "## refit2" and the rows named below. List: regenerate with
`python build/refit2/guarded.py . build/refit2/report.json > build/refit2/guarded.tsv`, then
`python build/refit2/closedsel.py build/refit2/guarded.tsv docs/hard-functions.md config/gate_known.txt build/refit2/closed.tsv`
(scripts in refit2's lane `build/refit2/`; copy them to the shared worker_tools).

Done by refit2: 5 exact and unguarded (`func_003855F0`, `func_003731F0`, `func_002F5FA0`,
`func_0038D3B0`, `func_002F8190`); 6 drafts closer; 15 rows updated, 3 moved to hard-functions-done.

Open targets, in order:
1. Not yet rescored (closed.tsv, 90%+): `func_003AE2E0` (94.3), `func_002FBFB0` (93.2),
   `func_002C2710` (93.7), `func_002C2990` (96.8), `func_002BA3A0` (92.8), then the rows under 90%.
2. Colouring only, one register dump each (`tools/mwdump.py`): `func_002E6000` (i/actor a0/v1),
   `func_0038B070` (z/z0), `func_00377B20` (width/z), `func_00373130` (req/sound s0/s1),
   `func_002D2D90` (a2 for free temporaries), `func_0035A3A0` (parameters coloured first).
3. `func_00326A50`: one `add.s` operand order left (`f32 dy = 0.0f` form); try a vector with y = 0.
4. refit1's leftovers: `func_00331140`, `func_00367350` (colouring), `func_002CD190` (igRef).

What worked: re-score first; many rows were stale. Levers this lane: operand order of `|` and
comparisons (`info->x > actor->y` when the game loads `info` first), local declaration order for
load order, `u32 lo = (u16)(...)` where the game extends once (ruling sig25), negated `if` arms for
`bnez` layouts, an `else` arm where the game jumps straight to the tail call.
Avoid: positive-condition rewrites of `func_003C6EB0` (30 words); `u8 hit` in `func_003AE180`.

Skip (rulings or open differences): `func_00379760`, `func_002CE980`, refit1's structural list,
rows citing 3, 4/33, 16, 20, 21, 22, 28; `func_002BB350` (struct-copy tail), `func_002AFAA0`.

Scripts (`build/refit2/`): `look.sh UNIT FUNC TAG` (row, guarded body, score), `t.sh UNIT TAG`,
`getblk.py`, `bare.py`, `guard.py`, `rowedit.py` (one-off), `guarded.py`, `closedsel.py`.
