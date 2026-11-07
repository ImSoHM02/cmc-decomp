# alch11 hand-off (alchemy_1169E0)

Done: M0104 (38), M0046 (16), M0105 (14), M0107 (7): all exact. Gate clean, 4994 -> 5069. No misses, so no hard-functions rows.
Read `docs/matching-log.md` "## alch11" for the exact forms.

## Open targets, in order
1. M0106, out-of-line default constructors: `T::T() {}`. Named ones are `__ct__...Fv`; `func_0011D2C0` (igRefMetaField), `func_001225B0` (igMemoryPool), `func_0018AC00` (parent `func_00185920`, vtable `D_0045E430`) need names. Not compiled yet. A constructor scores 100% only when every virtual of its vtable is named in `config/symbol_addrs.txt` (matching-notes section 3); expect unnamed slots to show as relocation diffs first.
2. Two-argument constructors `T(igMetaObject* meta, int flag)`: `0x16E300`, `0x16E0F0`, `0x16DF10`, `0x169E50`, `0x14CAE0`, `0x138AC0`, `0x137590` are named `__ct__NTFP12igMetaObjecti` and declared. Body: parent `func_0015C280(this, meta, flag)` (probably `igMetaField(igMetaObject*, int)`, not declared yet), vtable, `_size` at 0x14 set to a per-class constant. Other classes' copies are in M0191 (`func_0013FB10`, `func_001650B0`) and nearby groups.
3. Field setups, 83 left: run `fseq.py` for the call sequence of each. Start with the 6 at 112 and 144 bytes with nothing between the table calls (`genfields.py` as it stands; the 8 at 16 or 32 bytes have no tables), then the typed lists (12, 224 bytes, one `registerClass` call), then `func_0015DB30, func_00120590` pairs. Read `func_00120590`'s use first: it is the igMetaObject factory.
4. M0009 (31): waits for the ruling below.
5. `genslots` skips and the rest of the survey under "## alch10".

## Ruling needed: M0009
They are out-of-line `igRef<T>::~igRef()` copies (`a1 = -1` from `instantiateVtable`, field types give T). A real template instance can't sit mid-unit in one translation unit. Options: leave `INCLUDE_ASM`, as the rule for mid-unit template instances says; or `extern "C"` functions written with an explicit `self->~igRef()`, which were not compiled and may count as invented code. This lane did neither. `instantiateVtable` of a class with `igRef` members calling these needs the same answer.

## What worked
- `build/alch11/t/`: alch10's set with lane paths, plus `fam.py`, `gi.py`, `gen105.py`, `re107.py`, `fseq.py`, `ct2.py`. `gen_inst.py` and `genfields.py` here take one argument, a file of names. `targets.py 100000 > build/alch11/targets.txt` first.
- twins.tsv's unit and function columns are out of date; pair by address.
- Exact functions move to `asm/matchings/` after a build; scripts must look in both folders (`ct2.py` shows how).
- A new-expression shape in a path (`beqz v0` around a call, `move a0,v0`) means a constructor even when the callee has no name. Try that before a temp.
- A local's declared class decides `move a0,v0` against `move a0,s0` after a `new`: `T* object`, not `igObject*`.

## Avoid
- The harness refuses `$PY ...; bash ...` and `$(cat ...)` in one command, and heredocs followed by a run. Spell the python path out and write files with Write first.

## Half-done
Nothing uncommitted. `handoff/alch11-gate-proposals.txt` was not needed: 0 WARN/HIT.
