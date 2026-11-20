# propose1 hand-off (open name proposals checked and written as rows)

Done: block `# propose1, 2026-11-21` in `config/renames.tsv`: anim2d_file_queue_alloc/_free,
PartCounts slotted/free/slottedTotal/freeTotal/markedCount, Board.highlightAlpha,
AISettings.actionBits, BattleSound.variant, Transform, Pose, BoardColor, UnitWave
(span/amplitude/phase), g_hit_grid (orchestrator: fold16 types it HitGrid), UnkActor.value. Each was checked against the code
(evidence cells). The merge applies them (stage.h/board.h rows after fold16).
`docs/game-structs.md`: AISettings 0x08, Board 0xF4, the wave block's fields.
Test-apply: 19 rows, 37 files, none refused; full build OK; `--check` lists none of these old
names (only open-work.md's quotes). Reverted so the merge applies them. read44's row is on
`UnkActorBase.unk158` (the field is in the base, not UnkActor). Comments in game_2D2310 and
game_385700 still say unkF4/unk1C/unk1A (fix at the merge, ruling tools4); PartCounts 0x1E/0x20
(owned, total from game_385700:1007) are left unnamed.
Not named:
- `D_0048FF78` is `g_battle_state + 0x198`, i.e. `g_battle_state.cards` itself (likewise
  `D_004900B8` = +0x2D8). Don't give it a global name: rewrite the uses in game_2E7D50 and
  game_37E970 as `g_battle_state.cards` when the relocations allow (ruling game1).

Open, in order: the rest of `docs/open-work.md`'s symbol and field proposals.
