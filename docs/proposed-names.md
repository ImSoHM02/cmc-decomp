# Proposed names

Names that workers propose while matching wait here for a batch rename pass by the orchestrator. Renaming per lane causes merge conflicts everywhere.

Rules:
- One row per symbol. The evidence is what the function does or what the data holds (calls, strings, the fields it uses), not a guess from its neighbours.
- Use the project's naming style: `unit_verb_object` for functions (for example `map_unit_move`), `g_` for globals, types in PascalCase.
- A batch rename updates the symbol files, sources, headers and docs in one commit. Then the done rows move to `docs/renamed-symbols.md`, so old names in the logs stay searchable.

| Old | Proposed | Kind | Evidence | Lane |
|---|---|---|---|---|
