# alch11 chain hand-off (alchemy_1169E0), last lane alch30

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17 (see `docs/matching-log.md` "## alch20", "## alch23", "## alch30"). No misses in the source and no hard-functions rows.

## Open targets, in order
Tools: copy `build/alch30/` from the alch30 worktree (`ls2.py`, `try1.sh BLOCKS DECL`, `t/chk.py`, `t/put.py`, `t/applysyms.py`, `revert_skipped.py`, `t/targets.py`). Refresh `targets.txt` first: `python build/<lane>/t/targets.py 100000 > build/<lane>/targets.txt`. `try1.sh` starts from `build/<lane>/clean.c`: copy the unit there before each batch.
1. `igContext::vfunc54` (`func_00139D60`): body ready and exact (`bool igContext::vfunc54(int capability) {}`, symbol `vfunc54__9igContextFi`), blocked because `alchemy_1911B0.c` `func_001C9420` calls it as `func_00139D60()`. Once alch31's unit calls `igContext::vfunc54(capability)`, apply it.
2. `ls2.py 48 48` and `64 64`: what is left needs a class, a slot signature or a field:
   - Pool placeholders: `igMemoryPool` slots 0x74/0x78/0xAC/0xC8/0xCC/0xD0/0xEC/0x13C are `void vfuncXX()`. `func_0014F460`/`490`/`4C0` call 0xC8/0xCC/0xD0 on `D_00470AA0` with (a0, a1[, a2]); `func_0014F670` slot 0x13C(block); `igAliasMemoryPool::vfunc78/vfuncEC/vfuncAC`. Changing a pure base slot changes every override's mangled name (symbol renames across pool classes): one lane's job.
   - `igLocationTable::vfunc54` (`_locations->_count / 5`, int), `vfunc70`/`igMemoryDictionary::vfunc7C` (`a1 % capacity` unsigned, 0 if capacity is 0): placeholders `void`, need signature + symbol renames.
   - `func_00159510`/`func_00159550`: `igObject::operator new(size, NULL)`/`delete` when the byte at `D_00470908` 0x00 is set, else `malloc`/`free`; needs a named `igArkCore` member at 0x00 (now `_unknown00[0x34]`).
   - `func_001595F0`, `func_0015F280` return types; `func_00159600/640/680` call slots 0x54/0x58/0x64 of `func_001595F0()`'s object (class unknown; game calls it `UnkPoolManager`).
   - `func_0013DF00/30/60` (`func_0016ACE0(a0, string); return 1;`), `func_001680E0` (stores to `D_003F0400`/`D_003F03F8` by `lui`, `D_0046E844` by `$gp`).
3. Then `ls2.py 80 80`, and the old list in alch23's section (arena done).

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the three `vfunc28` (vtable emission): data move.

## What worked
- `extern "C"` factories under the `func_` name other units call: `registerClass()` then `func_0015D620(_Meta, pool)`.
- Bodies under a `func_` name used by another C file: keep the `func_` name; `applysyms.py` prints `SKIP used` for a renamed one, then turn the block back into `INCLUDE_ASM`.

## Avoid
- Never run gates while editing the unit. `try1.sh` compiles only the unit; gate before committing.
