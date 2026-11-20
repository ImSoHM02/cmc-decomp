# unitdoc1 hand-off

## Done
- `tools/unitdoc.py` writes `docs/units/UNIT.md` for the 54 game units and the two CodeWarrior runtime files, and `docs/units/README.md` (units by subsystem, "Where to start"). Names, comments, addresses and counts only. About 1.3 MB, deterministic (two runs give the same bytes), about 6 seconds.
- Each page: the opening comment, range and C/guarded/asm counts, entry points (callers in other units) and the data tables that list its functions, types with sizes from the offset comments, globals with comments (another file's comment when the unit has none, marked "from FILE"), every function with its comment and its callers and callees, and handbook section links.
- `docs/building.md` "Unit pages" says how to regenerate.

## After each merge
- `python tools/unitdoc.py` after `python tools/fnindex.py`, then commit `docs/units/` by name.

## Open, in order
1. Six game units have no opening comment (game_2AFC10, game_3239B0, game_38B320, game_39B9F0, game_3B1960, game_3D6B00): the index lists them under "Not described yet". cw/runtime has none either.
2. Subsystems come from the first keyword in each opening comment's first sentence (`SUBSYSTEMS` in the tool). A misplaced unit is fixed by rewording its opening sentence or by changing that table.
3. Most named globals have no comment in any file (about 280 rows over the pages show "no comment yet").
4. `--alchemy` pages work but are large (alchemy_1169E0 is about 1 MB), so they are left out of `docs/units/`.
