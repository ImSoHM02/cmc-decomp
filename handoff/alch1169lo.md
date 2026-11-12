# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch400)
Scripts: `build/alch400/` (apply.py, guard.py, addrow.py, addlog.py, opdiff.py with R set;
hdr*.py/ed1.py/mv.py one-off edits). opdiff.py CHK prints only the differing runs of a
try.sh `.chk`. One try takes ~50-70 s. A block whose first `X::Y(` line is not the target
function (an inline member defined in the block) is scored under that name: put such
definitions in the source outside the guard instead (alch400 did this for setRegistryFile).

Done in alch400 (matching-log "## alch400")
- func_00135790 (0x135790, 508 instr, ark core init stage 2): guarded draft, 8 diffs, stack
  slots only. Row in hard-functions.md. The four `igTakeReference()` tag bytes land at
  0x70-0x7C and the four discarded igResult slots at 0x60-0x6C; the target has them the
  other way round (each group in source order). Copy-init `igRef<T> x = igRef<T>(...)`
  changes nothing. igArkCore fields 0x0C-0x68 and 0x38C now typed; new inline
  `igRegistry::setRegistryFile` (declared in igRegistry.h, defined in alchemy_1169E0.c
  above the guard because igFile is incomplete in the header).

Open targets, in order
1. func_00135790's slot order: find a matched 3.0b52 function with both a take-over tag
   byte and a discarded sret call and see which comes first in its frame; then try that
   source shape (one try; the body is otherwise exact).
2. cands_range 500-900 smallest first, outside the allocator family and the skip list:
   func_00177EE0 (608, arena pool helper: check it is not allocator-family), func_00177130
   (876), func_0014F7D0 (892, hex dump with a 64-bit address and a switch on width),
   func_00148F10 (740, vertex-data field builder, very branchy). func_00155FA0 (532) walks
   igNamedPoolTable's 40 records of 0x90 bytes (same unknown record type as func_001575E0):
   skip until that record type exists.
3. vfuncF0's header block and igMallocMemoryPool vfuncD4/vfuncE4 (alch396's notes, rows).
Skip: the brief's skip list (alch400), igPsx2File vfunc54 (colour10).
