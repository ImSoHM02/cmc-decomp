# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3 exact. Read `docs/matching-log.md` "## alch111" and "## alch108".

## Open targets, in order
1. `vfunc3E8`: `igResult vfunc3E8(const igPsx2VideoMode* mode)` (see the alch111 log entry for the body). Move `igPsx2VideoMode` from the unit's source into `igPsx2VisualContext.h` (or a small header) first, then retype the slot in both headers and `config/symbol_addrs.txt` (`...FPC15igPsx2VideoMode`), `configure.py --split`.
2. `vfunc3F8`: `bool vfunc3F8(int format)` (returns 1 for the values the 191-entry `jtbl_004357F0` sends to the second target). vfunc3F4 calls it (`vfunc3F4(int format) { return vfunc3F8(format); }` presumably) and must be retyped with it. Read the table in `asm/data/alchemy/alchemy_1911B0_rodata.data.s`.
3. `vfunc154` (light position, `igVec3f&`), `vfunc174` (light attenuation, three floats with `1.0f` tests): both placeholders `Fv`; same light list (`igPsx2LightList::at`, 0x90-byte `igPsx2LightEntry`, `_88` flags now declared).
4. `vfuncF8` (1 diff, guarded): row in hard-functions.md; try the "Next" list there briefly.
5. More setters/getters of the same shape (`build/alch111/lsown.py 0 200`, owner igPsx2VisualContext), then write-by-size (`lsown.py 0 140`).
6. `func_001A2F10` (2 diffs, guarded): only with a compiler-internals dump of the delay-slot filler.
7. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64 (`alchemy_1169E0.c`).

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`...
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- Setters: compare, bump the counter (`extern int`, or `extern long` when `ld`/`sd`), store, then the device call; first try for 23 of 24 so far. Light/texture setters go through the list's `at()` inline, re-read for each access.
- Switches with jump tables (vfunc280): the compiler's own table links in place; group the cases as the table shows.
- Placeholder slots: rename in `config/symbol_addrs.txt`, edit both headers (tag `alch111`-style), fix the `INCLUDE_ASM` name, `configure.py --split` (about 1 minute), then `try.sh`.
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`; one variant per block name per run. The tool refuses commands chaining `git` or `bash` with other commands: run them one per call. Setup about 3.5 minutes, gates 3, the unguard loop under 1.

## Half-done
`vfuncF8` and `func_001A2F10` guarded. alch111 asks for a ruling on writing the game's `a == b | c` precedence without parentheses.
