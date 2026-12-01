# fieldname3 hand-off (placeholder fields: actor stats)
Rows: `config/renames.tsv` block `# fieldname3, 2026-12-02` (15 field rows on ActorInfo, ActorBase and
CardData, one function row), test-applied, OK build, `--check` clean. Struct rows on `ActorBase` (not `Actor`):
the tool only finds fields in the struct that declares them.
Named: the two stat sets of an actor (card's own 0x13E/0x14A/0x14C from base 0x160-0x164, element variant
0x13C/0x146/0x148), the ones in use (0x142 attack, 0x144 defense), ActorInfo 0x0C/0x0E HP slots, CardData
0x04/0x06/0x08 hp/attack/defense; `script_op_jump_unless_counter_damage`. Handbook 7.1 and Open conflicts
hold the AI's reading of info 0x0E (never lowered by damage in any writer found).
Left with a comment: AttackSideState 0x04 (the attack value calc_at works out; no reader found), BattleVars
0x14A (a progress count saved to the save entry's 0x09; register-offset readers not searched).
Source comment to fix when the rows apply: the C comment above script_op_jump_unless_attack_hit says "missed".
Next, in order: ActorSelection 0x08/0x09 (script actor codes 0xF9/0xFA, look for base + 8
stores); Actor 0x13A/ActorInfo 0x0A (copied like the HP pair, no clamp), 0x135, 0x137, 0x15A-0x15F, 0x168
`power` vs D_0041AB90 0x04; then fieldname2's `ucount.py` over actor.h (grep each struct's own accesses).
