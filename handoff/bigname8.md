# bigname8 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname8, 2026-11-21` (10 functions). Handbook: the `(bigname8)` lines.
Done: snd_cmd_song's cases 0/1 rechecked (the call to snd_cmd_voice_song is real; both comments reworded).
Commented without a name: `func_003569F0` (game_353BD0, lit menu rows): which screen's menu (flag 0x445 stage).
Left from bigname7's list, in order:
- `func_003D2CD0` (game_3BC880): existing comment is good; a name needs the cell format of `map` (asm).
- `script_op_424660_21`: not started.
Then the next largest in `namefill.py --report`, then bigname7's four left-open functions.
Open questions:
- stage.h `StageEntry.refA8` at 0xA8: `stage_entry_update` (func_003374A0) stores a float there (the
  previous pose copy at 0x7C-0xAC), so 0x74-0xAC looks like a second Pose-like block, not a ref.
- Anim2D 0xD4 is a callback `func_00375A80` calls; who sets it is not read.
- `D_0049D6BA`/`D_0049D6BB` (loaded song group and number): no data row written.
