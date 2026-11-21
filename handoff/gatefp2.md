# gatefp2: data symbols by address through a base register; retired rename rows

`tools/mipsfn.py` records, for each access whose base register holds a known data address
(a `%hi`/`%lo` pair, `lui`/`addiu`, a copy, or that plus an `addiu` constant), the address
reached (`Facts.refacc`), and the materialised addresses used that way (`Facts.basesyms`).
`equiv_check` drops such base symbols and counts the reached addresses; when both sides then
reach the same set, the data-symbol difference is the NOTE `the same data addresses spelled
through a base register`, else the WARN text is as before (no other entry's fingerprint moves).
Settled and removed from `config/gate_known.txt`: board_add_terrain_bonus, hit_area_load_actor,
script_op_set_attacker_card, script_op_set_target_card, script_op_jump_unless_attack_hit,
script_op_attack_set_result_flags (KNOWN 135 -> 129). Two selftest cases.

`tools/rename.py`: a last column `retired: why` retires a row; `--apply`/`--check` skip it
quietly, `--list` prints the reason, an unmarked union-merge copy retires with it.
D_004FE966 and D_004FE96A are marked.

Open: an indexed walk on a known base (`g_snd[?]+0x32a` against `g_snd_voice_songs[?]+0xe`,
snd_volume_ramps_update) and a base lost in a phi (board_effect_range_update) still compare by
name; folding the walk's offset into its base would move other entries' fingerprints.
