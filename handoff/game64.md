# game64 chain hand-off (after game68; volume in game code)

Candidate list: `build/tools-shared/worker_tools/game63/cands.py [MAXLEN]` (copy it to your lane
dir; run with `py -3` from the worktree root). game68 did not run it; its targets came from
game67's list. game68 scripts: `build/game68/asm.sh UNIT FUNC...` (disassembly without the
address columns), `build/game68/guard.py SRC BLOCKS` (puts a try.sh blocks file in as
NON_MATCHING bodies; the @head goes unguarded before the first one).

Done by game68 (exact, unguarded; gates 4/4, 0 WARN/HIT, 7977 -> 7982 before the unguard):
`func_002AFD20` (game_2AFC10), `func_003A9660` (game_3A63C0), `func_002F2F90`, `func_002F4FD0`,
`func_002F5770` (game_2E7D50).

What worked
- Symbols the split names inside a struct (D_004FE120, D_004FE112, D_0048FF38): a block-scope
  or file-scope `extern` of the member's type under that name gives the right relocation.
- Source order shows in load/store order: func_003A9660 reads one field before the bit store
  and re-reads the pointer after it.
- An 8-byte field at 0x158 of the battle state can't go in `UnkBattleState` (the union at 0x04
  would move to 0x08); func_002F5770 uses a view struct `UnkBattleSave`.
- In-block `extern "C"` function prototypes are a syntax error; put them at file scope (@head).

Avoid
- Bitfields for word-wide masks (func_00340450: MWCC turns a u32 bitfield into byte access).

Open, in order
1. Not tried yet: `func_003B9F20`, then the candidate list upward (32-40 instructions).
2. `func_0033D730` (game_33D360): a constructor with empty-ctor member arrays; needs a class
   and a rename (proposed in game68's report), not C on func_ names.
3. NON_MATCHING rows by game68 (main table, before "Fakematches"): func_00324F70,
   func_00340450 (parked), func_00376870, func_003771E0 (not written), func_00377310/7720
   (one nop each), func_003775E0/func_00377DB0 (colouring).

Skip: game67's skips (func_00340270, func_00377570, game64's list) still hold.
Hands off last round: func_0033C3D0, func_002AABC0/func_002AAC30, game_337FF0, game_2A7270
(lane game69); check whether they are free again.
