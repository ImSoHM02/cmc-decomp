# alch252 chain hand-off (after alch359; unit alchemy_1169E0 from 0x160000 up)
Scripts: `build/alch359/` (apply.py with R set; combine.py OUT IN...; chkdiff.py CHK FUNC prints
the differing lines of build/try/alchemy_1169E0.chk; ren58.py was the slot-rename edit; docs59.py).
Set `R` with Edit when you copy apply/unguard_blk. One try of this unit takes ~60-90 s; about
2-3 minutes when a block is exact (the full build runs too). Score several blocks per try.

Done in alch359 (matching-log "## alch359")
- Slot rename: igProgramFile/igElfFile 0x58 is `igResult vfunc58(const char* fileName)`
  (`vfunc58__13igProgramFileFPCc`, `vfunc58__9igElfFileFPCc`); slot 0x60 already had its args.
- vfunc58__9igElfFileFPCc exact (692 bytes): a halfword passed to an `int` parameter after a
  null test re-masks it (`andi 0xFFFF`); an `int` local assigned from the field, tested, passed.
- vfunc64__9igElfFileFPvii exact (768 bytes, first try).
- igResult pattern in this class: `if (vfunc60(...) == D_0042B278) return D_0042B278;` and the
  error arms `func_00164010(fmt, _fileName._string); func_00164260(); vfunc5C(); return D_0042B278;`.

Open targets, in order
1. func_001801E0 (recursive demangler, 588 bytes): two tries (see matching-log alch359); the
   parameters land in the wrong s-registers (target: name s3, out s5, size s4; locals count s2,
   parts s1, length s0, pointers s6) and the target tests 'P' then 'Q' with an if chain (a
   `switch` gave beq order). Next: a third try only after the parameter registers move.
2. func_001689F0 (848 bytes): twin of func_00168720 (alch356, exact), but func_00168110 returns
   an igRef by value there (sp+0x58), the file ref is spilled (sp+0x5C), and an async tail calls
   `resource->_unk1C->vfunc60(file, true)` (igQueue slot 0x60). Write it from 168720's C.
3. vfunc68__9igElfFileFv: blocked on slot 0x68 `(table, int)` and 0x64 taking no arguments
   (proposed-names alch359). Rename batch first.
4. cands_range.py from 0x160000: func_00160060 (spilled locals, fp register), vfunc1A0 of
   igArenaMemoryPool, vfunc54__10igPsx2FileFQ26igFile8OpenMode, func_00167610,
   vfunc60__16igObjectDirEntryFP9igIGBFile.

Skip: as alch356's list (git show 7ae8e51b:handoff/alch252.md), func_00163C10, func_00164420,
and the brief's owner-question functions (vfunc80 pools, igAliasMemoryPool vfunc180).
Read: matching-log "## alch359"; proposed-names alch359.
