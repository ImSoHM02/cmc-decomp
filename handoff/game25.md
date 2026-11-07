# Hand-off: game25

`game_2D9980` and `game_385700` are C in `config/main.yaml`. Every function not exact is `INCLUDE_ASM` or a
`#ifdef NON_MATCHING` body; rows marked `open (game25)` in `docs/hard-functions.md`. Exact: 26 and 24.

## Open targets, in order
1. `game_385700`, not written, no loop first: `func_0038B070`, `func_0038A0B0`, then the rest with
   `build/game25/scan.py game_385700`. Loops one pass: `func_00386CA0`, `func_003872C0`.
2. `game_2D9980`, not written: `func_002DC2C0` (difference 7), `func_002DBB00`, `func_002DEC90` (thread
   constructor, laid out in `UnkScriptThread`), `func_002DC0A0`, `func_002DAF30`, `func_002DD020`,
   `func_002DD1C0`, `func_002DA8E0`, `func_002DC920`, `func_002DCF00`, `func_002D9980`, then by size.
3. Near misses with a written next step: `func_002DE5B0`, `func_002DADA0`, `func_002DCDD0`.

## What worked
- **The one-object view of the interpreter, `game/scriptstate.h`.** `D_0048FD40` is one 0x9C-byte object, and
  a load after a store into it repeats: 10 functions went exact at once (`func_002DA3C0`, `func_002DDF90`,
  `func_002DF600`). A unit includes `scriptstate.h` or `script.h`, not both. Other script units should gain from
  the same switch, with `D_0048FD40.code[D_0048FD40.pos]` for the operand pointer.
- `D_0048FD4C[depth++]` under its own label, the return address in a local first: `func_002DF540`, `func_002DF8E0`.
- Re-masked `u8` parameters: an `s32` parameter with `(u8)i` at each use and `i = (u8)threads->last` gives the
  game's `andi` plus `lbu`: `func_002DF200`, `func_002DF250`, `func_002DF2B0`, `func_002DF2F0`. **Waits for a ruling.**
- `s32 count = ptr->u16field; if (count > 0)` gives `blez`: `func_00386C30`, `func_0038A6B0`.
- `return 1` in each arm wherever the asm sets `$v0` per arm: `func_00387200`, `func_0038A720`, `func_0038B1F0`.
- `D_004934C8` is `s64`: `sd`/`ld` and the sign-extended mask come by themselves (`func_0038B150`).
- An inline `release(p)` inside `if (p != NULL)` for the doubled null check: `func_00385B90`, `func_00387410`.
- `u8 player = D_0048FF30;` first in the function when the asm loads it before the branch (`func_002DA2D0`).

## What to avoid
- `apply.py` prints `no place for ...` for functions already unguarded; harmless.
- Commands with a heredoc, a `for`, or a glob next to `sed` are refused. Write scripts with Write, run them apart.
- `mkhdr.py` declares remaining functions `s32 f(void)`: functions with parameters need their own prototype in
  the extern "C" block or they come out mangled and score 0.00.

## Half-done work
- `func_002DDAD0`, `func_002DDCF0`: first body at 75%, row says what to try.
- `handoff/game25-gate-proposals.txt`: the WARN lines of these units.
- `func_002CE5B0` in `game_2CB350` shows 93.68 to 92.57 in score.py, but its object was not rebuilt by this lane.
