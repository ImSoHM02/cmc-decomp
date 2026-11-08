# alch11 chain hand-off (alchemy_1169E0), last lane alch72

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 23 (see `docs/matching-log.md` "## alch72", "## alch68").

## Tools
In `build/tools-shared/worker_tools/alch72/` once merged (alch68's set was never copied there; alch72 took it from alch68's worktree): `tr.sh BLOCKS.c` (puts `//== NAME` blocks over bare `INCLUDE_ASM`, compiles the objdiff base, prints EXACT per block, writes `syms_BLOCKS.txt`), `put.py`, `chk.py`, `rep.py`, `targets.py 2000 > build/LANE/targets.txt`, `ls2.py MIN MAX` (now skips missing `.s` files), `addsyms.py SYMS.txt AFTER_NAME` (inserts symbol lines after a named line, refuses duplicate names or addresses; the harness refuses `sed .../r`), `genenum.py`. Re-path with `sed -i 's#build/alch72/#build/LANE/#g' -- FILES`.

## Open targets, in order
1. The rest of `ls2.py 0 80`, `-` owner lines that only need a global typed: `func_00186C60`/`func_00186C90` (`if (!D_00470B60) func_0018ACA0();` / `if (D_00470B60) func_0018ACD0();`; type `D_00470B60` first, see 2), `func_00185EC0` (returns `D_00470C70`, type its readers first), `func_0014DF40` (`func_00161B00(D_00470A80, arg)`), `func_0015AB70`/`func_0015AB90` (`D_00470908`'s object at 0x30, slots 0xC4/0xF4: add a typed field to igArkCore).
2. igArenaMemoryPool 0x190: `D_00470B60->vfunc30(arg)`; type `D_00470B60` first (set lazily to `&D_00470CC8`).
3. igCallStackTable 0x5C/0x58/0x60/0x64/0x68 and `func_00137770` (alch68's notes in the log).
4. igAliasMemoryPool 0xE4/0xEC; igMemoryFile 0x70/0x74 (varargs `return -1;` stubs).
5. Owner hunts: `0x1342A0`..`0x134310`, `0x135F90`, `0x136F70`..`0x136FD0`, `0x137230`..`0x1372D0`, `0x13FDF0`/`0x13FE00` (setters, callers `vfuncC0__14igEventTracker`, `func_001585E0`), `0x14D260`/`0x14D270`/`0x14D3E0` (igEventTracker's helpers by their callers), `0x15CA30`..`0x15D010` (tail calls to `func_0015C970`/`func_0015CF50` with a byte field: igMetaField family), `0x16E130`/`0x16E2D0`.
6. igEnumMetaField/igCompoundMetaField/igStringMetaField 0xD8.

## What worked
- Signatures from bodies: a `long` result passed straight to `__moddi3` means the slot returns `long` (an `int` adds `dsll32`/`dsra32`).
- Soft-float doubles compile to the original's `litodp`/`dpdiv`/`dpadd` calls: write the int constant (`/ 1000000000`), not `1e9`.
- Lazy enum getters, field load order and pointer walks as alch68's notes.

## Leave
- `0x1262A0`..`0x126310` (`sw zero,0(a0); return a0`: almost surely `igRef<T>`-like template constructors), template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies, `vfunc58/5C/60__8igFolderFv`, igObjectDirEntry 0x58/0x64, the primitive 0xDC.

## Avoid
- Never run gates while editing the unit (about 3 minutes). Compound shell commands with `cd` plus heredocs, `sed` with `r`/computed line numbers (refused): write scripts with the Write tool.
