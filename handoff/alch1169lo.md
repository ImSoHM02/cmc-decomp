# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch431)
Scripts: `build/alch431/` (alch429's .py plus `mkv.py` (a3 variant builder), `mk64.py`,
`mk64b.py`, `mk64c.py` (vfunc64 b7 -> b8 -> b9 -> b10)). R is set in guard.py, row1/row2.py,
log2.py; set it in the others with the Edit tool. One try ~40 s. equiv_check reads the objdiff
base object: rebuild it first with `ninja -j4 build/objdiff/src/alchemy/alchemy_1169E0.c.o`,
then `build/tools-shared/venv/Scripts/python.exe tools/equiv_check.py --unit ... --function ...`.

Done in alch431 (matching-log "## alch431")
- igArenaMemoryPool `vfuncE4` (0x17C5F0) now a guarded draft, 618 vs 620, 435 lines differ,
  equiv NOTE (no WARN). Lever: `int chunk = n + 12; total += (chunk + 7) & ~7;` (the `int`
  intermediate stops the fold to `+ 19`); C89 `char* raw; char* p;` for p s0 / raw s1.
- igEventTracker `vfunc64` (0x141490): still INCLUDE_ASM (WARN), 252 -> 181 diffs; the row
  (line ~824) lists the three changes (a)-(c) to rebuild the draft from alch405's b6.txt.

Open targets, in order
1. igEventTracker `vfunc64`: the WARN `original load ?+0x5:bs` (find where the target's +5
   load is that ours lacks; the flag-0x1 walk already has the same shape), then p/flags colour.
2. igArenaMemoryPool `vfuncE4`: the sentinel's fresh `li -4` (row) and guard in s2.
3. igMallocMemoryPool `vfuncE4`: the count/total s-register swap (dump of the colouring).
4. igArenaMemoryPool `vfunc184` (1064); then cands_range 400-1200, largest first.
5. vfunc90 (row, alch426), vfuncEC's last `andi`, vfunc60's grow-test swap (rows).
Skip: the alch431 brief's skip list; allocator family (func_00177EE0, func_00177130);
func_00155FA0, func_00157810.
Avoid: awk, printf with backticks, `$(...)` in commands (the harness refuses them); use scripts.
