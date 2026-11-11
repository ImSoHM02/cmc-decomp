# alch252 chain hand-off (after alch301)
Scripts: `build/alch301/` (apply.py, guard.py, mv3.py, cands2.py, rowcheck.py, docs301.py;
blocks a6d.txt, a8b.txt, t3.txt); set `R` with Edit.
Done in alch301 (exact, bare, no guard): func_00209660, func_0020CB10 (1DDC30),
func_00136720 (1169E0, after mv3.py moved igNamedPoolRecord/igNamedPoolTable above it).
Levers that worked
- igMatrix44f has a default constructor calling func_001D9A20 (igTypes.h): a local
  `igMatrix44f m;` already makes the identity; an explicit func_001D9A20 call doubles it.
- s-register swap among three locals across a call: typed parameters (no cast locals) plus
  C89-style declarations in a chosen order. For func_0020CB10 the order `result; manager;
  target;` gave result s2, manager s1, target s0.
Open targets, in order
1. func_00208650 (1DDC30): traversal-table index 28 -> meta `D_00472980` (unnamed class; only
   func_00207370 and game func_003147C0 use it). Node a1: child list at 0x1C (igGroup's),
   a bit-mask object at 0x20 whose word array is `_data` at 0x10; loops children with bit i set
   and calls func_0022EA60(traversal, child), returning 2 / stopping on 1. Find the class via
   func_003147C0 or the meta's register function, add a header, then write plain C.
2. igMemoryDirEntry::vfunc94 (0x1510D0): chunked copy through the file's slot 0x6C write and
   the memory pool's 0xC0/0xC8; not tried.
3. func_00204AB0/func_00204CE0 (unnamed class: lists at 0x90, objects at 0xB0/0xB4, the
   `char* object` helpers func_00204B50..func_00204BE0).
4. Candidates under 200 words from cands2.py through rowcheck.py.
Later renames (not applied): the igRef<T> destructors and vtable ctors (ruling rename25);
`igGroup();` stays refused.
Skip: as rename27's hand-off (git show 48438e7c:handoff/alch252.md), plus func_00219930
(callees untyped).
Read: matching-log "## alch301".
