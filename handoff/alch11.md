# alch11 chain hand-off (alchemy_1169E0), last lane alch17

Done so far: alch11 75, alch13 63, alch15 74, alch17 17, all exact, no misses, so no hard-functions rows.
Read `docs/matching-log.md` "## alch17" and "## alch15" for the exact forms.
`arkRegisterFields` of this unit: all generated now, none left bare.

## Open targets, in order
Counts are from `build/alch17/survey.py` (bare `INCLUDE_ASM`, 1,663 in the unit, by masked body).
1. Slot-like bodies still bare; each needs an owner class from the vtables first (`genslots`' skip list covers some, compare it):
   - 68 `lui; jr; lw v0, %lo(X)`: global getters (`getStaticMeta__6igFileFv`, `func_00135560`...). Not read one by one.
   - 19 `jr; ld v0, N(a0)`, 18 `lw v1, %lo(X); jr; sw v1, N(a0)`, 16 `jr; daddu v0, 0, 0`, 15 `jr; addiu v0, N`, 12 `jr; sw a1, N(a0)`, 11 `j F; lw a0, N(a0)`, 11 empty `jr ra`, 13 `lw t9; lw t9; jr t9` (virtual jump), 7 `jr; lw v0, N(a0)`.
2. 11 at 11 instructions (`func_0018C8E0`, `func_0018D360`...): `if (a < b) { g(this, ..., N); }`, a compare of two members and a call.
3. 9 at 13 (`func_0013C620`, `func_00146500`, `func_0014CA00`, `func_0014DD00`...): `sscanf` on a string into a stack local, returning it: the `vfuncD8`-style parsers of the meta fields. Read one.
4. 15 at 20 (`func_00118D20`...), 16 at 25 (`func_00137330`...), 7 at 28 (`func_00138BF0`...): not read.
5. 7 at 13 (`func_00118480`, `func_0011DC00`, `instantiateFromPool__12igMemoryFileFP12igMemoryPool`...), a call, then `g(global, pool)`: probably `instantiateFromPool` with a `registerClass` call first. Read one.
6. Two-argument constructors: `__internalObjectList` (`0x14CB60`, give `igMemoryPool::vfuncC4` a signature through the sigbase flow), `igMetaField` (`0x15C280`), `igMetaObject` (`0x15D470`), both with a counted string and `D_00470A60`, so `NON_MATCHING`; `igObject` (`0x15ED70`, bitfield clears, then a byte at 0x7 from the virtual at slot 0x154 of what `func_00152580` returns).
7. `func_00164E40`: igQueue slot 0x2C, jumps to `func_00164CA0`: read the signature first.
8. `func_0018AC00`: a plain C++ class with no metadata (vtable `D_0045E430`, parent vtable `D_0045E850`): leave it until the class is known.
9. M0009 (28 at 30 instructions, `func_00119690`...) belongs to `names1`: leave them unless `dtsolve.py` marks them `L`.

## What worked
- `build/alch17/`: `gen17.py` (from `gen15.py` by `patchgen.py` and `patchgen2.py`), `cyc.sh BLOCKS DECL`, `keep15.py`, `app15.py`, `fin1.py` (adds `g.syms` to `config/symbol_addrs.txt`, refusing duplicates), `survey.py`, `sh1.sh NAME...`, plus `t/`.
- `cyc.sh` compiles and scores in 25 s; the gate takes 2 minutes.
- A file of `//== NAME` blocks with its `.decl` file is the unit of work; `t/chk.py BLOCKS -v | grep '^!!'` shows only the differing lines.
- When a field setup differs only in `meta`, `first` and a field's registers, give the field its own block scope and local.

## Avoid
- `cyc.sh` and `t/step.sh` leave the blocks placed in the unit. Run `git checkout src/alchemy/alchemy_1169E0.c` before any hand edit you mean to commit; alch17 once committed placed blocks by editing on top, and had to reset.
- Scripts that read the unit see only what is still `INCLUDE_ASM`: run them on a restored unit.
- `git diff --stat` on `docs/matching-log.md` before committing it; write it as UTF-8 bytes.

## Half-done
Nothing uncommitted. No gate proposals: the gate had 0 WARN and 0 HIT.
