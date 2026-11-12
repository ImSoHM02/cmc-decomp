# rename39 hand-off

Base 22f62fef. Slot batch applied in one split, full build byte-identical.

Applied (symbol_addrs, headers with `/* hand: rename39 */`):
- igVertexArrayHelper 0x54 `(igGeometry* geometry, int limit)`, 0x58 `(igGeometry* geometry)` (its exact
  body passes its argument to 0x54), 0x5C `(igGeometryAttr*, igUnsignedIntList*)`,
  0x68 `(igGeometryAttr*, igGeometryAttr*, igUnsignedIntList*)`; all void.
- igIGBFile 0x68 `int (const char* fileName)` (`vfunc68__9igIGBFileFPCc`).
- `func_0022BAE0` returns `unsigned int` (exact).
- Not applied: igVertexArrayHelper 0x6C's list type (no body shows it; caller passes 0).

Exact and bare (alchemy_1DDC30): igVertexArrayHelper `vfunc54` (820 bytes), `vfunc5C` (708 bytes).
- Levers: `int length = attr->getPrimLength(j); if (length - 2 < limit)` (signed slt; getPrimLength is
  unsigned); work nested in `if (primType == STRIP && !attr->_indexArray) {...}`, not early returns.

Guarded:
- igVertexArrayHelper `vfunc68` at 21 (block build/rename39/h68a.txt). Next: one variable for
  `old`/`dst` (`dst *= 3`), one change at a time; then frame-slot order and `k + first`.
- igTransformSequence1_5 `vfunc54` at 12 (s1/s5 list/last swap). The `(unsigned int)` cast is gone;
  `(int)cycles & 1` still needs a ruling. Duration local made it worse (226).

Open targets, in order:
1. igIGBFile `vfunc68` (alchemy_1169E0, 0x148660; calls func_00146B20(this, fileName), returns _count or 0).
2. igVertexArrayHelper `vfunc68` row (above).
3. igTransformSequence1_5 vfunc60 (0x22E2D0) / vfunc68 (0x22DDD0) from vfunc54's shape.
4. `func_00209FF0`, `func_0021E480` (alchemy_1DDC30).

Scripts: build/rename39/ (rename39.py, rename39b.py, docs39.py, nest5c.py, h54*.txt, h5c*.txt, h68*.txt, s54*.txt).
Rows to read: igVertexArrayHelper vfunc68, igTransformSequence1_5 vfunc54.
Log: docs/matching-log.md `## rename39`.
