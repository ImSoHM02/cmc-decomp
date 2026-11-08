# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14 exact; alch50 unguarded 0xA8. Read `docs/matching-log.md` "## alch61" and "## alch58".

## Open targets, in order
1. Write-by-size continues. `python build/<lane>/lsown.py 0 160` (copy `build/alch61/lsown.py`, refresh `targets.txt` with `t/targets.py 100000`). Most entries left under 128 bytes are `igRef` destructor copies (the 128-byte `dsll32 ... func_0015F5D0` shape: skip), getMeta copies (`0x1C97D0`..`0x1C9810`: skip) or unowned helpers.
2. Quick ones with a known shape: `func_001C1050(igPsx2VisualContext*)` zeroes a field at 0x610 (inside `_pad610`, needs a member) and the 126 redundant-set counters from `D_00471F30`; `vfunc70__21igPsx2MultiTextureExtFiiUi` calls `_context` slot 0x244 with `(unitID, D_004356C0[stageType])` and `a3` still `stageType` (read `func_001C4FB0` for the slot's signature first); `vfunc350`/`vfunc420__15igVisualContextFv`; `func_001C2A60` (table lookup on bit 16).
3. Misses (no rows): `vfuncAC__11igPsx2ImageFv`: the target sets 1 with `daddiu` (u8/u16 local rule) but `unsigned char result` adds `andi 0xFF` with `int` return; try `bool` or `unsigned char` return in igImage/igPsx2Image (no C callers). `func_001BD2E0`: both `128.0f * x` and `x * 128.0f` give `$f0`/`$f1` swapped (target loads the field into `$f1`); try a `float` local for the field.
4. Larger converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840` (register numbering only, from alch58).
5. igPsx2VertexArray1_1 0xA0 (`0x1C5D90`, `NON_MATCHING`): its `hard-functions.md` row.

## What worked
- Blocks file of `//== NAME` + C, `t/put.py` to insert, `ts.sh BLOCKS [-v]` to score, `t/unput.py BLOCKS NAMES` to put the `INCLUDE_ASM` back.
- A slot signature change renames the symbol: edit `config/symbol_addrs.txt`, the `INCLUDE_ASM` line and the block's `//==` name to the new mangled name before `put.py`; the next build re-splits and `chk.py` then finds both sides.
- Signatures from evidence this lane: igVisualContext 0x8C `int`, 0x114 `(int, unsigned short, unsigned short)` (forwards to 0x110), 0x404 `int`; igVertexArray 0x78/0x7C `(int, const igVec3f*)`/`(int, igVec3f*)` (igPsx2VertexArray1_1 uses `_vdata[1]`); igPrimLengthArray 0x54 `unsigned int (unsigned int, unsigned int)`.
- Setters on `igPsx2VisualContext` as before: compare, count in `D_...`, store, then the GS call.

## Avoid
- `getMeta` definitions outside `NON_MATCHING`; the instantiateVtable bodies (lane ivt4); inline-constructor copies such as `__ct__11igMatrix44fFv`.
- Never run gates while editing the unit. No compound `$(...)`, no `xargs sed` (the harness refuses it).

## Half-done
Nothing uncommitted. No gate proposals.
