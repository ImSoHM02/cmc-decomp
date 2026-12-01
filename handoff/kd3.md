# kd3 hand-off (2026-12-02)

Read `docs/compiler-study-kd3.md`. A study only: nothing in `src/`, `config/`, `tools/` or the compilers changed.

Done:
- Difference 3's pointer-walk half is closed by `lc` (cpatch8); rows that name it are stale.
- The rest is the offset start `sll sN, zero, k` in loops with a call: 2.3's `IRO_CopyAndConstantPropagation` (`0x4c4cc0`) refuses variables with flag `0x4000` (`0x4c50e9`); 2.3.3 (`0x4c81e0`) dropped the test.
- A scratch build with that `jne` removed: `texture_free_clut_handles` identical, 9 closer, 18 exact functions move (copies propagated across calls, as 2.3.3/2.4/3.0 also do; the game does not).
- Difference 20: no donor build (the earlier study holds); 24 functions, 21 with nothing else.

Open (owner's call):
1. A constants-only variant of the `0x4000` test (a short `.cpat` cave), scored on the full build with the gates.
2. Recheck the difference-3 rows that describe a pointer walk.
3. Where flag `0x4000` is set was not found.

Scripts (`build/kd3/` of the lane worktree, gitignored): `pr.sh BUILD|DIR SRC`, `all.sh SRC FUNC PATTERN`, `xd.py EXE dis|str|calls`, `mkpatch.py SRC DST OFF`, `cmpunits.py A B`; probes `t3a.cpp`-`t3h.cpp`.
