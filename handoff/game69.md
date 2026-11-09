# game69 hand-off

Base d2da83e. Compiler 2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc.

## Done
- `func_0033C3D0` (game_337FF0) exact, unguarded: `if (D_005032D0 != NULL) { delete D_005032D0; }
  D_005032D0 = NULL;` on the real classes (`UnkSingleton : UnkRec33D`, `UnkLightSlot lights[24]`,
  `UnkLightSlot : UnkLight`, class `operator delete` calling `func_0014F780`).
- Renames in config/symbol_addrs.txt: `__dt__12UnkLightSlotFv` 0x33C440 (compiler-made, the old
  C `func_0033C440` is gone), `__dt__8UnkLightFv` 0x33E630 (`UnkLight::~UnkLight()` in
  game_33D360), `__dt__9UnkRec33DFv` 0x33FF60 (INCLUDE_ASM line renamed). Build byte-identical.

## What worked / avoid
- A bare `delete p;` folds the destructor's own null test (one `beqz`); the game has two, so the
  explicit `if (p) delete p;` (pending a ruling).
- MWCC emits a function that needs a compiler-made destructor after the NEXT function definition,
  then the destructor. So `func_0033C3D0` sits before `func_0033C380` in the source.
- Changing symbol_addrs re-splits and rebuilds every object (about 5 minutes at -j1).

## Open targets, in order
1. `func_002AABC0`/`func_002AAC30` (game_2A7270), 4/5 diffs: base local and real array type tried
   (no change). Next: `tools/mwdump.py` on the colouring. Row in hard-functions.md.
2. `func_0033C4A0` (singleton constructor; would let `func_0033C380` become `new UnkSingleton`)
   and `func_0033C5C0` (compiler-made `UnkLightSlot` constructor, needs `UnkLight::UnkLight()` =
   `func_0033E5C0` renamed `__ct__8UnkLightFv`).
3. Inline-after-use survey: `build/game69/survey.py N` (window N functions). Only game_309F50 had
   C on both sides; `-inline auto` there loses `func_0030C4F0`: refused.

## Scripts
- `build/game69/survey.py`, `build/game69/unitcheck2.py UNIT [OBJ]` (scores a hand-compiled object
  without ninja), `v_b.txt`/`v_c.txt`/`v_d.txt` (try blocks for the 2AABC0 pair).
