# read16 hand-off (game_38C400, game_39B9F0 naming)

Rows: the `# read16, 2026-11-20` block of `config/renames.tsv` (40 rows). read13's AI names: `func_00399DE0` -> `battle_effect_damage_list`, `func_0039A180` -> `battle_effect_heal_list`.

Left in game_38C400: func_0038C420 / func_0038C4C0 (D_00417640 holds per-opponent timer limits, handbook "A player record"; D_00419A40 unknown), func_0038C510 (D_004242F8 tenths by a clamped -8..8 step, exp award), the asm stat builders func_0038C590 / func_0038D4C0 / func_0038DF30 / func_0038FC80, the func_00393710 family (an id from card and HP percent; "sound id" is unproven), func_003916E0, func_00393A40, func_00396470 / func_00396770, func_00396940, func_0039A3E0, func_0039AEE0, func_0039B000.

Left in game_39B9F0: dispatchers func_0039BAB0 / func_003A55B0 (no common theme in their tables yet), the panel list UnkPanelList39 (func_003A4640..func_003A4EF0, used by game_3AC190's 424610 ops), the manager frame func_0039FAE0 / func_0039FE10 / func_0039DE40 / func_0039FF70, most script_op_424320_* and script_op_4243C0_*.

Field proposals for shared headers:
- actor.h UnkActorInfo: unk08 -> hp (actor_set_card, actor_clamp_stats, the effect lists); 0x16-0x1D the timed effect (0x18 kind, 0x1A amount, 0x1C counter); bits11 bit 2 -> dimmed.
- actor.h UnkActor: unk136 -> element (CardData.element; leader record 0x136 + 4 * element + tier), unk138 -> maxHp, unk168 -> power, unk15C -> exp counter (actor_add_exp).
- battle.h: UnkBattleItem -> BattleItem, UnkBattlePart -> BattlePart; D_0048FF78 -> g_battle_cards once its tie to g_battle_state.cards is checked.
