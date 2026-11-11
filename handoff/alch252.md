# alch252 chain hand-off (after alch308; unit alchemy_1169E0 only)
Scripts: `build/alch308/` (apply.py, guard.py, cands2.py, rowcheck.py, findpat.py, mv3.py from isof1;
mvrow.py/mvrow94.py move a hard-functions row to done; addlog.py). Set `R` in each with Edit.

Done in alch308
- `func_00160B00` is now declared `bool` in this unit; igDirEntry/igMemoryDirEntry `vfunc98` return `bool`.
  The full build stayed byte-identical. `isNotOfType` (ruling isof1) stays as before.
- igMemoryDirEntry::vfunc78 (372 bytes) and vfunc94 (780 bytes) exact and bare; rows moved to
  hard-functions-done.md, details in matching-log "## alch308".

What worked
- s-register order inside a block followed the C89 declaration order, not the assignment order
  (vfunc78: `int size; int count; char* data; ...` gave size s4, count s3, data s7).
- `int` instead of `unsigned short` for a local loaded with `lhu` changed the colouring (21 to 7 diff).
- A temp register (a0 vs v1) at a join moved with the statement order: put the statement whose temp the
  target computes right after the one it follows (vfunc94: `src += n;` then `place = ...`).

Open targets, in order
1. func_00169540 (~200 instructions, igRef refcount blocks, two func_0015E060 calls, a loop over
   func_0013B450): the object test is `beqz v0; nop; b; nop; move s0,zero`, a ternary-like
   `obj = (obj && isOf) ? obj : 0` shape, not the sltu/xori pattern; draft from m2c first.
2. func_00169420 after func_0015DE80 (same isNotOfType shape on the meta-level test, if one exists).
3. Candidates of 100..256 instructions (`cands2.py 256`, then `rowcheck.py cands.txt 100 256`; not run).
4. update__10igDataPumpFl (alchemy_238790, another unit): likely isNotOfType over func_0015DE80.
Skip: as before (git show 48438e7c:handoff/alch252.md), func_00219930, func_0015D390 and every
function with a hard-functions row.
Read: matching-log "## alch308" and "## isof1".
