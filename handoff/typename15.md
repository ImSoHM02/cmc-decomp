# typename15 hand-off (unit-local Unk types, repeated prototypes)

Done (each byte-identical): game_337FF0 takes StageEntry everywhere (UnkActor2, UnkActorScene = igActor, UnkMatrixSource337 =
igAnimationSystem gone); StageEntry 0xC8 `igRef<igGroup> heldObject` (assigned through igRef, not by hand), 0xD4/0xD8 `igNode **`,
0xDC `attrs`, 0xE0 `material`. actor_request_anim now links exact (its root read through `operator T *`; row removed).
func_00214250/func_00214590 (igGroup append/remove) declared once in game/scenegraph.h; scene_attrset_remove_node returns int.
StageLink (stage.h) replaces UnkEntryRef, UnkRequest, UnkOwnerReq, UnkSlotJob; UnkLightSet moved to game/light.h.
Watch: an `igRef` read makes a function held (toolchain 5.6); actor_node_matrix needed the prototype block moved out of the
next `#ifdef NON_MATCHING`. Byte-compare the ELF (build/typename15/bindiff.py) when the size stays but bytes move.

Open, in order:
1. UnkStageJob (game_337FF0): it is StageLink's request at 0x0C (and StageEntry's 0x134/0x138): a shared `{u8 type; void *data}`
   type in stage.h embedded in both would retire it; UnkFileJob (jobs 2 and 4) is still a view.
2. entry_show (hard-functions row): 0xB0 is typed now; `func_00339010` is the out-of-line `igRef<UnkEntryXform>` getter.
3. scene_attrset_add_node/remove_node and stage_lights_* prototypes still repeat per unit (game_2CB350, 2D2310, 2A7270, 337FF0).
4. UnkLayerVec4 stays (ruling typename2: Layer2DUnit's corners[4] would emit igVec4f's constructor); UnkBlendFunctionView stays.
5. Symbol rows wanted: UnkLightSet's name is in __ct__11UnkLightSet / __dt__.
Scripts: build/typename15/ (check.sh, fdfull.py with no names = every function, bindiff.py, the edit scripts).
