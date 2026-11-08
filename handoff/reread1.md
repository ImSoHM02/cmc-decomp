# reread1 hand-off (the appends' `_count` re-read)

Found: the second read of `_count` comes from mixing `igDataList::getCount() const`
(added to include/alchemy/igDataList.h with `getCapacity() const`) with a direct `_count`.
MWCC 3.0b52 does not merge the inlined const-member read with the direct field read.
A free inline taking `const igDataList*` does not do it; it must be the member.

Pattern: `int index = list->getCount(); if (index < list->getCapacity()) list->_count++;
else func_0013A480(list, index + 1, size); ((T*)list->_data)[index] = v;`

Open targets, in order:
1. `vfunc78__17igCommonTraversalFl` (alchemy_1DDC30): guarded body has the form, 10 diffs,
   only an s1/s2 swap (stack/index). Row in docs/hard-functions.md.
2. `func_001B59A0` (alchemy_1911B0): DONE, exact and linked with the pattern.
3. `vfunc20__18igAttrStackManagerFi` (alchemy_1DDC30): append matches now; 7 diffs left in
   the func_001668A0 call's argument loads (row "slot 0x20").
4. `pushPreMultiply`/`pushPostMultiply`, `vfunc318`: getCount() where the target reads once,
   `_count` where it reads again.

Avoid: tools/lane/try.sh blocks for a function that already has a NON_MATCHING body are not
compiled (put says "missing NAME"; the objdiff base object builds the guarded body). Edit the
guarded body, or delete the guard first.

Scripts: build/reread1/cc2.sh (standalone compile, any listed compiler), regs.sh (unit headers
+ flags + one body file, fast), sweep.sh, mk6.py, fn.py.
Read: docs/matching-log.md "## reread1".
