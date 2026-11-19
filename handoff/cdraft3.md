# cdraft3 hand-off (2026-11-20)

Open targets, in order:
1. game_32E630 `func_00330E70` (124): Track's ref30/ref34 are attribute lists (count 0x8, items 0x10); per item `getMeta() == igColorAttr::_Meta` picks slot 0x78 else 0x7C with `&unk3C[i]` (16-byte colours), the second list also calls 0x84 with (1,1,1,1); clears flag 0x10. Needs list and attribute views (track.h types ref30/ref34 as `UnkObjRef`).
2. game_32E630 `func_003320F0` (128): AnimTrack start: `(track, index, s64 time, a3)`, entry `track->data[index]`, `func_001FF3B0` with 10 args, s64 fields 0x68-0x80, an inline speed rescale of `anim_track_last_state`'s 0x38/0x40.
3. `func_00337D00` guarded (25 diff, colour only), `func_00331780` (compiler: `__muldi3` call; write `func_00331990`/`func_003325D0` first), cdraft1/2 walls (`func_00331340`, `func_00331C80`, `clip_start`: `this` in a stack slot).
4. Other units: only `func_002F57F0` and `script_op_415F80_28` (both with rows) are under 150 instructions in game_2E7D50 .. game_35A5E0; the next are `func_00362940`, `func_00364420` (172), `script_op_416260_0` (180), `func_003651C0` (188).

What worked: the reference-array growth to a constant written out with constants (the shared `UnkRefArray_grow(refs, 4)` keeps the size in saved registers); a call's result in a local first when the game makes the call before loading the other argument; `setLight(state, attr)` for the game's load order of an igRef assignment.
Avoid: a new inline wrapping an igRef assignment (2.3 then calls `igRef::operator=` out of line).

Rows to read: hard-functions rows for `func_00331780`, `func_00337D00`, and game_32E630's "`func_0032EF00`, ..." row.
Scripts: `build/cdraft3/` (t.sh, ins.py, lsasm.py, unguard.py, putbody.py, getblk.py; R is this worktree).
