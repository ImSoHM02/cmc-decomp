# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch184 (from `7881c63`). 2 exact and linked: igSymbolTable vfunc60, igAliasMemoryPool vfunc140.
## Done this lane
- SymbolTable 0x60 (`build/alch184/s15.txt`): `unsigned int* symbol;` before `entry`, `unsigned int end;`
  between `count` and `i`, both loops `if (symbol[2] != 0) end = ...; else end = ... + 1;`. Lever: a
  top-declared local assigned in an if/else keeps its declaration number (a ternary result does not).
- AliasMemoryPool 0x140 (`a3.txt`): `if (_isReassignable) { if (_poolIndex == pool->vfunc164()) return
  true; } else { ...; if (func_00152280(block, &pool) == D_0042B270) return pool == this; } return false;`
  with `extern "C" igResult func_00152280(void*, igMemoryPool**)` in the unit's head. The shared final
  `return false` keeps the branches; `return true; return false;` folds to xor/sltiu.
## Avoid / open
- igMallocMemoryPool 0x13C/0x140: its header IS a bitfield (`lbu 3; dsll32 24; dsrl32 31` for
  bit 31, a 19-bit size at bits 5-23 by `dsll32 8; dsrl32 13`, plus 12 bits from the halfword at
  +8 shifted by 19); the header sits 4 or 12 bytes below the block (bit 31 of the word below it).
- igLocationTable 0x5C (72 instructions): only igLocationTable declares it (no subclasses), so the
  rename is in reach; needs the eight-argument signature below and a symbol rename (sig16 `rn.py`).
- Dump: `bash build/alch184/t.sh UNIT MANGLED BODY` picks the first function of that short name; read
  the index by hand (`mwdump_read.py DIR --function 0`; SymbolTable 0x60 was 1420).

## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igLocationTable 0x5C (signature lane list), igArenaMemoryPool 0x13C/0x140,
  igMallocMemoryPool 0x13C/0x140,
  igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x78,
  igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igObject ctor,
  igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C.
- Excluded while sig15 runs: igObject slot 0x48, the igFile family (slots 0x64/0x6C).
- Leave `func_0014AD20` and the shared cast template to dcast1.

## Signature lane list
- igLocationTable 0x5C: `igResult (int index, unsigned int* key, char* file, int fileSize,
  int* line, char* function, int functionSize, int* x)` from the body (two stack arguments).
- `PH` slots not reached: igStandardQueue, igMemoryDictionary 0x64/0x70/0x74/0x78, igDirectory 0x5C.
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58 (sig15 has them).
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).

## Rows to read
- `docs/hard-functions.md`: igMallocMemoryPool rows; the SymbolTable 0x60 and AliasMemoryPool 0x140
  rows end with alch184's levers. `docs/matching-log.md` "## alch184".
