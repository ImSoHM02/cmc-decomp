# avname7 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname7, 2026-11-21`, 95 rows from `tools/slotfam.py --rows`
(scripts `build/avname7/rows1.sh`..`rows3.sh`; `append7.py` appends and refuses duplicates).
Named: igMemoryPool 0x70 activate, 0x74 reset, 0x78 deactivate, 0x84 setSize, 0x88 getSize;
igMetaField 0x54 getTypeField, 0xC0 valueToMemory, 0xC4 valueFromMemory; igContext 0x60
getExtension; igVisualContext 0xE4 setVertexArray, 0xE8 setIndexArray, 0xF4 setStripLengthArray;
igVertexArray 0xCC/0xD4 setPointSpriteSize, 0xD0/0xD8 getPointSpriteSize (overloads); igImage 0x54 copy.
Test-applied three times (all rows), OK build byte-identical, `rename.py --check` clean, reverted.
Commented, not named: igNode 0x74 (drops data derived from the node; callers listed in igNode.h),
igObject 0x4C (post-read fix-up given the meta the data was read as).
Fixed: igMemoryFile scanf/printf comments in src/alchemy/alchemy_1169E0.c.
Not looked at: igOsServices 0x30/0x78 (0x78's body is asm).
Open, in order: igMetaField's numbered method slots 0x68-0x80, 0x88-0x98, 0xAC-0xB8 (names need
the meaning of each method number; see handbook 2.1 aread8 line), igMetaField 0xBC (file size of a
field, 0 calls), igAttr 0x74 (units needed), igAttr 0x6C, igVertexArray 0xB4, igVisualContext 0x320,
then `slotfam.py --unnamed` from line 288 of its output.
