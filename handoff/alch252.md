# alch252 chain hand-off (after alch334; unit alchemy_1169E0 from 0x160000 up)
Scripts: `build/alch334/` (apply.py, guard.py, addlog.py with R set; combine.py; split.py
SRC OUT NAME...; slotfind.py lists null-default delay-slot functions). Set `R` with Edit when
you copy them. One try of this unit takes ~45-60 s.

Done in alch334
- func_00166C50 (single-name enum parser, 0x270) exact: func_00166960's twin; the name block
  nested in `if (*start) { ... if (cmp == D_0042B270) return true; else return false; }` with
  the shared `return false;` last (an early `if (!*start) return false;` flips the branch).
- func_00166EC0, func_00166FA0 guarded, 4 diffs each: the null-default delay slot. Every
  function with a `bnez` filled by the fall-through `lui at, %hi(D_003F0408)` and a copyable
  join head is unmatched (30 of them, `slotfind.py`); ours copies the join's `lui a3`.
- func_00168E40 guarded, 41 diffs after 3 tries: the target loads `_directoryList` before
  the by-value `find` item store and reloads the list after the loop; ours stores first and
  keeps the list in s1. Next: a plain `igDirectory*` item instead of the igRef conversion.

What works here: plain C from the asm shape; a matched twin as template; branch shape from
where the shared return sits.

Open targets, in order
1. cands_range.py candidates 100..256 from 0x160000 (smallest first):
   `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
   alchemy/alchemy_1169E0 160000 18D5C0 100 256`; func_00164CA0, vfunc60__13igProgramFileFv,
   vfunc5C__13igStringTableFi (igStringTable.h has no fields yet: 0x10 char list, 0x14
   igIntListNoClean, slot 0x58; uses igDataList::setCount/setCapacity inlines),
   vfunc70__12igPsx2ThreadFv, func_00185BA0, func_001865A0.
2. func_00169540 (object test as a select), func_00169420.
3. The null-default delay slot (rows func_00166360, func_00166EC0): a lever there would open
   about 30 functions repository-wide.

Skip: as before (git show 48438e7c:handoff/alch252.md), func_00167270 (owner question),
func_001679D0 (cap), func_00168E40 (3 tries, row), func_00219930, func_0015D390,
update__10igDataPumpFl, igStackMemoryPool vfuncE4/E8, the igDriverDatabaseEntry family,
everything below 0x160000, every hard-functions row.
Read: matching-log "## alch334"; hard-functions rows func_00166EC0, func_00168E40.
