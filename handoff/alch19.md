# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16 exact; alch50 unguarded 0xA8. Read `docs/matching-log.md` "## alch69" and "## alch65".

## Open targets, in order
1. Write-by-size continues. Copy `build/alch69/lsown.py`, `ts.sh`, `t/` (replace the lane name), refresh `targets.txt` with `t/targets.py 100000`, then `lsown.py 0 200`; drop the `func_0015F5D0` lines (igRef destructor copies) and `0x1C97D0`..`0x1C9810` (getMeta copies). The list is in address order: sort it by size yourself.
2. Quick ones with a known shape:
   - `vfunc420__15igVisualContextFv` (`0x19F450`, 112 bytes): `_customStates` list of lists, `(int index, unsigned int sub)`, the outer index compared signed, the inner unsigned; returns the element or 0, and the tail tests the element again (`bnez v0` then `v0 = 0`). Find a natural form before writing it.
   - igPsx2VertexArray1_1 0xD4 (`vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, already named): one miss (x/y locals then `0.5f * x`). Next: `igVec2f* out = ...` first, then `out->x = value->x * 0.5f;` (the target multiplies `x * c`), or the D8 form (copy, then `*= 0.5f`).
   - `vfunc350__15igVisualContextFv`, `vfunc10C__19igPsx2VisualContextFv`, `vfuncF8__19igPsx2VisualContextFv`, `vfunc64__19igPsx2VisualContextFv`: see alch65's notes in git history of this file (`git show 90559cf:handoff/alch19.md`).
   - igVertexArray2Helper slots still open: 0x54/0x60, 0x98/0x9C, 0xA4..0xB4, 0xD4/0xD8, 0xE0..: read each; the done ones (0x68-0xD0) show the cast and bounds-check form.
3. Skip: `func_001BD2E0` (row in `hard-functions.md`, three lanes), `func_001B0420` (empty `if`).
4. Larger converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840` (register numbering only, from alch58).
5. igPsx2VertexArray1_1 0xA0 (`0x1C5D90`, `NON_MATCHING`): its `hard-functions.md` row.

## What worked
- A generator script for a family (`build/alch69/gen1.py` writes `//== NAME` blocks), `t/put.py` to insert, `ts.sh BLOCKS [-v]` to score, `t/unput.py BLOCKS NAMES` to put the `INCLUDE_ASM` back.
- Signature renames in one script over `symbol_addrs.txt`, the unit and the header (`build/alch69/ren5.py`), then `configure.py --split` before scoring.
- Setters: `if (list->_count != 0 && index >= 0 && index < list->_count)` and per-component copies (a struct copy would use `lw`/`sw`).
- A meta compare whose `_Meta` load comes before the virtual call: write `T::_Meta == x->getMeta()`.
- `bool result = true; ... else result = false;` and the `func_00160B00` cast form from alch65.

## Avoid
- `getMeta` definitions outside `NON_MATCHING`; the instantiateVtable bodies (lane ivt4); inline copies (`__ct__11igMatrix44fFv`, the `lwc1`/`swc1` vec copies at `0x1A4CD0`, `0x1BE960`...); the `sw zero,0(a0)` igRef constructors at `0x1999A0`..; the static-list getters `0x1ADB90`..`0x1ADE70`.
- Never run gates while editing the unit.

## Half-done
Nothing uncommitted. No gate proposals.
