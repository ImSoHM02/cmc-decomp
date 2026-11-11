# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch364)
Scripts: `build/alch364/` (apply.py, guard.py with R set; chkdiff.py prints the differing lines of
build/try/alchemy_1169E0.chk; log1.py FILE appends a text file to matching-log "## alch364";
mvcls.py was this lane's one-off class move). One try of the unit takes about 60-100 s.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000 257 500` (smallest first).

Done in alch364 (matching-log "## alch364")
- func_00135060 exact, bare (1268 bytes, second build). igNamedPoolRecord/igNamedPoolTable now
  sit above it (moved unchanged; it calls the table's slots 0xA0/0xA4). igArkCore 0x04/0x08 are
  `_metaObjectCount`/`_metaFieldCount`.
- vfunc70__11igMediaFileFPCce exact, bare (712 bytes, first try): a copy of igPsx2File::vfunc70.
  Look for more igMediaFile/igPsx2File and igMemoryFile twins before writing from asm.

What worked: `meta = func_00120590(NULL); X::_Meta = meta; func_0015D9B0(meta, name);` with one
reused local (writing the global and passing it re-reads it); a call argument equal to a constant
the previous store left in a1 (`func_00138B10(k_shallowCopyMethod, 1)`); the `_data == NULL ? 0 :
(int)(func_0014F670(_data) / sizeof(igObject*))` capacity spelling from func_0014CFB0.

Open targets, in order
1. func_0013D410 (340 instr.): igFile open; m2c draft in tools-shared m2c/alchemy/alchemy_13C170/.
   Four inlined string-table lookups (`D_00470A60` made lazily by func_0014D240(0x10) and
   func_0014D040, then func_0014D190(table, text)) and igStringRef releases (func_0016BEE0);
   look for an existing inline for that lookup before writing it out. Untried.
2. func_00135FF0 (~490 asm lines): releases core->_eventTracker-ish fields at 0x34/0x3C/0x38 of
   `core->_unknown40`, then loops over D_00470AB8/D_00470AB0 lists calling slots 0x80/0x14C and
   func_0013FC50. Untried.
3. vfunc6C__9igIGBFileFv, igCallStackTracer vfunc68, func_00136910, func_00156F10,
   func_00154A70, func_00155180; then func_0015E830 (the arkRegister core every registerClass
   calls: 11 arguments in a0..t3, a 0x1B0 frame, a by-value igObjectRef return; untried).
4. func_00146EA0 (guarded, row): one try left at most; fill loops' count/data/index at the top.
Skip: vfunc68__9igIGBFileFv (rename first) and the brief's Skip list.
Read: hard-functions row for func_00146EA0; matching-log "## alch361", "## alch364".
