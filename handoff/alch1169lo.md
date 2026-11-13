# alch1169lo chain hand-off (alchemy_1169E0; after alch435)
Scripts: `build/alch435/` (alch433's .py plus cands_range.py; ap1.py puts a try block in place of
its INCLUDE_ASM line, mk2-4.py are func_00136910's declaration variants). One try ~40 s;
run tries and builds under `nice -n 19`, `ninja -j2`.

Done in alch435 (matching-log "## alch435")
- `func_00136910` (meta-system shutdown, 1628 bytes) exact: one function-level `int i` for all
  loops, a second `int j` for the outer loop over the copied meta array, a function-level
  `meta` for the last loop, declarations in the target's register order (first declared =
  higher `$s`), `igStringRef()` for a null string argument (not `NULL`).
- `func_00168400` (image directory getter, 356 bytes) exact: `igTakeOver` temporary, then a
  pointer local re-read from the field before the `_name` store.
- igNamedPoolTable has a placeholder `vfunc100(int)`.

Open targets, in order
1. `func_00135FF0` (460, igArkCore teardown; the shutdown's sibling, use func_00136910's
   levers). Needs igResource slots 0x58 (sret, three args), 0x60, 0x78, 0x74, the pool tables
   `D_00470AB8`/`D_00470AB0` (count +4, data +0; slot 0x80 by sret with 0, slot 0x14C),
   `D_00470B38`. m2c draft in `m2c/alchemy/*/func_00135FF0.c`.
2. igMallocMemoryPool `vfuncD4` (444; check it is not in the allocator family first).
3. igMediaFile `vfunc54` row's next step (natural pointer source for the path).
4. alch431's list: igEventTracker `vfunc64` WARN, igArenaMemoryPool `vfuncE4` sentinel,
   igMallocMemoryPool `vfuncE4` swap, igArenaMemoryPool `vfunc184`.
5. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 80 300`: func_00158190 (276),
   func_00170FC0 (196), func_001575E0 (140), func_0015F2C0 (120), then the 80-96 ones
   (func_00159910, func_001602C0, igProgramFile vfunc58, func_00188D50, ...).
Skip: `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130);
func_00155FA0, func_00157810; every function with a hard-functions row.
Avoid: awk, `$(...)` in commands; use scripts.
