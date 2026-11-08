# alch11 chain hand-off (alchemy_1169E0), last lane alch56

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12, alch49 9, alch51 12, alch53 3, alch56 3 (see `docs/matching-log.md` "## alch56", "## alch53", "## alch51").

## Open targets, in order
Tools: copy files (not the folder) from `build/tools-shared/worker_tools/alch56/` once merged (else alch53's): `od.py SYMBOL...` (objdiff percent), `dis.py SYMBOL` (side-by-side disassembly, expected vs objdiff base), `ls2.py`, `rep.py`, `tr.sh`, `t/*.py`, `ung.py`, `s56.py` (model of a multi-class slot rename). Re-path the lane name with `sed -i ... -- FILE`.
1. **Slot 0xDC** is `igStringRef vfuncDC(void* value, int arg)` (hidden return in `a0`, `this` in `a1`; igMetaField's 0x15CEB0 returns a pool copy of `_fieldName`, null when unset; the int field's `sprintf`s `*value`). Blocked on scope: the rename also touches `alchemy_1C9820.c` (igVec2f/3f/4f/4uc/Matrix44f meta fields, which use the int argument) and wants an `igStringRef(const char*)` constructor in `igObject.h` (null check, then the pool copy as in `operator=`). Ask the orchestrator to give one lane both files. `igRefMetaField::vfuncDC` (`return igObjectRef();`) must stay exact as `return igStringRef();`.
2. Then `igMetaField::vfunc9C` (0x15D120): `vfuncDC(object + _offset, 0)` into a local `igStringRef`, `indent` defaults to `D_0046E83C` (gp) when null, then `func_00164010(D_0042AD90, indent, _fieldName, value)` and `func_00164260()`; igObjectRefMetaField::vfunc9C (0x163650) needs `func_001602C0`.
3. igMemoryRefMetaField `vfuncA4` (guarded, 99.27%): the row in `hard-functions.md` names the next try.
4. igCompoundMetaField's 0x68/0x70/0x74..0x80, 0xBC..0xDC.
5. `func_00160650`/`750`/`850`, `func_0015CF50`, `func_0015D000`; Arena `vfuncAC` (0x17BAB0, alch41 row "vfuncAC__18igMallocMemoryPool"); pool slot 0xEC.
6. `igContext::vfunc54` (blocked on `alchemy_1911B0.c`), `func_001595F0`, `func_0015F280`, `func_00159600/640/680`, `func_0013DF00/30/60`, `func_001680E0`; `ls2.py 40 56` leftovers.

## What worked
- Slot renames as one asserted Python script over headers, `symbol_addrs.txt` and `INCLUDE_ASM` names; then `configure.py --split` (always, also when a renamed `INCLUDE_ASM` sits behind `NON_MATCHING`: the build stops on a missing `.s`), then `ninja build/objdiff/src/alchemy/alchemy_1169E0.c.o build/expected/alchemy/alchemy_1169E0.o`, then `od.py`.
- `x == false ? -1 : 0` gives `xor; sltiu; negu`; `x ? 0 : -1` gives `sltu; xori; andi`. `bne v, 1` on a bool is `== true`.
- Register order: a local declared first (`int count;` at the top, assigned later) takes the later saved register.
- bool results: `andi 0xFF` where tested; equality overrides `if (a == b) return 1; if (!a || !b) return 0; return call;`.

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies (vtable emission): data move.

## Avoid
- Never run gates while editing the unit (about 3 minutes).
- `sed -E` with `\1` followed by digits in the replacement.
