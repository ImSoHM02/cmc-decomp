fold11 (2026-11-20): image2d bank and sound state folded into headers; byte-identical, guarded scores unchanged but one.
Done: `include/game/image2d.h` (`UnkRec33D` bank base: items, usedBits, count; `UnkLight` the 0xA8 image2d object,
`slots` -> `channels`, `unk78` -> `key`, `anim[4]` dropped for `light + 1`; `UnkLightSlot`; `Image2DBank` entries/slots;
`g_image2d_bank`) in 2B7750, 2BB7A0, 337FF0, 33D360 (bitset_init on UnkRec33D), 36EB00 (`&bank[h].chan` ->
`&bank->entries[h]`), 373860. `include/game/sound.h` (`SndSong`, `SndDriverSong`, `SndLoad`, `SndPositional`,
`SndEmitter`, `SndState` to 0x1AAC) in 2F5850, 2FC0B0, 300F70; snd_channel_stop `(s32, u16)` in both units.
Guarded image2d_bank_draw_quads 98.67 -> 96.14 from UnkLight's true size (row updated; colour only).
Open, in order:
1. Symbol renames (orchestrator): UnkLight/UnkLightSlot/UnkRec33D keep their names for `__dt__8UnkLightFv`,
   `__dt__12UnkLightSlotFv`, `__dt__9UnkRec33DFv` (and game71's `__ct__` set); rename all together.
2. Entry light set (game_32E630 `UnkLightSet`, StageEntry.lights 0x10C; 2AB7A0, 2C3500, 337FF0 `UnkCounter`) into
   light.h as `EntryLightSet` with 32E630's `EntryLight`, `UnkLitObject`, `UnkNodeRef`. 337FF0 reads 0x58/0x5C as
   `s32` (`(unk58 | unk5C) == 0`, `(UnkAnim337 *)counter->unk5C`): read those first. Leave game_3239B0's class;
   game_31DE60's 0x2C screen `UnkLight` is another type with the same name.
3. SndEmitter/SndPositional are opaque (asm users): name their members from snd_emitter_add.
Scripts: build/fold11/edit*.py (one-shot), checks.py (equiv+behav, report build/fold11/report.json).
