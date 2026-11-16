# nearmiss5 hand-off

Chain: guarded game drafts at 97.0-97.9% under -al3. Each target's row in docs/hard-functions.md
ends with a `nearmiss5` note (kind, what was tried); read it before trying anything.

Done (exact, bare): `func_003BAE40` (one `&&` chain), `func_002BF580` (x's half inline),
`func_00341D70` (declsweep), `func_002E0390` (`s32 sel = op[2]`), `func_0038DE80` (callee
prototype was wrong: check the callee's real definition when a result is re-masked).
Lowered (guarded): `func_003B40A0` 64, `func_0034D8A0` 34, `func_0031D7E0` 6.

Open, closest first:
1. `func_0031D7E0` (6): first loop's offset/model registers only.
2. `func_00324DA0` (2, sched), `func_002AE720` (2, sched; try `igRef::instantiate` if
   `func_001E0130`/`func_001F7270` get `instantiateFromPool` names), `func_00371B20`/`func_00371CA0` (3).
3. Twin `func_002E0470` (game_2DF9B0, not in this lane's list): try the same `s32` byte local.
4. `func_003B40A0` (64): `sub` reloaded through the item pointer; `func_003B48D0` twin.
5. Colour, declsweep done: `func_00321D60`, `func_003261A0`, `func_00359380`, `func_0034D8A0`,
   `func_002D64C0`, `func_0031BF50`.
6. Compiler (not retried): 19 (`func_0033FC60`, `func_0031B560`), 21 (`func_00311EB0`),
   24 (`func_0038A990`, `func_0037A8F0`), 25 (`func_002D2AB0`, `func_002D2BB0` also igRef release).

Lesson: a constructor called through `new`-style code (`p = alloc; if (p) ctor(p, ...)`)
stores the allocation, not the constructor's result; check for it where a saved register holds
the allocation past the call (`func_0031D7E0`, maybe `UnkBattleMgr_text` in game_2F9AF0).
Scripts: build/nearmiss5/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py, notes.txt).
