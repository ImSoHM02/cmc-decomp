# game64 chain hand-off (after game83; volume in game code)

Candidate list: copy `build/tools-shared/worker_tools/game83/cands.py` and `labels.py` (main
checkout) to your lane dir and point `labels.py` at your copy of `cands.py`; `py -3
build/LANE/labels.py` from the worktree root lists `labels words unit name jals`, fewest labels
first. The harness refuses heredocs, `for` loops and `sed -e '/x/{r file' -e 'd}'` in Bash: write
scripts with the Write tool. `build/game83/guard.py SRC NAME BODYFILE NOTE` puts a NonMatching
body around an `INCLUDE_ASM` line.

Done by game83 (build byte-identical):
- Exact, unguarded: `func_002B3760` (prototype braced after it), `func_0038B320`.
- Exact, still guarded: `func_0033AB80` (igRef user; a braced callback-prototype block after
  it moved 467 bytes from 0x2AF648 on: find why, then unguard).
- Exact, guarded for a ruling: `func_0038C140` (`(u8)` cast on a `u8 : 4` bitfield read).
- NonMatching bodies with rows: `func_002B0600` (4), `func_0033B8E0` (loop), `func_002B3540`,
  `func_002B3650` (1 instruction each), `func_002F4B70` (46). `func_002B2CB0` row updated.

What worked
- `(s16)((op[1] << 8) | op[0])` gives the game's `dsll32`/`dsra32 16`; it is not a compiler
  difference (`func_0038B320`). Bitfield reads give `dsll32 N`/`dsrl32 M` too.
- An `igRef<igObject>` field set to `NULL` gives the inline release (`func_002B3760`); a
  by-value `igRef<igObject>` parameter passed on by value gives the copy, addRef and release
  around the call (`func_0033AB80`, callee declared with a by-value parameter).
- A `UnkStageClip *clip = &D_004869B0->clips[i];` local fixes `addu` order.
- `flags |= 0x20;` in each branch when the game repeats it per branch.

Avoid
- `func_002B4E30`'s file prototype in game_2B2C00 with `u16 mode`: breaks `func_002B3E70`.
- Double masks of a `u16` local where the game keeps a dead copy after a `b` (difference 19-like).

Open, in order
1. `labels.py` list, skipping the rows above: `func_003A7380` (bitfield bit 1 of `D_0048FF6A`,
   `D_004FE910` used as an address while game_3A63C0 declares it a pointer), `func_002C4510`,
   `func_002A89A0`, `func_002C3C80`, `func_00303C40`, `func_0033CC70`, `func_003A4BC0`, ...
2. Rows: `func_002B0600` (argument order), `func_002B2CB0`, `func_002B0A10`, `func_0033DC70`,
   `func_002B12F0`, `func_003059B0`, `func_003B9F20`.
3. `func_0038C140`: unguard once the cast is ruled on.

Skip: game67's and game64's skips; units other lanes hold; the game81 compiler rows.
