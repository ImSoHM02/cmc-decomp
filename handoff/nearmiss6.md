# nearmiss6 hand-off

Chain: guarded game drafts at 96.0-97.0% under -al3. Each target's row in docs/hard-functions.md
ends with a `nearmiss6` note; read it before trying anything.

Exact (bare): `func_003C6EB0` (game_3BC880): `s32 x, s32 y` parameters read as `(u8)x` at each
compare, `(u8)(x - 1)` from the raw register, `(u8)y > 13` for `slti at`.
Exact in the full build, kept guarded pending a ruling: `func_002AA8E0`, `func_002AA950`
(game_2A7270): the unused first parameter reused as the mask, `bit = (u16)(1 << i);`. If the
ruling accepts it, unguard both (try.sh bare showed EXACT, exact 2, no neighbour drop).
Lowered: `func_002B7CB0` 38 -> 12 (declsweep `--split-init`; left: copy-loop slot and i/n swap).

Open, closest first:
1. `func_002E1B00` (7, colour: offset/flags/actor rotation; `(u8)owner` on an `s32` local kept).
   `func_002E2440` (2): compiler (constant reuse in a switch case); nothing in C found.
2. `func_002BE2F0` (4, known 8), `func_002C77C0` (5, sched), `func_00312F30` (5)/`func_003132A0` (6).
3. Flag family (`li 1; movz`): `func_002B9580`, `func_002B8B50`, `func_002B9210`, `func_002BD3E0`,
   `func_00309B60`: the ternary's result is numbered after its operands, so it takes `v0`. A
   named flag set in an `if` gives the game's registers but no `movz`. Next: mwdump
   `--stage before-register` on the named-flag form to see why the movz conversion is skipped;
   or ask whether the game's compiler numbers the ternary result first (compiler candidate).
4. `func_002B7CB0` (12), `func_00309B60` (17), `func_00358010` (27),
   `func_002FB930` (29: `i * 4` kept across the call).
5. Compiler, not retried: `func_00393540`/`func_00393370` (3), `func_0036E010` (21),
   `func_003A4640` (33b), `func_002C3C80`/`func_002C5530` (19). `func_0032E790` waits on track.h.

Lesson: when the game puts a scratch value in a dead argument register (`a0` of an unused
parameter), check whether the source reused the parameter.
Scripts: build/nearmiss6/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py). rownote.py
re-applies everything in notes.txt: overwrite notes.txt before each run.
