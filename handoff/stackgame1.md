# stackgame1 hand-off

Open targets, in order (rows in `docs/hard-functions.md`):
1. `func_002BCF00` (game_2BB7A0): exact bare in the full build; waits on a ruling for the key
   written as `key.bits` and passed as `key.all` (one union, two word members). If accepted:
   `build/stackgame1/unguard.py game_2BB7A0 func_002BCF00`, then move the row to done.
2. `func_00393A40` (game_38C400, 52 diff) and `func_002D89C0` (game_2D2310, 207): both use the
   `UnkTempActor` view now. Left in both, and in `func_00386D40`: the game keeps the item's flag
   byte (its address or the loaded value) in a register for the bit-field tests and stores.
   Needs a type change in `include/` (`UnkBattleItem`, `UnkShopEntry`): a nested flag-byte
   struct or a `u8` view of the byte.
3. `func_0031C6E0`: `(bool)a ? true : (bool)b` fixes the frame (77); the game keeps the first
   operand's `sltu` value as the result, and calls `__ct__11igMatrix44fFv` out of line.
4. `func_00303F90`: the two vector copies are after `n` and `side` in the list (temporaries or
   inline locals) and memory-homed; by-value inline parameters are propagated away.
5. `func_00385730` (4, sched), `func_00395040` (saved `s0`, colour): not slot questions.

Skip: `func_003D5F30` (not written), `func_0031BCC0` (compiler 3), `func_003B02E0` (split).
Scripts: `build/stackgame1/t.sh UNIT TAG`, `getblk.py`, `putbody.py`, `unguard.py`, `mvrow.py`,
`edrow.py` (R = this worktree). Blocks tried: `sg_*.txt` there.
