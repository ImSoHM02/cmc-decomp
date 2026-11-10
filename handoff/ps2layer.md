# PS2 layer hand-off (alch261; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-alch261 lines).
Log: `docs/matching-log.md` "## alch261", "## alch253". List: `py -3 build/tools-shared/worker_tools/alch245/cands2.py 120`.

## alch261
- `func_002468E0` exact and unguarded as `extern "C" asm void` with `.set noreorder`, `loop:` and `bc0f loop`.
  The gates' objdiff report gives 100%; `try.sh` still flags the split object's PC16 relocation (ignore it).
  MWCC's inline assembler refuses any branch to a function symbol ("illegal operand").
- `func_00246910`: full first body (199 of 203) in the alch261 worktree's `build/alch261/b1.blk` (lost with
  the worktree unless copied; the row describes it). Not in src: a guarded copy gave an equiv_check WARN (the
  checker compares `0x10000000+0x5000` with `0x10005000`). Blockers in the row: the game keeps the first
  chunk size in `v1` across `func_002468E0` (ours `s1`, also with a C function holding `asm { }`), and hoists
  `0x10005000` into `s3` (not cpatch9: that patch is the game compiler; the PS2 layer is unpatched 3.0.3, so the source shapes it), `lui at` per register store, `intr` sign-extended
  twice.
- `func_00245DA0`: four more spellings, all 13 (row). `func_00244690` was already `int`.

## Levers that work
- Status test: `asm("mfc0 %0, $12\n\tsrl $6, %0, 16\n\tand %0, %0, $6" : "=r"(status) : : "$6");` (owner ruling).
- One-line `asm("sync"); asm("sync.p");` compile to the two instructions.
- Variable reuse of a dead local for a count; packet cursor `char** pp` with `put8`/`put32`; Sony-style timer
  bitfields; emission order (a struct-assigning function waits for the next file-scope declaration).
- `build/alch261/put_guarded.py UNIT.c BLOCKS` puts blocks in as guarded bodies (try.sh --keep only keeps exact).

## Open targets, in order
1. `func_00246910`: start from the row; try Sony-style `*(volatile u_int *)ADDR` register writes (the `lui at` per store; accepted since alch26) and a `char`-returning Status inline.
2. `func_00261070` (row, 24), `func_0023E8F0` (row, 9: something in `v0`), `func_00246C40` (row, 60).
3. `func_00245DA0` (row, 13): a `getChan(a)` inline shared with `func_00245F70`/`func_00246040`, or a
   colouring dump.
4. `func_00240FA0`, `func_0024DA70`, `func_0024A0E0`, `func_00246550`, then cands2, smallest first.

## Tooling
- The guard refuses compound shell commands with heredocs or pipes into scripts: write script files with the
  editor and run them as single plain commands.
