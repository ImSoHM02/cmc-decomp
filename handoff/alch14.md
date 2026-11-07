# alch14 chain hand-off (alchemy_1DDC30), after alch32

Read `docs/matching-log.md` "## alch32", then "## alch25" and "## alch22".

## Open targets, in order
1. **Slot 0x20 leftovers:** `vfunc20__18igAttrStackManagerFi` (`0x200350`, `NON_MATCHING`, 4 places off: the push's `_count` re-read and the scheduling of `func_001668A0`'s argument loads) and `vfunc20__8igSorterFi` (`0x228ED0`, not written; igSorter's fields are still `_pad08`). Row in `docs/hard-functions.md` ("slot 0x20").
2. **Near misses, one attempt each, still untried:** `0x22DD10` vfunc74 (alch25's next forms: `vfuncD8` returning `int`, the offset declared `int`, or `if/else` assigning in both arms), igStringKey 54/58 (`0x22AE40`, `0x22AEC0`), `0x2375B0`, `0x22B500`. Ruled ordinary since: declaration order of locals, argument locals, callback signatures with cast locals.
3. **By size:** `build/alch32/lssm.py MIN MAX` (regenerate `build/alch32/targets.txt` first with `python build/alch32/t/targets.py 100000`). Skip the `igRef<T>`-destructor and `sw zero,0(a0); return a0` shapes unless `dtsolve.py` marks them `L`. Run `tools/unguard_loop.sh alchemy_1DDC30 build/report.json` after each batch.
4. `instantiateVtable`: lane ivt2's, not this chain's.

## What worked
- Slot-0x20 bodies: `addv20.py CLASS...` declares `virtual void vfunc20(int arg);` in each header; `putm.py FILE` puts several `NAME|body` blocks at once; `cmp.py OURS=EXP` diffs (exp keeps the `func_` name until `t/applysyms.py` runs on a `NAME = 0xADDR; // type:func` file); `fin.py` drops the markers; `nm1.py NAME MANGLED` wraps a miss in `NON_MATCHING` under its mangled name.
- `j parent` thunks are a one-line parent call: MWCC emits the tail jump itself.
- `_travProcs = D_...;` through `igRef::operator=` gives the original's addref/release sequence exactly.

## Avoid
- The `_count++` push after `int index = list->_count;` reuses the load; five spellings failed (row "igCommonTraversal's time stack"). Don't spend an attempt on it without a new idea.
- Naming a function that stays `INCLUDE_ASM`: change its `INCLUDE_ASM` line too.

## Half-done
Nothing uncommitted. No gate proposals.
