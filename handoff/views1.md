# views hand-off (after views5)

## Done in views5 (all neutral, gates clean)
- `D_0048FF28` -> `D_0048FDE0.vars.stage`, field now `u8` (15 `lbu` / 5 `lb`; `lb` readers cast `(s8)`).
- Shop: `UnkShopStats` (was also `UnkShopCounts`), `UnkShopEntry`, `UnkBoardMode` and the externs
  `D_004934B4`/`B8`/`BC`/`ED` live in `shop.h`; `D_004934C8` is `s64` in every unit.
- Options: `D_00493371` bits -> `D_00493370.skipText`/`unk1_4`; `D_00493372` -> `UnkOptions.unk2_0/unk2_5`.

## Open, in order
1. `D_004934B0`: `UnkShopItem *` (game_34A070), `u8 *` (game_353BD0 reads `(s8)` byte 0 of a
   6-byte record, `lb`), `void *` (game_385700, alloc 0x5A0 = 240 records). Unify on
   `UnkShopItem *` in `shop.h` once the byte-0 read has a field (`id` is `u16`: check the asm
   for `lb` vs `lh` first).
2. Shop block as one object: the game loads each of `D_004934B0..BC` with its own `lui`, so a
   struct fold only pays where a base register is shared; test with one unit (game_385700,
   `func_003875F0` touches them 24 times).
3. Options: `D_00493378` (`u32`/`s32`), `D_0049337C`, `D_00493380` (`s64`), `D_00493398`,
   `D_0049339C` (7 units, `f32`), `D_004933A8` (`s64`), `D_004933B0[]` (`u8[]`), and
   `D_00493350` (`UnkSavedState` vs `UnkBattleState *[2]`): read the widths, then fold into
   an options/saved-state object.
4. `func_002BE740` (game_2BB7A0, `INCLUDE_ASM`, 134 insns): m2c draft in
   `build/tools-shared/m2c/game/game_2BB7A0/func_002BE740.c`. Rows of 0x118 at `D_005033B8`
   with 8-byte entries indexed by `op[0]`: each entry is two words (low checked against -1, high
   a handle from `func_002B17D0` freed with `func_0014F610`); write it as a struct of two `s32`,
   not `s64`. Same `step`/`regs` start as `func_002BE5A0`; views4's two-return lever.
5. `D_0048FFEC`/`F6`/`E9`/`F3` (game_39B9F0): pointer bases from their own label; folding needs
   a level:4/bit/bit view of `UnkBattleCard` 0x6 (add as a union, don't rename `unk6_0`).
6. Leave on labels: `D_0048FF2E[]` (own `%lo` base, 0x14E), `D_004906B9` (exact `func_00357000`
   adds to the label's `addiu`), `func_002CE5B0`, `func_0039B130`'s `D_0048FF78`.

## What worked
- Scripts in `build/views5/`: `stagefold.py`, `shopfold.py`, `edfold.py`, `optfold.py`,
  `opt72.py` (each a one-shot fold, as examples), `sc.sh` (score; `grep FAILED build/views5/sc.log`).
- Count widths first: `grep -rn "%lo(D_X)" asm/matchings asm/nonmatchings` and look at the ops.
- C++ units (game_2BB7A0, game_2D2310) take header data externs outside `extern "C"` fine
  (byte-identical build).

## Avoid
- Folding a label an exact function uses as its own pointer base (`addiu %lo(label)`).
