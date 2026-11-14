# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch471)
Scripts: `build/alch471/` (alch467's set: `pick.py SRC DST NAME...`, `apall.py BLOCKS NAME...`,
`apg.py NAME BLOCKS`, `cands_range.py`; `t4.txt` holds alch464's drafts). One block per function
per try, several functions per try (about 1-2 min under `nice -n 19`); diff in
`build/try/alchemy_1169E0.chk`. Full build about 2.5 minutes.

Done in alch471 (matching-log "## alch471"), exact and bare, full build OK, 784 bytes
- `func_0015BD50`, igStringTable `vfunc58`, `func_00188C40`.

Open targets, in order
1. `func_0016B220` (guarded, 2 lines; row: alch471's three spellings were worse, keep `== 0`).
2. igArenaMemoryPool `vfunc13C` (3 lines; row: the plain path's `block - 4` is CSE'd and moved
   into the marker branch's delay slot whatever the spelling; next: a dump or a local copy).
3. Rows (alch467): `func_00161CD0` (41), `func_00168570` (61; draft only described in its row).
4. `func_0015E780` (44 instructions): needs a type for the function list it walks
   (data +8, count +0xC).
The 30-80 band otherwise holds only blocked functions (cands_range: 11 functions, 1,952 bytes).
Blocked
- `func_0018AD20`: needs a symbol for 0x30000 (row, draft in matching-log `## alch469`).
- `func_00153EF0`/`func_00153F90`: igNamedPoolTable's constructor and destructor, rename first.
- `func_00160650`/`func_00160750`: igObject slot 0x18/0x1C mangled-name change (rename45).
- The vfuncDC family of the number metafields (igShort/UnsignedChar/UnsignedInt/UnsignedLong/
  UnsignedShort/VirtualCFunc `vfuncDC`): igIntMetaField's row first.
Skip: `func_00155E00`; igStandardQueue `vfunc70`/`vfunc78`; `func_00185920`/`func_00185940`;
`__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10, func_00170FC0.
What worked: C89 order changes for colouring (`int i; bool found; int count;` with the test
stored in a named bool; a fully reversed `path, tries, result`); `x > 0xFB` where the target
compares into `$at`; `for (;;)` with `break` to the one final `return true` when the target's
early-true paths share one block at the end.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`.
