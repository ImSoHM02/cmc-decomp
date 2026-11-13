# gamefresh units hand-off (gamefresh22, 2026-11-13)

Units: game_33D360, game_337FF0, game_2D9980, game_2D2310, game_2AFC10, game_3A63C0 (`cands.txt`,
100-256 instructions). Read `docs/matching-log.md` "## gamefresh22" and the rows `func_0033FC60`,
`func_003AA6C0`, `func_0033E6D0`, `func_002B1080`, `func_003823D0`.
Scripts in `build/gamefresh22/` (copy them, fix the lane name): `t.sh game/UNIT TAG` (try.sh on
`TAG.txt`), `bare.py UNIT TAG FUNC`, `apply2.py UNIT TAG FUNC` (guarded; the block file needs a
`//== @head` line first, even an empty head), `addrow.py ROWFILE`, `getblk.py`, `cmprep.py A B`
(score changes between two objdiff reports; make one with `objdiff-cli report generate`).

Done (gamefresh22): `func_003AA6C0` back to 89.31% (the sound call's prototype order);
`func_0033FC60` guarded at 50 diff with a row.

What worked: declare a callee with the parameter order of its definition (grep the unit that
defines it): MWCC evaluates the arguments in that order. `(s16)(a | b << 8)` without `(u16)`.
Avoid: `func_00339770` (known difference 22, `div1`/`mult1`).

Open targets, in order:
1. `func_0033FC60`: a colouring dump of case 0xFE's first compare (the game loads the wait into
   `$f0`, reloads it in the `-=` arm); the dead block after it is known difference 19.
2. `func_002B0BF0` (game_2AFC10, no m2c draft: FPU accumulator ops, a dead `beqz` after `bnez`
   on flag 4, likely an inline helper); then `func_002B1080`, `func_003823D0`.
3. `func_002D9240`: `jtbl_00441090` has no `config/symbol_addrs.txt` entry; the orchestrator
   adds it with its `size:` first.
4. `func_0033B9D0`, `func_002DD020`: loops that add byte offsets (`+= 4`, `+= 0xA`); check for
   known difference 3 before writing C.
5. gamefresh20's `func_00303F90`, `func_00312240`, `func_003AD6D0` (untried).
