# alch252 chain hand-off (after rename23)
Scripts: `build/rename23/` (apply.py, guard.py, sh.py, cands2.py, slot.py, rowcheck.py, fbits.py,
rn23.py as the batch model, docs23*.py). Copy only the .py/.txt files; set `R` in apply.py,
guard.py, sh.py and rowcheck.py by hand, one file at a time. Write block files with the Write tool.

Done in rename23: the batch (D_0042B270/8 not const; igSymbolTable 0x64; igMetaField 0xD0 and
all 23 0xD8 entries with a third `int arg`; igEventTracker 0x94; igCallStackTracer 0x68), then
exact and bare in alchemy_1169E0: igSymbolTable::vfunc64, igEventTracker::vfunc94,
igMetaField::vfuncE4, func_0015E580.
Levers that worked:
- Stack layout of two buffers and two ints set by declaration order (vfunc94: symbol, file, line, x).
- `char* data = (char*)value;` declared after the `place` local moved the parameter into a lower
  s-register (vfuncE4), with the success path nested and `else return 0;`.
- Float locals read before the adds (`float x = xlate->x; ... m->m[3][0] += x;`) gave the
  target's three loads first (igTransformSequence1_5::vfunc84).
- `__internalObjectList::indexOf` is the target's find loop (func_0015E580).

Open targets, in order
1. igTransformSequence1_5 vfunc84 (5 diff; block `build/rename23/b9.txt`): only f2/f3 in the
   Euler path. vfunc80 (78 diff; `b2.txt`): read the diff, structure first.
2. func_00166020 (11 diff; alch294 a8.txt is the best form; `while` gave 13), func_00166EC0/FA0
   (4 diff each; the `char*` format prototype did not help).
3. igMetaField 0xD8 overrides still asm: igCompoundMetaField::vfuncD8 (unblocked, not tried).
4. Bare candidates not yet tried: igCallStackTracer vfunc60 and vfunc68 (now typed, 428 lines),
   igCompoundMetaField vfuncC8, func_0011F6F0, func_00136720, func_0013A0B0, func_0013B800,
   func_0015D390 (igRef returned by value around func_0015D620; count +1/-1 then copy),
   func_00160E40, func_00170EE0, igArenaMemoryPool vfunc140, igMediaFile vfunc74.
5. func_0016C7D0 (row; the grow inline was not scored), igStringTable::vfunc58 (rename22 t7.txt).
Blocked: func_00134CD0 (ark init) builds a local object with vtable D_00462520 (slots
func_00134C90/func_00134CC0): needs that class and a `__vt__` name (proposed-names rename23).
Skip: rename20/alch288 lists (git show 3f7a81f4:handoff/alch252.md), func_0016AF50/B220,
func_0015FAE0, the vfunc164 pair, func_0013DD90/DE50, pool manager, quicksort.
Rows to read: hard-functions `func_00166EC0`, `func_00166020`, `func_0016C7D0`,
`vfunc80__22igTransformSequence1_5FiP11igMatrix44f`.
