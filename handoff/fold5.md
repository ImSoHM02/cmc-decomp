fold5 (2026-11-20): leftover per-unit views folded into the shared headers, each commit byte-identical.
Done: game_38B320's UnkCell38B/UnkSize38B/UnkBoard38B are board.h's BoardCell/BoardGrid/Board.
New include/game/filequeue.h holds FileReq and FileQueue (game_3B8680's names, `pool` 0x28, `f32 delay`
0x2C); game_3B1960's UnkLoader is FileQueue (its `delay = 0` still compiles to `sw zero`).
Cell byte 0x0E settled from the asm: bits 0 and 1 two marks (separate RMW in func_003646D0), bits 2-3
`kind` (func_0032D150: dsll32 28/dsrl32 30), bits 4-5 one 2-bit `scriptBits` (script_op_4243C0_10's one
and -0x31/or; script_op_4243C0_11 tests & 1 and & 2), bit 6 `blocked`. The fold4 merge's
func_0032D150 draft read bits 0-1 (wrong); it now returns `bits.kind` (still 5 diffs: epilogue, row 238).
board.h has `Board::cellUnder(const UnkWorldPos &)` -> func_00328E70 (prototype in board.h now);
func_00328AE0's draft uses it: frame 0xE0 again (row 1074). The six PENDING gate_known entries are gone
(equiv OK/NOTE sll-48, behav OK on all three drafts).
Open, in order:
- game_300F70's BattleMgr/BattleObj/UnkObj306310 views: now commented as views of battle.h's types (fold3's handoff plan:
  one `UnkBattleSide *sides[64]`, the 25 cursor/side160/cursor2/side184 uses as sides[n]).
- bit0/bit1 could get names (the AI's search marks, handbook 7.3 read13 line) once their readers in
  2D2310/35A5E0/3BC880 are read; renaming changes 2D2310's gate_known fingerprint.
- file_queue_update is `void (FileQueue *)` (asm: reads a0+0x14, no return); 3B8680's prototype fixed.
