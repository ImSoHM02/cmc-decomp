# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch462)
Scripts: `build/alch462/` (alch458's set; `apall.py BLOCKFILE NAME...` applies named `//==`
blocks, `apg.py NAME BLOCKFILE` guards one). Batch two to four functions per try (about
1-2 minutes under `nice -n 19`); the diff is in `build/try/alchemy_1169E0.chk` (left column is
the try, right the target). The full build took about 2.5 minutes after a header change.
Below 0x150000: alch1169lower.

Done in alch462 (matching-log "## alch462"), exact and bare, full build OK, 2,468 bytes
- igObjectRefArrayMetaField `vfunc88`/`vfunc90`, `func_001712D0`, igArenaMemoryPool `vfunc08`,
  `func_00154110`, `func_00154480`, `func_001545E0`, `func_001546F0`, `func_00174180`.
- igNamedPoolTable `vfunc84` now declared `igResult vfunc84(igMemoryPoolContextInfo*, int)`;
  igArenaState 0x30 is the new field `_chunk30`.

Open targets, in order
1. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 30 80 --root WT`, largest first:
   the 68s `vfuncA0__25igMemoryRefArrayMetaField...`, `func_0015BD50`, igStringTable
   `vfunc58`, igArenaMemoryPool `vfunc13C`, `func_00188C40`, `func_001895B0`; then the 64s
   (`func_001567F0`, `func_001592A0`, igMemoryRefMetaField `vfunc9C`, `func_0015D750`,
   `func_00160650`/`00160750`/`00160930`, `func_00161CD0`, `func_00168570`/`00168D40`/`00169000`).
2. Rows: `func_0015E3E0`, `func_00152580`, igStackMemoryPool `vfuncC0`, `func_00186160`.
Skip: `func_00155E00` (D_00470AE0 has no interrupt/thread writer: only the plain push/pop
func_001593A0/00159400/00159480, so no `volatile`; its extra `nop`s after the loads are
unexplained; orchestrator to rule); igStandardQueue `vfunc70`/`vfunc78`; `func_00185920`/
`func_00185940`; `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0,
func_00177130, igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10,
func_00170FC0.
What works: plain C from the asm, often exact first try. C89 declarations at the top when s- or
t-registers swap (`igMemoryPool* pool; int i;` for func_00154110; `int i;` before a pointer
for func_00174180). A pointer stepped with `p++` at a loop's end where the target adds a
stride in the delay slot (an indexed address keeps the multiply). Check field offsets in the
diff against the header: a wrong field (0x2C vs 0x30) shows only as one offset.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; a try over 120 s goes to the
background (wait for its notification, don't start another).
