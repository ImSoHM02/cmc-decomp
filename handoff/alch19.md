# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8, alch124 4, alch127 6 exact. Read `docs/matching-log.md` "## alch127" and "## alch124".

## Open targets, in order
1. Write-by-size (`lsown.py 0 220`; copy `worker_tools/alch127/lsown.py` and `alch108/targets.txt` to `build/alch108/`). Not yet looked at: `vfuncF0__16igVertexArray1_1Fv` (160), `1A8A10` (208), `vfuncB4__16igVertexArray1_1Fv` (192), `1A5B90` (208, a 9-quad table copy), `1A4720` (144, a 0x7C-byte struct init, 1.0f at 0x74/0x78), `199980` (32, a struct ctor), then the alch124 list: `1B6840`, `vfunc2A8`, `vfunc70__22igPsx2BlendEquationExt`, `1BCB80`, `1BD130`, `1B3D90`, `1B1360`, `1AFDC0`, `1AE030`/`1AE0F0`, `1A3BE0`, `1A40D0`, `vfunc70`/`74__16igPsx2DisableExt`, then sizes above 220.
2. `func_001B59A0` and `vfunc318`: the `_count` re-read in appends (hard-functions rows, alch127 and alch124). Nothing new to try by hand; needs a compiler dump of CSE/copy propagation, smallest case `vfunc78__17igCommonTraversalFl` (alchemy_1DDC30).
3. `vfunc12C`: no accessor fits; leave unless a ruling changes.
4. `vfunc174`, `vfuncF8`, `func_001A2F10`: only with a compiler dump. `vfunc64` blocked on igContext 0x64.

## Skip
- Same list as before: `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`... (also `vfunc10C`).
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- Twins: search the unit for a written sibling first (`func_001A3B40` is `func_001A37D0` with other callees).
- igRef by value from a `func_` getter: `extern "C" igRef<igObject> func_X(T* obj) { return obj->_ref; }`; a field reset is `ref = NULL;` (operator= folds).
- Meta tests: `T::_Meta == x->getMeta()`, one `if` per class; `#include` the list header in `@head`.
- `x > -1` where the target has `slti`/`bnez`; `>= 0` gives `bltz`.
- Retype: sed the `config/symbol_addrs.txt` line, the header, the `INCLUDE_ASM` name, then `build/tools-shared/venv/Scripts/python.exe configure.py --split` (about a minute).
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`. The guard refuses heredocs and chained commands: write files with the Write tool, one command per call. Doc text: `build/alch127/inslog.py FILE BLOCK MARKER`.

## Half-done
`vfunc12C`, `vfuncF8`, `func_001A2F10` guarded. `vfunc174`, `vfunc318`, `func_001B59A0` INCLUDE_ASM. `Ps2UnitState` not renamed to `Ps2DrawCtx`. `D_004726F8` (a list meta, 3-byte components; probably igVec3ucList::_Meta) not renamed.
