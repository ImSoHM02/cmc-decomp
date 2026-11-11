# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: build/alch316/rc.txt
(instruction counts). Copy the .py/.txt tools from worker_tools/alch322 (apply.py, guard.py: set R; the
newer scripts find the worktree themselves). PS2 layer 23DC20..261EF0 is out.

alch322 (log "## alch322"): rename batch applied (slots 0x1E0/0xBC/0x438 of igVisualContext,
igVertexArray2Helper 0xA8/0xE0, igImage 0xA0, igVertexArray2 0x54, igVertexStream 0x60).
Exact: igPsx2VisualContext::vfunc1E0, igVertexArray2Helper::vfuncA8 and vfuncE0.
vfuncE0's set-9 `if ((unsigned char)(list ? 1 : 2)) {...} else {...}` waits on a ruling.

Open targets, in order
1. igPsx2VisualContext::vfuncBC (188, now typed `(int index, int* handle)`), vfunc438 (208, typed
   `igVertexArray* (igVertexArray* source)`; igVisualContext::vfunc438 is its larger twin).
2. func_001B05C0 (200), igPsx2ImageConvert::vfunc58 (200), func_001D43A0 (200), igImage::vfunc7C
   (212), then on up rc.txt. igPsx2Image::vfuncA0 (typed `bool (IG_GFX_TEXTURE_FORMAT, igImage*)`).
3. func_001C7750 (guarded, casts gone; row: switch order), func_001B6630 (row: alch322 added the
   unsigned-index try, 108), vfunc110.

What worked
- A module-local `static inline` helper used twice keeps a join block the target has where an
  if/else chain gets its branches chained (vfunc1E0's `firstChannel`).
- `bits = f(...); bits += alpha;` rather than `f(...) + alpha` for the addu operand order.
- Element copy then `v[component] = value` then write-back (igVec4f now has operator[]).
- Switch cases in source order = reverse of the compare order (1, 2, 8, 4, 0x10).

Avoid / dropped
- func_002603E0 pointer parameter: needs Ps2VramBlock::_30 retyped in ps2layer.h (PS2 layer).
- func_001BF7D0 packet as int: callee passes it on to func_00244690(short*), so a cast stays.
- Heredocs, `python -`, multi-step shell chains.
Skip: as alch319's hand-off and the alch322 brief's Skip list.
