# bigname22 hand-off (placeholders that waited on field meanings)
Rows: `config/renames.tsv` block `# bigname22, 2026-12-02` (13 functions). Handbook lines in 5.1, 5.3, 7.4 and 11.
`D_004FEAA8` is `g_board_actors` + 0x78 (Actor.flags, bit 0 present); worth a data row or a rewrite to `.flags`.
Still open, with what each needs:
- `script_op_4410D0_94`/`_103`/`_104`: AttackSideState `bit14_1` (rolled against `unk10`) and `unk12` are still unnamed.
- `script_op_4410D0_9`/`_10`/`_11`: info bit 1 of 0x11 blocks command menu entries 4/8, 0x20, 0x40, 0x80 and adds
  0x400 (message byte 0x61); reads like "has moved" with an undo entry, but needs the menu texts 0x13-0x17/0x61/0xA5/0xA6.
- `_25`/`_34` (attack flag bit 2), `_74` (g_attack 0x6A, only written), `_59` (vars.unk14A, the script file id - 1
  per the debug picker; a field name first).
- `script_op_4171B0_3`/`_5`/`_6`, `script_op_4162C0_0`/`_1`/`_2`, `script_op_4171B0_14`/`_15`: D_00505221/2 bits and
  g_script_options byte 1-2 fields still unnamed.
- `script_op_4157B0_39` (Track 0x9C), `func_00366360`/`func_0036A640` (TileDef bits 3/4), `script_op_415300_16`
  (CamNode `unk2C0`), `script_op_4155F0_57` (Actor flags 0x200, no reader found), `func_0039AEE0` (info `kind`
  used as a counter: the field name looks wrong).
- `func_0038C100`, `func_002BE190`: dispatchers whose tables hold one or no real handler; ask for a ruling (read45).
- `func_00357A50` (both sides' part picks as codes, then row 3's mark), `func_0034DF70`/`func_0034F110` (level + 2/3
  codes): need the message codes' meaning.
Scripts (`build/bigname22/`): `cmts.py NAME...`, `scan.py` (placeholders touching named fields), `small.py LO HI`
(placeholder bodies by size), `addrows2.py FILE`, `hb.py`.
