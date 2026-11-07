# names1 hand-off

Open targets, in order:
1. **`handoff/alch12.md` section 2, not started here:** `igTextureCubeAttr`, `igMaterialAttr`, `igBlendFunctionAttr`, the `instantiateFromPool` copies. Names game files use: `func_001054E0`, `func_00105460` (`game_317E20`); `D_0046EEA0`, `D_0046F1D8`, `func_00108A50`, `func_0010D690` (`game_312140`, `game_340C20`); `func_00103AC0`, `func_00103FF0`. Names without `<` can be renamed the way `__dl__FPv` was.
2. **26 copies with no type yet** (`?` lines of `build/names1/solve.log`, rerun `dtsolve.py`): `func_0010A4D0`, `func_00116670`, `func_001166F0`, `func_00116770`, `func_00116960`, `func_0013D960`, `func_0013DC10`, `func_00185940`, `func_0018AC40`, `func_0018D540`, `func_001E15F0`..`func_001E18F0` (7), `func_001F6A40`, `func_00221600`, `func_002225D0`, `func_00222650`, `func_00227E90`, `func_00238590`..`func_00238710` (4). Their call sites aren't in an `instantiateVtable` of a class with a typed member at that offset, or there are none. `func_0010A4D0` is `igVisualContext` +0xF0, so read that field.
3. **Copies whose name needs a tool or a ruling** (below).

## Done
- `func_001004F0` is `__dl__FPv`, as its own commit. Gates clean, no fingerprint moved.
- 13 copies exact and linked from C: alch12's eight, then `func_0011A070`, `func_0011C9E0`, `func_0011EAE0`, `func_001E2F50`, `func_001E2FD0`.
- 126 copies named from their call sites, still `INCLUDE_ASM`, file names unchanged. 11 of them score exact in objdiff through their C copy.
- `vfunc44__21igTDataList<7igVec3f>Fv` and `INCLUDE_ASM(func_001165C0)` are consistent, no change. `tools/split.py` keeps the address as the file name for a symbol with `<`.

## Method
- `build/names1/dtsolve.py` gives T from call sites and prints `L` (the C emits that name at the original's position), `N` (name only), `G` (a C file uses the `func_`), `?` (no type).
- `dtapply.py UNIT LIST` drops `INCLUDE_ASM` lines. `addsyms.py LIST...` adds symbols and refuses duplicates. `bindiff.py` and `build/main.map` find where a bad link shifted.
- `dtsolve.py` reads the objdiff objects and `asm/`, so run it after a build. After a rename the named copies leave its list.

## Avoid
- Don't name a copy from position alone: the original linker stripped unreferenced copies, so a spot with two base copies may hold only the second (`igCharListNoClean` after `igStringTable`).
- Don't name `func_00103040` `__dt__11igStringRefFv` yet: the C copy is kept as well at 0x104B10 and the build grows by 128 bytes. `tools/cc.py`'s stub alias only applies when the file stem differs from the symbol. A tools lane could extend `dead_strip` to drop a weak C copy when an `INCLUDE_ASM` of the same name exists.

## Needs a ruling or a tool
- `func_00105460`, `func_00106D50`, `func_0010A3D0` have known T (`igImage`, `igVertexArray`, `igPrimLengthArray`), but game C files use them and C cannot spell `<`. They stay `func_` unless those game files get a C++ declaration or a linker-level alias.
- Why many kept copies sit just before the next class's `instantiateVtable` (`func_001030C0`, `func_00107DB0`..) rather than after their first user is not worked out. It looks like a file boundary or the "after the file's functions" template rule. Working it out is what would link the 126 from C.

## Other lanes
`alch13` and `alch14` work in `alchemy_1169E0` and `alchemy_1DDC30`. At merge: any C they added calling a `func_` this lane renamed must use the new name (`grep -F` `build/names1/solve_*_[LN].txt`), and the five dropped `INCLUDE_ASM` lines are one-line deletions.

No gate proposals: no fingerprint moved, so `handoff/names1-gate-proposals.txt` isn't needed.
