# Hand-off: null-default delay slot (chain nulldef, after nulldef8)

Read first: `docs/matching-notes.md` 3.0b52, "Null-default delay slot" (paragraph incl. the
nulldef3-nulldef8 sentences, and the survey table: rows ending "(done, ...)" are done);
`docs/matching-log.md` "## nulldef8"; the `func_00167610`, `func_00189B90` and `func_00188020`
rows in `docs/hard-functions.md`.

Lever (ruling nulldef2): `const char* text = obj->_buffer;` then `text == NULL ? D_003F0408 : text`
at the use (argument, assignment, return, constructor argument, or `(...)[0]`).

Join kinds covered so far: `lui`, `jal`, `beqz` (extra `b; lw`), `nop` slot (nulldef3); `lw`,
`lb`, `jr` (nulldef4); `lui` in loops, twice on one `text` (nulldef5); `jal` x3 in a loop, `addiu`
sret head (nulldef6); `lw` again, `igStringRef` constructor argument (nulldef7); `jal` in a loop
(strcmp / func_0016B5B0) and `lw` heads into a local stored by the tail (nulldef8). None failed:
every select site is exact; what is left in each function is something else.

nulldef8: func_00167610 guarded at 153 (only the `return entry;` copy: target `move a0,s0` and
releases through a0); func_00189B90 guarded at 20 (only the appends' string/length colouring,
the same puzzle as func_00188020, func_0013DD90, func_0013DE50).

Open targets, in order (`python build/nulldef8/bare.py`; skip func_001475F0, func_001679D0)
1. func_00135790 (508 words, igArkCore setup; m2c in `m2c/alchemy/alchemy_134160/`: a long
   straight-line body with igRef take-overs, igStringRef assignments and registry reads; budget a
   whole lane), func_00214EE0, func_00215EA0, func_00219A80.
2. The append colouring (one fix would serve four guarded functions): an allocator dump of one
   inlined `appendText`.
3. func_00167610's return copy: find a matched 3.0b52 function returning a raw pointer from an
   igRef local.
4. func_0013E110 (4), func_0014AD20 (12): one try each; init (8) tried by nulldef8 with `value`
   in an inner block instead of `value = NULL;`: 126, worse; don't repeat.

What helped (nulldef8): `if (j < 2) cdrom = 1; else cdrom = 0;` where the target branches
(`cdrom = j < 2` and `? 1 : 0` give `slti`; needs a ruling); a loop counter declared in the
`for` after the other block local fixed a swapped s4/s5 pair.

Scripts (`build/nulldef8/`, gitignored): `bare.py`, `mark.py FUNC`, `guard.py UNIT BLOCKS`,
`apply.py`, `docs8.py`, `retref.py` (functions returning an igRef local); blocks `r1.txt`
(func_00167610), `s1.txt` (func_00189B90), `t1.txt` (init, worse). Score with
`bash tools/lane/try.sh alchemy/UNIT build/nulldef8/X.txt`; side by side in `build/try/UNIT.chk`.
Write scripts and block variants with the Write tool: the worktree guard refused a sed pipeline.
