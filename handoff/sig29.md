# sig29 hand-off (signature lane, from 8f0f79c)

## Done
- `func_00312240`: one declaration in `include/game/orient.h`, `void (igVec4f* out, const igVec4f* direction)`
  (out parameter, not a returned struct: 36DCC0's original passes `angles` as both a0 and a1 with no
  copy; `*angles = f(angles)` with a POD return compiles a temporary at sp+688 and a copy, 89.19% ->
  84.03% and a WARN). 32B1C0's `func_0032B480` stays exact with `igVec4f result, v` and
  `func_00312240(&result, &v)`; 36DCC0's guarded `func_0036E510` takes `igVec4f* angles` (no C
  callers) and its local `func_001DD370` writes an `igVec4f*`. No new vector type was needed.
- `vfunc190__17igArenaMemoryPoolFv` exact: `D_00470B60->vfunc30()` through a local
  `class igOsServices` (placeholder virtuals 0x08..0x30) in alchemy_1169E0.
- game-engine.md 2.9: the 0x48-byte records, `0x260450` and `0x25C070` lines now say GS memory blocks.

## Open, in order
1. `D_0047C420` (pointer to a 0x1C0-byte record; base array `D_0047A9E0`). Not unified. Layout table:
   - 0x088/0x090: 241750 `short _88,_8C,_90,_94`; 251940 `Ps2RegShort4 _088,_090`; 25BE10 `Ps2GsReg _088,_090`.
   - 0x110/0x118: 23DC20 uchar 2-bit fields (+ uchar at 0x114/0x11C); others pad.
   - 0x120: 23DC20 and 246400 both `s64 _120` (agree).
   - 0x130/0x148: 23DC20 uchar bit 0; others pad.
   - 0x138/0x140: 23DC20 ushort bitfields (1,3,8,2,1 + bit 15); 251940 `Ps2RegPair`.
   - 0x150/0x158: 23DC20 uchar bit 0; 251940 `Ps2RegPair`.
   - 0x160..0x178: 25BE10 `Ps2GsReg` x4; 251940 `Ps2RegPair` x4 (+0x100/0x108, 0x1A8/0x1AC its own);
     241750 bytes at 0x163 and 0x173.
   - 0x034..0x0DC: 25BE10 only (bitfields); 0x0E0..0x0E2: 23DC20 only. 1911B0 treats it as opaque.
   Conflicts by name: `_088`/`_090` (251940 vs 25BE10 types). One type needs respelling of those
   accesses at least; anonymous unions holding each unit's members could keep the other spellings,
   but anonymous structs inside them need a compiler probe and a ruling. Ask the orchestrator first.
2. `igArenaMemoryPool.h` still says `vfunc190` is a placeholder (left alone: alchemy lanes edit it).
3. sig24 items 3-4 unchanged.

## Avoid
- Shell loops and heredocs (the guard); returning a struct from `func_00312240`.

## Scripts (build/sig29/)
- apply1..5.py (edits), fnraw.py (build/src), fnbase.py (build/objdiff base objects: guarded
  NON_MATCHING bodies), structs.py (prints a unit's struct definition), unitdiff.py, elfdiff.py.
