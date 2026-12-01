# docs7 hand-off (the third recovery test's doc gaps)

Done: 39 Open rows of `docs/hard-functions.md` whose functions were all exact moved to `docs/hard-functions-done.md`,
each with the commit that closed it (old rows: log `docs7-solved`); `tools/fnindex.py` now warns on such a row. The
Tried and diff cells of 203 long Open rows are cut to their first clause (log `docs7-rows`, `docs7-rows-pipes`); 22
second rows of one function merged (log `docs7-dups`); kinds and levels unchanged, 29 rows carry their kind as a tag.
The 28 guarded rows without a level are `equivalence: static` after the three checkers (log `docs7-levels`): fnindex
gives static 1017, without a level 0. `docs/matching-notes.md` (24,822 bytes): 60 cut lines whole, 47 left for the
log (`docs7-notes`), gates, tool and venv lines fixed. Handbook 4.2/4.3 no longer calls the threads event windows.

Open, in order:
1. 322 Open rows stay over 600 characters: 134 for a long Next cell (kept whole), 112 whose cells hold a `|` in code.
2. 60 digest lines still end in "... (log)": a prefix search of the log found no full line for them (by hand next).
3. Three first names lead two rows on purpose: `instantiateVtable` (one per class), and the family rows of
   game_2B7750 (`line2d_intersect`) and game_3D3290 (`ai_weigh_attack_criteria`).
4. Report gaps not touched: 4 (runtime level, untagged facts), 7 (progress column), 9 (repeat scripts), 11, 12, 14.
5. The five rowless guarded runtime and Alchemy functions (`__destroy_arr`, `__nw__FUi`, ...) pass the checkers too.
Scripts: build/docs7/ (solved.py, trim.py, trim2.py, dupmerge.py, nolevel.py, runchecks.py, addlevel.py,
levellog.py, stubs.py, stubcheck.py, digest.py, complete.py, longcells.py).
