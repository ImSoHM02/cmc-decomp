# alch252 chain hand-off (after alch303)
Scripts: `build/alch303/` (apply.py, guard.py, mv3.py, cands2.py, rowcheck.py; blocks b1..b7.txt
for func_00208650, c1.txt for func_00204CE0); set `R` with Edit (apply.py and guard.py already
point at alch303's worktree, so reset them to yours).
Done in alch303: func_00204CE0 (1DDC30, 160 bytes) exact, bare.
Guarded: func_00208650 (1DDC30), 12 register diffs; read its hard-functions row first.
Levers that worked
- A count with no `b` around it in the target is `int count = 0; if (list) count = list->_count;`,
  not a ternary (the ternary gives `beqz; b; lw; move`).
Open targets, in order
1. func_00204AB0 (1DDC30, ~30 words): if (!func_00204BF0(node, traversal)) { func_0022ED40(traversal,
   node); return; } then func_00204CE0, func_00204D80, the objects at 0xB0/0xB4 each call slot 0x7C
   with the fields at 0x30/0x34, then func_00204750. Needs the class of the 0xB0/0xB4 objects (a
   declared virtual at 0x7C taking one argument); func_00204CE0's prototype must come before it.
2. func_00208650: register dump (mwdump) of b1 to see why `count` is coloured first and the
   parameter last; then a form with `group` numbered before `i`.
3. igMemoryDirEntry::vfunc94 (0x1510D0): ~190 words, 0x120 frame with spilled locals (store-then-
   reload at 0xF0/0xB0($sp)); chunked copy via the file's slot 0x6C and the pool's 0xC0/0xC8. Big.
4. Candidates 400..1024 bytes from cands2.py through rowcheck.py (not yet run).
Later renames (not applied): as alch301's hand-off (igRef<T> destructors, vtable ctors).
Skip: as rename27's hand-off (git show 48438e7c:handoff/alch252.md), plus func_00219930.
Read: matching-log "## alch303"; hard-functions row for func_00208650.
