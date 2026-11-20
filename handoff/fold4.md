fold4 (2026-11-20): the board fold, each commit byte-identical.
Done: include/game/board.h holds one `Board` (0x500, game_35A5E0's layout; ctor declared), `BoardGrid` (0x58:
w/h, cells, lightColor/lightDir, clearColor, fogColor/fogNear/fogFar, color), `BoardCell` (0x04-0x06
threatCount/threatActor/threatDamage from game_3BC880; 0x0E `BoardCellBits bits` with kind 2-3 and `blocked`
bit 6), `BoardTimer` (game_3AC190's fields), `AttrSetView`/`UnkCountList` (moved from 35A5E0). `BoardView` is gone.
Units folded: 2BB7A0, 2BFB00, 2C3500, 2CB350, 2D9980, 2E1850, 2E2C60, 2E7D50, 3239B0, 32B1C0, 35A5E0, 373860,
385700, 3AC190, 3BC880 (+ the board.h users renamed). Clash picks: 0x40 lightIndex (2C3500), 0x84 group84 typed
igRef<igObject> (35A5E0 is its only code user), 0xCC stageEntries (IntList; 2CB350's UnkIdList became IntList),
0xD8 entrySlot, 0xF4 f32 (2D2310's fade). 2E2C60 read grid w/h as s8: u8 stayed byte-identical.
How: build/fold4/foldu.py UNIT TYPES old=new... (drops views with their comment, adds the include; a pair's
first `=` splits it, so never put `=` inside the old text). Duplicate unit externs that clash with board.h
(const g_tile_* in 3BC880, flat u8 g_cell_bonus/g_side_bonus in 2E7D50) were dropped.
Open, in order:
- game_38B320's UnkCell38B/UnkSize38B/UnkBoard38B: left while read37 writes its opening comment next to them;
  fold after that merge (`blocked` is `bits.blocked`, `sizes`/`size` are grids/gridIndex).
- gate_known.txt:127 (game_2D2310 script_op_415750_15 equiv): same u16-mask finding, new fingerprint
  046f79e9f32a (its cell bit read is now `bits.bit0`); the orchestrator re-fingerprints.
- Board fields still unkXX: 0x34-0x3C, 0x44, 0x47-0x50, 0x88, 0xC8, 0xD4/0xD5, 0xF4, 0xF8-0xFD.
