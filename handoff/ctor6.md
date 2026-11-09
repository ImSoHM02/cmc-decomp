# ctor6 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor6"; `handoff/ctor3.md` and `handoff/ctor1.md` for the recipe.

## Done
- igSorter (0x1E1380): 0x08-0x78 reference members `igRef<T>` from ctor3's `sorter_members.txt`
  (`_cachedPackage` 0x7C raw), ivt in C, 15 copies 0x1E15F0-0x1E19E0 linked, 14 named.
  Byte-identical on the first full build; no exact igSorter user moved.
- igMorphInstance (0x1EA180): 9 members `igRef<T>`, ivt in C, copies 0x1EA2C0-0x1EA3A0 linked
  (`0x1EA3A0` `__ct__10igGeometryFv`, the implicit base constructor). The earlier base destructor
  copy `0x1E95B0` is named `__dt__10igGeometryFv`; its INCLUDE_ASM line is renamed to that name
  (the split writes `__dt__10igGeometryFv.s`). Byte-identical first build.
  Side effect: the original's game code `func_003229E0` references 0x1EA350, now
  `__ct__22igRef<13igVertexArray>Fv`; its `config/gate_known.txt` fingerprint was refreshed
  (same finding, b2d8b10483e6).
- igCompileTraversal (0x1F1A30): 7 members `igRef<T>`, ivt in C (calls igCommonTraversal's ctor
  and dtor out of line), copies 0x1F1B50-0x1F1BF0 linked, `0x1F1BD0` named. Byte-identical.
- GATES ctor6 (final): build OK, 4/4 passed, 0 WARN/HIT, 29 better, 0 worse; 7783 -> 7812.

## Next targets, in order
1. igDriverDatabase (0x129680) and igMediaFile (0x123730) in `alchemy_1169E0`. Members already
   `igRef<T>` (twins1); their ivts inline the member constructors (only `__ct__8igObjectFv` is
   called out of line). Write the ivt in C, drop `func_00129770`/`func_001297F0` and
   `func_001237F0` (the copies after them; check what they are first), name them, full build.
   1169E0 compiles slowly: a full build takes about 3-4 minutes.
2. Any other asm `instantiateVtable` with `jal` copy + `addiu a0, s0, OFF` runs (grep the
   `instantiateVtable__*.s` files in asm/nonmatchings for `__ct__` calls). Stay out of 1911B0
   (lane ctor5).

## Watch
- Naming a copy that game code takes the address of (array constructors via func_00100270)
  moves that game function's gate fingerprint: refresh its `gate_known.txt` row.
- Base headers with a user-declared constructor make MWCC inline the member constructors.

## Scripts (build/ctor6/)
`fb.sh` full build, `syms.py SPEC`, `sorter_hdr.py`, `sorter_src.py`, `morph_src.py`,
`ctrav_src.py` (one-shot edit scripts: header igRef conversion, ivt body, INCLUDE_ASM drops),
`known_fix.py` (gate_known refresh).
