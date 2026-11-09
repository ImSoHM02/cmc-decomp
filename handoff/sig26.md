# Hand-off: sig26 (PS2-layer declarations in ps2layer.h)

Merge sig26's last commit. Read `docs/matching-log.md` "## sig26".

## Done
- In `include/alchemy/ps2layer.h` (local declarations removed from every unit; 251940 and 25BE10 include it now):
  `func_0023F750(void*, void*, float*, unsigned char*, int weightCount)` (an `unsigned char` count adds an `andi`
  in the body; its five globals are typed now), `func_0023FE00(void* data, int count)` (`D_004743C0` is `void*`),
  `func_0025BD00(unsigned int)`, `func_00260E50(unsigned int*)`, `func_002614B0(int)`,
  `func_0023F310(int on, const igVec4f* color)` (body reads `color->x..w`; `struct igVec4f;` forward-declared),
  `func_0024E6D0(int, void* light)` / `func_0024E780(int, void* record)` (bodies open with a cast local to the
  unit's `Ps2Res`/`Ps2Res2`), `func_0024E740(const igVec4f*)`, `func_00258E80(int id, void* arg)` (asm body).
- `func_0015EC00(igNamedObject*, const char*)` in `igNamedObject.h` (every caller passes a subclass; 1169E0's
  `_object84` field is `igNamedObject*`); `func_0018BD90`/`func_0018BDD0` in `igMemoryPool.h`.
- Caller cast (for a ruling): the guarded `func_001C8800` (1911B0) passes `(unsigned char)((*format & 0xF0) >> 4)` to
  `func_0023F750`; the original caller has an `andi 0xff` there, the body none (99.97% kept; a local `unsigned char`
  gave 96.86%). Declaring `func_0023FCC0` with `int` too made 1C8800 97.58% plus a WARN: reverted, open.

## Open, in order
0. `func_0023FCC0`: body `(int p, int type, int arg)`, 1911B0 `(unsigned int, unsigned char, void*, int)`; one
   `int` declaration costs guarded func_001C8800 (see Done). Try `unsigned char type` in the body (check for an andi).
1. `func_00246400`: body `(int a, int b)` fills a 10-slot table `D_0047A870`; 241750 passes `(int (*)(), void*)`,
   25BE10 `(int (*)(s64), char* name)`. Check the slot struct's users and the callbacks' real signature
   (`func_00246380`, `func_00246460`, `func_00246480`), then declare one type.
2. `func_0024D4D0` (asm): 241750 `Ps2Pair*`, 246400 `int*`, 25BE10 `Ps2GsReg*`. Read the asm for the element
   layout and define one shared struct in ps2layer.h.
3. `func_0025EEE0` (`s64 (s64*)` body in 25BE10) and `func_00260450` (`Ps2Thread*` body): 1911B0 declares them
   `(unsigned int texture)`. Check the 1911B0 call sites: the symbols or the 1911B0 names may be wrong.
4. `func_00260E70`: body `u64*`, 1169E0's `igPsx2LongTimer::vfunc8C` passes `long*` (check long's size here).
5. Data: `D_0047C420` (six struct views: 1911B0 Ps2UnitState, 23DC20/246400 Ps2DrawCtx, 241750 Ps2DrawRegs,
   251940 Ps2DrawFrame, 25BE10 Ps2DrawMode), `D_003FCC40` (int / volatile int), `D_0047D550` (volatile int / int),
   `D_0047D590` (unsigned int / int). `volatile` changes codegen: check each unit's loads before unifying.
6. sig25 open items 2-3 (`func_00312240`, sig24 items 3-4).

## Avoid
- Edits during `tools/lane/setup.sh`; shell loops and heredocs (the guard).
- Scripts: `build/sig26/fncmp.py unit [func...]` (per-function instruction diff of build/src vs build/expected,
  branch targets ignored), `build/sig26/apply1.py`..`apply3.py` (the edits, as examples).
