# alchemy_1DDC30 hand-off (after alch386)
Scripts: `build/alch386/` (R set in apply.py, guard.py, log1.py, mkloop.py, mkmul.py, ins.py;
the other copies from alch383 still point at older worktrees). mkloop.py SRC DST FORM [HEAD]
rewrites the three `dir[i] *= D` triples of func_002127C0's draft; ins.py PATH LINE TEXT inserts
a text file after a line. try.sh writes its diff to `build/try/alchemy_1DDC30.chk`.

alch386
- func_002127C0 (cube-map texel read, 1096 bytes) exact and bare. Levers: C89 declarations
  `bpp, x, pixels, width, y, height` assigned in load order (integer registers), and a
  module-local `static inline void scaleVec3(float* v, const float& s)` for the three 0.5
  scales: the reference reloads the scale after each store and stops store-to-load forwarding,
  as the target. By value: 222 diff; written out: 157; a 3-pass loop is not unrolled (237).
  The `const float&` parameter is asked for a ruling (codegen evidence; three repeats).
- igVertexArrayHelper vfunc9C (0x22EF10) and vfunc7C (0x2320A0) take three arguments (a1, a2,
  a3) behind `Fv` placeholders: slot-signature gaps (vfunc9C in docs/proposed-names.md). Not
  written.
- igVertexArrayHelper vfunc54 (0x230D40, `(int, int)`) calls this->vfunc68 and this->vfunc5C
  (both wait for argument types) and igGeometryAttr slot 0x9C: blocked on those signatures.

- func_0020FF70 (group clear-and-draw callback, 1072 bytes) exact and bare, second build:
  plain C from m2c, view `UnkClearGroup`, `D_00473CC0` an igClearAttr, and func_0020FF60
  redefined `bool (igObject*, igCapabilityManager*)` (bytes unchanged). Its unknown class
  (an igGroup subclass) is still to be named.

Open targets, in order
1. igTransformSequence1_5 vfunc54 (0x22D8E0, 268 instr, 64-bit time math).
2. func_00209FF0 / func_0021E480 (296 each, data-stack pushes and many callees).
3. vfunc9C/vfunc7C after a rename batch; vfuncDC (slot 0xDC) likewise.

Skip: as the alch386 brief's Skip list, plus every function with a hard-functions row.
Rows to read: igVertexArrayHelper vfunc90, func_002132F0, func_0020AD20.
