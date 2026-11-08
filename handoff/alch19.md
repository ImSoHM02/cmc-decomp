# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2 exact. Read `docs/matching-log.md` "## alch100" and "## alch88".

## Open targets, in order
1. Unguard: alch100's `func_0019FBC0`/`func_001A7470` are exact but still guarded: run `tools/unguard_loop.sh alchemy/alchemy_1911B0 build/<lane>/report.json` first.
2. `vfunc404__19igPsx2VisualContextFiPUc` (asm; best C 13 diffs, kept out because behav_check gives a false HIT on it): slot already retyped; branches match; only the load order of the size product is left. Next steps in its hard-functions row; the C is `if (entry->_14 != 2 || entry->_48 == 0) return 0; entry->_34->vfunc64(image, D_003F3930[entry->_00] * (entry->_20 * entry->_24)); entry->_51 = true; return 1;` with `extern int D_003F3930[];`.
3. Callers of `func_001A27B0`/`func_001A2F10` (declared in the unit's head); the two themselves are large (135 and 80 words) and unwritten: `func_001A27B0` image size calculator, `func_001A2F10` format to seven bit counts.
4. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64 (`alchemy_1169E0.c`, another unit): retype both together (`igDriverDatabase*`) when that unit is free.
5. Write-by-size: `build/tools-shared/worker_tools/alch88/` `lsown.py`, `sa.py`, `t/` (copy, replace the lane name), `t/targets.py 100000 > build/<lane>/targets.txt`, `lsown.py 0 140 > ls.txt`, read with `cut -c1-500`. Look at igPsx2VisualContext slot bodies whose signatures vtab8/vtab9 set.

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`...
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep [-v]`; for a guarded miss, `venv/Scripts/python.exe tools/lane/try.py put UNIT BLOCKS --guard`.
- A slot retype: header(s), `config/symbol_addrs.txt` name, `INCLUDE_ASM` name, then `configure.py --split` before the try (`build/alch100/ren404.py` is a template).
- igPsx2TexEntry (unit-local struct) now names 0x14, 0x20, 0x24, 0x34 (`igImage*`), 0x48, 0x51.
- Stack locals: the first declared local gets the highest stack slot. Switches: MWCC tests cases in reverse source order.
- The setup's first build takes about 4 minutes, a gates run about 3: start gates in the background and write docs meanwhile.
- The harness refuses compound commands that mix `git` with heredocs or `for` loops: one command per call, scripts written with the Write tool.

## Half-done
Nothing uncommitted. Two constructs from alch88 still wait for a ruling.
