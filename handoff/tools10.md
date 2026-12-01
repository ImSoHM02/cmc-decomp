# tools10: a row-aware merge driver for the shared docs, and a check of a merged doc

- `tools/docmerge.py BASE OURS THEIRS [-o OUT]`: rows and bullets keyed by their first
  backticked word (renames paired by the rest of the row), both-side edits merged word by word,
  conflicts only around rows it cannot merge; prose and headings conflict when both changed.
- `--check BASE OURS THEIRS MERGED` (paths or `REV:PATH`): lost changes, rows changed on one
  side and removed on the other, duplicated keys, stale base lines, both versions kept, lines in
  no parent. `--selftest`: 14 cases (the three 2026-12-01 incident shapes and the brief's list).
- `.gitattributes`: the six shared docs get `merge=docrows`; building.md "Merging the docs".
  Each checkout that merges runs once: `git config merge.docrows.driver "python tools/docmerge.py %O %A %B"`.
- Replayed on debt3, debt5, typename15, cdraft37, debt6: docmerge matched the commit or
  improved on it (debt3's game-engine.md kept two old bullets and moved six under 5.3; the
  driver keeps them in place). typename15's `actor_request_anim` row (changed on main, removed
  by the lane as matched) comes out as a one-row conflict; the commit's removal was right.
- Open: a row keyed by a word shared by many rows (`int` in a struct table) is paired by
  similarity, and a heavy rewrite of a prose paragraph on both sides may come out as both texts.
