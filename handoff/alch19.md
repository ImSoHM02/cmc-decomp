# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21 exact. Read `docs/matching-log.md` "## alch108".

## Open targets, in order
1. More igPsx2VisualContext state setters: the pattern (compare, bump the counter, store, `func_0023DC20`/`DC70`) matched 20 of 20 first try. Left in the unit: `vfunc164` (light setters through `_538`), `vfunc214(int, int, int)`, `vfuncF8`, `vfunc280` (jump table), `vfunc3E8` (placeholder signature), `vfunc3F8` (jump table). List them with `build/alch108/lsown.py 100 300` (copy it and `build/alch108/t/` into your lane, run `t/targets.py 100000 > build/<lane>/targets.txt` first).
2. `func_001A2F10` (2 diffs, guarded): ten source shapes now give the same 2 diffs (row in hard-functions.md). Only try it with a compiler-internals dump of the delay-slot filler.
3. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64 (`alchemy_1169E0.c`).
4. Write-by-size as before (`lsown.py 0 140`).

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`...
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- State setters: `if (D_0046EAxx) enabled = false;` first (a `.sbss` bool, `extern "C" bool`), `if (_field == enabled) D_counter++;`, store, then the device call. 64-bit counters (`ld`/`sd`) are `extern long`. `x > 1` gives `slti at` where `x >= 2` gives `slti v0` (vfunc23C).
- igPsx2TexEntry `_20`/`_24` are `unsigned` (vfunc404 exact with it).
- Switch-on-format functions: cases in the reverse of the asm's compare order; clamps as `x = x > 1 ? x : 1;`.
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep [-v]`; python is `F:/Projects/DC/decomp/build/tools-shared/venv/Scripts/python.exe`. Don't run `try.sh` while the gates or the unguard loop build. If `--keep` reports "nothing exact" right after another run, run it again (a file lock).
- Setup takes about 3 minutes, a gates run about 3, the unguard loop about 4.

## Half-done
`func_001A2F10` guarded at 2 diffs. Two constructs from alch88 still wait for a ruling.
