# rename44 hand-off

Base b6a082c7. One split and full build, byte-identical. Log: docs/matching-log.md `## rename44`.

Applied (symbol_addrs, headers marked `hand: rename44`):
- igQueue/igStandardQueue 0x70 `igResult (unsigned int capacity)`, 0x78 `igResult (unsigned int maxCapacity)` (`...FUi`).
- igTransformSequence(1_5) 0x90 `void (int count)` (`vfunc90__22igTransformSequence1_5Fi`).
- `__nw__9igArkCoreFUi` (0x137310), `__dl__9igArkCoreFPv` (0x137320), static members of igArkCore;
  func_00134CD0 calls `igArkCore::operator new(0x39C)` explicitly (construct for a ruling).

Exact and bare: func_00134DA0, igStandardQueue vfunc70/vfunc78 (alchemy_1169E0),
igTransformSequence1_5 vfunc90 (alchemy_1DDC30).

Dropped:
- 0x109260 as `__dt__16igRef<8igObject>Fv`: our alchemy_1027D0 C emits that weak copy early in the
  unit (where the target has none, it goes .dead) and igRef<igLightAttr>'s at 0x109260. Needs the
  unit's weak-copy order worked out first (matching-notes on igRef<T> copies, refcopy1's cand.py).
- igNode vfunc78 and igTransformSequence1_5 vfuncEC parameter names (not reached).

Open targets, in order:
1. 0x109260 rename (then igVertexArray2 `instantiateVtable`, 1 diff).
2. igNode `vfunc78` (a1 used; 28 vtables share it), igTransformSequence1_5 `vfuncEC`
   (proposed-names alch441 row: `(int channel, int index, const igVec3f* in, const igVec3f* out)`).
3. A C++ constructor name for func_00134F50 (igArkCore), so func_00134CD0 can say `new igArkCore`.

Scripts: build/rename44/rename44.py (the batch), put.py (bare blocks in place of INCLUDE_ASM),
docs44.py; blocks b1.txt, b2.txt.
