fold17 (2026-11-20): g_battle_state sized 0x2868; its split labels fold into fields unit by unit.
Done: `size:0x2868` on g_battle_state; every %hi/%lo to a D_ label inside it that no C names is a reloc
line against g_battle_state + addend (blocks `// fold17` in config/reloc_addrs.txt, 1587 lines). Labels the
C still names have plain symbol lines right after g_battle_state's (27 plus D_00490CE8, incl. fold16's D_00492459-F,
which the merge with fold16 makes dead: drop those 7 lines). Converted: game_38C400, game_39B9F0,
game_3B1960, game_2CB350 (cards[].exp/.unk4/.unk8), game_2E7D50 (memsets, unk14A, unk158, unk16E[]),
game_37E970 (memcpys, players[0/1].unk08/0A/0C).
Loop per batch: edit C -> full build OK -> the labels named outside comments > build/fold17/keep.txt (comment mentions kept 13 alive once) ->
`build/fold17/relocgen.py WT > new_lines.txt` -> `apply.py WT --drop` -> configure --split -> build.
Avoid: `&g_battle_state.cards[i].flags` (offset-0 field, address kept in a register) compiles as
gbs + i*10 then +0x198; the target folds 0x198 into the lui/addiu (battle_card_remove/add keep
D_0048FF78 for that). Non-zero fields (cards[i].exp, .unk4) fold like the target.
Players: D_004906A8 is players[0] at 0x8C8 (points +0, bound +2, gain +4: game_37E970 clamps
points+gain to +2), so read48's points/pointsBound/pointsGain fit; +4 is read as s16 there
(UnkPlayerGain), UnkPlayer.unk04 is u16: settle the type before folding D_004906AC.
Open, in order: D_004906A8/AA/AC (game_37E970, game_341B00), D_00490680 (unk8A0), D_004906B9 (three
units), the AI labels D_0049072B-D_00490755 (game_2E2C60, AISettings offsets), D_0048FF26/28/29/2E,
D_0048FE7E, D_0048FF6A, D_00490CE8/D_004900B8 in game_385700, then g_battle_state_copies.
Score moves: script_op_actor_add 94.91 -> 94.82 (same lui/addiu g_battle_state+0x1A0 both sides: unexplained, check
objdiff's reloc compare); script_op_set_attacker_card/_target_card 55/57 -> 79/86, equiv WARN = same address via cards[11] base.
