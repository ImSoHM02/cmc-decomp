# Hand-off: null-default delay slot (chain nulldef, after nulldef6)

Read first: `docs/matching-notes.md` 3.0b52, "Null-default delay slot" (paragraph incl. the
nulldef3-nulldef6 sentences, and the survey table: rows ending "(done, ...)" are done);
`docs/matching-log.md` "## nulldef6"; the `func_0013E110` row in `docs/hard-functions.md`.

Lever (ruling nulldef2): `const char* text = obj->_buffer;` then `text == NULL ? D_003F0408 : text`
at the use (argument, assignment, return, or `(...)[0]`). Where a string is read twice, assign
`text = obj->_buffer;` again before the second use, or give each branch its own `text` local.

Join kinds covered so far: `lui`, `jal`, `beqz` (extra `b; lw`), `nop` slot (nulldef3); `lw`,
`lb`, `jr` (nulldef4); `lui` in loops, twice on one `text` (nulldef5); `jal` three times in one
loop and an `addiu` sret head (nulldef6). None failed.

Done by nulldef6 (bare, exact): func_002196D0, igIniShaderFactory vfunc64 (alchemy_1DDC30).
func_00208140 retyped (third parameter `igNode*`). func_0013E110 guarded at 4 diffs.

Open targets, in order (`python build/nulldef6/bare.py`; skip func_001475F0)
1. func_00188020 (igStringRef path join, ends interning through D_00470A60's pool),
   func_00188930, func_00167610, func_00189B90, func_00135790, func_00214EE0, func_00215EA0,
   func_00219A80. Write each from the asm and `build/tools-shared/m2c/alchemy/<split>/FUNC.c`.
2. func_0013E110 (guarded, 4 diffs): only the loop's v0/v1 swap; next tries in its row.
3. func_0014AD20 (guarded, 12 diffs): list store only. 4. igPsx2ControllerManager init (8).

What helped (nulldef6): foreign class-meta checks written out
(`if (!igIntObject::_Meta || !igIntObject::_Meta->isRegistered()) igIntObject::registerClass();`
then `func_00160B00(value, igIntObject::_Meta)`); `igRef<T> x(NULL);` then `x = call(...);` for the
store-zero-then-addref shape; s-register order follows reverse declaration order in func_0013E110
(declare the s3 local first). alchemy_1DDC30 includes were added for igIntObject, igFloatObject,
igBoolObject and igRegistryValue (top of file, "hand: nulldef6").

Scripts (`build/nulldef6/`, gitignored): `bare.py`, `mark.py FUNC`, `mvrow.py UNIT FUNC LEVER`,
`apply.py UNIT BLOCKS`, `guard.py UNIT BLOCKS`, `docs6.py`; blocks `a2.txt` (func_0013E110 best),
`b1.txt` (func_002196D0), `c1.txt` (vfunc64). Score with
`bash tools/lane/try.sh alchemy/UNIT build/nulldef6/X.txt`; side-by-side in `build/try/UNIT.chk`.
