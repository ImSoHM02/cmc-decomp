# types16 hand-off (2026-11-17)

Branch worktree-agent-types16. Details: docs/matching-log.md "## types16 (2026-11-17)".

Done: renames `__ct__12UnkPlacementFv` (0x2D7840), `__ct__10UnkFloat12Fv` (0x2D7830),
`__ct__11UnkWorldPosFv` (0x2D7820) (extern "C" bodies in game_2D2310). actor.h: 0x000 is
`union { UnkTransform cur; UnkPlacement place; }` (matrix = `place.m`; actor.h includes placement.h,
whose `UnkVec4` is now `UnkPlaceF4`); 0x11C/0x124 are `UnkCellXZ { s32 x, z; }`. 0 worse, 2 better.

Blocked: MWCC 2.3 C++ has no anonymous structs (`union { struct { ... }; X x; }` leaves the
struct's names undefined), so the copy-typed overlays need one member per union or a named member.
UnkPlacementEx and its copy ctor name are unchanged.

Open, in order (plan in the `func_002EF320` row of docs/hard-functions.md):
1. Single-member overlays: prev/saved (UnkFloat12), unkE8/unkF8 (UnkWorldPos), 0x108 (UnkPlaceF4),
   0x118 (f32), 0x170 (UnkShorts4), 0x178 (igMatrix44f), as anonymous unions.
2. 0x134-0x16F as a named, 4-aligned struct member (a 2-aligned 60-byte struct copies by halfwords,
   UnkWords15 by words), about 250+ uses migrated. Error-driven: rename, `xargs ninja -k 0 <
   build/types16/tg.txt`, fix each "undefined identifier" line, repeat (cascades hide sites).
   Most are in game_38C400, game_34A070, game_341B00, game_37E970. Ask the orchestrator first.
3. Then UnkActorBase's copy ctor in game_2E7D50 (rename to `__ct__12UnkActorBaseFRC12UnkActorBase`)
   and func_002EF320 as `UnkActor before = *D_004FE0E0.attacker;` and the target.

Avoid: anonymous structs; f32 for 0x11C-0x128 (the uses are ints, the pair struct copies via FPRs).

Scripts (build/types16/): chk.sh, cc1.sh, an.c (anonymous struct test), al.c (alignment copy),
p2.c (8-byte struct copy), tg.txt (all objdiff targets).
