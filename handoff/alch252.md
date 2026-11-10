# alch252 chain hand-off (after alch256: class finding for skipped Alchemy functions)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch255/`, absolute path). After alch256:
1076 left, 168 under 40 instructions.

Done in alch256 (exact and unguarded, alchemy_1169E0): igMemoryFile::getClassMeta,
igFile::getClassMeta, func_001593A0, func_001596F0, func_0015E2E0, func_00160A30.

Open targets, in order
1. func_0013F3E0 (bool twin of func_0013F310, ops 0 ==, 1 false, 2 !=): tried returns in order
   0/1/2 and 0/2/1 and a result variable; best 11 diffs. Target: case 1 jumps straight to the
   epilogue with v0 = 0 in the beq delay slot, default keeps its own `move v0, zero`. Next: case 1
   `return a < b`-style expressions that fold for bool, or `return 0` before the switch's default.
2. The 1169E0 core's small ones that need only externs: func_0015DFD0 (meta field count),
   func_00160CD0 (func_00160E30(this)->slot 0xD8(a1, a2, a3)), func_00153D40.
3. func_00159590 needs slots 0xF8/0xFC on igNamedPoolTable (the class view ends at 0xD0).
4. func_0013E740 / func_0013E7A0: a parser's skip-whitespace (line count at 0x2C, cursor at 0x34)
   and trim-trailing-whitespace through the ctype table D_0043F978; no ctype header in src yet.
5. func_00205670 and func_0022B160 (see the alch255 notes in docs/matching-log.md "## alch255").

What worked: switch case order. MWCC compares the labels in reverse source order and lays the
blocks out in source order (target compares 2,0,1 -> write cases 1,0,2).
Plain `extern "C"` prototypes in the unit for undeclared callees and bss globals are enough.
Avoid: func_00238590/func_00238610 and other igRef out-of-line destructors; the lists in
handoff/alch239.md and handoff/alch241.md. Heredocs and `$(...)` in Bash are refused by the
worktree guard: write blocks files with the Write tool.
Rows: none new.
