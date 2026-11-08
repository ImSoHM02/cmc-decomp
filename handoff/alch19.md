# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8, alch124 4, alch127 6, alch129 7, alch132 7, alch134 0, alch137 0, alch140 3 exact (`0x1B83E0`, `0x1B8610`, `0x1B8840`, linked). Read `docs/matching-log.md` "## alch140", "## alch137".

## Open targets, in order
1. `func_001C8800` (guarded, 7 diffs, frame 0xB0 vs 0xC0 only). Row: not spill slots (dump: only matrices/matrixCount spill). Read `vfunc60__18igPsx2VertexStreamFv`'s stack temporaries first (same 0xC0 frame; values stored to 0xA0/0xA8/0xB8 and reloaded before null tests): that struct/handle type is the likely source of the `_vdata` null tests and of the extra frame bytes.
2. `vfunc60__18igPsx2VertexStreamFv` itself (396 words, igRef take-over of a1's object at 0x14, `func_001A8850`, list search, `_Meta__17igUnsignedIntList`/`igVec4ucList` checks through slot 0x50, `instantiateFromPool__17igUnsignedIntList`, setCount). Not started.
3. `vfunc20__19igPsx2VisualContextFi` (372), `vfunc54`/`vfuncEC__20igVertexArray2HelperFv` (872/988). Not looked at.
4. `vfunc74__15igVisualContextFv` once (row).
5. Function-local statics: `func_001ADB90`, `func_001ADC00`, `func_001ADC40`, `func_001ADCB0`, `func_001ADDC0` (and neighbours): a guard byte at `$gp` (`D_0046E9xx`) then an array of `_Meta__...` pointers in `D_00471Cxx`, returning the array. matching-notes "Game code" line on local statics; decide how the unit's bss symbols map before writing them.
6. `vfunc318` (11 diffs): row has the dump numbers; the case-0 web of `stack` is the variable's first web. No natural form found yet.
7. By size: `lsown.py 0 240` (copy `t/targets.py` from worker_tools/alch108 and run `python t/targets.py 100000 > build/alch108/targets.txt` first). The bottom of the list is mostly weak ctors/dtors, `_Meta` getters and local statics (see 5); the plain-C ones at 112-240 bytes are the next pool.

## What worked / avoid
- Dump script: `build/alch137/t.sh UNIT SIG MANGLED BODY` (reread2's with paths changed; BODY must include the closing brace; SIG is the line start of the guarded body).
- A `const T&` `append` inline in igTDataList changes nothing in func_001C8800 (code and frame).
- vfunc318: a dead `stack = 0` is removed before the webs; a direct `_projMat->pushTop()` in case 0 moves the swap to case 1; MWCC keeps case source order.

- alch140 (converters): register order of pointer/table locals follows declaration order, so declare locals first and assign them in target order; `~(unsigned char)a << 1` gives the `andi 0xFF; nor` alpha path; `0xF8u` gives `srl`; a two-step `x = ...; x &= mask;` keeps the target's register; clamp ternaries become `movz` (worse) here.

## The lever (works)
- Appends: `int index = list->getCount(); if (index < list->getCapacity()) list->_count++; else func_0013A480(list, index + 1, size); ((T*)list->_data)[index] = v;`

## Skip
- As before: `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, `vfuncF8`, `vfunc174`, `func_001A2F10`, `vfunc12C`, `func_001C8C30`, converters left (`0x1B8370`, `0x1B8460`, `0x1B8740`, `0x1B87C0`, `0x1B8900`) and `0x19E3E0`/`0x19E6A0`: alch140 rows have the near misses (1-6 diffs, 17 for the clut pair).

## Tools
- `tools/lane/try.sh UNIT BLOCKS`; `#nm` blocks for guarded drafts. The guard refuses heredocs with python, `$(...)`, subshells around bash, and chained cp/sed writes: one plain command per call, write files with the Write tool.
