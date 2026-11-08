# alch11 chain hand-off (alchemy_1169E0), last lane alch76

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3, alch63 30, alch64 20, alch68 23, alch72 26, alch76 17 (see `docs/matching-log.md` "## alch76", "## alch72").

## Tools
`build/tools-shared/worker_tools/alch76/` once merged (alch72's set plus): `short.py LS.txt FROM TO` (ls2 output sorted by body length, named and template rows dropped), `callers.py ADDR...` (who calls or references a function, from `asm/`), `back.py NAME...` (puts written `extern "C"` bodies back to INCLUDE_ASM). Run `targets.py 2000 > build/LANE/targets.txt` before `ls2.py`. Re-path with `sed -i 's#build/alch76/#build/LANE/#g' -- FILES`.

## State
The owner-known pool is nearly empty: `ls2.py 0 400` has 7 rows with an owner (igCallStackTracer 0x5C, igMemoryFile 0x54/0x5C/0x70/0x74/0x7C/0x90). The rest are module functions: find the owner from the callers (`callers.py`) and the fields the body reads, then write them with the class as a typed first parameter.

## Open targets, in order
1. `func_0013B940` (igDirectory info by index, bounds checked): two spellings missed (see the log); next try a result variable.
2. More owner-as-first-parameter helpers found by alch76 but not written: `func_0014BC00` (igIGBFile bytes 0x30/0x31, needs fields), `func_00163A30`/`func_00163A40`, `func_001670A0`/`func_00167080`, `func_0015BEE0` (list count/element helpers, owners from callers `func_00163C10`, `func_002196D0`, `func_00135790`, igIniShaderFactory 0x64, `func_001712D0`), `func_00160B60`, `func_0015C740`/`func_0015C7D0`/`func_0015C810` (igMetaField alignment helpers?), `func_00159600`/`640`/`680` (via `func_001595F0`).
3. `D_00470B60`: a pointer to the static object at `0x470CC8` (vtable `0x45E430`, ~36 slots, base vtable `0x45E850`, ctor `0x18AC00`, dtor `0x18AC40`; slots 0x0C shutdown, 0x10 alloc(size), 0x30). Needs a class declared from its vtable (the slots `func_00185990`..`func_00186A50` are its bodies). Then `func_00186C60`/`func_00186C90`, igArenaMemoryPool 0x190, `func_001505C0`/`func_00150630`.
4. `D_00470A80` (built in `__sinit`, dtor `0x18D540`): `func_0014DF40` (`func_00161B00(D_00470A80, arg)`, `func_00161B00` is igObjectList append, declared in the unit).
5. igCallStackTable 0x5C/0x58/0x60/0x64/0x68, `func_00137770`; igAliasMemoryPool 0xE4/0xEC; igMemoryFile 0x70/0x74 (varargs `return -1;`: changing the signature means igFile, igMediaFile and igPsx2File's 0x70/0x74 too).
6. Owner hunts as before: `0x1342A0`..`0x134310`, `0x135F90`, `0x136F70`..`0x136FD0`, `0x137230`..`0x1372D0`, `0x13FDF0`/`0x13FE00`, `0x145200`..`0x145300` (a struct with a 2-bit-per-entry word at 0x4C and 16 words at 0x50, used by igEventTracker 0x60/0x64/0x90), `0x15CA30`..`0x15D010`, `0x16E130`/`0x16E2D0`.

## What worked
- `igRef<T>` fields read straight through `->` (`info->_memoryPoolInfos->_count`, `((T**)list->_data)[i]`).
- `igResult` returns from module functions: `extern "C" igResult f(T* owner)` puts the result pointer in a0 and the owner in a1, as the target.
- `if (!s) s = D; return s;` for "value or default" (a direct `return D;` adds a branch).

## Leave
- `0x1262A0`..`0x126310`, template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies, `vfunc58/5C/60__8igFolderFv`, igObjectDirEntry 0x58/0x64, the primitive 0xDC.

## Avoid
- Never run gates while editing the unit (about 3 minutes). Compound commands with `cd` plus heredocs are refused: write scripts with the Write tool.
