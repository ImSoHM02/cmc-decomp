# alch11 chain hand-off (alchemy_1169E0), last lane alch63

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 26 (see `docs/matching-log.md` "## alch63", "## alch57").

## Open targets, in order
Tools: copy files from `build/tools-shared/worker_tools/alch63/` once merged: `tr.sh BLOCKS.c` (puts `//== NAME` blocks over bare `INCLUDE_ASM`, compiles the objdiff base, prints EXACT per block; `tr.sh BLOCKS.c rep` replaces written bodies), `put.py`, `chk.py`, `targets.py 2000 > build/LANE/targets.txt` then `ls2.py MIN MAX` (re-path `build/alch63/` with `sed -i ... -- FILE`).
1. Same family, not started: igPsx2Thread 0xD8 (`if (!_isMaster) { _isDeferred = arg == 1; return D_0042B270; } return D_0042B278;`, needs a `Fv`->`Fi` rename in igThread and `symbol_addrs.txt`), 0x74 (`if (!_isMaster && vfunc78()) return vfuncA8(); return D_0042B278;`, needs 0xA8 as `igResult`), 0x60 (`void vfunc60(void* result)`: `if (!_isMaster) func_0018BAB0(this, result);`, rename `Fv`->`FPv`), 0x78, 0x5C, 0x28; `func_0018BAB0` itself (`thread->_result = result; func_0018BB50(D_00470B30, thread);`).
2. igPsx2Semaphore 0x60/0x68 (`if (_semaID != -1) return D_0042B278; _initCount/_maxCount = arg; return D_0042B270;`, take an `unsigned int` arg: rename `Fv`->`FUi`), 0x70 (`ReferSemaStatus` into a stack struct), 0x2C.
3. igAliasMemoryPool 0xE4 (same shape as its exact 0xE8: make igMemoryPool's 0xE4 `igResult` in every pool header first), 0xEC (passes `a1`/`a2` through; igArenaMemoryPool's 0xEC reads `*(void**)a2`, so the signature is `(?, void** block)`).
4. igArenaMemoryPool 0x190 (`D_00470B60->vfunc30(arg)`: type `D_00470B60` first; `func_00186C60`/`func_0018ACA0` set it lazily to `&D_00470CC8`), igStackMemoryPool 0x70/0x74/0x144, igProgramFile 0x6C (stores `D_0042B278` through `a0`, but igFile declares `int vfunc6C() = 0`: check igFile's other 0x6C bodies first).
5. alch57's list still holds: 0xDC primitive fields (blocked on igIntMetaField's row), 0x9C ref fields, igMemoryRefMetaField `vfuncA4`, igCompoundMetaField slots, `func_00160650`/`750`/`850`, `igContext::vfunc54`.
6. `ls2.py 0 60` and `ls2.py 61 140` lines with `-` owner: getters and setters near known classes (`0x1262A0`.. constructors, `0x1596C0`.., `0x163A30`..), owner from the neighbouring methods.

## What worked
- Kernel wrappers: threads `return Call(_threadID) < 0 ? D_0042B278 : D_0042B270;`, semaphores `return Call(_semaID) >= 0 ? D_0042B270 : D_0042B278;` (opposite polarities in the original).
- Return-type-only slot changes (`void` -> `igResult`/`void*`) keep mangled names, so no `symbol_addrs.txt` edit; script `build/alch63/hdr2.py`.
- `func_00160BA0(igObject*, unsigned int)` allocate and `func_00160D80(igObject*, void*)` free, declared `extern "C"` at the top of the unit.

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies (vtable emission), `vfunc58/5C/60__8igFolderFv` and igObjectDirEntry 0x58/0x64 (null `igRef` returns).

## Avoid
- Never run gates while editing the unit (about 3 minutes). Compound shell loops (the harness refuses them).
