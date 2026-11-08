# alch11 chain hand-off (alchemy_1169E0), last lane alch41

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, alch20 195, alch23 45, alch30 17, alch33 7, alch39 10, alch41 3 (see `docs/matching-log.md` "## alch39", "## alch41").

## Open targets, in order
Tools: copy files (not the folder) from the alch41 worktree's `build/alch41/`: `ls2.py` (needs `targets.txt` from `t/targets.py 400 > build/<lane>/targets.txt`), `t/put.py BLOCKS.c`, `t/chk.py`, `t/applysyms.py`, `slotfns.py`, `rep.py` + `tr.sh BLOCKS.c` (replace already-written bodies and score them). Re-path `alch41` with one `sed -i ... -- FILE` per file.
1. Pool slot 0xAC is settled (`igResult vfuncAC(igMemoryPoolInfo*)`). Malloc's body is guarded (hard-functions row "vfuncAC__18igMallocMemoryPool"); Arena's (0x17BAB0) is unwritten: same `strstr` chains for `_releaseOptions` (flags 2,4,1,0x10,8,0x80,0x40,0x20 from "Fill".."MaxSizeReached"), `_releaseChecking` -> `_heapIntegrityCheckLevel` (0x68), `_releaseMessages` -> `_messageLevel` (0x6C); when `this` is `D_00470908`'s word at 0x30 (carve it in `igArkCore`), bit 0 of the flags follows `_poolOptionFlags`; then `func_0017DC50(this, flags)`.
2. Slot 0xEC (count, block array): `vfuncEC__17igStackMemoryPoolFv` walks the array backwards subtracting block sizes (bitfield `dsll32 1/dsrl32 1`) from 0x1C. Then the Malloc/Stack/Arena 0x13C bodies.
3. `igMetaField::vfunc60` is `return vfunc5C();` but the original masks with 0xFFFF: check what slot 0x5C really returns (all overrides) before writing it.
4. `igContext::vfunc54` (`func_00139D60`): body ready, blocked until `alchemy_1911B0.c` `func_001C9420` calls it by member.
5. `func_001595F0`, `func_0015F280` return types; `func_00159600/640/680`; `func_0013DF00/30/60`; `func_001680E0`.
6. `ls2.py 40 56` (`1451D0`, `146270`, `14B490`, `159760`, the `vfunc84` setter wrappers 1375E0/138B10/13C700/14CB20/14DDE0/15AEA0/169EA0/1465F0), then `64 64`, `80 80`.

## What worked
- A forwarded `igResult` is `igResult result = Base::f(...); return result;` (exact twice); `return Base::f(...);` tail-jumps.
- Write new bodies as `#nm` blocks with `t/put.py`, gate, then `bash tools/unguard_loop.sh alchemy/alchemy_1169E0 build/<lane>/report.json`.
- Signature changes as one asserted script (`s41.py`): header, `INCLUDE_ASM`, `symbol_addrs.txt` together; then `configure.py --split` before the full build (the split stamp ignores source edits).
- String literals in this unit are pooled `.rodata` strings (`D_0042D0E8`..): written as literals; not yet proved in a linked body.

## Leave
- Template members, `igRef<T>` destructor copies, `getMeta__6igFileFv`, `getMeta__12igMemoryFileFv`, the three `vfunc28` (vtable emission): data move.

## Avoid
- Never run gates while editing the unit. The harness refuses long `&&` chains with `$VAR` commands: put them in a script.
