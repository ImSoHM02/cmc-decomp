# gamenear2 hand-off (2026-11-14)

No function made exact; all four targets stay guarded with updated rows in `docs/hard-functions.md`.

Found: why game_3A63C0 `func_003ABCB0` is try.sh EXACT but breaks the link. Its bytes are exact; its
section order is not. In the full-build object (`build/src/game/game_3A63C0.c.o`, `readelf -sW`) the
INCLUDE_ASM stub of the next function, `func_003ABFA0`, sits in an earlier `.text` section than the C
body, so the two swap places in the ELF (0x3ABCB0/0x3ABDB0) and the opcode table at 0x4244C0 swaps
its entries. MWCC emits the C body (which instantiates the weak `igRef<igObject>` destructor) after
the following `asm` stub. try.sh compares by symbol and cannot see this: any C function emitted out of
order against an INCLUDE_ASM neighbour would be misreported the same way. Tools lane: have try.sh
check the section order of the full-build object against the source order (or the linked address).

Open targets, in order (read each row first):
1. game_3A63C0 `func_003ABCB0`: bare only when func_003ABFA0 and func_003AC0A0 are C too, then
   check the order with readelf (with func_003ABFA0 bare both C bodies came after func_003AC0A0's stub,
   reversed, so it may need more than that). Body: the guarded one in the source.
2. game_2CB350 `func_002CC570` (5 lines): `end` in v0 needs v0 and v1 live across the compare;
   try `--sim` with the group zext made live there. Avoid: `u8 g = group;` (gamemid4 also), `i << 24`
   first, no `size` local.
3. game_2FC0B0 `func_002FCF60` (4) / `func_00300B60` (2): a full scheduler tie between the literal
   moves `a0 = 1` and `a1 = 0x8010`; compare the ready-list order with the matching second call.
4. game_37E970 `func_00383C10` (4): colouring only (off v38 before data v34).

Scripts: `build/gamenear2/bdiff.py` (word diff of build/SLUS_209.40 against orig, R set), `t.sh`
(try.sh wrapper, gamemid1's), blocks files w1-w5 (func_002CC570), v1 (func_002FCF60), y1 (func_00383C10).
