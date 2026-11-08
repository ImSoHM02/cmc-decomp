# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch178 (from `562f922`). 1 exact (igStackMemoryPool vfuncD0).
## Done this lane
- D0: `unsigned int padding;` and `unsigned int mask;` declared first, then the `unsigned int alignment = max`,
  `mask = alignment - 1;`, nextInt, stackPtr, `padding = ...;` (`build/alch178/d12.txt`). Lever: a local the
  dump shows coloured too early (here `padding`) moves when it is declared C89-style at the top.
- Dump: `bash build/alch178/t.sh UNIT MANGLED BODY` (body without the `//==` line); when the short name
  repeats, list with `mwdump_read.py DIR --function 0` and read the right index (stack pool D0 is 1555).
## Half done
- igLocationTable 0x60: `build/alch178/l2.txt` 9 diffs (structure exact): SymbolTable's `for (;;)` probe,
  `int found = -1;` declared after `table`, `return found;` on an empty bucket, `found = entry; break;` on a
  hit, `if (++i >= count) break;`, `return found;`. Left: found a2/table a3 (target a3/a2) and `bne s0,v1`
  (target `bne v1,s0`; either compare order gives ours). `found` before `entry` was worse (14).
  Next: dump l2 to see which of found/table is coloured first; key or `_locations->_data` through a local.
- igSymbolTable 0x60: 62 with every declaration order tried (`s2`, `s4`-`s6`). Dump it before trying more;
  the target computes `slot = start - 1` at the exit in a2 (the -1 constant's register).
## Avoid / open
- igAliasMemoryPool 0x140 (35): `_poolIndex` kept in `s1` across slot 0x164; check 0x164 first.
- igMallocMemoryPool 0x13C/0x140: its header IS a bitfield (`lbu 3; dsll32 24; dsrl32 31` for
  bit 31, a 19-bit size at bits 5-23 by `dsll32 8; dsrl32 13`, plus 12 bits from the halfword at
  +8 shifted by 19); the header sits 4 or 12 bytes below the block (bit 31 of the word below it).

## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igLocationTable 0x60 (l2 above), igSymbolTable 0x60,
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
- `docs/hard-functions.md`: igLocationTable 0x60 (SymbolTable notes, alch178 at its end),
  igAliasMemoryPool 0x140. `docs/matching-log.md` "## alch178".
