fold12 (2026-11-20): image2d class rows and the entry light set; byte-identical.
Done: `config/renames.tsv` block `# fold12` (UnkLight -> Image2D, UnkLightSlot -> Image2DSlot, UnkRec33D ->
Image2DBankBase, bitset_init -> image2d_bank_base_init); test-applied (split, OK line, `--check` 0 left) and
reverted for the merge. game_31DE60's 0x2C light was already `SceneLight` (scene.h, fold6): no unit row needed;
docs that called game_31DE60's and game_3239B0's lights `UnkLight` now say SceneLight/Light so the type row
can't mislabel them. `EntryLightSet`, `EntryLight`, `UnkSceneNode`, `UnkNodeRef`, `UnkLitObject` moved from
game_32E630 into `include/game/light.h`; stage.h's `lights` is `struct EntryLightSet *`; game_337FF0's
`UnkCounter`/`UnkActor2.counter` became `EntryLightSet`/`lights` (`func_0033AFB0` ORs the two lights as `(u32)` words:
two `== NULL` tests give two branches, the game has one `or`; needs a ruling).
Open, in order:
1. Anim2D/Anim2DRes into keymgr.h (viewclust 1, 14): views clash at 0x4C (keymgr `f32 volume`, 36EB00 `f32
   time`, 373860 `s32 time`: 373860 is matched code, check its loads), 0xD0 (`s32 *data` vs `s32 unkD0`),
   0xDC (`unkDC` vs `dataId`), 0xE5 (`enableCount` vs `camCount`), 0xF8 (`enabled` vs `camUsed`), 0x100
   (`sounds` vs `res`), 0x60 (`anim60[0x24]`/`[0x40]` vs `Anim2DXform xform60`, 0x38 bytes). Anim2DRes:
   keymgr/36EB00 (mode, id, kind, flags, handle) vs 373860 (`flags7`, `u16 unit` at 0x8). read49's names
   (`keyPos` 0xF4, `inner` 0x60, `speed` 0xA0) agree with 373860 except 0xF4 there is `dataPos`.
2. game_337FF0's `UnkAnim337` is a view of `EntryLight` (value at 0x20 = color1, target at 0x30 = ref30):
   replace `(UnkAnim337 *)set->lights[1]` once cdraft11 is out of the unit (the target's slot 0x7C needs a name).
Scripts: none kept (sed one-liners).
