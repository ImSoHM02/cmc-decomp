# alchemy_1DDC30 hand-off (after alch305)
Scripts: `build/alch305/` (apply.py, guard.py, mv3.py, cands2.py, rowcheck.py with
`units = ("alchemy_1DDC30",)`; blocks a1.txt for func_00204AB0, e1.txt for func_00208650,
alch303's b1..b7.txt and c1.txt). Set `R` with Edit in each script you use.
Done in alch305: func_00204AB0 (148 bytes) exact, bare.
Guarded: func_00208650, 5 register diffs (mask/count swapped); read its hard-functions row.

Levers that worked
- mwdump (`py -3 tools/mwdump.py src/alchemy/alchemy_1DDC30.c FUNC --out build/LANE/d1`, then
  `tools/mwdump_read.py`): s-registers are coloured in descending virtual-register order, so the
  local wanted in s0 must be numbered last. A traversal callback written with its registered
  signature `(igTraversal*, igObject* object)` and a cast local declared after `int i;` moves the
  group below `i` in the numbering. C89 declarations assigned later set the load order apart
  from the numbering.
- `char* object = (char*)node;` local where a caller passes `igNode*` (func_00204AB0).

Open targets, in order
1. func_00208650: `count` as an if/else with both assignments (keeps the `b`), or `mask` declared
   before `count`; check each with mwdump. Two tries.
2. Candidates from `py -3 build/alch305/cands2.py 256 > build/alch305/cands.txt` then
   `py -3 build/alch305/rowcheck.py build/alch305/cands.txt 100 256`, smallest first (the size
   column is bytes): func_00202AD0 (min/max of a vertex list, slot 0x64/0x68 lock/unlock on the
   object at 0xC, gp floats D_0046E6F4/F8), func_0020B8F0, func_0022D670, igGroup::vfunc40,
   func_002143F0, func_00214D40, func_0021E930, igEnvironmentMapShader2::vfunc24, ...
3. igMemoryDirEntry::vfunc94 (0x1510D0), big; see alch252 hand-off.

Needs a ruling: the 0xB0/0xB4 objects of func_00204AB0's node typed igTextureCoordSourceAttr*
(the only attr class with a one-int virtual at 0x7C); the node class itself is unnamed (char*).
Skip: as alch252's hand-off, plus func_00219930.
Read: matching-log "## alch305"; hard-functions row for func_00208650.
