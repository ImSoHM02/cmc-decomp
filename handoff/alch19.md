# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8, alch124 4, alch127 6, alch129 7, alch132 7, alch134 0 exact (2 guarded drafts). Read `docs/matching-log.md` "## alch134", "## alch132".

## Open targets, in order
1. `func_001C8800` (guarded, 7 diffs, frame 0xB0 vs 0xC0 only). Row in hard-functions.md. Find what takes 16 more stack bytes; body is otherwise exact.
2. `func_001C8C30` (guarded, 261 diffs, one attempt). Row: registers, second take-over zero byte before `instantiate`, `ref->_data = data` order.
3. The remaining `func_0013A480` callers: `vfunc20__19igPsx2VisualContextFi` (372 words), `vfunc60__18igPsx2VertexStreamFv` (396), `vfunc54`/`vfuncEC__20igVertexArray2HelperFv` (872/988). Not looked at.
4. `vfunc74__15igVisualContextFv` once (row: tagless, uncounted igRef init). Note func_001C8C30 has the opposite: an extra zero tag byte before a release-then-instantiate; compare both.
5. Write-by-size (`lsown.py 0 240`; tools in `build/tools-shared/worker_tools/alch129/`, `alch108/targets.txt`). Not yet looked at: `1A3BE0`, `1BD130`, `vfunc2A8`, `vfunc70__22igPsx2BlendEquationExt`, `1BCB80`, `1B1360`, `1AE030`/`1AE0F0`, `vfunc70`/`74__16igPsx2DisableExt`, `vfunc8C__7igImageFv`, `1A3980`.
6. Guarded near-misses: `vfunc318` (s0/s1 in case 0, reread2), `func_001A5B90`, `func_001A40D0`, `func_001B6840`.

## What worked (alch134)
- Declaration order of locals sets the s-register colouring: in func_001C8800 the later-declared local got the lower s-register; `int i; int found; int count; unsigned int* format;` matched the target.
- `return;` after a leading case instead of `else` puts `ld ra` in the branch delay slot like the target.
- `found > -1` gives `slti`+`bnez` where `found >= 0` gives `bltz` (ruling needed).
- `p ? p : 0` reproduces a null test on `_vdata[n]` (ruling needed; may be a cast/inline in the original).

## The lever (works)
- Appends: `int index = list->getCount(); if (index < list->getCapacity()) list->_count++; else func_0013A480(list, index + 1, size); ((T*)list->_data)[index] = v;`
- igMatrixStack `push`/`pushTop` in the header use it.

## Skip
- As before: `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_0019E3E0`/`func_0019E6A0`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, `vfuncF8`, `vfunc174`, `func_001A2F10`, `vfunc12C`, converters `0x1B8370`..`0x1B87C0`.

## Tools
- `tools/lane/try.sh UNIT BLOCKS`; for a guarded non-exact draft, `venv python tools/lane/try.py put UNIT BLOCKS` with `#nm` blocks.
- `build/alch134/ops.py FILE.chk` lists only lines whose opcodes differ.
- The guard refuses heredocs with python, `$(...)` in sed arguments and chained cp/python: one plain command per call.
