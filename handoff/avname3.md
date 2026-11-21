# avname3 hand-off (Alchemy virtual slot names)
Rows: `config/renames.tsv` block `# avname3, 2026-11-21` (after avname2's block). igObject 0x08
allocateFields(int), 0x0C deallocateFields, 0x30 resetFields(bool), 0x34 writeObjectPreProcess,
0x38 writeFilePreProcess, 0x3C readObjectPostProcess, 0x44 clean; igMemoryPool 0xC0
allocElement, 0xC4 allocDefault, 0xCC/0xD0 allocZeroed, 0xD4/0xD8 reallocBlock, 0xDC/0xE0
duplicateString, 0xE4/0xE8 allocBlocks, 0xEC freeBlocks, 0xF4 freeBlock and their event-record
twins (`...Tracked`, 0xFC-0x11C, 0x120-0x128, 0x130);
igContextExt 0x68 canAttachToContext. Test-applied with built OK, `rename.py --check` clean, reverted.
Script: `build/avname3/gen.py WT intro.tsv` writes a row for every `vfuncXX__` symbol of a slot
whose class descends from the root (walks `class X : public Y` in include/ and src/alchemy, so the
F-cut bug of slotfam.py does not apply; pure roots get the evidence on the first override).
rename.py refuses a new name that overloads a member the class already has (0xC4 as `alloc`
next to 0xC8's alloc was refused); two new overloads in one batch are fine (allocZeroed).
Open, in order:
1. igMemoryPool 0xF0 (base passes to 0xC4; igArenaMemoryPool overrides it, asm) and its twin
   0x12C; 0x134 (same code as 0x130).
2. igNode 0x60/0x74, igAttr 0x6C: callers are in asm (not read).
3. Then down families.txt (avname2's copy in build/avname3/).
