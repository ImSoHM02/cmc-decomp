# avname14 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname14, 2026-12-01`, 59 rows from `tools/slotfam.py --rows` in five batches
(`build/avname14/rows1.sh`..`rows5.sh`, `append14.py`; comments by `cmt14.py`, `cmt14b.py`..`cmt14e.py`); each batch
test-applied, OK, `--check` clean, reverted. Named: igNamedPoolTable 0x70 getHandleIndex, 0xF8 printPoolStatistics,
0xFC printStatistics; igAttrDefaultManager 0x54/0x58 getDefaultAttr/createDefaultAttr; igEventTracker 0x60/0x64
addEventRecord/getEventRecord, 0xA8 writeFile; igCallStackTracer 0x58 getCallStack, 0x64 findSymbol; igTransformSource
0x5C getRotation, 0x64 getRotationAndTranslation; igTraversal 0x54/0x58 beginApply/endApply; igContext 0x64
fillDriverDatabase; igMemoryPoolInfo and igMemoryPoolContextInfo 0x5C/0x60 readFromRegistry (overloads), 0x64 print;
igThread 0x78 isRunning, 0x7C/0x84/0x8C/0x94 setFunction/setArg/setStack/setStackSize; igSemaphore 0x5C isCreated;
igQueue 0x54-0x6C create/destroy/isCreated/insert/remove/getCount/isFull; igVisualContext 0x17C-0x1B4 material slots.
Source fix for a source lane: alchemy_1911B0.c's comments on igPsx2VisualContext 0x194/0x198 (say specular, are
emission) and 0x1A4/0x1A8 (say emission, are specular) are swapped (handbook 2.5, after the alch82 paragraph).
Read, not named: igTransformSource 0x58/0x60/0x68 (the key-search-state forms: overloads would be hidden in
igTransformSequence, and the meaning of the int* and int arguments is not pinned; comments added); igTextureAttr 0x8C
(allocated text description used as igTextureInfo's object name) and 0x90 (parses it back): no word in the binary;
igSemaphore 0x78/0x80/0x84 (iSignalSema, iPollSema, WaitSema without bookkeeping: no Alchemy-style word yet).
Open, in order: igTextureAttr 0x8C/0x90, igCallStackTracer 0x60/0x68 (describe/format a code address) and 0x6C/0x70,
igThread 0xD8 (sets igPsx2Thread `_isDeferred`), igDirEntry 0x58-0x98, igImage 0x98/0xA0, igGroup 0x88, then
`slotfam.py --unnamed` (regenerate it; avname13's listing is stale for the names above).
