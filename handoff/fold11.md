fold11 (2026-11-20): image2d bank and sound state folded into headers; byte-identical.
Done: `include/game/image2d.h`: `UnkRec33D` (bank base: items, usedBits, count), `UnkLight` (the 0xA8
image2d object; 33D360's view, `slots` -> `channels`, `unk78` -> `key`, its `anim[4]` dropped: image2d_free
passes `light + 1` as the range end, as image2d_is_animating does), `UnkLightSlot`, `Image2DBank`
(`entries[24]`, `slots[24]`), `g_image2d_bank`. Units 2B7750, 2BB7A0, 337FF0, 33D360, 36EB00 (`&bank[h].chan`
-> `&bank->entries[h]`), 373860 (`image2d_at`, `image2d_set_key`, `layer2d_unit_set_key` on Layer2DUnit).
`include/game/sound.h`: `SndSong`, `SndDriverSong` (was UnkSoundCur), `SndLoad`, `SndPositional`,
`SndEmitter`, `SndState` (positional list 0x408, count 0x4A8, channels 0x4AA, emitters 0xA9C, bits 0x1A9C),
externs g_snd, g_snd_voice_songs, g_snd_voice_song; units 2F5850, 2FC0B0, 300F70; snd_channel_stop is
`(s32 sound, u16 time)` in both units.
Open, in order:
1. Symbol renames (orchestrator): the classes keep `UnkLight`/`UnkLightSlot`/`UnkRec33D` for their mangled
   symbols; rename to Image2D/Image2DSlot/Image2DBankBase together with __dt__8UnkLightFv,
   __dt__12UnkLightSlotFv, __dt__9UnkRec33DFv, __ct__ rows (game71's row lists the coupling).
2. Not started: the 0x60-byte entry light set (game_32E630's `UnkLightSet`, StageEntry.lights at 0x10C;
   also 2AB7A0, 2C3500, 337FF0 where `UnkActor2.counter`/`UnkCounter` is this set; constructor
   lightset_init, read51) into light.h as `EntryLightSet` (orchestrator). Leave game_3239B0's 64-slot class.
   Watch names: game_31DE60's 0x2C screen `UnkLight` differs from image2d.h's `UnkLight`. The set needs
   32E630's `EntryLight`, `UnkLitObject`, `UnkNodeRef` in light.h too; 337FF0 reads 0x58/0x5C as `s32`
   (`(unk58 | unk5C) == 0`, `(UnkAnim337 *)counter->unk5C`): read those before typing them `EntryLight *`.
   Guarded image2d_bank_draw_quads fell 98.67 -> 96.14 from UnkLight's true 0xA8 size (row updated).
3. 33D360's `Bitset` view (0x0 s32, 0x4 bits, 0x8 count) is UnkRec33D: fold it.
4. SndEmitter/SndPositional members are opaque (their code is asm): name them from snd_emitter_add.
Scripts: build/fold11/edit*.py (one-shot edits), checks.py.
