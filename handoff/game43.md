# game43 hand-off (bare call-index handlers, battle card record)

Base: main b8b1722. Read first: `docs/matching-log.md` `## game43`; `docs/hard-functions.md` row
`func_002C24B0`; `docs/matching-notes.md` section 4 (2.3 register rule, 2.3 numbering).

## Done
- Exact and linked (game_3B1960): `func_003B7860`, `func_003B3080`, `func_003B4BE0`.
- `func_003B43A0` NonMatching, 1 diff (known difference 1, `slti` on the `u8` index); its
  gate WARN needs a `config/gate_known.txt` entry (fp `ca139c306d5e`), not added.
- `func_002D7320` (already NonMatching) has a new equiv fp `89a931324c45` from the `.level`
  spelling; `config/gate_known.txt:191` lists the old `0fbcbeb4c2f4`, same finding.
- `include/game/battle.h` `UnkBattleCard`: `level : 4`, `flag4 : 1`, `unk6_5 : 1` at 6 (was
  `unk6_0 : 6`), `exp` at 3 (was `unk3`).

## What worked
- `s32 index = func_0032E310(...)`; `D_0048FDE0.cards[index]` used directly (the game keeps
  `index * 10` and re-adds it, no card pointer); an `UnkActor *actor;` local assigned after the
  card writes (without it `0x130` folds into the `D_004FEA30` address).
- New functions in a C++ unit need their prototype in the unit's `extern "C" {` block first,
  or try.py reports "not found (base)" (mangled names).

## Open targets, in order
1. `func_002C24B0` 9 diff / `func_002C25C0` 1 diff: see the row. `func_002C26B0` is a pointer
   call in the game (`$v0` passed on). The unit's `UnkBoard` needs `cells` at 0x30.
2. `func_003A7EF0` (game_3A63C0): id 0x115 tier mapping (copy `game_34A070`'s shape), then a
   3-bit field (byte 1 bits 4-6 of the 14-byte `D_0041AB90` rows) indexing a 2-byte jump table;
   the low byte gets `2 * kind` added before the `or` (look at the asm before writing it).
3. Rest of `bareidx.py`: `func_003AA1D0`, `func_002D24B0`, `func_003B79E0`, `func_002C73D0`...
   `func_002D0BF0` is igRef/Alchemy cast code, not this shape.

## Scripts (build/game43/, untracked)
- `sa.sh`, `bareidx.py`, `dd.sh`, `sub.py`, `fdiff.py` (copies); `b1.txt`-`b3.txt` blocks;
  `ed*.py` one-off edits.
