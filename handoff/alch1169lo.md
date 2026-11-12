# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch390)
Scripts: `build/alch390/` (apply.py, guard.py with R set; mke.py made the exact variant from
e6c_c.txt; docs390.py wrote the docs). One try of the unit takes about 40-60 s.
Blocks: e6c_e.txt (igElfFile vfunc6C, exact, applied).

Done in alch390 (matching-log "## alch390")
- igElfFile vfunc6C (0x180430, 1160 bytes, the symbol demangler): exact, bare, build OK.
  Asks a ruling: `parts = *(p += 3) - '0';` (a separate `p += 3;` gives 243 diff).

What worked
- The found arm first: `if (p) { length = p - name; } else { ...; return }`.
- Swapping which variable plays which role (p reused as the end scanner, a new `first` for the
  start scanner) fixed an s1/s2 swap that declaration order did not.
- `D_003F0430[i].name` on a unit-local `{code, name}` struct array relocates as the target's
  `D_003F0434`; no second symbol needed.

Open targets, in order
1. igArenaMemoryPool vfuncF0, igMallocMemoryPool vfuncD4/vfuncE4, func_00173680: not started.
   All write the igMallocBlockHeader bitfields (byte-wise and/or on 0x0, 0x3, 0x8, 0xB); no
   matched function writes that header yet, so expect the bitfield store order to be the work.
2. func_00170FC0 (160 diff, drafts fc0.txt/fc0b.txt from alch377): left after two tries. Seen
   in alch390's re-run: low/high in s6 (ours s4) and used/count s5/s4 (ours s6/s5); the target
   recomputes `sltu v1,end,low` after the first report arm (branch-target copy). Then
   func_00173C80 as its twin.
3. cands_range 116A00-18D5C0 100-500: func_0013CEF0 (200), func_0015E830 (214 diff, alch355
   blocks), igMediaFile vfunc54 (284, two jump tables), func_00136910 (408), func_00135FF0.
4. igIGBFile vfunc68 waits for the slot rename in proposed-names (alch390 line).
5. Rows: func_0016F880 (187), igObjectDirEntry vfunc60 (77), func_00160060 (35), func_0016ED50.
Avoid: `_isLarge == 1 && _isFree` in func_0016F880; more prologue spellings for func_0016ED50.
