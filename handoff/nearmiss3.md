# nearmiss3 hand-off

Chain: guarded game drafts at 98.9-99.33% under -al3. Each target's row in docs/hard-functions.md
ends with a `nearmiss3 (-al3)` note; read it before trying anything.

Done (exact, bare): `func_00373750`, `func_0037AD60`, `func_0030BB20`, `func_00388020`,
`func_003872C0`, `func_00349C20`, `func_002E0230`. Levers: declaration order with late init
(declsweep --split-init; for `func_00349C20` its hill climb stopped at 7 and two hand swaps of
the colour-swapped pairs finished it), a separate counter per loop, and `x %= y` on `u16`s for
the game's `divu` (`x = x % y` gives `div`).
Lowered (guarded): `func_0032E9E0` 16 -> 9 (the copy loop's offset/value colours are left).

Open, closest first:
1. `func_003524A0` (1, compiler 3), `func_00343AF0` (1, `daddiu` in a ternary arm: if/else and
   inline-helper forms flip the branch shape), `func_003572C0`/`func_003A8B30` (compiler 24).
2. Colour, declsweep done: `func_0033B840` (4), `func_00320530` (7)/`func_0031FF90` (11),
   `func_002B62B0` (6), `func_00359940` (22), `func_003404D0` (15), `func_00335580` (15),
   `func_00331F40` (19).
3. Colour, not tried this lane: `func_0037D650` (8), `func_003842E0`/`func_0037D5E0` (4 each,
   dump rows exist), `func_002B1080` (16, FP, x loops only), `func_0032E9E0` (9).
4. Sched: `func_003406A0` (4)/`func_00340950` (6), `func_00318E30` (4). Large: `func_003ACF90` (76).

Hint for neighbours outside this lane: `func_00349090`/`func_00349E60` show the same kind/x
reversal `func_00349C20` had; try the same hand swaps after declsweep.

Avoid: re-running declsweep on the rows in 2.

Scripts: build/nearmiss3/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py, movedone.py).
