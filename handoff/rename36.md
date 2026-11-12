# rename36 hand-off

Base f24b14ec. Slot batch applied in one split, full build byte-identical.

Applied (symbol_addrs, igSymbolTable.h with `/* hand: rename9, rename36 */`, the two body signatures):
- igSymbolTable 0x68/0x6C `int size`: `vfunc68/6C__13igSymbolTableFPCcUiUiPCc` -> `...FPCcUiiPCc`.
  slot.py finds only the base vtable; both bodies stay exact.
- No other open slot-signature entry in docs/proposed-names.md from alch360 on (alch360, alch372 are role names).

Exact and bare (alchemy_1169E0):
- igElfFile `vfunc68` (640 bytes): rename35's draft, no cast.
- igArenaMemoryPool `vfunc1A0` (656 bytes): block build/rename36/a1a0g.txt. Fixes the rename35 draft's
  behaviour (its `continue` skipped the `size > 0` test the target runs after every pair).

Open targets, in order:
1. rename34's body list: igImage `vfunc5C` (alchemy_1911B0), igIGBFile `vfunc6C` (alchemy_1169E0),
   igVertexArrayHelper `vfunc90`/`vfunc84` (alchemy_1DDC30; rows in docs/hard-functions.md).
2. igVertexArrayHelper slot 0x68/0x6C list element type (int vs unsigned not shown yet).
3. Role names: alch360, alch372 entries in docs/proposed-names.md (a naming pass).

What worked: whole-array re-reads `state->_ranges7E4[i + 1]` instead of a `range` local gave the target's
separate store address; `start <= x` vs `x >= start` moved the compare temp to `at`.
Scripts: build/rename36/ (docs36.py; blocks e68b, a1a0d..g).
Log: docs/matching-log.md `## rename36`.
