# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch472)
Scripts: `build/alch472/` (alch471's set: `pick.py SRC DST NAME...`, `apall.py BLOCKS NAME...`,
`apg.py NAME BLOCKS`, `cands_range.py`; `t4.txt` holds alch464's drafts; `ap16b.py` shows how to
replace a guarded region by a bare body; `a13c.txt` is vfunc13C's latest draft). One try about
1 min under `nice -n 19`; diff in `build/try/alchemy_1169E0.chk`. Full build about 2.5 minutes.

Done in alch472 (matching-log "## alch472"), exact and bare, full build OK, 304 bytes
- igNamedPoolTable `vfuncBC` (132 B): a 24-pass loop that never steps `record` (game bug; the
  compiler keeps one store and the loop's branches). `func_0016B220` (172 B): last test written
  `if (strcasecmp(...) == 0) return true; return false;`.
- igNamedPoolTable 0xA8/0xBC/0xCC: `void()` confirmed, no symbol change.

Open targets, in order
1. igArenaMemoryPool `vfunc13C` (3 lines; row updated): the plain path's byte test always goes
   through the shared `block - 4`. Next: another struct view for the test, or a dump.
2. Rows (alch467): `func_00161CD0` (41), `func_00168570` (61; draft only described in its row).
3. igNamedPoolTable `vfuncD0` (guarded, its row).
4. `func_0015E780` (44 instructions): needs a type for the function list it walks
   (data +8, count +0xC).
Blocked or skipped
- igNamedPoolTable 0xA8 = `func_00155E00` (its `nop`s), 0xB0 = `func_00155FA0`, 0xC4 =
  `func_00156F10` (460 instructions), 0xCC = `func_00157810` (allocator-family size): all on the
  skip list; the brief's target 1 overlapped it.
- `func_0018AD20` (`_stack_size` symbol); `func_00160650`/`func_00160750` (rename45); the number
  metafields' vfuncDC family (igIntMetaField's row first).
- `func_00155E00`; igStandardQueue `vfunc70`/`vfunc78`; `func_00185920`/`func_00185940`;
  `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
  igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10, func_00170FC0.
What worked: plain C from the asm; a loop whose induction pointer is set but never stepped
when the target keeps a loop's branches with no counter; `if (...) return true; return false;`
where the target's false return has its own block. C89 order changes for colouring.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`.
