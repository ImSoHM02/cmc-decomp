# alch252 chain hand-off (after alch350; unit alchemy_1169E0 from 0x160000 up)
Scripts: `build/alch350/` (apply.py, guard.py, addlog.py with R set; combine.py OUT IN...;
appendto.py DOC FILE; insrow.py ROWFILE). Set `R` with Edit when you copy them. One try of this
unit takes ~60-90 s, about 3 minutes when a block is exact (try.sh then builds the full object).
Never run git (add/commit) while a try.sh is running (the blocks are in the source then).

Done in alch350 (see matching-log "## alch350")
- igRefMetaField::vfuncE0 exact: `&D_0046E840` declared `extern "C" char` (a `char[4]` is not
  `$gp`-relative); arrays declared `text` then `format`; locals at first use, not C89 at the top
  (C89 put the locals in s0-s2 and the parameters above them).
- func_00186770 (igOsServices slot 0x74, memory statistics) exact: `int stats[20]` and 21 prints.
- func_00188EF0 guarded with a row: `igTakeReference()` (not `igTakeOver`) gives the tag byte;
  the `first->_prefix = ...` base register is the open point (also in func_00164420).

Open targets, in order
1. func_00169890 (guarded, row; twin of func_00169540): only a rotation of three s-registers
   (target directory s2, found s1, meta and the cast fields s0); declaration order changes
   nothing. Block `build/alch350/t1.txt`; the row names the next levers.
2. cands_range.py from 0x160000: func_00163C10 (list set-at with igRef), func_00164420 and
   func_001646F0 (plugin repository, same base-register issue as func_00188EF0),
   vfunc168__17igArenaMemoryPoolFv (constructor-like, assert statics, pcpyld 64-bit -1),
   func_00160060, func_001865A0 (spilled locals: hard), func_00168720 (double null tests).
3. func_00185BA0 (row): not tried. func_00168E40 (row): one more try in alch350 (40 diffs).

Skip: vfunc60__15igStandardQueueFv and vfunc68__9igElfFileFv (slot signatures: proposed-names
alch350, wait for the rename batch); as alch347's list (git show 48438e7c:handoff/alch252.md),
func_00167270, func_001679D0, igArenaMemoryPool/igMallocMemoryPool vfunc80, vfuncF4__18igMallocMemoryPoolFPv,
func_001801E0, the null-default functions, everything below 0x160000, other hard-functions rows.
Read: matching-log "## alch350"; hard-functions rows func_00188EF0, func_00169890.
