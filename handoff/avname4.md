# avname4 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname4, 2026-11-21`, 203 rows, written with `tools/slotfam.py --rows`.
igMetaField 0x5C getTypeSize, 0x64 getTypeAlignment, 0x84 setDefaultValue, 0xC8 endianSwap,
0xCC endianSwapField, 0xD0 fieldFromString, 0xD4 fieldToString, 0xD8 valueFromString,
0xDC valueToString; igFile 0x54/0x5C open (overloads), 0x64 read, 0x6C write, 0x78 flush,
0x7C getc, 0x80 ungetc, 0x90 seek, 0x94 tell; igDataList 0x54 getElementSize.
Test-applied, built OK, `rename.py --check` clean, reverted (scripts in `build/avname4/`: filerows.sh, strrows.sh, append2.py).
Avoid: `setDefault` (igCharArrayMetaField's element setter has it and calls 0x84); an
endianSwap overload for 0xCC (21 array classes override only 0xC8 and would hide it).
Read but not named (comments on the declarations):
- igMemoryPool 0xF0 and its tracked twin 0x12C: base goes through allocDefault; the arena's asm
  override takes size + 12 from igOsServices 0x10 with an arena header; no caller found.
- igFile 0x58 and 0x60: both close (0x60 is the fclose-style wrapper of 0x58), need two names.
- igNode 0x74: drops derived data (attr context data, compiled lists, igTransform's _m via its
  source); igAttr 0x6C: only its own pass-through overrides call it. No outside caller proves a name.
- igMetaField 0x54: the type entry (handbook 2.1 aread8); name not proven.
Open, in order: igVertexArray 0x6C-0x98 (set/get/pointer per _vdata slot; check which of
_vdata[0..4] is position/normal from the format bits before naming), 0x64/0x68 (lock/unlock),
igSemaphore 0x74/0x7C, igPointSpriteExt 0x88/0x90, then down `slotfam.py --unnamed`.
