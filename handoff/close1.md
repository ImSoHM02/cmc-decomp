# close1 hand-off

Chain: guarded game drafts 1-6 diff lines from exact. Each target's row in docs/hard-functions.md
ends with a `close1:` note; read it before trying anything. No body changed in this lane.

Open, most promising first:
1. `func_002AE720` (game_2AB7A0, 2): `object = entry->object._ptr = func_001E0130(0);` gives the
   game's store/move order (1 diff) but no reload of the field; the game stores then reloads.
   An igRef `instantiate` form needs `func_001E0130`/`func_001F7270` named as `instantiateFromPool`.
2. `func_002E0470` (game_2DF9B0, 47): both indices go in locals before the `if`, target first
   (45); left: 2.3 re-materialises `D_004FEA30` for the second division and the game masks the
   target twice. Twin `func_002E1E80` (game_2E1850) has the same locals.
3. `func_0032B1C0` (3, colour), `func_0031D7E0` (6, colour), `func_00324DA0` (2, sched),
   `func_002FFBC0` (2, sched), `func_002FF370` (2, sched: stores keep source order).
4. Compiler (do not retry): `func_00320250`, `func_0031BCC0` (difference 3, `sll sN,zero,2`),
   `func_002DFF50` (0.0f store as `sw zero`), `func_00343AF0` (`daddiu`), `func_00371B20`,
   `func_00371CA0` (delay-slot choice).
5. Colour, many spellings tried: `func_00389CB0`, `func_00389E30`; `func_00320930` (a tie
   between two argument loads).

Avoid: moving stores to change a tie (2.3 does not reorder them); `*p++` in `func_002FFBC0`.
Scripts: build/close1/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py, notes.txt).
