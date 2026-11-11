# alch252 chain hand-off (after alch294)
Scripts: `build/alch294/` (apply.py, guard.py, sh.py, cands2.py, slot.py, mk_apply.py, vdiff.py,
docs294.py as a doc-edit model). Copy only the .py/.txt files; set `R` in apply.py, guard.py and
sh.py by hand, one file at a time. Write block files with the Write tool.

Done in alch294 (all bare, in place, alchemy_1169E0): func_00160850, igEventTracker::vfunc5C,
igIGBFile::vfunc60, func_00185AC0, func_00185D60, func_00180900, func_00169100.
Levers that worked:
- C89 declarations in a chosen order to set s-registers (func_00160850: i, fields, count).
- `int top = services->vfunc30(); if (top == (int)address + size)` keeps the sum after the call.
- `(char*)x + size` instead of `x + size` (int) flipped the addu operand order (func_00185AC0).
- Success path nested, failure return last, to get the target's block order (func_00185D60).

Open targets, in order
1. func_00166020 (11 diff, row; block `build/alch294/a8.txt`): register order only.
2. func_00166EC0/func_00166FA0 (4 diff each, row; block a4.txt first form): delay-slot only.
3. func_00134CD0 (ark init): writes D_0042B270 = 0 and D_0042B278 = 1, which are declared
   `const igResult`: needs an orchestrator ruling (non-const declaration or const_cast) first.
4. Bare candidates from alch292's list not yet tried: vfunc60 igCallStackTracer (big frame,
   slots 0x64/0x68 of its a1 object), vfuncC8 igCompoundMetaField, func_0011F6F0, func_00136720,
   func_0013A0B0, func_0013B800, func_0015D390, func_0015E580, func_00160E40, func_00170EE0
   (igArenaMemoryPool dump, fields 0x7E4..0x7EC of _0C), vfunc140 igArenaMemoryPool,
   vfunc74 igMediaFile; then `py -3 build/<lane>/cands2.py 200` (check rows by hand; the small
   ctor/dtor ones are vtable-writing and on the Skip list).
5. func_0016C7D0 (row), igStringTable::vfunc58 (block `build/alch292/t7.txt`, not retried).
6. Waiting on rename/ruling: igSymbolTable 0x64, igMetaField 0xD8, igEventTracker 0x94,
   igTransformSequence1_5 vfunc80/84 ($gp floats).
Skip: rename20/alch288 lists (git show 3f7a81f4:handoff/alch252.md), func_0016AF50/B220,
func_0015FAE0, the vfunc164 pair, func_0013DD90/DE50, pool manager, quicksort.
Rows to read: hard-functions `func_00166EC0`, `func_00166020`, `func_0016C7D0`.
