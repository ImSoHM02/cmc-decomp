# alch1169lo chain hand-off (alchemy_1169E0 upper half, 0x150000-0x190000; after alch467)
Scripts: `build/alch467/` (alch464's set plus `pick.py SRC DST NAME...`, which copies named
`//==` blocks into a new try file so applied blocks drop out of the next try). Batch four to
six functions per try (40-80 s under `nice -n 19`); the diff is in
`build/try/alchemy_1169E0.chk` (left the try, right the target). Full build about 2.5 minutes.
Apply a block with `apall.py` only after try.sh says EXACT.

Done in alch467 (matching-log "## alch467"), exact and bare, full build OK, 1,768 bytes
- `func_0015D750`, `func_00160930`, `func_001567F0`, `func_001592A0`, igMemoryRefMetaField
  `vfunc9C`, `func_00168D40` (prototype now `igIGBFile* file`), `func_00169000`.

Open targets, in order
1. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 30 80 --root WT`, largest first.
2. Rows (alch467): `func_00168570` (thread load scheduled ahead of slot 0x54's call),
   `func_00161CD0` (find result colouring, a3 vs s0).
3. alch464's near misses from `t4.txt` and their rows: igArenaMemoryPool `vfunc13C` (3 lines),
   `func_0015BD50` (5), igStringTable `vfunc58` (24), `func_00188C40` (27).
4. igArenaMemoryPool `vfuncF0` (392 instructions; start from `initSystem`).
Blocked: `func_00160650`/`func_00160750` (twins of `func_00160850` that end with
`object1->vfunc18(object2)` / `vfunc1C(object2)`): igObject's slots 0x18/0x1C take the other
object, a mangled-name change (proposed in the report) before they can be written.
Skip: `func_00155E00`; igStandardQueue `vfunc70`/`vfunc78`; `func_00185920`/`func_00185940`;
`__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10, func_00170FC0.
What worked: a twin's body (the `func_00160850` field walk, the `vfunc74` pool lookup, the
removeAllDevices loop); an existing bool inline (`meta->isRegistered()`) where the target builds
`sltu` before the branch; C89 declarations at the top for a0/v1 temporaries; a separate `size`
local for a divisor where reusing `count` moved the s-registers.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`.
