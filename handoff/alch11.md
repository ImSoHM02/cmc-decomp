# alch11 chain hand-off (alchemy_1169E0), last lane alch96

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17, alch78 17, alch80 10, alch91 4, alch93 6, alch96 5 (see `docs/matching-log.md` "## alch96").

## Tools
`build/alch96/` (in the lane's worktree; alch93's copies are in `build/tools-shared/worker_tools/alch93/`): `asm.py NAME...`, `targets.py`, `owners.py`, `dis.py`, `callers.py`, `mk.py` (unused). Re-path `alch96` in eng.py/owners.py/row.py. Blocks files `b1.c`..`b9.c` hold the attempts.

## Done by alch96
- `igMetaObject::_writeProxy` typed `igMetaObject* (*)()`; game_340C20 `func_003415C0` adjusted (no cast).
- igElfFile `_header` typed `igElfHeader` (ELF32 struct in igElfFile.h).
- Exact: igMemoryDirEntry 7C/8C, igObjectDirEntry 88/8C, igEventTracker::vfunc68.

## Open targets, in order
1. `func_0017FB50`/`func_0017FC20`: 2 diffs each (the `bltz` delay slot). The nested-if version with a result local is in `build/alch96/b9.c` (FB50) / `b8.c` (FC20). Row in `hard-functions.md`.
2. `vfunc74__11igPsx2MediaFPv` (typed by alch93, still asm; not tried).
3. `vfunc94__11igMediaFileFv`: 14 diffs, row updated (look for an inline igMedia call evaluating the handle first).
4. Owner groups by size from a fresh `owners.tsv` (run `targets.py 2000 > build/LANE/targets.txt`, then `owners.py`). Other igObjectDirEntry/igMemoryDirEntry slots (`vfunc54/90/80/74/78/6C/58/5C`) are close neighbours of today's work.
5. Older: igEventTracker `func_00145200`/`45270`/`452E0`, `func_00137770`, `func_0015DEB0`, `func_0013B940`.

## What worked
- Min of two ints: `n = n < remaining ? n : remaining;` gives `slt`+`movz`.
- A field read before a call into an s-register: a local (`int bufferSize = file->_objectBufferSize;`).
- Register order of two zero-initialised locals: declare in reverse, initialise in the target's order (`int result; int shift = 0; result = 0;`).
- Directory entries are `((igDirEntry**)file->_data)[i]`; count local declared before `int i;`.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class.

## Avoid
- Never run gates while editing the unit. Never type `python -`.
- The harness refuses compound shell commands with heredocs/`&&` chains that write files; use the Write/Edit tools for files, plain single commands otherwise.
- Changing a field type in a header can break game code that casts to the old type: grep `src/` for the field before the gates.
