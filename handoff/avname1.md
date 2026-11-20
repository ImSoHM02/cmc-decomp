# avname1 hand-off (Alchemy virtual slot names)

Rows: `config/renames.tsv` block `# avname1, 2026-11-21`, 26 rows for 6 slots (igNode 0x5C
hasChildren, 0x64 applyMatrix, 0x68 setFlagBits, 0x70 getDefaultFlags; igAttr 0x68
releaseContextData; igInfo 0x58 findObject). Test-applied, built OK and reverted; the merge applies.

How the family list was made: `build/avname1/slotfam.py WT > families.txt` takes every
`vfuncXX__<n><Class>F...` symbol in `config/symbol_addrs.txt`, walks `class X : public Y` in
`include/alchemy/*.h` up to the top-most class with the same slot, and ranks families by symbol
count. `build/avname1/famrows.py rows.tsv families.txt` expands one row per introducing class to
every override: `rename.py` refuses a family row unless each override has its own row.
Weak spot: the src call counts are per slot number, not per family (a tool lane could resolve
the object class as rename.py does).

Open, in order (comments on the declarations say what is known):
1. igObject 0x20/0x24/0x28/0x2C: life-cycle hooks, call order in `func_0015EF40` (new: 0x28 then
   0x20(0)), `func_0015F110` (read: 0x08, 0x30, 0x20(1)) and `ig_object_release` (0x44, 0x24,
   0x2C). Pairs seem to be 0x20/0x24 and 0x28/0x2C (igVisualContext, igMemoryPool) but not proven.
2. igNode 0x60 (unshared subtree that may take applyMatrix?) and 0x74 (frees context data through
   igAttr 0x68, but igTransform resets its source): need the asm callers.
3. igAttr 0x6C (makes context data ready: base applies, igGeometrySetAttr builds its render list).
4. igMemoryPool's 4-symbol slots and igContextExt 0x6C: not read.
