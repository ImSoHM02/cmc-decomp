# avname2 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname2, 2026-11-21`, 131 rows for five igObject slots:
0x20 setUp(int), 0x24 tearDown, 0x28 construct, 0x2C destruct, 0x40 readFilePostProcess.
Test-applied (with avname2's rows only), built OK, `rename.py --check` clean, reverted.
Evidence: func_0015EF40 runs 0x08(1), 0x28, 0x20(0); ig_object_release runs the mirror
0x24, 0x2C, 0x0C; the overrides pair the same way (igIGBFile's post-process for 0x40).
Tool quirk: `slotfam.py` splits a class name at its first `F` (igTextureFunctionAttr, igFile*,
igIGBFile, igStringRefList's metafields), so their overrides land in one-row families; check
with `comm` against `vfuncXX__` symbols in symbol_addrs before applying (rename.py refuses).
Open, in order:
1. igObject 0x08/0x0C: a mirror pair (0x08 makes internal state for new and read objects,
   0x0C frees it first in func_0015F9B0); not named, the arg polarity (1 new, 0 read) is
   the opposite of 0x20's. Comment on the declaration.
2. igObject 0x30(bool reset), 0x34/0x38/0x3C (IGB write and read hooks), 0x44.
3. igMemoryPool's allocation slots (0xC0 one element, 0xC4 size, 0xCC/0xD0 zeroed arrays,
   0xD4/0xD8 realloc, 0xDC/0xE0 strdup, 0xF4 free; 0xC8 is already `alloc(size, align)`):
   pick one scheme for all of them and their event-record twins 0xFC-0x134 together.
4. avname1's igNode 0x60/0x74, igAttr 0x6C, igContextExt 0x68 (not reached).
