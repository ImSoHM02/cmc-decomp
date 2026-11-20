# read26 hand-off: game_2FC0B0 (sound system, screen light opcodes)

Rows: `config/renames.tsv` block `# read26, 2026-11-20` (57 rows); handbook 6.1 line `(read26)`.

Functions left unnamed, in order:
- `func_002FD1B0`, `func_002FD830`: per-frame load work on the eight load slots (file reads, `snd_voice_song_fill`); read the asm before naming.
- `func_002FFC60` (driver song loader handler) and `func_00300430` (voice song loader handler) of the table `D_00416350`; `func_00300B60` (starts the current voice song, level 0x46, pitch 0xEB3 = 44100 Hz).
- `func_002FF750`: like `snd_channel_play` through RPC 0x0419 with a handle word; role of 0x0419 unknown.
- `func_002FF8B0`/`func_002FF910`, `func_002FF9E0`: the IOP buffer plus `D_0049D6A8` (script.h `UnkSceneAudio`) words and float timer; tie them to the voice opcodes first.
- `func_002FDCB0` sets MVOLL/MVOLR on both cores like `snd_set_master_volume` (read1, 0x3D7DF0); a second name is needed.
- `func_00300EB0`/`EF0`/`F30` pick game_300F70 handlers by song group; name after those.
- Opcodes `script_op_4162D0_13` (no-op), 16-23 (scene and cursor sprite effects) left.

Prefixes: the applied `sound_queue_command`/`sound_queue_free` and this lane's `sound_queue_dispatch` use `sound_`, the rest `snd_` (contributing.md); a later row could move the queue trio to `snd_queue_*`.

Shared-header field proposals: `UnkSceneAudio` (include/game/script.h) `unk08` -> `voiceTimer` once its writer is read.
Local views to fold: game_2F5850's `UnkSoundState`/`UnkSong` and game_300F70's views into `SndState`/`SndSong`; `UnkSoundCur` (the driver song view in this unit) into `SndSong`.
`UnkVolume` fields `unk0C` (keeps a ramp-down from stopping at 0), `unk1C`/`unk20`/`unk24` (stream positions used by `snd_voice_song_fill`), and `0x10`-`0x40` stream fields still to name.
