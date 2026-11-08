# alch11 chain hand-off (alchemy_1169E0), last lane alch46

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3, alch46 12 (see `docs/matching-log.md` "## alch46", "## alch41", "## alch39").

## Open targets, in order
Tools: copy files (not the folder) from `build/tools-shared/worker_tools/alch41/` (or alch46's once merged): `ls2.py` (needs `targets.txt` from `t/targets.py 400 > build/<lane>/targets.txt`), `t/put.py BLOCKS.c`, `t/chk.py BLOCKS.c [-v]`, `t/applysyms.py`, `slotfns.py`, `rep.py` + `tr.sh BLOCKS.c`. Re-path the lane name with one `sed -i ... -- FILE` per file. `rep.py` finds a written body by its first code line, so a block starting with `#nm` or a declaration does not work with it: edit the unit with the Edit tool instead.
1. `igMetaField::vfunc60` (`return vfunc5C();` + `andi 0xFFFF`): all 0x5C overrides really return 16 bits (`lhu` of an int `_num`, `andi` after a shift), so `unsigned short` is right for 0x5C; the extra mask in 0x60 is unexplained. Try 0x60 returning `int` with the call result in an `unsigned short` local (needs igCompoundMetaField's override changed with it). One or two compiles, then a row.
2. Arena `vfuncAC` (0x17BAB0), recipe in the alch41 row "vfuncAC__18igMallocMemoryPool".
3. Slot 0xEC (count, block array); `vfuncEC__17igStackMemoryPoolFv` walks backwards subtracting bitfield block sizes from 0x1C. Long; give it a whole lane.
4. `igMetaField` slot 0x98 probably also `(igObject*, void*)` like 0x88..0x94 (`func_0015C970`); check its overrides before renaming.
5. `igContext::vfunc54` (blocked on `alchemy_1911B0.c`), `func_001595F0`, `func_0015F280`, `func_00159600/640/680`, `func_0013DF00/30/60` (`func_0016ACE0(a0, &D_00429AF0); return 1;`, types unknown), `func_001680E0`.
6. `ls2.py 40 56` leftovers: `1451D0`, `146270`, `14B490`, `159760`, `137770`, `16C5F0`, `16AEE0` (no C callers, class unknown: find the vtable or caller first), `vfunc8C__16igMemoryDirEntryFv`, `vfunc64__9igIGBFileFv`, `vfuncDC__17igStringMetaFieldFv`, `vfunc58__8igFolderFv`; then `64 64`, `80 80`.

## What worked
- Setter wrappers `extern "C" void f(igMetaField* field, T value) { field->vfunc84(&value); }` exact bare with the caller's types.
- `sltu; xori 1; andi 0xFF` after a call: declare the callee `bool` and write `return !f(...);`.
- A forwarded `igResult` is `igResult result = Base::f(...); return result;`.
- Write member bodies of meta-field and pool classes as `#nm` blocks with `t/put.py`, gate (writes `report.json`), then `bash tools/unguard_loop.sh alchemy/alchemy_1169E0 build/<lane>/report.json`, gate again.
- Signature changes as one asserted script (`build/alch46/s46.py`, `s41.py`): header, `INCLUDE_ASM`, `symbol_addrs.txt` together; then `configure.py --split`.

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the `vfunc28` bodies (vtable emission): data move.

## Avoid
- Never run gates while editing the unit. The harness refuses long `&&` chains mixing `sed` edits with builds: one command per call.
