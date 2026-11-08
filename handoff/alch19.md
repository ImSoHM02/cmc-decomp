# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4 exact. Read `docs/matching-log.md` "## alch88" and "## alch85".

## Open targets, in order
1. `func_0019FBC0` and `func_001A7470` (64 each, static setup for igImage and igVertexArray1_1): `func_001681D0(D_00470910, D_00434ED0, 0x80)` then `func_0015B730(igImage_k_pImage, D_00434ED0)` (0x10 and `D_00435050` for `k_blendWeights`). Neither callee is declared in C yet: find their meaning (memory-ref field pool or name) and declare them first.
2. `vfunc404__19igPsx2VisualContextFv` (160): needs `igPsx2TexEntry` fields 0x14, 0x20, 0x24, 0x34 (object, slot 0x64), 0x48, 0x51 and `D_003F3930`.
3. `vfunc64__19igPsx2VisualContextFv` (144): blocked on igContext's placeholder 0x64 (`alchemy_1169E0.c`, another unit): retype both together (`igDriverDatabase*`) when that unit is free.
4. Write-by-size: `build/alch88/lsown.py`, `sa.py`, `t/` (copy, replace the lane name), run `t/targets.py 100000 > build/<lane>/targets.txt`, then `lsown.py 0 140 > ls.txt` and read it with `cut -c1-500`. Nearly every small entry left is on the skip list below; the rest are module functions around `0x19E000`-`0x1A4000`.
5. Callers of `func_001A27B0`/`func_001A2F10` (now declared in the unit's head) may be easier now: `func_001A27B0` itself (image size calculator) and `func_001A2F10` (format to seven bit counts) are unwritten.

## Skip
- `vfuncA0__20igExternalImageEntryFv` (igRef release lines through `func_0015F5D0`), and the alch82 skip list: `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`...

## What worked
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`; a slot retype needs the header, the `symbol_addrs.txt` name, the `INCLUDE_ASM` name and `configure.py --split` before the try. MWCC mangling spells repeated types out (no back-references).
- Stack locals: the first declared local gets the highest stack slot (igImage 0x70).
- Register puzzles in loops: block-top declarations in the target's register order (`func_001A3580`).
- Switches: MWCC tests the cases in reverse source order.
- `tools/unguard_loop.sh UNIT build/<lane>/report.json` after the gates.
- The harness refuses `for` loops over `sed` with a variable file name: run one command per file.

## Half-done
Nothing uncommitted. No gate proposals. Two constructs wait for a ruling (matching-log "## alch88").
