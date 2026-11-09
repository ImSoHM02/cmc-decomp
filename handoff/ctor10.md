# ctor10 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor10"; `handoff/ctor9.md` for the recipe and scripts.

## Done (each byte-identical on a full build, gates 4/4, 0 WARN/HIT, 0 worse)
- 0x1520F0 `__nw__12igMemoryPoolFUiiP12igMemoryPool` (`malloc(extra + size)`, pool unused) and
  0x152100 `__dl__12igMemoryPoolFPv` (`free`), declared static members in igMemoryPool.h.
  func_00155C00/E00/FA0 (asm) link through the new names.
- ivts in C with `new (0, D_00470AA0) T` (1169E0): igArenaMemoryPool, igAliasMemoryPool,
  igStackMemoryPool, igMallocMemoryPool. One commit each.
- igTraversalFunctionList (1DDC30): the vtable at 0x46C570 is `igTDataList<igTraversalFunction>`
  (slots 0x44 = 0x238560, 0x54 = 0x2383A0 are the template's; getMeta is igDataList's).
  Named `__vt__39igTDataList<PFP11igTraversalP6igNode_i>` and the two members
  `vfunc44__39igTDataList<PFP11igTraversalP6igNode_i>Fv` / `vfunc54__...Fv`; the class now derives
  from the template; the two weak members are INCLUDE_ASM (`func_00238560`, `func_002383A0` file
  names) under the mid-unit template rule. ivt in C.

## Left
1. 0x109260: one direct-return arkRegister (probe1.py) already overflows small data (>64KB, GPREL16);
   next: compare .sdata/.sbss of 1027D0.c.o before/after with objdump -h to see what the compiler adds.
   igVertexArray2/igDataPump stay unconverted.
2. Note: splat re-splits after any `config/symbol_addrs.txt` edit; a full build then takes ~3 min.
   Without a vtable name in symbol_addrs a new template vtable lands in `.dead` and the link fails.

## Scripts (build/ctor10/)
`fb.sh`, `syms.py`, `pool_ivt.py` (pool ivts), `tfl.py` (the igTraversalFunctionList change),
`vtdump.py ADDR [N]` (vtable words of orig with names), `bdiff.py`, `retdirect.py`, `jals.py`.
