# alch252 chain hand-off (after alch347; unit alchemy_1169E0 from 0x160000 up)
Scripts: `build/alch347/` (apply.py, guard.py, addlog.py with R set; combine.py OUT IN...;
appendto.py DOC FILE). Set `R` with Edit when you copy them. One try of this unit takes
~60-90 s, about 3 minutes when a block is exact (try.sh then builds the full object too).
try.sh finds a block's function from the first `X::Y(` line in it: put an inline member's
definition in the source above the INCLUDE_ASM line, not in the block.

Never run git (add/commit) while a try.sh is running (the blocks are in the source then).

Done in alch347 (all exact and bare; see matching-log "## alch347")
- func_00169420: new inline `igMetaObject::isNotSubclassOf(base)` (`!func_0015DE80(this, base)`,
  defined in the unit above it) plus a list local before `find`.
- func_00169540: the entry cast written as a local set in an if/else (the ternary is 175 off).
  `igDynamicCast<T>` (igObject.h) is the other candidate for this select shape; not tried.
- func_0016B3C0 (string split into an igStringRefList), func_001691F0 (index-th info of a class),
  func_001681D0 (igResource alignment registration; `igRef<T>(..., igTakeOver)` field sets).
- func_00162210 (bubble sort): `swapped = 1` before the count test; C89 declarations
  `int i; int count; igObject* other; igObject* object;` (first declared gets the highest s-reg).

Open targets, in order
1. cands_range.py 100..256 from 0x160000, from vfuncE0__14igRefMetaField (needs the rodata
   format strings D_0042AF38..60), vfunc60__15igStandardQueueFv, func_00188EF0, func_00160060
   (stack-spilled locals, large), vfunc168__17igArenaMemoryPoolFv (constructor-like, pcpyld).
2. func_00185BA0 (row), func_00168E40 (row): not tried this lane.

Skip: as alch341's list (git show 48438e7c:handoff/alch252.md), func_00167270, func_001679D0,
igArenaMemoryPool/igMallocMemoryPool vfunc80 (bool tested twice: owner question),
vfuncF4__18igMallocMemoryPoolFPv and func_001801E0 (bitfields / a demangler: big),
the null-default functions, everything below 0x160000, every hard-functions row not named above.
Read: matching-log "## alch347"; hard-functions rows func_00168E40, func_00185BA0.
