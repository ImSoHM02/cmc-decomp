# standards2 hand-off

## Done
- S16: `src/zlib/UPSTREAM` and `src/libpng/UPSTREAM` (release, licence, SHA-256 of the files as imported, local changes); the lint reads all 34 checksums and refuses a changed file.
- S14: hand marks without a lane (`/* hand */`, `hand: note`, `(hand)`) on 3,726 lines in `src/alchemy/` and `include/alchemy/`; `tools/alchemy_meta.py` reads them (the same 340 headers carry a mark) and still reads the older lane tags. The exemption is gone from S14.
- `tools/standards_lint.py`: `ruling LANE` and a ruling line's `(LANE, DATE; Sn)` are anchors; generated docs are out of S14; `--diff` reports a changed line only for findings its old version did not have, for every rule. S14 whole tree 5,326 before, 1,754 after; `--diff 8429bb7c` 674 on main, 14 after (lane IDs new in hand-written docs).
- S15: `.clang-format` for clang-format 19.1.7 (185 changed lines of 7,992 in five units; plain LLVM 4,854, WebKit 901), pinned in `docs/compiler-id.md`; applies to touched files from now on.
- `docs/hard-functions.md`: the 35 guarded functions without a readable row now have one (hardkind reads all 997), tagged `equivalence: static` (equiv_check OK or NOTE, behav_check OK or SOFT for all 35).

## Open, in order
1. `docs/building.md` (around line 361) still tells lanes to write `hand: LANE`; it should say `/* hand */` or `hand: note`.
2. S16's text in `docs/contributing.md` still says neither folder has an `UPSTREAM` file.
3. The lint's S15 note and docstring still say there is no `.clang-format`; a `clang-format --dry-run` check on touched files is still to be written.
4. 331 lane IDs left in Alchemy comments outside the marks (provenance prose such as `signature alch122`), for a debt lane.
5. The orchestrator decides whether S15's new format rule bumps the standards version.
