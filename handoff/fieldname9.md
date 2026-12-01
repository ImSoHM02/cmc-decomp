# fieldname9 hand-off (placeholder fields: Anim2D, WindowMenu, CardData, ScriptState)
Rows: `config/renames.tsv` block `# fieldname9, 2026-12-02` (5 field rows, pending), test-applied, OK build,
`--check` clean, scores unchanged: Anim2D 0xD4 `onRefresh`; WindowMenu 0x00 `pageCount`, 0x04 `pageSize`,
0x07 `pageRows`; ActorBase 0x156 `listMark` (0 none, 1 to draw, 2 drawn). Handbook: the window menu page fact after the fold10 `WindowMenu` line (the redraw in
script_op_side_var_copy passes the page count as the page size).
tools/rename.py now reads function-pointer members (`void (*name)(...)`, DECLARATOR's `fp` branch) and renames
`x->name(...)` calls for them; test class `FunctionPointerField` in tools/rename_test.py.
Header only (ruling fieldname2, no rows): CardData `pad12[3]` became `elementBonusScale`, `cellBonusScale`,
`tileBonusScale` (actor_calc_base_stats copies bytes 0x12-0x14 to the actor's 0x15D-0x15F).
Commented, no role: ScriptState 0x70 (cleared by script_start/script_run, saved and restored per thread,
no reader in C or asm, D_0048FDB0 in the asm).
Next, in order: D_00421140's flag bits in actor_recalc_stats_mode (685 lines of asm; the entry is 8 bytes,
`ld` then the low byte compared with 1 and 2, 0x7D0 limits); BoardCell 0x0A/0x0D (the 0xA/0xD stores in
game_3BC880's asm are stack tables, not cells: no reader found yet); ucount.py's top left are commented
"no reader" fields (ActorInfo 0x00/0x0A, ActorSelection 0x08/0x09, BattlePlayer 0x0A) and BattlePlayer 0x2C
(an overlay of the next duelist record: retype, not rename).
Scripts (in `build/fieldname9/`): `check.sh`, `addrows.py ROWS`, `unapply.py` (fieldname8's list, unused),
`docedit.py FILE OLD NEW`, `ucount.py HEADER N`, `fix_rename.py` (one-off). Run `tools/m2c_context.py` first.
