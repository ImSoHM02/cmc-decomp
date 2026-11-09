# game64 chain hand-off (after game80; volume in game code)

Candidate list: copy `build/tools-shared/worker_tools/game79/cands.py` to your lane dir and run
`py -3 build/LANE/cands.py 80` from the worktree root. `try.py put UNIT BLOCKS --guard` (venv
python) puts NON_MATCHING bodies without scoring. `unguard_loop.sh UNIT REPORT --only NAME`
takes one name per run (game80's `build/game80/unguard_all.sh` loops over a list).

Done by game80 (all unguarded, build byte-identical, unless noted):
- `func_0038B690`, `func_002F29D0`, `func_002F2450` (old row closed), `func_00309C80`,
  `func_0033DA90`, `func_0033EC40`, `func_003A7E20`.
- Exact but still guarded ("out of address order", matching-notes "Emission order", game55):
  `func_0033D660` (igObjectRef fields) and `func_002F06E0` (igRef temporary). Next step: put a
  file-scope declaration (a typedef, an extern variable or a braced `extern "C" { }`) between
  each and the next C function (`func_0033D7B0`, `func_002F07C0`), then unguard again.
- `func_002C3D80` guarded with a row: difference 4 only.

What worked
- `flag &= 0x7FFF;` as its own statement before the call: the `u16` local is not re-masked.
- `func_002B4E30(u32 value, s32, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time)`
  with `(u32)&field` for value and base: the game copies a0 to a2 and sets a1 last.
- `u8 slot = call();` then `D_004FEA30[slot].info` folds 0x130 into the address (`D_004FEB60`).
- `s32 next = bytes[i];` where the game uses the loaded byte unmasked.
- A temporary `igRef` returned by value (`extern "C" igRef<T> f(...)`) passed straight on:
  released at the end of the full expression, as the game does.
- Locals for each operand read (`s32 raw = op[0] | op[1] << 8; s32 arg = (s8)op[2];`) before
  the call give the game's load order.

Open, in order
1. Unguard `func_0033D660` and `func_002F06E0` (above).
2. `cands.py 80` from 52 words, label count low first: `func_002B6100`, `func_00305FD0`,
   `func_0033F4F0`, `func_003AA5F0`, `func_003AC0A0`, `func_003B2C20`, then the 56-word ones
   (`func_002C4600`, `func_003A94C0`, `func_003AAF40`, `func_002B3E70`).
3. Rows: `func_002B0A10`, `func_0033DC70`, `func_002B12F0`, `func_002AFEB0`, `func_003059B0`,
   `func_003B9F20`.

Skip: game67's and game64's skips; units other lanes hold.
