# read1 hand-off (readability: game_3D3290, game_3D4F40, game_3D6B00)
Done: all three units have comments on each function (bar trivial getMeta bodies) and rows in
`config/renames.tsv` (block `# read1, 2026-11-20`); handbook 3.8, 3.9 and 3.13 updated.
Left unnamed: `func_003D7470` (smaller root of a quadratic from four 4-float vectors; read its caller
`func_003AFC80`), `func_003D5830` and `func_003D5B80` (out-of-line copies of igSceneInfo's destructor
and meta getter; their natural names would clash with Alchemy's own), `func_003D69C0`/`func_003D69D0`
(ParticleTimer's traversal function and member), enum storage `D_0050AA20`-`D_0050AA38`.
Header field proposals (not edited):
- battle.h vars 0x182-0x185 `unk182`..`unk185` -> `playTimeState`, `playHours`, `playMinutes`,
  `playSeconds` (handbook 3.13, func_002B6C80).
- cardman.h `UnkSaveEntry.unk0B[0..2]` -> play time h/m/s (func_002F3180); `unk06` -> `status`.
- cardman.h type rows are in the block; `UnkCardRecord` (a battle-state copy) is left for whoever
  names `D_0048FDE0`'s type.
To confirm: `card_` over proposed `memcard_`, `snd_stream_` over `sound_stream_`, `stream_file_*` for
3D7EB0/81B0/8200 (the movie opcode reads them), and the mangled Alchemy role form
(`arkRegister__13ParticleArrayFv`) over alchemy_names.txt's `ParticleArray_arkRegister`.
