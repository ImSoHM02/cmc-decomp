# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch367)
Scripts: `build/alch367/` (apply.py, guard.py, addrow.py, log1.py with R set; chkdiff.py prints the
differing lines of build/try/alchemy_1169E0.chk; combine.py joins block files; mk5840.py builds
the igRegistry twin block from a func_0013D410 block). One try of the unit takes about 60-100 s.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 18D5C0 257 500` (smallest first).

Done in alch367 (matching-log "## alch367")
- No igMediaFile/igPsx2File/igMemoryFile twins are left (both classes miss 0x54/0x64/0x6C/0x90).
- func_0013D410 and its twin func_00165840 guarded with rows (96 diff each, same length): the
  name handling and the first open match; the folder blocks differ (row).
- func_001865A0: exact, bare (460 bytes; C89 declarations `table; entry; count; length; bits;
  firstTable; lastTable` gave every s-register; the `address` parameter is the running address).

What worked: `igStringRef name(fileName); if (!name._string || !strlen(name._string)) name = X;`
(operator=(const char*) is the target's inline); `_databaseFile.instantiate(func_00160E30(db))`
for the release-then-instantiate order. MWCC numbered the first six C89 locals of func_001865A0
in reverse (first declared -> s5): declare in the reverse of the wanted s0..s5 order.
Avoid: `igStringObj::getString()` on a slot-0x54 temporary or a `const igRef&` binding (+2 words).

Open targets, in order
1. func_0013D410 / func_00165840 (rows): one idea left, an igFolder member or helper that puts
   the folder pointer load after the pool test; solve one, copy to the other with mk5840.py.
2. func_00135FF0 (igArkCore shutdown, ~500 asm lines; many void* fields of igArkCore at
   0x40..0x68 to type first), func_00136910 (igArkCore setup/teardown, as large), igIGBFile
   vfunc6C, igCallStackTracer vfunc68, func_00156F10, func_00154A70, func_00155180.
3. Upper half from cands_range: func_00173680 (bitfield-heavy memory pool block header; size
   bits at 0x0/0x3/0x8/0xB: needs a bitfield struct first), func_00180430, func_00173C80, ...
4. func_0015E830 (arkRegister core), func_00146EA0 (row; one try left).
Skip: vfunc68__9igIGBFileFv (rename first) and the brief's Skip list.
Read: hard-functions rows for func_0013D410, func_00165840; matching-log "## alch367".
