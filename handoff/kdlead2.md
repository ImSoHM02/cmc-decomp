# kdlead2 hand-off (2026-11-19)

Done: `func_002CEAA0` (game_2CB350) exact and bare with the member inline
`UnkBoard::worldHeight(const UnkWorldPos &)` = `1.25f * func_002C25C0(this, pos)` (every caller of
`func_002C25C0` multiplies by 1.25; needs a ruling). Keep the 1.25 inside: an `s8`/`s32` return re-extends the byte.

Open targets, in order:
1. `func_002C24B0` (game_2BFB00): blocks `build/kdlead2/d2.txt` (43, every slot right, `target.x` stored after
   the height call), `d1.txt` (44: 2.3 expands an outer inline before the inline in its arguments), `d3.txt` (70, nested).
   Next: `target.x` stored into an object created after the height inline's copy (pc.sh probe on 2.3 expansion order).
2. `func_00202F60`, `func_00135790` (Alchemy tag inside an inline): no candidate found; not compiled.
3. `func_001C8800` (`matrixCount` copy that survives to code selection): not tried.

Also: `func_00389A30` (game_385700, guarded) has the same height call; `worldHeight` on its `UnkBoardView` may help.
Rows: hard-functions.md `func_002C24B0` (kdlead2 note at the end), hard-functions-done.md `func_002CEAA0`.
