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

Open targets, in order
1. func_0020FF70 (268 instr; called by func_0020B310 as `(b, a)`): a node callback. Shape
   from the m2c draft: list count at node 0x1C, `_x20 != 0 && !(f24 <= 1.0f)`, a once-only
   flag pair D_0046E7A4/D_0046EA68 set from func_0020FF60, visual context slots 0x2C0
   (colour out), 0x2CC (float), 0x8C(0x10); D_00473CC0 is an igClearAttr (`_color` 0x10,
   `_colorPacked = func_001DC8D0(&_color, 1)`, `_depth = f` (double, func_002A64A8 is the
   float-to-double helper), `_depthF = f`); then push/pop runs through func_00201D50/func_00201E30
   and func_002281D0 like func_00204750 (line ~9846) as the template. The node is an igGroup
   subclass (`_childList` 0x1C, bool 0x20, float 0x24, bool 0x40 cleared after func_0020FE20);
   traversal fields are igCommonTraversal's (0x20 caps, 0x34 stack, 0x3C vc, 0x44 sorter).
   func_0020FF60 is defined `int ()` returning 0 but the caller masks `& 0xFF`: give it
   `bool (node, igCapabilityManager*)` (check its bytes); the flags are gp-relative bytes.
2. igTransformSequence1_5 vfunc54 (0x22D8E0, 268 instr, 64-bit time math).
3. func_00209FF0 / func_0021E480 (296 each, data-stack pushes and many callees).
4. vfunc9C/vfunc7C after a rename batch; vfuncDC (slot 0xDC) likewise.

Skip: as the alch386 brief's Skip list, plus every function with a hard-functions row.
Rows to read: igVertexArrayHelper vfunc90, func_002132F0, func_0020AD20.
