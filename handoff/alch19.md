# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8, alch124 4, alch127 6, alch129 7, alch132 7 exact. Read `docs/matching-log.md` "## alch132", "## reread1", "## alch129".

## Open targets, in order
1. The unit's other `func_0013A480` callers (lever below): `func_001C8800` (268 words), `func_001C8C30` (324), `vfunc20__19igPsx2VisualContextFi` (372), `vfunc60__18igPsx2VertexStreamFv` (396), `vfunc54`/`vfuncEC__20igVertexArray2HelperFv` (872/988). 7 of the unit's 13 callers now match or are guarded drafts.
2. Write-by-size (`lsown.py 0 240`; tools in `build/tools-shared/worker_tools/alch129/`, `alch108/targets.txt`). Not yet looked at: `1A3BE0`, `1BD130`, `vfunc2A8`, `vfunc70__22igPsx2BlendEquationExt`, `1BCB80`, `1B1360`, `1AE030`/`1AE0F0`, `vfunc70`/`74__16igPsx2DisableExt`, `vfunc8C__7igImageFv`, `1A3980`.
3. Guarded near-misses (hard-functions rows): `vfunc318` (11 diffs, s0/s1 in case 0), `vfunc74__15igVisualContextFv` (102, igRef take-over zero byte + colouring), `func_001A5B90`, `func_001A40D0`, `func_001B6840`.
4. `vfunc12C`, `vfunc174`, `vfuncF8`, `func_001A2F10`: only with a compiler dump. `vfunc64` blocked on igContext 0x64.

## The lever (works)
- Appends: `int index = list->getCount(); if (index < list->getCapacity()) list->_count++; else func_0013A480(list, index + 1, size); ((T*)list->_data)[index] = v;`
- igMatrixStack `push`/`pushTop` in the header already use it. A "load top" site is `if (stack->getCount() == 0) stack->push(m); else func_001D9F90(stack->getTop(), m);` written out (no inline yet; ruling pending if one is wanted).
- A switch whose cases each touch a different stack: one `igMatrixStack* stack;` local set per case got 6 of 7 cases right in vfunc318; per-case block locals and direct calls swap registers.
- One-case `switch` + `default` where the target does `beq` to the case and `b` to the default (func_001BC9C0).

## Skip
- As in the earlier list: `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, vec copies, converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840`, getMeta copies, igRef destructor copies, static-list getters, `sw zero` constructors, igCustomStateCollection's template slot INCLUDE_ASM.

## What worked / avoid
- `tools/lane/try.sh` scores the guarded body for a function that already has one; edit it in place.
- The guard refuses heredocs with python and chained git commands: write scripts with the Write tool, one git command per call.
- Retype: sed `config/symbol_addrs.txt`, the headers, the `INCLUDE_ASM` name, then `configure.py --split`.
- Scripts: `build/alch132/guard.py` (wrap INCLUDE_ASM in a NON_MATCHING body), `v2.py`/`v3.py` (switch generators).
