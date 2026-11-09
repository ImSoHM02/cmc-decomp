# sig28 hand-off (signature lane, from 15b783f)

## Done
- The 0x48-byte records of alchemy_25BE10 are GS memory blocks: `Ps2Thread` renamed `Ps2VramBlock`
  (func_0025FE20 allocates them for textures and frame buffers, func_00260590 frees and merges them).
  ps2layer.h declares func_0025FE20, func_00260590, func_0025EEE0(Ps2VramBlock*), func_00260450,
  func_00240860 (returns the block), func_00240CE0. 1911B0's `_frameBufferTexture[3]` (hand line in
  igPsx2VisualContext.h), igPsx2TexEntry `_48`/`_4C` and 23DC20's Ps2ListNode `_0C` hold
  `Ps2VramBlock*`; the four casts are gone.
- `D_003FCC40` (volatile int), `D_0047D550` (volatile int), `D_0047D590` (unsigned int) declared once
  in ps2layer.h; 261EF0 includes it. Build byte-identical, no score change.

## Open, in order
1. `D_0047C420` (six views). The users read the same GS register slots with different layouts:
   0x138/0x140/0x150/0x158 as ushort/char bitfields (23DC20) and as int pairs (251940); 0x160 as
   s64/int/short union (25BE10), a byte at 0x163 (241750) and an int pair (251940); 0x88/0x90 as
   shorts (241750, 251940) and the union (25BE10). One type needs a union per 8-byte register
   (members: s64, int[2], short[4], unsigned char[8], the bitfield structs each unit uses) and the
   accesses respelled; keep each unit's bitfield storage type (char vs short changes codegen).
   Not started beyond this survey.
2. `func_00312240`: `igVec4f func_00312240(const igVec4f*)` breaks the build. In 32B1C0's
   func_0032B480 (exact) the returned igVec4f goes to a temporary at the top of the frame (0xB0)
   instead of the first local (0x50): igVec4f has user ctors and operator=, so no in-place return.
   Tried `result = f(&v)`, `igVec4f result = f(&v)`, `return f(&v).y`: all the same 16-byte shift.
   36DCC0's guarded func_0036E510 with `*angles = func_00312240(angles)` scored worse and gave
   2 WARN. Next: a POD return type (a game vector struct with x, y, z, w and no ctors) declared in
   orient.h, or leave the two local declarations; needs an orchestrator call on the type.
3. sig24 items 3-4 unchanged.

## Avoid
- Shell loops and heredocs (the guard); edits during setup.

## Scripts (build/sig28/)
- apply1..5.py (edits), fncmp.py (sig27's, normalises immediates: it misses stack-offset diffs),
  fnraw.py (one function with immediates), unitdiff.py, elfdiff.py (differing byte runs of the ELF).
