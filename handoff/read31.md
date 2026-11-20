# read31 hand-off (game_2E2C60 naming)

Rows: block `# read31, 2026-11-20` at the end of `config/renames.tsv` (29 functions, 2 data, 1 type).
Every function of the unit now has a comment; handbook bullet `(read31)` after the game19 AI-settings line.

Left unnamed (role not clear enough):
- `script_op_415E10_9` (2416 bytes asm: layer2d units, messages, pad) and `script_op_415E10_10` (1440 bytes asm: stage entries, camera, sounds); read their m2c drafts next.
- `script_op_415E10_14` (needs `func_0032DE20`), `script_op_415E80_4` (AI byte 2), `script_op_415E80_7` (shifts AI byte 8), `func_002E4CA0` (battle vars 0x186/0x187).
- The empty or operand-skipping stubs (4410D0_114-116, 120-126; 415E10_1-5, 13, 15-18, 20, 24; 415E80_19).
- Data: `D_00509844`-`D_0050984A` (four AI percentages, 100 by default, 0-200 in script_op_415E80_9), `D_005098F0`-`D_005098F2` (AI's chosen target and cell), `D_0048FDD0` (tuning-screen row).

Field proposals for shared headers (not applied):
- `include/game/ai.h` `AISettings.counts` (0x08) -> `actionBits`: script_op_415E80_0 ORs 1-4 into it, script_op_415E80_7 shifts it by 4. `byte9` -> `listCounts`.
- `include/game/battle.h` `UnkBattleSound.alt` -> `variant` (0 or 1 from the two setters).
- Functions of other units: `func_00326970` -> `battle_attack_reset` (clears both side states and attack flags), `func_00326A50` -> `battle_attack_face_actors` (game_3239B0).
