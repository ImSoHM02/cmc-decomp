# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch233 (from `68823c1`). See matching-log "## alch233".
## Done this lane
- igEventRecord constructors from C, renamed: 0x144FC0 `__ct__13igEventRecordFiPviiiPCciiii`
  (type, block, size, alignment, 0x2C, name, 0x34, 0x38, 0x40, 0x44) and 0x145070
  `__ct__13igEventRecordFiiiiPCciiii` (marker id, 0x18, 0x1C, 0x2C, name, 0x34, 0x38, 0x40, 0x44; type 13).
  Exact and in the source unguarded. New record fields `_memory`, `_x10`, `_x18`, `_x1C`, `_x2C`, `_x34`, `_x38`.
- igStackMemoryPool 0xEC exact first try and unguarded (same shape as its 0xF4).
## Open targets (in order)
- igArenaMemoryPool 0xEC: 16 diffs, hard-functions row (block `build/alch233/s1.txt`, second block).
- Register work: igEventTracker 0x74, igLocationTable 0x64, igMemoryDictionary 0x70/0x78 (rows).
- The memory pools' event slots 0xFC-0x134 (callers of 0x144FC0, still placeholders `vfuncXX__12igMemoryPoolFv`)
  can now be typed: they build an igEventRecord on the stack and pass it to their own slot 0xF8.
## Avoid
- An `unsigned short` constructor parameter: MWCC re-extends it in the callee (`andi`, 24 diffs). The caller's
  `andi 0xFFFF` comes from the `unsigned short` value (vfunc90), not the parameter type.
- Two reads of one field that MWCC should keep apart: a pointer local `igEventRecord* r = &record` stays in a
  register (worse); an accessor works, a field read twice does not.
- `continue` ifs with `t == 8 || t == 2 || t == 7` on a register local turn into a 7..8 range test.
- `char saved = *end;` in one line swaps registers in 0x9C-like loops: declare `char saved;` first.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE` restores the source on exit; `--keep` puts exact blocks
  back guarded. After a symbol rename run a full `ninja -j1` (resplit, about 5 minutes).
- To score functions already in the source: `python tools/lane/try.py score alchemy/alchemy_1169E0 BLOCKS -v`
  with a blocks file of bare `//== NAME` lines (after building `build/objdiff/src/alchemy/alchemy_1169E0.c.o`).
- Rename helper pattern: `build/alch233/ren1.py`, `ren2.py` (gitignored; copy them).
- CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
## Rows to read
- `docs/hard-functions.md`: igArenaMemoryPool 0xEC row, igEventTracker 0x74 row.
