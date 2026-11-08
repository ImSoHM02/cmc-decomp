# alch11 chain hand-off (alchemy_1169E0), last lane alch68

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23 (see `docs/matching-log.md` "## alch68", "## alch64").

## Open targets, in order
Tools: copy from `build/tools-shared/worker_tools/alch68/` once merged: `tr.sh BLOCKS.c` (puts `//== NAME` blocks over bare `INCLUDE_ASM`, compiles the objdiff base, prints EXACT per block; `tr.sh BLOCKS.c rep` replaces written bodies), `put.py`, `chk.py`, `rep.py`, `targets.py 2000 > build/LANE/targets.txt`, `ls2.py MIN MAX` (re-path `build/alch68/` with `sed -i ... -- FILE`), `s68.py`/`s68b.py` (model slot renames: asserted header, `symbol_addrs.txt` and `INCLUDE_ASM` replaces, then `configure.py --split`), `genenum.py` (enum getters).
Note: `ls2.py` crashes on a written function's missing `.s` (func_00118D20 after this lane's split): make it skip missing files first.
1. igCallStackTable, the rest: 0x5C (signature set, `unsigned int* (int index)`; the original's `slt at`/`beqz` shape means the range test is one `if` whose false arm falls into `return NULL`; try `unsigned int* stack = NULL; if (index >= 0) { if (index < count) {...} }`), 0x58 (`igResult (int)`: `func_00137770` calls it with 0), 0x60/0x64/0x68 (0x64 calls 0x68(a1), compares with -1, else 0x60(a1)), `func_00137770` once 0x58 has its signature.
2. igArenaMemoryPool 0x190: `D_00470B60->vfunc30(arg)`; type `D_00470B60` first (set lazily to `&D_00470CC8`).
3. igAliasMemoryPool 0xE4/0xEC (alch63's notes): signatures across igMemoryPool and the four pool headers (0x144 is now `(unsigned int, int, int, const char*)`).
4. igMemoryFile 0x70/0x74: varargs `return -1;` stubs (they spill `a2..t3`), a rename.
5. The rest of `ls2.py 0 140`: the `-` owner lines near known classes: `0x1262A0`..`0x126310` (`sw zero,0(a0); return a0` constructors), `0x1342A0`..`0x134310` (calls through the object at 0xC), `0x135570/0x135580` (0x394/0x398 of the object at `D_00470908`), `0x135F90`, `0x136F70`..`0x136FD0`, `0x137230`..`0x1372D0` (`strncpy` 0x7F into 0x20C/0x28C/0x30C), `0x138980`; owner from the neighbouring methods.
6. igEnumMetaField/igCompoundMetaField/igStringMetaField 0xD8 (bigger scanners, same `sscanf` + `%n` pattern).

## What worked
- Lazy enum getters: `if (!S) S = func_0015BF90(name, names, values, count); return S;` with `extern "C"` data from the asm (all 16 exact).
- Field load order follows source order: load into a local first (`int capacity = table->_capacity;`) when the target loads it before the list.
- Pointer walks: `for (...; data++, i++)` for the increment order the original shows.
- 0xD8 scanners: `int count = 0; sscanf(string, FORMAT, value, &count); return count;`.

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies (vtable emission), `vfunc58/5C/60__8igFolderFv`, igObjectDirEntry 0x58/0x64, the primitive 0xDC, `vfunc54__9igContextFi` (a bare `jr ra` in a `bool` slot: needs a ruling).

## Avoid
- Never run gates while editing the unit (about 3 minutes). Compound shell commands with `cd` plus heredocs, and `sed` with computed line numbers (the harness refuses them): write scripts with the Write tool.
