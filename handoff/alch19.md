# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8, alch124 4, alch127 6, alch129 7, alch132 7, alch134 0, alch137 0, alch140 3, alch142 2, alch146 8 exact and linked (`0x1B8460`, `0x1B8900`, `0x19E3E0`, `0x19E6A0`, static meta tables `0x1ADB90`, `0x1ADC00`, `0x1ADC40`, `0x1ADCB0`). Read `docs/matching-log.md` "## alch146", "## alch140".

## Open targets, in order
1. Static meta tables left: `func_001ADD20` (8 entries, 4 diff, registers; row), `func_001ADDC0` (needs a name for `D_004726F8`, a `_Meta` pointer also used by vfunc60/vfuncB0/B4). Look for more of the same pattern near `0x1ADB10`-`0x1ADE10` (guard byte `lb %gp_rel(D_0046E9xx)`, then `_Meta` loads): the form `static char initialized; static igMetaObject* table[N]; if (!initialized) { initialized = 1; table[k] = X::_Meta; ... } return table;` is exact and links with no tool change.
2. `func_001B8370` (2 diff, delay-slot fill from the join; row).
3. `func_001C8800` (guarded, 7 diffs, frame 0xB0 vs 0xC0 only): read `vfunc60__18igPsx2VertexStreamFv`'s stack temporaries first.
4. `vfunc60__18igPsx2VertexStreamFv` (396 words), `vfunc20__19igPsx2VisualContextFi` (372), `vfunc54`/`vfuncEC__20igVertexArray2HelperFv`.
5. `vfunc74__15igVisualContextFv` once (row); `vfunc318` (11 diffs, row).
6. By size: `lsown.py 0 240` (copy `t/targets.py` from worker_tools/alch108 first). Plain-C ones at 112-240 bytes are the next pool.

## What worked / avoid
- Register order of pointer/table locals follows declaration and assignment order: declare first, assign in target order (0x1B8460: `d` before `s`; igClut pair: `i`, `data` first).
- `or` operand order follows locals: compute a sub-value into a named local (0x1B8900 alpha) to get the target's operand order.
- `daddiu v0,zero,1` = a `bool` local set in an if/else chain. A surviving branch to the common exit came from `else if (x != 5) return false;` (ruling pending); empty arms, same-value stores and empty inlines fold away.
- Header increments (`i++, s--, d--`) help some loops (0x1B8740/87C0/8370), hurt others (0x1B8460, 0x1B8900).
- vfunc318 and func_001C8800 notes: see their rows.

## Skip
- As before: `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, `vfuncF8`, `vfunc174`, `func_001A2F10`, `vfunc12C`, `func_001C8C30`.

## Tools
- `tools/lane/try.sh UNIT BLOCKS [--keep]`, then gates, then `tools/unguard_loop.sh UNIT build/LANE/report.json`. The guard refuses heredocs whose text mentions git and compound commands with git: write files with the Write tool and run one plain command per call.
