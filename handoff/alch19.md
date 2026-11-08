# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6 exact. Read `docs/matching-log.md` "## alch118" and "## alch115".

## Open targets, in order
1. More igPsx2VisualContext slots that still have `INCLUDE_ASM` (list them by size: `grep -o` the `INCLUDE_ASM(... vfuncNNN__19igPsx2VisualContext...)` names and count lines of each `.s`). Next by size with real signatures: `vfunc12C(int lightId)` (light list append, 0x1B9570), `vfunc13C`, `vfunc144`, `vfuncB4`, `vfunc304(int handle)`, `vfunc130(int, bool)`, `vfunc1FC(int)`, `vfunc24C(int, unsigned int, int)`, `vfunc334(int, igMatrix44f&)`. Placeholders (`Fv`) need the retype first (config/symbol_addrs.txt, both headers, `configure.py --split`), as alch118 did for 0x314.
2. `vfunc318`/`vfunc31C`/`vfunc310` (placeholders): push/pop/load of the matrix stack the index selects (same switch as 0x314: 0, 1, 2, 10..13 on `_projMat`..`_blendMat3`); they use igMatrixStack's `push`/top inlines (igMatrixStack.h). Retype them from their bodies.
3. Write-by-size (`lsown.py 0 160`, needs `build/alch108/targets.txt` from `build/tools-shared/worker_tools/alch108/`); most of its small entries are on the skip list below.
4. `vfunc174` (9 diffs, FPR colouring), `vfuncF8` (1 diff, guarded), `func_001A2F10` (2 diffs, guarded): only with a compiler dump.
5. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64 (`alchemy_1169E0.c`).

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`... (also `vfunc10C`, same pattern).
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- Per-unit setters (0x1C8/0x244): clamp ternary, counter in `if (unit < 8)`, then a local `int stage = unit > 1 ? unit - 1 : 0;` BEFORE the `D_0047A9D0`/`D_0047C420` stores (inline ternary: 31 diffs). The unit-select globals are now declared in the unit (`Ps2UnitState`).
- Switch getters/setters: write the cases in table order with `break`/`return`; the compiler's jump table links in place of `jtbl_...`.
- Float to unsigned: `(unsigned int)(2147483648.0f * x)` gives the target's `c.le.s`/subtract sequence.
- Matrix locals the target never constructs: `float m[4][4]` passed as `*(igMatrix44f*)m` (ruled).
- Setters: compare, bump the counter (`extern int`, or `extern long` when `ld`/`sd`), store, then the device call.
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`; one variant per block name per run. The worktree guard refuses compound git commands and `for` loops around `bash`: one command per call.
- Inserting text into docs: `build/alch118/inslog.py FILE BLOCK MARKER` (marker `"\n### 2.9 The PS2 layer"` for the handbook's igPsx2VisualContext notes).

## Half-done
`vfuncF8` and `func_001A2F10` guarded. vfunc174 still `INCLUDE_ASM`.
