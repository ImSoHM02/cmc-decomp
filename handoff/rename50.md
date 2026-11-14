# rename50 hand-off

Chain: game_32E630's track destructor and func_00336380. Log: docs/matching-log.md `## rename50`.

Applied (batch split and full build byte-identical):
- `func_0032EF00` -> `__dt__8UnkTrackFv`, `D_0046E2B0` -> `__vt__8UnkTrack`,
  `func_0032E6F0` -> `__dt__11UnkRefArrayFv` (include/game/track.h: real destructors, and
  UnkRefArray's inline `operator delete`).
- Exact and bare: `UnkRefArray::~UnkRefArray()` (func_0032E790(this)); func_00332E60 now uses
  `delete clip->refs;` and stays exact.
- Guarded: `UnkTrack::~UnkTrack() { reset(); }`, 1 diff (vtable read through s1, game a0).

Open targets, in order:
1. UnkTrack destructor's `a0` base (row `__dt__8UnkTrackFv`): mwdump, or call it a compiler
   difference together with func_0032F510's row. Avoid: a local copy of `this` (same 1 diff).
2. Constructor names for func_00331C80 (UnkAnimTrack) and func_00331340 (UnkTimedTrack): first
   decide the igRef types (UnkScene's refB4/refC0/refC4 in game_32E630 are all UnkObjRef; refB4
   is an igActor, refC4 an igAttrSet; UnkAnimTrack's holder is igRef<UnkAnimHolder>). Read both
   constructors' asm (`asm/nonmatchings/game/game_32E630/`) and func_003314F0/func_003132A0.
3. Then func_00336380 as two new-expressions (row `func_00336380`).

Scripts: build/rename50/b1.py (destructor block), docs50.py; try blocks t1.txt, t2.txt.
