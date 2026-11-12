# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch427)
Scripts: `build/alch427/` (alch426's .py; R set in guard.py and addrow.py only, set it in the
others with the Edit tool). opdiff.py reads `build/try/UNIT.chk`; filter with
`grep -v "jal \|^== \|NAME+0x"`. One try of vfuncE4 ~50 s. equiv_check reads the objdiff base
object: rebuild it first with `ninja -j4 build/objdiff/src/alchemy/alchemy_1169E0.c.o`.
A block for a function that is already guarded starts with a `#nm` line.

Done in alch427 (matching-log "## alch427")
- igMallocMemoryPool `vfuncE4` (0x182830) guarded at 498 vs 498, 194 lines differ, equiv OK;
  block `build/alch427/e4m7.txt` is the committed draft. Registers only: target count param s0,
  total/size s1, header s2; ours count s1, total/header s0. The size loop is exact but for
  registers (`bool fits` statement + if/else `extra = 12`/`4`; see the log for what failed).
- `igMallocBlockHeader` (igMallocMemoryPool.h) now has word 2's high bits and inline
  `init(size, index, used)`, `block()`, `span()`: reuse them for the arena twin's header writes
  if its chunk header has the same writer (compare with `igArenaChunk::init`, report5's row).

Open targets, in order
1. igArenaMemoryPool `vfuncE4` (620, 0x17C5F0): write it from `e4m7.txt` (the sibling).
2. igMallocMemoryPool `vfuncE4` (row): a dump of the s-register colouring; `init`'s statement
   order in the large path. Tried and worse: `sizes[i]` passed straight to `init` (472).
3. igEventTracker `vfunc64` (728, the decoder; row: p/i/flags colouring).
4. igArenaMemoryPool `vfunc184` (1064); then cands_range 400-1200, largest first.
5. vfunc90 (row, alch426), vfuncEC's last `andi`, vfunc60's grow-test swap (rows).
Skip: the alch427 brief's skip list; allocator family (func_00177EE0, func_00177130);
func_00155FA0, func_00157810.
