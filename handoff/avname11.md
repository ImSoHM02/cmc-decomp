# avname11 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname11, 2026-11-22`, 34 rows from `tools/slotfam.py --rows`
(`build/avname11/rows1.sh`, `rows2.sh`, `rows5.sh`, `append11.py`; comments by `cmt.py`); test-applied, OK, `--check` clean, reverted.
Named: igMemoryPool 0x148 printStatistics, 0x80 setAutoLock (binary enum ArenaMemoryPoolFlags 8 = kAutoLock;
`build/avname11/rdstr.py enum NAMES VALUES N` reads a meta enum's names from orig); igMedia 0x54-0x74 allocHandle,
freeHandle, open, close, write, read, readAsync, seek, tell; igVisualContext 0x25C-0x268 set/getBlendSrcMode,
set/getBlendDestMode (fields `_blendSrcMode`/`_blendDestMode`), 0x26C setBlendFunction; igThreadManager 0x54
getCurrentThread, 0x58 addThread, 0x5C removeThread; igImage 0x68/0x6C/0x84 setPx/setPy/setPz; igGroup 0x84
insertChild; igIndexArray 0x54/0x58 configure/reconfigure; igPrimLengthArray 0x54 configure.
Read, not named (comments on the declarations): igMemoryPool 0x6C (pool array 0/1, stack pool 1), 0xB0/0xBC
(same body, max size minus allocated); igDirEntry 0x74/0x78 (old/new IGB object read, func_0015FD50 vs
func_00160060; the comment in func_00160060 says version 5, the call site tests _magicVersion >= 4: settle that
first), 0x6C (creates or resolves the entry's object into the file's ref list); igImage 0x74 (allocates own pixels),
0x7C/0x94 (two loads: name them together); igTextureBindAttr 0x78 (bind without apply, no caller);
igVisualContext 0x214-0x228 (texture entry words 0x04/0x08/0x0C/0x10: find the GS register they feed).
Open, in order: the list above, then igObject 0x48/0x4C, igVisualContext 0x1C0/0x1C4, igMedia 0x78, then rerun
`slotfam.py --unnamed` (igNode 0x74/0x60 and igOsServices 0x30 and igAttr 0x6C stay as avname9/10 left them).
Proposal: func_00214250 (appends a child through igGroup 0x84) as an igGroup append helper.
