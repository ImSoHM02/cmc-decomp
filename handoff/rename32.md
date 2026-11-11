# rename32 hand-off

Branch head: rename32 lane (renames, two exact bodies, docs). Full build byte-identical.

Open targets, in order
1. igCommonTraversal::vfunc68 (alchemy_1DDC30, 0x207990, 200 instructions). Signature now
   `void vfunc68(igVisualContext* context)`. Blocker: with a NULL context it creates
   igGenericAttrDefaultManager / igGenericCapabilityManager into `_defaultManager` (0x24) and
   `_capabilityManager` (0x20), igRef fields of the base types, releasing the old one after the pool
   argument and before the creating call; `igRef<T>::instantiate` only makes `T`. Needs a ruling on
   a subclass form (for example a template `instantiate<U>(pool)`). The non-NULL arm builds
   igVisualContextAttrDefaultManager / igVisualContextCapabilityManager in
   `igRef<...> m(X::instantiateFromPool(func_00160E30(this)), igTakeOver)` locals, sets
   `m->_visualContext = context`, assigns the field; then `func_002078B0(this, _defaultManager,
   _capabilityManager)` when anything was built.
2. igElfFile::vfunc58 (0x17F800) and vfunc68 (0x17FF60) bodies (alch356, alch359 rows).
3. igVertexArrayHelper slot 0x6C rename: needs evidence of the list's element type (int vs unsigned);
   the one caller (vfuncA8) passes 0.

What worked
- MWCC 3.0b52 emits a switch's compare chain last case label first: write the labels in the
  reverse of the target's compare order (igImage::vfunc80).
- `get(index * 2)` written each time instead of a `k` local (igTransformSequence1_5::vfunc8C).
- igQuaternionf has no user copy constructor: the implicit copy loads four floats then stores;
  the target's interleaved copy came from a field-by-field copy (flagged for a ruling).

Rows to read: `## rename32` in docs/matching-log.md; func_00201120 row in docs/hard-functions.md.
