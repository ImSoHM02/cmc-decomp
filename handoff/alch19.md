# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21 exact; alch50 unguarded 0xA8. Read `docs/matching-log.md` "## alch58" and "## alch50".

## Open targets, in order
1. Write-by-size continues. `python build/<lane>/lsown.py 0 160` (copy `build/alch58/lsown.py`, refresh `targets.txt` with `t/targets.py 100000`). Left under 100 bytes: unowned getters `0x1AED90`..`0x1AEDF0` (need their class), `0x1999A0`..`0x199AD0` small constructors (class unknown), `func_001A4CD0`/`CF0`/`D20` (vec copies returning `this`), `func_001B1420`/`1480`/`14A0` (a byte reader with `_14` buffer, `_24` pos, `_28` size; class unknown), `func_001B01B0` (returns an `igRef` by hidden pointer).
2. One-line next tries, from alch58's misses (no rows): `vfuncAC__11igPsx2ImageFv` with one `int result = 1;` and `else result = 0;`; `func_001BD2E0` with `_alphaVal * 128.0f`; converters `func_001B8900`, `func_001B8460`, `func_001B8840` (register numbering only).
3. Larger converters `0x1B8370`..`0x1B87C0` (some take a 4th pointer: palette or alpha source).
4. igPsx2VertexArray1_1 0xA0 (`0x1C5D90`, `NON_MATCHING`, 2 words): its `hard-functions.md` row. Stop after one or two tries.
5. Callers of the vertex-data loops `0x1A8850`/`0x1A88C0` (alch50 list), igImage 0x54 (`0x19FC70`). Rows: `func_001A3680`, `func_001A8090`, `func_001A4030`.

## What worked
- Blocks file of `//== NAME` + C, `t/put.py` to insert, `ts.sh BLOCKS [-v]` to score, `t/unput.py BLOCKS` (alch58) to put the `INCLUDE_ASM` back on a miss.
- igPsx2VisualContext module setters: `extern "C" void f(igPsx2VisualContext* context, T x)` with `if (context->_field == x) D_counter++; context->_field = x;` then the GS call. `bool` parameters for `andi 0xFF` before a callee, `int` when compared with 1 unmasked.
- Pixel converters: `extern "C" (dst, src, count)`, `for (int i = 0; ...)`; `unsigned int` pixel locals or `u` masks for `srl`.
- MWCC numbers float locals in reverse definition order; per-channel `unsigned int` locals for colour packing.

## Avoid
- `getMeta` definitions outside `NON_MATCHING`; the instantiateVtable bodies (lane ivt4).
- Never run gates while editing the unit. No compound `$(...)`, no sed with a variable file name (the harness refuses it).

## Half-done
Nothing uncommitted. No gate proposals.
