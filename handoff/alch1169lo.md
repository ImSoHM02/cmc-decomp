# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch371)
Scripts: `build/alch371/` (apply.py, guard.py, addrow.py, unguard2.py with R set; unguard2.py
replaces a guarded #ifdef region with a block's body; chkdiff.py prints the differing lines of
build/try/alchemy_1169E0.chk; mk5840.py builds the igRegistry twin block from a func_0013D410 one).
One try of the unit takes about 40-60 s. Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/
worker_tools/orchestrator/cands_range.py alchemy/alchemy_1169E0 160000 18D5C0 100 500`.

Done in alch371 (matching-log "## alch371")
- func_0013D410 / func_00165840: exact, bare. An inline `igFolder::setFolderName(const char*)`
  (as igDirectory::setName) plus the slot-0x54 string as a temporary passed to vfunc5C.
- vfunc168 of igArenaMemoryPool and igMallocMemoryPool (pool resets): exact on the first build;
  new `IG_REPORT_ERROR` macro in igReport.h for func_00167CB0's report.
- vfuncF4__18igMallocMemoryPoolFPv guarded at 29 diff (row): vfunc164's `_isLarge` block-order
  puzzle (target `bnez` to the large arm, small arm falling through); arm order in C makes no
  difference. igMallocBlockHeader `_bits0 : 5` -> `_bit0 : 1; _padWords : 4`.

Avoid: igArenaMemoryPool/igMallocMemoryPool `vfunc80` (the igAliasMemoryPool vfunc80 owner
question: one `andi 0xFF`, tested against 0 then 1); igElfFile vfunc68 and igIGBFile vfunc6C
(slot signatures differ from the mangled names, proposed-names alch371).

Open targets, in order
1. vfunc164__18igMallocMemoryPoolFPv row (block order) - then vfuncF4 from it; next idea: an
   inline igMallocBlockHeader member for the pool index / size.
2. igCallStackTracer vfunc68 (format-string interpreter, ~430 asm lines), func_00154A70,
   func_00155180 (~500 lines each); func_00156F10 indexes 0x90-byte records (as func_001575E0,
   skipped: record type unknown).
3. Upper half: func_00180430 (= igElfFile vfunc6C), func_00173C80, func_0016F880, vfuncF0 of
   igArenaMemoryPool, func_0016ED50, igMallocMemoryPool vfuncD4/vfuncE4; func_00173680 needs a
   bitfield struct for the arena chunk header first.
4. func_00135FF0, func_00136910 (igArkCore 0x40-0x68 fields to type), func_0015E830.
Read: hard-functions rows for vfunc164 and vfuncF4 of igMallocMemoryPool; matching-log "## alch371".
