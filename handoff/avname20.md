# avname20 hand-off (Alchemy virtual slot names: channel order, IGB entry steps, sprites, key accessors)
Rows pending for the merge (block `# avname20, 2026-12-02`, 52 rows, test-applied: OK, `--check` clean, reverted):
igImage 0x80 swapOrder, 0xAC toggleOrder; igImageConvert 0x5C-0x80 swapOrder<FORMAT> (RGBA_8888_32 ... RGBA_3328_16);
igDirEntry 0x6C makeRef, 0x80 finishRead, 0x88 applyWriteProxy, 0x8C addWriteSize; igExternalDirEntry 0xA0 resolveFromFile;
igVertexArray 0xB8/0xBC set/getBlendMatrixIndex; igVisualContext 0x11C drawPrimitives (4-argument overload of 0x110);
igPointSpriteExt 0x70/0x74 begin/endSpriteMode, 0x78 drawSprites, 0x84 configureVertexArray; igTransformSequence
0x94 getKeyframeCount, 0x98/0xA0 set/getXlate, 0x9C getXlateCount, 0xA8/0xAC set/getQuat, 0xBC/0xC0 set/getScale,
0xD4/0xD8 set/getKeyframeTime, 0xDC/0xE4 set/getInterpolationMethod, 0xE0 setDrivenChannels.
tools/rename.py: an applied row's family no longer climbs to a base whose new name is an overload with other
parameters (igObject's readFilePostProcess() above igDirEntry's (igIGBFile*)); selftest case in tools/rename_test.py.
Handbook 2.7 (texel channel order) and 2.11 (directory entries' read and write steps) have the facts.
Read, not named: igDirEntry 0x70 (igExternalIndexedEntry takes its object from the external directory by index; overlaps
makeRef, no word for the difference), 0x74/0x78 (reads before/from _magicVersion 4); igTransformSequence 0xB4/0xB8 (the
channel-4 rotation kept in _quatList's x, y, z; "Euler" is not in the binary), 0x80/0x84; igPointSpriteExt 0xAC;
igOsServices (an invented class, slots typed from callers only).
Open, in order: igNamedPoolTable 0x84/0xBC; igMetaField 0x60; igVertexStream 0x60/0x64 with igVertexArray2 0x54;
the rest of `slotfam.py --unnamed`.
Scripts (build/avname20/): gen20.py (spec OLD<TAB>NEW<TAB>EVIDENCE -> slotfam rows, REASONED on override rows),
append20.py (appends, refuses existing rows), cmt20.py (exact-text header comment edits).
