# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch407)
Scripts: `build/alch407/` (apply.py, guard.py, addrow.py, addlog.py with R set; opdiff.py CHK
prints the differing runs of `build/try/alchemy_1169E0.chk`; mkov.py BLOCK NAME writes
`build/alch407/ov.c`, the unit with BLOCK in place of NAME's INCLUDE_ASM line, for
`tools/mwdump.py src/alchemy/alchemy_1169E0.c NAME --src-override build/alch407/ov.c`). A block
file starts with a `//== NAME` line (mangled name). One try takes ~40 s, one mwdump ~60 s.
mwdump_read: the function list repeats every `vfunc64`; the new one is the id that differs
from a dump without the override (1222 for igEventTracker vfunc64).

Done in alch407 (matching-log "## alch407")
- func_00148F10 (740 instr, igIGBFile meta-object buffer reader) written whole, guarded at 696
  (block `build/alch407/b3.txt`, row in hard-functions). Same control flow; layout levers kept:
  found arm nested with the version-mismatch return after it, `else if (hasFields && D_0046E820)`.
  Left: the two igRef builders (target loads the new list into s0 at the constructor's null
  test; try an inline setter taking the pointer by value), and frame slots: target keeps
  fieldShorts/hasFields/record base/i in slots, words in s7. The loop part of the opdiff has
  not been read yet: start there.
- igEventTracker vfunc64: one mwdump of alch405's b6. Colouring order flags (degree 189) -> s0,
  i (233) -> s1, p (231) -> s2; first coloured takes s0, so p needs the lowest degree: shorten
  p's range (flag-0x1 block on its own pointer copy). Row updated. vfunc64 is bare INCLUDE_ASM
  (b6 drew an equiv_check WARN: a byte load at +5 the draft lacks).
- Handbook: the IGB meta-object buffer layout (game-engine.md, after the alch64 igIGBFile bullet).

Open targets, in order (cands_range 500-1200 outside the allocator family)
1. igEventTracker `vfunc60` (1096, encoder twin of vfunc64; field order and flag bits in the
   handbook bullet "igEventTracker's stored event record") and `vfunc90` (1176, the formatter).
2. func_00148F10 per its row (one inline-setter try, then C89 declarations for the loop).
3. vfunc64 per its row (p's live range), func_00135790 (8 diffs, frame slots; see its row).
Skip: the alch407 brief's skip list; allocator family (vfuncE4, vfunc184, func_00177EE0,
func_00177130); func_00155FA0, func_00157810.
