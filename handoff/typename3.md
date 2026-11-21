# typename3 hand-off (unit-local Unk types)

Done (byte-identical; objdiff report unchanged except the two scores below):
- game_2AB7A0: `UnkVec3`/`UnkVec4` -> `igVec3f`/`igVec4f` (`.x`-`.w`), unused `UnkObjRef` dropped; local `UnkVec3_normalize` kept. Guarded `entry_copy_node_position` 79.49 -> 61.73, `_heading` 84.28 -> 84.0 (hard-functions row "game_2AB7A0 (typename3)").
- game_2D2310 `UnkVec3f` -> `igVec3f`; `vec3_init` row -> `__ct__7igVec3fFv` (renames.tsv). game_33D360 `UnkQuad33D`/`UnkCorner33D` -> `igVec4f` (no locals of those structs).
- game_2B2C00 `UnkVtxUv` and stage.h's camera strip `points` -> `igVec2f`.
- game_317E20 `UnkSlot4` -> `igObjectRef` (pool_slot_init/delete are igRef's out-of-line ctor/deleting dtor).
- game_312140 `UnkOwner` -> `igAttrSet` (`owner->_attributes._ptr`).

Avoid: game_312140's `UnkVtxUv` -> igVec2f builds byte-identical but lowers guarded `vtx_write_points_2d` 93.69 -> 91.64 and `vtxwriter_put_quad` 90.27 -> 87.81 (reverted; needs rows or a ruling before it goes in).

Open, in order:
1. game_312140 `UnkVtxUv` (above); `UnkList` (count/capacity/data at 8/0xC/0x10) is a copy of igDataList (`_count`, `_data`): retype with field renames, `objlist_get` is likely igTObjectList's `get` out of line.
2. game_31DE60 `UnkSlot4` (s32 zeroed by func_00321450/func_00321460: likely igRef ctors too, weaker evidence).
3. The rest by use count (`grep -ho "Unk[A-Z][A-Za-z0-9_]*" src/game/*.c | sort | uniq -c | sort -rn`); `UnkRefObject` (game_312140) and `UnkActor2` (game_337FF0) are documented views; `UnkLightSet` is in a mangled symbol (rename needed first).

Scripts: build/typename3/ retype.py, fixv.py, check.sh (~5 min; venv ninja), firstshift.py; report_start.json is this lane's baseline.
