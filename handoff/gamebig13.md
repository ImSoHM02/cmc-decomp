# gamebig13 hand-off (2026-11-15)

Chain: game_32E630's big untried body and the base track's destructor.
Read the `func_0032EF00` and `func_00336380` rows in `docs/hard-functions.md` and
`docs/matching-log.md` "## gamebig13". No source change this lane; no body made exact.

Scratch compiles (gitignored, `build/gamebig13/`): `cc1.sh NAME SYMBOL` compiles `NAME.cpp`
with the unit's 2.3 flags (MWCIncludes set) and prints SYMBOL's disassembly. `dt.cpp`,
`base.inc`, `v1`-`v3.cpp`: the track destructor; `nw.cpp`, `v4`-`v7.cpp`: the new-expressions.

Open targets, in order:
1. `func_0032EF00`: a real non-virtual `~UnkTrack()` (body `reset();`, `UnkRefArray` with a
   real destructor) gives the whole body including the `blez` test. Left: the game reads the
   vtable through `a0`, 2.3 through `s1` (same as func_0032F510's row). Next: a
   spelling that evaluates the object into the argument register first (a mwdump shows the
   `this` copy as the load base already before allocation), or a compiler difference.
   Exact also needs three symbol names at once (orchestrator): `__dt__8UnkTrackFv`
   (func_0032EF00), `__vt__8UnkTrack` (D_0046E2B0), `__dt__11UnkRefArrayFv` (func_0032E6F0).
2. `func_00336380` (860 instructions): blocked on the constructor renames of func_00331C80 and
   func_00331340 (new-expressions with by-value igRef arguments, built only when the allocation
   is not NULL). Find the form first in scratch: the game allocates first and inlines the
   argument copies; placement new and `?:` allocate first but call the copy constructor out of
   line; class or global `operator new` inline the copies but build them before allocating.

Avoid: writing func_00336380 in the unit before the renames; the unit-local `UnkTrackVptr`
view (ruling gametwin7).
