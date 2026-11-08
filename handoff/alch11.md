# alch11 chain hand-off (alchemy_1169E0), last lane alch102

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17, alch78 17, alch80 10, alch91 4, alch93 6, alch96 5, alch99 2, alch102 1 (see `docs/matching-log.md` "## alch102").

## Tools
`build/tools-shared/worker_tools/alch99/` (`asm.py NAME...`, `targets.py`, `owners.py`, `dis.py`, `callers.py`); copy to `build/LANE/` and re-path `alch99` in eng.py/owners.py/row.py. `targets.py 2000 > build/LANE/targets.txt`, then `owners.py` writes `owners.tsv` (columns owner, evidence, addr, size, name, ...).

## Done by alch102
- Rename: `igSemaphore::vfunc7C` is `igResult vfunc7C(bool wait)` (`vfunc7C__15igPsx2SemaphoreFb`).
- Exact: `func_00146270` (`return **func_00145DC0();`).

## Open targets, in order
1. `vfunc74__11igPsx2MediaFPv`: 4 register diffs, C in the matching-log "## alch102" entry, row in `hard-functions.md`. Next: find the handle pool's real class (who fills `_handlePool`: igPsx2Media `vfunc5C`/`vfunc60`) and try an inline accessor of that class taking the index.
2. `vfunc94__11igMediaFileFv`: row in `hard-functions.md` (arg loaded before the object, `nop` slots); not retried by alch102.
3. Owner groups by size from a fresh `owners.tsv`. Small ones seen by alch102 and not tried: `func_0016E130` (igMallocMemoryPool, `this->vfunc84(&arg)` with the arg stored by `sd`, so a 64-bit parameter), `vfunc64`/`vfunc58__16igObjectDirEntryFv` (`if (obj) obj->_refCount++` on `a1`: needs a signature change and renames of the igDirEntry slots), `func_0016CE90` (setter of field 8, called by `igElfFile::vfunc68`), `func_001558C0` (vtable setter of field 0xC).
4. Older: igEventTracker `func_00145200`/`45270`/`452E0`, `func_00137770`, `func_0015DEB0`, `func_0013B940`.

## What worked
- Declarations that need `igResult` or class types go in the function's own block, not `//== @head` ("illegal storage class" there).
- Range-checked getters: one `&&` condition. Min of two ints: ternary (`slt`+`movz`).
- A field read before a call into an s-register: a local.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class (so `vfunc190__17igArenaMemoryPoolFv` too).

## Avoid
- Never run gates or try.sh while another gates run is going. Never type `python -`.
- The harness refuses compound shell commands with heredocs plus other commands; write files with the Write tool.
- Changing a virtual's type in a header renames its overrides: grep `src/`, fix `symbol_addrs.txt`, run `configure.py --split` before building.
