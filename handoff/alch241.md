# alch241 hand-off (Alchemy volume in 18D5C0, 1911B0, 1C9820, 1DDC30, 238790)

List: `py -3 build/alch241/cands2.py 40` (alch239's script, copied), keep rows of these units.
After this lane: 6 under 20 instructions, 31 under 40 in these units (all of the rest were
looked at below or are igRef weak copies).

Done (exact, unguarded): func_0023DA10/20/30 (238790 registry thunks), func_001C4FA0 (1911B0),
func_00213E80, func_00226FE0, func_00202820, func_00228050 (1DDC30).
NON_MATCHING with a row: func_001FCA40 (scheduling only). Row: vfunc10C of igPsx2VisualContext.

What worked
- Declare locals without initialisers in the order that gives the target's registers, assign later
  (func_00228050, func_001FCA40).
- `if (order == 0) { return order; }` before the second test gave a `bnez` + `b` layout.
- Twins one function up (func_00202750 -> func_00202820): copy the shape, keep `extern "C"`.

Open targets, in order
1. func_001A3400 (1911B0, igImage format test): `func_001A3490(f) || <switch bit set 0x987FD5 from
   format 2> || f == TILED_DXT1_GAMECUBE`; s0 = 1/0 result; the middle is an inlined bool helper
   (a0/a1 nested). Find whether the original had a named format-class helper first.
2. vfunc64__19igPsx2VisualContextFv: really takes `igDriverDatabase*` (five func_0013C8F0 calls,
   indices 1..5, strings D_004355E8/F0/F8). Needs igContext::vfunc64's signature and a symbol
   rename (proposed: vfunc64__19igPsx2VisualContextFP16igDriverDatabase); batch with others.
3. func_0021CE00 (`_x74->_data[i]`), func_00220BB0 (`if (_x34) func_00220EE0(_x34, _x2C, a);
   func_002209F0(this)`), func_002247F0 (loop over `_x3C` list calling func_0022EA60),
   func_00203180, func_00225D90, func_00219A10: all need their class found first.
4. func_001FCA40 row: try an igBitMask bit-test inline if another user shows one.
Avoid: func_001D9B10 (VU0 macro code), func_00214CC0 (function-local static meta), the igRef
weak copies (func_001FEF30/FEFB0, func_002225D0, func_00221600, func_00238590..710),
func_001B0420 (empty `if`).
Rows: docs/hard-functions.md func_001FCA40, vfunc10C__19igPsx2VisualContextFv.
