# avname9 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname9, 2026-11-21`, 66 rows from `tools/slotfam.py --rows`
(`build/avname9/rows1.sh`..`rows4.sh`, `append9.py`); each batch test-applied, OK, `--check` clean, reverted.
Named: igMetaField 0x7C clearReferences, 0x80 releaseReferences, 0x9C printField, 0xA0 visitReferences,
0xA4 addToDirectory, 0xA8 compare, 0xBC getMemorySize; igVertexArray 0xB4 normalizeBlendWeights;
igVisualContext 0x318 pushMatrix, 0x31C popMatrix, 0x320 setMatrix, 0x324/0x328 pushPre/PostMultiplyMatrix,
0x32C/0x330 pre/postMultiplyMatrix, 0x334 getMatrix; igCallStackTracer 0x5C hasSymbols; igSymbolTable
0x54/0x58 get/setSymbolCount, 0x5C getSymbol, 0x60 findSymbolIndex, 0x64 findSymbol; igMemoryPool 0x13C
getBlockSize, 0x140 containsBlock; igImage 0x70 setFormat; igIndexArray 0x5C/0x60 lock16/lock32, 0x64
unlock, 0x6C/0x70/0x74 setIndex16/32/setIndex, 0x78/0x7C/0x80 getIndex16/32/getIndex; func_00120B30
getMetaEnum_ResetType (its name string D_00426FC0 is "ResetType").
Read, not named: igAttr 0x6C (base applies; igGeometrySetAttr builds its render list without drawing;
no outside caller), igOsServices 0x30/0x78 (sbrk-like, 0x78 asm), igVisualContext 0x310/0x314 (0x310
only grows the stacks and falls through every case; 0x314 the capacity), 0x110 (draws prims, with
0x114/0x118: read the trio together), igIGBFile 0x60/0x64 (set/get the current buffer place; the name
should not read as the `_objectBufferPlace` accessor), igDirEntry 0x60 (shares an equal entry through
`_entryPool`), igFolder 0x54 (`_folderName/name` path), igMetaField 0x58 (sets the field from a value).
Open, in order: the read-not-named list above, then `slotfam.py --unnamed` from igObject 0x48 /
igVisualContext 0x1C8 in avname7's list (around line 340).
