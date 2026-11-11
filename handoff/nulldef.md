# Hand-off: null-default delay slot (chain nulldef, after nulldef4)

Read first: `docs/matching-notes.md` 3.0b52, "Null-default delay slot" (paragraph incl. the
nulldef3 and nulldef4 sentences, and the survey table: rows ending "(done, nulldef4)" are done);
`docs/matching-log.md` "## nulldef4".

Lever (ruling nulldef2): `const char* text = obj->_buffer;` then `text == NULL ? D_003F0408 : text`
at the use (argument, assignment, return, or `(...)[0]`). Where a string is read twice, assign
`text = obj->_buffer;` again before the second use. Not the lever: `if (!text) text = D;`,
`text ? text : D`, getString().

Join kinds covered so far: `lui`, `jal`, `beqz` (extra `b; lw`), `nop` slot (nulldef3); `lw`,
`lb` (copy arm in the slot), `jr` with a `b` fall-through (nulldef4). None has failed.

Done by nulldef4 (all alchemy_1169E0, bare and exact, rows in `hard-functions-done.md`):
func_0013E300, func_0016AF50, func_00167980, func_0016B2D0, func_0013E490.

Open targets, in order (smallest first; `python build/nulldef4/bare.py` lists them)
1. func_0021B450, func_00200050 (alchemy_1DDC30), func_0013E5B0, func_00165CD0, func_0013E110,
   func_001475F0, func_002196D0, vfunc64 igIniShaderFactory, func_00188020, func_00188930,
   func_00167610, func_00189B90, func_00135790, func_00214EE0, func_00215EA0, func_00219A80.
   No drafts yet: write each from the asm and the m2c draft
   (`build/tools-shared/m2c/alchemy/<split unit>/FUNC.c`) with the lever in from the start.
   func_0013E5B0/func_0013E110 belong to the driver database group next to func_0013E300
   (entry classes `igDriverDatabaseSettings`/`Section` are defined just above it).
2. func_0014AD20 (guarded, 12 diffs): list store only (its row, part (1)).
3. igPsx2ControllerManager init (alchemy_18D5C0, guarded, 8 diffs): igRef tag byte stack slot
   and the multitap bit-test registers. Its row.

What helped beyond the lever: `if (!a || strlen(a) == 0) ok = false; else ok = f(...)` for a
shared `b` block; a loop counter declared at the function top to swap s0/s1 (func_0013E300);
`p + (a + b)` to reuse a sum computed in a test (func_0016B2D0).

Scripts (`build/nulldef4/`, gitignored): `bare.py` (open survey functions by size),
`mark.py FUNC` (mark a survey row done), `mvrow.py UNIT FUNC LEVER`, `apply.py UNIT BLOCKS`,
try blocks `e1`-`e3`, `f1`, `g1`, `h1`, `i1.txt`. Score with
`bash tools/lane/try.sh alchemy/alchemy_1169E0 build/nulldef4/X.txt`.
