# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch335)
Scripts: `build/alch335/` (apply.py, guard.py, combine.py with R set; docs335.py; block files
v60d.txt (vfunc60 guarded draft), f10a.txt, c60b.txt, a40c.txt (the three exact readers)).
One try of the unit takes about 60 s.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000` (smallest first).

Done in alch335: exact bare func_00149F10, func_00149C60, func_0014A140 (the igIGBFile directory
and index readers). Guarded: igMemoryPoolContextInfo::vfunc60 (two delay slots; row).
New header member: `igNamedObject::getName()` (name or D_0042F108; a twice-read name test).

What worked: plain C from the asm; igRef<T> returned by value from extern "C" readers
(`igRef<igDirEntry> entry = func_00149C60(file);`); the inline `setObject` for a release-old,
bounds-checked store; a local assigned before a test because it is a call argument there, then
assigned again (variable reuse); a declaration with initialiser placed before a call when its `li`
sits in that call's delay slot; a computed value before a call when its op sits in the `jalr` slot.
Avoid: a `name` local or ternary for the null-default getString arguments (no change / `beqz`+`b`).

Open targets, in order
1. func_0013BD80 (144 lines, no row yet).
2. igCallStackTable vfunc74 / vfunc68.
3. func_0015DCC0: one more idea in its row, then leave it.
4. igMemoryPoolContextInfo::vfunc60: only with fillprobe (see its row).
5. Target 3 candidates (100-256 instructions).
Skip: func_0013D250, func_00135590, func_00147B10, the brief's Skip list, every hard-functions row.
Read: matching-log "## alch335"; hard-functions row vfunc60__23igMemoryPoolContextInfo...
