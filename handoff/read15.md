# read15 hand-off (game_337FF0, game_33D360 readability)

Rows: `config/renames.tsv` block `# read15, 2026-11-20` (81 rows). The bank D_005032D0's entries are 2D image objects, named `image2d_*` (`sprite_*` is taken by game_31DE60's UnkSprite); handbook bullet "(read15, ...)" after types9.

Functions left without a name (asm or unclear): func_00337FF0, func_00338600, func_00338610, func_003387F0, func_00338EA0, func_00339010, func_00339020, func_00339770, func_00339E10 (colour), func_0033A190 (alpha), func_0033A450, func_0033AFB0, func_0033B010, func_0033BCC0, func_0033BD10, func_0033C050, func_0033C370, func_0033C4A0, func_0033C690, func_0033DD40, func_0033FF40, func_00340150, func_003401E0, func_00340270; the ss* slot functions func_00340610-func_00340C10 (Alchemy-style mangled names wanted).

Types to rename by hand (their names are in mangled symbols, so unit-scoped rows are refused): `UnkLight` in game_33D360 and its view in game_337FF0 (`__dt__8UnkLightFv`, `__dt__12UnkLightSlotFv`) -> `Image2D`/`Image2DSlot`; `UnkRec33D` (`__dt__9UnkRec33DFv`) -> the bank base; `UnkTexture` (game/texture.h, `__ct__10UnkTextureFv`) -> a texture/CLUT set name. `D_005032D0` (proposed `g_bank`) -> `g_image2d_bank` once the type is settled.

Doubt to check: game_36EB00's `sound_*` names (sound_start_bank01, sound_stop) drive this bank as kind 1 and g_layer2d as kind 0; they may be 2D shows, not audio.

Fields renamed in source: UnkSlot33D unk68 -> texture, UnkLight unk3E -> rectCount; UnkActor2 unkCC -> track, unkC8 -> heldObject, unkFA -> clipSlot, unkF6 -> lightTag.

Scripts: build/read15/nocomment.py (lists functions without a comment above), addcomments.py.
