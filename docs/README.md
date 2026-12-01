# Documentation map

The top-level README says what the project is and how far it has got. To build it against your own copy of the game, start with `building.md`. After that:

| To | Read |
|---|---|
| set up the tools, build, check the bytes, run objdiff, rename symbols | `building.md` |
| learn the rules a change must follow, and how it gets accepted | `contributing.md`: "How changes are accepted" (the checks in order, and what lane, brief, hand-off, merge and owner mean), standards S1-S19 and the naming style |
| look up a ruling on a construct, a flag or a tool | `rulings.md` (the ruling log, oldest first) |
| find out why the lint allows something | `standards-exceptions.tsv` |
| start matching | `matching-notes.md`, then the rows for your functions in `hard-functions.md` |
| read the full story of a unit or a lever, or the whole of a digest line or `hard-functions.md` row cut short with `log:` | `matching-log.md` |
| see the functions a lane could not match, and the fakematch list | `hard-functions.md`; `hard-kinds.tsv` gives each row's kind of difference, and `hard-functions-done.md` keeps the rows whose function has since become exact |
| see what lanes left open | `open-work.md` (generated from `../handoff/` and the rulings) |
| choose what to work on next | no doc ranks the work yet: `open-work.md` lists open targets by unit and size, `building.md` "Picking functions that can be exact" gives a method, `toolchain.md` 5.11 counts the rows each open compiler difference holds, and `python tools/hardkind.py --list colour` lists the rows where only registers differ |
| learn how the game works, and how sure we are of each fact | `game-engine.md` (the handbook), including its corrections |
| see the types and the evidence for their layouts | `game-structs.md`; for Alchemy's classes, `alchemy-classes.md` (generated from the executable's type data) |
| see the compilers and flags, and the evidence for them | `compiler-id.md`; three studies of known compiler differences: `compiler-study-kd3.md` (3 and 20), `compiler-study-kd20.md` (20, 15, 25 and 34) and `compiler-study-kd22.md` (22 and 16) |
| look up how a compiler, SDK, library or tool behaves | `toolchain.md` |
| see the target build, its hash and the Phase 0 findings | `recon.md` |
| see where the executable is cut into units, and the evidence for each cut | `units.md`; `recut-study.md` tests proposed cuts in the large Alchemy units |
| read what one unit holds, function by function | `units/` (generated, one page per game or runtime unit, none yet for Alchemy; `units/README.md` is the index) |
| find a function by address, with its state and purpose | `function-index.md` (generated) |
| propose a name, or find where an old name went | `proposed-names.md`, `renamed-symbols.md` and `../config/renames.tsv` |
| skip a `behav_check` SOFT finding someone has already read | `soft-triage.md` |
| check behaviour in an emulator | `../tests/behaviour/`, one folder per scenario with its own README |
| see where imported code came from | `../CREDITS.md`, and the first line of each file in `../src/zlib/` and `../src/libpng/` |

Everything needed to continue the work should be in this repository. The repository is private, so if you needed something that isn't here, ask the owner, and add it to the doc that should have held it once you have it.
