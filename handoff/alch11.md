# alch11 chain hand-off (alchemy_1169E0), last lane alch53

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3 (see `docs/matching-log.md` "## alch53", "## alch51", "## alch49").

## Open targets, in order
Tools: copy files (not the folder) from `build/tools-shared/worker_tools/alch53/` once merged (else alch51's): `od.py SYMBOL...` (objdiff percent of one symbol), `ls2.py`, `rep.py`, `tr.sh`, `t/*.py`, `ung.py`, `s53b.py` (model of a multi-class slot rename). Re-path the lane name with one `sed -i ... -- FILE` per file. Spell paths out; the harness refuses compound `sed -i '/../{r ..}'` commands: use a Python script.
1. igCompoundMetaField 0xA4 (0x139270): `int sum = 0; for (int i...) sum += child->vfuncA4(a1, a2); return sum;`. The signature is open: igMetaField's (0x15CF30) returns -1 when `_persistent` (0x26) is clear, else 0; igRawRefMetaField's passes the second argument as the first argument of `func_0013C170(a2, *(object + _offset), 0, 0)`; igMemoryRefMetaField's (0x15B880) is long. Read `func_0013C170` to type the second argument, then rename in igMetaField, igCompoundMetaField, igMemoryRefMetaField, igRawRefMetaField (like `s53b.py`).
2. igMetaField::vfunc9C (0x15D120): calls slot 0xDC with a hidden return (a counted string, released at -4/-8) and `(this, object + _offset, 0)`, so slot 0xDC's signature comes first; igObjectRefMetaField::vfunc9C (0x163650) is short and needs `func_001602C0` declared.
3. igCompoundMetaField's 0x68/0x70/0x74..0x80, 0xBC..0xDC.
4. `func_00160650`/`750`/`850` (object compares at three depths), `func_0015CF50` (depth switch), `func_0015D000`.
5. Arena `vfuncAC` (0x17BAB0), recipe in the alch41 row "vfuncAC__18igMallocMemoryPool"; pool slot 0xEC (count, block array), a whole lane.
6. `igContext::vfunc54` (blocked on `alchemy_1911B0.c`), `func_001595F0`, `func_0015F280`, `func_00159600/640/680`, `func_0013DF00/30/60`, `func_001680E0`; `ls2.py 40 56` leftovers (`1451D0`, `146270`, `14B490`, `159760`, `137770`, `16C5F0`, `16AEE0`).

## What worked
- Slot renames as one asserted Python script over headers, `symbol_addrs.txt`, `INCLUDE_ASM` names and bodies; then `configure.py --split`, then `ninja build/objdiff/src/alchemy/alchemy_1169E0.c.o build/expected/alchemy/alchemy_1169E0.o` (the expected object keeps old names until rebuilt), then `od.py`.
- CW mangles a function-pointer parameter as `PF<args>_<ret>` (`PFP8igObjectP11igMetaFieldPv_i`); a typedef does not change the name.
- Loops: a cached count with `sltu` is `unsigned int count = ...; for (unsigned int i...)`; a re-read count with `slt` is the plain `int` loop.
- bool results: `andi 0xFF` where tested, absent when a `bool` function returns a `bool` call.
- Equality overrides: `if (a == b) return 1; if (!a || !b) return 0; return call;`.

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies (vtable emission): data move.

## Avoid
- Never run gates while editing the unit (about 3 minutes; a header change rebuilds many units).
- `sed -E` with `\1` followed by digits in the replacement.
