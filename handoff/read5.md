# read5 hand-off (game_317E20 naming)

Every function of game_317E20 has a row in `config/renames.tsv` (block `# read5, 2026-11-20`) except `func_003186D0` (same body as `func_00318560`, `scene_node_clear_bound`; a second name like `scene_node_clear_bound2` was left to the orchestrator). `func_0031D4C0` (`layer2d_unit_attach_obj`) sets unit flag bits 4-6, whose meaning is still unknown. Types: Layer2D, Layer2DUnit, Layer2DModel, SpriteRecord, ColorChannel, PoolSet. `UnkSlot4` has no row: game_31DE60 defines its own `UnkSlot4`, and a type row renames both.

Done in source: comments above every function, a unit comment, layer2d.h fields `textures` (model 0x30), `id` (record 0x58), `spriteId` (unit 0xC2), `texture` (unit 0xD4), `vertexBase` (layer 0x1902), `hasBlock` (unit 0x40); game_31DE60's uses follow.

Left, in order:
1. layer2d.h unit fields `unk3C`, `hasBlock` (0x40, named from its writes only; check the asm readers), `self` (0x44, points at the unit: probably the renderer list node's owner), unit flag bits 4-6.
2. game_317E20's `UnkAllocOwner` is a second view of `UnkSlotSet` (0x40 the default pool): fold it into PoolSet once both names are applied; `func_00319640`'s second argument is unused.
3. `UnkSlotSet` fields `arena44/48/4C`: 0x48 is the 0x133333-byte arena, 0x4C the 0x40000 one handed to the pool table as pool 3.
4. Parameters `arg1`/`arg2` of `func_0031CF30`/`func_0031CFF0` follow `anim_value_start`'s unnamed `arg2`/`arg4`; name them with anim.h.

Other headers: none changed beyond layer2d.h.
