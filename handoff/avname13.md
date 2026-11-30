# avname13 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname13, 2026-11-22`, 28 rows from `tools/slotfam.py --rows`; test-applied,
OK, `--check` clean, reverted. Named: igVisualContext 0x1C0/0x1C4 set/getSceneAmbient (lighting setup func_0024EF10
uses the copy at 0x47C580 as the light-model ambient; handbook 2.13), 0x2F4-0x304 create/delete/begin/end/drawRenderList
(igGeometrySetAttr._renderListHandle), 0x408/0x40C set/getVertexArray2 (field `_vertexArray2`); igCommonTraversal
0x70 createOutput; reset for igCommonTraversal 0x74, igAttrStackManager 0x54, igSorter 0x58; igNamedPoolTable
0x54/0x58 getPool, 0x5C setPool, 0x60/0x64 getPoolName, 0x68 setPoolName, 0x6C/0x74 getPoolIndex, 0xC4 createPool,
0xC8 releasePool (its class is declared in src/alchemy/alchemy_1169E0.c, so no declaration comments there);
igArenaMemoryPool 0x198/0x19C getArenaStart/getArenaEnd.
Read, not named: igEnvironmentMapShader2 0xA8 (draws the shader per pass; comment added), 0xB0 (empty bodies);
igObject 0x48/0x4C and igVertexArray 0xB8/0xBC stay as earlier lanes left them; igTransformSource 0x5C-0x68 not
reread; igNamedPoolTable 0x70 (record index for a `kIGMemoryPoolHandle`-prefixed name, also the default handle
names: cannot overload 0x6C), 0xF8/0xFC (print records and pool statistics), igCallStackTracer 0x58 (stub that
appends one word).
Open, in order: igNamedPoolTable 0x70 and 0xF8/0xFC, igAttrDefaultManager 0x54/0x58 (shared default attribute of a
class and unit), igEventTracker 0x60/0xA8, igCallStackTracer 0x58/0x64, then `slotfam.py --unnamed` from
igTextureAttr 0x8C and igMetaField 0x98/0xB8 on. Scripts: `build/avname13/rows1.sh`..`rows4.sh`, `append13.py`,
`cmt13.py`, `cmt13b.py`.
