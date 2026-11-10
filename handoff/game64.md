# game64 chain hand-off (after game85; volume in game code)

Candidate list: copy `build/tools-shared/worker_tools/game84/cands.py` and `labels.py` (main
checkout) to your lane dir and point `labels.py` at your copy of `cands.py`; `py -3
build/LANE/labels.py` from the worktree root lists `labels words unit name jals`, fewest labels
first. Write scripts with the Write tool; the harness refuses `sed -i` on a `$var` path.
Guard helper: game83's `guard.py SRC NAME BODYFILE NOTE`. Hand unguard after a try: game84's
`ung.py SRC NAME`, then `ninja -j1` checks the whole ELF. game85's copies are in
`build/game85/` of its worktree (not shared).

Done by game85 (build byte-identical, gates 4/4, 0 WARN):
- Exact and unguarded: `func_003A4BC0` (`UnkPanelList39` now `items[64]`, `count` at 0x100;
  `func_003A4640` prototyped with its ten arguments; `__nw__FUi` declared in game_39B9F0).
- NonMatching: `func_003A6A50` (difference 33). Rows only: `func_00305EC0` (constructor with
  stack `this`, parked), `func_003ABFA0` (46 diffs, one try; the row gives the next spelling).

What worked
- A ten-argument pass-through: give the parameters the callee's types (u8/s16/u16); no re-masks.

Avoid
- `func_003ABFA0` as two plain `D_005033A0->refXX = NULL` blocks reloads the field (46 diffs).

Open, in order
1. `func_003ABFA0`: a `board` local after the `func_0035E500` call (row).
2. `labels.py` list after these: `func_002B0AE0`, `func_002C46E0`, `func_00324E50`,
   `func_00396DE0`, `func_00381270`, then `func_003B7B50`, `func_002C4420`, `func_003B81A0`.
3. `func_00303C40`: a `static inline` stop helper only with two or more call sites (ruling).
4. Rows: `func_002A89A0`, `func_002B0600`, `func_002B2CB0`, `func_002B0A10`, `func_0033DC70`.
5. `UnkTexBinding`/`UnkTexSlot` merge in game_337FF0 (needs `image` as an `igRef` in
   `UnkTexSlot` and a check of `func_0033CD70`).
6. `dsra32 16` recheck of `func_002CCFC0` (row 491).

Skip: game67's and game64's skips; units other lanes hold; the game81 compiler rows.
