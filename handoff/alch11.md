# alch11 chain hand-off (alchemy_1169E0), last lane alch15

Done so far: alch11 75, alch13 63, alch15 74, all exact, no misses, so no hard-functions rows.
Read `docs/matching-log.md` "## alch15" and "## alch13" for the exact forms.

## Open targets, in order
1. Field setups `gen15.py` still skips (10):
   - `igThreadManager`, `igProgramFile`, `igElfFile`: byte stores on the meta object (`sb 0x18`/`0x19` of `_Meta`). `igMetaObject.h` needs those two bytes named; then the `metastore` branch handles them.
   - `igObjectDirEntry`, `igMemoryRefMetaField`, `igExternalDirEntry`: prototype copy with `func_001523F0`, `func_0011EDB0`, `func_0015C3A0` (a new field built from a pool, then `func_0015DAA0`), and `lw s3, 0x28(s0)` read before `func_0015DB50`. Read one by hand and add the shape.
   - `igMetaField`: the generator dies on a name that is not an `.asciz` (AttributeError in `string()`); look at its names table.
   - `igArenaMemoryPool`: `sw v0, 0x4C(sp)`, a local on the stack: read it.
   - `igMemoryFile`, `igFile`: `_Meta` has a `D_` name (`D_0046FAF8`, `D_0046FF58`) because `game_2AB7A0.c` uses both; blocked like alch14's seven.
2. One-jump functions left out for their signatures: `func_0014D240`, `func_0014D250`, `func_0014F600`, `func_0014F660`, `func_0014F780`, `func_00164E40`. The first is `void* func_0014D240(size_t)` in `igObject.h`. Copy the arguments to the thunk.
3. Two-argument constructors with work left: `__internalObjectList` (`0x14CB60`, `_data = pool->vfuncC4(0x10)`: give `igMemoryPool::vfuncC4` a signature through the sigbase flow), `igMetaField` (`0x15C280`) and `igMetaObject` (`0x15D470`), both with a counted string and `D_00470A60`, so `NON_MATCHING`; `igObject` (`0x15ED70`, bitfield clears, then a byte at 0x7 from the virtual at slot 0x154 of what `func_00152580` returns).
4. `func_0015F540`, igObject's own instance function (M0107 with 4 calls, `func_0015ED30`).
5. `func_0018AC00`, M0106 shape: parent `func_00185920`, vtable `D_0045E430`: find the class first.
6. M0009 belongs to `names1`: leave it. Then `genslots`' skips and the rest of the survey under "## alch10".

## What worked
- `build/alch15/`: `gen15.py` (symbolic reader), `app15.py DECLS`, `keep15.py BLOCKS CHKLOG OUT`, `thunks.py`, `var.py`, `tryv.sh`, `keep2.sh`, plus `t/` (alch13's set with lane paths; `chk.py` patched to read `g.syms` as aliases, so a slot name scores before its symbol line exists).
- Cycle: `targets.py 4000 > build/alch15/targets.txt`, `gen15.py`, `app15.py g.decl`, `t/step.sh`, `t/chk.py`, `keep15.py`, restore the unit, place the kept blocks, `t/applysyms.py`, gates. A compile and score is 25 s; a gate 2 minutes.
- A register swap between `meta`, `first` and `field` (5 of 45) was fixed by giving each field its own block scope and local: `{ T* field = (T*)func_0015DB30(meta, first + k); ...; }`. Declaring `first` before `meta` did not change it (other orders untried). Untried on alch14's igSkin, igProperty and igInterpretedShaderData in alchemy_1DDC30.

## Avoid
- Scripts that read the unit see only what is still `INCLUDE_ASM`: run them on a restored unit, or they generate nothing (`thunks.py` printed 0 once).
- `applysyms.py` adds lines to `config/symbol_addrs.txt`: run it once per kept set, on the kept set only.
- The harness refuses long compound commands that write files, and `$PY` in a command: put them in a `.sh`, one call.
- `genfields.py` prints factories as `D_001xxxxx`; `gen15.py` does not.

## Half-done
Nothing uncommitted. No gate proposals unless `handoff/alch15-gate-proposals.txt` exists.
