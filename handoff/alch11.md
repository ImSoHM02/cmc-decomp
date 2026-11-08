# alch11 chain hand-off (alchemy_1169E0), last lane alch99

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17, alch78 17, alch80 10, alch91 4, alch93 6, alch96 5, alch99 2 (see `docs/matching-log.md` "## alch99").

## Tools
`build/alch99/` (in the lane's worktree; alch96's copies are in `build/tools-shared/worker_tools/alch96/`): `asm.py NAME...`, `targets.py`, `owners.py`, `dis.py`, `callers.py`. Re-path `alch99` in eng.py/owners.py/row.py. `v1.c`..`v4.c` are the igElfFile getter attempts (v4 exact).

## Done by alch99
- Exact: igElfFile getters `func_0017FB50`/`func_0017FC20` (one `&&` condition).

## Open targets, in order
1. `vfunc74__11igPsx2MediaFPv` (0x18A6A0). Needs first: `igSemaphore`/`igPsx2Semaphore::vfunc7C` as `igResult vfunc7C(bool wait)` (the asm of 0x18AA60 tests `a2` and writes the hidden result); that changes the mangled name, so the orchestrator renames `vfunc7C__15igPsx2SemaphoreFv` -> `vfunc7C__15igPsx2SemaphoreFb` (ask in the report, or the lane's brief allows `configure.py --split`). Declare `func_00189270` as `extern "C" igResult func_00189270(igPsx2IopRpcConnection*, int, void*, int, void*, int, int)`. Body sketch in `docs/game-engine.md` ("Psx2 media over IOP RPC"): `_sema->vfunc7C(1)`; command words from `_commandBuffer`; the receive pointer `_commandBuffer + 16` is a local kept in s0; `result = *recv`; `_sema->vfunc74()`; return result.
2. `vfunc94__11igMediaFileFv`: 14 diffs, row in `hard-functions.md` (no scheduling at all in the target: `nop` in both slots; handle loaded before the object).
3. Owner groups by size from a fresh `owners.tsv` (run `targets.py 2000 > build/LANE/targets.txt`, then `owners.py`). Other igObjectDirEntry/igMemoryDirEntry slots (`vfunc54/90/80/74/78/6C/58/5C`) are close neighbours.
4. Older: igEventTracker `func_00145200`/`45270`/`452E0`, `func_00137770`, `func_0015DEB0`, `func_0013B940`.

## What worked
- Range-checked getters: one `if (p != NULL && i >= 0 && i <= count)` condition, not nested ifs (nested ifs fill the `bltz` slot).
- Min of two ints: `n = n < remaining ? n : remaining;` gives `slt`+`movz`.
- A field read before a call into an s-register: a local (`int bufferSize = file->_objectBufferSize;`).
- Register order of two zero-initialised locals: declare in reverse, initialise in the target's order.
- Directory entries are `((igDirEntry**)file->_data)[i]`; count local declared before `int i;`.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class.

## Avoid
- Never run gates while editing the unit. Never type `python -`.
- The harness refuses compound shell commands that loop over try.sh; run one try.sh per command.
- Changing a field or virtual's type in a header can break game code that calls the old type: grep `src/` before the gates.
