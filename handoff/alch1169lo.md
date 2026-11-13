# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch453)
Scripts: `build/alch453/` (alch451's set; `apall.py BLOCKFILE NAME...` applies named `//==`
blocks, `apg.py NAME BLOCKFILE` puts a one-block file in guarded). try.sh takes several `//==`
blocks per file: batch two or three functions (about 1 minute each try under `nice -n 19`; add
`-v`, then grep `EXACT\|diff (\|!!`). The full build took about 1 minute without header changes.
The lower half (below 0x150000) is the alch1169lower chain's.

Done in alch453 (matching-log "## alch453"), exact and bare, full build OK
- `func_00185ED0` (igOsServices memory summary, 244 bytes), igMallocMemoryPool `vfunc140` (148).
- Guarded: `func_00186160` (11 lines, colouring only; row).
- Ruling alch449's test (class-inline `vfunc160`): not adopted; the inline copies are emitted
  weak and 88 bytes. `UnkArenaCanShare`/`UnkMallocCanShare` stay; the ruling can be closed.

Open targets, in order
1. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 40 80`, largest first. Close ones:
   `func_001855F0` (60), igStandardQueue `vfunc70` (64, calls func_001855F0 and vfunc74/7C on
   two members), igStackMemoryPool `vfuncC0` (40), `func_00183590` (60).
   vfuncC0 is `_isActive` then vfuncC4's body on `_elementSize`, testing it for 0 twice (an
   inlined vfuncC4: try `igStackMemoryPool::vfuncC4(_elementSize)` with vfuncC4 inline, or a
   static inline helper shared with vfuncC4; either may need a ruling).
2. `func_00186160`'s row (declaration orders), `func_00158190`, igMediaFile `vfunc54`,
   igPsx2Thread vfuncA8/AC (rows).
Skip: `func_00185920`/`func_00185940` (ctor/dtor of an unnamed class with vtable D_0045E850:
needs the class named first); `__dt__23igDriverDatabaseSectionFv`; allocator family
(func_00177EE0, func_00177130, igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810,
func_00156F10, func_00170FC0; every function with a hard-functions row unless named above.
What works: a matched twin's shape (malloc vfunc140 from malloc vfuncF4's ternary); a loop's
init written before an early `if (...) return` so the compiler threads the jump; `break` to
reach a shared `return 0` after the loop. Colouring is not positional: change one declaration
at a time.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
