# alch11 chain hand-off (alchemy_1169E0), last lane alch116

Done so far: see `docs/matching-log.md` "## alch116", "## alch113" and "## alch110".

## State
Nothing guarded is waiting: alch116 ran `tools/unguard_loop.sh` (6 unguarded, byte-identical).

## Tools
`build/tools-shared/worker_tools/alch113/` (`asm.py NAME...`, `targets.py`, `owners.py`, `dis.py`, `callers.py`, `mv.py`). Copy single scripts to `build/LANE/` (never gates.sh/report*.json). alch116's `movepool.py`, `docs.py` and blocks `b/v1,v2,v4.txt` are in its worktree `build/alch116/` only (the func_00189B90 draft is v4.txt; ask the orchestrator if it was copied to worker_tools).

## Open targets, in order
1. `func_00189B90` (path conversion): 169 diffs, row in `hard-functions.md`. Lever found: the cdrom flag `unsigned char`, set with `if (i < 2) cdrom = 1; else cdrom = 0;`. Left: the appends read `_conversionString` and `_length` before `strlen`; try an igStringObj inline append member.
2. `vfunc5C__11igPsx2MediaFiRC11igStringRefi`: at most one more attempt, keep only a form that passes defuse_check (row). Note: the entry path is now `igStringRef _path`, read as `entry->_path._string`.
3. `vfunc94__11igMediaFileFv` (row in `hard-functions.md`).
4. Owner groups by size from a fresh `owners.tsv`.
5. Older: igEventTracker `func_00145200`/`45270`/`452E0`, `func_00137770`, `func_0015DEB0`, `func_0013B940`.

## What worked
- Plain C first try for the igPsx2Media init/teardown and RPC helpers; `if (x == 0) {...} else {...}` order decides block layout.
- Functions returning `igResult` through the hidden pointer must be declared `igResult` (igSemaphore::vfunc54 now is).
- Counter updates in their own statement; size arithmetic in two statements.
- try.sh reports "missing" for a function already under NON_MATCHING: take the guarded body out first.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class (so `vfunc190__17igArenaMemoryPoolFv` too).

## Avoid
- Never run gates or try.sh while another gates/try run is going. Never type `python -`.
- Changing a virtual's parameter types renames its overrides: fix `symbol_addrs.txt` and the INCLUDE_ASM line, run `configure.py --split` before building.
