# typename2 hand-off (unit-local Unk types)

Done (byte-identical, objdiff report unchanged against report_start.json):
- Float vector copies -> `igVec3f`/`igVec4f` in game_2A7270, 2AFC10, 2F8650, 300F70, 31DE60, 337FF0, 33D360, 36EB00, 373860, 3D6B00, 36DCC0, 35A5E0, 32B1C0.
- `UnkObjRef` -> `igObjectRef` (not yet in game_2AB7A0); game_2A7270's `UnkRefObject`/`UnkRefSlot` -> `igObject`/`igObjectRef`.
- layer2d.h's `UnkRGBA` and game_2F9AF0's local `UnkColor` -> color.h's `UnkColor`.
- Rows (config/renames.tsv): UnkRanks AiOrders, UnkActorBlock ActorSelection, UnkColor ColorRGBA, UnkCamSlots CamNodes, game_36EB00's UnkKey* -> Anim2DKey*.

Avoid: layer2d.h's `UnkLayerVec4` -> igVec4f (game_341B00's local Layer2DUnit then emits `__ct__7igVec4fFv`; comment on the type, toolchain.md 5.13). Check locals and defined globals of structs with vector arrays before a header swap.

Scripts (build/typename2/): retype.py FILE OLD NEW ... (drops the local typedef, renames uses), fixv.py FILE (`.v[0..3]` -> `.x..w`), check.sh (split, full build OK line, objdiff report, cmprep; ~7 min), firstshift.py (first symbol whose built address moved: finds the unit when the OK line fails), sizes.sh.

Open, in order:
1. game_2AB7A0: its UnkVec3/UnkVec4 (`v[N]`) -> igVec3f/igVec4f, UnkObjRef -> igObjectRef and `axis.normalize()` built byte-identical but dropped two guarded scores (entry_copy_node_position 79.49 -> 61.73, entry_copy_node_position_heading 84.28 -> 84.0); reverted. Try without the normalize change, or ask for a fold16-style ruling.
2. game_2D2310 `UnkVec3f` (g_attack_saved_angles; the game's own empty ctor `vec3_init` may be igVec3f's), game_33D360 `UnkQuad33D`/`UnkCorner33D` (arrays in structs: check locals).
3. The other unit-local Unk types (grep `typedef struct Unk` in src/game); placement.h/actor.h vector views keep their documented reasons.
