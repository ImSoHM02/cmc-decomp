# Hand-off: null-default delay slot (chain nulldef, after nulldef3)

Read first: `docs/matching-notes.md` 3.0b52, "Null-default delay slot" (paragraph incl. the
nulldef3 sentence, and the survey table); `docs/matching-log.md` "## nulldef3".

Lever (ruling nulldef2): `const char* text = obj->_buffer;` then `text == NULL ? D_003F0408 : text`
at the use (argument, assignment, or a second local). Where the string is read twice, assign
`text = obj->_buffer;` again before the second use (vfunc60). Not the lever: `if (!text) text = D;`,
`text ? text : D`, getString().

Done (nulldef3, rows in `docs/hard-functions-done.md`): func_00167F50, func_00165E70,
igMemoryPoolInfo vfunc5C, igMemoryPoolContextInfo vfunc60, func_0013D250 (all alchemy_1169E0).
Join kinds covered: `lui` heads, `jal` heads (incl. `jal strcmp` in a loop), a `beqz` head with
the extra `b join; lw`, and a site whose target slot is `nop`. Not tried: `lw`/`lb` heads,
`b`/`jr` fall-throughs (func_00135790, func_00167980, func_00189B90).

Open targets, in order
1. The 21 bare survey functions in the table that are still INCLUDE_ASM (no drafts): write each
   from the m2c draft with the lever in from the start; smallest first. Kinds to test first:
   func_0013E300 (`lw` head), func_0016AF50 (`lb` head), func_00167980 (`jr` head, `b` ft).
2. func_0014AD20 (guarded, 12 diffs): only the list store left (its row, part (1)).
3. igPsx2ControllerManager init (alchemy_18D5C0, guarded, 8 diffs): igRef tag byte stack slot
   (120 vs 124) and the multitap bit-test registers; slot diffs gone. Its row.

Scripts (`build/nulldef3/`, gitignored): `mvrow.py UNIT FUNC LEVER` (move a row to done),
`apply.py`/`guard.py` (blocks into src), `a1.txt`..`a4.txt`, `b1.txt`, `c1.txt` (try blocks).
Score with `bash tools/lane/try.sh alchemy/alchemy_1169E0 build/nulldef3/X.txt`; a guarded
region's block can be `//== NAME` then `#nm` for base-only scoring.
