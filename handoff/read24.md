# read24 hand-off (game_2F5850 and include/game/scriptthreads.h)

Rows: `config/renames.tsv` block `# read24, 2026-11-20` (31 function rows). Handbook 3.1, the
"Script threads" bullet (was "Event windows").

Functions left unnamed in game_2F5850, in order of how close they are:
- `script_op_416040_10`: ends the other thread with thread op[0]'s owner when no other thread
  runs the same code; commented, no name chosen.
- `script_op_416070_31`: `script_op_song_start` without the already-playing test, shorter fade.
- `script_op_416070_23`/`_24`: wait until the song (D_0049BF46, D_0049BF34->unk0E) is in a
  0xFF-terminated list; the two song records need naming in game_2FC0B0 first.
- `script_op_416070_11` (voice with skip/pad tests), `_2`, `_3`, `_5`, `_7`-`_9`, `_12`-`_17`,
  `_19`, `_20`, `_25`-`_30`: callees in game_2FC0B0/game_300F70 are still `func_`.
- `func_002F6D40` (steps 0-6, sets g_script_data.unk71 at step 5), `func_002F8440`
  (jtbl_004160F0, 4 entries).

Field proposals for other headers:
- `game/script.h` `ScriptState.unk94`: the same word as `ScriptThread.value` (0x94), named
  `value` here; rename it to match when script.h's lane takes it.
- `game_2D9980.c` line 25 still says "one per script window": should say "one per thread slot".

Open: what a thread does with its own value word (no access through g_script_data found);
owner 0x1F of slots 0x5D/0x5E; bit 0 of D_00503068.
