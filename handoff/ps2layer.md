# PS2 layer hand-off (alch97; units `alchemy_23DC20` to `alchemy_261EF0`)

Read `docs/matching-log.md` "## alch97" and "## alch94". Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`,
`-lang c++` (`-lang c` breaks the 8-byte struct copies). Rerun `configure.py --split` after re-wrapping.

## This lane
- `func_00240D00` exact and linked: the 0x180 clear loop is a `do { } while (i < 0x180);` (a `for` adds an entry
  branch and rematerialises the `-1`), and all three calls sit inside `if (a && func_00261340(...))`. Do-while for a
  ruling.
- Rows written: `func_0024CF30`, `func_0024A260`, `func_00240E00` (read them; C kept in `build/alch97/*.txt`).

## Levers that work
- `volatile signed char _state : 7;` on `Ps2Thread` (ruled); re-read a global array element instead of a local pointer.
- A function with a struct assignment goes in an `extern "C" { }` block (emit order).
- Declaration order of locals picks registers; small `switch`es: descending cases, all `break`.
- A constant-count loop with no entry branch in the game: `do { } while`.
- The game reads a loop bound global once: give it a local (`func_00240E00`).
- `if (!(cur < lim))` gives `sltu`/`bnez`; `cur >= lim` gives `sltu`/`xori`/`beqz` (packet-full test, 27 sites).
- Run `tools/unguard_loop.sh` with the gates' `build/<lane>/report.json`.

## Open targets, in order (all `INCLUDE_ASM`)
1. `func_00240E00` (13 diffs, colouring only): row has the next orders to try.
2. `func_0024CF30` (22): the shared packet-flush tail; match it on a short sibling (`func_0024D050`) first.
3. `func_0024A260` (43, one `nop` after `c.eq.s`): row.
4. `func_0025BAB0`: its row (inline helper for the `== NULL` test).
5. Untried: `func_00251EF0`, `func_00251FD0`, `func_00260FB0`, `func_00252090`, `func_0024D430`, `func_00252140`.
6. Unwritten 62-85: `unw.py 90 61` (alch74's copy in `build/tools-shared/worker_tools/alch74/`), favour
   `alchemy_246400` and `alchemy_251940`.

## Skip
- `func_00245F70`, `func_0023FC10`, `func_00260B90`, `func_002468E0` (hand-written); `func_00259480`,
  `func_00241EB0`, `func_00258D90` (jump tables in asm data); `func_00244BE0`; `func_00261A50` (row).

## Tooling notes
- The worktree guard refuses compound shell lines and heredocs that write files: use the Write tool for blocks,
  one try.sh per call. `//== @head` takes declarations only; put a helper `static inline` inside the function block.
- Don't run try.sh while the gates build runs (both use `src/`).
