# alch14 chain hand-off (alchemy_1DDC30), after alch22

Read `docs/matching-log.md` "## alch22" first. The four-row matrix default is in (func_00103A30 by value).

## Open targets, in order
1. **igObject::vfunc20 takes an argument.** igNode@20 (`func_002228E0`) passes `a1` to igObject's slot and tests it: `igObject::vfunc20(arg); if (!arg) { vfunc68(vfunc70(), true); }`. Its callers igShader@20, igLightSet@20, igTransform@20, igShader2@20 and the `j func_002228E0` thunks (igEnvironmentMapShader2, igLightStateSet, igPsx2EnvironmentMapShader) all wait on it. The one-line body `void igObject::vfunc20()` is in `alchemy_1169E0.c` (owned by alch20 while it ran): change it and `igObject.h` together.
2. **Misses read but not kept** (asm stands, no rows):
   - `0x22DD10` igTransformSequence1_5::vfunc74: `_keyframeTimeOffset + (vfunc94() ? vfuncD8(0) : 0)` is 23 lines against 21 (loads the offset before the branch). `vfunc78` with the same form is exact.
   - `0x20AC60`, `0x20ACC0`, `0x20B110` traversal applies: `s0`/`s1` swap (traversal in `s0` in the target).
   - `0x22AE40`, `0x22AEC0` igStringKey 54/58 (bool via `daddiu`; dynamic-cast shape). `0x2375B0` @40, `0x22B500` igTimeTransform1_5@9C (f12 vs f1, add order).
3. `instantiateVtable` (58): not read this lane.
4. By size: `lssm.py 1 128` (copied into `build/alch22/`, unit name adapted). Next easy ones: igGeometry 40/68/6C (`D_00473D78` field-offset reads), igSkeleton@60 (needs the "" string: own data), igShaderFactory@58 (returns `igRef<T>` by value), igCompileTraversal@58 (`igTraversal::vfunc58` takes an argument: its name `vfunc58__11igTraversalFv` would change).

## What worked
- `try1.sh hN.c hN.decl` from `clean.c`, `t/sig.py hN.sig`, then `autofix.py`; `fixh1.py` adds `extern "C"` to free functions.
- `if (list->_count && index >= 0 && index < list->_count)` (no count local) is exact for the bounded setters.
- `switch` cases in ascending source order give the target's descending compare chain.

## Avoid
- **Score every edit before the gates.** A change made after `chk.py` (vfunc74) broke the SHA-1; `cmp -l build/SLUS_209.40 orig/SLUS_209.40` finds the address (file offset - 0x80 + 0x100000).
- Naming a function that stays `INCLUDE_ASM`: change its `INCLUDE_ASM` line too, and after the split moves its `.s` to `asm/matchings/`, move it back to `nonmatchings`.
- Changing a slot's signature renames existing bodies: update their mangled names in `config/symbol_addrs.txt` (done for igShader2 94, igShaderProcessor 5C, igEnvironmentMapShader2/igPsx2EnvironmentMapShader B0).

## Half-done
Nothing uncommitted. Gate proposal: `handoff/alch22-gate-proposals.txt` (func_002D4DB0 new fingerprint).
