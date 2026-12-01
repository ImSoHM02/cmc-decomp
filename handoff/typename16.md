# typename16 hand-off (unit-local Unk types)

Done (each byte-identical): `StageJob {u8 type; void *data}` (game/track.h) embedded in StageLink 0x0C, StageEntry 0x134 and
Clip 0x30; game_337FF0's UnkStageJob and UnkFileJob (= Clip) gone; job 4 now `clip->ref08 = NULL; clip->ref04 = NULL;` through
igRef, still exact. StageEntry 0xB0 is `igRef<igTransform> sceneTransform` (scene_build makes it); UnkEntryXform gone; the
entry_show row updated. `RectF`/`RectI` (game/texture.h) replace UnkRectF, UnkRectF33D and UnkRectI337.

Open, in order:
1. UnkLightSet -> `LightSet`: needs symbol rows first (`__ct__11UnkLightSetFv` 0x3259B0, `__dt__11UnkLightSetFv` 0x325B90).
2. UnkActorPart (game_337FF0): passed to func_002001E0, which alchemy_1DDC30 defines as igAnimationDatabase's skeleton-list
   test `(igAnimationDatabase *, igSkeleton *)`; game_337FF0 declares it `(void *, UnkActorPart *)` with `_appearance`. One is
   wrong; settle that before typing the part (igSkeleton is only 0x1C bytes, the part reads 0x1C).
3. UnkClipObj337 (Clip's 0x18, virtual 0x64 maps an id to an index; guarded code only) vs track.h's UnkClipObj (0x1C).
4. game_33D360's UnkRect33D names 0x04 `top`, 0x08 `bottom`: it receives RectF.bottom at 0x04, so its names may be swapped.
5. Next unit-local Unk types by use count (open.py).
Scripts: build/typename16/ (check.sh = split, OK build, objdiff compare with report_start.json; fdfull.py; bindiff.py; open.py).
