# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch48 (8 exact, 1 more behind `NON_MATCHING`). Earlier items of this chain are in this file's git history (`00013fc`, alch35's version before `3521304`).

## Open targets, in order
1. **By size**: `build/alch48/t/targets.py 100000 > build/alch48/targets.txt`, then `build/alch48/lsown.py 8 200`. Next small ones: `0x1D90E0`/`0x1D9160` (deleting destructors of a class holding one `igRef` at 0: find the class first), `0x1D6190` (sphere test against `D_0046E6A4`), `0x1D6A40` (ray from two points, `sqrt.s`), `0x1D80B0`/`0x1D7F90`/`0x1D81A0`/`0x1D8250` (skinning loops; the pointers they sit in are now declared with empty parameter lists: read their arguments and fix the declarations). Leave the template tail `0x1DD7C0`-`0x1DDC00`.
2. **Box/sphere against plane** `0x1D4A20`, `0x1D71A0` (row "box and sphere against plane"): retype `igIntersectionFunction` and `func_001D9710` to return `int`, check that `0x1D9710` and `0x1D3FB0` stay exact, then `? true : false`.
3. **Sphere FP registers** `0x1D7010`, `0x1D7310`, `0x1D74A0`, and `0x1D66B0` (row "sphere functions").
4. **Weighted adds** `0x1C9EF0`, `0x1C9F40`, `0x1CA770`, `0x1CA4D0`, `0x1CC640`, `0x1CAB20` (row "weighted adds").
5. `.lit4` literals of `arkRegisterFields__7igAABoxFv` and `func_001D5060` (tool lane, see alch35's log).

## What worked
- Uninitialised stack matrices: matrix1's raw `float t[4][4]` local passed as `(igMatrix44f*)t` (a local `igMatrix44f` calls the identity constructor).
- Unit rodata constants as `extern const float D_xxx[N]`: objdiff resolves `D+4` to the next label.
- Function-table callbacks in the typedef's signature with downcast locals (alch35).

## Avoid
- `igVec3f` helpers in `igTypes.h` for the sphere tests: `distanceSquared` swaps x/y, `operator-` spills to the stack. Reverted; watch other units if you try again.
- Gates while editing the unit; `getMeta` in C outside `NON_MATCHING`.

## Scripts (`build/alch48/`)
`try1.sh BLOCKS DECL` (from `clean.c`; refresh `clean.c` after each commit), `try2.sh` (same, but first un-guards the blocks' `NON_MATCHING` bodies with `ung.py`), `t/chk.py`, `t/put.py` (`#nm` line guards a block), `docs48.py`.

## Half-done
Nothing uncommitted. Gate proposal: `handoff/alch48-gate-proposals.txt` (`func_001D66B0`).
