# read35 hand-off (game_385700 naming)

Rows: `config/renames.tsv` block `# read35, 2026-11-20` (51 functions, 6 globals, 2 types). Every function has a comment.

Functions left without a name, in order:
1. asm `script_op_4594B0_38`, `_39`, `_40`, `_51`, `_61`, `_63`, `_66`: read the m2c drafts; comments say only what namepack shows (38-40 and 63 work the shop card list D_004934B0 and g_money; 66 prints "%d,%d,%d,%d" and moves actors).
2. `script_op_4594B0_62` (flags 0x3A0-0x3BF copied to 0x3E0-0x3FF, sets 0x385/0x386 for new ones): needs what those flags mean.
3. `script_op_4594B0_72` (slot record bit 14), `_76` (func_0037C660), `_78` (empty), `_79` (skips one byte).

Field proposals for include/game/shop.h (shared, not edited here):
- UnkShopStats (row: PartCounts): unk00 slottedByElement, unk08 freeByElement, unk18 slottedCount, unk1A freeCount, unk1C markedCount, unk1E ownedCards, unk20 totalCards.
- UnkShopFlags.bit1 forSale; UnkMenuState.unk00 setCursor, unk01 setCount, unk10 lastIndex; values[0] element filter, values[1] slot row, values[2] slot column.
- include/game/battle.h player record: unk0F looks like the side's card capacity (script_op_4594B0_56/_57), unk10 the player kind.
