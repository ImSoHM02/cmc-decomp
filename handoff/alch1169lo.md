# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch464)
Scripts: `build/alch464/` (alch458's set; `apall.py BLOCKFILE NAME...` applies named `//==`
blocks, `apg.py NAME BLOCKFILE` guards one; `splice.py BLOCKFILE START END NEWFILE` swaps a
line range of a block file). Batch four to six functions per try (about 1-2 minutes under
`nice -n 19`); the diff is in `build/try/alchemy_1169E0.chk` (left column the try, right the
target). The full build took about 2.5 minutes. Below 0x150000: alch1169lower.
Don't apply a block before it scores EXACT: apall.py removes the INCLUDE_ASM and the next try
can't replace it (git checkout the file and re-apply the exact ones).

Done in alch464 (matching-log "## alch464"), exact and bare, full build OK, 532 bytes
- igMemoryRefArrayMetaField `vfuncA0` (272), `func_001895B0` (igPsx2Media's SIF command
  handler, 260; unit-local `UnkPsx2MediaPacket`/`CopyPacket`/`DonePacket`).
- `func_00188C40` prototype now `(const char* name, int kind, int argLength, const char* args)`.

Open targets, in order
1. Near misses with full bodies in their `docs/hard-functions.md` rows (alch464): igArenaMemoryPool
   `vfunc13C` (3 diff lines, one delay slot), `func_0015BD50` (5, colouring), igStringTable
   `vfunc58` (24, one shared `return true` block), `func_00188C40` (27, s-registers only).
2. The 64s: `func_001567F0`, `func_001592A0`, igMemoryRefMetaField `vfunc9C`, `func_0015D750`,
   `func_00160650`/`00160750`/`00160930`, `func_00161CD0`, `func_00168570`/`00168D40`/`00169000`;
   then `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 30 80 --root WT`, largest first.
3. igArenaMemoryPool `vfuncF0` (392 instructions; start from `initSystem`).
4. Older rows: `func_0015E3E0`, `func_00152580`, igStackMemoryPool `vfuncC0`, `func_00186160`.
Skip: `func_00155E00` (open `nop` question); igStandardQueue `vfunc70`/`vfunc78`;
`func_00185920`/`func_00185940`; `__dt__23igDriverDatabaseSectionFv`; allocator family
(func_00177EE0, func_00177130, igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810,
func_00156F10, func_00170FC0.
What works: plain C from the asm; a typed local per `switch` case where one shared pointer
kept the argument in a1; locals for a value the target loads in a delay slot ahead of a test
(`callback`, then `thread`); `block = (char*)block - offset;` (reuse) plus a ternary for the
chunk header where the target reads the header byte before computing `block - 4`.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`.
