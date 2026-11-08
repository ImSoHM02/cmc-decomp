# alch11 chain hand-off (alchemy_1169E0), last lane alch57

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3, alch57 3 (see `docs/matching-log.md` "## alch57", "## alch56", "## alch53").

## Open targets, in order
Tools: copy files (not the folder) from `build/tools-shared/worker_tools/alch57/` once merged (else alch56's): `od.py SYMBOL...`, `dis.py SYMBOL`, `ls2.py` (re-path `build/alch57/` with `sed -i ... -- FILE`), `rep.py`, `s57.py` (model of a two-unit slot rename), `ed*.py` (body edits as asserted replaces).
1. Slot 0xDC is renamed (`igStringRef vfuncDC(void* value, int arg)`, `FPvi`) in all 23 meta-field classes. Write the other primitive fields' 0xDC (Bool 0x1374E0, Char, Double, Enum, Float, Long, Short, Unsigned*): all `sprintf` into a 0x400 buffer, then `return igStringRef(buffer);`. They will all miss like igIntMetaField's (row "vfuncDC__14igIntMetaFieldFPvi": the original keeps the null test on the buffer address). Solve that one first (next try in the row), then the family follows. String/Struct/Compound/VirtualCFunc 0xDC differ: read their asm.
2. 0x9C: igMemoryRefMetaField (0x15B4xx: prints, then for `recurse` walks the elements with `_memberMeta`'s 0x60 slot, `func_0014F670`, `func_00160B00`, `func_001602C0`); igRawRefMetaField's (guarded 82.5, row). 0xA0 overrides of the ref fields.
3. igMemoryRefMetaField `vfuncA4` (guarded, 99.27%): the row names the next try (not attempted by alch57).
4. igCompoundMetaField's 0x68/0x70/0x74..0x80, 0xBC..0xDC; igIntMetaField `vfuncD8` (`sscanf(string, D_004299D0, &result)` with `int result = 0`).
5. `func_00160650`/`750`/`850`, `func_0015CF50`, `func_0015D000`; Arena `vfuncAC`; pool slot 0xEC.
6. `igContext::vfunc54` (blocked on `alchemy_1911B0.c`), `func_001595F0`, `func_0015F280`, `func_00159600/640/680`, `func_0013DF00/30/60`, `func_001680E0`; `ls2.py 40 56` leftovers.

## What worked
- `igStringRef(const char*)` in `igObject.h` with one `char* copy` local and one store.
- Printer declarations at the top of the unit: `func_00164010(const char* format, ...)`, `func_00164260()`, `func_001602C0(igObject*, int, const char*)`, formats `D_0042AD80`/`D_0042AD90` as `char[]`.
- A small `.sbss` object used as a string: declare it scalar (`extern "C" char D_0046E83C;`, pass `&D_0046E83C`) to get the `gp` address; arrays give `lui/addiu`.
- After moving a body behind `NON_MATCHING`, run `configure.py --split` again or the build stops on the missing `.s`.
- Slot renames as one asserted Python script, then `configure.py --split`, then ninja on the two objdiff objects, then `od.py`.

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies (vtable emission): data move.

## Avoid
- Never run gates while editing the unit (about 3 minutes).
- `sed -E` with `\1` followed by digits in the replacement. Compound shell commands with loops (the harness refuses them).
