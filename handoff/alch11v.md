# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch181 (from `f593180`). 1 exact (igLocationTable vfunc60).
## Done this lane
- LocationTable 0x60: `build/alch181/l6.txt`. Levers: the dump's colouring order (later-declared locals
  are coloured first: `found` before `table` fixed found/table), `int i = 0;` in the declaration (li/move
  order), and the record through a block-local pointer `location` (compare order `bne v1,s0`).
- Dump: `bash build/alch181/t.sh UNIT MANGLED BODY` (body without the `//==` line) finds the function by
  short name and fails when it repeats; list with `mwdump_read.py DIR --function 0` and read the index by
  hand (LocationTable 0x60 is 1124, SymbolTable 0x60 is 1420 now).
## Half done
- igSymbolTable 0x60: `build/alch181/s8.txt` 18 diffs (backward scan reuses `index = start - 1;`; slot,
  count, entry, the exit and the instruction count right). Left: probe i t1/t0, table t0/a3, end a3/t1,
  and the second scan's symbol temporaries. `end` declared at the top changes nothing (its webs get new
  numbers after all declared locals: `d_s8b`). Next: an inline range test shared by both loops, or the
  second scan reading the fields into its own locals. Three attempts this lane (s7, s8/s9, s10).
## Avoid / open
- igAliasMemoryPool 0x140 (35): `_poolIndex` kept in `s1` across slot 0x164; check 0x164 first.
- igMallocMemoryPool 0x13C/0x140: its header IS a bitfield (`lbu 3; dsll32 24; dsrl32 31` for
  bit 31, a 19-bit size at bits 5-23 by `dsll32 8; dsrl32 13`, plus 12 bits from the halfword at
  +8 shifted by 19); the header sits 4 or 12 bytes below the block (bit 31 of the word below it).

## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igSymbolTable 0x60 (s8 above),
  igArenaMemoryPool 0x13C/0x140, igMallocMemoryPool 0x13C/0x140, igAliasMemoryPool 0x140,
  igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x78,
  igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igObject ctor,
  igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C.
- Excluded while sig15 runs: igObject slot 0x48, the igFile family (slots 0x64/0x6C).

## Signature lane list
- igLocationTable 0x5C: `igResult (int index, unsigned int* key, char* file, int fileSize,
  int* line, char* function, int functionSize, int* x)` from the body (two stack arguments).
- `PH` slots not reached: igStandardQueue, igMemoryDictionary 0x64/0x70/0x74/0x78, igDirectory 0x5C.
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58 (sig15 has them).
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).

## Rows to read
- `docs/hard-functions.md`: igSymbolTable 0x60 (the old LocationTable row, alch181 at its end),
  igAliasMemoryPool 0x140. `docs/matching-log.md` "## alch181".
