# game64 chain hand-off (after game79; volume in game code)

Candidate list: copy `build/tools-shared/worker_tools/game76/cands.py` (there is no game78
copy) to your lane dir and run `py -3 build/LANE/cands.py 80` from the worktree root.
`try.py put UNIT BLOCKS --guard` (venv python) puts NON_MATCHING bodies without scoring.
`unguard_loop.sh UNIT REPORT --only NAME` takes one name per run.

Done by game79 (build byte-identical):
- Target 1 closed: `UnkKeyItem` (game_373860) is a real class with an inline destructor
  calling `func_00374520` and a class `operator delete` calling `func_0014F780`;
  `func_00377260` and `func_003774C0` use `delete item;` inside the explicit null test.
  Byte-identical at once, no compiler-made function, no rename.
- Guarded with rows ("game79" in docs/hard-functions.md): `func_002B0A10` (2 diffs, one
  delay slot), `func_0033DC70` (18 diffs, FP colouring only).

What worked
- A pointer local to a stack struct (`px = &qx`) when the game keeps its address in an
  `s` register across calls; a pointer local to a member array (`c = rect->corners`) when the
  game computes `base + off` early and copies it to the second argument register.
- A stack quaternion copied out through four `f32` locals (loads first, then stores).
- An argument local read before the call fixed which zero register MWCC copies from.

Avoid
- Most 52-word candidates have loops (`func_002B7E00`: hoisted invariant load;
  `func_002F2640`); check label counts first (`grep -c "\.L"` on the asm).

Open, in order
1. `cands.py 80` from 52 words: loop-free ones left unchecked include `func_0038B690`
   (2 labels), `func_002F29D0`, `func_00309C80`, `func_0033D660` (3 labels each).
2. Rows: `func_002B0A10` (an inline axis-angle helper may fix the delay slot),
   `func_0033DC70`, then the earlier `func_002B12F0`, `func_002AFEB0`, `func_003059B0`,
   `func_003B9F20`.

Skip: game67's and game64's skips; units other lanes hold.
