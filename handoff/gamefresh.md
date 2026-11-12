# gamefresh hand-off (gamefresh4, 2026-11-12)

Fresh game functions: bare INCLUDE_ASM, 100-256 instructions, no hard-functions row.
Read `docs/matching-log.md` "## gamefresh4" and the hard-functions rows marked `open (gamefresh4)`:
`func_0037B9E0`, `func_00387B50`, `func_00389E30`, `func_00393150`.

Scripts (copy from gamefresh4's `build/gamefresh4/`): `t.sh UNIT TAG` (try.sh on `TAG.txt`, prints
the diff lines), `put.py UNIT FUNC BLOCKS [guard]`, `blockscan.py [UNIT...]` (reads the lane's
`cands.txt`), `insline.py FILE N TEXTFILE`. Run equiv_check with
`build/tools-shared/venv/Scripts/python.exe` (plain `python` lacks rabbitizer); rebuild the unit's
`build/objdiff/src/game/UNIT.c.o` first.

What worked:
- `func_0037CDC0` exact: the loop's flag declared first, the other locals declared before the side
  pointer but assigned after it, `s32` for the compared `u8` entry, `s8 page = stage;` for the `lb`.
- A shared `s32 on = 0` stored to two bitfields gives the game's `andi a1, zero, 1`.
- `bool ok` gives the game's `daddiu v0, zero, 1` (func_00393150).
- A new function needs its `extern "C"` prototype in `//== @head` or try.sh says "not found (base)".

Avoid / check:
- The harness refuses long sed chains with `\n` inserts: edit block files with the Edit tool.
- `func_00393150`'s draft folds `+0xA` into the record address and draws an equiv_check WARN.

Open targets, in order:
1. `func_00389E30` (9 diff, colouring only) and `func_00393150` (17 diff): rows' next steps.
2. game_378090 `func_0037B2B0` (has the same `slti; beql` wrap as `func_0037B9E0`), `func_0037CAA0`
   (`% 6` loops, pad `D_00486810->pressed`, a float from `func_002A5F60`).
3. `func_00387B50` (row: item address split); `func_003A9CC0` (row).
4. game_3A63C0 `func_003A9030`, `func_003AA330`; then the rest of `cands.txt` by unit after
   `blockscan.py`.
