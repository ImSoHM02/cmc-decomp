# game54 hand-off (narrow-promotion compiler, game52's targets)

Base 9d27ceb. Gates: 4/4, 0 WARN/HIT, 4 better (3 now 100%), 0 worse, 7893 -> 7896.

Done (exact, unguarded): func_002D9980 (`sin(angle = ...)`, then `cos(angle)`),
func_002DAB00 (`u8 *record;` declared, `actor` initialised, then `record = D_00417800[i];`),
func_00349300 (`Actor_cardRecordId` inline in include/game/actor.h, `s32 width; s32 text;`
declared before `rec`, `text = Actor_cardRecordId(rec);`; the unit's func_0030BEF0 prototype now
takes `u16 n`). func_003A7EF0 now uses the same inline and stays exact.

Open, in order (rows carry "game54" or "game52"):
1. func_003C2690 / func_003C3030 99.83: w and z swap a2/a3; size local, x/z locals, `z * w` tried.
2. func_003B43A0 97.3: the game masks the call result in place and again before regs[3]; try the
   349300 lever (an `s32` local where the game masks a copy) if a natural second use exists.
3. func_002D64C0 97.09: s0/s1/s2 order and the else arm's `flags` reload (re-indexing gives the
   reload for the store only, 26 diffs).
4. func_002D2730 93.6: case 1 delay slot first (row), then case 3's tail.
5. func_002DA1B0 93.3 (difference 20, likely none in C), func_0035DFA0 92.3 (prototypes of the
   float calls next), func_002D4DB0, func_00331140, func_002BFB00, func_0030F440 (not touched).
6. func_0038A8B0, func_002D24B0, func_002D8660, func_002F72B0, func_002D9120, func_002E1860.

What worked: game52's narrow-type pattern, plus: where the game computes a value in a temp and
copies it to a saved register at the join, an inline returning u16 into an `s32` local (the copy
is the zero-extension); where register colouring is swapped between two pointer locals, split the
declaration of one and assign it after the other's initialiser; declaration order for colouring
(`width` first in 349300). An assignment inside a call argument (`sin(angle = ...)`) moved a copy.
Avoid: `u8`/`(s8)` casts for difference 20 (3.0.3 drops the extension before a byte store).

Scripts in build/game54/: run.sh (score block files, print diffs), unitscores.py, rows*.py,
plus game52's extract.py/apply.py/scores.py.
