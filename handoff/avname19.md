# avname19 hand-off (Alchemy virtual slot names: window size, IGB read/write slots)
Rows pending for the merge (block `# avname19, 2026-12-02`, test-applied, OK and `--check` clean, reverted):
igWindow 0x78 getSize; igInfo 0x54 resolve; igDirEntry 0x84 readFilePostProcess, 0x7C readMemory,
0x94 writeMemory, 0x90 writeObject; igIGBFile 0x68 writeFile, 0x7C readMemory, 0x80 writeMemory, 0x78 makeConcrete;
igDirectory 0x5C and igExternalDirEntry 0x9C resolve; igTransformSource 0x60 getRotation (keyed overload);
igTimeTransform 0x9C transformTimeLong. Handbook 2.3 and 2.11 have the facts; 2.11's igDirEntry 0x90 line was
corrected (it writes) with a Corrections row.
Read, not named: igTransformSource 0x58/0x68 (overloads of getMatrix/getRotationAndTranslation would be hidden by
igTransformSequence, which declares only the plain forms; needs a distinct word); igWindow 0x7C (same 640x448, no
caller), 0x6C/0x74 (empty, look like setPosition/setSize by place, unproven); igDirEntry 0x58/0x5C and 0x64/0x68
(two add-reference/release pairs, no word to tell them apart), 0x6C, 0x80, 0x88, 0x8C; igIGBFile 0x70/0x74
(`readFilePostProcess` would override igObject 0x40); igNode 0x74, igAttr 0x6C, igGroup 0x88, igActor 0x8C;
igImage 0x80 with igImageConvert 0x5C-0x80 (per-format texel reorders, _order toggled 100/102 by igPsx2Image 0xAC).
Open, in order: igImage 0x80 / igImageConvert family (format words from IG_GFX_TEXTURE_FORMAT); igExternalDirEntry
0xA0; igDirEntry 0x6C/0x80 (the read steps); the rest of `slotfam.py --unnamed`.
Scripts: build/avname19/append19.py (appends rows, refuses existing), strfind.py (strings in the original).
