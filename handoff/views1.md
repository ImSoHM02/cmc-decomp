# views hand-off (after views4)

## Done in views4
- Checks: argument load order varies in the game (exact functions: `a0` first 15, `a1` first 31;
  both plain globals, all functions: 17/18), so the views3 locals are ordinary C (for a ruling).
  `step` (0x50) is only ever `lhu`/`sh`; `step < 1`/`<= 0` give `bnez` (game `bgtz`): the cast stays.
- `func_002BE5A0` 93.88% (two returns). `func_002E63E0` exact (unwrapped) with the 0x2E-stride
  labels as `D_0048FDE0.ai.params[i]` fields; `func_002E77A0` keeps its labels (57.6 folded).
- `vars` fields 0x144-0x187, `unk190` now `s16[2]`, `UnkBattleCard.unk2..unk4`; labels folded in
  12 units (neutral).

## Open, in order
1. Battle labels still on their own: `D_0048FF28` (5 `lb`, 15 `lbu`; `s8 stage` against `u8`
   readers in `game_2F5850`, `game_341B00`, `game_378090`), `D_0048FF2E[]` (`u16` store indexed
   from 0x14E in `game_2F9AF0`), the card labels in `game_38C400` (folding breaks exact
   `func_0039B130`: the game addresses `&D_0048FF78[i].flags` from the label) and `game_39B9F0`
   (`D_0048FFE9/EC/F3/F6` = `cards[11]`/`cards[12]` bytes 3 and 6; `UnkCardWord` view).
   `D_004900B8`, `D_00490680`, `D_004906B9` in `game_353BD0` (read the assembly first).
2. Shop state `D_004934B0`..`BC`, `D_004934C8`, `D_004934ED`: unify per-unit types first.
3. `D_00493350`..`D_004933B0` near options: untested.
4. `func_002BE5A0`: the product `cur * 0x118` kept across the calls (game recomputes); dump tools.
5. `func_002BE740` (same unit, `INCLUDE_ASM`, 134 instructions): the sibling of `func_002BE5A0`,
   same `a1`-first call.
6. `func_002CE5B0`: leave on its labels (mechanism 1, callee-extends; row updated).

## What worked
- Scripts in `build/views4/`: `argorder.py` (argument load order counts), `bfold.py` (battle
  labels -> `vars` where the extern type matches), `aifold.py` (2-D labels -> struct fields),
  `keepfunc.py FILE FUNC REF` (put one function back on its labels), `sc.sh`, `odiff.py`.
- `grep FAILED build/views4/sc.log` after each run (`SLUS_209.40.ok` failing only means not
  byte-identical yet).
- Unwrap with views3's `unwrap.py FILE FUNC`.

## Avoid
- Folding a label that an exact function addresses directly as a pointer base (`func_0039B130`).
- Widening `id`/`arg` in `func_002CE5B0` (not equivalent: `id += 0x200` stops wrapping).
