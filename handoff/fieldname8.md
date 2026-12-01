# fieldname8 hand-off (placeholder fields: BattlePlayer, Actor, BattleVars, AttackSideState)
Rows: `config/renames.tsv` block `# fieldname8, 2026-12-02` (10 field rows), test-applied together, OK build,
`--check` clean, scores unchanged. BattlePlayer 0x14 `elementPower`, 0x1D `elementPowerBase`, nibble 0x24 low
`elementLevel`; ActorBase 0x15D/0x15E/0x15F `elementBonusScale`/`cellBonusScale`/`tileBonusScale` (Actor rows
must name `ActorBase`); BattleVars 0x18B/0x18D/0x190 `sideCellX`/`sideCellZ`/`sideAngle`; AttackSideState 0x04
`effectiveAttack`. Handbook: the element power fact after the 0x0F line in game-engine.md.
Comments only: BoardCell 0x08 (board_mark_move_range stores the parent pattern step's index, byte 3 of the step;
no reader found). Source comments in game_37E970/game_3B1960 now name leaderGain/gainLevel/leaderHp.
Next, in order: BoardCell 0x0A/0x0D (only copies in C; look for asm readers through the cell pointer);
what each D_00421140 flag bit adds in actor_recalc_stats_mode (a0/v1/a2 sources, 0xA0($sp) slot index);
CardData pad12[3] could become three u8 fields (bytes 0x12-0x14 feed the three bonus scales; ruling fieldname2);
ScriptState.unk70 (saved and restored only); then `ucount.py` on battle.h/actor.h for the most-used left.
Scripts (in `build/fieldname8/`): `check.sh`, `addrows.py ROWS`, `unapply.py` (edit its list per batch; `fix7`
mode is a one-off), `docedit.py FILE OLD NEW`, `ucount.py HEADER N`. Run `tools/m2c_context.py` before fieldxref.
