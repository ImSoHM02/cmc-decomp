# game64 chain hand-off (after game86; volume in game code, compiler cpatch9)

Candidate list: copy `build/game86/labels.py` and `cands.py` from the game86 worktree (or
game85's in `build/tools-shared/worker_tools/game85/`), point `labels.py` at your copy of
`cands.py`; `py -3 build/LANE/labels.py` lists `labels words unit name jals`, fewest first.
Write scripts and block files with the Write tool: the harness refuses heredocs and `$(...)`.
game86 helpers (copy them): `mkblock.py SRC OUT NAME...` (guarded bodies to a try.sh blocks
file, for re-scoring), `guard.py SRC NAME BODYFILE` (INCLUDE_ASM to a guarded body),
`score.py REPORT NAME...`.

Done by game86 (build byte-identical, gates 4/4, 0 WARN, 5 better):
- `func_003C1E90` 98.83%, `func_003C35D0` 98.46%: `count` declared first and `other` set
  before `count = 0`; left the difference-4 `nop` and one constant's hoist order.
- `func_003B8E30` 97.14%: only the loop `nop` left.
- New NON_MATCHING: `func_003ABFA0` (97.71%), `func_002B0AE0` (99.70%). Rows written.

What worked
- Declaration order on the counters of a two-loop AI function fixed every register.
- A struct field read through `base[i].field` instead of an element local moved the hoisted
  loads into the game's registers.

Avoid
- `func_00332570`: declaration order, no `list` local, `while`, break-and-test (all tried).
- `func_003C24C0`, `func_003C4080`: compiler matters (inlined helper, unrolled loop).

Open, in order
1. `func_002B0870` (twin of `func_002B0AE0`, inlines `func_002B0730` and calls itself with
   `(obj, rot, 0, 0)`): game86's one try (`build/game86/t/k.c`, `func_002B0870(obj,
   func_002B0730(obj), 0, 0)`) gave 54 diffs: MWCC calls `func_002B0730` instead of inlining
   it; the rest lines up. Needs a ruling on an inline getter before more tries.
2. `func_003ABFA0`: an `igObjectRef &ref = board->refC0; ref = NULL;` spelling (row).
3. `labels.py` list: `func_002C46E0`, `func_00324E50`, `func_00396DE0`, `func_00381270`
   (m2c draft read: a `/5*10` index over `D_004934B8`, `D_00493350` per side), then
   `func_003B7B50`, `func_002C4420`, `func_003B81A0`.
4. game85's items 3-6 (`func_00303C40` helper ruling, rows, UnkTexBinding merge, `dsra32`).

Rows to read: `docs/hard-functions.md` Open table, the game86 rows at its end and the
`func_003ABFA0`, `func_00332570`, `func_003B8E30` rows. Skip: game67's and game64's skips.
