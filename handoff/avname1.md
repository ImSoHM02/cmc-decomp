# avname1 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname1, 2026-11-21`, 35 rows for 7 slots (igNode 0x5C
hasChildren, 0x64 applyMatrix, 0x68 setFlagBits, 0x70 getDefaultFlags; igAttr 0x68
releaseContextData; igInfo 0x58 findObject; igContextExt 0x6C attachToContext). Test-applied,
built OK and reverted; the merge applies.
Family list: `build/avname1/slotfam.py WT > families.txt` takes every `vfuncXX__<n><Class>F...`
in `config/symbol_addrs.txt`, walks `class X : public Y` in `include/alchemy/*.h` to the top-most
class with the slot, and ranks families by symbol count (its call counts are per slot number, not
per family). `famrows.py rows.tsv families.txt` writes a row for every override: `rename.py`
refuses a family unless each override has its own row.
Open, in order (the declarations' comments say what is known):
1. igObject 0x20/0x24/0x28/0x2C: life-cycle hooks; order in `func_0015EF40` (new: 0x28, then
   0x20(0)), `func_0015F110` (read: 0x08, 0x30, 0x20(1)), `ig_object_release` (0x44, 0x24, 0x2C).
   Pairs look like 0x20/0x24 and 0x28/0x2C (igVisualContext, igMemoryPool), not proven.
2. igNode 0x60 (unshared subtree that may take applyMatrix?) and 0x74 (frees context data through
   igAttr 0x68, but igTransform resets its source): need the asm callers.
3. igAttr 0x6C (base applies, igGeometrySetAttr builds its render list): callers not read.
4. igMemoryPool's slots and igContextExt 0x68 (accepts the context?): not read.
