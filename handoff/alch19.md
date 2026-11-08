# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2 exact. Read `docs/matching-log.md` "## alch114" and "## alch111".

## Open targets, in order
1. `vfunc174__19igPsx2VisualContextFiRC7igVec3f` (already retyped): 9 diffs with `build/alch114/b/l2.txt` (flags read after the three stores, `1.0f != a.x || 0.0f != a.y || 0.0f != a.z` -> `|= 2`, else `&= ~2`). Look at the remaining diff first (`try.sh ... -v`).
2. `vfunc154__19igPsx2VisualContextFiRC7igVec3f` (retyped): `b/l1.txt` is exact except the `igMatrix44f` local's constructor call (`func_001D9A20`), which the target lacks. Needs a ruling on a ctor-less matrix local. The block also needs `igVec3f::operator==` in igTypes.h (like igVec4f's) (not committed; `igPsx2LightEntry._7C` is in).
3. More setters/getters of the same shape (`build/tools-shared/worker_tools/alch108/lsown.py 0 200`, owner igPsx2VisualContext), then write-by-size (`lsown.py 0 140`).
4. `vfuncF8` (1 diff, guarded): tried 5 spellings; only a compiler-internals dump is left.
5. `func_001A2F10` (2 diffs, guarded): only with a dump of the delay-slot filler.
6. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64 (`alchemy_1169E0.c`).

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`...
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- Setters: compare, bump the counter (`extern int`, or `extern long` when `ld`/`sd`), store, then the device call. Light/texture setters go through the list's `at()` inline.
- Float tests where the target has `c.eq.s const, x`: constant on the left (ruled). A failure branch laid out first: write the `!=`/`||` form.
- Bool switches over a jump table (vfunc3F8): `bool result = false; switch { case...: result = true; break; } return result;`; `return true/false` in place gives a shared `jr ra` and 11 diffs. Compiler tables link in place.
- Placeholder slots: rename in `config/symbol_addrs.txt`, edit both headers (tag the lane), fix the `INCLUDE_ASM` name, `python configure.py --split` (1 minute), then `try.sh`.
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`; one variant per block name per run. A `PermissionError` on the source during `--keep` happened once; rerunning worked.
- Inserting text into docs with `sed 'Nr file'` is refused by the guard; use `build/alch114/inslog.py FILE BLOCK MARKER`.

## Half-done
`vfuncF8` and `func_001A2F10` guarded. vfunc154/174 retyped but still `INCLUDE_ASM`.
