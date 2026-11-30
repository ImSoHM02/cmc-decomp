# docs3 hand-off

## Done
- `docs/game-engine.md`: confidence words and evidence rules at the top (untagged older facts read as `[likely]`); section 19 Corrections with seven recorded corrections, section 20 Open conflicts (empty).
- `docs/hard-functions.md`: the equivalence-level rule; 775 guarded rows carry `equivalence: static` after their kind tag. `tools/hardkind.py` reads rows without the tag (same kinds) and has `level()`; `tools/fnindex.py` prints and totals the guarded functions by level (static 962, runtime 0, none 34).
- `tools/rename.py` writes a Why column into `docs/renamed-symbols.md` (first sentence of the evidence, 120 characters); the table is regenerated over the same 5,050 rows.
- `docs/proposed-names.md`: source tags (`META`, `STR:"..."`, `CXX`, `CWRT`, `SDK:<lib>`, `DOC:<where>`, `CALLS`, `RUN:<scenario>`, `REASONED`); renames.tsv evidence starts `TAG; evidence` from now on.
- `tests/behaviour/README.md`: the scenario format and `tools/behaviour_run.py`'s planned interface.

## Open, in order
1. 34 guarded functions have no row that `hardkind.functions()` reads as naming them (names inside a row's description, names written with argument lists, rows 275 and 776 among them): give them rows or fix the Function cells, then mark them `static`.
2. `tools/behaviour_run.py`, a NON_MATCHING link target in `configure.py`, and the launcher's input playback, timed memory reads and `-Scenario` option.
3. Retag the handbook's untagged facts, and backfill renames.tsv tags (debt lanes).
4. The brief's correction "`g_board` was once called the stage" has no record in the handbook, the matching log or renames.tsv, so section 19 leaves it out.
