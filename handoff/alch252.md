# alch252 chain hand-off (after alch341; unit alchemy_1169E0 from 0x160000 up)
Scripts: `build/alch341/` (apply.py, guard.py, addlog.py with R set; combine.py; split.py
SRC OUT NAME...; appendto.py DOC FILE; rows1.py was a one-off). Set `R` with Edit when you
copy them. One try of this unit takes ~60-90 s.

Never run git (add/commit) while a try.sh is running: try.sh puts the blocks into
`src/alchemy/alchemy_1169E0.c` during the build, and alch341's first commit swept two try
blocks in (fixed in the next commit).

Done in alch341
- igStringTable::vfunc5C exact (igCallStackTable::vfunc74's twin, setCount before setCapacity).
- igPsx2Thread::vfunc70 exact (slot 0x70 retyped igResult in igThread/igPsx2Thread;
  unit-local Ps2ThreadParam; priority stored before gp).
- func_00168E40 guarded at 2 diffs (list local before `find`; only the tail compare's two
  loads swapped). Row has the next step (an igRef `operator==(T*)` member, risky project-wide).
- func_00185BA0 left INCLUDE_ASM, 107 diffs, registers only (row; block build/alch341/d2.txt).
- func_00169420: see matching-log "## alch341" for the last try's score (block g2.txt):
  the list local before `find` fixed the item store order in func_00168E40 and is the lever
  here too; the target also keeps `field->_parentMetaObject` in s2 across `getMeta()`.

Blocked (slot-signature gaps, docs/proposed-names.md): func_00164CA0 (igThread 0x58 takes an
igThread*; mangled `vfunc58__12igPsx2ThreadFv`), vfunc60__13igProgramFileFv (3 arguments).

Open targets, in order
1. func_00169420 (block g2.txt), func_00169540 (draft shape in matching-log alch341).
2. cands_range.py 100..256 from 0x160000: func_001865A0 (stack-spilled `& 0x3F` counter,
   sprintf/strcpy), func_00162210, func_0016B3C0, igArenaMemoryPool/igMallocMemoryPool vfunc80.
3. func_00185BA0 (row), func_00168E40 (row).

Skip: as before (git show 48438e7c:handoff/alch252.md), func_00167270, func_001679D0,
func_00164CA0, igProgramFile vfunc60, func_00219930, func_0015D390, update__10igDataPumpFl,
igStackMemoryPool vfuncE4/E8, the igDriverDatabaseEntry family, the null-default functions,
everything below 0x160000, every hard-functions row not named above.
Read: matching-log "## alch341"; hard-functions rows func_00168E40, func_00185BA0.
