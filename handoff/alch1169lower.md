# alch1169lower hand-off (alchemy_1169E0 below 0x150000 and three upper-half arena functions; after alch461)
Scripts: `build/alch461/` (alch454's set: ap2.py applies one `//== NAME` block bare, guard.py
guards one, row440.py inserts a hard-functions row after an anchor, addlog436.py appends the log;
fix3.py is alch461's one-off). try.sh blocks: no `//== END` line (it reads as a block). A try takes
about 40-80 s; an EXACT one runs the full build.

Done by alch461 (matching-log "## alch461"; rows in hard-functions after func_0013DB20's):
- func_00134CD0 guarded but EXACT in the full build: ruling alch457's `const` drop fails (the words
  move to .bss with an __sinit store); the body writes `const_cast<igResult&>(D_0042B270)._code = 0;`.
  Waits for a ruling; if accepted, unguard as is (func_00134CC0 already takes `void* table`).
- func_0016ED50 guarded (403 lines, 427 vs 426): colouring and one hoisted size load in E11.
- func_00173C80 guarded (286 lines, 322 vs 319): the target shares one E81 report for the walk's
  two failure exits (m2c goto); our `error` flag adds a register. equiv NOTE only.

Open targets, in order
1. func_00134CD0: the const_cast ruling.
2. igArenaMemoryPool `vfuncF0` (392 instr, not tried; look for igMallocMemoryPool's matched siblings
   and `initSystem` in igArenaMemoryPool.h, written by alch396 for it).
3. func_00173C80 / func_0016ED50 rows (next steps written there).
4. func_0013DB20 (row: the loop entry test), func_0014CC20 (row: memset temps).
5. func_00134DA0 and func_0013F490 wait for renames (igArkCore new/delete, a third driver class).
Skip: out-of-line `igRef<T>` destructors (0x11BD20-0x11BF20, 0x13D960), primitive `vfuncDC`,
the allocator family, the brief's skip list.
Avoid: awk, `$(...)`, `for` loops, `python -`; use script files.
