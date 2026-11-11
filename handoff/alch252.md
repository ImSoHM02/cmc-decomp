# alch252 chain hand-off (after alch317; unit alchemy_1169E0 only)
Scripts: `build/alch317/` (apply.py, guard.py, rowcheck.py, cands2.py, combine.py; R set there;
copy them and set `R` with Edit). `rowcheck.py cands.txt 100 256` lists 100..256-instruction
candidates. One try of this unit takes ~60 s; put several functions in one blocks file (combine.py).

Done in alch317
- igPsx2Folder::vfunc60 and func_00180EF0 exact and bare (igTakeOver take-over, no tag byte).
- Guarded with rows: igSymbolTable::vfunc78 (8 diffs), func_00166360 (1), func_00167F50 (4),
  igPsx2Folder::vfunc58/vfunc5C (99 each, one extra instruction).

What worked
- The take-over form `igRef<T> x(create(...), igTakeOver);` where the target stores no zero byte.
- vfunc78: `for (igSymbol* p = start; p < end; p++)` declared after `end` fixed its s-registers.

Open question (four functions): after `const char* s = obj->_buffer; if (!s) s = D_003F0408;`
the target fills the `bnez` delay slot with the fall-through's `lui at` (func_00166360, func_00167F50)
or leaves a nop (vfunc58/5C), and ours does the opposite. func_001461B0 (exact) fills it. A ternary
is worse. Find the statement form that decides this; it would link four functions.

Open targets, in order
1. func_001661C0 (igRef twin of func_00166360: `*value = entry->_value;` / a new igStringObj
   from func_0011A840 set by func_0016ACE0, then func_00167100 when `create`). Draft
   `build/alch317/h1.txt`, untried: the registry's section is an int (callers pass 2), but
   func_00167610/func_00167100 are declared `const char* section` in the unit; retype them first.
2. The rows above (delay slot), then rowcheck candidates of 100..256 instructions, smallest first.
3. func_00169540, func_00169420.
Skip: as before (git show 48438e7c:handoff/alch252.md), func_00219930, func_0015D390,
update__10igDataPumpFl, func_0013E300/func_0013E5B0, and every function with a hard-functions row.
Read: the alch317 rows in hard-functions.md; matching-log "## alch317".
