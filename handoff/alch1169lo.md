# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch405)
Scripts: `build/alch405/` (apply.py, guard.py, addrow.py, addlog.py with R set; opdiff.py CHK
prints only the differing runs of `build/try/alchemy_1169E0.chk`; mk*.py derive one block from
the previous). A block file starts with a `//== NAME` line (mangled name), or try.sh does nothing.
One try takes ~50 s.

Done in alch405 (matching-log "## alch405")
- igEventTracker `vfunc64` (0x141490, 725 instr) written whole, guarded at 252 diffs (block
  `build/alch405/b6.txt`; row in hard-functions). Same length as the target. What is left is
  register order only plus one pointer copy: target p `s0` (the `offset` register), i `s1`,
  flags `s2`; ours keeps flags in `s0`. Tried: declaration orders p,i,flags / flags,i,p /
  i,flags,p, flags reused for the decoded type (needed: the loop's type shares flags' `s2`),
  `static inline` read helpers `p = readEventSigned(p, &x)` (598 diffs, much worse: avoid).
  Next: a mwdump of the colouring for p/flags, or the flag-0x1 block with its own pointer
  (the target walks `v0 = s0 + 4` -> `a3` -> `s0 = a3 + 1` there).
- igEventRecord: padding at 0x20 and 0x3C split into `_x20`, `_x24`, `_x28` (const char*),
  `_x3C` (const char*). Handbook: the stored record's layout (game-engine.md, after the
  igMemoryPool 0xFC-0x134 bullet).

Open targets, in order (cands_range 500-1200 outside the allocator family)
1. func_00148F10 (740 instr, igIGBFile vertex-data builder; m2c in
   `build/tools-shared/m2c/alchemy/alchemy_146B20/func_00148F10.c`): ~20 callees, many igRef
   stack slots; igRef fields from func_0012BBE0/func_0012C930/func_0012CB50, a `_unknown60 < 4`
   split (3 or 6 floats), a loop over 0x7C records. Not started.
2. igEventTracker `vfunc60` (1096, the encoder twin of vfunc64: reuse the vfunc64 field order
   and flag bits from its row/handbook bullet) and `vfunc90` (1176, the formatter).
3. vfunc64 per its row (one mwdump).
4. func_00135790 (8 diffs, frame-slot order; see its row).
Skip: alch403/alch405 brief skip lists; allocator family (igMallocMemoryPool/igArenaMemoryPool
vfuncE4, vfunc184, func_00177EE0, func_00177130); func_00155FA0, func_00157810.
