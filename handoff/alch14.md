# alch14 chain hand-off (alchemy_1DDC30), after alch18

Field setups are finished: none left in `targets.py`. Read `docs/matching-log.md` "## alch18" first.

## Open targets, in order
1. **Ruling on the four-row matrix default.** The exact form is in the log. It needs a float constructor on `igVec4f`, and that constructor moves `func_002D4DB0` in `game_2D2310` from 80.66% to 80.44%, so it is not committed. `build/alch18/matrow.py`, `matrow2.py`, `matrow3.py` apply it in that order from `float matrix[16]`, after adding the constructor to `igTypes.h` (matrow2 turns the setter's parameter into a reference).
2. **M0335, M0337, M0339, M0342 (8), not started.** Forms read from the assembly, untested:
   - `void igCompileTraversal::vfunc24() { igCommonTraversal::vfunc24(); vfunc74(); }` (`func_0020BFE0`).
   - `void igShader2::vfunc20() { igNode::vfunc20(); vfunc74(); }` (`func_00226730`; `func_002228E0` is igNode's slot 0x20, so rename it).
   - `void igNode::vfunc30(bool reset) { igObject::vfunc30(reset); _handle = getMeta()->_id; }` (`func_00222A90`), and `vfunc40` the same with no argument (`func_00222AD0`).
   - `func_0020B170(a, b) { func_00224A60(b, a); return 0; }`, `func_0020B310` the same over `func_0020FF70`.
   - `func_0020A800(a, b) { func_00209080(func_00208A10(b, a), b, a); }`, `func_0020C5B0` the same over `func_0020C600`, `func_0020CB10`.
3. **Thunk overrides (6 of shape `j`):** `T::vfuncNN() { Parent::vfuncNN(); }`, for example `func_002103A0` igEnvironmentMapShader2 slot 0x20.
4. **`instantiateVtable` (58), not read this lane.** `gen_iv.py` writes the blocks; read 10 diffs and sort by cause.
5. **Shapes left**, from `build/alch18/shapes.py 4`: 96 destructors of `igRef<T>` (size 128), 52 `sw zero,0(a0); return a0` (`igRef<T>` default constructors, mostly unowned), 31 `vfunc58` getMeta template members, then the unowned small ones. All need `igRef<T>` copies to land mid-unit, so read `handoff/names2.md` target 1 before them.

## What worked
- `gen2.py`, patched: `string()` joins a `.word` label to the next one, `sw int, 0x34` is `igUnsignedCharArrayMetaField::_num`.
- `_num` store: a scoped local, `{ igUnsignedCharArrayMetaField* arrayField = (T*)func_0015DB30(meta, first + 5); arrayField->_num = 3; }`. A cast on the call misses by 5 lines.
- `GENVAR=scope GENONLY=igSceneInfo` fixed igSceneInfo's 20 register diffs.
- `t/genslots.py 0 99999999` plus `t/sigbase.py bs.spec`, `genenum.py NAMES`, then `autofix.py`: it fixes a slot's declaration from its body until the unit compiles. 40 of 40 exact. `t/applysyms.py syms_g.txt` names them.

## Avoid
- A header edit can move game units: `igTypes.h` reaches them through `game/actor.h`. Any gate dip on an untouched game file: test the header first (`testctor.sh`), it isn't always the flake names2 saw.
- `autofix.py` touches headers: `git status` before `git add`, it edited `igLightSet.h` after my list was written.
- While a gate runs `asm/nonmatchings` is rewritten, so read nothing from it then.
- Compound commands mixing a loop and git, or `sed` over a glob, are refused.

## Half-done
Nothing uncommitted. No gate proposals: gates are clean at this commit.
