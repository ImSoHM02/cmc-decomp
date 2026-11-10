# alch252 chain hand-off (after alch255: class finding for skipped Alchemy functions)

Done in alch255 (exact and unguarded, local views listed in docs/proposed-names.md):
- func_0016C0D0 (UnkStringChunk / UnkStringBlockHeader, alchemy_1169E0).
- func_0021CE00 (UnkSelectNode, igObjectList* at 0x74).
- func_00225D90 (UnkColorNode: igVec4f at 0x70 by struct assignment, igColorAttr* at 0xCC,
  `setColor(igVec4f(0.0f, 0.0f, 0.0f, v->w))`).

Open targets, in order (all alchemy_1DDC30)
1. func_00205670: callback set by func_00205700 (the node callback func_0020ACC0, table index 11,
   meta D_00473560; it sorts between igCommonTraversal and igCamera in the _Meta block, so an
   igC... class with no header yet). func_00205700 stores its node in D_00473CA8; node fields 0x20
   (pointer whose 0xC is an igTextureAttr*) and 0x24. 0x205670(traversal, a1) calls
   D_00473CA8->slot 0x9C(a1, top igModelViewMatrixAttr or NULL) with a1 passed through, returns 0.
   Needs a class with a declared slot 0x9C: find the vtable of D_00473560's class (its
   instantiate/getMeta in symbol_addrs) before writing; an invented view would need placeholder
   virtuals up to 0x9C, which is not worth it.
2. func_0022B160(this, a1, long time): index = func_0022B3D0(this->0x20, time) (a binary search over a
   sorted igLongList); if this->vfunc84(index, a1) then func_0013A500(list, index, 1, &time, 8). Code
   sits between igStringKey (0x22AEB0) and igTimeTransform1_5 (0x22B500); called from game
   func_003147C0 copying a time from another object of the same class. Find the class (time-keyed
   key list) and its slot 0x84 signature first.
3. Then `py -3 build/alch255/cands2.py 40` and metamap.py (copies of alch250/alch252 scripts).

What worked: local views as unit-local structs when no class turns up; struct copy of igVec4f
gives lwc1/swc1 pairs; `char*` block pointers with a header struct at `block - 4`.
Avoid: same lists as handoff/alch239.md and handoff/alch241.md.
Rows: none new.
