# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch338)
Scripts: `build/alch338/` (apply.py, guard.py, combine.py with R set; docs338.py; ed4.py makes
variants; blocks bd80b.txt, v74b.txt, v68d.txt, w40d.txt, m6cc.txt; the guarded drafts). One try of the unit takes
about 70 s; score three functions per run with combine.py.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000 100 256` (smallest first).

Done in alch338: igCallStackTable::vfunc74 exact and bare. func_0013BD80 exact in try.sh but
guarded: two `if (object)` re-tests after the `!object` return (ruling question, row).
See matching-log "## alch338" for the rest of this lane's results.

What worked: C89 declarations in reverse of the target's s-register order (declared last gets the
lower register: `begin; end; stack;` gave stack s0, end s1, begin s2); `unsigned int* p = stack;`
declared before `int length = 0;`; `else if (_hashIndex._ptr) { _hashIndex = NULL; }` for one
load feeding two tests; the write proxy read once into a function-pointer local.
vfunc68's call-stack compare: `while (*a && *b && *a == *b)` gives the target's `sltu/xori/bnez`
on the first operand (`*a != 0` gives a plain `beqz`); the instruction count then matches.

Open targets, in order
1. igCallStackTable::vfunc68 (registers only; row).
2. func_00147840 (IGB external-directory buffer writer; registers only; row).
3. igMemoryDirEntry::vfunc6C (registers and the `slt at` index tests; row).
4. func_0015DCC0: its row (one idea left: `_offset` read before the `_isRunTime` branch).
5. Further candidates of 100-256 instructions (skip func_0015F2C0: an address test of a string
   literal that never decides).
Skip: func_0013D250, func_00135590, func_00147B10, the brief's Skip list, every hard-functions row.
