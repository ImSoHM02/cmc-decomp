# igref3 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## igref3"; hard-functions rows `vfunc74__15igVisualContextFv`, `func_001C8C30`.

## What the original's igRef looks like
- Constructors: `igRef()`, counting `igRef(T*)`, taking `igRef(T*, igTakeReference)`, copy.
- Two tag spellings at take-over sites: `igTakeReference()` (3.0b52 zero byte in the creating
  call's delay slot) and the declared `igTakeOver` object (no byte). Pick by the target's byte.
- A member set from a created object: `m = igRef<T>(T::instantiateFromPool(pool), igTakeOver);`
  (temp takes over, `operator=(const igRef&)` counts, releases old, stores, temp released).
- Release, create, store uncounted: `ref.instantiate(pool)` (igref2).

## Done here
vfunc4C, vfunc98, vfunc94 of igGeometryAttr1_5 (alchemy_1027D0), func_00226F10 (alchemy_1DDC30).

## Open targets, in order
0. `build/igref3/scan.py UNIT` over the other Alchemy units: tagless take-overs to write.
1. `func_00146750` (alchemy_1169E0, other lane's unit): igref2's probe body with `igTakeOver`.
2. `igShaderFactory::vfunc54` (`0x226DE0`): needs a rename to take an argument (orchestrator);
   body sketched in the log.
3. `vfunc74__15igVisualContextFv`: 21 diffs, s-register colouring only.
4. `func_001C8C30`: zero byte before `instantiate`'s release; no header member gives it.

## Avoid
- `_ref.~igRef()` for a release without store (adds a `this+off` test); write
  `if (_ref) igRef<T>::release(_ref);`.
- Swapping every `igTakeReference()` for `igTakeOver` blindly: check the target for the byte.

## Scripts
`build/igref3/sh.sh UNIT NAME`, `tagscan.py`, `docs.py`.
