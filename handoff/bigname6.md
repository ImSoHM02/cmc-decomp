# bigname6 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname6, 2026-11-21` (4 Board field rows, 9 functions); handbook
lines `(bigname6)` in 7.2 (clip load poll), 7.4 (ray probe sweep, effect marks) and the sound sections.
Already named before this lane (bigname5's list was stale): `update__13ParticleArrayFUiUiPif`,
`board_fade_cursor_blockers` (func_0035C240). `ray_probe_test_geometry` keeps its name (swept sphere).
Left, in order (`awk '/^  0x/' build/namefill/placeholders.txt | sort -k2 -nr` after `namefill.py --report`):
- `func_003C8560`, `func_003C45C0` (game_3BC880): bigname2's open points still stand.
- `script_op_4171B0_7` (game_378090): commented; mixed sub-ops (read45), keeps its placeholder.
- `func_00301730` (game_300F70): kind 0x09, twin of `snd_cmd_bank_load` for driver channel slot + 6;
  name it once it is clear whether the slots are banks or channels (both write `g_sound_channels`).
- `script_op_sound_play` (game_2F5850) queues kind 0x08/0x09, which load a bank and play nothing
  seen on the EE: check the IOP side or the emulator before renaming it `script_op_sound_bank_load`.
- Board groups at 0x6C/0x70/0x74/0xE4 (`board_make_entries_from_nodes`): not named, the meaning of
  the "A", "S" and "O" node letters is not known.
- Next largest: `func_003C6F30`, `func_003133E0`, `func_0039A810`, `script_op_424660_37`,
  `script_op_4171B0_8`, `script_op_417480_5`, `func_003543B0`, `func_0034F8D0`.
Scripts: `build/bigname6/cases.py FILE` (bigname1's per-case call lister, paths set to this worktree).
