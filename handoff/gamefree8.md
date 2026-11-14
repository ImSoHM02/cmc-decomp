# gamefree8 hand-off

Open targets, in order (smallest first, from the gamefree8 brief):
1. `func_003A4CC0` (game_39B9F0, 356 bytes; twin `func_003C3410`, windows at entry and exit). Untried. m2c: a count of panel items with byte 0 == id and unkC == 0, then a random pick through `func_002B75F0` and `func_003A4E30`.
2. `func_003BBA50` (game_3B8680, 372; twin `func_003B7710`). Untried.
3. `func_0037F220` (game_37E970, 376; twin `func_0032E640`). Untried.
4. `func_00374520` (game_373860, 396; twin `func_0033F4F0`). Untried.
5. Guarded drafts with rows in `docs/hard-functions.md`: `func_003A6720` (shares its shape with `func_003A6870`), `func_00358010`, `func_003AADE0`, `func_003A4640`.

What worked
- Script ops: combine operand bytes high byte first (`op[2] << 8 | op[1]`) where the game loads the high byte first (`func_003A64B0`).
- Matched neighbours in the unit give the structs: `UnkVoiceBank` (game_373860) now has the camera fields at 0xE5/0xF8; `UnkPanelItem39` (game_39B9F0) its fields at 0x2-0x16; `UnkStageEntry` `unkB0` in stage.h.
- A unit prototype declared `(void)` for a table function must be changed to the real parameters before try.sh (it is in the unit's `extern "C"` block).
- `igMatrix44f matrix(src)` copy-constructs through `func_001D9F90` with no default constructor call.

What to avoid
- Two-statement form for `func_00377020`/`func_003770D0` (13 diff lines).
- A `break` on the 0x33 limit in `func_00358010` (62 lines); `D_004FEA30[i].field` without a local in `func_003AADE0` (89).

Compiler question for cpatch13: `func_003A4640` and `func_003AADE0` both show the game leaving a branch slot `nop` and padding before an 8-aligned block whose first instruction ours copies into the slot. Rows say where.

Rows to read: the four gamefree8 rows in `docs/hard-functions.md` (search `gamefree8`).
