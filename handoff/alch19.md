# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8, alch124 4 exact. Read `docs/matching-log.md` "## alch124" and "## alch122".

## Open targets, in order
1. `func_001B59A0` (0x1B59A0, 43 words): appends `func_002441D0(D_003F31B0[_renderlistMode])` to the compiling list. `Ps2DList` is now an igDataList with `packets()` (build byte-identical). Block `build/alch124/b4.txt` (copy it): 23 diffs, all the append: the target re-reads `_count` for `_count++` after the capacity compare and swaps s0/s1 (packet/index); ours keeps one read. Same re-read family as `pushTop` (vfunc318) in reverse: try the append as an inline on igDataList taking the element size, used by both.
2. `vfunc318` (push, INCLUDE_ASM): hard-functions row (alch124); waits on the `pushTop` re-read puzzle (alchemy_238790 row).
3. Write-by-size (`lsown.py 0 200`; copy `worker_tools/alch122/lsown.py` and `alch108/targets.txt` to `build/alch108/`). Left in range: `1B6840`, `vfunc2A8`, `vfunc70__22igPsx2BlendEquationExt`, `1BCB80`, `1BD130`, `1B3D90`, `1B37A0`, `1B1360`, `1AFDC0`, `1AE030`/`1AE0F0`, `1A3BE0`, `1A40D0`, `1A4720`, `vfunc70`/`74__16igPsx2DisableExt`.
4. `vfunc12C`: no accessor fits (other users test the pointer once; no id test in the target); leave unless a ruling changes.
5. `vfunc174`, `vfuncF8`, `func_001A2F10`: only with a compiler dump. `vfunc64` blocked on igContext 0x64.

## Skip
- Same list as before: `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`... (also `vfunc10C`).
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- `x > -1` where the target has `slti`/`bnez` (vfuncB4, the `func_001B53F0` loop); `>= 0` gives `bltz`.
- A callee returning a short the caller does not sign-extend: declare it `int` in this unit (`func_00244690`; ruling asked).
- Pops: `igTDataStack<T>::pop()` returns a copy (igDataList.h); unused results still copy. Light setters, matrix switches, per-unit setters: see the alch122 hand-off notes in `matching-log.md` "## alch118"/"## alch122".
- Retype: sed the `config/symbol_addrs.txt` line, both headers, the `INCLUDE_ASM` name, then `build/tools-shared/venv/Scripts/python.exe configure.py --split` (about a minute).
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`. The guard refuses long chained commands (`&&` with heredocs or `;` loops): write files with the Write tool, run one command per call. Insert doc text with `build/alch124/inslog.py FILE BLOCK MARKER` (copy from `worker_tools/alch124/` if published, else alch122's).

## Half-done
`vfunc12C`, `vfuncF8`, `func_001A2F10` guarded. `vfunc174`, `vfunc318` INCLUDE_ASM. `Ps2UnitState` is not renamed to `Ps2DrawCtx` yet.
