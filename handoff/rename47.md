# rename47 hand-off

Base ec58a25f. Batch split and full build byte-identical. Log: docs/matching-log.md `## rename47`.

Applied (alchemy_1169E0, class lines marked `hand: rename47`):
- igNamedPoolTable vtable 0x460A00: the 33 free `func_` slots (0x54-0x84, 0x98-0xFC) are members
  `vfuncXX__16igNamedPoolTableF...` (symbol_addrs), bodies `igNamedPoolTable::vfuncXX` with `this`;
  `__vt__16igNamedPoolTable = 0x00460A00`. INCLUDE_ASM slots 0xA8/0xB0/0xBC/0xC4/0xCC keep their
  declared signatures (0xA8/0xBC/0xCC are still `()` placeholders; check callers when matching them).
- Slots 0xF8/0xFC take `const char* title`; `func_00159590(const char* title, igMemoryPool* pool)`.
- config/reloc_addrs.txt: four `reloc:MIPS_NONE` entries put the `_stack_size`-valued data words
  (rom 0x302838, 0x307FC0, 0x30B8FC, 0x31DF5C) back to `.word 0x00030000`.

Exact and bare: igNamedPoolTable `__ct__` (152 B), `__dt__` (188 B).

Open targets, in order:
1. igTransformSequence1_5 vfuncEC (alchemy_1DDC30, guarded 42; row updated): try alch211's
   by-value `set` form for igVec3fList, then an allocator dump of the first inline `set`.
   Avoid: an `int key = index * 2` local (41, 88 vs 87), `2 * index` (42, same).
2. Carried: 0x109260 rename (alchemy_1027D0 weak-copy order), then igVertexArray2 instantiateVtable.
3. igNamedPoolTable INCLUDE_ASM slots 0xA8, 0xB0, 0xBC, 0xC4, 0xCC and guarded 0xD0 can now be
   matched as members.

Scripts: build/rename47/rename47.py (batch), fix1.py (func_00159590 title), docs47.py; blocks
b3.txt (ctor/dtor), b4.txt/b5.txt (vfuncEC tries).
