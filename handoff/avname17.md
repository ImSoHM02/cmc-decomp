# avname17 hand-off (Alchemy virtual slot names and two free functions)
Rows: `config/renames.tsv` block `# avname17, 2026-12-01`, 28 rows, test-applied (OK, `--check` clean) and reverted,
except `func_00161DD0`: it is now `igObjectList::removeAll(igObject *, int)` and its source edits are KEPT (applied in
commit 1f23bd72: declaration in igObjectList.h, definition and the memory-file unregister in alchemy_1169E0, igAppearance::
detachGraph in alchemy_1DDC30; byte-identical). Pending for the merge: ig_free_block (func_0014F610), ig_realloc_block
(func_0014F600), igObject convertToWriteProxy/convertFromAbstractProxy (0x48/0x4C), igImage readRaw/writeRaw (0x98/0x9C),
igSemaphore waitWithoutStoppingPoint (0x84; wait(true) sets igPsx2Thread's _atStoppingPoint, 0x84 does not), igShader2
needsConfigure/configure (0x8C/0x90, from `_configured`) and setShaderData/setProcessor (0xA8/0xAC), igShaderProcessor
needsConfigure/configure (0x54/0x58). Handbook 2.11 has the proxy conversion fact.
Read, not named (comments on the declarations): igImage 0xA0 (only igPsx2Image's body: relabels 8/4-bit L/A/X formats
without touching pixels; one override does not show the role); igMemoryPool 0x168/0x16C (set-up without the object
system for the first pool, and its teardown; the arena's warning strings say "being reset with", but `reset` is 0x74);
igAttr 0x6C (only callers are its own overrides); igNode 0x74 and igVertexArray 0xB8/0xBC left as earlier lanes ruled.
Open, in order: igDirEntry 0x58-0x98 (read the igIGBFile read and write drivers first); igShader2 0x94/0x98 (per-draw
update and draw through the processor's 0x5C/0x60); igMemoryPool 0x168/0x16C if a name word turns up; then
`slotfam.py --unnamed` (igTransformSource 0x7C, igImageConvert 0x54/0x58, igEnvironmentMapShader2 0xA8/0xB0).
Scripts: build/avname17/append17.py (append rows), cmt17.py/cmt17b.py (declaration comments), rdstr.py.
