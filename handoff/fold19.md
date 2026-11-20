fold19 (2026-11-20): g_battle_state_copies one type; BoardMarker's asm-only fields named; byte-identical.
Done: `BattleStateCopies` in battle.h (cur[2], saved[2] BattleState *; picks[2], lowestValue u16; 0x18 bytes,
`size:0x18`), replacing game_2E7D50's `BattleState *[2]`/`UnkBattleSave`/`D_00493358`, game_353BD0's
UnkSavedState353/`D_00493364`, game_37E970's local u8 * view, game_38C400's and game_3B1960's arrays.
50 reloc lines (`// fold19` block; build/fold19/relocgen.py). No objdiff score moved (cmprep: changed 0).
BoardMarker: 0x16 `CellPos from`, 0x1C `CellPos to`, 0x24 `igVec3f dir`, 0x5B `stepState`, 0x5C `markCell`.
Open, in order:
1. AnimHeap (game_2B2C00) vs BlockHeap (local to game_2B7750.c, no header): same layout (slots, last at
   0x1C; AnimHeap 0x30 = BlockHeap 0x2C + 4 pad), but AnimSlot.node is HeapBlock.data (u8 *): folding
   needs `(AnimNode *)slot->data` at 13 uses and BlockHeap moved into a header (needs a ruling first).
2. UnkActor2 vs StageEntry (game_337FF0; fold16's note), not started.
3. cardman.h's UnkCardRecord is a BattleState (0x14A unk14A, 0x14F vars.round): cardman.h would need
   battle.h; not started.
4. 37E970/38C400 guarded drafts still read parts as `((u8 *)cur[side])[0xF08 + off]`: the field spelling
   (`cur[side]->parts[...]`) was not tried (it may fold 0xF08 differently).
