# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21 exact; alch50 unguarded 0xA8. Read `docs/matching-log.md` "## alch65" and "## alch61".

## Open targets, in order
1. Write-by-size continues. Copy `build/alch65/lsown.py`, `ts.sh`, `t/` (replace the lane name), refresh `targets.txt` with `t/targets.py 100000`, then `lsown.py 0 200`; drop the `func_0015F5D0` lines (igRef destructor copies) and `0x1C97D0`..`0x1C9810` (getMeta copies).
2. Quick ones with a known shape:
   - `vfuncC8__20igVertexArray2HelperFv`: as alch65's 0x70/0x7C/0x88/0x94 (kind 9, `igFloatList`, `float*` return, index * 4); rename to `...Fi` in `symbol_addrs.txt`, the `INCLUDE_ASM` and the header, then a full build re-splits before `chk.py` finds it. The other helper slots (0x74, 0x78, 0x80...) are probably the same with other kinds and list types: read each.
   - `vfunc420__15igVisualContextFv` (`_customStates` list of lists, `(int, unsigned int)` returns the element or 0) and `vfunc350__15igVisualContextFv` (`func_001DB2E0(&tmp, &_viewMatrixInverse, &_viewMatrixHint)` when `_viewMatrixDirty`, then `func_001D9F90(out, &_viewMatrixInverse)`; the 4-byte stack temp at sp+0x3C is unexplained).
   - `vfunc10C__19igPsx2VisualContextFv`: returns by hidden pointer a 4-byte struct zeroed then set to `_vMask` (needs a type; none exists).
   - `vfuncF8__19igPsx2VisualContextFv`: colour setter (`func_001DC8D0`, counter `D_00471F10` as `s64`, then `func_0024CF30(_currentColor)`); the compare is `(cur == rgb) | alpha`, odd: read it whole.
   - `vfunc64__19igPsx2VisualContextFv`: five `func_0013C8F0(a1, i, D_004355E8/F0/F8)` calls, but slot 0x64 is an igContext placeholder: check subclasses before changing it.
3. Misses (no rows): `func_001BD2E0` (alch61 and alch65): both operand orders and a `float` local give `$f0`/`$f1` swapped; the target loads the field into `$f1` before the constant into `$f0`. Next: the constant as a typed `const float` local or a different expression shape (`value * 128.0f` cast through `int` before?).
4. Larger converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840` (register numbering only, from alch58).
5. igPsx2VertexArray1_1 0xA0 (`0x1C5D90`, `NON_MATCHING`): its `hard-functions.md` row.

## What worked
- Blocks file of `//== NAME` + C, `t/put.py` to insert, `ts.sh BLOCKS [-v]` to score, `t/unput.py BLOCKS NAMES` to put the `INCLUDE_ASM` back.
- Renames: write a small Python script (the harness refuses `sed` in a loop); see `build/alch65/ren4.py`.
- `bool result = true; if ... else if ... else result = false; return result;` for a `daddiu` 1 set before the compares.
- Dynamic casts via `func_00160B00` as `if (data && func_00160B00(data, T::_Meta)) list = (T*)data; else list = NULL;`.

## Avoid
- `getMeta` definitions outside `NON_MATCHING`; the instantiateVtable bodies (lane ivt4); inline copies (`__ct__11igMatrix44fFv`, the `lwc1`/`swc1` vec copies at `0x1A4CD0`, `0x1BE960`...); the `sw zero,0(a0)` igRef constructors at `0x1999A0`..; the static-list getters `0x1ADB90`..`0x1ADE70` (function-local statics would move `.bss`); `func_001B0420` (an empty `if`).
- Never run gates while editing the unit.

## Half-done
Nothing uncommitted. No gate proposals.
