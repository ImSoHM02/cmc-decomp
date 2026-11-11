# alch252 chain hand-off (after alch353; unit alchemy_1169E0 from 0x160000 up)
Scripts: `build/alch353/` (apply.py, guard.py, addlog.py with R set; combine.py OUT IN...;
appendto.py DOC FILE; insrow.py ROWFILE). Set `R` with Edit when you copy them. One try of this
unit takes ~60-90 s, about 3 minutes when a block is exact (try.sh then builds the full object).
Never run git (add/commit) while a try.sh is running (the blocks are in the source then).

Done in alch353 (see matching-log "## alch353")
- func_001646F0 exact (632 bytes): `key->getString()` at each use, `unsigned int` loop,
  `igRef` locals inside the loop with `continue`.
- func_00163C10 guarded at 12 (s3/s4 swap of two CSE temporaries); igObjectList::removeAt added.
- func_00164420 guarded at 122: `setLocation()` gives the right object base register; the
  prefix sum is evaluated too early. Prefix lengths written as explicit externs (ruling asked).
- func_00168720 guarded: exact in the objdiff base, 140 diffs in the full build (pool sets put
  `&file->_pool` in s3).
- func_00188EF0 exact (580 bytes): `first->setPrefix(...)`, a new inline igPsx2File setter.
  Lever: a field set through an inline member of the object's class keeps the object as the
  base register; a direct `obj->field = x` (igStringRef/igRef operator=) puts `&obj->field` there.
- func_00169890: `void* found` gave the same 22.

Open targets, in order
1. func_00168720 (row, block `build/alch353/f1.txt`): igIGBFile pool setters (the 188EF0 lever).
2. func_00169890 (row): the `igDynamicCast<T>` lever.
3. cands_range.py from 0x160000: func_00160060 (spilled locals), func_001865A0 (hard),
   vfunc168__17igArenaMemoryPoolFv (needs 20 field names), vfunc1A0__17igArenaMemoryPoolFv,
   igElfFile vfunc70/58/64, func_00188930, func_00170FC0 (arena chunk bitfields: hard).

Skip: as alch350's list (git show 7ae8e51b:handoff/alch252.md), plus the alch353 rows above
unless a row's next step is cheap.
Read: matching-log "## alch353"; hard-functions rows func_00163C10, func_00164420, func_00168720.
