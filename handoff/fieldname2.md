# fieldname2 hand-off (placeholder fields in battle.h and actor.h)
Rows: `config/renames.tsv` block `# fieldname2, 2026-12-01` (6 field rows, test-applied, OK build, `--check` clean).
Named: AttackSideState 0x00 `targetHp` (0x02 `attackerHp` added in the header in place of a pad) and 0x0A
`counterDamage`; BattlePlayer 0x12/0x13 `leaderFileIndex`/`leaderFileGroup`; BattleVars 0x146 `boardNumber`;
BattlePart bit 12 `slotted`. Handbook 5.1 has the counter-damage fact; game-structs rows updated.
Left with a comment and no name: BattleVars 0x14C (a turn count to 9999), BattlePart flag13 (flag12 as copied
into the saved states), ActorInfo 0x0C/0x0E (capped at Actor 0x13C/0x13E; the AI treats 0x0E as the HP to beat,
while battle_attack_settle uses 0x08: settle that before naming either), AttackSideState 0x0C (a copy of 0x0A).
Function name to look at: `script_op_jump_unless_attack_hit` tests counterDamage, not the damage; it may
be "jump unless the counter lands".
Next, in order: AttackSideState 0x04 (attacker 0x142 * 100 plus element-pair bonuses, rounded up; no reader
found yet), BattleVars 0x14A (debug script picker stores file - 1, an opcode counts it up, saved to the
save entry's 0x09); ActorSelection 0x08/0x09 (script actor codes 0xF9/0xFA; no writer found by symbol,
look for base + 8 stores); then `python build/fieldname2/ucount.py include/game/actor.h 30` (counts mix
structs that share a field name: grep each struct's own accesses).
