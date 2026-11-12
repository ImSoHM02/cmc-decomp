# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch416)
Scripts: `build/alch416/` (alch410's apply.py, guard.py, opdiff.py, mkov.py; guard.py has R set,
opdiff.py also normalises alchemy_1911B0's names). A block file starts with a `//== NAME` line.
One try takes ~40 s. Edit blocks with small Python scripts (`ed1.py`..`ed3.py` are examples).

Done in alch416 (matching-log "## alch416")
- igVertexArray2Helper `vfuncEC` (alchemy_1911B0): written whole, guarded at 812 (151 in an
  aligned op diff, 983 vs 986), equiv_check NOTE only. Block `build/alch416/ec6.txt`; row in
  hard-functions.md. Levers that worked: `igDynamicCast<T>(data->_data)`; a function-local
  QUANTIZE macro; the new `igTDataList<T>::append(const T&)` (reference parameter puts the
  converted value in s8 before the count read; igShortList's own by-value append hides it, so
  `shorts->igTDataList<short>::append(q)`); `float maxError` declared before the igRefs; C89
  `int k; int i;` for vec2/vec3 loops, in-loop declarations for vec4.
- igEventTracker `vfunc60`: blocked. It calls `_callStackTracer->vfunc58(D_003F0010, value + 1)`
  but igCallStackTracer 0x58 is `unsigned int* vfunc58()` (matched, `...Fv`). Rename proposed
  (`...Fii`) in proposed-names.md. Its shape: igSemaphoreLock on `_lock`; type filter, then a
  switch (13 marker test, 14 both `_x20`/`_x24` bits of `_notificationTypeFilterFlags`, loaded
  once); `char buf[32]` at sp+0x170. Unsigned varint: `*p = v & 0x7F; v >>= 7; if (v) *p |= 0x80;
  p++;` (do/while). Signed varint: `end = 0; if (v < 0) { end = -1; sign = 0x40; } else sign = 0;`
  with `char sign` (dsll32/dsra32 at the compare), loop `*p = v & 0x7F; v >>= 7; if (v == end)
  break; *p |= 0x80; p++;`, then `if ((*p & 0x40) != sign) { *p |= 0x80; p++; *p = end & 0x7F; }
  p++;`. The value variable is shifted in place (s1/s7/fp/s5 are the interned offsets).

Open targets, in order
1. igEventTracker `vfunc60` once igCallStackTracer `vfunc58` takes `(int, int)` (m2c draft
   `build/tools-shared/m2c/alchemy/alchemy_13C170/func_00140370.c`, copy kept as
   `build/alch416/v60_m2c.c`).
2. igEventTracker `vfunc90` (1176, the formatter): 31 sprintf, strstr/strcat/strncat/strrchr/
   strncmp, func_00145180 x4, func_00145340 x3, func_001444F0/0x144450/0x1444A0/0x144540, the
   arg accessors 0x1451D0/0x145200/0x145270/0x1452E0, two record destructors, slot 0x94 x2.
3. vfuncEC per its row (the float loop's mask; `isSigned & 0xff` read twice; frame slot of the
   first error pun).
4. `func_00148F10` per its row; igEventTracker `vfunc64` per its row.
Skip: the alch416 brief's skip list; allocator family; func_00155FA0, func_00157810.
