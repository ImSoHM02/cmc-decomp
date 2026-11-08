# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8, alch124 4, alch127 6, alch129 7 exact. Read `docs/matching-log.md` "## alch129" and "## alch127".

## Open targets, in order
1. Write-by-size (`lsown.py 0 240`; copy `worker_tools/alch129/lsown.py` and `alch108/targets.txt` to `build/alch108/`). Not yet looked at: `1A3BE0` (176, 4x4 block swizzle with `ld`/`sd` pairs), `1BD130` (160, tail call `j func_0023E920` with a table `D_003F38C0` indexed by `_40C[unit]`), `vfunc2A8`, `vfunc70__22igPsx2BlendEquationExt`, `1BCB80`, `1B1360`, `1AE030`/`1AE0F0`, `vfunc70`/`74__16igPsx2DisableExt`, `vfunc8C__7igImageFv` (224), `1A3980` (240), then sizes above 240.
2. Guarded near-misses (rows in hard-functions.md): `func_001A5B90` (5, a2/a3 swap; table copied by struct assignment, needs a ruling), `func_001A40D0` (12, colouring). `func_001B6840` (25, `+ 11` folded into the offset) is INCLUDE_ASM: equiv_check WARNs on it.
3. `func_001B59A0` and `vfunc318`: the `_count` re-read in appends; needs a CSE/copy-propagation dump (smallest case `vfunc78__17igCommonTraversalFl`, alchemy_1DDC30).
4. `vfunc12C`: no accessor fits. `vfunc174`, `vfuncF8`, `func_001A2F10`: only with a compiler dump. `vfunc64` blocked on igContext 0x64.

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`... (also `vfunc10C`), and anything appending through `func_0013A480` or pushing a matrix stack.
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- try.py's `@head` drops any line already in the unit (a lone `};` too): put a struct on one line.
- A local `unsigned char` is re-masked at each use; `unsigned int x = (unsigned char)(...)` is masked once. Read the target for a second `andi 0xFF`.
- The game taking a slot's address before a call: `void*& slot = _vdata[15]; slot = f();` (vfuncF0).
- A kind-test cast whose else sets NULL: `if (item && func_00160B00(item, M)) data = item; else data = NULL;` (the `&&` ternary gives `bnez`).
- Store order: the scheduler moved the last of five zero stores to the front; write it first (func_00199980).
- `x > 1` gives `slti at`; `>= 2` gives `slti v1`.
- Retype: sed `config/symbol_addrs.txt`, the header, the `INCLUDE_ASM` name, then `configure.py --split`. A return-type change of an `Fv` slot needs the header only.
- The guard refuses chained commands with git/bash: one command per call, files with the Write tool, edits with a script in `build/alch129/`.
