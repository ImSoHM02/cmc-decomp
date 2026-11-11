# gamefresh hand-off (gamefresh2, 2026-11-12)

Fresh game functions: bare INCLUDE_ASM, 100-256 instructions, no hard-functions row.
Read `docs/matching-log.md` "## gamefresh2" and the hard-functions rows for `func_002C77C0`
and `func_002C7CD0` (both `open (gamefresh2)`).

Scripts (copy from gamefresh2's `build/gamefresh2/`): `cands.py`, `calls.sh`, `put.py UNIT FUNC
BLOCKS [guard]`, `addrow.py ROWFILE` (as gamefresh1); new: `replblk.py UNIT FUNC BLOCKS` (replaces
a guarded body in the source), `shift.py OUT K` (try.sh -v output compared with ours shifted by K
lines, to see what is left after a one-instruction length difference), `slotscan.py [regex]`
(branches whose delay slot writes the branch register, game asm).

What worked (game_2C3500's step opcodes, `switch (D_0048FD40.step)` with fall-through cases):
- No `default:` in the switch, `return 0x80;` after it. A `default: return 0x80;` makes 2.3 fill
  `if (func_002B1F30(h) == 0) break;`'s `beqz` slot from the `li v0, 0x80` block (one word more).
- Archive handles and the like are the script registers `D_0048FD40.regs[n].w` (D_0048FDB4 is
  regs[0], D_0048FDD0 regs[7]); a load after a store repeats, as the game does.
- `s32 kind`/`s32 id` locals and a `u16` prototype (`func_002B17D0(s32, u16, u16)`) where the game
  masks again at the call; the result id declared first and assigned after the operand locals.
- Sub-file tables: game_2D2310's `func_002D2730` parse (entry, start, next, end) fits as is.

Avoid / check:
- objdiff does not see FPR numbers here: `func_002C7CD0` scored EXACT with `mtc1 zero, f13` for
  the game's `f12`. Always run `ninja -j4 build/SLUS_209.40.ok` before putting a float-argument
  function in bare.
- 33 (`nop` after a call block in a loop): `func_002C6120`, `func_002C3E60`.
- `nop`s after `mtc1`/around `div.s` before a call (5/21) and `beql`: `func_002C6720`, `func_002C5D70`.

Open targets, in order:
1. `func_002C7CD0`: find a spelling that gives `$f12` for the shared `0.0f` of the first
   `func_002C4210` call (look at `func_0035DFA0`, same call, guarded, at the same time).
2. `func_002C77C0`: the `func_002AE180` argument schedule (5 words); try D_0048FDC8/FDCC as their
   own externs.
3. game_39B9F0: `func_0039F910` (116; an early return with `ld ra` in a `b` slot, the
   `D_0048FDE0` records of 0x6C at 0x8E4, `D_004906B8`/`D_004906C0` tables) or `func_0039BF80`.
4. game_37E970 (13), game_385700 (12), game_3BC880 (11).
