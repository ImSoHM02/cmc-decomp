# game64 chain hand-off (after game67; volume in game code)

Candidate list: `build/tools-shared/worker_tools/game63/cands.py [MAXLEN]` (copy it to your lane
dir; run with `py -3` from the worktree root). game67 copy: `build/game67/cands.py`.

Done by game67 (exact and unguarded; final gates 4/4, 0 WARN/HIT, 7945 -> 7952):
`func_003A72A0`, `func_003AB200`, `func_003A7DA0` (game_3A63C0), `func_002C7360`,
`func_002C80D0`, `func_002CB080`, `func_002CB1B0` (game_2C3500). Script opcodes: write them
straight from the disassembly with `D_0048FD40.code[D_0048FD40.pos]`, extern "C" in-block
prototypes for callees the unit doesn't declare (types from the callee's own unit).
Note: func_002C80D0's block declares `func_003270B0` and `D_004FE96B`, which the later
blocks use; keep that block first if you move them.

What worked
- `s32` local for a script byte the game doesn't re-mask (func_002CB080's code vs 0xFF).
- A signed byte read: `(s8)D_0048FD40.code[2]` into an `s32` local (lb, no re-extension).
- An explicit `& 0xFFFF` on a mask gives the game's `andi` where a `u16` local or cast is
  dropped (func_002AABC0/AC30; listed for a ruling).

Open, in order
1. `func_002AABC0`/`func_002AAC30` (NON_MATCHING, 4/5 diffs, colouring): row in hard-functions.
2. Candidates of 32-36 instructions not in game66's units: `func_002AFD20` (game_2AFC10),
   `func_003A9660` (game_3A63C0: D_004FE120 bit 0 set, `D_004FE112 = min-ish of info 0x1A/0x08`),
   `func_002F2F90`, `func_002F4FD0`, `func_002F5770` (game_2E7D50), `func_00324F70`,
   `func_0033D730`, `func_00340450`, the game_373860 ones (`func_00376870`, `func_003771E0`,
   `func_00377310`, `func_003775E0`, `func_00377720`, `func_00377DB0`), `func_003B9F20`.
3. game66's units (`game_2B2C00`, `game_300F70`, `game_32B1C0`, `game_32E630`, `game_337FF0`)
   were hands-off this round; check whether they are free again.

Skip (rows written or known differences): `func_00340270`, `func_00377570` (known difference
3: the base hoisted with a byte offset; row by game67), plus game64's skips: func_002B6360,
func_00304970/func_003049C0, func_002C36D0, func_002B5EE0/func_002B4A40/func_002B1F70,
func_00305AD0, and the `-inline auto` helpers (func_002B6360, func_00306350, func_003063C0).
Loops over pointer arrays with index-returning searches are usually difference 3: check the
loop shape (base + offset `addu` in the loop) before spending tries.

Rows to read: game67's two rows and game64's rows at the end of the main table in
docs/hard-functions.md.
