# avname16 hand-off (Alchemy virtual slot names; handbook 2.12: alias pool block reassignment)
Rows: `config/renames.tsv` block `# avname16, 2026-12-01`, 36 rows from `tools/slotfam.py --rows` in four batches,
each test-applied (OK, `--check` clean) and reverted. Named: igVisualContext setGeometryMask/getGeometryMask (0x108/0x10C,
from igGeometryMaskAttr), resetState (0x354), setTextureChannelBits/getTextureChannelBits (0x1E0/0x1E8);
igMultiTextureExt setTexStageType/setTexStageFunc (0x70/0x74); igBlendEquationExt applyEquation (0x70);
igCallStackTracer formatAddress overloads (0x60/0x68); igEventTracker formatAddress (0x94) and findSymbol (0x98);
igSemaphore signalFromInterrupt/pollFromInterrupt (0x78/0x80); igTextureAttr getDescription/matchesDescription (0x8C/0x90);
igNode canApplyMatrix (0x60) and igTransformSource canApplyMatrix (0x6C); igMemoryPool reassignBlock/isReassignable/
getBlockPoolIndex (0x15C/0x160/0x164, `_isReassignable`). bindTexture's second parameter is `unitID` in both headers.
Read, not named: igVisualContext 0x1D8/0x1DC/0x1EC (empty on the PS2) and 0x1E4 (returns 0), no callers; igSemaphore 0x84
(WaitSema without wait's thread bookkeeping, igThreadManager's list lock: a distinct name is needed, not a wait overload);
igImage 0x98 (raw-format body reader, tried before the generic reader) and 0xA0 (platform in-place conversion tried
before igImageConvert): roles clear, names not settled.
Not done: igGroup's func_00214250 (append through insertChild(count), returns the new count or -1) and func_00214590
(remove by pointer through func_002143F0, returns the old index or -1) are extern "C" free functions; naming them
appendChild/removeChild (and func_002143F0 removeChild(int)) needs a source lane to turn them into igGroup members and
the game callers (8 units, include/game/scenegraph.h) into member calls; a mangled symbol row alone would not do it.
Open, in order: the igGroup members above; igDirEntry 0x58-0x98 (read the igIGBFile drivers first); igImage 0x98/0xA0;
igSemaphore 0x84; igMemoryPool 0x168; igAttr 0x6C; igObject 0x48/0x4C; then `slotfam.py --unnamed`.
