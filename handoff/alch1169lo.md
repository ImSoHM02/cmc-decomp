# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch433)
Scripts: `build/alch433/` (alch431's .py plus fam.py; R set in guard.py, docs54.py, eng54.py).
One try ~40 s. equiv_check reads the objdiff base object: rebuild it first with
`ninja -j4 build/objdiff/src/alchemy/alchemy_1169E0.c.o`, then
`build/tools-shared/venv/Scripts/python.exe tools/equiv_check.py --unit ... --function ...`.

Done in alch433 (matching-log "## alch433")
- igMediaFile `vfunc54` (0x14DFC0) guarded, 155 diffs, equiv NOTE. Only miss: the inline
  `igStringRef(const char*)` null test on the path array is folded in ours, kept in the target
  (row lists five spellings tried). Block in `build/alch433/m54.txt` (variants m54b-f).

Open targets, in order (cands_range 100-400 and 400-700, after the skip lists)
1. `func_00136910` (408 instructions, not started, no row).
2. `func_00135FF0` (460), igMallocMemoryPool `vfuncD4` (444, realloc-like; check it is not
   in the allocator family first).
3. igMediaFile `vfunc54` row's next step: a path pointer that reaches the call through an
   opaque value (the placement new's result is not folded), used only at the call.
4. alch431's list: igEventTracker `vfunc64` WARN, igArenaMemoryPool `vfuncE4` sentinel,
   igMallocMemoryPool `vfuncE4` swap, igArenaMemoryPool `vfunc184`.
Skip: `__dt__23igDriverDatabaseSectionFv` (igDriverDatabaseEntry family); the alch433 brief's
skip list; allocator family (func_00177EE0, func_00177130); func_00155FA0, func_00157810.
Avoid: awk, printf with backticks, `$(...)` in commands; use scripts.
