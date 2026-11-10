# game64 chain hand-off (after game88; volume in game code, compiler cpatch9)

Candidate list: `build/tools-shared/worker_tools/game86/labels.py` and `cands.py` (copy both to
`build/LANE/`, point `labels.py` at your `cands.py`); `py -3 build/LANE/labels.py` lists
`labels words unit name jals`, fewest first. Write blocks with the Write tool; the harness
refuses heredocs and some compound commands. `tools/lane/try.sh` scores one block per run.

Done by game88 (build byte-identical, gates 4/4, 0 WARN/HIT, 4 better, 8177 -> 8178):
- `func_00373B40` exact and unguarded (view `UnkKeyFlags373`; `s32 mode`, not `s8`).
- `func_00381270` 68 -> 37: byte offset `off = id / 5 * 10`, `off += 2` with `i`, `count`
  declared before `i`. Registers left (`id` a0, `count` t0 in the game).
- New NON_MATCHING with rows: `func_003B2B00` (5, offset/actor swap like `func_003B7B50`),
  `func_00309E70` (padding `nop` of `func_00309D50`).

What worked
- `s32 start = 0, end = 16; if (side) { start += 16; end += 16; } for (i = start; ...)` with
  `u8 i`: the game's `andi` at loop entry (a `u8 i += 16` masks the add apart).
- MWCC never strength-reduces `(a + i) * 2`; a stepped byte offset does give one induction.

Avoid
- `func_00396DE0`: a struct copy `UnkBits8 b = *bits` goes through the stack (57); a static
  inline helper for the colour block gives the same 49.
- `func_00324E50`: two static inline helpers (attach/detach) under if/else: same 31.
- `func_0039B000`: switch with its jump table in the shared `data_459290`; skip.

Open, in order
1. `func_00381270` registers (row): a dump of the register order, else difference 3.
2. labels.py list after `func_002A9900`... (first rows: `func_002A9900`, `func_0033A910`,
   `func_002A97E0`, `func_002C70E0`, `func_003B8290`, `func_002A96B0`, `func_003BAAB0`,
   `func_002F28F0` not tried yet); `func_00309E70`, `func_00373B40`, `func_003B2B00` done.
3. `func_00396DE0`, `func_00324E50`: rows only, need a new idea or a ruling.
4. game85's items 3-6 (`func_00303C40` helper ruling, rows, UnkTexBinding merge, `dsra32`).

Rows to read: `docs/hard-functions.md` the game87/game88 rows (after `func_002B0AE0`'s).
