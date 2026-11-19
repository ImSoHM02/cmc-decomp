# renamefast1 hand-off (2026-11-20)

`tools/rename.py` is faster with the same output: `--apply` 8.5 min -> 16 s, `--check` 5.6 min -> 10 s (scratch tree, all rows applied). The time went to regexes tried at every position: one alternation of ~2,600 names over src and the 76 MB of asm, the type mangled patterns over every file, and the member `call`/`qual` patterns (no literal prefix) over every file holding the member's token. Names are now found as whole tokens first, the mangled patterns run only where `<len>Name` occurs, and the member patterns run only next to a literal hit (`finditer_near`). Checked with `build/renamefast1/compare.sh A B` (old and new tool on two copies of a tree with six rows reverted and one function renamed back in a source: 0 files differ; `--apply` and `--check` output byte-identical; `--dry-run` prints the same lines) and `build/renamefast1/near_test.py` (finditer_near against finditer, 807 matches, 0 differ).

Fields of a nested anonymous struct (`struct { ... } stats;`) resolve now: the body is the class `Owner::stats`, kept out of member rows. `UnkActorBase.unk140 -> cost` applies (game_34A070's `tmp.stats.unk140` is its own view and stays).

Rows: block `# renamefast1, 2026-11-20` in `config/renames.tsv` (13 rows). `Board.sizes`/`Board.size` are held while game_2BFB00 and game_35A5E0 are skipped.

Left out:
- keymgr.h `Anim2D.volume -> time`, `unkA0 -> speed`: game_36EB00's Anim2D view already has `time`/`speed`, so a field row refuses; a hand edit of keymgr.h, or a row form for one header's view.
- read16 `bits11` bit 2 -> `dimmed`: `bits11` is a shared `UnkBits8`; it needs a named bitfield view first (a hand edit). `UnkActorBase.unk15C` (exp counter): no name proposed.
- read16 named 0x18 "kind"; actor_element_bonus reads it as flags, so the row says `effectFlags`.
- Applied member rows print `refused: ... already has a member` on every `--apply` (old behaviour, kept).
