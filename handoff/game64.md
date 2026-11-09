# game64 hand-off (volume in game code)

Candidate list: `build/tools-shared/worker_tools/game63/cands.py [MAXLEN]` (copy it to your lane
dir; run with `py -3` from the worktree root). After game64: 76 under 40 instructions before the
three guarded bodies below left the list (about 73 now).

Done (exact and unguarded; final gates 4/4, 0 WARN/HIT, 7939 -> 7942):
`func_003B0DD0` (game_3AC190: a 0x50-byte context struct on the stack, its word 0xC the
argument; the `(void)` stubs of func_003B0460/func_003B0DD0 removed from the prototype list),
`func_002B6520` (game_2B2C00: `UnkTrackNode` gained `f32 unk18` at 0x18), `func_002F52A0`
(game_2E7D50: `u8 *op = &code[pos]` local, then `code[pos + 1]` re-read for the second store).

What worked / what to avoid
- `extern "C"` on new definitions and in-block prototypes (C++ linkage shows "not found (base)").
- Frame too small: the stack local is bigger than the fields used; pad the struct to the frame.
- Do NOT put `inline` on a matched helper to get it inlined: the out-of-line copy vanishes and
  another unit fails to link (game64 tried it on `func_002B6340`). Several candidates are the
  `-inline auto` pattern (helper defined just above, inlined and also kept): func_002B6360,
  func_00306350, func_003063C0. They wait for the inline tool fix.

Open, in order
1. `func_002AABC0`/`func_002AAC30` (28, twins): a callback `(ctx, obj, bit)`; `obj->vfunc78()`
   returns a `u16` index into an array of `UnkTimedObj` (0x158 stride) at D_00486550, then
   `unk110 |= 1 << bit` / `&= ~(1 << bit)` if bit < 16. Needs a class with a vfunc at 0x78
   (which class `obj` is: see the caller func_002A76D0's table).
2. `func_00340270`, `func_00377570`, `func_003A72A0`, `func_003AB200`, `func_002B2C00`,
   `func_002B7580`, `func_002C7360`, `func_003061A0` (28 each, not looked at).
3. `func_0033C3D0`: inlined deleting destructor; needs a ruling or the real class (game63 row).
Skipped (rows written): func_002B6360 (body in its row; a call for the inlined copy WARNs), func_00304970/func_003049C0 (difference 3), func_002C36D0 (template
copy colouring, as func_002F57F0), func_002B5EE0/func_002B4A40/func_002B1F70 (difference 3/4
loops, no rows), func_00305AD0 (difference 11).
Rows to read: game64's rows at the end of the main table in docs/hard-functions.md.
