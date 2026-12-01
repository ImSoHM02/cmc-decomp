# typename22 hand-off (device, window and fog views; Image2DRect; clock; actor 0x108/0x118)

Done (byte-identical, objdiff unchanged): game_2A7270's stick/button device is `igController` (getId),
its event window `igWindow` (vfunc78, one counted placeholder: name igWindow slot 0x78);
game_35A5E0's `DebugFont` view is `FogSet` (`state->setEnabled(true)`); `Image2DRect` in game/image2d.h;
`extern s64 D_00493380` once in game/clock.h; ActorBase 0x118 `f32`, 0x108 `Clip *[4]` (both views).

Open, in order:
1. UnkPlacementEx -> ActorBase: 0xE8/0xF8 are Vec4 by the copy constructor, but game_373860 passes
   `&actor->unkF8` to func_001DD370 (igVec4f *): needs a way without a cast. Then 0x170 (UnkShorts4 vs
   skills[1]), 0x178 (igMatrix44f vs char[0x40]) and the 0x134-0x16F block (~250 uses).
2. game_2A7270: `extern void *g_fog_set` (twice) could be FogSet *; `UnkEvent` (mouse event) has no header.
3. open.py list: UnkLayerVec4 (kept POD, see layer2d.h), UnkTempActor (ruled view), UnkNodeColor
   (game_38C400: clut _pData, check whether 0x3C is entry 15), UnkTime37 (game_37E970).
Rows: matching-log "## typename22"; game-structs igController/igWindow/FogSet row; renames.tsv type rows.
