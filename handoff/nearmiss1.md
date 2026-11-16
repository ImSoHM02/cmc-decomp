# nearmiss1 hand-off

Chain: guarded game drafts at 99.5%+ under -al3. Read each target's row in docs/hard-functions.md
(the `nearmiss1 (-al3)` note at its end) before trying anything.

Done: `func_002FDAF0` exact (early returns instead of a `done` flag). `func_00389E30` 9 -> 2 words.

Open, closest first:
1. `func_00389CB0` and `func_00389E30` (game_385700), 2 words each, same residual: the `code` load
   lands straight in `$s0`; the game loads it into a temporary and `addu`s it into `op`. One
   spelling should close both. Single-definition forms of `op` get propagated (rows 103, 743).
2. `func_00326A50` (1 word, operand order of `dx * dx + dy`): any statement split fuses to madd.
3. `func_003C1E90`, `func_003C35D0` (2 words, kind: sched): hoist order of `li 2` against the actor
   base; dump in the row. Try loop shapes that change the LICM block order.
4. `func_003C3030`/`func_003C2690`, `func_00372060`, `func_0036E150`, `func_003185C0`,
   `func_0031C5A0`, `func_00367350`, `func_003219C0`, `func_00322DA0`: colour, declsweep done.
5. `func_002F4CF0`, `func_003D7EB0`: stack (frame 16 bytes larger); `func_003168A0`: copy order.

Avoid: re-running declsweep on the colour rows above (done this lane); literal-first float compares
(they change the compare instruction).

Scripts: build/nearmiss1/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py).
