# gamesmall hand-off (gamesmall2, 2026-11-14)

Chain: the game's untried 30-100-instruction functions. List them with
`build/gamesmall2/cands_range.py game/UNIT 0 FFFFFFFF 30 100 --root WT`, then screen them with
`build/gamesmall2/nopscan.py UNIT FUNC...` (flags a `nop` outside a delay slot: difference 33).
Read `docs/matching-log.md` "## gamesmall2" and the gamesmall rows in `docs/hard-functions.md`.
Scripts in `build/gamesmall2/`: `t.sh game/UNIT TAG`, `guard.py`, `place.py`, `addrow.py`, `docadd.py`.

Worked: copy the unit's own idioms (written-out reference counting, `cast` locals for
func_00160B00, `Actor_cardRecordId`); an `UnkActor *actor = &D_004FEA30[i];` local where the
inline index folds a field offset into the symbol `addiu`; a `void *mem = func_0014F420(n)` then
constructor-if-non-NULL `new` written out (game_35A5E0 precedent); `s32` locals for `u8` loop bounds.
Blocks placed after a later `#include` or extern need their own include/extern lines.

Open targets, in order:
1. game_3B8680 (6, not started): func_003BABE0, func_003B9880, func_003B8AF0, func_003BA2D0,
   func_003BAEC0, func_003BBA50.
2. game_2A7270: func_002A9A00, func_002AA4B0 (96, not looked at); func_002A9CD0 (Alchemy list
   append), func_002A97E0 (igVisualContext calls; the unit's func_0015F5D0 prototype clashes
   with alchemy/igObject.h: use a typed view or rework the prototype first).
3. game_33D360 func_0033F3A0: needs renames (func_0033D730/func_0033D7B0 as UnkSlot33D's ctor
   and dtor for `new UnkSlot33D[n]`) and f32 UnkLight 0x94/0x98; ask the orchestrator first.
4. Guarded rows: func_003406A0/func_00340950 (arg-move pair + v0/v1), func_003AAC60 (re-read),
   func_0033C090, func_0033C2C0, func_0033DBE0.
Avoid: the difference 33 list in the log section; func_00339030/func_003391A0, func_0033C5F0.
