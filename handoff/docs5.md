# docs5 hand-off (the big docs back to their size caps)

Done: the ruling log moved from `docs/contributing.md` to `docs/rulings.md` (871 lines, unchanged and in order); `contributing.md`
keeps "Rulings and the standards version" as the pointer. `tools/rename.py` keeps `docs/rulings.md` as written (KEEP), `proselint.py`
reads it as a log, `openwork.py` takes its "waits for" lines from it, `standards_lint.py` treats it as a log and, with `--diff`, no
longer judges a line moved from another place in the diff as new. `docs/matching-notes.md` is a 25 KB digest again: 276 long
lines moved word for word to the matching log (log: docs5), the digest keeps their first clause ending in "(log)".
`docs/hard-functions.md`: 24 rows whose Status said done moved to `docs/hard-functions-done.md`; 504 open rows cut to 600 characters,
the full rows kept in the matching log; `tools/hardkind.py` kinds and levels and `tools/fnindex.py`'s output are unchanged.

Open, in order:
1. 79 open rows still over 600 characters: 29 whose cells hold a `|` inside code (the table splits them); 50 where a shorter
   row changes the kind `hardkind.py` guesses from the text (20 untouched, 30 cut with Left and Diff whole): a `kind:` tag frees them.
2. 255 stand-in rows and 12 fakematch rows over 600 characters (their columns differ; not in this lane).
3. Pointers to `contributing.md` "Rulings" outside these files: `tools/cc.py` line 1681 (a comment; cc.py is a build input).
4. Five stale names in `hard-functions.md` rows (proselint `stale-name`, there before this lane).
Scripts: build/docs5/ (split_rulings.py, trim_notes.py, trim_hard.py, hk_dump.py, hf_scan.py).
