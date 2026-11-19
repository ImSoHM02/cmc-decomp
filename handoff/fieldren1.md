# fieldren1 hand-off (2026-11-20)

`tools/rename.py` has kind `field` (`Type.oldField<TAB>newField<TAB>field`, `@unit` for one unit's view); `docs/building.md` "Renaming symbols" has the rules. Rows: block `# fieldren1, 2026-11-20` in `config/renames.tsv` (29 rows), test-applied with `--skip-units game_3BC880,game_2F8650,game_2F9AF0` and reverted.

Proposals left out:
- read1 `SaveEntry.unk0B[0..2]` play time: the array is 13 bytes; it needs a layout split first (a hand edit, not a rename).
- read3 `UnkStage.unk7618` (busy?), `UnkStageEntry` fields; read5 `hasBlock`/`self`/`UnkSlotSet` arenas; read10 0x13E/0x142/0x144/0x15A; read11 `UnkBattleSide.unk0A`: marked unsure or given without a name.
- read12 `AttackFlags.bit1`, `AttackSideState.unk0A` (the lane called its battle.h evidence thin); `UnkActorBase.unk138` full HP (read10 reads 0x13E as max HP: the two disagree).
- read8 `UnkBattleMgr.texts`/`texts2` roles (no names proposed; `texts` -> layouts would chain).
- read4 `UnkCamNode.unk2C0.index/value` (already named members), `UnkBoard373`/`UnkKeyItem` (game_373860, unsure), game_3BC880's board view (read13's unit).

Open targets, in order:
1. Rows to add once read13 (game_3BC880) is merged, held by `--skip-units` here: `UnkActorBase.unk136` -> `element` (read10), `Board.sizes` -> `grids`, `Board.size` -> `gridIndex` (read4). `UnkActorBase.unk140` -> `cost` (read10) is refused: `tmp.stats.unk140` (game_34A070:749) does not resolve, as nested anonymous structs never do; name the nested struct type or teach `Classes` the anonymous bodies.
2. Comments keep old field names (`record unk010`); a reading lane can reword them.
3. `rename.py --check`/`--apply` take minutes on this tree (the asm scan); profile with `build/fieldren1/prof.py WT [lines]` (field classification alone takes 6 s).
