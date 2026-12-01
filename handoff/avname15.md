# avname15 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname15, 2026-12-01`, 71 rows from `tools/slotfam.py --rows` in seven batches
(`build/avname15/rows1.sh`..`rows7.sh`, `append15.py`; comments by `cmt15.py`, `cmt15b.py` and sed); each batch
test-applied, OK, `--check` clean, reverted. Named on igVisualContext (all from the attribute that drives the slot:
its apply/readFromContext and the reflected fields): lights 0x128-0x168, 0x16C, 0x174/0x178 (createLight, deleteLight,
setLightEnabled ..., getLightAttenuation), setPixelPipelineMode/get, viewport 0x2D8-0x2E0 (getViewport overloads),
scissor 0x2E4-0x2EC, colour 0xF8-0x104 and clear colour 0x2B8-0x2C4 (set/get overloads), clear 0x2B4, setTexStageFunc,
setTexCoordSource, setStencilState, stencil masks 0x290-0x29C, setStencilOperation 0x288, setTextureMatrixState,
setColorMask, setFogColor, bindTexture 0x1F0/0x1F4 (overloads), unloadTexture, setBlendMatrices, view matrix hint
0x348-0x350, loadTexture 0x208 (overload of 0x204), getTextureImage. Also igViewportAttr 0x78 setViewport, igThread
0xD8 setDeferred, igStringTable 0x54/0x58/0x5C getHashBucket/addToHashIndex/rebuildHashIndex. Handbook 2.13: PS2 lights.
Useful: the PS2 state-name strings (`fog.color`, `light.point.position`, ...) sit together in .rodata (`near.py`);
grepping `::apply(igVisualContext`/`::readFromContext` bodies for `vfunc` calls lists the attribute-driven slots left.
Read, not named: igVisualContext 0x170 (no light id, returns 0; where the falloff getter would sit), 0x28C (empty, no
callers); igCallStackTracer 0x6C/0x70 (empty in the base, only igEventTracker 0xB0/0xB4 forward to them); igGroup 0x88
(0 for a group, 1 for igShader and igGeometry, no callers).
Open, in order: igVisualContext 0x108/0x10C (igGeometryMaskAttr's `_mask`, igPsx2VisualContext `_vMask`: pick between
the field and the attribute word), igMultiTextureExt 0x70/0x74 and igBlendEquationExt 0x70, igVisualContext 0x1D8-0x1EC
and 0x354, igTextureAttr 0x8C/0x90, igCallStackTracer 0x60/0x68, igDirEntry 0x58-0x98 (IGB read/write phases: needs a
reading of the igIGBFile read and write drivers first), igImage 0x98/0xA0, igSemaphore 0x78/0x80/0x84.
