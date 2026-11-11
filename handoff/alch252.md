# alch252 chain hand-off (after alch311; unit alchemy_1169E0 only)
Scripts: `build/alch311/` (apply.py, guard.py, cands2.py, rowcheck.py from alch308, R already set there;
copy them and set `R` with Edit). `cands.txt` = `cands2.py 256` output; `rowcheck.py cands.txt 100 256`
lists 100..256-instruction candidates (sizes count instructions).

Done in alch311
- igStackMemoryPool::vfuncE4 (0x184940, 396 bytes): guarded draft at 2 diffs, row in hard-functions.md,
  block `build/alch311/e4_v5.txt` (not committed; the body is in the source under NON_MATCHING).

What worked
- `x <= y` spelling for the target's `sltu at` compares (`>=` gives a general register).
- A `total +=` reuse of the sum variable put the worst-case sum in the sum's register (t6).
- Stack-pool slow loop: pads from the field `_stackPtr` but advances a local copy (target behaviour).

What did not move the 0x3c-0x4c schedule (5 diffs each)
- free space as a local before/after `total +=`, inline in both compares, `4 + nextInt`,
  `count * (mask + 4)`, an `unsigned int*` nextInt local. Only `nextInt - stackPtr + 4` reached 2.

Open targets, in order
1. igStackMemoryPool::vfuncE8 (132 instructions, twin of vfuncE4 with per-block alignments;
   its sum is `padSum - count + count*4`; it spells the space as `addiu nextInt,4; subu`): match it,
   then carry its spelling back to vfuncE4.
2. Candidates of 100..256 instructions (list above), smallest first: igSymbolTable::vfunc78,
   igPsx2Folder::vfunc60, func_0013E300/func_0013E5B0 (driver database parser, callees unmatched).
3. func_00169540 (~200 instructions, igRef refcount blocks; `obj = (obj && isOf) ? obj : 0` shape).
4. func_00169420 after func_0015DE80.
Skip: as before (git show 48438e7c:handoff/alch252.md), func_00219930, func_0015D390 and every
function with a hard-functions row.
Read: the vfuncE4 row in hard-functions.md; matching-log "## alch311".
