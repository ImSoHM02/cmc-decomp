# avname5 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname5, 2026-11-21`, written with `tools/slotfam.py --rows` (scripts
`build/avname5/rows.sh`, `rows3.sh`, `rows4.sh`; `append5.py` appends and refuses duplicates).
igVertexArray: 0x58 configure, 0x5C getVertexFormat, 0x6C-0x98 set/get/...Pointer for Position, Normal,
Binormal, Tangent, 0x9C-0xA8 setColor/getColor (overloads), 0xAC/0xB0 set/getBlendWeight, 0xC0-0xC8
set/get/getTextureCoordPointer, 0xE0 reconfigure; igPointSpriteExt 0x88-0xA8 the same per sprite;
igSemaphore 0x54 create, 0x58 destroy, 0x70 getCount; igTraversal 0x60 getTimeLong; igSkeleton
0x58-0x74 bone queries; igTimer 0x54-0x8C (long = plain name, double = ...Seconds).
`_vdata` slots by component are in the handbook (avname5 row after aread11).
Held back (proven, comments on the declarations): igVertexArray 0x64/0x68 lock/unlock and igSemaphore
0x7C wait / 0x74 signal. rename.py refuses `lock` and `wait` because overload_clash counts the
parameters named `lock`/`wait` in the class body as members (tools lane: skip parameter names).
Not named: igVertexArray 0x54 (old vertex type flags; an overload of configure would be hidden),
0xB8/0xBC (getBlendIndex would read as `_blendIndex`'s accessor), 0xCC-0xD8 point-sprite size forms,
igSemaphore 0x78/0x80/0x84 (iSignalSema, iPollSema, plain WaitSema).
Open, in order: the four held rows once rename.py is fixed; then `slotfam.py --unnamed` from
igFile 0x60, igGeometryAttr 0x94 (sets primType/numPrims/offset), igCapabilityManager 0x54,
igPrimLengthArray 0x64 (strip length index), igTransform 0x94, igOsServices 0x30.
