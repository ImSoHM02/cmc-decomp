# docs6 hand-off (the second recovery test's doc gaps)

Done: rows with an equivalence level and no guarded function lost the level (5), and `tools/fnindex.py` warns on such rows.
417 cut rows of `docs/hard-functions.md` have their Next cell whole and a first-clause Tried and Diff from the log; five
cut second copies of whole rows went. The three docs5 log sections are `docs5-digest`, `docs5-notes`, `docs5-rows`.
117 Open rows start their Status with the kind tag they already gave; `tools/hardkind.py` also reads a later tag in the
cell (97 rows changed kind). `tools/standards_lint.py --diff` refuses a new handbook bullet without its confidence tag;
43 untagged bullets since the rule are tagged. `tools/emu/launch.ps1` takes the BIOS from `-Bios` or `DC_EMU_BIOS`.
`docs/matching-notes.md` is 24,917 bytes (log: docs6). Small contradictions fixed (runtime end 0x1027D0, pointers).
Not in main's tree: the merge `df924f15` left out the launcher's `DC_EMU_BIOS` change (`48cf94ef`) for the owner's review.

Open, in order:
1. `docs/hard-functions-done.md` rows say `log: docs5`; they mean `docs5-rows` (file outside this lane).
2. 26 Open rows stay over 600 characters without their Next cell (long Left cells); 93 Tried and 24 Diff cells stay cut.
3. Read against the rows' own tags, the kind rules agree on 92 of 244; untagged rows' kinds stay guesses.
4. `docs/function-index.md` is stale at the base: a plain `tools/fnindex.py` run rewrites 1,038 rows.
5. The top folder's instructions still give the runtime as ending at 0x1027f0.
Scripts: build/docs6/ (levels.py, restore_rows.py, logptr.py, kindeval.py, tagfix.py, kinddiff.py, lanefix.py,
lanefix2.py, hbtags.py, hbauto.py, trim_notes.py).
