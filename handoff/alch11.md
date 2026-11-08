# alch11 chain hand-off (alchemy_1169E0), last lane alch49

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9 (see `docs/matching-log.md` "## alch49", "## alch46", "## alch41").

## Open targets, in order
Tools: copy files (not the folder) from `build/tools-shared/worker_tools/alch49/` once merged (else alch46's): `ls2.py`, `rep.py`, `tr.sh`, `t/*.py`, `slotfns.py`, and alch49's `s49.py`/`s49b.py` (asserted signature renames), `c4.py`/`c5.py`/`c6.py` (body writers). Re-path the lane name with one `sed -i ... -- FILE` per file.
1. The other overrides of slots 0xAC/0xB0/0xB4, now `int (igObject* object1, igObject* object2)` (1 when the field is equal in both objects): igObjectRefMetaField (pointer compare, then `func_00160850(a, b)` for two non-null objects), igStringMetaField (same shape), igObjectRefArrayMetaField, igMemoryRefMetaField. All still `INCLUDE_ASM` under the new mangled names.
2. igCompoundMetaField's remaining slots: 0x9C/0xA0/0xA4 (loops like 0x98 but 26-38 lines differ: read them), 0x68/0x70/0x74..0x80, 0xB8..0xDC. igMetaField's own 0x9C/0xA0/0xA4 bodies tell the signatures.
3. Arena `vfuncAC` (0x17BAB0), recipe in the alch41 row "vfuncAC__18igMallocMemoryPool".
4. Slot 0xEC of the pools (count, block array); long, a whole lane.
5. `igContext::vfunc54` (blocked on `alchemy_1911B0.c`), `func_001595F0`, `func_0015F280`, `func_00159600/640/680`, `func_0013DF00/30/60`, `func_001680E0`.
6. `ls2.py 40 56` leftovers: `1451D0`, `146270`, `14B490`, `159760`, `137770`, `16C5F0`, `16AEE0` (find the vtable or caller first), `vfunc8C__16igMemoryDirEntryFv`, `vfunc64__9igIGBFileFv`, `vfuncDC__17igStringMetaFieldFv`, `vfunc58__8igFolderFv`; then `64 64`, `80 80`.

## What worked
- Slot renames as one asserted script (header, `INCLUDE_ASM`, `symbol_addrs.txt`, written bodies), then `configure.py --split`, then gates. CW mangles `(igObject*, igObject*)` as `FP8igObjectP8igObject` (no `T1` compression).
- igCompoundMetaField forwarding slots: `for (int i = 0; i < _fieldList->_count; i++) ((igMetaField**)_fieldList->_data)[i]->vfuncNN(...);` exact bare; the all-equal ones add `if (!...) return 0;` and `return 1;`.
- `igMetaField::vfunc60` exact as `int` returning an `unsigned short` local set from `vfunc5C()` (the `andi 0xFFFF` is the conversion of the local).
- Compile one object: `build/tools-shared/venv/Scripts/ninja.exe build/objdiff/src/alchemy/alchemy_1169E0.c.o`, then objdump `--disassemble` that object.
- Wait on a background gate run with a foreground `until grep -q EXIT <output>; do sleep 5; done` (timeout 400000).

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies (vtable emission): data move.

## Avoid
- Never run gates while editing the unit. A header change rebuilds many units: a gate run takes about 3 minutes.
