# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch469)
Scripts: `build/alch469/` (alch467's set: `pick.py SRC DST NAME...`, `apall.py BLOCKS NAME...`,
`apg.py NAME BLOCKS`, `cands_range.py`). `apg.py` copies everything after its marker: give it a
file with one block (alch469 got a duplicated function from a two-block file). Batch four to six
functions per try (about 1-2 min under `nice -n 19`); diff in `build/try/alchemy_1169E0.chk`.
Full build about 1.5 minutes.

Done in alch469 (matching-log "## alch469"), exact and bare, full build OK, 1,872 bytes
- `func_00152400`, `func_00155950`, `func_00164AE0`, `func_0015D390`, `func_00160E40`,
  `func_00151B50`, igElfFile `vfunc78`, igPsx2Thread `vfunc58`, igMemoryRefMetaField `vfuncA0`.
- Guarded: `func_0016B220` (2 lines, row).

Open targets, in order
1. `func_0016B220` (row: one delay slot on the second early return).
2. alch464's near misses from `t4.txt` (copied in `build/alch469/`): igArenaMemoryPool `vfunc13C`
   (3 lines), `func_0015BD50` (5), igStringTable `vfunc58` (24), `func_00188C40` (27).
3. Rows (alch467): `func_00168570`, `func_00161CD0`.
4. `func_0015E780` (44 instructions): calls an sret function, walks a list of function pointers
   (data +8, count +0xC) and calls each; needs a type for that list (an `Unk` struct or a found class).
Blocked
- `func_0018AD20`: needs a symbol for 0x30000 (the target loads it with `lui`/`addiu %lo`;
  `config/ignored_addrs.txt` makes it a literal). Draft in matching-log `## alch469`, row.
- `func_00153EF0`/`func_00153F90`: igNamedPoolTable's constructor and destructor under func_
  names (proposed-names.md), wait for the rename.
- `func_00160650`/`func_00160750`: igObject slot 0x18/0x1C mangled-name change (rename45).
- The vfuncDC family of the number metafields (igShort/UnsignedChar/... `vfuncDC`): same shape as
  igIntMetaField's, which has a row (inlined igStringRef constructor null test); skip until it is solved.
Skip: `func_00155E00`; igStandardQueue `vfunc70`/`vfunc78`; `func_00185920`/`func_00185940`;
`__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10, func_00170FC0.
What worked: plain C from the asm on the first try for most; a matched twin (`func_0015D2C0` for
the by-value igObjectRef pair); an `extern "C"` body with the table pointer for a vtable slot
named func_; `x += y * 2;` before the call where the target sums into the s-register;
the declaration order `length, buffer` and a computation moved after the test for colouring.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`.
