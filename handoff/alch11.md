# alch11 chain hand-off (alchemy_1169E0), last lane alch33

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 6 (see `docs/matching-log.md` "## alch30", "## alch33"). No misses in the source and no hard-functions rows.

## Open targets, in order
Tools: copy files (not the folder) from the alch33 worktree's `build/alch33/`: `ls2.py`, `try1.sh BLOCKS DECL`, `insdecl.py`, `inc2.py`, `t/chk.py`, `t/put.py`, `t/applysyms.py`, `revert_skipped.py`, `t/targets.py`, `slotfns.py`. Re-path `alch33` in them with a per-file `sed -i ... -- FILE` (the harness refuses sed over a computed file list).
1. `igContext::vfunc54` (`func_00139D60`): body ready (`bool igContext::vfunc54(int capability) {}`, symbol `vfunc54__9igContextFi`), blocked until `alchemy_1911B0.c` `func_001C9420` calls it by member (alch34).
2. Pool slots still placeholders: 0x13C (`func_0014F670` calls it with one block; Malloc/Stack bodies read a size from the block header; decide the return type from the `dsll32/dsrl32` uses), 0x74, 0x78, 0xAC, 0xEC. `python build/<lane>/slotfns.py 13C 74 78 AC EC` lists the overrides. `igAliasMemoryPool::vfunc13C` (0x134600) and `vfunc74` (0x133EB0) have no `INCLUDE_ASM` in the unit: check the split before renaming.
3. `igLocationTable::vfunc54` (`_locations->_count / 5`, int), `vfunc70`/`igMemoryDictionary::vfunc7C` (`a1 % capacity` unsigned, 0 if capacity is 0): signature + symbol renames.
4. `func_00159510`/`func_00159550`: need a named `igArkCore` member at 0x00 (carve from `_unknown00[0x34]`).
5. `func_001595F0`, `func_0015F280` return types; `func_00159600/640/680`; `func_0013DF00/30/60`; `func_001680E0` (see alch30's list in the log).
6. Then `ls2.py 48 48`, `64 64`, `80 80`, and the old list in alch23's section.

## What worked
- Signature changes as one script (`s64.py`, `scc.py`): header lines, `INCLUDE_ASM` names and `config/symbol_addrs.txt` renamed together, each replacement asserted unique; then one full gate run.
- `extern "C"` wrappers keep the `func_` names game units call (`func_0014F460`/`490`/`4C0`).
- A slot returning a value in `$v0` with `this` in `$a0` is not `igResult` (a class, returned through a hidden pointer).

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the three `vfunc28` (vtable emission): data move.

## Avoid
- Never run gates while editing the unit. `try1.sh` compiles only the unit; gate before committing.
