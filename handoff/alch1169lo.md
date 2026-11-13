# alch1169lo chain hand-off (alchemy_1169E0; after alch436)
Scripts: `build/alch436/` (alch435's .py; ap1.py puts a //== block in place of its INCLUDE_ASM
line; addlog436.py appends a text file to the matching log). One try ~40 s; run tries and
builds under `nice -n 19`, `ninja -j2`. Write log text to a file and append it with a script:
a `printf` with a long argument followed by `git` was refused by the harness.

Done in alch436 (matching-log "## alch436")
- `func_00135FF0` (igArkCore teardown, 1840 bytes) exact: igResource's inline pool setters
  (`setTemporaryMemoryPool(NULL)`, not an igRef assignment: the target keeps the resource as
  the base), `i = count; while (--i >= 0)` for the 0x28 function list, the 0x394/0x398
  strings emptied as `*(igStringRef*)&core->_unknown394 = (const char*)NULL;` (awaiting a
  ruling), igArkCore `_unknown58`/`_unknown60` now `igMemoryPool*`.
- `func_00159910` (368 bytes) and `func_001602C0` (364 bytes) exact: C89 declarations in the
  target's register order (first declared = higher `$s`).
- `func_0016B740` is declared only inside `func_00135790`'s guard: the teardown declares it.

Open targets, in order
1. igProgramFile `vfunc58`, `func_00188D50`, then the rest of
   `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 80 300` (largest first:
   func_00158190 276, func_00170FC0 196, func_001575E0 140, func_0015F2C0 120).
2. igMediaFile `vfunc54` row's next step (natural pointer source for the path).
3. alch431's list: igEventTracker `vfunc64` WARN, igArenaMemoryPool `vfuncE4` sentinel,
   igMallocMemoryPool `vfuncE4` swap, igArenaMemoryPool `vfunc184`.
Skip: `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
and igMallocMemoryPool `vfuncD4`: the malloc pool's realloc with block-header bitfields);
func_00155FA0, func_00157810; every function with a hard-functions row.
Avoid: awk, `$(...)` in commands; use scripts.
