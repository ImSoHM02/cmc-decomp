# alch11 chain hand-off (alchemy_1169E0), last lane alch107

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17, alch78 17, alch80 10, alch91 4, alch93 6, alch96 5, alch99 2, alch102 1, alch107 2 (see `docs/matching-log.md` "## alch107").

## Tools
`build/tools-shared/worker_tools/alch107/` (`asm.py NAME...`, `targets.py`, `owners.py`, `dis.py`, `callers.py`, `mkv.py` variant writer, `tryall.sh N...` runs try.sh on `b/vN.txt`); copy to `build/LANE/` and re-path `alch107` in gates.sh/eng.py/owners.py/row.py (don't overwrite the gates.sh setup writes; or re-path it). `targets.py 2000 > build/LANE/targets.txt`, then `owners.py` writes `owners.tsv`.

## Done by alch107
- Exact and linked: `igPsx2Media::vfunc74` (lever: inline `get(index)` accessor on the pool struct) and `igPsx2Media::vfunc60` (now `void vfunc60(void* handle)` in igMedia/igPsx2Media; symbol `...FPv`).
- `igPsx2MediaHandle`/`igPsx2MediaHandlePool` are file-scope types before `vfunc60` in `alchemy_1169E0.c`; use them for the other igPsx2Media handle functions.

## Open targets, in order
1. Rest of igPsx2Media with the pool struct: `vfunc58` (index back on the free list: `if (index < _capacity && index >= 0) { grow _free by 8 through func_0014F4F0 when _freeCount >= _freeCapacity; _free[_freeCount++] = index; }` between the `_sema` take/release; needs `vfunc58(int)` signature like vfunc60), `vfunc54`, `vfunc5C`, `vfunc64`, `vfunc70`.
2. `vfunc94__11igMediaFileFv`: row in `hard-functions.md`; not retried.
3. Owner groups by size from a fresh `owners.tsv`. Small ones not tried: `func_0016E130` (igMallocMemoryPool, `this->vfunc84(&arg)` with a 64-bit parameter), `vfunc64`/`vfunc58__16igObjectDirEntryFv` (signature change + igDirEntry renames), `func_0016CE90` (setter of field 8, called by `igElfFile::vfunc68`), `func_001558C0` (vtable setter of field 0xC).
4. Older: igEventTracker `func_00145200`/`45270`/`452E0`, `func_00137770`, `func_0015DEB0`, `func_0013B940`.

## What worked
- Register choice of a pointer feeding an index: an inline member accessor taking the index (the object becomes the inline's argument register).
- Declarations that need `igResult` or class types go in the function's own block, not `//== @head`.
- Range-checked getters: one `&&` condition. Min of two ints: ternary.
- igResult-returning callees take a hidden return pointer in `a0` (a stack slot); declare them `igResult`.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class (so `vfunc190__17igArenaMemoryPoolFv` too).

## Avoid
- Never run gates or try.sh while another gates run is going. Never type `python -`.
- The harness refuses compound shell commands with heredocs plus other commands; write files with the Write tool.
- Changing a virtual's type in a header renames its overrides: grep `src/`, fix `symbol_addrs.txt`, run `configure.py --split` before building.
