# read12 hand-off (game_2DF9B0, game_2E1850 names)

Rows: `# read12, 2026-11-20` block in `config/renames.tsv` (38 functions, 2 data, 3 types).
Every named and unnamed non-trivial handler has a comment above it; both units open with a unit comment.

Functions left unnamed (meaning of what they touch unknown):
- game_2DF9B0: script_op_415DF0_0/_1 (func_002AB2D0/func_002AB2E0 on g_pads unknown), script_op_415E00_1
  (returns 0x81 while time is left, so not a plain wait; check the asm/behaviour first),
  script_op_4410D0_8 (ends an actor's action? func_003916E0/func_00396850 unnamed), _9/_10/_11
  (bit 1 of card byte 0x11), _15 (func_0032A620), _20 (D_004FEAA8 records), _24/_25/_27/_34/_35
  (attack flag bits 1, 2 and mode without a known meaning), _31, _32 (func_002DE550), _42, the
  stubs returning 1.
- game_2E1850: _57, _59 (vars.unk14A), _74 (g_attack + 0x6A), _85 (adds card values D_00417800
  +0x0C to the player's 0x8C8 counter; looks like a points gain, needs the game shown),
  _86 (actor 0x152), _94, _102, _103, _104, the stubs.

Field proposals (not applied; evidence too thin for battle.h, 36 units include it):
- UnkAttackFlags.bit1: "the target side acts" (selects targetState in _32, _103, _104).
- UnkSlotState.unk0A: a second damage figure (_64 subtracts it instead of `damage`).
- UnkSlotState.bit14_0: set by battle_script_attack on attackerState; tested by _32/_42 (a hit?).
- UnkActorInfo.unk08 (actor.h): current HP; UnkActor.unk138: full HP; UnkActor.unk1C4: attack index.

Open question: g_attack_flags (D_004FE148) is the same byte as D_004FE0E0.flags; once
D_004FE0E0 is g_attack, the separate symbol could go.
