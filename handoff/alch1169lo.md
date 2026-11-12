# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch393)
Scripts: `build/alch393/` (apply.py, guard.py, addrow.py, addlog.py with R set; mk60*.py build
func_00160060 variants from the guarded body; put60.py writes one back). One try takes ~50 s.

Done in alch393 (matching-log "## alch393")
- igIGBFile vfunc68 (1060 bytes): exact. vfunc6C's twin: `if (func_X(this) == D_0042B278)
  return 0;` per step, `imf`/`smf` set as in func_00148BB0, `if (!_sharingState) {...} else
  {...}`, `_autoWriteFilePostProcessState == true`. Guarded callees need prototypes above it.
- func_00173680: guarded, 202 diffs, row. It is dlmalloc's systrim; its header writes are
  `igArenaChunk::init` (the four top-byte fields already exist there), so it shares
  func_0016E4E0's `init` register puzzle. Prototype now returns int.
- func_00160060: guarded body now 31 diffs (`short limit;` declared first). Row updated.

Open targets, in order
1. Solve `igArenaChunk::init` (rows func_0016E4E0, func_00173680): two call sites now.
2. igArenaMemoryPool vfuncF0 (392 instr), igMallocMemoryPool vfuncD4/vfuncE4: not started.
3. func_00136910 (408 instr), func_00135FF0: not started (igArkCore fields 0x40-0x68 need types).
4. func_00160060: C89 order for endianSwap/data/count s-registers (row has the target's map).
5. func_0016F880 (187) row; func_00170FC0/func_00173C80 (left).
Skip: igMediaFile/igPsx2File vfunc54 (clear lane), the brief's skip list.
Avoid: a void helper with `short& limit` in func_00160060 (92); no `top` local is worse in 173680.
Note: src line ~18601 has a stray `//== vfunc60__16igObjectDirEntryFP9igIGBFile` comment line
(a block header left in the source by an earlier lane); harmless, worth deleting in a cleanup.
