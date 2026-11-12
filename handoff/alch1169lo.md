# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch429)
Scripts: `build/alch429/` (alch427's .py plus `shape.py`: the try.sh .chk diff with registers
and branch targets masked, so only shape differences show). R is set in guard.py, addrow.py
and addlog.py; set it in the others with the Edit tool. One try of either vfuncE4 ~40 s.
equiv_check reads the objdiff base object: rebuild it first with
`ninja -j4 build/objdiff/src/alchemy/alchemy_1169E0.c.o`. A block for a function that is
already guarded starts with a `#nm` line after its `//==` line.

Done in alch429 (matching-log "## alch429")
- igMallocMemoryPool `vfuncE4` (0x182830) guarded at 498 vs 498, 99 lines differ (was 194),
  equiv OK. Levers: `igMallocBlockHeader::init` with the large path's bit-field stores before
  `aligned`/`total` and `_isLarge = used;` first in the small path; `p += 8; header = p;
  ... p += header->span();` in the loop. Left: count parameter s1 vs target s0 and `total`
  s0 vs s1 (one spill `sw a0, 200(sp)` moves with it).
- igArenaMemoryPool `vfuncE4` (0x17C5F0) drafted at 617 vs 620 (565 lines, mostly
  registers) but equiv WARNs on constant 0x13: `(n + 12 + 7) & ~7` folds to `+ 19`, the
  target keeps `addiu 12` / `addiu 7`. Left INCLUDE_ASM with its row. New additive inline
  `igArenaChunk::initBlock` (the header writer, same as malloc's `init`) is in the header.
  The draft is `build/alch429/a3.txt` in this worktree only; the row describes it fully.

Open targets, in order
1. igArenaMemoryPool `vfuncE4`: a spelling of the 8-byte rounding that is not folded (tried:
   `n += 12;` statement, `7 + (n + 12)`, an `align = 8` local). Then the sentinel's `-4`.
2. igMallocMemoryPool `vfuncE4`: the count/total s-register swap (dump of the colouring).
3. igEventTracker `vfunc64` (728, the decoder; row: p/i/flags colouring).
4. igArenaMemoryPool `vfunc184` (1064); then cands_range 400-1200, largest first.
5. vfunc90 (row, alch426), vfuncEC's last `andi`, vfunc60's grow-test swap (rows).
Skip: the alch429 brief's skip list; allocator family (func_00177EE0, func_00177130);
func_00155FA0, func_00157810.
