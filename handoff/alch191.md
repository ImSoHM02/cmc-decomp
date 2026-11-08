# alch11v meta-field hand-off (after alch194, alchemy_1169E0)

Read `docs/matching-log.md` "## alch191" and "## alch194", and the alch191/alch194 rows in
`docs/hard-functions.md` (igRawRefMetaField 0x9C, igStringMetaField 0xA8). Scripts: alch191's
`fam.py` (open MetaField INCLUDE_ASM grouped by normalised asm), `cat.py OUT BLOCKS...`; blocks in
`build/alch194/b1`-`b4.txt`.

Done so far: alch191 24 exact; alch194 igStringMetaField 0xBC (`size += sizeof(int)` accumulator, ruled),
igEnumMetaField 0xDC and igMetaField 0xC8, all linked. `_getMetaEnumFunction` is now `igMetaEnum* (*)()` (hand: alch194).

Open, in order:
1. Signature work (largest unlock, not started): igMetaField placeholders 0x74/0x7C/0x80/0xD4/0xE0/0xE4
   read a1. 0xD4 is `igStringRef (igObject* object, int arg)` = `vfuncDC((char*)object + _offset, arg)`;
   igRef 0x7C/0x80 are `memset(object + _offset, 0, vfunc5C())`. Overrides: igCompound 0x74/0x7C/0x80,
   igRef 0x7C/0x80/0xE0/0xE4, igObjectRef 0x74/0x80, igObjectRefArray 0x74/0x80, igMemoryRef 0x74,
   igString 0x74 (hand: alch10). Rename with sig17's `rn.py`, `configure.py --split`, fresh build,
   vtfix 456 same. Budget a whole lane for it: configure alone takes about 70 s, a build 140 s.
2. After 1: igObjectRefMetaField 0x80 (release, then `igRefMetaField::vfunc80(object)`), then the
   families those slots unblock.
3. Rows: igStringMetaField 0xA8 (five spellings, all 3+ diffs; next: a `result` local with one return),
   igRawRefMetaField 0x9C (varargs `func_00164010`, no `stdarg.h`).
4. Small bodies not tried (igMetaField 0xC8 done by alch194): igObjectRefArray 0x88/0x90 (twins), 0x78,
   0x80, 0xA0, igCompound 0x64/0xBC/0xA8/0xC8/0xD8/0xDC, igMemoryRef 0x68/0x74/0x88/0x9C/0xA0/0xA4,
   igRef 0xC0/0xE0/0xE4, the constructor and `__dt__14igRefMetaFieldFv`.
5. The vfuncDC sprintf family (11 members, hard row alch57): blocked on the unfolded null test.

No half-done work in the tree.
