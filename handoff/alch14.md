# alch14 chain hand-off (alchemy_1DDC30), after alch38

Read `docs/matching-log.md` "## alch38", then "## alch32". Rows: hard-functions "near misses" (alch38) and "slot 0x20".

## Open targets, in order
1. **Ready, exact but not committed:** `igNode::vfunc30(bool reset)` at `0x222A90` (`igObject::vfunc30(reset); _handle = getMeta()->_id;`). Naming it `vfunc30__6igNodeFb` needs `src/game/game_3D4F40.c` lines 114 and 355 (`func_00222A90`) renamed in the same commit, or `func_003D5E40` drops to 99.88%. Ask the orchestrator if this chain may edit that game file.
2. **Ready:** `igShaderData::vfunc40` at `0x226D90`: declare `virtual void vfunc40();` in `igShaderData.h`, `extern "C" void func_00161BB0(igDataList* list, int count); extern "C" void func_00161A50(igDataList* list);`, body in the matching-log entry. Exact; first grep `src/` for other callers of `func_00226D90` before naming it.
3. **Near misses:** `0x2375B0` and `0x22DD10` (row has next forms). `vfunc20__18igAttrStackManagerFi` (slot 0x20 row) untried.
4. **Templates:** `0x238360`..`0x238550` (31 `_Meta` getters) are `igTObjectList<T>::vfunc58` instantiations; not for `extern "C"` bodies.
5. **By size:** `build/alch38/lssm.py MIN MAX` after `t/targets.py 100000 > build/alch38/targets.txt`. Owned, unread small ones: igMorphBase 58/5C, igTransformSequence(1_5) CC/D0/5C/64 (forwarders through the vtable; need slot signatures), igCompiledGraph@28 (`0x20DC00`), igTimeTransform1_5@4C (`0x22B4A0`), `vfunc58__12igShaderInfoFv`, `vfunc58__11igSceneInfoFv`.

## What worked
- `putm.py FILE` puts `NAME|body` blocks; `cmp.py OURS=EXP` diffs one function (for a renamed function, pass the mangled name `=` the expected `func_` name).
- `fin.py` drops all `//@@` markers: run it only once at the end, or re-put fails with NOT FOUND.
- Before naming a `func_` address, grep `src/` for callers in other units.

## Avoid
- `_count++` push spellings (row "igCommonTraversal's time stack").

## Half-done
Nothing uncommitted. No gate proposals.
