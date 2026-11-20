# typename1 hand-off

Rows in `config/renames.tsv` (block `# typename1, 2026-11-21`), test-applied (full build OK) and reverted; the
merge applies them. Types: UnkActor, UnkActorBase, UnkActorInfo, UnkPlayer, UnkPlayerBits, UnkDuelist,
UnkBattleVars, UnkBattleCard, UnkBattleItem, UnkBattlePart, UnkTexture, UnkSprite, UnkOptions, UnkSettings,
UnkMenuState. Mangled symbols that move with them: `__ct__12UnkActorBaseFv`, `__ct__10UnkTextureFv`,
`__dt__10UnkTextureFv`. Fields: `UnkPlayer.unk18` -> `turnTimer`, `UnkPlayer.unk10` -> `character`; field rows
are classified against the code before the run, so they name the old type and apply in the same run.

Open, in order:
1. `UnkRanks` (D_005097C0): AI order list plus attack ranks; the name should cover both (read
   script_op_ai_add_order and ai_rank_attackers first).
2. `UnkActorBlock` (D_00503230): saved attacker and target, current and selected actor indices.
3. Placement types (`UnkPlacement`, `UnkPlacementEx`, `UnkPlaceVec`, `UnkFloat12`, `UnkWorldPos`) have mangled
   copy constructors that move with a rename.
4. Views (`UnkTempActor`, `UnkBattleAIParams`) and byte bags (`UnkBytes4`, `UnkBytes2`, `UnkWords15`, `UnkShorts4`, `UnkFloat2`, `UnkBits8`, `UnkIds8`,
   `UnkFloat8`): views and copy-shape helpers; leave them.
5. `BattleVars.unk158` is a battle id in game_2E7D50's comments and a save time stamp in game_3D3290's; settle
   which before naming it.
