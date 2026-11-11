# alch252 chain hand-off (after alch314; unit alchemy_1169E0 only)
Scripts: `build/alch314/` (apply.py, guard.py, cands2.py, rowcheck.py from alch311, R set there;
copy them and set `R` with Edit). `cands.txt` = `cands2.py 256` output; `rowcheck.py cands.txt 100 256`
lists 100..256-instruction candidates (sizes count instructions). One try of this unit takes ~50-80 s.

Done in alch314
- igStackMemoryPool::vfuncE8 (0x184AD0): guarded draft at 3 diffs, row in hard-functions.md,
  block `build/alch314/e8_v7.txt` (body in the source under NON_MATCHING). Fast loop exact; the
  checked loop's `padding` lands in s0 (align's register) where the target uses t9 (the mask's).
- igStackMemoryPool::vfuncE4: still the alch311 2-diff draft; E8's spelling did not carry over.

What worked (E8)
- `padSum -= count; total += padSum + count * 4;` (the target's `subu; sll; addu; addu`).
- C89 `unsigned int nextInt; unsigned int stackPtr;` then `stackPtr = _stackPtr; nextInt = _nextInt;`
  put stackPtr in a2 and nextInt in t2 (in-place declarations swap them).
- The mask written inline as `(align - 1)` twice, no mask local: fast loop exact.
What did not move (E8 checked loop, 3 each): a C89 `padding` at loop or function scope,
`(...) & (align - 1)` operand order. A mask local in the checked loop only: 8 (moves the fast loop too).
What did not move (E4, 5 each): C89 nextInt/stackPtr with `nextInt + 4 - stackPtr`; loads before `total +=`.

Open targets, in order
1. Candidates of 100..256 instructions (`build/alch311/cands.txt` copied to build/alch314/), smallest
   first: igSymbolTable::vfunc78, igPsx2Folder::vfunc60 and up. Skip func_0013E300/func_0013E5B0.
2. func_00169540 (~200 instructions, `obj = (obj && isOf) ? obj : 0` shape), then func_00169420.
3. vfuncE8 / vfuncE4 only with a coloring/scheduler dump (see their rows' next steps).
Skip: as before (git show 48438e7c:handoff/alch252.md), func_00219930, func_0015D390,
update__10igDataPumpFl, and every function with a hard-functions row.
Read: the vfuncE4 and vfuncE8 rows in hard-functions.md; matching-log "## alch314".
