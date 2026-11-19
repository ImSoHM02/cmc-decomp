# renamefast1 hand-off (2026-11-20)

`tools/rename.py` is faster, with the same output: the names a file holds are found as whole tokens first (one set lookup instead of one regex alternating ~2,600 names at every word start), a type's mangled pattern runs only where its `<len>Name` string occurs, and member rows skip files without the member's token. Checked by running the old and new tool on two copies of a tree with six rows reverted and one function renamed back in a source: identical files and identical `--apply`, `--dry-run` and `--check` output (`build/renamefast1/`).

Fields of a nested anonymous struct (`struct { ... } stats;`) now resolve: the body is the class `Owner::stats` (kept out of member rows). `tmp.stats.unk140` in game_34A070 resolves to its own view, so `UnkActorBase.unk140 -> cost` applies.

Rows: block `# renamefast1, 2026-11-20` in `config/renames.tsv`.

Left out:
- read16 `bits11` bit 2 -> `dimmed`: `bits11` is a shared `UnkBits8`; it needs a named bitfield view first (a hand edit).
- read16 `UnkActorBase.unk15C` (exp counter): no name proposed.
