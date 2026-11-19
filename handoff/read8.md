# read8 hand-off (naming game_341B00)

Rows: `config/renames.tsv` block `# read8, 2026-11-20` (24 rows). Handbook: 3.10, the three `(read8)` lines.

Functions left unnamed, in order of how much is known:
- `func_00341DC0` (text 1 or 2 of group 1), `func_00342740`/`func_003427A0` (cursor index + 0x30 / + 0x28), `func_00342AD0`, `func_00342BC0`, `func_00342C10`, `func_00343050`: commented, roles of their codes unknown.
- `func_00342C40`, `func_00342ED0` (guarded): six or ten bytes from the side's `base` index, look like tab or row markers.
- `func_00343C40`-`func_00345390` (D_00417200 entries 1-19): commented; a name needs the screen each opcode drives (script data that uses subop N of `func_0037B090`).
- asm only, not studied: `func_00343490`, `func_00343610`, `func_00344590`, `func_00344CB0`, `func_00345060`, `func_00345820` (6.6 KB), `func_003471F0`, `func_00347920`, `func_00347F70`, `func_00349500`.
- `func_003453C0`/`func_003455E0` (helpers of `func_00345820`), `func_00349090`, `func_00349300`: commented by earlier lanes.

Proposals for other headers (not applied):
- `include/game/battle.h` UnkBattleMgr: `texts` at 0x3888 is each slot's field/layout buffer; the member at 0x3988 (per slot, created or cleared by `func_0037B090`) is its text buffer.
- `func_0037B090` (game_378090): `script_op_battle_screen` candidate (calls `g_battle_screen_ops[g_script_subop]`); check which script table holds it first.
- `D_004FE920`/`D_004FE922` (game_2C3500 and others): the cursor cell's x and y (`g_cursor_cell_x/_y` candidates).
- Parameters: `func_00349960`/`func_00349C20` take `(MsgBuf *pkt, s32 arg1, u8 *ops)`; `arg1` is the text `MsgBuf *` (func_0037B090's a1), a type change for the matching lane.
