# alch11 chain hand-off (alchemy_1169E0), last lane alch80

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17, alch78 17, alch80 10 (see `docs/matching-log.md` "## alch80").

## Tools
`build/tools-shared/worker_tools/alch80/` once merged (else alch78's): `targets.py`, `owners.py` (owners.tsv), `dis.py`, `callers.py`, `gen3.py` (writes a blocks file from a table of near-identical getters). Run `targets.py 2000 > build/LANE/targets.txt` then `owners.py`. Re-path with `sed -i 's#build/alch80/#build/LANE/#g'`.

## Blocker first
vtab5 fixed 7 vtables (`igDirectory`/`igIGBFile` template base, pool and `igPsx2Thread` placeholder overrides out, `igCallStackTracer::vfunc5C`); `tools/unguard_loop.sh` linked 17 of the 23. 6 stay under `#ifdef NON_MATCHING` (`igMemoryPool::getMeta`, `igPsx2LongTimer::getMeta`, `igMallocMemoryPool::vfuncAC`, `igIntMetaField::vfuncDC`, `igMemoryRefMetaField::vfuncA4`, `igRawRefMetaField::vfunc9C`). The loop's remaining blockers (log `build/unguard/alchemy_1169E0_1.log`): `__vt__12igMemoryPool` (3 naming slots 0x14C/0x154/0x158: `func_00152B20`, `func_001526E0`, ...; alch39 named nearby slots) and `__vt__15igPsx2LongTimer` (the eight `func_0018C0B0`..`func_0018C410` sit in both `igLongTimer` and `igPsx2LongTimer`, declared pure in `igLongTimer`: read the bodies, declare them non-pure in the base, drop the subclass placeholders). Tools: vtab5's `vtfix.py diag`, `rmextra.py`, `measure2.py`, `better.py` in `build/vtab5/`. Then rerun the loop with a fresh gates report.

## Owner groups (owners.tsv, 1,176 unwritten)
unknown 247; igMemoryPool 74; igIGBFile 65; igEventTracker 53; igArenaMemoryPool 47; igMallocMemoryPool 27; igElfFile 25; igPsx2File 22; igMediaFile 22; igPsx2Media 20.

## Open targets, in order
1. `vfunc68__14igEventTrackerFiPi`: 7-bit packed read; three loop spellings missed (log). Next: `do { ... } while (c & 0x80)` with the shift add after the test, or `offset` reused as the pointer.
2. `vfunc70__9igIGBFileFv` (0x14C360): needs `func_0014BCF0` typed (igResult return through a stack temp) and `func_00169B10(_managingResource, _name)`.
3. igEventTracker `func_00145200`/`45270`/`452E0` (an int[16] at 0x50 of some object, -1 out of range): owner not confirmed; `func_00137770` (calls slot 0x58 with 0 into a temp result): owner not confirmed.
4. alch78's items: `func_0015DEB0`, `func_0013B940`, the find helpers, the setters with unknown owners.

## What worked
- Positive-sense nested ifs for range-checked getters (`if (i >= 0 && i < N) { ... } return 0;`).
- Slot 0x78 of igIGBFile has `this` in a1 (no argument): read a1 as `this` before inventing an argument.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class.

## Avoid
- Never run gates while editing the unit. Never type `python -` (alch80 hung one, stopped by PID). Run `configure.py --split` after renaming symbols in `config/symbol_addrs.txt`.
