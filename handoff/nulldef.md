# Hand-off: null-default delay slot (chain nulldef, after nulldef7)

Read first: `docs/matching-notes.md` 3.0b52, "Null-default delay slot" (paragraph incl. the
nulldef3-nulldef7 sentences, and the survey table: rows ending "(done, ...)" are done);
`docs/matching-log.md` "## nulldef7"; the `func_00188020` and `func_0013E110` rows in
`docs/hard-functions.md`.

Lever (ruling nulldef2): `const char* text = obj->_buffer;` then `text == NULL ? D_003F0408 : text`
at the use (argument, assignment, return, constructor argument, or `(...)[0]`).

Join kinds covered so far: `lui`, `jal`, `beqz` (extra `b; lw`), `nop` slot (nulldef3); `lw`,
`lb`, `jr` (nulldef4); `lui` in loops, twice on one `text` (nulldef5); `jal` x3 in a loop, `addiu`
sret head (nulldef6); `lw` again and an `igStringRef` constructor argument (nulldef7). None failed.

Done by nulldef7: func_00188930 (bare, exact). func_00188020 guarded at 16 (registers only).

Open targets, in order (`python build/nulldef7/bare.py`; skip func_001475F0, func_001679D0)
1. func_00167610 (registry lookup/create: igRef loop over the section list, m2c in
   `m2c/alchemy/alchemy_161510/`), func_00189B90, func_00135790, func_00214EE0, func_00215EA0,
   func_00219A80.
2. func_00188020 (guarded, 16): only the appendText s1/s3 swap; next steps in its row.
3. func_0013E110 (4), func_0014AD20 (12), igPsx2ControllerManager init (8): one try each.

What helped (nulldef7): `igTakeReference()` (not `igTakeOver`) where the target stores a zero
byte in the `instantiateFromPool` delay slot; `x > 0xFB` (not `>= 0xFC`) for `sltiu at` + `bnez at`;
an if/else with the fail arm first where the target's loop frees before it closes/breaks.
`toupper` is not in `include/ctype.h`: declare it above the function.

Scripts (`build/nulldef7/`, gitignored): `bare.py`, `mark.py FUNC`, `mvrow.py UNIT FUNC LEVER`,
`apply.py UNIT BLOCKS`, `guard.py UNIT BLOCKS`, `docs7.py`, `row1.py`, `atfind.py`; blocks
`p1.txt` (func_00188020 best), `q1.txt` (func_00188930). Score with
`bash tools/lane/try.sh alchemy/UNIT build/nulldef7/X.txt`; side-by-side in `build/try/UNIT.chk`.
The worktree guard refuses heredocs combined with other steps: write scripts with the Write tool.
