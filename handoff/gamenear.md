# gamenear hand-off (gamenear1)

Open targets, in order (rows in docs/hard-functions.md carry each one's dump and next step):
1. game_337FF0 `func_003392E0`: colouring; try a spelling without the named `slot` (row).
2. game_33D360 `func_003406A0` / `func_00340950` (twins): v0/v1 and the setDst argument moves (row).
3. game_337FF0 `func_0033C090`: code-selection order of the first call's moves (row).
4. game_337FF0 `func_0033C2C0`, `func_0033AA10`; game_3A63C0 `func_003AAC60` (rows).
5. game_33D360 `func_0033DBE0`: the body is exact; it goes in bare with `func_0033DC70` (row).

What worked
- A block-local read of a field placed where the game loads it (`UnkCounter *counter =
  actor->counter;` between the setup vectors' stores) settled func_0033B6F0's store order.
- mwdump for a warm unit: build/gamenear1/mkover.py UNIT FUNC TAG OUT warm makes the
  `--src-override` file (warm_up.c first, the TAG block in place of the guarded body).

Avoid
- `u32` argument types at func_0033C090's calls (no change or worse).
- `*copy = *cell;` in func_003AAC60 (2.3 copies it with a halfword loop).

Scripts (build/gamenear1/): t.sh, getblk.py, bare.py (guarded region to bare body), mkover.py,
docs1.py/docs2.py (this lane's doc edits).

## pair1
- Done: game_37E970 func_00382270 bare, func_003823D0 kept exact with block-local `points`/`time`
  arguments for its case-0 call (a new body can reorder a neighbour's call arguments: dump `--sched`).
- Open, in order: func_0033DC70 (0.5f must be the lowest-numbered FP web, `--sim renum:v50:v34`;
  a named `half` is propagated), then func_0033DBE0 bare with it; func_003392E0 (slot web must sit
  above the offset; only one slot copy surviving might do it). Rows have the tries.
- Scripts: build/pair1/t.sh, getblk.py, mkover.py (R set to the pair1 worktree).
