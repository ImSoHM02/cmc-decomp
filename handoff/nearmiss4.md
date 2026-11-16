# nearmiss4 hand-off

Chain: guarded game drafts at 97.9-98.9% under -al3. Each target's row in docs/hard-functions.md
ends with a `nearmiss4 (-al3)` note (kind and what was tried); read it before trying anything.

Done (exact, bare): `func_002F7F00`, `func_002F7F90` (game_2F5850), `func_00349090`,
`func_00349E60` (game_341B00). Lever: declaration order with late initialisation (declsweep
`--split-init`), plus one hand swap of two declarations for `func_00349090`.
Lowered (guarded): `func_00353C80` 1 (compiler 3 only), `func_0032B1C0` 3, `func_002D5080` 6,
`func_0035A050` 19, `func_002D57F0` 35.

Open, closest first:
1. `func_0032B1C0` (3): the reloaded `D_004869B0` register and the clip address add order
   (`base + offset` in the game); try how the clip address is spelt (`stage->clips + ...`).
2. Colour, declsweep done: `func_002B8930` (6), `func_002FB520` (6), `func_002D5080` (6, pointer vs
   byte offset, as `func_0036C6F0`), `func_00353810` (6), `func_00377DB0` (7),
   `func_00376870` (7), `func_00377B20` (5), `func_00320810` (11), `func_0035A050` (19).
3. FP constant numbering: `func_00306490` (52) and its twin `func_0033AA10` (6) want 2.0f
   numbered before 1.0f; a dump of the constants' creation is the next step.
4. Type: `func_003B4720` (one `lb`), `func_0036F370` (`lb`/`sra` on bytes).
5. Compiler (not retried): movz (`func_0037B5F0`, `func_0037BC20`), 3 (`func_003182B0`,
   `func_0033C210`, `func_0033C2C0`, `func_00353C80`), 19 (`func_002B3650`/`func_002B3540`),
   24 (`func_0032BFF0`), zero store (`func_002DFBE0`), sched (`func_002C7CD0`).

Avoid: re-running declsweep on the rows in 2.
Scripts: build/nearmiss4/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py, movedone.py).
