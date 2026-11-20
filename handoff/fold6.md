fold6 (2026-11-20): g_scene's views folded into include/game/scene.h, each commit byte-identical.
Done: `Scene` (0x185E4, game_31DE60's layout) with SceneLight/SceneLightSet/SceneVertexBuffers/DrawCommand/
UnkAttr/UnkAttrState; used by 2A7270, 2B2C00, 2F9AF0, 2FC0B0, 312140, 317E20, 31DE60, 3239B0, 337FF0, 3B8680.
Clash picks: 0x94 `context` (eight views; typed igRef<igVisualContext> as the constructor owns it), 0x80
`clearColor` f32[4] (0x1846C keeps `clear`), 0x18474 `fadeFlags` u32, 0x185DC `cursor`/0x185E0 `sprite185E0`
(the two sprites; 2A7270's UnkBigSub was the light set plus these), 3239B0's `group` is `attrSets[9]`.
Ctor/dtor keep the symbols __ct__8UnkSceneFv/__dt__8UnkSceneFv (asm; rename with the type later).
Pitfall: `g_scene->context` is now an igRef user, so game55's held-back emission applies; 2A7270 needed a
declaration after scene_objects_delete and func_002AA4B0 (moved existing externs/prototype there).
How: build/fold6/fold.py UNIT TYPES old=new... (first `=` splits; never put `=` in the old text).
Open, in order:
- game_33D360's UnkRenderer33D/UnkDrawState33D (commented as Scene/DrawCommand views): scene.h pulls in
  layer2d.h, whose ColorChannel prototypes clash with 33D360's UnkLightColor; fold ColorChannel there first.
- game_32E630's UnkScene vs StageEntry: offsets agree (0xF0 flags, 0x10C, 0x124/0x128 links, 0x134/0x138
  in StageEntry's pad130), but 0xA8-0xE8 are igRef<igObject> in 32E630 and raw pointers in StageEntry
  (0xB0 UnkEntryXform*, 0xB4 UnkObjList*, 0xCC Track*): folding makes StageEntry non-trivial; needs a ruling.
- 2CB350, 2D2310, 2E7D50 still declare `void *g_scene`.
