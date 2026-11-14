# gametwin6 hand-off

Exact (bare): func_002B2C00, func_002B61D0 (game_2B2C00), func_002FA870 (game_2F9AF0),
func_002F7A70, func_002F7E50 (game_2F5850).

What worked
- Operand locals in the game's load order: `u8 side = op[0];` and `u16 x`, `u16 y` locals
  before the colour stores (func_002FA870); `u16 id` / `u32 sound` / `u16 e` / `u8 d` locals
  with direct `D_0048FD40.code[D_0048FD40.pos + n]` indexing (func_002F7A70: the direct form
  loads `pos` first, an `op` local loads `code` first; `pos + code` spelling changes nothing).
- `s32 x = (u16)(...)` locals where the game masks once at the definition and again only at a
  `u16` parameter (func_002B61D0); `u8` locals re-masked at each use and a ternary
  `fade == 0 ? 0xFFFF : fade` that keeps the game's `bnez`+`nop` (func_002F7E50; the if-form
  gave `bnezl` with the join head copied into the slot).
- func_002B4E30 returns `void *` (game_2AFC10 already said so); game_2B2C00's three
  declarations now say so, and func_002B61D0 returns it as `(s32)`.

Open, in order
1. game_3B8680 func_003BA450/4C0/530/5A0: 2 diffs each, `dsra32` delay slot (row updated).
   Next: `--sched` dump / fillprobe.
2. func_002F8760 (game_2F8650): not retried; try the operand-local lever above with the
   game's order (y, c, x, d, then op[0]).
3. func_0039BA60: slot choice, row updated (fillprobe next).
4. func_003B02E0 (game_3AC190): unoptimised code, new row; a split/flags question.
5. Skipped as already dumped colouring or scheduler rows: func_002C2990, func_002E09D0,
   func_0038B070, func_003D7E60 (`li a1` before `li a0`), func_0030A050, func_002FC300
   (difference 20), func_00377570 (difference 3), func_002AD130 (needs C++ names).
