# propose1 hand-off (open name proposals checked and written as rows)

Done: block `# propose1, 2026-11-21` in `config/renames.tsv`: anim2d_file_queue_alloc/_free,
PartCounts slotted/free/slottedTotal/freeTotal/markedCount, Board.highlightAlpha,
AISettings.actionBits, BattleSound.variant, Transform, Pose, BoardColor, UnitWave
(span/amplitude/phase), g_script_hit_area, UnkActor.value. Each was checked against the code
(evidence cells). The merge applies them (stage.h/board.h rows after fold16).
`docs/game-structs.md`: AISettings 0x08, Board 0xF4, the wave block's fields.

Not named:
- `D_0048FF78` is `g_battle_state + 0x198`, i.e. `g_battle_state.cards` itself (likewise
  `D_004900B8` = +0x2D8). Don't give it a global name: rewrite the uses in game_2E7D50 and
  game_37E970 as `g_battle_state.cards` when the relocations allow (ruling game1).

Open, in order: the rest of `docs/open-work.md`'s symbol and field proposals.
