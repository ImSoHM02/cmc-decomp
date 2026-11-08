# PS2 layer hand-off (alch141; units `alchemy_23DC20` to `alchemy_261EF0`)

Read `docs/matching-log.md` "## alch141" and "## alch97". Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`,
`-lang c++` (`-lang c` breaks the 8-byte struct copies). `func_00244690` now returns `int` everywhere.

## This lane
- Exact and linked (6): `func_00257D30`, `func_00259A70`, `func_0025B1F0`, `func_00246400`, `func_00246520`,
  `func_00241F60`. NON_MATCHING drafts in src with rows: `func_00251EF0`, `func_00251FD0`, `func_00260FB0`,
  `func_00246DA0`. Row only: `func_0024D430`.

## Levers that work
- `volatile signed char _state : 7;` on `Ps2Thread` (ruled); re-read a global array element instead of a local pointer.
- A function with a struct assignment goes in an `extern "C" { }` block (emit order).
- Declaration order of locals picks registers (first declared, lowest `t`/`a` register); small `switch`es: descending cases.
- A constant-count loop with no entry branch: `do { } while` (`func_00240D00`, `func_00259A70`; for a ruling).
- Search loops the game tests bound-first: `while (i < 10 && a[i] != 0) i++;` (`func_00246400`).
- A value the game loads before a store: read it into a local first (`func_00246520`).
- Packet templates written with `sb`/`sh` but copied with `lw`: `unsigned int` bitfield structs (`:16, :8, :8`).
- A 16-byte `lq`/`sq` local copy: `struct { int x[4]; } __attribute__((aligned(16)))` works under 3.0.3.
- `if (!(cur < lim))` gives `sltu`/`bnez`; `cur >= lim` gives `sltu`/`xori`/`beqz` (packet-full test).
- Run `tools/unguard_loop.sh` with the gates' `build/<lane>/report.json`.

## Open targets, in order
1. The extra `nop` after a load at the end of a block before a label (`func_00251EF0`, `func_00251FD0`,
   `func_00260FB0`): one fix may close all three; rows have the next tries.
2. `func_00246DA0` (43, twin `func_00246ED0`): row; the inline `put16/put8/put32` helpers need a ruling first.
3. `func_00240E00` (13, colouring), `func_0024CF30` (22; match sibling `func_0024D050` first), `func_0024A260` (43).
4. Untried: `func_00252090`, `func_00252140` (siblings of 251FD0), `func_0025BD00`, `func_002525C0`, `func_0023EB10`,
   `func_0023EE60`. `unw.py 90 40` (copy in `build/tools-shared/worker_tools/alch74/`).

## Skip
- `func_00245F70`, `func_0023FC10`, `func_00260B90`, `func_002468E0`, `func_002454F0` (hand-written); `func_00259480`,
  `func_00241EB0`, `func_00258D90` (jump tables in asm data); `func_00244BE0`; `func_00261A50` (row);
  `func_00244D50`, `func_0025DA50`, `func_00260350` (loop-padding row, alch26).

## Tooling notes
- The worktree guard refuses compound shell lines and heredocs that write files: use the Write tool for blocks,
  one try.sh per call. `//== @head` goes after the includes, before the unit's own structs: forward-declare them.
- A helper `static inline` goes inside the function's block. Don't run try.sh while the gates build runs.
- `build/alch141/guard.py UNIT BLOCKS` puts non-exact blocks in as NON_MATCHING (try.sh --keep only keeps exact ones).
