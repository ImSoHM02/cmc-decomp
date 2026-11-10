# alch252 chain hand-off (after alch257)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch256/`, absolute path). About 161 under
40 instructions after alch257 (it took 7 off the alch256 list, none from the cands2 list itself).

Done in alch257 (alchemy_1169E0): unguarded func_0015DFD0, func_00160CD0, func_00153D40,
func_00159590. Exact but kept guarded until a ruling: func_0013F3E0 (`case 1: break;`),
func_0013E740/func_0013E7A0 (newlib `isspace` written out on `D_0043F978`; wants an
`include/ctype.h`). If the orchestrator accepts them: `tools/unguard_loop.sh
alchemy/alchemy_1169E0 build/<lane>/report.json --only func_0013F3E0 func_0013E740 func_0013E7A0`.

Open targets, in order
1. `py -3 build/<lane>/cands2.py 40` for alchemy_1169E0, alchemy_1DDC30, alchemy_1911B0,
   alchemy_1C9820, alchemy_18D5C0, smallest first (not started in alch257).
2. func_00205670 and func_0022B160 (see the alch255 notes in docs/matching-log.md "## alch255").
3. Other users of the parser view `igTextParserView` (unit-local in alchemy_1169E0: 0x2C line,
   0x34 cursor): func_0013E110, func_0013E800, func_0013E8A0, func_0013E950.

What worked: `case N: break;` + `return false;` after the switch makes case N share the
after-switch block (the target's "branch to epilogue with v0 = 0 in the delay slot").
Declaration order picks s-registers (`int total = 1;` before `int count`).
igNamedPoolTable now declares slots 0xD4-0xFC (0xF8(level, pool), 0xFC(level)).
Plain `extern "C"` prototypes in the unit for undeclared callees are enough.
Avoid: igRef out-of-line destructors (func_00238590/func_00238610), the lists in
handoff/alch239.md and handoff/alch241.md. Never type `py -3 -` (no script file): it hangs.
Heredocs and `$(...)` in Bash are refused by the worktree guard: write blocks with the Write tool.
Rows: none new.
