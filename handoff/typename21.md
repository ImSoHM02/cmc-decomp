# typename21 hand-off (Transform fold, game_2A7270 headers, CardData labels)

Done (byte-identical): UnkFloat12 folded into `Transform` (now in game/placement.h with UnkActorVec4);
two function rows rename its constructors at the merge (until then the lane's objdiff shows
`__ct__10UnkFloat12FRC10UnkFloat12` at 0 and UnkPlacementEx's copy at 99.88: names only).
game_2A7270 includes battle.h/keymgr.h (typed g_battle_mgr, g_anim2d). UnkTerrain = g_card_data[301..308].
Frame clock: stays separate symbols (49 asm functions name them; dropping needs symbol_addrs).

Open, in order:
1. UnkPlacementEx -> ActorBase after the rows apply: ActorBase (actor.h) types 0xE8/0xF8 as igVec4f where
   the out-of-line copy constructor copies Vec4 (`__ct__4Vec4FRC4Vec4`); align the members, then a
   type row or fold. UnkPlacement (0x74, cur Transform + matrix, own copy ctor) sits in ActorBase's union.
2. Image2DRect (game_33D360) into game/image2d.h once a second unit needs it.
3. DebugFont's second view in game_35A5E0: name it from its users.
4. `extern s64 D_00493380` is declared locally in six units: one declaration in clock.h.
Rows: matching-log "## typename21"; game-structs Transform and CardData rows.
