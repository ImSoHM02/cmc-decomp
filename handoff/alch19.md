# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2 exact; alch103 unguarded 3 (0 new exact), tried vfunc404 4 more ways and brought func_001A2F10 to 2 diffs (guarded). Read `docs/matching-log.md` "## alch103" and "## alch100".

## Open targets, in order
1. Only `igPsx2VertexArray1_1::vfuncA0` is still guarded (its data); after any new exact, run `tools/unguard_loop.sh alchemy/alchemy_1911B0 build/<lane>/report.json` after the gates.
2. `func_001A2F10` (2 diffs, in the source under NON_MATCHING: only the default branch to the epilogue is left; cases must end in `return`, not `break`; see its row; format to seven bit counts; outputs through a1, a2, a3, t0..t3; calls `func_001A36C0(format)` first and returns early when it is true) and `func_001A27B0` (image size calculator, returns -1 for format 0x8000): both are one big `switch` on the format compiled as a compare chain (no jump table); MWCC tests cases in reverse source order, so write the cases in the reverse of the asm's compare order. No m2c draft exists for this unit: read the .s by hand. Then their callers.
3. `vfunc404__19igPsx2VisualContextFiPUc` (asm; 13 diffs): alch103 tried four spellings of the size product with no change; the row lists the untried ones (`unsigned` `_20`/`_24`, struct or 2D table). Low priority.
4. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64 (`alchemy_1169E0.c`, another unit).
5. Write-by-size: `build/tools-shared/worker_tools/alch88/` `lsown.py`, `sa.py`, `t/` (copy, replace the lane name), `t/targets.py 100000 > build/<lane>/targets.txt`, `lsown.py 0 140 > ls.txt`, read with `cut -c1-500`. Look at igPsx2VisualContext slot bodies whose signatures vtab8/vtab9 set.

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`...
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep [-v]`; for a guarded miss, `venv/Scripts/python.exe tools/lane/try.py put UNIT BLOCKS --guard`.
- Don't run `try.sh` while the gates or the unguard loop build: they share the source file.
- The harness refuses `for` loops around `bash tools/...` and heredocs that mix with other commands: one `try.sh` per call, blocks written with the Write tool.
- A slot retype: header(s), `config/symbol_addrs.txt` name, `INCLUDE_ASM` name, then `configure.py --split` before the try (`build/alch100/ren404.py` is a template).
- igPsx2TexEntry (unit-local struct) names 0x14, 0x20, 0x24, 0x34 (`igImage*`), 0x48, 0x51.
- Stack locals: the first declared local gets the highest stack slot.
- The setup's first build takes about 4 minutes, a gates run about 3, the unguard loop about 4: the 20-minute clock leaves room for very little else.

## Half-done
Nothing uncommitted; `func_001A2F10` is guarded in the source at 2 diffs. Two constructs from alch88 still wait for a ruling. Blocks: `build/tools-shared/worker_tools/alch103/b/` (`f2f10.txt` is the 230-diff func_001A2F10 C; read its hard-functions row).
