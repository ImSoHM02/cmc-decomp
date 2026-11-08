# alch11 chain hand-off (alchemy_1169E0), last lane alch64

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20 (see `docs/matching-log.md` "## alch64", "## alch63").

## Open targets, in order
Tools: copy from `build/tools-shared/worker_tools/alch64/` once merged: `tr.sh BLOCKS.c` (puts `//== NAME` blocks over bare `INCLUDE_ASM`, compiles the objdiff base, prints EXACT per block; `tr.sh BLOCKS.c rep` replaces written bodies), `put.py`, `chk.py`, `rep.py`, `targets.py 2000 > build/LANE/targets.txt`, then `ls2.py MIN MAX` (re-path `build/alch64/` with `sed -i ... -- FILE`).
1. Slot renames (arguments; model alch63's `s63.py`: headers, `symbol_addrs.txt`, `INCLUDE_ASM` names, then `configure.py --split`):
   - igPsx2Thread 0x5C: `igResult (unsigned long long usec)`, body `if (D_0046E9C8) { func_00260F10((int)(usec / 1000000)); return D_0042B270; } return D_0042B278;` (`D_0046E9C8` a `$gp` byte; `__udivdi3`).
   - igProgramFile 0x6C: returns `D_0042B278`; its arguments come from igElfFile's override (`a2`, `a3`, `t0` used, `vfunc6C__9igElfFileFv`).
   - igStackMemoryPool 0x144: four arguments, tail call `func_0014F7D0(a1, a2, a3, _rawMemory, _stackPtr - (unsigned int)_rawMemory, t0)`.
   - igArenaMemoryPool 0x190: `D_00470B60->vfunc30(arg)`; type `D_00470B60` first (set lazily to `&D_00470CC8`).
2. igAliasMemoryPool 0xE4/0xEC (alch63's notes): signatures across igMemoryPool and the four pool headers.
3. igMemoryFile 0x70/0x74 are varargs `return -1;` stubs (they spill `a2..t3`): signature `(const char*, ...)`-like, a rename.
4. The rest of `ls2.py 0 140`: the `-` owner lines near known classes (`0x1262A0`.. constructors, `0x1596C0`.., `0x163A30`..), owner from the neighbouring methods; igEnumMetaField/igCompoundMetaField/igStringMetaField 0xD8 (bigger scanners, same `sscanf` + `%n` pattern).

## What worked
- 0xD8 scanners: `int count = 0; sscanf(string, FORMAT, value, &count); return count;`; narrowing fields declare `int count` before `int number`. `sscanf`/`strncasecmp` and the formats are declared in the unit (the project's libc headers lack them).
- `bool running = false; if (a && b) running = true; return running;` for the `daddu s0, zero` shape.
- A parent call that lands on igObject's slot: write `igObject::vfunc2C();` (igPsx2Semaphore 0x2C; listed for a ruling).

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies (vtable emission), `vfunc58/5C/60__8igFolderFv`, igObjectDirEntry 0x58/0x64, the primitive 0xDC.

## Avoid
- Never run gates while editing the unit (about 3 minutes). Compound shell commands with `cd` plus heredocs (the harness refuses them): write scripts with the Write tool.
