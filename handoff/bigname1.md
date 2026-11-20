# bigname1 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname1, 2026-11-20` (10 functions, each with a phase comment
above its INCLUDE_ASM); handbook lines `(bigname1)` in 5.1, 5.3 and 7.4.
Left, in order:
- `func_003C8560` (game_3BC880, 8.4 KB, last AI decision stage): returns 0x1000/0x2000/0x3000 +
  actor from the 16-byte score records at ai 0xDC0, else rebuilds moves (ai_select_actors with mask
  0xD, ai_build_moves), saves/restores the 0x1000-byte list at ai 0x1FC0 and walks reach maps
  (func_003D2CD0 mode 0xC); returns 0x8000 + move index. Needs the record fields at 0xDC0-0xDCC
  named first (handbook 5.2, read43).
- `func_00347F70` (game_341B00, screen op 21): same card sources as `battle_screen_card_stats`;
  read the panel it writes (tables D_00424280, D_004215D0/D_004215F0, D_0041AB90, the effect
  record) and `func_003471F0` before naming both.
- Proposals for a data lane: D_0041AB90 is the 14-byte card effect table (`actor_can_use_effect`
  comment), D_004240C0/D_00423E20 the combination tables (`battle_find_card_combos`), D_004FE940/
  D_004FE944/D_004FE948 the cursor position x/y/z, D_004FE914 the cursor entry.
Scripts: `build/bigname1/cases.py DRAFT [lo hi]` lists the calls per switch case of an m2c draft
with current names.
