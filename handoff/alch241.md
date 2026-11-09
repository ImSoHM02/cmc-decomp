# alch241 chain hand-off (after alch243; Alchemy volume in 18D5C0, 1911B0, 1C9820, 1DDC30, 238790)

List: `py -3 build/alch243/cands2.py 40` (alch241's script, copied; still skips the PS2 layer
`alchemy_23DC20`..`261EF0`: extend it before taking PS2-layer functions, read `handoff/ps2layer.md`).

Done in alch243 (exact, unguarded, 1DDC30): func_00203180, func_00219A10, func_00224760,
func_00226460. Row: func_001A3400 (docs/hard-functions.md, next to func_001A3680).

What worked
- Find the class from the caller: func_00219A80 passes (factory, map, name, igShader2*);
  igObjectStringMap helpers are func_001639A0 (find), func_00163C10 (remove at), func_001638B0 (add).
- Registry readers: rodata strings as `extern const char D_0043xxxx[];`, the value targets as
  plain `extern int` / `extern bool` (gp-relative bool comes out right), func_00166100 is the int
  variant of func_001668A0.
- Twins: func_00224760 (igGroup `_childList ? _count : 0` loop) copies func_00214250's count.

Open targets, in order
1. The PS2 layer's smallest unwritten functions (3.0.3, `-O4,s -sdatathreshold 1`).
2. func_002247F0: same loop as func_00224760 over an igNodeList at 0x3C (no NULL test) of an
   unnamed class (caller func_00224380: float at 0x44, objects at 0x74 slot 0x78, 0x98, 0x9C,
   0xC0, 0xC4); func_00225D90 (same class family: igVec4f at 0x70, object at 0xCC slot 0x78)
   - find the class first.
3. func_00205670 (traversal callback: top of the igModelViewMatrixAttr stack from
   `_attrStackIndexTable[meta->_id]`, then `D_00473CA8->vfunc9C(a1, top)`; needs D_00473CA8's type).
4. func_0021CE00 (`x->_x74->_data[i]`, caller func_002098A0), func_00220BB0 (`if (_x34)
   func_00220EE0(_x34, _x2C, t); func_002209F0(this)`, caller func_002087A0), func_0022B160
   (`_x20` field, func_0022B3D0, slot 0x84, func_0013A500): class not found.
5. func_001A3400 / func_001A3680: one switch-lowering question (`sltiu at` + `sllv` + mask).
6. func_001FCA40 row (igBitMask inline).
Avoid: func_001D9B10, func_00214CC0, igRef weak copies (func_001FEF30/FEFB0, func_002225D0,
func_00221600, func_00222650, func_00227E90, func_00238590..710), func_001B0420,
__ct__7igGroupFv (compiler-made weak ctor called from igCompiledGraph::instantiateVtable),
the igVec2f/3f/4f `operator=` weak copies, vfunc64__19igPsx2VisualContextFv (alch242).
Rows: docs/hard-functions.md func_001A3400, func_001A3680, func_001FCA40.
