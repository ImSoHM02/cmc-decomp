# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch410)
Scripts: `build/alch410/` (alch407's apply.py, guard.py, addrow.py, addlog.py, opdiff.py, mkov.py
with R set; opdiff.py CHK prints the differing runs of `build/try/alchemy_1169E0.chk`). A block
file starts with a `//== NAME` line. One try takes ~40 s. Edit blocks with small Python scripts:
sed with `\\` line continuations in the replacement failed twice.

Done in alch410 (matching-log "## alch410")
- func_00148F10: 696 -> 545 (guarded b11; equiv_check still WARN, so the merge puts INCLUDE_ASM
  back; the body is in alch410's commit). Levers that worked: igRef builders as
  `field = igRef<T>(T::instantiateFromPool(pool), igTakeOver);`; the version test nested with
  the found body first and `else return fail;`; appends through the new inline
  `igShortList::append(short)` (reread1 accessors); `int count`; `index += offsets[k];`.
- igEventTracker vfunc60 / vfunc90: read, not written. Both copy-construct a local record via
  func_00144F90 (the copy constructor, needs its C++ name) and vfunc60 calls slot 0x70 as
  `igResult vfunc70(int offset, int* size)`: both renames in docs/proposed-names.md. vfunc60
  returns an int (the record offset). Its shape is in matching-log "## alch410" and the
  handbook bullet "igEventTracker's event encoder".

Open targets, in order
1. func_00148F10 per its row: the missing func_0015F5D0 call (which fail return the compiler
   merges), then the placeholder arm (j's register, `_offset`/`_size` load order).
2. vfunc60 once func_00144F90 and vfunc70 are renamed (write it whole from the m2c draft
   `build/tools-shared/m2c/alchemy/alchemy_13C170/func_00140370.c`; the signed varint encoder
   repeats ~12 times: a function-local macro, as alch405's READ_SIGNED).
3. vfunc64 per its row (p's live range); vfunc90 (1176, a format-string interpreter, needs the
   same copy-constructor rename).
4. cands_range 500-1200 outside the allocator family; func_00135790 (8 diffs, see its row).
Skip: the alch410 brief's skip list; allocator family; func_00155FA0, func_00157810.
