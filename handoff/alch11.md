# alch11 chain hand-off (alchemy_1169E0), last lane alch39

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10 (see `docs/matching-log.md` "## alch33", "## alch39"). No misses in the source and no hard-functions rows.

## Open targets, in order
Tools: copy files (not the folder) from the alch39 worktree's `build/alch39/`: `ls2.py` (needs `targets.txt` from `t/targets.py 400 > build/<lane>/targets.txt`), `t/put.py BLOCKS.c`, `t/applysyms.py`, `slotfns.py`, `try1.sh`. Re-path `alch39` with one `sed -i ... -- FILE` per file.
1. `igContext::vfunc54` (`func_00139D60`): body ready (`bool igContext::vfunc54(int capability)`), blocked until `alchemy_1911B0.c` `func_001C9420` calls it by member.
2. Pool slot 0xAC: returns `igResult`, third argument has an int at 0x20 passed to slot 0x9C (see `vfuncAC__12igMemoryPoolFv`); find the type from a caller. Slot 0xEC: (count, block array), see `vfuncEC__17igStackMemoryPoolFv`. Then the Malloc/Stack/Arena 0x13C bodies (bitfield block headers).
3. `igMetaField::vfunc60` is `return vfunc5C();` but the original masks with 0xFFFF: check what slot 0x5C really returns (all overrides) before writing it.
4. `func_001595F0`, `func_0015F280` return types; `func_00159600/640/680`; `func_0013DF00/30/60`; `func_001680E0` (alch30's list in the log).
5. `ls2.py 40 56` (list was mid-way: `1451D0`, `146270`, `14B490`, `159760`, the `vfunc84` setter wrappers 1375E0/138B10/13C700/14CB20/14DDE0/15AEA0/169EA0/1465F0), then `64 64`, `80 80`.

## What worked
- Write new bodies as `#nm` blocks with `t/put.py`, gate, then `bash tools/unguard_loop.sh alchemy/alchemy_1169E0 build/<lane>/report.json`: a bare body whose class vtable has no address breaks the link with a GPREL16 overflow in `alchemy_246400`; the loop links what can link.
- Signature changes as one asserted script (`s39.py`): header, `INCLUDE_ASM`, `symbol_addrs.txt` together. New symbols via `t/applysyms.py` (read all output).
- `slotfns.py` prints `?` for a slot already written as a C body (it only matches `INCLUDE_ASM` lines).

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the three `vfunc28` (vtable emission): data move.

## Avoid
- Never run gates while editing the unit.
