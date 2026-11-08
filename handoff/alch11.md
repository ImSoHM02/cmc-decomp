# alch11 chain hand-off (alchemy_1169E0), last lane alch110

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17, alch78 17, alch80 10, alch91 4, alch93 6, alch96 5, alch99 2, alch102 1, alch107 2, alch110 4 (see `docs/matching-log.md` "## alch110").

## Tools
`build/tools-shared/worker_tools/alch107/` (`asm.py NAME...`, `targets.py`, `owners.py`, `dis.py`, `callers.py`, `mkv.py`, `tryall.sh N...` on `b/vN.txt`). Copy only the scripts to `build/LANE/` (NOT gates.sh/report*.json, which setup writes; alch110 overwrote them and had to re-run `gates.sh --baseline`), then re-path `alch107` in them.

## Done by alch110
- Exact and linked: igPsx2Media `vfunc54` (int, take index), `vfunc58(int index)`, `vfunc64(void* handle, const void* buffer, int size)` (write), `vfunc70(void* handle, int offset, int whence)` (seek). Headers igMedia.h/igPsx2Media.h changed; `igStringRef` got a counting copy constructor in `igObject.h`.
- Pool struct now sits before `vfunc54`; entry words `_path` (char*), `_mode`, `_fd`.

## Open targets, in order
1. `vfunc5C__11igPsx2MediaFiRC11igStringRefi` (open): 19 diffs under NON_MATCHING, s0/s1 swap of the name/mode params. Row in `hard-functions.md` with the next three things to try.
2. igPsx2Media `vfunc68`, `vfunc6C` (likely read and another RPC; same pattern as vfunc64/70: `_commandBuffer` send, `+16` receive, `func_00189270`), `vfunc08`/`vfunc0C`/`vfunc30`, `func_00189B90` (path conversion, strchr ':' and a 5-entry device table at `D_003F06E0`), `func_0018A3B0`.
3. `vfunc94__11igMediaFileFv`: row in `hard-functions.md`; not retried.
4. Owner groups by size from a fresh `owners.tsv` (small ones: `func_0016E130`, `vfunc64`/`vfunc58__16igObjectDirEntryFv`, `func_0016CE90`, `func_001558C0`).
5. Older: igEventTracker `func_00145200`/`45270`/`452E0`, `func_00137770`, `func_0015DEB0`, `func_0013B940`.

## What worked
- Counter updates in their own statement (`x = a[n - 1]; n--;`, `a[n] = x; n++;`): `--`/`++` inside the subscript reorders the store.
- Size arithmetic MWCC must not fold: two statements (`s = len + 5; s = (s + 15) & ~15;`).
- Pointer feeding an index: the pool's inline `get(index)`. igResult callees take a hidden return pointer in `a0`; declare them `igResult`. Declarations using `igResult` go in the function's own block.
- Min of two ints: ternary; range checks: one `&&`.

## Leave
- `0x1262A0`..`0x126310`, `0x18D160`..`0x18D340` templates, `igRef<T>` destructor copies, `vfunc28` bodies, primitive 0xDC, `D_00470B60`'s class (so `vfunc190__17igArenaMemoryPoolFv` too).

## Avoid
- Never run gates or try.sh while another gates run is going. Never type `python -`; write scripts with the Write tool (heredoc + other commands is refused).
- Changing a virtual's type renames its overrides: grep `src/`, fix `symbol_addrs.txt` and the INCLUDE_ASM line, run `configure.py --split` before building.
- The equiv_check WARN on `game/game_2D2310` `func_002D4DB0` (91.64 -> 91.50) appeared in alch110's gates without any game edit; check it on main before blaming this unit.
