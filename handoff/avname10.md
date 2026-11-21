# avname10 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname10, 2026-11-21`, 19 rows from `tools/slotfam.py --rows`
(`build/avname10/rows1.sh`..`rows3.sh`, `append10.py`, comments by `cmt.py`/`cmt2.py`); test-applied, OK, `--check` clean, reverted.
Named: igIGBFile 0x60/0x64 setCurrentPlace/getCurrentPlace; igDirEntry 0x60 getSharedEntry; igFolder 0x54
getFilePath; igMetaField 0x58 fieldFromValue (the value form of fieldFromString); igVisualContext 0x110
drawPrimitives, 0x118 drawUnindexedPrimitives, 0x310/0x314 setMatrixStackDepth/getMatrixStackDepth, 0x1C8/0x1CC
setTexEnable/getTexEnable (binary field `_texEnable`); igCommonTraversal 0x78/0x7C pushTimeLong/popTimeLong
(game_3D4F40 follows); igTextureBindAttr 0x7C setTexture; igColorMaskAttr 0x78 setMask.
Read, not named: igVisualContext 0x114 (only forwards to 0x110), 0x1C0/0x1C4 (material word 0x50, maybe the
global ambient: unproven); igObject 0x48 (write-proxy hook, the reverse of 0x4C: name them together or not at
all); igDirEntry 0x74/0x78 (object reads for IGB `_magicVersion` < 4 and >= 4; 0x70 runs first: read the
pair with func_0014B300 and the readers func_0015FD50/func_00160060); igOsServices 0x30/0x78, igAttr 0x6C as avname9.
Open, in order: the read-not-named list, then `slotfam.py --unnamed` from igMemoryPool 0x148/0x6C/0x80,
igMedia 0x70, igTextureBindAttr 0x78, igDirEntry 0x6C and 0x7C-0x90.
