# alch252 chain hand-off (after alch254: class finding for skipped Alchemy functions)

Done in alch254 (rename batch, one edit in config/symbol_addrs.txt):
- func_00138980 -> `igCharArrayMetaField::setDefault(int, char)` (setDefault__20igCharArrayMetaFieldFic),
  declared in include/alchemy/igCharArrayMetaField.h; func_0022C600 calls it through a cast field.
- func_001869F0 -> `igOsServices::vfunc7C(void*, int)` (vfunc7C__12igOsServicesFPvi): calls
  `vfunc50(1, address, size)` and returns D_0042B270. Slot 0x50 typed
  `igResult vfunc50(int mode, void* address, int size)` from func_00185FE0 (still asm).
- func_002247F0: local view `UnkListNode` (igNodeList* at 0x3C) in alchemy_1DDC30 - see the log.

Open targets, in order (all alchemy_1DDC30 unless noted)
1. func_0021CE00: `return obj->(list at 0x74)->_data[index]`. Its caller func_002098A0 (callback of
   meta D_00473010, which sorts just below igLightSet in the _Meta block) passes each child of an
   igGroup-like list at 0x1C with index 0. The element class is unknown; func_002098A0 adds
   D_00473020's word at 0x8 (a field offset?) to the result. Find the 0x74-list class first.
2. func_0022B160(this, a1, 8-byte a2): index = func_0022B3D0(this->0x20, a2); if
   this->vfunc84(index, a1) then func_0013A500(this->0x20, index, 1, &a2, 8). A hash-table insert
   shape; a2 is spilled with sd, so `long`/`s64` or an 8-byte key.
3. func_00225D90(this, float* v): copies v[0..3] to this+0x70..0x7C, then a stack {0,0,0,v[3]}
   (v[3] read twice) goes to this->0xCC's vfunc78. A plane/light setter; class unknown.
4. func_00205670: traversal callback; top of the igModelViewMatrixAttr stack (meta index at
   _Meta->0x8, stack table at 0x34->0x44 / 0x34->0x10) or NULL, then D_00473CA8->vfunc9C(a1, top),
   returns 0. Needs D_00473CA8's type.
5. func_0016C0D0 (alchemy_1169E0): a pool free-block merge with u16 sizes at -4/-2 and
   this->0x18 the last block; find the pool class from its callers.
6. Then build/tools-shared/worker_tools/alch250/cands2.py and metamap.py (alch252).

What worked: the hand-off rules in alch252's version still hold (inline const accessor, the last
declared local gets s0, `char* data = (char*)p->_default;` for addu order).
Avoid: same lists as handoff/alch239.md and handoff/alch241.md.
Rows: none new.
