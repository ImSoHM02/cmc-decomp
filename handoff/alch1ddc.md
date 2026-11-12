# alchemy_1DDC30 hand-off (after alch381)
Scripts: `build/alch381/` (from alch378; set `R` in each): apply.py, guard.py, unguard.py,
regard.py UNIT BLOCKS; mkb.py, nest.py as before; log1.py PATH TEXT (appends a text file to a doc);
seq.py ASM (lists each func_00161B00 call as `list <- item`, with branches and slot calls between:
the fastest way to read the attribute-list builders); gen790.py/genbe0.py (block generators).
try.sh writes its side-by-side diff (ours | target) to `build/try/alchemy_1DDC30.chk`.

alch381
- func_00235FC0, func_00236790, func_00236BE0 (igPsx2EnvironmentMapShader pass builders, 1052,
  1096, 1332 bytes) exact on the first build each from func_002363E0's template. The append
  order, not a pattern, decides each; `field = igRef<T>(create, igTakeOver);` and a block-scoped
  `igRef<igTextureBindAttr> bind(..., igTakeOver)` matched as written.
- func_002211F0 (fade geometry LOD step) not written: igIndexArray slot 0x5C is called with
  (0, 0, -1) and slot 0x64 with (data, 0, 0, -1); the header's signatures are shorter and the
  mangled names fixed (docs/proposed-names.md, alch381). Waits for the rename batch.

Open targets, in order
1. func_0020E070 / func_0020FF70 (twins, 268 instructions each; read, not written). Shape of
   0x20E070 (self in s5, a1 other): set = other->_34->_14 (an object list, searched by an
   inline find with a frame copy of the key, -1 when absent). self->_34 mode 0: walk self->_20,
   removeAt(i) (func_0013AA20) each item found in set, else i++; mode 1: from the end, remove
   the last while it is found, stop at the first not found. Then for i < count (saved before
   the loop): item = _20[i]; skip unless found in set; append &_20->_data[i] to self->_38 (inline
   append, func_0013A480 grows); if item->getMeta() != igLightStateAttr::_Meta, look in self->_40
   for an entry with func_00160750(entry, item) true: set _20[i] = entry (inline bounds-checked
   set), append entry to self->_3C, done. Not found (or a light state attr): copy =
   func_00160A90(item, 0); _20[i] = copy; append copy to _3C; func_00161B00(self->_40, copy);
   release copy (igRef with igTakeOver). Find the class from func_0020EA50, its caller.
2. cands_range 100..500 smallest first after these: vfuncDC/vfunc54 of igTransformSequence1_5,
   func_002127C0, vfunc9C of igVertexArrayHelper, func_00209FF0, func_0021E480.
3. vfunc90 row, func_002132F0 row (as alch378's hand-off).

Skip: as the alch381 brief's Skip list (colouring rows, FP rows, data placement, argument types),
plus func_002211F0 until igIndexArray 0x5C/0x64 get their argument lists.
Rows to read: igVertexArrayHelper vfunc90, func_002132F0, func_0020AD20.
