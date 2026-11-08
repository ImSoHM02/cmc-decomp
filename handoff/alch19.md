# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4 exact. Read `docs/matching-log.md` "## alch115" and "## alch114".

## Open targets, in order
1. `vfunc314__19igPsx2VisualContextFv` (176 bytes, placeholder signature): a switch on an int index (0, 1, 2, 10..13) returning `_0C` of the object at 0x3CC/0x3D0/0x3D4/0x3DC/0x3E0/0x3E4/0x3E8, default 0. Needs the retype first (config/symbol_addrs.txt, both headers, `configure.py --split`), then the fields at 0x3CC.. in the class.
2. More slots from `build/alch115/lsown.py 0 200` (needs `build/alch108/targets.txt`, copied from `build/tools-shared/worker_tools/alch108/`), then write-by-size (`lsown.py 0 160`).
3. `vfunc174__19igPsx2VisualContextFiRC7igVec3f` (9 diffs, FPR colouring; row in hard-functions.md): only with a compiler dump. Blocks `build/alch115/b/a2.txt`..`a5.txt`.
4. `vfuncF8` (1 diff, guarded): the written-out spelling that matched vfuncFC does not help here; only a dump is left.
5. `func_001A2F10` (2 diffs, guarded): only with a dump of the delay-slot filler.
6. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64 (`alchemy_1169E0.c`).

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`... (also `vfunc10C`, same pattern).
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- Matrix locals the target never constructs: `float m[4][4]` passed as `*(igMatrix44f*)m` / `(igMatrix44f*)m` (ruled, units5/alch114).
- Colour packers (`== ... | alpha` precedence slip): write the whole expression out without locals (vfuncFC exact; locals swap the `or` operands).
- Setters: compare, bump the counter (`extern int`, or `extern long` when `ld`/`sd`), store, then the device call.
- Float tests where the target has `c.eq.s const, x`: constant on the left (ruled).
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`; one variant per block name per run. The worktree guard refuses heredocs and `for` loops around `bash`: write blocks with the Write tool and run one `try.sh` per command.
- Inserting text into docs: `build/alch115/inslog.py FILE BLOCK MARKER`.

## Half-done
`vfuncF8` and `func_001A2F10` guarded. vfunc174 still `INCLUDE_ASM`.
