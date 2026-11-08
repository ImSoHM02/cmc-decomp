# alch11 chain hand-off (alchemy_1169E0), last lane alch78

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17, alch78 17 (see `docs/matching-log.md` "## alch78").

## Tools
`build/tools-shared/worker_tools/alch78/` once merged: alch76's set plus `owners.py` (writes `owners.tsv`: owner, evidence, addr, size, name, prev/next named member, callers; one pass over `asm/`, about 20 s). Run `targets.py 2000 > build/LANE/targets.txt` first. Re-path with `sed -i 's#build/alch78/#build/LANE/#g' -- FILES`.

## Owner groups (owners.tsv, 1,193 unwritten)
unknown 251; igMemoryPool 74; igIGBFile 64; igEventTracker 53; igArenaMemoryPool 50; igMallocMemoryPool 27; igMetaField 26; igElfFile 25; igPsx2File 25; igObjectDirEntry 23; igMediaFile 20; igPsx2Media 20. Evidence "caller" is the caller's class (a hint, not ownership); "between" (named members of one class on both sides) is the strongest. The `0x18D160`..`0x18D340` run (30 x 16 bytes) is `igTNonRefCountedObjectList<T>::vfunc58` template members: leave.

## Open targets, in order
1. `func_0015DEB0` (igMetaObject `_children` count or 0): missed twice (see the log); the target puts the zero path first. Next: a local `__internalObjectList* children` or a ternary.
2. `func_0013B940` (igDirectory info by index): two spellings missed (alch76 log); next a result variable.
3. Find helpers through `func_0014CD10` (now declared in the unit: list, field, value) and `func_00161F90` (igObjectList, same shape): `func_0013B920` (igDirectory `_infoList` by `igNamedObject_k_name`), `func_0013C380`.
4. List helpers whose owner sits in a field: `func_001670A0`/`func_00167080` (the object at igIniShaderFactory 0x1C), `func_00163A30`/`func_00163A40`, `func_0015BEE0` (caller `func_001712D0`).
5. Setters with unknown owners: `func_0013FDF0`/`func_0013FE00` (0x20/0x24, igEventTracker callers), `func_0016C4C0`/`D0`, `func_0016CE90`/`EA0` (igElfFile/igSymbolTable callers), `func_00145F90`, `func_001558C0` (igMemoryPool vtable data).
6. alch76's items 3-6 still stand: `D_00470B60`'s class, `D_00470A80`, igCallStackTable, igAliasMemoryPool, the hunts at `0x1342A0`.., `0x145200`.., `0x16E130`/`0x16E2D0`.

## What worked
- `switch` on a method byte for the slot dispatch (`func_0015C970`, `func_0015CF50`) matched first time.
- New igArkCore fields from the appenders; `(igObject*)function` for a list of function pointers (for a ruling).

## Leave
- `0x1262A0`..`0x126310`, template members, `igRef<T>` destructor copies, the `vfunc28` bodies, the primitive 0xDC, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`.

## Avoid
- Never run gates while editing the unit. The harness refuses `sed 'Nr file'` and heredocs in compound commands: use the Write and Edit tools.
