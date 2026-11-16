# rpc2 hand-off

Exact (game_2FC0B0, bare): `func_002FF220`, `func_002FF680` (the `(void *)` RPC buffer casts).
Guarded: `func_002FEC40` (12, colour; `func_002FEB30` is `inline` now and stays exact),
`func_002FFBC0` (2 diff now), `func_002FF0F0` (casts in, 62 diff).

Open targets, in order:
1. `func_002FFBC0` (2): only the hoisted `lui %hi(D_0049BD90)` / `addiu %lo(D_0049BE90)` pair before
   the loop is in the other order (the final stage moves the last one into the `b` slot). Try a loop
   form whose wrap uses `D_0049BD90` before the end compare.
2. `func_002FF0F0` (62): the game masks the id twice (`andi v1,a0,0xff; andi s2,v1,0xff`); find a form
   that keeps the mask and a `u8` conversion apart (inline helper taking `u8 id`?). The rest follows.
3. `func_002FEC40` (12, colour): `--sim` says the inlined `volume` vreg must be numbered between the
   outer (v35) and inner (v36) offsets.
4. `func_003060A0` (8, colour): `--sim` says the ternary's flag temp must be created before the
   `units[node->key]` load.
5. `sceSdRemote` tie group and `func_00300310`: both pre-allocation scheduler picks (dumps in the rows);
   no C lever found. A compiler-model question for the orchestrator, not a C target.

Avoid: `u8`/`u32` id types in `func_002FF0F0` (tried); a `volume` local or `u32 i` in `func_002FEC40`;
`unit` assigned in the test or no `unit` local in `func_003060A0`; `0x8010U`.

Rows to read: `grep -n "rpc2" docs/hard-functions.md`; log: `## rpc2` in `docs/matching-log.md`.
Scripts: `build/rpc2/` (t.sh, getblk.py, guard.py, unguard.py, rows2-4.py); R set to the worktree.
Dumps: `python tools/mwdump.py src/game/UNIT.c FUNC`, then `tools/mwdump_read.py DUMP --sched` / `--sim`.
