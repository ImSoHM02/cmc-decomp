# alch14 hand-off (alchemy_1DDC30)

Done: 57 functions exact, no misses left in the source. Gate clean, 5128 -> 5185. Read `docs/matching-log.md` "## alch14" for the forms.

## Open targets, in order
1. Field setups, 56 left. `build/alch14/gen_f.py` (copy it from this lane's worktree if it is still there; the log gives its rules) covers object-reference fields and `func_0014CB20` setters. Add the setters that 1027D0 and 18D5C0 already have: `func_001375E0(field, true)`, `func_0016A420(field, NULL)`, `func_0016E2D0(field, v)`, `func_0013F9F0(field, &default)` (it takes the address of a local default), then `func_001465F0`, `func_001D7C70`, `func_001D7E90`, `func_0014DDE0`, `func_001254C0`, read first.
2. Field stores it refuses: `_refCounted` at 0x3C and base-class bytes 0x24/0x26/0x27/0x28 (igNode, igGraphPath, igBlendListRecord seen; 16 classes stop on a store). Read `igMetaField.h` and name the bytes.
3. igSkin, igProperty, igInterpretedShaderData: two object references only. All but `meta` and `first` match; the original has `first` in `s0` and `meta` in `s1`, ours the other way. Not tried yet: one local per field, or a scope per field.
4. The seven classes whose `_Meta` is a `D_` name (below): about 30 functions become generated as soon as the rename is made.
5. M0335/M0337/M0339/M0342 (traversal callbacks and slot bodies), then the 568 ungrouped functions.

## Blocked, for the orchestrator
- Seven `_Meta` symbols have `D_` names because game files use them: igGroup `D_00473128`, igSceneInfo `D_00472CE8`, igLightStateSet `D_00472FE0`, igLightSet `D_00472FF0`, igCamera `D_00473568`, igAttrSet `D_00473740`, igAnimationCombiner `D_00473970`. `_Meta__N...` names need the seven game files changed, which this lane may not do. They block M0007, M0010, M0012 and M0013 members of those classes and their field setups.
- `instantiateVtable` (58): none exact. Two diffs read. igGroup: the original calls `igRef<T>::~igRef()` and the parent destructor out of line (`func_001DF8B0`, `func_001DF930`) where we inline both, so it waits for `names1`. igRenderPackagePool, and M0322's other 11 by shape: it needs the base with vtable `D_0046D230`, the typed-list twins' row 16. The other 45 are unread; igSorter and igCommonTraversal come out smaller than the original, so they differ.
- M0009 and M0036 (`igRef<T>` destructor and constructor copies): leave for `names1`.
- `func_00238360`..`func_00238550` are `vfunc58__...igTObjectList<T>` template members at the end of the unit, already named in `config/symbol_addrs.txt`. `targets.txt` still lists them as `func_`. Check the symbol file before using a target name; `gen_a.py` does.

## What worked
- `build/alch14/` scripts: `gen_a.py` (module thunks, reads twins groups), `gen_f.py` (field setups), `keep.py` (filters to what `chk.py` calls EXACT), `insdecl.py` (hand block of declarations), `inc2.py` and `fixinc.py` (headers).
- Generate all, score with `chk.py`, keep the exact ones, reapply from a clean file, gate once. A compile takes seconds; the gate about 2 minutes.
- `chk.py` from `t/` is patched to accept plain `func_` blocks.

## Avoid
- `sed` with a glob and `$PY ...` variables in a command are refused by the harness. Spell paths out.
- Field store parsing must include the delay slot of the next call, or `_construct` is missed.

## Half-done
Nothing uncommitted. `handoff/alch14-gate-proposals.txt` was not needed: 0 WARN/HIT.
