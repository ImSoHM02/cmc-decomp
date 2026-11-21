# typename7 hand-off (unit-local Unk types)

Done (each byte-identical; check.sh score lines in the commits):
- actor.h `TempActor : Actor { ActorInfo infoData; }` (0x268) for game_378090/game_38B320's implicit-constructor stack actors. The bare matched users (game_34A070's five, game_37E970, game_3AC190) do not match with it: the game keeps `&tmp.list` in its own saved register (explicit ctor calls), the implicit form addresses it from `this` (toolchain.md 5.13). Their copies are folded into actor.h's `UnkTempActor` view (state/stats union added).
- light.h `UnkSceneNode` gone: `EntryLightSet.nodes` is `igRef<igAttrSet>` (`_attributes`), parents and func_00337F00's ref are `igNode`; `lightset_set_light` 93.50 -> 93.97 (row updated).
- battle.h `BattleCardWord` (the 0x6 bit fields) as `BattleCard.word`; every `.level/.id/.flag4/.unk6_*` use goes through `.word.` (7 units); game_39B9F0's `UnkBattleCardBits`/`UnkCardWord` copies gone.

Open, in order:
1. BattleCardWord moved three guarded scores up (rows updated: linked_pair 98.84, set_attacker/target_card 79.49/85.95); nothing open there.
2. The guarded TempActor-shaped views (`script_op_item_list_toggle`, `script_op_shop_toggle_sell`, `battle_side_items_value`, `script_op_part_list_build`, `script_op_card_list_sort`'s `u8 buffer[0x268]`): try `TempActor` in each, keep it only if the score does not drop (the bare ones prove the explicit form, so a drop means the view is right).
3. light.h `UnkLitObject` (list at 0x1C): find its class.
4. typename6's open.py list from `UnkFloat12` down.
Scripts in build/typename7/: check.sh, open.py, addrows.py, retype.py, tempactor.py, tempview.py, scenenode.py, cardword.py, sizes.sh, fdiff.sh (one function's disassembly, expected vs full build).
