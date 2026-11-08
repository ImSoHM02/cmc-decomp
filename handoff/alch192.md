# alch192 hand-off (chain alch11v)

Read `docs/matching-log.md` "## alch192". Blocks in `build/alch192/` (`b1`-`b6.txt`); tools as triage1's
(`build/tools-shared/worker_tools/triage1/t1169.tsv`, `alch157/show.py` for a compact asm listing).

Done in `alchemy_1169E0`, exact and linked: igFolder 0x58/0x5C/0x60, `func_00160E30` (pool index via the new
igObject count-word union), igDirEntry/igExternalDirEntry/igRegistry 0x28, igDriverDatabase/igExternalDirEntry/
igObjectDirEntry/igThread 0x2C, igThread 0x28, igAliasMemoryPool 0xEC, igStackMemoryPool 0xB8,
igStandardQueue 0x6C, igContext 0x5C, igThreadManager 0x28.

Open named-plain targets in 1169E0, smallest first (from `t1169.tsv`, category `named-plain`):
1. `vfunc190__17igArenaMemoryPoolFv` (24 bytes): tail call `D_00470B60->slot 0x30`; type `D_00470B60` first.
2. `vfunc5C__17igCallStackTracerFv` (76): `D_00470908` (igArkCore) field 0x50 is an object whose slot 0x54
   returns a pointer (likely the igThreadManager, `vfunc54` = current thread); returns `obj && obj->vfunc54()`.
   Needs `_unknown44` in `igArkCore.h` split with a 0x50 field (evidence: also read by `func_00157810` and
   igCallStackTracer 0x64).
3. `vfuncB4__17igStackMemoryPoolFv` (80): sums the header words (`& 0x7FFFFFFF`) between two pointers.
4. igStandardQueue 0x2C/0x28, igPsx2IopRpcConnection 0x28/0x2C, `vfunc5C__16igCallStackTableFi`, then up.

Skip (placeholder signature first, for a signature lane): `vfunc54__12igMemoryPoolFv` (reads a2: calls the
hook `D_00470A90` or returns `a2 == 4`); `vfunc58__15igShaderFactoryFv` (twin of igFolder 0x58: returns an
empty `igRef<T>`, but its igIniShaderFactory override reads a1 and a2, so the slot takes arguments and the
mangled names change; type them from the override's callers and rename both in 1DDC30).

What worked: the plain spelling first try for most; a slot's return type from its override's asm
(hidden return pointer in a0); `if (x <= 0) return NULL; return y;` where the target branches `bgtz` over
`v0 = 0` (the ternary gave `blez`). igThread 0x28 keeps `unsigned short align = vfuncA0();` (target masks
with `andi 0xFFFF`): needs a ruling; the alternative is `unsigned short align` in `func_00160BE0`'s prototype.
No half-done work in the tree.
