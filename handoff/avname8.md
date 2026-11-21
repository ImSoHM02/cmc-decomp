# avname8 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname8, 2026-11-21`, 73 rows from `tools/slotfam.py --rows`
(scripts `build/avname8/rows1.sh`..`rows3.sh`; `append8.py` appends and refuses duplicates).
Named: igMetaField 0x68 resetByValue, 0x70 resetByReference, 0x6C resetByNoReset (the binary's
`ResetType` enum, `func_00120B30`: kResetByValue 0, kResetByValueShallow 1, kResetByReference 2,
kResetByNoReset 3); 0x88 copyByValue, 0x8C copyByReference, 0x90 copyByValueShallow, 0x94
copyByReset (no copy enum in the binary: words from ResetType, meaning from the reference fields);
0xAC isAlikeExactly, 0xB0 isAlikeDeep, 0xB4 isAlikeShallow; 0x74 constructField, 0x78
destructField (`_construct`/`_destruct` gates); igAttr 0x74 getUnitCount.
Test-applied three times (all rows), OK build byte-identical, `rename.py --check` clean, reverted.
Commented, not named: igMetaField 0x98 (copy 4, empty), 0xB8 (compare 3, always true), 0x7C
(adds references when ref-counted), 0x80 (releases them). "type entry" comments now say type field
/ getTypeField (src/alchemy/alchemy_1169E0.c, alchemy_1911B0.c). Handbook 2.1 aread8 line extended.
Open, in order: igMetaField 0x7C/0x80 (read func_0015F6C0's and func_0015FA50's callers: read and
release paths?), 0xBC, igAttr 0x6C, igVertexArray 0xB4, igVisualContext 0x320, igOsServices
0x30/0x78, then `slotfam.py --unnamed` from line 288 of avname7's list (not started).
