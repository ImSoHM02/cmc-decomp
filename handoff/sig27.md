# sig27 hand-off (signature lane, from d133065)

## Done
- ps2layer.h declares func_0023FCC0, func_00246400, func_0024D4D0, func_0025EEE0, func_00260450,
  func_00260E70 once (types and reasons in docs/matching-log.md "## sig27").
- func_001B40C0 exact and unguarded (the long -> s64 return of func_0025EEE0 fixed its registers).
- Caller casts listed in the log for a ruling (1911B0: one (unsigned char), four handle casts).

## Open, in order
1. Data: `D_0047C420` (six struct views: 1911B0 Ps2UnitState, 23DC20/246400 Ps2DrawCtx, 241750
   Ps2DrawRegs, 251940 Ps2DrawFrame, 25BE10 Ps2DrawMode), `D_003FCC40` (int / volatile int),
   `D_0047D550` (volatile int / int), `D_0047D590` (unsigned int / int). `volatile` changes
   codegen: check each unit's loads before unifying (not started).
2. 1911B0 holds frame-buffer texture records as `unsigned int` (`_frameBufferTexture[]`,
   igPsx2TexEntry `_48`/`_4C`, `func_00260590(unsigned int)`, `func_00240860` returning int); a
   pointer type there would drop the casts. `Ps2Thread` (25BE10) may be misnamed: 1911B0 passes
   type-3 texture entries' handles to func_00260450.
3. sig25 open items 2-3 (`func_00312240`, sig24 items 3-4).

## Avoid
- Edits during tools/lane/setup.sh; shell loops and heredocs (the guard).
- `unsigned char` parameters in PS2-layer bodies: they add an `andi`; the callers cast instead.

## Scripts
- build/sig27/better.py (score changes start -> now), build/sig27/fncmp.py, apply1..6.py.
