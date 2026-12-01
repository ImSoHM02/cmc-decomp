# fieldname1 hand-off (placeholder fields in battle.h and the script structs)
Rows: `config/renames.tsv` block `# fieldname1, 2026-12-01` (11 field rows, test-applied, OK build, `--check` clean).
Handbook: 3.1 (restart byte, thread copies) and 5.1 (card value, raw damage, bit 0x14.1, items and parts).
Named: ScriptState/ScriptThread/ScriptThreadSave 0x71 `restartRequested`, CardData 0x0C `value`, BattleItem
`selected` and `exp`, BattlePart `exp` and `level`, AttackSideState 0x08 `rawDamage`, BattleVars 0x149
`stageEntry` and 0x14E `bonusTile`.
Left with a comment and no name:
- AttackSideState 0x10, 0x12, bit 0x14.1: only rolled, stored or tested by script opcodes; need the scripts.
- BattlePlayer 0x12/0x13: leader file id 0x400 + 8 * unk13 + unk12; three cursor rows (unk13, element, unk12).
  Candidate names `leaderSet`/`leaderVariant` if a later lane agrees; what the rows show needs the game data.
Next, in order: AttackSideState 0x00/0x02 (calc_at stores both sides' HP, settle overwrites 0x00 with the
target's), 0x0A (calc_at stores it at 0x0A and 0x0C; zeroed on knock-out); BattleVars 0x14A/0x14C/0x146;
BattlePart flag12/flag13; then actor.h (`python build/fieldname1/ucount.py include/game/actor.h 30` lists
the most used `unk` fields; counts mix structs that share a field name).
