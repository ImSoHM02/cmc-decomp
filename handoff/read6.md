# read6 hand-off (game_2CB350 names)

Rows: `config/renames.tsv` block `# read6, 2026-11-20` (46 rows). Handbook 3.1: the multi-step line and the game_2CB350 line.

Settled: `g_script_step` (0x48FDA1, `g_script_data.args[0]`) is the sub-opcode byte, renamed `g_script_subop`. func_002DE070 copies the first `D_00415CF0[op]` bytes of an instruction into `op`/`args`, sets pos past them and `step` (0x50) to 0; nothing stores into `args`. The step counter is `g_script_data.step` (`D_0048FD90`; proposed-names row 222 gives it `g_script_step` too; once the byte is renamed, the orchestrator can apply that row or keep it as the field `step` only).

Functions left unnamed in game_2CB350, in order:
- `script_op_415540_6` (asm, track slots along entry chains via func_002C4210), `script_op_415540_8` (func_00338610 mask on slots), `script_op_415540_28` (func_0035EA20 colour), `script_op_415540_41` (func_0036C770), `script_op_4155F0_9` (func_0032E630): name once their callees are named.
- `script_op_415540_9` (board byte 0x46), `script_op_415540_10`/`11` (call empty func_003654B0/C0).
- No-op handlers (return 1 or only skip operands): 415540_0, 13-15, 18, 21, 22, 24, 35, 36, 38; 4155F0_10, 11.
- `script_op_415540_3` is named from the m2c draft only; check it when someone writes its C.

Proposals for other files:
- Comments in game_2C3500.c:802 and game_2E7D50.c:124/801 say "current state (g_script_step)": should say sub-opcode.
- `D_00415CF0`: per-opcode instruction header length (func_002DE070) -> `g_script_op_sizes`.
- `func_00377A30` (game_373860): snaps a position to its cell's centre -> `cell_snap`.
- `func_0032D660` (game_32B1C0): shows or hides an actor (flag 2 and its entry) -> `actor_show`.
- Board view in game_2CB350: 0x8C word array of board entry indices (script_op_415540_3); 0x46 set by 415540_9.
- `UnkSceneAudio` and `UnkScriptState` fields 0x4E, 0x70, 0x71, 0x94 left as they were.
