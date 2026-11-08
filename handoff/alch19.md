# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8 exact. Read `docs/matching-log.md` "## alch122" and "## alch118".

## Open targets, in order
1. `vfunc12C` (guarded, 1 diff): exact with `if (light)` written twice (`build/alch122/b3.txt`); waits on a ruling (hard-functions.md row). Unguard if the ruling allows it.
2. `vfuncB4__19igPsx2VisualContextFv` (0x1B25B0): texture twin of 0x12C on `_pBufList` (0x364, 0x30-byte entries, `_24` an int): `if (entry->_24 >= 0) vfunc200(entry->_24);` then the same append to the list header's `_active` array. Retype to `(int id)` needs `igVisualContext::vfuncB4()` (alchemy_1027D0.c line ~4813, 0x113450, has a body) retyped too: check whether the brief allows touching that unit.
3. `vfunc304(int handle)` (0x1B5880, 78 lines, `_pDLists` 0x3C0, `func_001BF7D0(this, 0, 0, list->_10[0])` result 1/2/3, loop over `_08` entries with `func_00244690`/`func_0023FD90`/`func_002446B0`, returns bool).
4. `vfunc318`/`vfunc31C` placeholders: 31C pops the selected stack (`_count--`) and loads the new top into the GS (`func_002515F0(kind, top)`; 0x120-byte frame with matrix copies); 318 is the push. Retype from their bodies (`(int matrix)` for 31C, no `a2` use).
5. Write-by-size (`lsown.py 0 200`, copy `build/tools-shared/worker_tools/alch118/lsown.py`; needs `build/alch108/targets.txt`).
6. `vfunc174`, `vfuncF8`, `func_001A2F10`: only with a compiler dump. `vfunc64` blocked on igContext 0x64.

## Skip
- `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies `0x1A4CD0`..`0x1A4D20`/`0x1BE960`..`0x1BE9B0`, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, 128-byte igRef destructor copies, static-list getters `0x1ADB90`..`0x1ADE70`, `sw zero,0(a0)` constructors `0x1999A0`... (also `vfunc10C`).
- Leave the `INCLUDE_ASM` line of igCustomStateCollection's template slot alone (vtab10).

## What worked
- Light setters: `igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId); if (light) { if (light->_XX == v) D_...++; field stores; func_001BA250(this, light); }`. Flag updates: `int flags = light->_88;` after the stores, constant first in `!=` (`0.0f != color.x || ...`).
- Matrix-stack switches (0, 1, 2, 10..13): cases in table order with `break`; `*_projMat->getTop()`; the inverse-transpose stacks are `_invTransBlendMat0..3` (0x3EC..0x3F8).
- Switch bodies: write the cases in the order their bodies appear in the target, not by value (vfunc24C: 0, 2, 1, 3, 5).
- Per-unit setters: clamp ternary, counters inside `if (unitID < 8)`, then `int stage = unitID > 1 ? unitID - 1 : 0;` before the `D_0047A9D0`/`D_0047C420` stores.
- Retype: sed the `config/symbol_addrs.txt` line, both headers, the `INCLUDE_ASM` name, then `build/tools-shared/venv/Scripts/python.exe configure.py --split` (about a minute).
- `tools/lane/try.sh alchemy/alchemy_1911B0 BLOCKS --keep`; a block file without `//== @head` fails when its body needs new externs. The worktree guard refuses `for` loops with variables and `sed NNNr`: insert doc text with `build/alch122/inslog.py FILE BLOCK MARKER` (copy it).

## Half-done
`vfunc12C`, `vfuncF8`, `func_001A2F10` guarded. vfunc174 still `INCLUDE_ASM`. `Ps2UnitState` is not renamed to `Ps2DrawCtx` yet (untouched this lane).
