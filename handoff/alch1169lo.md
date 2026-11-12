# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch403)
Scripts: `build/alch403/` (apply.py, guard.py, addrow.py, addlog.py with R set; opdiff.py CHK
prints only the differing runs of `build/try/alchemy_1169E0.chk`; tagscan.py lists unguarded
bodies with an `igTakeReference()` tag and an igResult call; mk1-3.py derive one block from the
previous). One try takes ~40-60 s. A block whose first `X::Y(` line is not the target is
scored under that name: define inline members in the source, outside the block.

Done in alch403 (matching-log "## alch403")
- func_0014F7D0 (stack pool hex dump, 3568 bytes) exact, bare. Levers: a function-local macro for
  the eight per-width loops; the mask per width before the loop; the `memory` parameter walked
  in place (cast at each use); case 3 `*(unsigned int*)memory & 0xFFFFFFull`; the open as
  `if (!(file = igFile::instantiateFromPool(NULL))->vfunc5C(fileName, "w")) return;`
  (on its own line the argument comes from s0 instead of v0).
- func_00135790: no try; tagscan found no matched exemplar with both a tag byte and a discarded
  igResult (only func_00203220 and the guarded igPsx2VisualContext vfunc208). Row unchanged.
- func_00177EE0, func_00177130: arena chunk coalescing/free: allocator family, skip.

Open targets, in order (cands_range 500-1200 outside the allocator family)
1. igEventTracker `vfunc64` (0x141490, 728 instr, no m2c draft): decodes the record at an
   offset in `_eventRecords` into an igEventRecord: ~20 varint reads (write them as vfunc68/
   vfunc6C's loop), 9 calls to `func_0016C770` (string-table lookups), `func_00145170`..
   `func_00145300`, 6 slot calls. Start from vfunc6C (matched, same unit) as the step template.
2. func_00148F10 (740 instr, igIGBFile vertex-data builder, very branchy; m2c in
   alchemy_146B20/): igRef fields set from func_0012BBE0/func_0012C930/func_0012CB50 with
   counted copies, a `_unknown60 < 4` split (3 or 6 floats), then a loop over 0x7C records.
3. igEventTracker `vfunc60` (1096) and `vfunc90` (1176): the encoder and formatter twins of 1.
4. func_00135790's slot order still needs a matched exemplar (see its row).
Skip: alch403's brief skip list; allocator family (igMallocMemoryPool/igArenaMemoryPool
vfuncE4, vfunc184, func_00177EE0, func_00177130); func_00155FA0, func_00157810 (unknown
0x90-byte records / skip list).
