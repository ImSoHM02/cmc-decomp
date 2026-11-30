# standards1 hand-off

## Done
- `docs/contributing.md` carries the numbered standards S1-S19 (version 1, 2026-12-01) before "## Rulings"; the ruling lines are unchanged, under a log header that says how a new ruling is written.
- `docs/README.md` maps the docs.

## Open, in order
1. An `UPSTREAM` file for `src/zlib/` and one for `src/libpng/` (S16): release URL, licence, checksums as imported, and the local changes (libpng's two `pngconf.h` edits).
2. The source-tag table in `docs/proposed-names.md` (S13 lists the tags), and `tools/rename.py` or the lint reading the tag at the start of the `config/renames.tsv` evidence column.
3. `tools/alchemy_meta.py` taking a hand mark without a lane tag, so the S14 exemption for `include/alchemy/` can go.
4. A ruling on whether "another spelling of the same address" stays ordinary C (S18 note) or becomes listed, as the template has it.
5. A `.clang-format` choice for S15, pinned in `docs/compiler-id.md`.
