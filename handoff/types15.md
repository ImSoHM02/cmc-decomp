# types15 hand-off (2026-11-17)

Branch worktree-agent-types15. Details: docs/matching-log.md "## types15 (2026-11-17)".

Done: `func_002EFEA0` -> `__ct__10UnkIntListFRC10UnkIntList`, written as UnkIntList's copy constructor
member in game_2E7D50 (UnkPair gone). actor.h tail 0x1C4-0x23F reshaped to the sn5 layout: `list`
(UnkIntList, was unk210/unk214), `ids1..ids4`/`effectIds` as UnkIds8 (`.v[i]`), scalar `ids0`, unions at
0x1C8 (`unk1C8`/`unk1C8f`) and 0x218 (`effects`/`effectsF`). 0 worse over all 54 game units.

Open, in order:
1. Orchestrator: proposed-names rows (types15) - UnkPlacementEx's copy ctor as UnkActorBase's, and
   func_002D7840/func_002D7830/func_002D7820 as the UnkPlacement/UnkFloat12/UnkWorldPos default ctors.
2. Head of the actor (0x000-0x1C3) as one UnkPlacementEx object, then func_002EF320
   (`UnkActor before = *D_004FE0E0.attacker;` and the target). Plan in the hard-functions row.
   Without the rename: `struct UnkActorBase : UnkPlacementEx { 0x1C4.. }` gives the same copy sequence.

What works: unions copy as their first member (u8/s32/f32 scalars, 15-word struct, 4-short struct,
float struct): put UnkPlacementEx's POD first and the actor's names beside it.
Avoid: unions of byte arrays (`__copy`), one-element `u8[1]` members (computed address), POD-only
classes (block copy). UnkTransform is shared with UnkPose (game_2AB7A0, game_2C3500): give the actor's
cur its own type rather than changing UnkTransform.

Scripts (build/types15/): chk.sh UNIT..., cc1.sh NAME, fz.py, units.txt (all game units),
ed_tail.py (done), sn6..sn11.c (copy experiments).
