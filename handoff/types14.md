# types14 hand-off (2026-11-17)

Branch worktree-agent-types14. Details: docs/matching-log.md "## types14 (2026-11-17)".

Done: renames `__ct__11UnkPlaceVecFRC11UnkPlaceVec` (0x2F00E0) and `__ct__10UnkFloat12FRC10UnkFloat12`
(0x2F0010). New include/game/placement.h with UnkPlaceVec, UnkFloat12, UnkPlacement, UnkPlacementEx; the
four copy constructors are C++ members in game_2E7D50 (explicit member-initialiser copies), all exact.

Open, in order:
1. Rename `func_002EFEA0` -> `__ct__10UnkIntListFRC10UnkIntList` (proposed-names.md, types14 row); it is
   written on `UnkPair` in game_2E7D50 and would become a member of UnkIntList (actor.h).
2. `func_002EF320` (hard-functions row, kind: struct): it is `UnkActor copy = *D_004FE0E0.attacker;`
   (and the target) with UnkActor's implicit copy inlined. Scratch build/types14/sn5.c reproduces the copy
   sequence with a stand-alone class; the real fix is reshaping UnkActorBase/UnkActor in actor.h so the
   placement classes are its members (cur+matrix = UnkPlacement, prev/saved = UnkFloat12, unkE8/unkF8 =
   UnkWorldPos, id arrays and effectIds as 8-byte POD structs of s8[8], effects as a POD of 8 floats).
   actor.h is used by many units: one header batch, one split, one full build.

Avoid: plain `s8[8]` array members in a class copied implicitly (MWCC calls `__copy`); arrays of one- or
two-byte classes (fully unrolled). An 8-byte POD struct gives the game's 4 x 2-byte loop.

Scripts: build/types14/chk.sh UNIT..., fz.py REPORT FUNC..., cc1.sh NAME (compile a scratch
build/types14/NAME.c with the game flags and dump it), sn.c..sn5.c (actor-copy experiments), docs14.py (done).
