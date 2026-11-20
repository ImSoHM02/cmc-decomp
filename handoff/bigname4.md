# bigname4 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname4, 2026-11-20` (10 functions); handbook lines `(bigname4)`
in 7.1, 7.4, 8 and 9.5. Commented, not named (open part in the comment):
- `func_00347920` (game_341B00): twin of `battle_screen_put_card_effect_text` without the usable
  check and without the 0x200 on the text number; name it once the two text banks are known.
- `func_0037C660` (game_378090): the setup ready check; needs what actor 0x158 holds.
Proposed for the orchestrator: the SDK name `atan2` (0x297ED0) jumps to `__ieee754_atan2`, whose
body is fdlibm's fmod; the header method `igParticleArray::vfunc68` becomes `update` with the rows.
Left, in order (`awk` over `build/namefill/placeholders.txt`, largest first):
- `func_003C8560`, `func_003C45C0` (game_3BC880): see bigname2's hand-off.
- `script_op_4157B0_11` (game_2D2310, 2232), `func_00363BD0` (game_35A5E0, 2128; read46's
  second effect mark), `script_op_4594B0_38`/`_66` (game_385700), `func_00361BA0` (game_35A5E0),
  `func_003654D0` (game_3654B0, the quads at ref5C).
- `func_003AFC80` (game_3AC190): the segment-triangle test `ray_probe_test_geometry` uses.
Scripts: `build/bigname4/vt.py WT ADDR [n]` prints a vtable's slots with symbol names;
`build/bigname4/hb*.py WT` insert handbook lines after an anchor line.
