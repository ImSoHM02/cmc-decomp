# alch14 chain hand-off (alchemy_1DDC30), after alch47

Read `docs/matching-log.md` "## alch47", then "## alch44". Rows: hard-functions "near misses" (alch38) and "slot 0x20".

## Open targets, in order
1. **Small functions still asm, owner or callee types unknown** (each needs a type first):
   - `0x21CE00` `obj->_74->_data[index]`: igInterpretedShader is too small (0x34); look for a class of size > 0x78 whose 0x74 is a list, from the caller `0x2098A0` (a node's 0x1C list elements).
   - sret `igRef` getters `0x202E40` (`_C`), `0x21E160` (`_10`), `0x21B260` (string ref, count at -4): find the owners from `0x202C60` (bounds helper, `func_001A8930(ref, 1, 0)`), `0x21D7D0`, `0x21E480`, `0x219A80`.
   - `vfunc58__15igShaderFactoryFv` (null ref; igIniShaderFactory's `0x2158F0`: sret, this, a2): the returned class is unknown.
   - `0x220BB0`: a node with a coefficient list at 0x2C and a morph sequence at 0x34 (`func_00220EE0(_34, _2C, time)`, then `func_002209F0(this)`); the class is not in the headers. Called from the traversal apply `0x2087A0`.
   - `vfunc58__11igSceneInfoFv`: `strcmp(name, _name) ? igInfo::vfunc58(name) : _sceneGraph`; needs `igInfo::vfunc58`'s signature, whose body is in `alchemy_1169E0` (another chain).
   - `0x203960` (new igAABox, `func_002039C0(a, b, box)`, called by the game's board code), `0x207860`, `0x224700`, `0x227F90`/`0x227FF0` (sort callbacks over the list `D_00473FB8`), `0x1FF4A0` (7-argument `func_001FEC30`).
2. **By size:** `build/alch47/lssm.py MIN MAX` after `build/alch47/t/targets.py 100000 > build/alch47/targets.txt`. 0-110 is done except the list above; continue from 110.
3. **Near misses:** `0x2375B0`, `0x22DD10` (rows); `vfunc20__18igAttrStackManagerFi` (slot 0x20 row).
4. Template `_Meta` getters `0x238360`..`0x238550`: ruled to stay asm.

## What worked
- Field owners from `arkRegisterFields`' `offsets[]` (igSorter 0x08 = `_dlist`), and from the classes' headers by grepping `/* 0xNNN` (igFrustCullTraversal 0x1DC..0x22C).
- A call returning or zero: `int result = 0; if (field) result = call(...); return result;` (`0x227E60`); the `if`-return and ternary forms leave an extra `b`.
- Callee prototypes the unit lacked go in the extern block near line 245 (`hand: alch47`).
- `putm.py FILE`, `cmp.py NAME...`, `fin.py` as before.

## Avoid
- `_count++` push spellings (row "igCommonTraversal's time stack").
- Explicit member template instantiation (3.0b52 refuses it).

## Half-done
Nothing uncommitted. No gate proposals.
