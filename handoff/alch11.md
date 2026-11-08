# alch11 chain hand-off (alchemy_1169E0), last lane alch113

Done so far: see `docs/matching-log.md` "## alch113" and "## alch110".

## First thing to do
Run `tools/unguard_loop.sh alchemy/alchemy_1169E0 build/LANE/report.json` after gates: alch113's two exact functions (`vfunc68__11igPsx2MediaFPvPvi`, `vfunc6C__11igPsx2MediaFPvPviPvi`) are still under `#ifdef NON_MATCHING` (lane ran out of time before the loop).

## Tools
`build/tools-shared/worker_tools/alch110/` (`asm.py NAME...`, `targets.py`, `owners.py`, `dis.py`, `callers.py`, `tryall.sh N...` on `b/vN.txt`). Copy single scripts to `build/LANE/` (never gates.sh/report*.json), re-path the lane name. alch113's `mk5c.py` (vfunc5C variant generator) is in its worktree build dir only.

## Open targets, in order
1. `vfunc5C__11igPsx2MediaFiRC11igStringRefi`: 14 diffs (NON_MATCHING), only name/mode s0/s1 swapped. Row in `hard-functions.md`. It is the defuse_check WARN.
2. igPsx2Media `vfunc08`/`vfunc0C`/`vfunc30`, `func_00189B90` (path conversion), `func_0018A3B0` (read RPC: media, handle, buffer, size, callback, command 3, data/thread id, int* result).
3. `vfunc94__11igMediaFileFv` (row in `hard-functions.md`).
4. Owner groups by size from a fresh `owners.tsv`.
5. Older: igEventTracker `func_00145200`/`45270`/`452E0`, `func_00137770`, `func_0015DEB0`, `func_0013B940`.

## What worked
- Local declaration order changes s-register colouring: declaring all locals at the top in reverse use order took vfunc5C from 19 to 14.
- Counter updates in their own statement; size arithmetic in two statements; igResult callees declared `igResult`.
- try.sh reports "missing" for a function already under NON_MATCHING: take the guarded body out first (`put5c.py` puts it back).

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class (so `vfunc190__17igArenaMemoryPoolFv` too).

## Avoid
- Never run gates or try.sh while another gates/try run is going. Never type `python -`.
- Changing a virtual's type renames its overrides: fix `symbol_addrs.txt` and the INCLUDE_ASM line, run `configure.py --split` before building.
