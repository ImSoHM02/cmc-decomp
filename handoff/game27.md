# Hand-off: game27

Both `game_37E970` and `game_3B8680` are C in `config/main.yaml`. Every function not exact is `INCLUDE_ASM`
or a `#ifdef NON_MATCHING` body; rows marked `open (game27)` in `docs/hard-functions.md`.
Exact and linked: 25 of 64, and 11 of 46.

## Open targets, in order
1. `game_3B8680`, no marker, not written: `func_003B9F20` (`ori 0xFFFF; and` is known difference 15, so
   write it once), `func_003BABE0` (strings "audio buffer" and "zero buffer": stays guarded),
   `func_003BB830`'s sibling `func_003BBD10`, `func_003BC060`, `func_003BA610`, `func_003BAAB0`,
   `func_003BAEC0`.
2. `game_37E970`, short, not written: `func_00383440` (draft read, two arms per operand),
   `func_00382F00`, `func_00383A90`, `func_00381270`, `func_0037F120` (bits at `cards[i]` 0x06: add a union).
3. `game_37E970`, medium: `func_003845A0`, `func_00383C10`, `func_00383EE0`, `func_00381500`,
   `func_0037FAB0`, `func_00380EA0`, `func_00382270`. Large: `func_0037FD70` (1016 words), `func_003835B0`.
4. `game_3B8680`, loops and known differences: `func_003B8750`, `func_003B8AF0`, `func_003B8C70`,
   `func_003B8D80`, `func_003B8E30`, `func_003B8EC0`, `func_003B8F60`, the `cvt.w.s` callbacks
   `func_003B9450`-`func_003BA2D0` (same arguments as `func_003BA450`), `func_003BB040`, `func_003BC390`.

## What worked
- **`D_0048FDE0.vars` in `game/battle.h`** (the bytes at 0x148-0x197 as a struct in a union with `flags`):
  a load after a store into it repeats. `D_0048FF30`, `D_0048FF2F` and `D_0048FF6A` reloading after a store
  means these need the view (`func_00384200`, `func_003842E0`). Others stay plain externs where exact.
- Two `return 1;` when both arms load `li v0, 1` before their last store (`func_0037EAD0`, `func_00384490`).
- A byte that lives across both blocks is a first local (`u8 side = D_0048FF30;`), `s32 side` drops re-masks.
- `s32 on` with `on = (u8)(1 - bit)` gives the single `andi` in one arm (`func_003843A0`).
- `(u16)f()` with an `s32` prototype; a `u16` prototype loses the `andi` (`func_00381960`).
- A destructor's flag: `s32 flags` tested as `(s16)flags > 0` gives the shift pair at the test (`func_003BAD20`).
- `s32 now = time <= 0;` for a real `slt; xori` materialised at the top, used as `if (now != 0)`
  (`func_003B9EB0`). Waits for a ruling, see the report.

## What to avoid
- `asm/game/<unit>.s` goes away at the split; read `asm/nonmatchings/game/<unit>/`.
- Don't rename a `pad` other units use: `pad134` is read by `game_2CF6A0`, so it is in a union with `bits134`.
- Run `gates.sh` once after `configure.py --split` before `q.py`: it needs every objdiff object.
- `build/game27/v.py UNIT FUNC...` prints compact asm, `syms.py UNIT` where each symbol is declared.

## Half-done work
- `handoff/game27-gate-proposals.txt`: 4 lines; the gates fail on exactly these until they are in `config/gate_known.txt`.
- `UnkCardStats` is a fourth local copy here; `UnkBits8 D_0048FF6A` still plain beside `vars.bits18A`.
