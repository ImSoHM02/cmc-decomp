# small1 hand-off

Done (bare, full build byte-identical): `vfunc12C__19igPsx2VisualContextFi` (alchemy_1911B0,
alch122's b3 block, ruling alchnear1); `func_00309F50` now ends game_300F70 (cut moved
`0x309F50` -> `0x30A030`, config offset `0x20A0B0`), written as its twin `func_00309E70`.
Rows: hard-functions-done.md (both), units.md cut `0x30A030`, matching-log `## small1`.

Open, in order:
1. `func_0030A030` (callback, `flags |= 4; changed |= 3`) is referenced only by game_300F70
   functions: the cut may belong at `0x30A050`. Check with `tools/file_bounds.py --game`.
2. Unit `game_309F50` keeps its name though it now starts at `0x30A030`; a rename is the
   orchestrator's call.

Scripts: build/small1/ (put1.py, put2.py, fn.py: per-unit below-100 list from an objdiff report).
