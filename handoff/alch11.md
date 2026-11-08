# alch11 chain hand-off (alchemy_1169E0), last lane alch51

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12 (see `docs/matching-log.md` "## alch51", "## alch49", "## alch46").

## Open targets, in order
Tools: copy files (not the folder) from `build/tools-shared/worker_tools/alch51/` once merged (else alch49's): `ls2.py`, `rep.py`, `tr.sh`, `t/*.py`, `ung.py` (drop guards by name), alch49's `slotfns.py`. Re-path the lane name with one `sed -i ... -- FILE` per file. The harness refuses `sed`/`cat` on `$VAR` paths and `for` loops over them: spell paths out or `cd` into the asm folder first.
1. igCompoundMetaField's remaining slots: 0x9C/0xA0/0xA4 (loops like 0x98 but 26-38 lines differ: read them), 0x68/0x70/0x74..0x80, 0xB8..0xDC. igMetaField's own 0x9C/0xA0/0xA4 bodies tell the signatures. Slot 0xB8 is the fourth depth of the equality test (`func_0015CF50` dispatches 0xAC/0xB0/0xB4/0xB8 on a depth 0..3), so it is `bool (igObject*, igObject*)` too: igMetaField's is `return 1;` (now `int vfuncB8()`), igCompoundMetaField's (`vfuncB8__19igCompoundMetaFieldFv`, 0x139590) is the 0xAC loop over `_fieldList` calling 0xB8 with both objects. Rename both (header, `INCLUDE_ASM`, `symbol_addrs.txt`; grep other units for `vfuncB8()` calls on meta fields first) and write the loop: likely 1 exact at once.
2. `func_00160650`/`750`/`850` (declared `extern "C" bool (igObject*, igObject*)` near `func_00160B00`): object compares at three depths; `func_0015CF50` (depth switch), `func_0015D000`.
3. Arena `vfuncAC` (0x17BAB0), recipe in the alch41 row "vfuncAC__18igMallocMemoryPool".
4. Slot 0xEC of the pools (count, block array); long, a whole lane.
5. `igContext::vfunc54` (blocked on `alchemy_1911B0.c`), `func_001595F0`, `func_0015F280`, `func_00159600/640/680`, `func_0013DF00/30/60`, `func_001680E0`.
6. `ls2.py 40 56` leftovers: `1451D0`, `146270`, `14B490`, `159760`, `137770`, `16C5F0`, `16AEE0` (find the vtable or caller first), `vfunc8C__16igMemoryDirEntryFv`, `vfunc64__9igIGBFileFv`, `vfuncDC__17igStringMetaFieldFv`, `vfunc58__8igFolderFv`; then `64 64`, `80 80`.

## What worked
- A bool-typed result shows as `andi 0xFF` where it is tested (`== false` or a `bool` local) and is absent where it is returned from a `bool` function; an `int` function returning a `bool` adds the mask. Use that to settle return types.
- Equality overrides: `if (a == b) return 1; if (!a || !b) return 0; return call;` (three returns, no result local).
- Register order: a local declared first gets the higher saved register (igMemoryRefMetaField 0xB0/0xB4 needed `int count;` before the two field pointers).
- Slot renames as one asserted script (header, `INCLUDE_ASM`, `symbol_addrs.txt`, bodies), then `configure.py --split`, then gates. CW mangles `(igObject*, igObject*)` as `FP8igObjectP8igObject`.
- Compile one object: `build/tools-shared/venv/Scripts/ninja.exe build/objdiff/src/alchemy/alchemy_1169E0.c.o`; `t/chk.py BLOCKS.c -v` scores blocks; `tr.sh BLOCKS.c` replaces written bodies and scores.

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies (vtable emission): data move.

## Avoid
- Never run gates while editing the unit. A header change rebuilds many units: a gate run takes about 3 minutes.
- `sed -E` with `\1` followed by digits in the replacement (`\150` is group 1 then "50"): it silently wrote `func_001606550`.
