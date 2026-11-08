# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch166 (from `42fe1c1`). 3 exact (igStackMemoryPool 0x13C, 0xF4, 0xC4).
## Done this lane
- Stack pool block header: the target reads it as a plain word with masks (`*header & 0x7FFFFFFF`
  gives `dsll32`/`dsrl32 1`; `& 0x80000000` and `|= 0x80000000` give `lui 0x8000; and/or` on the
  word). The ruled bitfield struct gives `lbu`/`sb` for the flag: taken out, not in the source.
- `$at` compares with variables: `start > (unsigned int)block` / `start <= block` give
  `sltu at`; `block < start` / `block >= start` give a general register (matching-notes rule).
- 0x13C: `start` declared before `size`; C4: `mask = alignment - 1` right after `_alignment`.

## Avoid / open
- igLocationTable 0x60 (16): `break` on an empty bucket is worse (35). Write igSymbolTable 0x60
  first (same probe plus a range test and a backward scan) and copy its spelling.
  igCallStackTable 0x60 is an unrelated append.
- igStackMemoryPool alloc/D0/CC: all repeat the `size == 0` test; wait for a ruling on how that is
  written. CC = calloc (`count * elemSize`, C4 push, `memset` with the padded size).
- igAliasMemoryPool 0x140 (35): `_poolIndex` kept in `s1` across slot 0x164; check 0x164 first.
- igMallocMemoryPool 0x13C/0x140: its header IS a bitfield (`lbu 3; dsll32 24; dsrl32 31` for
  bit 31, a 19-bit size at bits 5-23 by `dsll32 8; dsrl32 13`, plus 12 bits from the halfword at
  +8 shifted by 19); the header sits 4 or 12 bytes below the block (bit 31 of the word below it).

## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igStackMemoryPool 0xD4/0xD8, igArenaMemoryPool 0x13C/0x140, igMallocMemoryPool 0x13C/0x140,
  igSymbolTable 0x60, igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x78,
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
- `docs/hard-functions.md`: igStackMemoryPool push row (alloc/CC/D0), igLocationTable 0x60,
  igAliasMemoryPool 0x140. `docs/matching-log.md` "## alch166". Blocks `build/alch166/b5.txt`
  (13C+F4), `b7.txt` (C4), `b6.txt` (LocationTable try).
