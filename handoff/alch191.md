# alch191 hand-off (meta-field families, alchemy_1169E0)

Read `docs/matching-log.md` "## alch191" and the two alch191 rows in `docs/hard-functions.md`
(igRawRefMetaField 0x9C, igStringMetaField 0xA8). Scripts in `build/alch191/` (copy from the alch191
worktree): `fam.py` (open MetaField INCLUDE_ASM grouped by normalised asm, largest family first),
`cat.py OUT BLOCKS...` (joins try blocks, merging their @head), blocks `b1`-`b10.txt`.

Done: 24 exact and linked (see the log). Every one was first try: read the asm, write the plain body.
Unit-local prototypes added through @head for `func_0012B170`, `func_001321B0`, `func_00160930`,
`func_00162460`, `func_0015B0B0`, `func_0015B000`, `func_0014F6C0`.

Open, in order:
1. igStringMetaField 0xBC: exact as `int size = 0; size += 4;` + a `length` local (`b10.txt`), waiting on
   a ruling; plain `int size = 4;` is 18 diffs.
2. Rows: igRawRefMetaField 0x9C (one extra `move`), igStringMetaField 0xA8 (branch sense on `s2`).
3. Small bodies not tried yet: igEnumMetaField 0xDC (`func_0015BE60(retslot, getMetaEnum(), *(int*)value)`;
   `_getMetaEnumFunction` is a `void*` member, retype it to a function pointer first), igObjectRefMetaField
   0x80 (release then `igRefMetaField::vfunc80(object)`: needs slot 0x80 typed), igMetaField 0xC8 (byte
   swap loop), igObjectRefArray 0x88/0x90 (71 instructions, twins), 0x78, 0x80, 0xA0, igCompound 0x64,
   0xBC, 0xA8, 0xC8, 0xD8, 0xDC, igMemoryRef 0x68/0x74/0x88/0x9C/0xA0/0xA4, igRef 0xC0/0xE0/0xE4, the
   constructor and `__dt__14igRefMetaFieldFv`.
4. Signature work first (all overrides look to be in this unit; not renamed by alch191): igMetaField
   placeholders 0x74/0x7C/0x80/0xD4/0xE0/0xE4 read a1 (0xD4 is `igStringRef (igObject* object, int arg)`
   = `vfuncDC((char*)object + _offset, arg)`; 0x7C/0x80 of igRef are `memset(object + _offset, 0,
   vfunc5C())`). Overrides: igCompound 0x74/0x7C/0x80, igRef 0x7C/0x80/0xE0/0xE4, igObjectRef
   0x74/0x80, igObjectRefArray 0x74/0x80, igMemoryRef 0x74. Rename with sig17/sig19's `rn.py`.
5. The vfuncDC sprintf family (11 members, hard row alch57): blocked on the unfolded null test.

No half-done work in the tree.
