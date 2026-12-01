# avname18 hand-off (Alchemy virtual slot names; igObjectList's append)
Kept source edits: `func_00161B00` is now `igObjectList::append(igObject *)` (commit e61d6091: declaration in
igObjectList.h, definition in alchemy_1169E0, every Alchemy and game caller a member call, the game units' local
declarations removed; byte-identical). The member hides igTDataList's uncounted inline append; the uncounted lists
derive from igNonRefCountedObjectList, so no existing inline append moved.
Rows pending for the merge (block `# avname18, 2026-12-01`, test-applied, OK and `--check` clean, reverted):
igShader2 update/traverse (0x94/0x98), igShaderProcessor update/traverse (0x5C/0x60), igEnvironmentMapShader2
traverse/configure (0xA8/0xB8), igImageConvert getConverter overloads (0x54/0x58), igTransformSource reset (0x7C),
igGeometryAttr getStripLengths (0xA4), igMorphBase setPrimLength/getPrimLength (0x58/0x5C). Handbook 2.13 has the
shader traversal and counted-list facts.
Read, not named: igEnvironmentMapShader2 0xB0 (empty in both bodies; igCompileTraversal passes 0 or 1) and 0xAC
(empty in the base, the Psx2 override copies the traversal matrix into the tex-gen matrix); igMemoryPool 0x6C,
0x168/0x16C and igOsServices 0x30 stay as their declaration comments say.
Open, in order: igDirEntry 0x58-0x98 (read the igIGBFile read and write drivers first); igInfo 0x54
(igIGBFile *, igObject *); the rest of `slotfam.py --unnamed`.
Scripts: build/avname18/conv.py (call-to-member rewrite), append18.py, mk*.sh (row generation with tagged overrides).
