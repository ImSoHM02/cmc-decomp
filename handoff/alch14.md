# alch14 chain hand-off (alchemy_1DDC30), after alch40

Read `docs/matching-log.md` "## alch40", then "## alch38". Rows: hard-functions "near misses" (alch38) and "slot 0x20".

## Open targets, in order
1. **Template `_Meta` getters `0x238360`..`0x238550`: blocked on emission order** (alch40 test in the log). Removing their `INCLUDE_ASM` lines lets MWCC's own instantiations stand in, but they land after every file function and in another order; explicit member instantiation is refused by 3.0b52. Needs an orchestrator decision before anyone touches them again.
2. **By size, unowned module functions:** `build/alch40/lssm.py 0 100` after `t/targets.py 100000 > build/alch40/targets.txt`. Find the class from the field offsets (grep `include/alchemy/*.h` for the offsets) and from callers; write `extern "C"` with the class as typed first parameter. Seen, not done:
   - `0x214070` (calls `0x213F20` then `0x213F30`, igGraphPath), `0x214250`, `0x214920` (compare callback through slot 0x58);
   - `0x218DC0` (getter at 0x34), `0x21CE00` (`_data[i]` of a list at 0x74), `0x2091E0` (swaps its arguments, calls `b->vfunc8C(a)`);
   - `0x2001D0`, `0x2001E0`, `0x200E70`, `0x2281D0`, `0x220ED0` (one-call forwarders).
3. **Near misses:** `0x2375B0`, `0x22DD10` (rows); `vfunc20__18igAttrStackManagerFi` (slot 0x20 row) untried.
4. Owned small slots still asm: igMorphBase 58/5C, igTransformSequence1_5 5C/64 (vtable forwarders), `vfunc58__12igShaderInfoFv`, `vfunc58__11igSceneInfoFv`, igTimeTransform1_5@4C.

## What worked
- `putm.py FILE` puts `NAME|body` blocks; `cmp.py NAME...` diffs functions against the expected object; `fin.py` drops the markers once at the end.
- A `-1` index folded into the load offset (`lw -4`) comes back with the index in its own local.
- Before naming a `func_` address, grep `src/` for callers in other units.

## Avoid
- `_count++` push spellings (row "igCommonTraversal's time stack").
- `template T f<X>::m();` explicit member instantiation: a compile error under 3.0b52.

## Half-done
Nothing uncommitted. No gate proposals.
