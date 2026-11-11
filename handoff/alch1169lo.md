# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch327)
Scripts: `build/alch327/` (copied from alch323: apply.py, guard.py, combine.py, addlog.py with R
set; block files w6.txt, d4.txt, e30.txt, e98.txt). One try of the unit takes about 60 to 90 s.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000` (smallest first).

Done in alch327 (exact, bare): func_0015FBB0 (object writer), func_0015FD50 (object reader),
igMemoryRefMetaField::vfunc88, igEventTracker::vfunc30, igEventTracker::vfunc98.
Guarded: func_0015DCC0 (3 diffs, one load order; read its hard-functions row).

What worked
- `void* object` parameters whose declaration sits in alch326's range: cast at each use; a cast
  local takes another s-register.
- An increment the target puts in a call's delay slot: write it before the call.
- func_0015FBB0: a second meta variable for the write-proxy result fixed an s3/s4 swap that C89
  declaration orders did not.
- func_0015DCC0: `unsigned short` where the target has `daddiu`; a ternary for `movz`; a bool set
  in if / else-if (an `||` chain spills it); `f(x) <= i` for the fused `slt at`.

Open targets, in order
1. func_0015DCC0: one more idea in its row, then leave it.
2. igIGBFile readers func_00149F10 / func_00149C60 / func_0014A140 (igRef by-value returns and an
   inlined list set); func_0013BD80 (adds an object dir entry; igRef locals on the stack).
3. igEventTracker and igCallStackTable neighbours: vfunc74/vfunc68__16igCallStackTable.
4. Blocked by signatures (proposed-names "alch327"): igMemoryPoolInfo vfunc5C/60/64,
   igMemoryPoolContextInfo vfunc5C/60 (symbols are `Fv` but take registry and section),
   func_00155C00 (igNamedPoolTable's placeholder vfunc5C takes (int, igMemoryPool*)).
Skip: func_0013D250 (null-default delay slot: `bnez; nop; lui at`), func_00135590 (needs igArkCore
0x394/0x398 typed igStringRef), func_00147B10 (inlined binary search with a spilled key), the
brief's Skip list, every hard-functions row.
Read: matching-log "## alch327"; hard-functions row func_0015DCC0.
