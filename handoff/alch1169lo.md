# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch374)
Scripts: `build/alch374/` (apply.py, guard.py, addrow.py, unguard2.py with R set; combine.py,
chkdiff.py). One try of the unit takes about 60-90 s. Candidates: `py -3 F:/Projects/DC/decomp/
build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/alchemy_1169E0 160000 18D5C0 100 500`.

Done in alch374 (matching-log "## alch374")
- func_001801E0 (type-name demangler, 0x230 bytes): exact, bare. Levers: C89 declarations for
  the s-registers, the name walked through a local copy `p = mangled` (parameter coloured last
  in the target), the clamp as an `if` (a ternary gives `movz`). The local copy awaits a ruling.
- func_00160060: guarded at 35 diff (row). A `static inline short nextStoredField(...)` helper
  at both select sites gives the block layout; left: `limit` lands in a stack slot and `count`
  in s8 (target: count spilled, limit in s6). Next: the helper returning int, or a `short&` out.
- vfunc164 / vfunc13C of igMallocMemoryPool: inline header members (getPoolIndex both arm
  orders, getSize ternary, bool isLarge()) change nothing; rows extended. Next idea there is a
  compiler dump of the branch order (mwccps2-debugger), not another spelling.

Avoid: igArenaMemoryPool/igMallocMemoryPool `vfunc80` (owner question); igElfFile vfunc68 and
igIGBFile vfunc6C (rename lane); vfuncF4 of igMallocMemoryPool until vfunc164 is solved.

Open targets, in order
1. igCallStackTracer vfunc68, func_00154A70, func_00155180 (large, ~500 lines each).
2. Upper half, smallest first: func_00160060 (row), vfunc1A0__17igArenaMemoryPool (164 lines),
   func_00170FC0, igPsx2File vfunc54, igObjectDirEntry vfunc60, func_00173C80, func_0016F880,
   igArenaMemoryPool vfuncF0, func_0016ED50, igMallocMemoryPool vfuncD4/vfuncE4;
   func_00173680 needs an arena chunk-header bitfield struct first.
3. func_00135FF0, func_00136910 (igArkCore 0x40-0x68 fields to type), func_0015E830.
Read: hard-functions rows for func_00160060, vfunc164/vfunc13C/vfuncF4 of igMallocMemoryPool.
