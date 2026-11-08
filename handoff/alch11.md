# alch11 chain hand-off (alchemy_1169E0), last lane alch93

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17, alch78 17, alch80 10, alch91 4, alch93 6 (see `docs/matching-log.md` "## alch93").

## Tools
`build/alch93/` (in the lane's worktree; copies of alch91's in `build/tools-shared/worker_tools/alch91/`): `asm.py NAME...`, `targets.py`, `owners.py`, `dis.py`, `callers.py`. Re-path `alch93` to your lane. Run `targets.py 2000 > build/LANE/targets.txt`, then `owners.py`.

## Done by alch93
- igDirEntry 0x7C/0x84/0x88/0x8C are `void (igIGBFile* file)`; overrides renamed to `...FP9igIGBFile` (igDirEntry, igObjectDirEntry 84/88/8C, igMemoryDirEntry 7C/8C). The igObjectDirEntry 88/8C and igMemoryDirEntry 7C/8C bodies are still asm: now writable.
- igMedia 0x74 is `int (void* handle)`; `vfunc74__11igPsx2MediaFPv` renamed (body still asm).
- `func_0013B450` declared `igDirEntry* (igDirectory*, int)`; `func_0013B310` passes both through (still exact).
- igIGBFile 0x70/0x7C return igResult.

## Open targets, in order
1. `vfunc94__11igMediaFileFv`: 14 diffs, see its `hard-functions.md` row (argument loaded before `_media`). Check the 0x40 field's type first.
2. The now-typed overrides: `vfunc88/8C__16igObjectDirEntryFP9igIGBFile`, `vfunc8C__16igMemoryDirEntryFP9igIGBFile` (11 words, easy), `vfunc74__11igPsx2MediaFPv`.
3. `vfunc68__14igEventTrackerFiPi` (8 register diffs; try `const signed char* p = data; p += offset;`), `func_0017FB50`/`func_0017FC20` (ruling: type the ELF header as a struct with e_shentsize etc. instead of `*(unsigned short*)&_header[0x2E]`; try a result local).
4. Owner groups by size from `owners.tsv` (regenerate it: alch91's list is stale by 7).
5. Older: igEventTracker `func_00145200`/`45270`/`452E0`, `func_00137770`, alch78's `func_0015DEB0`, `func_0013B940`.

## What worked
- Directory entries are `((igDirEntry**)file->_data)[i]` (igTObjectList keeps `_data` untyped, like `find`/`removeAt`).
- A count read once into a local: declare `int count;` before `int i;` to get the target's s-register order.
- Read callers for the argument count and type: a1 often still holds a just-loaded field.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class (incl. `vfunc190__17igArenaMemoryPoolFv`).

## Avoid
- Never run gates while editing the unit. Never type `python -`. Run `configure.py --split` after renames in `config/symbol_addrs.txt`.
- The harness refuses `sed`/`cp` with shell variables or loops; write plain commands or a script file.
