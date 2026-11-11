# alch252 chain hand-off (after alch356; unit alchemy_1169E0 from 0x160000 up)
Scripts: `build/alch356/` (apply.py, unguard_blk.py with R set; split.py SRC OUT NAME...;
chkdiff.py CHK FUNC prints the differing lines of build/try/alchemy_1169E0.chk; mvrows.py
DONEFILE NAME...; appendto.py DOC FILE). Set `R` with Edit when you copy apply/unguard_blk.
One try of this unit takes ~60-90 s; about 2 minutes when a block is exact (full build too).

Done in alch356 (matching-log "## alch356")
- func_00168720 exact (720 bytes): inline igIGBFile pool setters (as igResource's, sig31) and
  a new inline `igDirectory::setName(const char*)`. With the pool setters alone the `_name`
  store still put `&file->_name` in a register (61 diffs): every igRef/igStringRef field set in
  such a function needs the member-setter form.
- func_00169890 exact (632 bytes): the four cast selects through `igDynamicCast<T>`.
- vfunc70__9igElfFileFv exact (656 bytes, first build): straight printf/newline pairs.
- func_00163C10: 2 more tries, both worse; stays guarded (row; only an mwdump is left).

Open targets, in order
1. vfunc58__9igElfFileFv: blocked on slot signatures (0x58 returns igResult, 0x60 takes
   five arguments; docs/proposed-names.md alch356). Write it after the rename batch.
2. cands_range.py from 0x160000: func_00160060 (spilled locals), func_001801E0 (recursive name
   formatter), vfunc1A0__17igArenaMemoryPoolFv, vfunc64__9igElfFileFPvii, func_00188930,
   vfunc54__10igPsx2FileFQ26igFile8OpenMode, func_001689F0, func_00167610,
   vfunc60__16igObjectDirEntryFP9igIGBFile. Harder: func_001865A0, vfunc168 (20 field names),
   func_00170FC0 (arena chunk bitfields), vfuncF4__18igMallocMemoryPoolFPv (block-header bits).

Skip: as alch350's list (git show 7ae8e51b:handoff/alch252.md), func_00163C10, func_00164420,
and the brief's owner-question functions (vfunc80 pools, igAliasMemoryPool vfunc180).
Read: matching-log "## alch356"; hard-functions row func_00163C10.
