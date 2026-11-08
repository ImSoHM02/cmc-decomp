# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch174 (from `0ea6f5f`). 1 exact (igStackMemoryPool alloc).
## Done this lane
- alloc: b4 plus `unsigned int mask;` declared before `unsigned int alignment = align;` (then `mask = alignment - 1;`)
  and `nextInt` read before `stackPtr`. MWCC numbers locals in declaration order and colours later ones
  first: a later-declared local gets the lower free register. Use this to read a target's colouring.
- `build/alch174/t.sh UNIT MANGLED BODY` dumps the allocator for an INCLUDE_ASM function (body without
  the `//==` line). When the short name repeats (alloc, vfuncD0), it picks the wrong function: list them with
  `mwdump_read.py DIR --function 0` and read the right index (stack pool alloc 1553, D0 1554).
## Half done
- igStackMemoryPool D0: 11-12 diffs with every spelling (`build/alch174/a4`-`a7`). Its zero-extended
  alignment is a late temporary (v44) coloured before all locals and takes a1; the target has stackPtr a1,
  alignment a3, mask t0. Next: `unsigned int alignment = align > poolAlignment ? align : poolAlignment;`
  together with mask declared first (a2 tried the max alone).
- igSymbolTable 0x60: `build/alch174/s2.txt` declares entry, count, end, i, table (target colouring
  table a3, i t0, end t1, count t2, entry t3); see the row for its score. Base is alch170's b11 (68).
## Avoid / open
- igLocationTable 0x60: try b11's `for (;;)` exit shape first (its row says `break` alone was worse).
- igAliasMemoryPool 0x140 (35): `_poolIndex` kept in `s1` across slot 0x164; check 0x164 first.
- igMallocMemoryPool 0x13C/0x140: its header IS a bitfield (`lbu 3; dsll32 24; dsrl32 31` for
  bit 31, a 19-bit size at bits 5-23 by `dsll32 8; dsrl32 13`, plus 12 bits from the halfword at
  +8 shifted by 19); the header sits 4 or 12 bytes below the block (bit 31 of the word below it).

## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igStackMemoryPool D0 (above), igSymbolTable 0x60, igLocationTable 0x60,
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
- `docs/hard-functions.md`: igStackMemoryPool push row (D0), igLocationTable 0x60 (SymbolTable notes),
  igAliasMemoryPool 0x140. `docs/matching-log.md` "## alch174" and "## alch170".
