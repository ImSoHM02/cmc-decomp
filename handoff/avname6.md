# avname6 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname6, 2026-11-21`, 25 rows from `tools/slotfam.py --rows`
(scripts `build/avname6/rows1.sh`, `rows2.sh`, `rows3.sh`; `append6.py` appends and refuses duplicates).
Named: igVertexArray 0x64/0x68 lock/unlock; igSemaphore 0x7C wait (parameter now `block`, committed in
source) and 0x74 signal; igFile 0x58 close, 0x60 fclose, 0x70 scanf, 0x74 printf; igGeometryAttr 0x94
setPrimitives, 0x98 setPrimLength; igPrimLengthArray 0x60/0x64 setLength/getLength; igCapabilityManager
0x54 and igVisualContext 0x8C getCapability; igTransformSource 0x54 getMatrix; igTransform 0x94 updateMatrix.
Test-applied twice (all rows), OK build byte-identical, `rename.py --check` clean, reverted. igLongTimer
`reset` is applied on main.
Needs a ruling: `fclose` breaks avname4's no-f rule; both closes take no arguments, so one needs a
distinct name, and the f marks the fopen-style pair. The other choice is `close` for 0x60 and a new
name for 0x58.
Not named: igOsServices 0x30 (reads as the heap top through the sbrk-like 0x78; 0x78's body is not in C),
igPrimLengthArray 0x54 (sizes _lengthData, sets _dataSize) and 0x58/0x5C (lock-style pointer, no calls).
Source comments that are now wrong (src, not changed here): igMemoryFile 0x70 says "printf returns -1",
but 0x70 is scanf.
Open, in order: `slotfam.py --unnamed` from igNode 0x74, igVertexArray 0xD4/0xCC (point-sprite sizes),
igMetaField 0xC4, igMemoryPool 0x70, igVisualContext 0xE4, igContext 0x60.
