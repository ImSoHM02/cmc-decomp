# refit hand-off (refit4, 2026-11-12)

Read `docs/matching-log.md` "## refit4" and the rows named below (each has a `refit4:` note).
Scripts in refit4's `build/refit4/` (copy to the shared `worker_tools/refit4/`): `look.sh UNIT FUNC TAG`
(row, draft to TAG.txt, score), `t.sh UNIT TAG`, `rownote.py NOTES`, `t9scan.py` (guarded game
functions with `jalr`, and whether the body has a pointer call). `bare.py` makes a function bare:
don't use it to edit a guarded draft.

Done by refit4: nothing exact. The function-table view-struct lead is closed: no view struct is left in
`src/game/` (t9scan: every `$t9` caller already uses virtuals; the remaining function-pointer members
are real callbacks with `$v0` calls). `func_003AE2E0` 27 -> 25 words (`u8 w`/`u8 h` locals).

What the dumps showed (build/refit4/d1-d7): 2.3 numbers virtual registers in code-selection order and
colours the highest first, first free register; statement order and declaration order rarely change
the code-selection order. Each colouring row needs a value coloured before one defined earlier, so
the lever is a different expression shape (an inline helper taking the value as a parameter, a
ternary clamp, a temporary that code selection creates later), not reordering statements.
`mwdump_read.py DUMP --sim --target vA=reg,...` and `--what renum:vA:vB` say which sweep order
gives the game's registers before you write C.

Open targets, in order:
1. `func_002E6000` (index must be coloured after the actor pointer; the replay confirms any later place
   works): try an inline taking the index as a parameter.
2. `func_003AE2E0`, `func_0038B070`: same family (the `func_003D6D90` rectangle calls); see rows.
3. `func_00377B20`: width byte must be coloured before the z conversion; try an inline width getter.
4. `func_0035A3A0`: parameters coloured first in 2.3, last in the game; the C++ `new` form needs a
   constructor name for `func_0030C410` (a symbol change, for the orchestrator).
5. `func_002D2D90` (a0/a1 blocked in the game), `func_00373130`, `func_00331140` (dump the first block),
   `func_00367350`, `func_00326A50`; then the closed.tsv rows under 90%.

Avoid: `left` after the inner `if` on `func_00367350` (72); `op[0]` in place of `i` on `func_002E6000`
(112); `(u16)-1` or `*track->list48` on `func_00331140` (14); `u8 w`/`h` on `func_0038B070` (15).

Skip (rulings or open differences): `func_00379760`, `func_002CE980`, `func_002BA3A0`, `func_002C2710`,
`func_0039AFA0`, `func_002BB350`, `func_002AFAA0`, `func_002C2990` (flag register, game_2B7750 row),
rows citing 3, 4/33, 16, 20, 21, 22, 28.
