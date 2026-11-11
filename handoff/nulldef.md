# Hand-off: null-default delay slot (chain nulldef, after nulldef5)

Read first: `docs/matching-notes.md` 3.0b52, "Null-default delay slot" (paragraph incl. the
nulldef3-nulldef5 sentences, and the survey table: rows ending "(done, ...)" are done);
`docs/matching-log.md` "## nulldef5".

Lever (ruling nulldef2): `const char* text = obj->_buffer;` then `text == NULL ? D_003F0408 : text`
at the use (argument, assignment, return, or `(...)[0]`). Where a string is read twice, assign
`text = obj->_buffer;` again before the second use. Not the lever: `if (!text) text = D;`,
`text ? text : D`, getString().

Join kinds covered so far: `lui`, `jal`, `beqz` (extra `b; lw`), `nop` slot (nulldef3); `lw`,
`lb`, `jr` (nulldef4); `lui` in loops and twice on one `text` in one call (nulldef5). None failed.

Done by nulldef5 (bare and exact, rows in `hard-functions-done.md`): func_0021B450,
func_00200050 (alchemy_1DDC30), func_0013E5B0 (alchemy_1169E0; four parameters now).

Open targets, in order (`python build/nulldef5/bare.py` lists them; skip func_001475F0)
1. func_00165CD0 (untried draft `build/nulldef5/n1.txt`: returns 1, so its later prototype at
   the func_00165CD0 call (`void ... int overwrite`) must become `bool ... bool` first), func_0013E110, func_002196D0, vfunc64 igIniShaderFactory, func_00188020,
   func_00188930, func_00167610, func_00189B90, func_00135790, func_00214EE0, func_00215EA0,
   func_00219A80. No drafts yet: write each from the asm and the m2c draft
   (`build/tools-shared/m2c/alchemy/<split unit>/FUNC.c`).
   vfunc64 (alchemy_1DDC30) has the same ".file" loop as func_0021B450 over a registry
   (func_00167080/func_001670A0); reuse that shape and its `UnkDriverDatabaseValue` pattern.
2. func_0014AD20 (guarded, 12 diffs): list store only (its row, part (1)).
3. igPsx2ControllerManager init (alchemy_18D5C0, guarded, 8 diffs): its row.

What helped beyond the lever (nulldef5): an argument the target loads before the select's join
(delay slot of the `bnez`) read into a local before the `text` line (`int graph = ...`,
`igStringObj* string = value; int length = ...`: ruling asked); a call result masked with
`andi 0xff` in the target as a `bool` local; two selects on one `text` in one call: the first
into a `key` local; s-register order fixed by declaring counters/locals at the top in order
(func_00200050: `i`, `result = 0`, `count`).

Scripts (`build/nulldef5/`, gitignored): `bare.py`, `mark.py FUNC`, `mvrow.py UNIT FUNC LEVER`,
`apply.py UNIT BLOCKS`, `docs5.py`; blocks `j1.txt` (func_0021B450), `k5.txt` (func_00200050),
`m3.txt` (func_0013E5B0). Score with `bash tools/lane/try.sh alchemy/UNIT build/nulldef5/X.txt`;
the side-by-side is `build/try/UNIT.chk` (right column = target).
