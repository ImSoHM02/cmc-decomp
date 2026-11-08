# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch170 (from `57c5e77`). 3 exact (igStackMemoryPool CC, D4, D8).
## Done this lane
- The ruled repeated size test works as plain C: `if (size == 0) size = 1;` then `if (size == 0) return NULL;`
  (the target's dead `addu` copy comes out). CC: `unsigned int total = count * size;` (not `size *= count`).
- Realloc D4/D8: `newBlock = size != 0 ? vfuncC4(size) : NULL;` and a repeated `if (newBlock != NULL)`
  around the memcpy (waits for a ruling; see matching-log "## alch170").
## Half done
- igStackMemoryPool alloc 5 diffs (`build/alch170/b4.txt`), D0 11 (`b6.txt`): colouring only.
  `unsigned short poolAlignment = _alignment;` between the two tests and
  `align = align > poolAlignment ? align : poolAlignment;` are right. Next: alloc with `nextInt` read
  before `stackPtr`; D0 from b4's shape with an `alignment` int local.
- igSymbolTable 0x60: structure right, 68 diffs colouring (`build/alch170/b11.txt`). Key facts:
  backward scan starts at `start - 1` (start = vfunc70 result, a copy kept apart from `index`),
  probe is `for (;;)` with `break` on an empty bucket and `if (++i >= count) return -1;` at the bottom.
## Avoid / open
- igLocationTable 0x60: try b11's `for (;;)` exit shape first (its row says `break` alone was worse).
- igAliasMemoryPool 0x140 (35): `_poolIndex` kept in `s1` across slot 0x164; check 0x164 first.
- igMallocMemoryPool 0x13C/0x140: its header IS a bitfield (`lbu 3; dsll32 24; dsrl32 31` for
  bit 31, a 19-bit size at bits 5-23 by `dsll32 8; dsrl32 13`, plus 12 bits from the halfword at
  +8 shifted by 19); the header sits 4 or 12 bytes below the block (bit 31 of the word below it).

## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igStackMemoryPool alloc/D0 (above), igSymbolTable 0x60, igLocationTable 0x60,
  igArenaMemoryPool 0x13C/0x140, igMallocMemoryPool 0x13C/0x140,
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
- `docs/hard-functions.md`: igStackMemoryPool push row (alloc/D0), igLocationTable 0x60 (now with
  the SymbolTable notes), igAliasMemoryPool 0x140. `docs/matching-log.md` "## alch170".
