# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch426)
Scripts: `build/alch426/` (alch423's .py; R set in guard.py and addrow.py only, set it in the
others with the Edit tool). opdiff.py reads `build/try/UNIT.chk`; filter with
`grep -v "jal \|^== \|NAME+0x"`. One try of vfunc90 ~60 s. equiv_check reads the objdiff base
object: rebuild it first with `ninja -j4 build/objdiff/src/alchemy/alchemy_1169E0.c.o`.

Done in alch426 (matching-log "## alch426")
- igEventTracker `vfunc90` (the formatter, 1175 instructions) guarded at 1171 vs 1175 (417 lines
  in the aligned op diff), equiv WARN; the source in commit 938e527c is the draft (block
  `build/alch426/v90b.txt` plus `case 0: continue;` in the `d` loop). Its header slot now returns
  `char*` (the asm returns the buffer). Row in hard-functions.md (alch426) has the levers.
- igVertexArray2Helper `vfuncEC`: `bits - shift - isSigned` no change (985 vs 986); not committed.

Open targets, in order
1. vfunc90 (row): one-case `switch (copy._type) { case 8: ... }` alone for the target's `beq`+`b`;
   the default-format test's out-of-line `D_003F0018` load; why MWCC hoists `&copy._x40` and
   `&copy._callStack` into s5/s6 (the source of the WARN's `store ?:w`).
2. cands_range (500-1200 instr, none has a row): igMallocMemoryPool `vfuncE4` (500, 0x182830),
   igArenaMemoryPool `vfuncE4` (620, 0x17C5F0), igEventTracker `vfunc64` (728, the decoder,
   0x141490; its field order is in game-engine "alch405"), igArenaMemoryPool `vfunc184` (1064).
3. vfuncEC's last `andi` (row: inline helper or dump next; 4 spellings tried in total).
4. vfunc60's grow-test register swap (row).
Skip: the alch426 brief's skip list; allocator family (func_00177EE0, func_00177130);
func_00155FA0, func_00157810.
