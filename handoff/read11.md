# read11 hand-off: game_2E7D50 naming

Rows: `config/renames.tsv` block `# read11, 2026-11-20` (41 functions, `D_00492460`, `UnkScriptSave`).

Functions left unnamed, in order of value:
- Dispatchers `func_002E7D50`, `func_002E8AE0`, `func_002E91D0`, `func_002F15C0`, `func_002F2AA0`, `func_002F57F0` (asm): name them after their tables once each table's theme is settled (415F80 is mostly memory card, not all).
- `script_op_415F10_13`/`_14`: editors of two value tables (tile values, `D_0041BE60[row][col]`, row from `func_0036A5B0`); what the values mean is open.
- `script_op_415F10_15`/`_16`: by-value actor copies around a message display, "apparently" stat changes (types14).
- `script_op_415F80_13`: like `_14` but with a third branch for record byte 0xFE (meaning unknown).
- `script_op_415F80_21`, `_28` (asm), `_30`: call `func_002DE550`, which needs a name first.
- `script_op_415F80_29`: sets the side at 0x160 to `D_0050A260 % 3` or 4; role open.
- Big asm handlers `func_002E7DF0` (sound queue), `script_op_415F00_1`, `script_op_415F10_0`, `_5`, `_7`..`_12`, `_20`, `_22`: not read.
- Trivial stubs returning 1 or 0x80 (`script_op_415ED0_*`, `func_002E91B0`, `func_002E91C0`, `script_op_415F10_1..4`, `_17`, `_19`, `func_002F1610`, `script_op_415F70_*`, `script_op_415F80_9`): keep table names.

Field proposals in other headers: `UnkBattleSide.base` is the list cursor (game99), `unk0A` is set with it by `script_op_415F80_23` (a second cursor?); `g_card_manager.unk010` is the card record index (file = unk010 / 3).
