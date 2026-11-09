# game71 hand-off (follows game69)

Base 68823c1. Compiler 2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc. Nothing new exact;
source and config/symbol_addrs.txt are as on the base. Row: hard-functions.md "func_0033C4A0
(singleton constructor), func_0033C380, func_0033D730" (game71). Log: matching-log "## game71".

## What was learned (light singleton, game_337FF0 / game_33D360)
- With the five renames (`__ct__12UnkSingletonFv` 0x33C4A0, `__ct__12UnkLightSlotFv` 0x33C5C0,
  `__ct__10UnkSlot33DFv` 0x33D730, `__ct__8UnkLightFv` 0x33E5C0, `__ct__9UnkRec33DFv` 0x33FF40):
  `UnkLight::UnkLight()`, `UnkRec33D::UnkRec33D()` (the old C bodies as members) and the
  compiler-made `UnkLightSlot` constructor are exact.
- Blockers: the singleton constructor's slot loop stays rolled in 2.3 (game: unrolled x8);
  `new UnkSingleton` keeps the pointer in s0 (game: stores the constructor's return, frame 0x10;
  `-Cpp_exceptions on` does not change it). Since `func_0033C380` and `func_0033C5C0` are exact
  only under the old names, the renames must wait until all of these match.
- `func_0033D730`: empty inline element constructors become `__construct_array` calls plus a link
  error (inline bodies in `.dead`); the game has empty loops padded with 4 nops. Adding a copy
  constructor to the element class changes nothing.
- Each symbol_addrs edit costs a full re-split and rebuild (about 5 minutes at -j1), and reverting
  costs another. Try constructor variants first by hand compile with the renames in a scratch
  copy of the split, or make the renames only once the C is known to match.

## Open targets, in order
1. `func_002AABC0`/`func_002AAC30` (game_2A7270), 4/5 diffs. game71 dumped 2AABC0
   (`build/game71/dump_abc0`): 2.3 colours product a0, base v1, sum a1; the game has product and
   sum in one register (a1) and the base's `addiu` in a0. Next: a source where the product is the
   sum's own variable (offset first, base added to it); `mwdump_read.py --sim` before building.
2. Light singleton: find a matched unrolled pointer-store loop and a matched `new` that uses the
   constructor's return (game or Alchemy) as models; lane-local attempt sources were
   `build/game71/new_337FF0.c`, `new_33D360.c` (not committed).
3. Inline-after-use survey: `build/game69/survey.py N`.

## Scripts (lane-local, build/game71/)
- `unitcheck2.py UNIT [OBJ]` (copy of game69's: scores a unit's objdiff base or a hand-compiled
  object). Hand compile: `tools/cc.py --base <abs mwccps2.exe> <abs as.exe> SRC OUT <flags>`
  (absolute tool paths, else WinError 2).
