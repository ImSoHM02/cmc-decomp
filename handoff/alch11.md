# alch11 chain hand-off (alchemy_1169E0), last lane alch91

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17, alch78 17, alch80 10, alch91 4 (see `docs/matching-log.md` "## alch91").

## Tools
alch80's `targets.py`, `owners.py`, `dis.py`, `callers.py` (re-path `build/alch80/` to your lane), plus alch91's `asm.py NAME...` (compact asm of unit functions). Run `targets.py 2000 > build/LANE/targets.txt`, then `owners.py`.

## Owner groups (owners.tsv after alch91, 1,162 unwritten)
unknown 247; igMemoryPool 74; igIGBFile 61; igArenaMemoryPool 51; igEventTracker 46; igMallocMemoryPool 26; igPsx2File 25; igElfFile 23; igObjectDirEntry 23; igMediaFile 20; igPsx2Media 18.

## Open targets, in order
1. Retype placeholder slots (biggest unlock): igDirEntry 0x7C/0x84/0x88/0x8C take the directory (igIGBFile*, maybe igDirectory*) in a1. Overrides to rename: `vfunc7C/84/88/8C__10igDirEntryFv` (empty bodies in the unit), `vfunc84__16igObjectDirEntryFv` (C body), `vfunc88/8C__16igObjectDirEntryFv`, `vfunc7C/8C__16igMemoryDirEntryFv`, and any igExternal*Entry override. Then: `func_00146D80` (loop, 0x88), `func_00146E10` (zeroes 0x8C-0x98, loop, 0x8C), `vfunc7C__9igIGBFileFv` (zeroes 0xFC/0x108/0x10C, count read once, loop over `func_0013B450`, 0x7C), `func_0014BCF0` (count re-read each pass, 0x84), then `vfunc70__9igIGBFileFv` (call `func_0014BCF0` into a temp, `func_00169B10(_managingResource, _name)`, set `_readFilePostProcessedState`). `func_0013B450(igDirectory*, int)` must keep `func_0013B310` a pass-through.
2. igMedia 0x74 is `int (void* handle)` (rename `vfunc74__11igPsx2MediaFv`); then `vfunc94__11igMediaFileFv`: `_isBinary ? _media->vfunc74(_fileHandle) : _bufPos`.
3. `vfunc94__10igPsx2FileFv`: `_isBinary ? fioLseek((int)_fileHandle, 0, 1) : _bufPos` (fioLseek needs a declaration).
4. `vfunc68__14igEventTrackerFiPi`: 8 diffs, registers only (see log). Next: the pointer in `offset` itself (`offset += (int)data` style is not natural; try `const signed char* p = data; p += offset;`).
5. `func_0017FB50`/`func_0017FC20` (igElfFile getters, 2-3 diffs): try a result local (`unsigned char* r = NULL; if (...) r = ...; return r;`).
6. Older: igEventTracker `func_00145200`/`45270`/`452E0`, `func_00137770`, alch78's `func_0015DEB0`, `func_0013B940`.

## What worked
- Read callers for the argument count: `func_0013BBF0` has a 4th argument both callers zero (a3), and a1 often still holds a just-loaded field.
- `if (x >= N) return B; return A;` when the target tests `x < N` and branches to A.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class (incl. `vfunc190__17igArenaMemoryPoolFv`).

## Avoid
- Never run gates while editing the unit. Never type `python -`. Run `configure.py --split` after renames in `config/symbol_addrs.txt`.
