# alch252 chain hand-off (after alch304; unit alchemy_1169E0 only)
Scripts: `build/alch304/` (apply.py, guard.py, mv3.py, cands2.py, rowcheck.py; v1..v4.txt are
the vfunc94 drafts). Set `R` in each with Edit to your worktree; rowcheck.py's `units` is
`("alchemy_1169E0",)`.
Done in alch304: igMemoryDirEntry::vfunc94 (0x1510D0) guarded, 158 diff of 195 words.
Read its hard-functions row (next to the vfunc78 row) first.
What worked on vfunc94
- Plain C from the matched `vfunc7C` (the read side): file fields loaded first in the target's
  order, `n = n < remaining ? n : remaining` for the movz, `n` reused for the aligned place.
  Every register and spill slot already matches; MWCC spills whole variables, nothing special.
- Statement order is kept by the scheduler: `done += n` before the place update moved it (v3).
What to avoid
- A static inline `bool` helper around func_00160B00 folds away (v2, same code).
- `place += n; place %= chunkSize;` adds in s3 in place (v4).
Open targets, in order
1. The `sltu zero,v0; xori 1; beqz` test after func_00160B00 (vfunc94, vfunc78, func_0014B300,
   func_00169540 in this unit; update__10igDataPumpFl elsewhere). One solution unlocks several.
   Untried: a non-static inline member on igMetaField/igObject (header owned by rename28 this
   round), and the bool-declared prototype together with `!f()` inside an `&&` (alch277 tried
   it alone).
2. vfunc94's join-block register (place + n in a0, target v1) once (1) is in.
3. Candidates of 100..256 instructions: `py -3 build/alch304/cands2.py 256 > build/alch304/cands.txt`
   then `py -3 build/alch304/rowcheck.py build/alch304/cands.txt 100 256` (not yet run).
4. func_00204AB0 and func_00208650 (1DDC30, alch303's hand-off) belong to the 1DDC30 lane now.
Skip: as rename27's hand-off (git show 48438e7c:handoff/alch252.md), plus func_00219930,
func_0015D390 (rename28) and every function with a hard-functions row.
Read: matching-log "## alch304"; hard-functions rows for vfunc94 and vfunc78.
