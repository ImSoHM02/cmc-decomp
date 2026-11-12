# gamefresh hand-off (gamefresh5, 2026-11-12)

Fresh game functions: bare INCLUDE_ASM, 100-256 instructions, no hard-functions row.
Read `docs/matching-log.md` "## gamefresh5" and the hard-functions rows marked `open (gamefresh5)`
(`func_0037CAA0`, `func_003A9030`) and `open (gamefresh4)` (`func_00387B50`, `func_00389E30`,
`func_0037B9E0`).

Scripts (copy from gamefresh5's `build/gamefresh5/`, fix the lane name in `t.sh` and
`blockscan.py`): `t.sh UNIT TAG` (try.sh on `TAG.txt`), `put.py UNIT FUNC BLOCKS [guard]`,
`getblk.py game/UNIT FUNC OUT`, `addrow.py ROWFILE`, `movrow.py FUNC LEVERFILE`, `app.py DST SRC`,
`unguard.py FILE A B C`, `blockscan.py`, `cands.txt`. equiv_check runs with
`build/tools-shared/venv/Scripts/python.exe`; rebuild `build/objdiff/src/game/UNIT.c.o` first.

What worked (gamefresh5):
- Exact: `func_00393150`, `func_0037B2B0`, `func_003A9CC0`.
- A `return 1` in each arm (`if (x != 0) { if (y > 0) return 1; } else { return 1; }`) gives the
  game's second return block with `beqzl`; a pointer local to the record keeps `lbu 10(base)`.
- `x > 3` gives `slti at`; `x >= 4` gives `slti v0`.
- `a += 5; a %= 6;` as two statements when the game stores, reloads and `divu`s.
- A bottom-tested loop: `while (old != x) { if (test) break; step; }` after a first step.
- `s64 *= 3.0f` gives `__floatdisf` then `cvt.w.s` with no extension.
- Switch cases written in reverse (`case 4: case 3: case 1:`) give the compare order 1, 3, 4.
- `put.py` on a guarded function leaves the old `#ifdef` copy: run `unguard.py` after it.
- A `static inline` helper calling an inline (`Actor_cardRecordId`) stops the inner one inlining.

Rulings asked (committed bare, orchestrator to rule):
- `func_0037B2B0`: `s32 none = 0;` stored to a bitfield (the game's `andi v0, zero, 3`).
- `func_003A9CC0`: `(u8)` on an 8-bit `u16` bitfield read, into `s32 value`.

Open targets, in order:
1. `func_003AA330` (game_3A63C0, not started), then `func_00387B50` (row: 2-D items view).
2. `func_003A9030`, `func_0037CAA0`, `func_00389E30`: colouring rows; only their next steps.
3. The rest of `cands.txt` by unit after `blockscan.py`.
