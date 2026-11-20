# read27 hand-off (game_2B7750 names)

Rows: `config/renames.tsv` block `# read27, 2026-11-20` (51 functions, 4 globals, 4 unit-scoped types).
Handbook: `docs/game-engine.md`, the `(read27, game_2B7750)` line after the game17 line on the unit.

Left unnamed, in order:
- `script_op_4151F0_12`/`_13`: set the script position to 3 and 7 outright (asm confirms `sw` of a constant); purpose unknown.
- `script_op_415180_18`/`_19`, `script_op_4151F0_5`/`_6`/`_15`, `script_op_415180_25`: empty handlers (skip operands, return 1 or 0x80); commented, not named.
- `UnkBankEntry` fields `unk9C`/`unkA0` (cleared beside the script pointer at 0xA4) and `UnkBank.unkA`: roles unknown.
- The asm-only bodies (`heap_alloc`, `func_002B78D0`, `func_002B7ED0`, `func_002B8150`, `func_002B8280`, `script_op_415180_3`/`_22`/`_23`, `script_op_4151F0_0`, `func_002BACC0`, `script_op_415250_0`) were named from m2c drafts; a lane that writes their C should recheck the comments.

Proposals outside the unit:
- `D_005032D0` -> `g_image2d_bank` (data; game_337FF0 owns it: image2d_bank_create, Image2DBank). proposed-names.md's provisional `g_bank` is superseded.
- `D_004FDBD0` text table helpers: `func_003048C0(index, text)` likely sets a text entry (script_op_415180_16); read28 (game_300F70) should confirm.
- `include/game/layer2d.h`: `Layer2DUnit.type` (0xD8) holds the index of what the unit is attached to (battle object or stage entry, by flag bits 4-6 = 2 or 4); a name like `attachIndex` once bits 4-6 are understood.
