# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch455)
Scripts: `build/alch455/` (alch451's set; `apall.py BLOCKFILE NAME...` applies named `//==`
blocks, `apg.py NAME BLOCKFILE` guards the block after `//== NAME` to the END of the file: give
it a file whose last block is that one). try.sh takes several `//==` blocks per file: batch two or
three functions (about 1 minute per try under `nice -n 19`); the diff is in `build/try/*.chk`.
The full build took about 1.5 minutes without header changes. Below 0x150000: alch1169lower.

Done in alch455 (matching-log "## alch455"), exact and bare, full build OK
- `func_00183590` (232 B), `func_001855F0` (236), igStandardQueue `vfunc64` (276),
  igPsx2File `vfunc64` (280) and `vfunc6C` (264). All first tries written straight from the asm.
- Guarded with rows: `func_00152580` (11 lines, second loop colouring), igStackMemoryPool
  `vfuncC0` (9 lines, a2/a3 colouring; static inline helper with vfuncC4's body).

Open targets, in order
1. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 40 80`, largest first, skipping
   rows: `func_0015E3E0` (76), igRefMetaField `vfuncE4` (76), then the 72s (`func_00153DC0`,
   `func_00154800`, `func_00155E00`, `func_0015EF40`, igObjectRef(Array)MetaField `vfunc88`/`vfunc90`,
   `func_001712D0`, `func_00174180`, igArenaMemoryPool `vfunc08`).
2. Rows: `func_00152580`, igStackMemoryPool `vfuncC0` (next steps in their rows),
   `func_00186160`, `func_00158190`, igMediaFile `vfunc54`, igPsx2Thread vfuncA8/AC.
Skip: igStandardQueue `vfunc70`/`vfunc78` (take an unsigned int and return igResult, but their
symbols are `...Fv`: need a signature change by the orchestrator, proposed-names.md);
`func_00185920`/`func_00185940` (unnamed class at D_0045E850); `__dt__23igDriverDatabaseSectionFv`;
allocator family (func_00177EE0, func_00177130, igMallocMemoryPool `vfuncD4`); func_00155FA0,
func_00157810, func_00156F10, func_00170FC0.
What works: plain C from the asm first try for small virtuals with sret igResult returns
(`if (_lock->vfunc7C(wait) != D_0042B270) return D_0042B278;`); a byte-count local used as both
a size and an offset; separate `if`s (not `||`) where each test has its own `b` to the exit.
Prototypes for SDK calls declared later in the file (`fioRead`, `fioWrite`) go above the function.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
