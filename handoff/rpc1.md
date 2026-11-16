# rpc1 hand-off

Exact (game_2FC0B0, bare): `func_002FDBD0` (220), `func_002FEAB0` (116), `func_002FF960` (120),
`func_002FFAC0` (120), `func_002FEB30` (268). Lever: `(void *)` casts on `sceSifCallRpc`'s `send`
and `recv` (ruling gamefree11); `func_002FDBD0` also wants `if (size > 1)` with the large arm first.
The RPC wait loop needs nothing: its `nop`s come out with the current compiler.

Open targets, in order:
1. game_2FC0B0 `func_002FF0F0`, `func_002FF220`, `func_002FF680` ("loops" row): their RPC calls still
   pass plain `&D_0049D6C0`; add the casts first, then see what is left (not in rpc1's list).
2. `func_00300310` (5 diff): 2.3 stores `D_0049BE94 = 0` before the status 0x81 whatever the order;
   needs a `--sched` dump of the block after the call.
3. The `sceSdRemote` first-call tie (`func_002FDCB0`, `func_002FCF60`, `func_00300B60`,
   `func_00302C70`): non-varargs and `u16 command` prototypes change nothing. Solve together.
4. `func_002FEC40`: 12 diff (colour) only with `inline` on `func_002FEB30` (needs a ruling; the
   game_36EB00 `func_00370A90` precedent); without it equiv_check warns. Prototype is `void` now.
5. Colour only: `func_002FFBC0` (14), `func_003060A0` (8); declsweep found nothing for either.

Avoid: changing the file-wide `sceSdRemote` prototype (no effect); `D_0049BF46`/`D_0049BE94` local
externs for `func_00300310` (no effect).

Rows to read: `grep -n "rpc1" docs/hard-functions.md`.
Scripts: build/rpc1/ (t.sh, getblk.py, guard.py, unguard.py: replace a guarded region with a bare
block, rows.py, logs.py); R set to the worktree.
