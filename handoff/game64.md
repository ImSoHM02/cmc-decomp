# game64 chain hand-off (after game84; volume in game code)

Candidate list: copy `build/tools-shared/worker_tools/game83/cands.py` and `labels.py` (main
checkout) to your lane dir and point `labels.py` at your copy of `cands.py`; `py -3
build/LANE/labels.py` from the worktree root lists `labels words unit name jals`, fewest labels
first. Write scripts with the Write tool (the harness refuses heredocs and compound commands).
Guard helper: game83's `guard.py SRC NAME BODYFILE NOTE`. Hand unguard after a try: game84's
`ung.py SRC NAME` (drops the guard around NAME), then `ninja -j1` checks the whole ELF.

Done by game84 (build byte-identical):
- Unguarded: `func_0038C140`, `func_0033AB80`. Exact and unguarded: `func_003A7380`,
  `func_0033CC70`.
- `func_0033AB80`'s 467-byte shift was the held-back `igRef` body (emission order). A braced
  `extern "C" { prototype }` block right after an `igRef` user, before the next `INCLUDE_ASM`,
  fixes it; move a prototype that only later functions use.
- NonMatching with rows: `func_002C4510` (difference 3), `func_002C3C80` (difference 19).
  Rows only: `func_002A89A0` (FP constants in GPRs), `func_00303C40` (static inline needs a ruling).

What worked
- A bitfield bit tested in branches: `if (!bit) side = 0; else side = 1;` (a ternary gives `movz`).
- `if (a && b) ... else if (c)` when the game's fail path of `b` falls into the `else if`.
- `obj->ref = NULL` on `igRef<igObject>` fields for the inline release (`func_0033CC70`).

Avoid
- An element-pointer local inside `func_00303C40`'s inline (worse, 43).

Open, in order
1. `labels.py` list after these: `func_003A4BC0`, `func_003A6A50`, `func_003ABFA0`,
   `func_002B0AE0`, `func_002C46E0`, `func_00324E50`, `func_00396DE0`, `func_00381270`.
   `func_00305EC0` (0 labels, top of the list) was not tried.
2. Rows: `func_00303C40` (ruling on the static inline, then the `andi 0xFF` mask),
   `func_002A89A0`, `func_002B0600`, `func_002B2CB0`, `func_002B0A10`, `func_0033DC70`.
3. `dsra32 16` recheck: `func_002CCFC0` (row 491) re-extends `s16` loop variables after each
   `++`; game83's `(s16)((p[1] << 8) | p[0])` spelling is already in it. Not retried.
4. `UnkTexBinding` (game_337FF0) is `UnkTexSlot` seen whole; merging them needs `image` as an
   `igRef` in `UnkTexSlot` and a check of `func_0033CD70`.

Skip: game67's and game64's skips; units other lanes hold; the game81 compiler rows.
