# read22 hand-off (game_2D9980, naming)

Named in `config/renames.tsv` (block `# read22, 2026-11-20`): the run loop, jumps/calls, variable blocks, script threads (`event_window_*` -> `script_thread_*`, `g_event_windows` -> `g_script_threads`, types `ScriptThread(s)`), and eight 4157B0/4158D8 opcodes. Every function of the unit now has a comment.

Functions left unnamed, in order of how close they are:
- `script_op_4157B0_57`, `_31` (linked entry pairs; handbook 3.12 line "Linked-entry opcodes"), `_41` (copy or remove an actor), `_43`/`_45` (place a missing card's markers from the leader's cell), `_35` (mark actors that can pay), `_51` (six-step z-rotation of g_actor_set's actors).
- `_30`, `_33`, `_34`, `_40`, `_49`, `_56` fill registers 0-3 with card/actor values; the meaning of the register values needs their consumers.
- `_32`/`_53` (rows 20-29 move with func_002B4E30), `_36`, `_47` (fader), `_48`, `_50`, `func_002DB680`, `func_002DBD90`, `script_op_4158D8_1`/`_2` (func_0033B010, func_0033AFB0).

Field proposals for `include/game/scriptthreads.h` (not edited; header not in this lane):
- `UnkScriptThread.unk94` -> `signal` or similar: a word other threads set (`func_002DF200`) and wait on (`func_002DF250`); meaning open, keep `unk94` until a consumer shows it.
- `UnkScriptThread.flags` bit 0 ended (freed by `func_002DEE10`), bit 1 skipped by the pass (paused?).
- Its comments still say "window number"; they are thread numbers.

Other units: `script_op_event_window` (game_2F5850) dispatches the thread opcodes; propose `script_op_thread` once `script_thread_*` is applied. Handbook 3.1's "Event windows" line should be reworded the same way.
