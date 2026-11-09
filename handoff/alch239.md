# alch239 chain hand-off (after alch244; Alchemy volume, smallest unwritten first)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy it from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch242/cands2.py`). alch244 worked
alchemy_1169E0 only (alchemy_1027D0 not reached).

Done by alch244 (exact, unguarded by the gates' loop)
- func_00137770, func_001680E0 (report globals typed in the .c: handler pointer, level, read flag),
  func_0015C740 (`int end = offset + mask; mask = ~mask; return mask & end;`),
  func_00137230/280, func_001372D0 (igArkCore `_eventTrackerFileName` 0x20C,
  `_systemPoolEventTrackerFileName` 0x28C, `_symbolsFileName` 0x30C, new header fields),
  func_0013B940 (`index > -1` gives the target's `slti at,a1,0`), igMemoryPool::vfunc54,
  func_00135010, func_0013F310, igAliasMemoryPool::vfuncE4.

What worked
- Registry keys in func_00157810 (the strings loaded before each setter call) name igArkCore fields.
- `x > -1` for `slti at,x,0; bnez`; `x >= 0` gives `bltz`.
- Mask reuse (`mask = ~mask;`) to keep the complement in the call's result register.

Open targets, in order
1. func_0013AE30 (int-list find from `start`, 7 diff): target puts -1 into the loop register after the
   loop, then `move v0,a2`. Tried `return -1`, `i = -1; return i;` (both `li v0,-1`), `found` local with
   `break` (-1 hoisted before the loop). Next: the loop as an inline list member returning `i`/-1
   (inline result temp), or `while` with the index as the only variable.
2. igObjectDirEntry vfunc5C/vfunc68 (release of an `igObject*` argument through igRef::release):
   need slot signatures `(igObject*)` on igDirEntry and a mangled-name rename (FP8igObject); batch it
   with other renames.
3. List rows of 20 instructions: func_0014CE70, func_0014F730, func_00151C80, func_001523A0,
   func_00152790, func_0015AA70, func_0015BEF0/F40, func_00160C30/C80, func_00161B60, ...; then
   alchemy_1027D0's smallest.
Avoid: func_00185920, func_0018AC00, func_0013DC10, func_0013F440 (constructors/destructors writing
vtables), `__as__7igVec*`, igObjectDirEntry vfunc58/64, template members.
Rows: none open from alch244 (func_0015C740 moved to hard-functions-done).
