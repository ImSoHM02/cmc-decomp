# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch458)
Scripts: `build/alch458/` (alch451's set; `apall.py BLOCKFILE NAME...` applies named `//==`
blocks, `apg.py NAME BLOCKFILE` guards one). try.sh takes several `//==` blocks per file: batch
two functions per try (about 1-2 minutes under `nice -n 19`); the diff is in `build/try/*.chk`.
The full build took about 3.5 minutes (the harness moves it to the background after 180 s).
Below 0x150000: alch1169lower.

Done in alch458 (matching-log "## alch458"), exact and bare, full build OK
- igRefMetaField `vfuncE4` (292 B), `func_00153DC0` (276), `func_00154800` (288),
  `func_0015EF40` (276), igObjectRefMetaField `vfunc88` (288) and `vfunc90` (236).
- Guarded with a row: `func_0015E3E0` (41 lines: first search's count register and frame-slot
  order; next step in its row).

Open targets, in order
1. The rest of the 72s: igObjectRefArrayMetaField `vfunc88`/`vfunc90` (twins of the
   igObjectRefMetaField pair just matched: start from those bodies, element loop around them),
   `func_001712D0`, `func_00174180`, igArenaMemoryPool `vfunc08`.
2. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 30 80 --root WT`, largest first.
3. Rows: `func_0015E3E0`, `func_00152580`, igStackMemoryPool `vfuncC0`, `func_00186160`.
Skip: `func_00155E00` (reads of D_00470AE0 with odd `nop`s after `slti`/`lw`: looks volatile,
check before trying); igStandardQueue `vfunc70`/`vfunc78` (signature change needed);
`func_00185920`/`func_00185940` (unnamed class at D_0045E850); `__dt__23igDriverDatabaseSectionFv`;
allocator family (func_00177EE0, func_00177130, igMallocMemoryPool `vfuncD4`); func_00155FA0,
func_00157810, func_00156F10, func_00170FC0.
What works: plain C from the asm; when only s-registers differ, a copy of a parameter into a
local declared after the first local (`void** values = (void**)value;`) or one loop's counter
declared at the top (`int i;`) while the other loop's stays block-scoped. A twin's body plus the
extra calls (func_0015EF40 from func_0015F060) with any missing store the diff shows
(`object->_refCount = 0;`). SDK/unit prototypes declared later in the file go above the function.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
