# Hand-off: chain game19

Both units are C in `config/main.yaml`. Every function not listed exact is `INCLUDE_ASM` or a
`#ifdef NON_MATCHING` body; the full build is byte-identical. Exact so far: 38 in `game_2E2C60`, 34 in
`game_2CB350`. Rows: marked `open (game19)` in `docs/hard-functions.md`.

## Open targets, in order
1. `game_2E2C60`, not written: `func_002E6610` (nine-step AI turn; `mult` 3-operand), `func_002E6A30`,
   `func_002E3E10`, `func_002E34A0`, `func_002E4680`, `func_002E4D10` (the largest).
2. `game_2CB350`, not written: `func_002CC570`, `func_002CC870`, `func_002CB780`, `func_002CBD40`,
   `func_002CEAA0` (actor loop; copy `func_002CF1B0`).
3. Near misses worth a dump: `func_002CD190` (4 words, release form), `func_002CECB0` (`mask` register),
   `func_002E7280`, `func_002E7400`, `func_002E61A0`, `func_002E2D50`, `func_002E7950`, `func_002E63E0`.

## Scan first
`python -I build/game19b/scan.py UNIT` (copy it from the lane's `build/game19b/`, or rewrite it: it counts
`slt`/`slti` into a general register right before a branch on it). Any function with `kd9` above 0 can't be
exact on 2.3 (known difference 9); nor `dsll32 x, x, 0` (20). The actor loops all have one. Write those once,
for the C and the gate, and don't polish them. Open functions without a marker are the ones worth attempts.

## What worked
- A whole batch in one go, then read the diff. `u8 *op = D_0048FD40 + D_0048FD9C;`, `D_0048FD9C += n;`.
- Actor loop: `if (code == 0xFF) { i = 0; } else { i = func_0032E310(code, 0); }`, `while (i >= 0)`, then
  `else if (code >= 0x40) { if (code < 0x80) {...} else { break; } } else { break; }`; declare `i` first
  (it gets `s0`). `func_002CF1B0` differs from the game only by known difference 9.
- Saved registers follow declaration order: declare in the game's `s0, s1, ...` order, then assign in load
  order (`func_002CECB0`).
- A colour passed by value as a struct adds 16 bytes of frame. `UnkColorWord` (a union of the colour and a
  `u32`, passed as `.word`) made `func_002CE010` exact. It waits for a ruling and may also fit
  `func_002C3390`.

## What to avoid
- Spelling `(u8)` on an `s32` loaded by `lbu`: 2.3 folds it, so mechanism 1's `andi` stays out of reach.
- `Board_entry` that reads `ids[i]` twice: 2.3 merges the loads, and it didn't help `func_002CD920`.
- `sed` with `\n` in a replacement, or long one-line compound commands: the harness refuses them.
  Use small one-shot Python scripts on files.

## Half-done work
- `Stage_entry` question: `func_002CB6B0`, `func_002CD400`, `func_002CE320` untouched.
- Store-order misses wait for one-object views: `func_002E2FE0`, `func_002E31B0`, `func_002E2CB0`.
- `handoff/game19-gate-proposals.txt`: 7 lines for `config/gate_known.txt`.
