# rename38 hand-off

Base 329b450e. Slot batch applied in one split, full build byte-identical.

Applied (symbol_addrs, headers with `/* hand: rename38 */`, alchemy_1169E0's igNamedPoolTable class):
- igTransformSequence1_5 0xDC `(int channel, int mode)` (`...Fii`; base pure slot too).
- igVertexArrayHelper 0x9C `(igVertexArray* src, igVertexArray* dst, int index0, int index1, int dstIndex,
  unsigned int* format, float t)` (`...FP13igVertexArrayP13igVertexArrayiiiPUif`; six arguments and f12, not three)
  and 0x7C `(igGeometryAttr* attr, unsigned int* format, unsigned int* other)` (`...FP14igGeometryAttrPUiPUi`).
- igNamedPoolTable 0x88 `igResult (int, igMemoryPoolInfo*)` (was func_00154A70, still exact as a member);
  0x8C `igResult (int index, igMemoryPoolInfo* info, int apply)` (was func_00155180, body not written).
- igCallStackTracer 0x68 header names `offset`/`line`.

Exact and bare (alchemy_1DDC30): igTransformSequence1_5 `vfuncDC` (1060 bytes), igVertexArrayHelper `vfunc9C` (1136 bytes).
- vfuncDC levers: `mode < 3U`, case 2 `mode <= 1U || mode == 3` (`< 2U` gives v1 + nop), cases 1, 2, 4, 8.
- vfunc9C: `0.1f` literal (pooled D_0046E700), `1.0f / sqrtf(...)`, colour lerp in unsigned int.

Guarded: igVertexArrayHelper `vfunc7C` at 49 diff (row in docs/hard-functions.md, next to vfunc90's row).
- Kept block: build/rename38/v7c3.txt. Unit-local IG_MIN/IG_MAX macros (alch210) now in alchemy_1DDC30 too,
  inside the guarded block.
- Worked: `IG_MAX(IG_MIN(cur, oth), fmt)`; `merged` declared before `common` (frame slots).
- Left: the target re-reads the frame copy of `current` (slot 0x5C's result); same pattern as vfunc90's colour7 lead.

Open targets, in order:
1. igVertexArrayHelper `vfunc54` (calls this->vfunc68/5C; their argument types may still be missing).
2. `func_00209FF0`, `func_0021E480` (alchemy_1DDC30, 296 instructions each).
3. igNamedPoolTable `vfunc8C` body (alchemy_1169E0, 0x155180; m2c draft in alchemy_152910).
4. vfunc7C / vfunc90 frame re-read (colour7 lead).

Scripts: build/rename38/ (rename38.py, docs38.py, hb38.py, c2.py, v7swap.py, dc*.txt, v9c*.txt, v7c*.txt).
Log: docs/matching-log.md `## rename38`.
