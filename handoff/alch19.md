# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2 exact; alch103 unguarded 3; alch105 1 (`func_001A27B0`, 465 words). Read `docs/matching-log.md` "## alch105" and "## alch103".

## Open targets, in order
1. `func_001A27B0` is linked (alch105 unguarded it). After any new exact, run the gates and then `tools/unguard_loop.sh alchemy/alchemy_1911B0 build/<lane>/report.json`. `igPsx2VertexArray1_1::vfuncA0` stays guarded (its data).
2. `func_001A2F10` (2 diffs, guarded; the default branch to the epilogue). Its sister `func_001A27B0` matched with `default: return *imageSize;` inside the switch (a non-void return); the 2F10 default is a void return. Try the row's untried steps (one case falling through to the end, `== 0` early test, a `bool` local).
3. Callers of `func_001A27B0`/`func_001A2F10` now have real signatures: `func_001A27B0(image, format, width, height, int* imageSize, unsigned* depth, int* bytesPerRow)` returns int.
4. `vfunc404__19igPsx2VisualContextFiPUc` (asm; 13 diffs): untried `unsigned` `_20`/`_24` (header change), struct or 2D table. Low priority.
5. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64 (`alchemy_1169E0.c`, another unit).
6. Write-by-size: `build/tools-shared/worker_tools/alch88/` `lsown.py`, `sa.py`, `t/` (copy, replace the lane name), `t/targets.py 100000`, `lsown.py 0 140`; favour igPsx2VisualContext slot bodies with real signatures.

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`...
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- Switch-on-format functions: cases in the reverse of the asm's compare order; clamps as `x = x > 1 ? x : 1;` (the `if (x < 2) x = 1;` form makes MWCC merge identical case bodies); watch `mult` operand order.
- `build/alch105/gen.py` generates the func_001A27B0 body (a template for big switch bodies).
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep [-v]`; python is `F:/Projects/DC/decomp/build/tools-shared/venv/Scripts/python.exe` (no venv in the worktree).
- Don't run `try.sh` while the gates or the unguard loop build: they share the source file.
- The harness refuses `for` loops, `$VAR` commands and heredocs mixed with other commands: write scripts with the Write tool, one call each.
- A slot retype: header, `config/symbol_addrs.txt` name, then `configure.py --split` before the try.
- Stack locals: the first declared local gets the highest stack slot.
- Setup takes about 4 minutes, a gates run about 3, the unguard loop about 4.

## Half-done
`func_001A2F10` guarded at 2 diffs. Two constructs from alch88 still wait for a ruling.
