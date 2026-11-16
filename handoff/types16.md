# types16 hand-off (2026-11-17)

Branch worktree-agent-types16. Details: docs/matching-log.md "## types16 (2026-11-17)".

Done: renames `__ct__12UnkPlacementFv` (0x2D7840), `__ct__10UnkFloat12Fv` (0x2D7830),
`__ct__11UnkWorldPosFv` (0x2D7820) in symbol_addrs.txt and game_2D2310 (extern "C" bodies, as
`__ct__12UnkActorBaseFv`). Full build byte-identical.

Blocked: MWCC 2.3 C++ has no anonymous structs. `union { struct { ... }; X x; }` leaves the
struct's names undefined, so the actor head cannot overlay UnkPlacementEx's members on several
actor fields at once. UnkPlacementEx and its copy ctor name are unchanged.

Open, in order (plan in the `func_002EF320` row of docs/hard-functions.md):
1. 0x000 as `union { UnkTransform cur; UnkPlacement place; }`, the actor `matrix` uses as
   `place.m` (MWCC compiled UnkPlacement inside an anonymous union without complaint).
2. 0x134-0x16F as a named, 4-aligned struct member (a 2-aligned 60-byte struct copies by halfwords,
   not as UnkWords15 does), with about 400 uses migrated. Error-driven: rename, build all 54 units with
   `ninja -k 0`, fix each "undefined identifier" line (game_38C400, game_34A070, game_341B00 and
   game_37E970 hold most). Needs an orchestrator call first: it is a big field-use change.
3. 0x11C/0x124 as f32 pairs (UnkFloat2), about 10 uses; check that the s32 uses compile the same.
4. Then UnkActorBase's copy ctor in game_2E7D50 (rename to `__ct__12UnkActorBaseFRC12UnkActorBase`),
   and func_002EF320 as `UnkActor before = *D_004FE0E0.attacker;` and the target.

Avoid: anonymous structs anywhere (MWCC ignores their names); placement.h's `UnkVec4` collides with
local `UnkVec4` typedefs in six units once actor.h includes placement.h (rename it first).

Scripts (build/types16/): chk.sh, cc1.sh, an.c (anonymous struct test), al.c (alignment copy test),
tg.txt (all objdiff targets for `xargs ninja -k 0`).
