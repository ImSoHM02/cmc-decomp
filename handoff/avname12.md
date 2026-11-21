# avname12 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname12, 2026-11-22`, 20 rows from `tools/slotfam.py --rows`
(`build/avname12/rows1.sh`..`rows4.sh`, `append12.py`; comments by `cmt12.py`, `cmt12b.py`); each batch test-applied,
OK, `--check` clean, reverted. Named: igFile 0x68 readAsync; igImage 0x74 allocImage, 0x7C load, 0x94 loadFile;
igVisualContext 0x214/0x218 set/getTextureWrap, 0x21C/0x220 set/getTextureMinFilter, 0x224/0x228
set/getTextureMagFilter (GS CLAMP and TEX1 MMIN/MMAG through func_001C3C50; handbook 2.13); igGeometryAttr 0x7C
applyMatrix, 0x78 configureVertexArray; igTransformSource 0x70 applyMatrix; igCommonTraversal 0x68
setVisualContext, 0x6C setSorter; igSorter 0x54 createOutput (field `_outputCreated`).
Settled: igImage setPx/setPy/setPz mask with andi 0xFFFF, so the unsigned short parameters stay (no source change);
igDirEntry 0x74/0x78 switch at `_magicVersion` 4 everywhere, func_00160060's "version 5" comment in
alchemy_1169E0.c is wrong (fix it in a source lane).
Read, not named: igMemoryPool 0xB0/0xBC (identical bodies in all four pools, no callers), 0x6C; igDirEntry 0x74/0x78
(no word for the two formats); igTransformSource 0x5C-0x68 (rotation and rotation+translation at a time, the
4-argument forms with a caller's last-key cache; igTransformSequence 0xCC/0xD0 forward to 0x5C/0x64, and 0x58
overloading getMatrix would be hidden in igTransformSequence); igImageConvert 0x54/0x58 (packer vs converter);
igVisualContext 0x1C0/0x1C4 (copied to 0x47C580 by func_0024E740 with dirty bit 4: trace that reader for ambient);
igMedia 0x78 (device-prefix test, igPsx2Media returns 1); igCommonTraversal 0x70; igObject 0x48/0x4C.
Open, in order: igVisualContext 0x1C0/0x1C4 via 0x47C580, igTransformSource 0x5C-0x68 as a set, then
`slotfam.py --unnamed` from igNamedPoolTable 0xC4, igVisualContext 0x2F8/0x408, igEnvironmentMapShader2 0xA8/0xB0.
